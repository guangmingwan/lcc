/**
 * @file lcd.c
 * @brief LCD/显示模块 - 调色板管理与屏幕缩放算法
 *
 * 本文件实现了 LavaX 虚拟机的 LCD 显示相关功能，主要包括：
 *
 * 1. **调色板管理**
 *    - 支持 2 色（黑白/黑绿）、16 色（灰度）、256 色（彩色）三种模式
 *    - 提供调色板的初始化、设置和动态修改功能
 *    - 将 RGB 调色板转换为 SDL 所需的像素格式
 *
 * 2. **屏幕缩放算法**
 *    - ScaleX: 通用整数倍缩放，支持任意整数倍放大
 *    - ScaleX_grid: 带网格线的缩放，模拟老式 LCD 显示效果
 *    - Scale4X: 4 倍专用优化缩放算法
 *    - Scale2X: 2 倍专用优化缩放算法
 *
 * 3. **屏幕刷新**
 *    - DmaRefresh: 将虚拟屏幕缓冲区内容渲染到 SDL 窗口
 *    - 根据窗口大小自动选择合适的缩放算法
 *
 * 该模块是虚拟机图形输出的核心，负责将 LavaX 程序的绘图结果
 * 正确显示在现代操作系统的窗口中。
 *
 * @author LavaX Team
 * @date 2024
 */

#include <SDL2/SDL.h>
#include <string.h>
#include "base.h"
#include "type.h"

/* 外部函数声明：GBK 到 UTF-8 编码转换 */
extern int gb_to_utf8(char* gb, char* utf8);

/* 外部变量声明 */
extern word graph_mode,bgcolor,fgcolor;

/*============================================================================
 * 全局变量定义
 *============================================================================*/

/**
 * @brief 可变的屏幕宽度和高度
 *
 * LavaX 程序可以通过 #width/#height 指令设置虚拟屏幕尺寸。
 * 默认值为 256x16（文本模式初始值）。
 */
int ScreenWidth=256,ScreenHeight=160;

/** @brief 垂直偏移量（用于 DMA 传输） */
int voff,vcnt;

/**
 * @brief 屏幕缓冲区
 *
 * 存储虚拟屏幕的像素数据，使用 u32 数组以支持 32 位对齐访问。
 * 大小为 LCD_WIDTH * LCD_HEIGHT * 2 / 4 个 u32 元素。
 */
u32 ScreenBuffer[LCD_WIDTH*LCD_HEIGHT*2/4];

/**
 * @brief 位图数据指针
 *
 * 指向 ScreenBuffer 的字节级访问指针，用于逐像素读写。
 */
byte *BmpData=(byte*)ScreenBuffer;

/**
 * @brief 灰度模式标志
 *
 * 当 GRAY 非零时，2 色模式使用黑白配色；
 * 当 GRAY 为零时，2 色模式使用黑绿配色（文曲星风格）。
 */
byte GRAY=0;

/**
 * @brief 网格显示标志
 *
 * 当 use_grid 非零且图形模式为 1 时，在缩放显示时添加网格线，
 * 模拟老式 LCD 显示器的像素间隔效果。
 */
byte use_grid=1;

/**
 * @brief 缩放倍数
 *
 * 控制虚拟屏幕到实际窗口的缩放比例。
 */
static byte ZOOM=1;

/**
 * @brief 清屏请求计数
 *
 * 当 need_clean > 0 时，在下次刷新时清除 SDL 窗口表面。
 */
static byte need_clean=0;

/**
 * @brief 背景位置和缩放参数
 *
 * 用于自定义显示位置和缩放，支持非居中显示。
 */
static int bg_x, bg_y, bg_scale;

/*============================================================================
 * 调色板相关变量
 *============================================================================*/

#if PIXEL_SIZE != 1
/**
 * @brief SDL 像素格式调色板
 *
 * 存储转换后的调色板颜色值，格式由 PIXEL_SIZE 决定：
 * - PIXEL_SIZE == 2: RGB565 格式（16 位色）
 * - PIXEL_SIZE == 4: RGB888 格式（32 位色）
 *
 * 该调色板用于快速将 8 位索引色转换为显示颜色。
 */
static PIXEL_TYPE pal[256];
#endif

/**
 * @brief RGB888 格式调色板
 *
 * 存储标准的 RGB 三字节颜色值，共 256 * 3 字节。
 * 每 3 字节为一组，顺序为 R、G、B。
 */
static byte palette[256*3];

/**
 * @brief 调色板变更标志
 *
 * 当调色板被修改后设置为 1，触发 SDL 调色板重新计算。
 */
static byte palette_change;

/**
 * @brief 系统预设调色板
 *
 * 包含几种预设的 2 色模式调色板：
 * - [0-5]: KEY 调色板（按键提示）
 * - [6-11]: MESS 调色板（消息显示）
 * - [12-17]: 黑绿 2 色（文曲星风格）
 * - [18-23]: 黑白 2 色
 */
const static byte syspalette[]={
    0x00,0x00,0x00,0xbf,0xbf,0xbf, //KEY调色
    0x00,0x00,0x00,0x00,0xff,0x00, //MESS调色
    173,193,173,0x00,0x00,0x00,    //黑绿2色（文曲星风格）
    0xff,0xff,0xff,0x00,0x00,0x00  //黑白2色
};

/**
 * @brief 9 级灰度查找表
 *
 * 用于 256 色模式下的绿色通道量化，提供 9 级灰度值。
 */
const byte lv9[]={0,0x20,0x40,0x60,0x80,0xa0,0xc0,0xe0,0xff};

/**
 * @brief 5 级灰度查找表
 *
 * 用于 256 色模式下的红色和蓝色通道量化，提供 5 级灰度值。
 */
const byte lv5[]={0,0x40,0x80,0xc0,0xff};

/*============================================================================
 * 调色板管理函数
 *============================================================================*/

/**
 * @brief 设置缩放倍数
 *
 * 更新全局缩放倍数，影响后续屏幕刷新时的缩放算法。
 *
 * @param v 新的缩放倍数
 */
void SetZoom(byte v)
{
	ZOOM=v;
}

/**
 * @brief 标记调色板需要更新
 *
 * 当调色板颜色被修改后调用此函数，设置变更标志。
 * 下次调用 SetSDLPalette() 时会重新计算 SDL 调色板。
 */
void calcPalette()
{
	palette_change = 1;
}

/**
 * @brief 将 RGB 调色板转换为 SDL 像素格式
 *
 * 根据 PIXEL_SIZE 将 RGB888 格式的调色板转换为 SDL 所需的像素格式：
 * - PIXEL_SIZE == 2: 转换为 RGB565 格式（5-6-5 位分布）
 * - PIXEL_SIZE == 4: 保持 RGB888 格式
 *
 * 仅在 palette_change 标志为真时执行转换，避免不必要的计算。
 */
void SetSDLPalette()
{
	if (palette_change) {
		int i;
		int k = 0;
		palette_change = 0;
        for (i = 0; i < 256; i++) {
        #if PIXEL_SIZE == 2
            /* RGB565 格式：R 取高 5 位，G 取高 6 位，B 取高 5 位 */
            pal[i] = (palette[k] >> 3) | (palette[k+1] >> 2) << 5 | (palette[k+2] >> 3) << 11;
        #else
            /* RGB888 格式：直接组装为 32 位像素值 */
            pal[i] = palette[k] | palette[k+1] << 8 | palette[k+2] << 16;
        #endif
            k += 3;
        }
	}
}

/**
 * @brief 初始化 2 色模式调色板
 *
 * 设置 2 色模式的调色板，支持两种风格：
 * - 黑白模式（GRAY 非零）：背景白色，前景黑色
 * - 黑绿模式（GRAY 为零）：背景绿色，前景黑色（文曲星风格）
 *
 * 调色板布局：
 * - 颜色 0: 前景色（黑色）
 * - 颜色 1: 背景色（绿色或白色）
 * - 颜色 2: 半亮度前景色（用于抗锯齿等效果）
 * - 颜色 254-255: 透明色（黑色）
 */
void Palette2()
{
    /* 设置透明色（颜色 254 和 255）为黑色 */
    palette[254*3]=palette[254*3+1]=palette[254*3+2]=0;
    palette[255*3]=palette[255*3+1]=palette[255*3+2]=0;

    /* 根据 GRAY 标志选择黑白或黑绿配色 */
    if (GRAY) //黑白变换
        memcpy(palette,syspalette+18,6);  /* 使用黑白配色 */
    else
        memcpy(palette,syspalette+12,6);  /* 使用黑绿配色 */

    /* 设置颜色 2 为半亮度前景色 */
    palette[2*3]=syspalette[12]*1/2;
    palette[2*3+1]=syspalette[13]*1/2;
    palette[2*3+2]=syspalette[14]*1/2;

    calcPalette();
}

/**
 * @brief 初始化 16 色灰度模式调色板
 *
 * 设置 16 色模式的灰度调色板。
 * 颜色从 0（白色）到 15（黑色）线性分布，形成 16 级灰度。
 *
 * 调色板布局：
 * - 颜色 0-15: 16 级灰度，从白到黑
 * - 颜色 254-255: 透明色（黑色）
 */
void Palette16()
{
	int i;

    /* 设置透明色为黑色 */
	palette[254*3]=palette[254*3+1]=palette[254*3+2]=0;
	palette[255*3]=palette[255*3+1]=palette[255*3+2]=0;

    /* 设置 16 级灰度，从白到黑 */
	for (i=0;i<16;i++) {
		palette[i*3]=palette[i*3+1]=palette[i*3+2]=(15-i)*0x11;
	}
	calcPalette();
}

/**
 * @brief 初始化 256 色模式调色板
 *
 * 设置 256 色模式的彩色调色板。
 * 使用 RGB 各通道的量化级别组合产生 225 种颜色：
 * - 红色：5 级 (0, 64, 128, 192, 255)
 * - 绿色：9 级 (0, 32, 64, 96, 128, 160, 192, 224, 255)
 * - 蓝色：5 级 (0, 64, 128, 192, 255)
 *
 * 共 5 * 9 * 5 = 225 种颜色，索引 16-240。
 *
 * 调色板布局：
 * - 颜色 0: 黑色
 * - 颜色 1-15: 保留
 * - 颜色 16-240: 225 种彩色
 * - 颜色 241-253: 保留
 * - 颜色 254: 透明色（黑色）
 * - 颜色 255: 白色
 */
void Palette256()
{
	int i;

    /* 设置颜色 0 和透明色 */
	palette[0]=palette[1]=palette[2]=0;
	palette[254*3]=palette[254*3+1]=palette[254*3+2]=0;
	palette[255*3]=palette[255*3+1]=palette[255*3+2]=255;

    /* 生成 225 种颜色（5 级红 * 9 级绿 * 5 级蓝） */
	for (i=0;i<225;i++) {
		palette[i*3+48]=lv5[(i/5)%5];   /* 蓝色通道 */
		palette[i*3+49]=lv9[i/25];      /* 绿色通道 */
		palette[i*3+50]=lv5[i%5];       /* 红色通道 */
	}
	calcPalette();
}

/**
 * @brief 根据图形模式设置调色板
 *
 * 根据 graph_mode 的值选择并初始化对应的调色板：
 * - graph_mode == 4: 16 色灰度模式
 * - graph_mode == 8: 256 色彩色模式
 * - 其他: 2 色模式
 *
 * 同时设置颜色 255 为黑色（用于光标等特殊用途）。
 */
void SetPalette()
{
	palette[255*3]=palette[255*3+1]=palette[255*3+2]=0;
	if (graph_mode==4) Palette16();
	else if (graph_mode==8) Palette256();
	else Palette2();
}

/**
 * @brief LavaX 程序调用：设置调色板颜色
 *
 * 由 LavaX 程序调用的系统函数，用于动态修改调色板。
 * 从指定地址读取 RGB 颜色值，设置到指定范围的调色板条目。
 *
 * 注意：LavaX 中的颜色顺序为 BGR，本函数会将其转换为 RGB。
 *
 * @param from 起始调色板索引（0-255）
 * @param num 要设置的调色板条目数量
 * @param addr 颜色数据地址，格式为 B0,G0,R0,0,B1,G1,R1,0,...（每颜色 4 字节）
 */
void lav_setpalette(byte from,int num,byte *addr)
{
	int i;
	byte R,G,B;

	for (i=from;i<from+num;i++) {
		R=*addr++;
		G=*addr++;
		B=*addr++;
		addr++;  /* 跳过第 4 字节（保留或 alpha） */

        /* 注意：这里 R 和 B 的值被交换，实现 BGR 到 RGB 的转换 */
		palette[i*3]=B;
		palette[i*3+1]=G;
		palette[i*3+2]=R;
	}
	calcPalette();
}

/*============================================================================
 * 屏幕缓冲区操作函数
 *============================================================================*/

/**
 * @brief 清除虚拟屏幕缓冲区
 *
 * 将屏幕缓冲区清空为初始状态：
 * - 256 色模式：清零（黑色）
 * - 其他模式：填充 255（白色或背景色）
 *
 * 设置 need_clean 标志，在下次刷新时同时清除 SDL 窗口。
 */
void ClearNdsScreen()
{
	if (graph_mode==8) {
		memset(BmpData,0,LCD_WIDTH*LCD_HEIGHT*2);
	} else {
		memset(BmpData,255,LCD_WIDTH*LCD_HEIGHT*2);
	}
	need_clean = 1;
}

/*============================================================================
 * 缩放算法宏定义
 *============================================================================*/

/**
 * @brief 填充内存宏（单像素多次写入）
 *
 * 将同一个像素值重复写入目标内存 n 次。
 * 用于缩放时水平方向像素复制。
 *
 * @param c 要填充的像素值
 * @param n 填充次数
 */
#define WMEMSET(c,n) \
    t = n; \
    do { \
        *p++ = c; \
    } while (--t)

/**
 * @brief 填充内存宏（使用 p2 指针）
 *
 * 与 WMEMSET 类似，但使用 p2 指针，用于网格线的垂直填充。
 *
 * @param c 要填充的像素值
 * @param n 填充次数
 */
#define WMEMSET2(c,n) \
    t = n; \
    do { \
        *p2++ = c; \
    } while (--t)

/*============================================================================
 * 缩放算法实现
 *============================================================================*/

/**
 * @brief 通用整数倍缩放算法
 *
 * 将虚拟屏幕内容以指定倍数放大显示到 SDL 窗口。
 * 支持任意整数倍的缩放，采用简单的像素复制方法。
 *
 * 算法原理：
 * 1. 对于每个源像素，水平方向复制 multiple 次
 * 2. 然后整行垂直复制 multiple 次
 * 3. 形成多个 multiple x multiple 的像素块
 *
 * 显示位置：
 * - 如果 bg_scale 非零，使用自定义位置 (bg_x, bg_y)
 * - 否则居中显示
 *
 * @param gScreenSurface SDL 窗口表面
 * @param multiple 缩放倍数
 */
void ScaleX(SDL_Surface* gScreenSurface, int multiple)
{
    int disp_w = ScreenWidth;
    int disp_h = ScreenHeight;
    int w = gScreenSurface->w;
    int h = gScreenSurface->h;
    int pitch = gScreenSurface->pitch;
    int pitch_points = gScreenSurface->pitch / PIXEL_SIZE;
    byte* g = BmpData;
    PIXEL_TYPE* p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * bg_y) + bg_x;
    PIXEL_TYPE* p;
    PIXEL_TYPE* p1;
    int y, x, t;

    /* 确定显示起始位置 */
    if (bg_scale) {
        p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * bg_y) + bg_x;
    }
    else {
        /* 居中显示：计算左上角位置 */
        p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * ((h - disp_h * multiple) / 2)) + (w - disp_w * multiple) / 2;
    }

    /* 逐行处理 */
    for (y = 0; y < disp_h; y++) {
        x = disp_w;
        p = p0;

        /* 水平方向：每个像素复制 multiple 次 */
        do {
            PIXEL_TYPE  c = PAL(*g++);
            WMEMSET(c, multiple);
        } while (--x);

        /* 垂直方向：复制当前行 multiple - 1 次 */
        p1 = p0 + pitch_points;
        for (t = 1; t < multiple; t++) {
            memcpy(p1, p0, disp_w * multiple * PIXEL_SIZE);
            p1 += pitch_points;
        }
        p0 = p1;

        /* 跳到下一行源数据 */
        g += LCD_WIDTH - disp_w;
    }
}

/**
 * @brief 计算网格线颜色
 *
 * 根据缩放倍数计算网格线的颜色值。
 * 网格线颜色是背景色的淡化版本，用于模拟老式 LCD 的像素间隔效果。
 *
 * 混合公式：
 * grid_color = (fg_color * (8 - multiple) + bg_color * multiple) / 8
 *
 * 较大的缩放倍数会产生更深的网格线。
 *
 * @param grid 输出数组，存储计算后的网格颜色
 * @param multiple 缩放倍数（最大限制为 6）
 */
static void calc_grid(PIXEL_TYPE* grid, int multiple)
{
    u32 c0, c1, c2;
    if (multiple > 6) multiple = 6;

    /* 提取颜色分量（RGB565 格式） */
    c0 = (PAL(0) & 0xf81f) | ((PAL(0) & 0x7e0) << 16);  /* 背景色 */
    c1 = (PAL(1) & 0xf81f) | ((PAL(1) & 0x7e0) << 16);  /* 前景色 */

    /* 混合计算 */
    c2 = (c1 * (8 - multiple) + c0 * (multiple)) >> 3;

    /* 存储结果 */
    grid[0] = PAL(0);  /* 背景网格色 */
    grid[1] = (c2 & 0xf81f) | ((c2 >> 16) & 0x7e0);  /* 前景网格色 */
}

/**
 * @brief 带网格线的缩放算法
 *
 * 与 ScaleX 类似，但在像素之间添加网格线，
 * 模拟老式单色 LCD 显示器的视觉效果（如文曲星屏幕）。
 *
 * 算法特点：
 * - 每个像素块周围添加一条网格线
 * - 网格线颜色根据缩放倍数自动计算
 * - 仅在图形模式为 1（单色模式）时使用
 *
 * @param gScreenSurface SDL 窗口表面
 * @param multiple 缩放倍数
 */
void ScaleX_grid(SDL_Surface* gScreenSurface, int multiple)
{
    int disp_w = ScreenWidth;
    int disp_h = ScreenHeight;
    int w = gScreenSurface->w;
    int h = gScreenSurface->h;
    int pitch = gScreenSurface->pitch;
    int pitch_points = gScreenSurface->pitch / PIXEL_SIZE;
    byte* g = BmpData;
    PIXEL_TYPE* p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * bg_y) + bg_x;
    PIXEL_TYPE* p;
    PIXEL_TYPE* p1;
    PIXEL_TYPE* p2;
    PIXEL_TYPE grid[2];
    int y, x, t;
    int pad;
    byte color_id;

    /* 计算网格线颜色 */
    calc_grid(grid, multiple);
    pad = pitch_points * (multiple - 1) - multiple;

    /* 确定显示起始位置 */
    if (bg_scale) {
        p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * bg_y) + bg_x;
    }
    else {
        p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * ((h - disp_h * multiple) / 2)) + (w - disp_w * multiple) / 2;
    }

    /* 逐行处理 */
    for (y = 0; y < disp_h; y++) {
        x = disp_w;
        p = p0;

        /* 水平方向：像素 + 网格线 */
        do {
            PIXEL_TYPE  c,cg;
            color_id = *g++;
            c = PAL(color_id);

            /* 填充像素主体 */
            WMEMSET(c, multiple - 1);

            /* 填充网格线（最后一个像素列） */
            cg = grid[color_id];
            *p++ = cg;
            p2 = p + pad;
            WMEMSET2(cg, multiple);
        } while (--x);

        /* 垂直方向：复制行（跳过最后一行作为网格线） */
        p1 = p0 + pitch_points;
        for (t = 1; t < multiple - 1; t++) {
            memcpy(p1, p0, disp_w * multiple * PIXEL_SIZE);
            p1 += pitch_points;
        }

        /* 最后一行作为网格线（背景色） */
        //my_wmemset(p1, grid[0], disp_w * multiple);
        p1 += pitch_points;
        p0 = p1;

        /* 跳到下一行源数据 */
        g += LCD_WIDTH - disp_w;
    }
}

/**
 * @brief 4 倍专用优化缩放算法
 *
 * 针对 4 倍缩放优化的专用算法，比通用 ScaleX 更高效。
 * 支持两种模式：
 * - 网格模式：在单色模式下添加网格线效果
 * - 普通模式：简单像素复制
 *
 * 算法优化：
 * - 使用 32 位内存访问减少写入次数
 * - 针对不同 PIXEL_SIZE 分别优化
 *
 * @param gScreenSurface SDL 窗口表面
 */
void Scale4X(SDL_Surface* gScreenSurface)
{
    int disp_w = ScreenWidth;
    int disp_h = ScreenHeight;
    int w = gScreenSurface->w;
    int h = gScreenSurface->h;
	int pitch = gScreenSurface->pitch;
	int pitch3 = pitch * 3;  /* 3 倍行间距，用于快速定位第 4 行 */
	register byte* p = (byte*)gScreenSurface->pixels + pitch * ((h - disp_h * 4) / 2) + (w - disp_w * 4) / 2 * PIXEL_SIZE;
	byte* g = BmpData;
	int y, x;

    /* 单色模式 + 网格效果 */
	if (graph_mode == 1 && use_grid) {
		for (y = 0; y < disp_h; y++) {
			x = disp_w;
            do {
				register u32 c1 = *g++ & 1;  /* 提取最低位：0 或 1 */
                register u32 c0 = PAL(c1 << 1);  /* 背景色 */
            #if PIXEL_SIZE != 1
                c1 = PAL(c1);  /* 前景色 */
            #endif

            /* 根据像素大小使用不同的填充策略 */
            #if PIXEL_SIZE == 1
                /* 8 位像素：将 4 个像素打包为 32 位写入 */
					c1 = c1 | c1 << 8 | c1 <<16 | c0 << 24;
                c0 |= c0 << 8;
                c0 |= c0 << 16;
                *(u32*)p = c1;
					*(u32*)(p + pitch) = c1;
					*(u32*)(p + (pitch << 1)) = c1;
					*(u32*)(p + pitch3) = c0;  /* 第 4 行为背景色网格 */
					p += 4;
            #elif  PIXEL_SIZE == 2
                /* 16 位像素：每次写入 2 个像素 */
                c0 |= c0 << 16; /* c0, c0 */
                c1 |= c1 << 16; /* c1, c1 */
                *(u32*)p = c1;
					*(u32*)(p + pitch) = c1;
					*(u32*)(p + (pitch << 1)) = c1;
					*(u32*)(p + pitch3) = c0;
					p += 4;
                c1 = c1 >> 16 | c0 << 16;
                *(u32*)p = c1;
					*(u32*)(p + pitch) = c1;
					*(u32*)(p + (pitch << 1)) = c1;
					*(u32*)(p + pitch3) = c0;
					p += 4;
            #else
                /* 32 位像素：逐像素写入 */
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c0; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c0; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c0; p += 4;
                *(u32*)p = c0; *(u32*)(p + pitch) = c0; *(u32*)(p + (pitch << 1)) = c0; *(u32*)(p + pitch3) = c0; p += 4;
            #endif
			} while (--x);
            p = p - disp_w * (PIXEL_SIZE << 2) + (pitch << 2);  /* 移动到下一行起始位置 */
            g += LCD_WIDTH - disp_w;  /* 跳过行末填充 */
		}
	} else {
        /* 普通模式：无网格 */
		for (y = 0; y < disp_h; y++) {
            x = disp_w;
            do {
                register u32 c1 = PAL(*g++);
            #if PIXEL_SIZE == 1
                c1 |= c1 << 8;
                c1 |= c1 << 16;
                *(u32*)p = c1;
					*(u32*)(p + pitch) = c1;
					*(u32*)(p + (pitch << 1)) = c1;
					*(u32*)(p + pitch3) = c1;
					p += 4;
            #elif PIXEL_SIZE == 2
                c1 |= c1 << 16;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
            #elif PIXEL_SIZE == 4
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
            #endif
			} while (--x);
            p = p - disp_w * (PIXEL_SIZE << 2) + (pitch << 2);
            g += LCD_WIDTH - disp_w;
		}
	}
}

/**
 * @brief 2 倍专用优化缩放算法
 *
 * 针对 2 倍缩放优化的专用算法。
 * 通过 32 位内存访问优化性能。
 *
 * @param gScreenSurface SDL 窗口表面
 */
void Scale2X(SDL_Surface* gScreenSurface)
{
    int disp_w = ScreenWidth;
    int disp_h = ScreenHeight;
    int w = gScreenSurface->w;
    int h = gScreenSurface->h;
    int pitch = gScreenSurface->pitch;
    byte* g = BmpData;
    byte* p = (byte*)gScreenSurface->pixels + pitch * ((h - disp_h * 2) / 2) + (w - disp_w * 2) / 2 * PIXEL_SIZE;
	int y, x;

#if PIXEL_SIZE == 1
    /* 8 位像素：每次处理 2 个源像素 */
	disp_w >>= 1;
#endif

	for (y = 0; y < disp_h; y++) {
		x = disp_w;
		do {
			u32 c1 = PAL(*g++);
		#if PIXEL_SIZE == 1
            /* 8 位像素：打包 4 个像素为 32 位 */
			c1 |= PAL(*g++) << 16;
			c1 |= c1 << 8;
		#elif PIXEL_SIZE == 2
            /* 16 位像素：打包 2 个像素为 32 位 */
			c1 |= c1 << 16;
		#endif
            /* 写入两行 */
			*(u32*)p = c1;
			*(u32*)(p + pitch) = c1;
			p += 4;
		} while (--x);
		p = p - (disp_w << 2) + (pitch << 1);  /* 移动到下一行起始位置 */
		/* 跳过行末填充 */
#if PIXEL_SIZE == 1
		g += LCD_WIDTH - (disp_w<<1);
#else
		g += LCD_WIDTH - disp_w;
#endif
	}
}

/* 外部变量：根路径 */
extern char RootPath[I_MAX_PATH];

/**
 * @brief 关键色定义（RGB565 格式）
 *
 * 用于透明色检测，颜色值为 (31,0,31)，即品红色。
 */
#define KEY_COLOR ((31<<11)|31)

/*============================================================================
 * 屏幕刷新函数
 *============================================================================*/

/**
 * @brief 刷新屏幕显示
 *
 * 将虚拟屏幕缓冲区（BmpData）的内容渲染到 SDL 窗口。
 * 根据窗口大小自动选择合适的缩放算法：
 *
 * 缩放策略：
 * 1. 窗口大小与虚拟屏幕相同时：直接复制（无缩放）
 * 2. 缩放 >= 5 倍或 = 3 倍：使用通用 ScaleX
 * 3. 缩放 >= 4 倍：使用优化的 Scale4X
 * 4. 缩放 >= 2 倍：使用优化的 Scale2X
 * 5. 单色模式且缩放 > 2 倍：优先使用 ScaleX_grid（带网格效果）
 *
 * 安全检查：
 * - 验证 SDL 表面有效性
 * - 处理屏幕高度过小的情况
 *
 * @param gScreenSurface SDL 窗口表面
 */
void DmaRefresh(SDL_Surface* gScreenSurface)
{
    //dmaCopyWordsAsynch(0,BmpData,BG_GFX+voff,vcnt);
    //无论是dmaCopyWordsAsynch还是dmaCopyWords，若dma时读BmpData，读出数据可能为0，造成绘图不正确
    //下列情况会读BmpData:直接写屏的绘图函数(如:WriteBlock,TextOut)，且操作是and,or,xor之一
    //为避免这种情况,使用效率更低的memcpy(最好判断BmpData确实有变化才做memcpy)
	//memcpy(BG_GFX+voff,BmpData,vcnt);
    int scale_w;
    int scale_h;
    int scale;

	/* 安全检查：验证表面有效性 */
	if (!gScreenSurface || !gScreenSurface->pixels) {
		return;
	}

    /* 处理清屏请求 */
	if (need_clean) {
		--need_clean;
#if PIXEL_SIZE == 1
		memset(gScreenSurface->pixels, 254, gScreenSurface->pitch * gScreenSurface->h);
#else
		memset(gScreenSurface->pixels, 0, gScreenSurface->pitch * gScreenSurface->h);
#endif
	}

    /* 跳过高度过小的屏幕 */
    if (ScreenHeight < 32) {
		return;
	}

    /* 判断是否需要缩放 */
    if (gScreenSurface->w != LCD_WIDTH || gScreenSurface->h != LCD_HEIGHT) {
        /* 计算最佳缩放倍数 */
        scale_w = gScreenSurface->w / ScreenWidth;
        scale_h = gScreenSurface->h / ScreenHeight;
        scale = scale_w < scale_h ? scale_w : scale_h;  /* 取较小值保持比例 */

        /* 选择缩放算法 */
        if (graph_mode == 1 && use_grid && scale > 2) {
            /* 单色模式 + 网格效果 */
            ScaleX_grid(gScreenSurface, scale);
            return;
        }
        if (scale >= 5 || scale == 3) {
            /* 使用通用缩放 */
            ScaleX(gScreenSurface, scale);
            return;
        }
        if (scale >= 4) {
            /* 使用 4 倍优化缩放 */
            Scale4X(gScreenSurface);
            return;
        }
        if (scale >= 2) {
            /* 使用 2 倍优化缩放 */
            Scale2X(gScreenSurface);
            return;
        }
    }

    /* 无缩放：直接复制像素 */
	int pitch = gScreenSurface->pitch;
    int disp_w = ScreenWidth;
    int w = gScreenSurface->w;
    int h = gScreenSurface->h;
    byte* g = BmpData;

    /* 处理虚拟屏幕宽度大于窗口的情况 */
    if (disp_w > w) {
        g += (disp_w - w) / 2;  /* 居中裁剪 */
        disp_w = w;
    }

    /* 计算目标位置（居中） */
    int off = (w - disp_w)  / 2 * PIXEL_SIZE;
    byte* p = (byte*)gScreenSurface->pixels + ((h - ScreenHeight) / 2) * pitch + off;

    /* 逐行复制 */
    int y, x;
    for (y = 0; y < ScreenHeight; y++) {
        for (x = 0; x < disp_w; x++) {
            *(PIXEL_TYPE*)p = PAL(*g++);
            p += PIXEL_SIZE;
        }
        p = p - disp_w  * PIXEL_SIZE + pitch;  /* 移动到下一行 */
        g = g - disp_w  + LCD_WIDTH;  /* 跳到下一行源数据 */
	}
}

/**
 * @brief 设置窗口模式（非 Windows 平台）
 *
 * 根据当前屏幕尺寸和缩放倍数调整窗口大小。
 * 在 Windows 平台此函数为空实现。
 */
void SetWindow()
{
#ifndef _WIN32
	//lavaSetVideoMode(ScreenWidth,ScreenHeight,ZOOM);
#endif
}

/*============================================================================
 * 初始化和任务切换函数
 *============================================================================*/

/**
 * @brief 初始化 256 色图形模式
 *
 * 设置图形模式为 256 色，并初始化默认颜色：
 * - 背景色：0（黑色）
 * - 前景色：255（白色）
 *
 * 同时初始化对应的调色板。
 */
void Color256Init()
{
	graph_mode=8;
	bgcolor=0;
	fgcolor=255;
	SetPalette();
}

/**
 * @brief 保存当前调色板到任务栈
 *
 * 在任务切换时保存当前调色板状态，
 * 以便后续恢复。调色板数据存储在
 * task[task_lev].palette 中。
 */
void Save_Palette()
{
	memcpy(task[task_lev].palette,palette,256*3);
}

/**
 * @brief 从任务栈恢复调色板
 *
 * 在任务切换时恢复之前保存的调色板状态，
 * 并触发调色板重新计算。
 */
void Load_Palette()
{
	memcpy(palette,task[task_lev].palette,256*3);
	calcPalette();
}