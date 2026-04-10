/**
 * @file gui.c
 * @brief LavaX 虚拟机 GUI 触摸按键模块
 *
 * 本模块实现了触摸屏设备上的虚拟游戏按键界面，为不具备物理按键的设备
 * （如手机、平板等）提供虚拟的游戏手柄操作界面。
 *
 * 功能特点：
 * - 支持多点触控（最多 10 个触控点）
 * - 提供完整的虚拟游戏手柄布局（方向键、ABXY、L1/R1、Select/Start）
 * - 按钮采用半透明设计，不遮挡游戏画面
 * - 自动适配不同屏幕尺寸
 *
 * 按键布局说明：
 * - 左侧：十字方向键（上下左右）
 * - 右侧：ABXY 四个圆形按钮
 * - 顶部：L1/R1 肩键
 * - 底部：Select/Start 按钮
 */

#include <SDL2/SDL.h>
#include <stdio.h>
#include "graph/vdc.h"
#include "base.h"

/*============================================================================
 * 宏定义
 *============================================================================*/

/** 最大触控点数量（支持多点触控） */
#define MAX_FINGER 10

/** 按钮外框颜色（浅灰色） */
#define BUUTON_COLOR RGBA(192,192,192,255)

/** 按钮内部颜色（半透明黑色） */
#define INNER_COLOR RGBA(0,0,0,64)

/*============================================================================
 * 静态变量
 *============================================================================*/

/**
 * @brief 按键值映射表
 *
 * 将按钮索引映射到 NDS 按键码，顺序为：
 * A, B, X, Y（右侧圆形按钮）
 * UP, DOWN, LEFT, RIGHT（方向键）
 * L1, R1, SELECT, START（肩键和系统按钮）
 */
static int button_val[] = {
        NDS_A,NDS_B,NDS_X,NDS_Y,
        NDS_UP,NDS_DOWN,NDS_LEFT,NDS_RIGHT,
        NDS_L1,NDS_R1,NDS_SELECT,NDS_START
};

/** SDL 渲染器引用 */
static SDL_Renderer *gRenderer;

/** GUI 界面绘制表面（32位 RGBA 格式） */
static SDL_Surface* gUISurface = NULL;

/** GUI 纹理对象（用于渲染到屏幕） */
static SDL_Texture* sdlTexture = NULL;

/** 虚拟绘图上下文，用于调用 graph_vw 绘图函数 */
static VDC vdc;

/*============================================================================
 * 数据结构定义
 *============================================================================*/

/**
 * @brief 圆形按钮结构
 *
 * 用于表示 ABXY 四个圆形按钮
 */
typedef struct {
    int x,y,r;              /**< 圆心坐标 (x,y) 和半径 r */
    unsigned int color;     /**< 按钮颜色（预留，暂未使用） */
} CircleButton;

/**
 * @brief 矩形按钮结构
 *
 * 用于表示方向键和系统按钮
 */
typedef struct {
    int x0,y0,x1,y1;        /**< 矩形左上角 (x0,y0) 和右下角 (x1,y1) 坐标 */
    unsigned int color;     /**< 按钮颜色（预留，暂未使用） */
} RectButton;

/**
 * @brief 触控点状态结构
 *
 * 记录每个触控点的按键绑定和按下状态
 */
typedef struct {
    int key;                /**< 绑定的按键码 */
    int down;               /**< 按下状态标志（1=按下，0=释放） */
} MyFinger;

/*============================================================================
 * 静态变量 - 按钮和触控状态
 *============================================================================*/

/** 圆形按钮数组（A、B、X、Y） */
static CircleButton circle_buttons[4];

/** 矩形按钮数组（方向键、L1/R1、Select/Start） */
static RectButton rect_buttons[8];

/** 触控点状态数组 */
static MyFinger fingers[MAX_FINGER];

/** 按钮边框线宽 */
static int line_width;

/** 纹理复制用的源矩形和目标矩形 */
static SDL_Rect srcrect, dstrect;

/*============================================================================
 * 内部函数实现
 *============================================================================*/

/**
 * @brief 更新 GUI 纹理
 *
 * 将 GUI 绘制表面的内容更新到纹理对象，
 * 用于后续渲染到屏幕。
 *
 * @param sdlRenderer SDL 渲染器
 */
static void gui_update_texture(SDL_Renderer *sdlRenderer)
{
    if (sdlTexture) {
        SDL_DestroyTexture(sdlTexture);
    }
    sdlTexture = SDL_CreateTextureFromSurface(sdlRenderer, gUISurface);
}

/**
 * @brief 初始化所有虚拟按钮的位置和大小
 *
 * 根据屏幕尺寸自动计算各个按钮的位置，
 * 确保按钮布局适应不同分辨率的屏幕。
 *
 * 布局规则：
 * - 按钮半径 = 屏幕高度的 1/18
 * - 圆形按钮（ABXY）位于屏幕右侧
 * - 方向键位于屏幕左侧
 * - L1/R1 位于屏幕顶部两侧
 * - Select/Start 位于屏幕底部两侧
 */
static void init_buttons(void) {
    int r = vdc.height / 18;
    int i;
    
    /* 计算按钮边框线宽，最小为 2 像素 */
    line_width = r / 16;
    if (line_width < 2) {
        line_width = 2;
    }
    
    /* 初始化圆形按钮（ABXY）位置 - 位于屏幕右侧 */
    circle_buttons[0].x = vdc.width - 2 * r;    /* A 按钮 */
    circle_buttons[0].y = vdc.height / 2;
    circle_buttons[0].r = r;
    
    circle_buttons[1].x = vdc.width - 4 * r;    /* B 按钮 */
    circle_buttons[1].y = vdc.height / 2 + 2 * r;
    circle_buttons[1].r = r;
    
    circle_buttons[2].x = vdc.width - 4 * r;    /* X 按钮 */
    circle_buttons[2].y = vdc.height / 2 - 2 * r;
    circle_buttons[2].r = r;
    
    circle_buttons[3].x = vdc.width - 6 * r;    /* Y 按钮 */
    circle_buttons[3].y = vdc.height / 2;
    circle_buttons[3].r = r;

    /* 初始化方向键（上下左右）位置 - 位于屏幕左侧 */
    rect_buttons[0].x0 = 3 * r;                 /* 上方向 */
    rect_buttons[0].y0 = vdc.height / 2 - 3 * r;
    
    rect_buttons[1].x0 = 3 * r;                 /* 下方向 */
    rect_buttons[1].y0 = vdc.height / 2 + r;
    
    rect_buttons[2].x0 = r;                     /* 左方向 */
    rect_buttons[2].y0 = vdc.height / 2 - r;
    
    rect_buttons[3].x0 = 5 * r;                 /* 右方向 */
    rect_buttons[3].y0 = vdc.height / 2 - r;
    
    /* 计算方向键矩形的右下角坐标 */
    for (i = 0; i < 4; i++) {
        rect_buttons[i].x1 = rect_buttons[i].x0 + 2 * r;
        rect_buttons[i].y1 = rect_buttons[i].y0 + 2 * r;
    }
    
    /* 初始化 L1 按钮位置 - 屏幕左上角 */
    rect_buttons[4].x0 = 2 * r;
    rect_buttons[4].y0 = r;
    rect_buttons[4].x1 = 6 * r;
    rect_buttons[4].y1 = 5 * r / 2;
    
    /* 初始化 R1 按钮位置 - 屏幕右上角 */
    rect_buttons[5].x0 = vdc.width - 6 * r;
    rect_buttons[5].y0 = r;
    rect_buttons[5].x1 = vdc.width - 2 * r;
    rect_buttons[5].y1 = 5 * r / 2;
    
    /* 初始化 Select 按钮位置 - 屏幕左下角 */
    rect_buttons[6].x0 = 2 * r;
    rect_buttons[6].y0 = vdc.height - 5 * r / 2;
    rect_buttons[6].x1 = 6 * r;
    rect_buttons[6].y1 = vdc.height - r;
    
    /* 初始化 Start 按钮位置 - 屏幕右下角 */
    rect_buttons[7].x0 = vdc.width - 6 * r;
    rect_buttons[7].y0 = rect_buttons[6].y0;
    rect_buttons[7].x1 = vdc.width - 2 * r;
    rect_buttons[7].y1 = rect_buttons[6].y1;
}

/**
 * @brief 绘制所有虚拟按钮
 *
 * 使用 graph_vw 图形库绘制按钮：
 * - 外层使用浅灰色填充（按钮边框效果）
 * - 内层使用半透明黑色（按钮主体）
 *
 * 这种双层设计使按钮在游戏中清晰可见，
 * 同时半透明效果不会过度遮挡游戏画面。
 */
static void draw_buttons(void) {
    int i;
    
    /* 绘制圆形按钮（A、B、X、Y） */
    for (i = 0; i < 4; i++) {
        /* 绘制外层浅灰色圆 */
        vw_SetFgColor(&vdc, BUUTON_COLOR);
        vw_FillCircle(&vdc, circle_buttons[i].x, circle_buttons[i].y, circle_buttons[i].r);
        
        /* 绘制内层半透明黑色圆（形成边框效果） */
        vw_SetFgColor(&vdc, INNER_COLOR);
        vw_FillCircle(&vdc, circle_buttons[i].x, circle_buttons[i].y,
                      circle_buttons[i].r - line_width);
    }

    /* 绘制矩形按钮（方向键、L1/R1、Select/Start） */
    for (i = 0; i < 8; i++) {
        /* 绘制外层浅灰色矩形 */
        vw_SetFgColor(&vdc, BUUTON_COLOR);
        vw_FillRect(&vdc, rect_buttons[i].x0, rect_buttons[i].y0, rect_buttons[i].x1,
                    rect_buttons[i].y1);
        
        /* 绘制内层半透明黑色矩形（形成边框效果） */
        vw_SetFgColor(&vdc, INNER_COLOR);
        vw_FillRect(&vdc, rect_buttons[i].x0 + line_width, rect_buttons[i].y0 + line_width,
                    rect_buttons[i].x1 - line_width, rect_buttons[i].y1 - line_width);
    }
}

/*============================================================================
 * 公共函数实现
 *============================================================================*/

/**
 * @brief 初始化 GUI 触摸按键模块
 *
 * 创建 GUI 绘制表面，初始化虚拟绘图上下文，
 * 计算按钮位置并绘制按钮界面。
 *
 * @param sdlRenderer SDL 渲染器
 * @param width       GUI 界面宽度（通常与屏幕宽度相同）
 * @param height      GUI 界面高度（通常与屏幕高度相同）
 *
 * @note 如果已经初始化，则直接返回，不会重复初始化
 */
void gui_init(SDL_Renderer *sdlRenderer, int width, int height)
{
    /* 防止重复初始化 */
    if (gUISurface) {
        return;
    }
    
    /* 清零触控状态数组 */
    memset(fingers,0,sizeof(fingers));
    
    /* 保存渲染器引用 */
    gRenderer = sdlRenderer;
    
    /* 创建 32 位 RGBA 格式的绘制表面（ABGR8888 格式，适配 little-endian 系统） */
    gUISurface = SDL_CreateRGBSurface(0, width, height, 32, 
                                      0x000000ff,  /* Rmask: 红色在低字节 */
                                      0x0000ff00,  /* Gmask: 绿色在第二字节 */
                                      0x00ff0000,  /* Bmask: 蓝色在第三字节 */
                                      0xff000000); /* Amask: alpha 在高字节 */
    
    /* 检查表面创建是否成功 */
    if (!gUISurface) {
        fprintf(stderr, "gui_init: Failed to create surface: %s\n", SDL_GetError());
        return;
    }
    
    /* 初始化虚拟绘图上下文 */
    memset(&vdc, 0, sizeof(vdc));
    vdc.width = width;
    vdc.height = height;
    vdc.mem = gUISurface->pixels;   /* 指向表面像素数据 */
    vdc.clip.x0 = vdc.clip.y0 = 0;
    vdc.clip.x1 = width - 1;
    vdc.clip.y1 = height - 1;
    
    /* 设置纹理复制用的矩形区域 */
    srcrect.x=srcrect.y=0;
    srcrect.w=width;
    srcrect.h=height;
    dstrect=srcrect;
    
    /* 设置绘图颜色并清空区域 */
    vw_SetBgColor(&vdc, RGBA(0, 0, 0, 0));           /* 透明背景 */
    vw_SetFgColor(&vdc, RGBA(255, 255, 255, 128));   /* 半透明前景色 */
    vw_ClearArea(&vdc);
    
    /* 初始化并绘制按钮 */
    init_buttons();
    draw_buttons();

    /* 创建纹理 */
    gui_update_texture(sdlRenderer);
}

/**
 * @brief 渲染 GUI 按键界面
 *
 * 将预先绘制的按钮纹理复制到屏幕上。
 * 由于按钮纹理是预绘制的，此函数执行效率很高。
 *
 * @param sdlRenderer SDL 渲染器
 */
void gui_render(SDL_Renderer *sdlRenderer)
{
    SDL_RenderCopy(sdlRenderer, sdlTexture, &srcrect, &dstrect);
}

/* 外部函数声明 - 刷新屏幕请求 */
void LavaNeedRefresh(void);

/**
 * @brief 根据触摸坐标获取对应的按键码
 *
 * 检查触摸点是否落在某个按钮区域内，
 * 如果是则返回对应的按键码。
 *
 * @param x 触摸点 X 坐标（像素）
 * @param y 触摸点 Y 坐标（像素）
 * @return 对应的按键码，如果不在任何按钮区域则返回 0
 */
static int get_button_key(int x, int y) {
    int i;
    
    /* 检查圆形按钮（A、B、X、Y） */
    for (i = 0; i < 4; i++) {
        /* 使用快速判断：先检查边界框，再判断距离 */
        if (abs(x - circle_buttons[i].x) < circle_buttons[i].r &&
            abs(y - circle_buttons[i].y) < circle_buttons[i].r) {
            return button_val[i];
        }
    }
    
    /* 检查矩形按钮（方向键、L1/R1、Select/Start） */
    for (i = 0; i < 8; i++) {
        if (x > rect_buttons[i].x0 && x < rect_buttons[i].x1 && y > rect_buttons[i].y0 &&
            y < rect_buttons[i].y1) {
            return button_val[i + 4];
        }
    }
    
    return 0;
}

/**
 * @brief 处理触摸事件
 *
 * 处理 SDL 触摸事件，将触摸操作转换为虚拟按键输入。
 * 支持多点触控，每个触控点独立追踪。
 *
 * @param e SDL 事件指针
 * @return 触摸对应的按键码，如果不是按钮区域则返回 0
 *
 * 工作流程：
 * 1. 触摸按下（SDL_FINGERDOWN）：
 *    - 检测触摸点是否在按钮区域内
 *    - 如果是，记录触控点绑定的按键
 *    - 返回按键码（用于触发按键按下事件）
 *
 * 2. 触摸释放（SDL_FINGERUP）：
 *    - 检查该触控点之前是否按下了按钮
 *    - 如果是，返回之前绑定的按键码（用于触发按键释放事件）
 *    - 清除触控点状态
 */
int gui_finger(SDL_Event* e) {
    long fid = e->tfinger.fingerId;
    
    /* 安全检查：确保 GUI 已初始化且触控点 ID 合法 */
    if (!gUISurface || fid >= MAX_FINGER) {
        return 0;
    }
    
    /* 将归一化坐标转换为像素坐标 */
    int x = (int) (e->tfinger.x * vdc.width);
    int y = (int) (e->tfinger.y * vdc.height);
    
    /* 调试日志输出 */
    mylog("FINGER: %d %d %d %d", e->tfinger.fingerId, x, y, e->type == SDL_FINGERDOWN);
    
    /* 处理触摸按下事件 */
    if (e->tfinger.type == SDL_FINGERDOWN) {
        int key = get_button_key(x, y);
        if (key) {
            /* 记录该触控点绑定的按键和按下状态 */
            fingers[fid].key = key;
            fingers[fid].down = 1;
            return key;
        }
    } 
    /* 处理触摸释放事件 */
    else if (e->tfinger.type == SDL_FINGERUP) {
        int key = 0;
        if (fingers[fid].down) {
            key = fingers[fid].key;
        }
        /* 清除触控点状态 */
        fingers[fid].down = 0;
        fingers[fid].key = 0;
        return key;
    }
    
    /* 以下代码可用于调试：在触摸位置绘制点
     * vw_SetFgColor(&vdc,RGBA(255,0,0,255));
     * vw_DrawPixel(&vdc,x,y);
     * gui_update_texture(gRenderer);
     * LavaNeedRefresh();
     */
    return 0;
}