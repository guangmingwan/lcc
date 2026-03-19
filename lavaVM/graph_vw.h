/**
 * @file graph_vw.h
 * @brief LavaX 虚拟机图形设备上下文（VDC）头文件
 * 
 * 本文件定义了 LavaX 虚拟机的图形系统核心数据结构和函数接口。
 * VDC（Virtual Device Context）是虚拟机的核心图形抽象层，
 * 提供了跨平台的图形绘制功能。
 * 
 * 主要内容包括：
 * - 矩形结构体定义（VRECT）
 * - 图形设备上下文结构体（VDC）
 * - 绘图模式枚举
 * - 字体样式枚举
 * - 颜色宏定义
 * - 图形函数声明
 * 
 * 颜色格式：BGRA（蓝-绿-红-透明度），与 Windows API 位图兼容
 */

/**
 * @struct VRECT
 * @brief 矩形区域结构
 * 
 * 用于定义屏幕上的矩形区域，包含左上角和右下角坐标。
 */
typedef struct
{
    short x0, y0;   /* 矩形左上角坐标 */
    short x1, y1;   /* 矩形右下角坐标 */
} VRECT;

/**
 * @struct sGraph
 * @brief 虚拟设备上下文（VDC）结构
 * 
 * VDC 是图形操作的核心数据结构，包含了绘图所需的所有状态信息。
 * 每个绘图操作都需要一个 VDC 作为目标或源。
 */
typedef struct sGraph {
    unsigned int* mem;          /* 僧像数据指针（BGRA 格式，32位像素） */
    int width, height;          /* 画布宽度和高度（像素） */
    int depth;                  /* 颜色深度（位/像素） */
    
    /* 绘图状态 */
    unsigned int font;          /* 当前字体样式 */
    unsigned int fgcolor;       /* 前景色（绘图颜色） */
    unsigned int bgcolor;       /* 背景色 */
    unsigned int keycolor;      /* 关键色（用于透明处理） */
    unsigned int bordercolor;   /* 边框颜色 */
    
    /* 坐标系统 */
    int org_x, org_y;           /* 原点偏移量 */
    
    /* 裁剪区域 */
    VRECT clip;                 /* 当前裁剪矩形 */
    
    /* 绘图模式 */
    unsigned short draw_mode;   /* 当前绘图模式 */
} VDC;

/**
 * @enum DrawModes
 * @brief 绘图模式枚举
 * 
 * 定义了图形绘制时的像素混合方式。
 * 不同的绘图模式产生不同的视觉效果。
 */
enum
{
	DRAW_COPY,      /* 复制模式：直接覆盖目标像素 */
	DRAW_BROKEN,    /* 断裂模式：虚线绘制 */
	DRAW_XOR,       /* 异或模式：与目标像素进行 XOR 运算，常用于橡皮筋效果 */
	DRAW_AND,       /* 与模式：与目标像素进行 AND 运算 */
	DRAW_OR,        /* 或模式：与目标像素进行 OR 运算 */
	DRAW_SPRITE,    /* 精灵模式：使用关键色进行透明绘制 */
	DRAW_NOT = 8    /* 取反模式：对目标像素取反 */
};

/**
 * @enum FontStyles
 * @brief 字体样式枚举
 * 
 * 定义了文本绘制时可用的字体样式。
 * 多个样式可以使用位或运算（|）组合使用。
 */
enum
{
	FONT_MEDIUM = 0,    /* 中等大小字体（默认） */
	FONT_SMALL = 1,     /* 小字体 */
	FONT_LARGE = 2,     /* 大字体 */
	FONT_BOLD = 4,      /* 粗体 */
	FONT_ITALIC = 8,    /* 斜体 */
	FONT_UNDERLINE = 16, /* 下划线 */
	FONT_BORDER = 32    /* 描边 */
};

/* 取消系统可能定义的 RGB 宏，使用自定义版本 */
#ifdef RGB
#undef RGB
#endif

/**
 * @defgroup ColorMacros 颜色宏定义
 * @{
 */

/**
 * @brief 创建 BGRA 颜色值
 * @param r 红色分量（0-255）
 * @param g 绿色分量（0-255）
 * @param b 蓝色分量（0-255）
 * @return 32位 BGRA 颜色值，Alpha 通道设为 255（不透明）
 * 
 * 颜色格式：0xFFRRGGBB（高位字节为 Alpha，然后是 R、G、B）
 */
#define RGB(r,g,b) ((unsigned char)(b)|((unsigned char)(g)<<8)|((unsigned char)(r)<<16)|0xff000000)

/**
 * @brief 创建 BGRA 颜色值（带透明度）
 * @param r 红色分量（0-255）
 * @param g 绿色分量（0-255）
 * @param b 蓝色分量（0-255）
 * @param a 透明度（0=全透明，255=不透明）
 * @return 32位 BGRA 颜色值
 */
#define RGBA(r,g,b,a) ((unsigned char)(b)|((unsigned char)(g)<<8)|((unsigned char)(r)<<16)|((unsigned char)(a)<<24))

/* 预定义颜色常量 */
#define COLOR_BLACK RGB(0,0,0)         /* 黑色 */
#define COLOR_WHITE RGB(255,255,255)   /* 白色 */
#define COLOR_RED RGB(255,0,0)         /* 红色 */
#define COLOR_GREEN RGB(0,255,0)       /* 绿色 */
#define COLOR_BULE RGB(0,0,255)        /* 蓝色（注：拼写错误应为 BLUE） */
#define COLOR_YELLOW RBG(255,255,0)    /* 黄色（注：宏名拼写错误） */

/** @} */ /* ColorMacros */

/* ==================== 图形函数声明 ==================== */

/**
 * @brief 位块传输
 * @param dc 目标设备上下文
 * @param xd 目标 X 坐标
 * @param yd 目标 Y 坐标
 * @param w 宽度
 * @param h 高度
 * @param dcs 源设备上下文
 * @param xs 源 X 坐标
 * @param ys 源 Y 坐标
 * @param mode 绘图模式
 */
void vw_BitBlt(VDC* dc, int xd, int yd, int w, int h, VDC* dcs, int xs, int ys, int mode);

/**
 * @brief 清除整个区域
 * @param dc 设备上下文
 */
void vw_ClearArea(VDC* dc);

/**
 * @brief 清除指定矩形区域
 * @param dc 设备上下文
 * @param x0 左上角 X 坐标
 * @param y0 左上角 Y 坐标
 * @param x1 右下角 X 坐标
 * @param y1 右下角 Y 坐标
 */
void vw_ClearRect(VDC* dc, int x0, int y0, int x1, int y1);

/**
 * @brief 绘制圆形轮廓
 * @param dc 设备上下文
 * @param x0 圆心 X 坐标
 * @param y0 圆心 Y 坐标
 * @param r 半径
 */
void vw_DrawCircle(VDC* dc, int x0, int y0, int r);

/**
 * @brief 绘制椭圆轮廓
 * @param dc 设备上下文
 * @param x0 中心 X 坐标
 * @param y0 中心 Y 坐标
 * @param r1 水平半径
 * @param r2 垂直半径
 */
void vw_DrawEllipse(VDC* dc, int x0, int y0, int r1, int r2);

/**
 * @brief 绘制直线
 * @param dc 设备上下文
 * @param x0 起点 X 坐标
 * @param y0 起点 Y 坐标
 * @param x1 终点 X 坐标
 * @param y1 终点 Y 坐标
 */
void vw_DrawLine(VDC* dc, int x0, int y0, int x1, int y1);

/**
 * @brief 绘制单个像素点
 * @param dc 设备上下文
 * @param x X 坐标
 * @param y Y 坐标
 */
void vw_DrawPixel(VDC* dc, int x, int y);

/**
 * @brief 绘制矩形轮廓
 * @param dc 设备上下文
 * @param x0 左上角 X 坐标
 * @param y0 左上角 Y 坐标
 * @param x1 右下角 X 坐标
 * @param y1 右下角 Y 坐标
 */
void vw_DrawRect(VDC* dc, int x0, int y0, int x1, int y1);

/**
 * @brief 绘制填充圆形
 * @param dc 设备上下文
 * @param x0 圆心 X 坐标
 * @param y0 圆心 Y 坐标
 * @param r 半径
 */
void vw_FillCircle(VDC* dc, int x0, int y0, int r);

/**
 * @brief 绘制填充椭圆
 * @param dc 设备上下文
 * @param x0 中心 X 坐标
 * @param y0 中心 Y 坐标
 * @param rx 水平半径
 * @param ry 垂直半径
 */
void vw_FillEllipse(VDC* dc, int x0, int y0, int rx, int ry);

/**
 * @brief 绘制填充矩形
 * @param dc 设备上下文
 * @param x0 左上角 X 坐标
 * @param y0 左上角 Y 坐标
 * @param x1 右下角 X 坐标
 * @param y1 右下角 Y 坐标
 */
void vw_FillRect(VDC* dc, int x0, int y0, int x1, int y1);

/**
 * @brief 获取像素颜色
 * @param dc 设备上下文
 * @param x X 坐标
 * @param y Y 坐标
 * @return 像素颜色值（BGRA 格式）
 */
unsigned int vw_GetPixel(VDC* dc, int x, int y);

/**
 * @brief 初始化图形系统
 */
void vw_Init();

/**
 * @brief 设置绘图区域
 * @param dc 设备上下文
 * @param x0 左上角 X 坐标
 * @param y0 左上角 Y 坐标
 * @param x1 右下角 X 坐标
 * @param y1 右下角 Y 坐标
 */
void vw_SetArea(VDC* dc, int x0, int y0, int x1, int y1);

/**
 * @brief 设置背景色
 * @param dc 设备上下文
 * @param color 背景色（BGRA 格式）
 * @return 设置后的颜色值
 */
int vw_SetBgColor(VDC* dc, unsigned int color);

/**
 * @brief 设置绘图模式
 * @param dc 设备上下文
 * @param mode 绘图模式（见 DRAW_* 枚举）
 */
void vw_SetDrawMode(VDC* dc, int mode);

/**
 * @brief 设置前景色
 * @param dc 设备上下文
 * @param color 前景色（BGRA 格式）
 * @return 设置后的颜色值
 */
int vw_SetFgColor(VDC* dc, unsigned int color);

/**
 * @brief 设置字体样式
 * @param dc 设备上下文
 * @param font 字体样式（见 FONT_* 枚举）
 */
void vw_SetFont(VDC* dc, int font);

/**
 * @brief 设置关键色（透明色）
 * @param dc 设备上下文
 * @param color 关键色（BGRA 格式）
 * @return 设置后的颜色值
 */
int vw_SetKeyColor(VDC* dc, unsigned int color);

/**
 * @brief 设置坐标原点
 * @param dc 设备上下文
 * @param x 原点 X 坐标
 * @param y 原点 Y 坐标
 */
void vw_SetOrg(VDC* dc, int x, int y);

/**
 * @brief 输出文本
 * @param dc 设备上下文
 * @param font_x 文本起始 X 坐标（像素）
 * @param font_y 文本起始 Y 坐标（像素）
 * @param p 文本字符串指针
 * @param num 字符数量（-1 表示自动计算）
 * @param mode 绘制模式
 */
void vw_TextOut(VDC* dc, int font_x, int font_y, char* p, int num, int mode);