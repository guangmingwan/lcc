/*
 * graph_vw.h - 虚拟设备上下文图形库
 * 
 * 从 Lvm-linux 移植，为 Lc-linux 提供高级图形功能
 * - VDC 虚拟设备上下文
 * - 多种绘图模式 (COPY/XOR/AND/OR/SPRITE)
 * - 裁剪区域支持
 * - 椭圆绘制
 * - BitBlt 位块传输
 */

#ifndef GRAPH_VW_H
#define GRAPH_VW_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 矩形结构 */
typedef struct {
    short x0, y0, x1, y1;
} VRECT;

/* 虚拟设备上下文 (Virtual Device Context) */
typedef struct sGraph {
    uint32_t *mem;          /* 像素缓冲区 (BGRA格式) */
    int width;              /* 宽度 */
    int height;             /* 高度 */
    int depth;              /* 色深 (bits) */
    uint32_t font;          /* 字体样式 */
    uint32_t fgcolor;       /* 前景色 */
    uint32_t bgcolor;       /* 背景色 */
    uint32_t keycolor;      /* 透明色 (用于 SPRITE 模式) */
    uint32_t bordercolor;   /* 边框色 */
    int org_x;              /* 原点 X 偏移 */
    int org_y;              /* 原点 Y 偏移 */
    VRECT clip;             /* 裁剪区域 */
    uint16_t draw_mode;     /* 绘图模式 */
} VDC;

/* 绘图模式枚举 */
enum {
    DRAW_COPY = 0,      /* 直接复制 */
    DRAW_BROKEN = 1,    /* 虚线 (隔点绘制) */
    DRAW_XOR = 2,       /* 异或 */
    DRAW_AND = 3,       /* 与 */
    DRAW_OR = 4,        /* 或 */
    DRAW_SPRITE = 5,    /* 透明精灵 (跳过 keycolor) */
    DRAW_NOT = 8        /* 取反标志 (与其他模式组合使用) */
};

/* 字体样式枚举 */
enum {
    FONT_MEDIUM = 0,    /* 中等字体 */
    FONT_SMALL = 1,     /* 小字体 */
    FONT_LARGE = 2,     /* 大字体 */
    FONT_BOLD = 4,      /* 粗体 */
    FONT_ITALIC = 8,    /* 斜体 */
    FONT_UNDERLINE = 16,/* 下划线 */
    FONT_BORDER = 32    /* 边框 */
};

/* 颜色宏 */
#ifdef RGB
#undef RGB
#endif
#define RGB(r, g, b)    ((uint32_t)((b) | ((g) << 8) | ((r) << 16) | 0xFF000000))
#define RGBA(r, g, b, a) ((uint32_t)((b) | ((g) << 8) | ((r) << 16) | ((a) << 24)))
#define COLOR_BLACK     RGB(0, 0, 0)
#define COLOR_WHITE     RGB(255, 255, 255)
#define COLOR_RED       RGB(255, 0, 0)
#define COLOR_GREEN     RGB(0, 255, 0)
#define COLOR_BLUE      RGB(0, 0, 255)
#define COLOR_YELLOW    RGB(255, 255, 0)

/* XOR 操作使用的颜色 */
#define XOR_COLOR       0x00FFFFFF

/* ============== VDC 初始化与管理 ============== */

/* 初始化图形库 (必须在其他函数之前调用) */
void vw_Init(void);

/* 创建 VDC */
VDC* vw_CreateVDC(int width, int height);

/* 销毁 VDC */
void vw_DestroyVDC(VDC *dc);

/* ============== 坐标变换 ============== */

/* 设置绘图原点 */
void vw_SetOrg(VDC *dc, int x, int y);

/* 设置裁剪区域 */
void vw_SetArea(VDC *dc, int x0, int y0, int x1, int y1);

/* ============== 颜色设置 ============== */

/* 设置前景色，返回旧颜色 */
uint32_t vw_SetFgColor(VDC *dc, uint32_t color);

/* 设置背景色，返回旧颜色 */
uint32_t vw_SetBgColor(VDC *dc, uint32_t color);

/* 设置透明色，返回旧颜色 */
uint32_t vw_SetKeyColor(VDC *dc, uint32_t color);

/* 设置绘图模式 */
void vw_SetDrawMode(VDC *dc, int mode);

/* 设置字体样式 */
void vw_SetFont(VDC *dc, int font);

/* ============== 基础绘图 ============== */

/* 画点 */
void vw_DrawPixel(VDC *dc, int x, int y);

/* 获取像素颜色 */
uint32_t vw_GetPixel(VDC *dc, int x, int y);

/* 画线 */
void vw_DrawLine(VDC *dc, int x0, int y0, int x1, int y1);

/* ============== 矩形绘图 ============== */

/* 画矩形边框 */
void vw_DrawRect(VDC *dc, int x0, int y0, int x1, int y1);

/* 填充矩形 */
void vw_FillRect(VDC *dc, int x0, int y0, int x1, int y1);

/* 清除矩形区域 (使用背景色) */
void vw_ClearRect(VDC *dc, int x0, int y0, int x1, int y1);

/* 清除整个区域 */
void vw_ClearArea(VDC *dc);

/* ============== 圆形绘图 ============== */

/* 画圆边框 */
void vw_DrawCircle(VDC *dc, int x0, int y0, int r);

/* 填充圆 */
void vw_FillCircle(VDC *dc, int x0, int y0, int r);

/* ============== 椭圆绘图 ============== */

/* 画椭圆边框 */
void vw_DrawEllipse(VDC *dc, int x0, int y0, int r1, int r2);

/* 填充椭圆 */
void vw_FillEllipse(VDC *dc, int x0, int y0, int rx, int ry);

/* ============== 位块传输 ============== */

/* 位块传输 (Blit) */
void vw_BitBlt(VDC *dc, int xd, int yd, int w, int h, 
               VDC *dcs, int xs, int ys, int mode);

/* ============== 文本输出 ============== */

/* 输出文本 */
void vw_TextOut(VDC *dc, int font_x, int font_y, char *p, int num, int mode);

#ifdef __cplusplus
}
#endif

#endif /* GRAPH_VW_H */
