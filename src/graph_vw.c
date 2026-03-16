/*
 * graph_vw.c - 虚拟设备上下文图形库实现
 * 
 * 从 Lvm-linux 移植，为 Lc-linux 提供高级图形功能
 */

#include "graph_vw.h"
#include <stdlib.h>
#include <string.h>

/* 外部字体数据 (在 font.c 中定义) */
extern const unsigned char *ascii8;
extern const unsigned char *gbfont16;

/* 字体 DC (用于文本渲染) */
#define MAX_FONT_SIZE 32
static VDC FontDc;
static uint32_t FontMem[MAX_FONT_SIZE * MAX_FONT_SIZE];

/* ============== 内部辅助宏 ============== */

#define DC_ADDORGX(x)   ((x) += dc->org_x)
#define DC_ADDORGY(y)   ((y) += dc->org_y)
#define DC_ADDORGXS(x)  ((x) += dcs->org_x)
#define DC_ADDORGYS(y)  ((y) += dcs->org_y)
#define DC_ADDORG(x, y) do { DC_ADDORGX(x); DC_ADDORGY(y); } while(0)
#define DC_ADDORGS(x, y) do { DC_ADDORGXS(x); DC_ADDORGYS(y); } while(0)

/* 32位填充 */
static void wmemset(uint32_t *p, uint32_t t, int size)
{
    while (size-- > 0) {
        *p++ = t;
    }
}

/* ============== VDC 初始化与管理 ============== */

static void FontDcInit(void)
{
    memset(&FontDc, 0, sizeof(VDC));
    FontDc.clip.x1 = MAX_FONT_SIZE - 1;
    FontDc.clip.y1 = MAX_FONT_SIZE - 1;
    FontDc.width = MAX_FONT_SIZE;
    FontDc.mem = FontMem;
}

void vw_Init(void)
{
    FontDcInit();
}

VDC* vw_CreateVDC(int width, int height)
{
    VDC *dc = (VDC*)calloc(1, sizeof(VDC));
    if (!dc) return NULL;
    
    dc->mem = (uint32_t*)malloc(width * height * sizeof(uint32_t));
    if (!dc->mem) {
        free(dc);
        return NULL;
    }
    
    dc->width = width;
    dc->height = height;
    dc->depth = 32;
    dc->clip.x1 = width - 1;
    dc->clip.y1 = height - 1;
    dc->fgcolor = COLOR_WHITE;
    dc->bgcolor = COLOR_BLACK;
    dc->draw_mode = DRAW_COPY;
    
    /* 初始化缓冲区为背景色 */
    wmemset(dc->mem, dc->bgcolor, width * height);
    
    return dc;
}

void vw_DestroyVDC(VDC *dc)
{
    if (dc) {
        if (dc->mem) free(dc->mem);
        free(dc);
    }
}

/* ============== 坐标变换 ============== */

void vw_SetOrg(VDC *dc, int x, int y)
{
    dc->org_x = x;
    dc->org_y = y;
}

void vw_SetArea(VDC *dc, int x0, int y0, int x1, int y1)
{
    int t;
    
    if (y0 > y1) { t = y0; y0 = y1; y1 = t; }
    if (x0 > x1) { t = x0; x0 = x1; x1 = t; }
    
    dc->org_x = x0;
    dc->org_y = y0;
    
    if (x1 < 0 || x0 >= dc->width || y1 < 0 || y0 >= dc->height) {
        dc->clip.x0 = dc->clip.x1 = dc->clip.y0 = dc->clip.y1 = 0;
        return;
    }
    
    if (x0 < 0) x0 = 0;
    if (x1 >= dc->width) x1 = dc->width - 1;
    if (y0 < 0) y0 = 0;
    if (y1 >= dc->height) y1 = dc->height - 1;
    
    dc->clip.x0 = x0;
    dc->clip.x1 = x1;
    dc->clip.y0 = y0;
    dc->clip.y1 = y1;
}

/* ============== 颜色设置 ============== */

uint32_t vw_SetFgColor(VDC *dc, uint32_t color)
{
    uint32_t t = dc->fgcolor;
    dc->fgcolor = color;
    return t;
}

uint32_t vw_SetBgColor(VDC *dc, uint32_t color)
{
    uint32_t t = dc->bgcolor;
    dc->bgcolor = color;
    return t;
}

uint32_t vw_SetKeyColor(VDC *dc, uint32_t color)
{
    uint32_t t = dc->keycolor;
    dc->keycolor = color;
    return t;
}

void vw_SetDrawMode(VDC *dc, int mode)
{
    dc->draw_mode = mode;
}

void vw_SetFont(VDC *dc, int font)
{
    dc->font = font;
}

/* ============== 基础绘图 ============== */

/* 内部画点函数 (不进行坐标变换) */
static void vw_point_xy(VDC *dc, int x, int y)
{
    uint32_t *pixel;
    int mode;
    
    if (x < dc->clip.x0 || x > dc->clip.x1 ||
        y < dc->clip.y0 || y > dc->clip.y1)
        return;
    
    pixel = &dc->mem[y * dc->width + x];
    mode = dc->draw_mode;
    
    /* 处理 DRAW_NOT 标志 */
    if (mode & DRAW_NOT) {
        mode &= ~DRAW_NOT;
        switch (mode) {
            case DRAW_XOR:
                *pixel ^= dc->fgcolor ^ XOR_COLOR;
                break;
            case DRAW_AND:
                *pixel &= dc->fgcolor ^ XOR_COLOR;
                break;
            case DRAW_OR:
                *pixel |= dc->fgcolor ^ XOR_COLOR;
                break;
            case DRAW_SPRITE:
                if (dc->fgcolor != dc->keycolor)
                    *pixel = dc->fgcolor ^ XOR_COLOR;
                break;
            default:
                *pixel = dc->fgcolor ^ XOR_COLOR;
                break;
        }
    } else {
        switch (mode) {
            case DRAW_XOR:
                *pixel ^= XOR_COLOR;
                break;
            case DRAW_AND:
                *pixel &= dc->fgcolor;
                break;
            case DRAW_OR:
                *pixel |= dc->fgcolor;
                break;
            case DRAW_SPRITE:
                if (dc->fgcolor != dc->keycolor)
                    *pixel = dc->fgcolor;
                break;
            case DRAW_BROKEN:
                if ((x + y) & 1) break;
                /* fall through */
            default:
                *pixel = dc->fgcolor;
                break;
        }
    }
}

void vw_DrawPixel(VDC *dc, int x, int y)
{
    DC_ADDORG(x, y);
    vw_point_xy(dc, x, y);
}

uint32_t vw_GetPixel(VDC *dc, int x, int y)
{
    DC_ADDORG(x, y);
    if (x < dc->clip.x0 || x > dc->clip.x1 ||
        y < dc->clip.y0 || y > dc->clip.y1)
        return 0;
    return dc->mem[y * dc->width + x];
}

/* 内部画垂直线 */
static void vw_vline(VDC *dc, int x, int y0, int y1)
{
    if (y0 < y1) {
        while (y0 <= y1) {
            vw_point_xy(dc, x, y0++);
        }
    } else {
        while (y1 <= y0) {
            vw_point_xy(dc, x, y1++);
        }
    }
}

/* 内部画水平线 (优化版) */
static void vw_hline(VDC *dc, int x0, int x1, int y)
{
    int width, broken_line;
    uint32_t *p;
    
    width = x1 - x0 + 1;
    p = &dc->mem[y * dc->width + x0];
    
    switch (dc->draw_mode) {
        case DRAW_XOR:
            while (width--) {
                *p ^= XOR_COLOR;
                p++;
            }
            break;
        case DRAW_BROKEN:
            broken_line = (x0 + y) & 1;
            while (width--) {
                if (!broken_line)
                    *p = dc->fgcolor;
                p++;
                broken_line ^= 1;
            }
            break;
        default:
            wmemset(p, dc->fgcolor, width);
            break;
    }
}

/* 内部画水平线 (带裁剪检查) */
static void vw_hline_check(VDC *dc, int x0, int x1, int y)
{
    int t;
    
    if (y < dc->clip.y0 || y > dc->clip.y1) return;
    if (x0 > x1) { t = x0; x0 = x1; x1 = t; }
    if (x0 > dc->clip.x1 || x1 < dc->clip.x0) return;
    if (x0 < dc->clip.x0) x0 = dc->clip.x0;
    if (x1 > dc->clip.x1) x1 = dc->clip.x1;
    vw_hline(dc, x0, x1, y);
}

/* Bresenham 画线算法 */
static void vw_line(VDC *dc, int x0, int y0, int x1, int y1)
{
    uint16_t delta_x, delta_y, distance, tt, xerr, yerr;
    int t, incy;
    
    if (x0 == x1) {
        vw_vline(dc, x0, y0, y1);
        return;
    }
    if (y0 == y1) {
        vw_hline_check(dc, x0, x1, y0);
        return;
    }
    if (x1 < x0) {
        t = x0; x0 = x1; x1 = t;
        t = y0; y0 = y1; y1 = t;
    }
    
    delta_x = x1 - x0;
    delta_y = abs(y1 - y0);
    incy = (y1 > y0) ? 1 : -1;
    distance = (delta_x > delta_y) ? delta_x : delta_y;
    
    tt = 0;
    xerr = 0;
    yerr = 0;
    
    for (;;) {
        vw_point_xy(dc, x0, y0);
        xerr += delta_x;
        yerr += delta_y;
        if (xerr >= distance) {
            xerr -= distance;
            x0++;
        }
        if (yerr >= distance) {
            yerr -= distance;
            y0 += incy;
        }
        tt++;
        if (distance < tt) break;
    }
}

void vw_DrawLine(VDC *dc, int x0, int y0, int x1, int y1)
{
    DC_ADDORG(x0, y0);
    DC_ADDORG(x1, y1);
    vw_line(dc, x0, y0, x1, y1);
}

/* ============== 矩形绘图 ============== */

void vw_FillRect(VDC *dc, int x0, int y0, int x1, int y1)
{
    int t;
    
    DC_ADDORG(x0, y0);
    DC_ADDORG(x1, y1);
    
    if (y0 > y1) { t = y0; y0 = y1; y1 = t; }
    if (x0 > x1) { t = x0; x0 = x1; x1 = t; }
    
    if (x0 > dc->clip.x1 || x1 < dc->clip.x0) return;
    if (y0 > dc->clip.y1 || y1 < dc->clip.y0) return;
    
    if (x0 < dc->clip.x0) x0 = dc->clip.x0;
    if (x1 > dc->clip.x1) x1 = dc->clip.x1;
    if (y0 < dc->clip.y0) y0 = dc->clip.y0;
    if (y1 > dc->clip.y1) y1 = dc->clip.y1;
    
    while (y0 <= y1) {
        vw_hline(dc, x0, x1, y0);
        y0++;
    }
}

void vw_DrawRect(VDC *dc, int x0, int y0, int x1, int y1)
{
    DC_ADDORG(x0, y0);
    DC_ADDORG(x1, y1);
    
    vw_hline_check(dc, x0, x1, y0);
    vw_hline_check(dc, x0, x1, y1);
    vw_vline(dc, x0, y0, y1);
    vw_vline(dc, x1, y0, y1);
}

/* 内部清除水平线 (使用背景色) */
static void vw_clearline(VDC *dc, int x0, int x1, int y)
{
    wmemset(&dc->mem[y * dc->width + x0], dc->bgcolor, x1 - x0 + 1);
}

/* 内部清除矩形区域 */
static void vw_clearrect(VDC *dc, int x0, int y0, int x1, int y1)
{
    int t;
    
    if (y0 > y1) { t = y0; y0 = y1; y1 = t; }
    if (x0 > x1) { t = x0; x0 = x1; x1 = t; }
    
    if (x0 > dc->clip.x1 || x1 < dc->clip.x0) return;
    if (y0 > dc->clip.y1 || y1 < dc->clip.y0) return;
    
    if (x0 < dc->clip.x0) x0 = dc->clip.x0;
    if (x1 > dc->clip.x1) x1 = dc->clip.x1;
    if (y0 < dc->clip.y0) y0 = dc->clip.y0;
    if (y1 > dc->clip.y1) y1 = dc->clip.y1;
    
    while (y0 <= y1) {
        vw_clearline(dc, x0, x1, y0);
        y0++;
    }
}

void vw_ClearRect(VDC *dc, int x0, int y0, int x1, int y1)
{
    DC_ADDORG(x0, y0);
    DC_ADDORG(x1, y1);
    vw_clearrect(dc, x0, y0, x1, y1);
}

void vw_ClearArea(VDC *dc)
{
    int x0 = dc->clip.x0;
    int y0 = dc->clip.y0;
    int x1 = dc->clip.x1;
    int y1 = dc->clip.y1;
    
    while (y0 <= y1) {
        vw_clearline(dc, x0, x1, y0);
        y0++;
    }
}

/* ============== 圆形绘图 ============== */

void vw_FillCircle(VDC *dc, int x0, int y0, int r)
{
    int i;
    int imax = r * 707 / 1000 + 1;
    int sqmax = r * r + r / 2;
    int x = r;
    
    DC_ADDORG(x0, y0);
    vw_hline_check(dc, x0 - r, x0 + r, y0);
    
    for (i = 1; i <= imax; i++) {
        if ((i * i + x * x) > sqmax) {
            if (x > imax) {
                vw_hline_check(dc, x0 - i + 1, x0 + i - 1, y0 + x);
                vw_hline_check(dc, x0 - i + 1, x0 + i - 1, y0 - x);
            }
            x--;
        }
        vw_hline_check(dc, x0 - x, x0 + x, y0 + i);
        vw_hline_check(dc, x0 - x, x0 + x, y0 - i);
    }
}

/* 画8个对称点 */
static void Draw8Point(VDC *dc, int x0, int y0, int xoff, int yoff)
{
    vw_point_xy(dc, x0 + xoff, y0 + yoff);
    vw_point_xy(dc, x0 - xoff, y0 + yoff);
    vw_point_xy(dc, x0 + yoff, y0 + xoff);
    vw_point_xy(dc, x0 + yoff, y0 - xoff);
    if (yoff) {
        vw_point_xy(dc, x0 + xoff, y0 - yoff);
        vw_point_xy(dc, x0 - xoff, y0 - yoff);
        vw_point_xy(dc, x0 - yoff, y0 + xoff);
        vw_point_xy(dc, x0 - yoff, y0 - xoff);
    }
}

void vw_DrawCircle(VDC *dc, int x0, int y0, int r)
{
    int i;
    int imax = r * 707 / 1000 + 1;
    int sqmax = r * r + r / 2;
    int y = r;
    
    DC_ADDORG(x0, y0);
    Draw8Point(dc, x0, y0, r, 0);
    
    for (i = 1; i <= imax; i++) {
        if ((i * i + y * y) > sqmax) {
            Draw8Point(dc, x0, y0, i, y);
            y--;
        }
        Draw8Point(dc, x0, y0, i, y);
    }
}

/* ============== 椭圆绘图 ============== */

void vw_FillEllipse(VDC *dc, int x0, int y0, int rx, int ry)
{
    int OutConst, Sum, SumY;
    int x, y;
    unsigned int _rx = rx;
    unsigned int _ry = ry;
    
    DC_ADDORG(x0, y0);
    OutConst = _rx * _rx * _ry * _ry + (_rx * _rx * _ry >> 1);
    x = rx;
    
    for (y = 0; y <= ry; y++) {
        SumY = (rx * rx) * (y * y);
        while ((Sum = SumY + (ry * ry) * (x * x)),
               (x > 0) && (Sum > OutConst)) {
            x--;
        }
        vw_hline_check(dc, x0 - x, x0 + x, y0 + y);
        if (y) {
            vw_hline_check(dc, x0 - x, x0 + x, y0 - y);
        }
    }
}

/* 画4个对称点 (椭圆用) */
static void vw_put_dot4(VDC *dc, int x0, int y0, int x, int y)
{
    if (x == 0) {
        vw_point_xy(dc, x0, y0 + y);
        vw_point_xy(dc, x0, y0 - y);
    } else if (y == 0) {
        vw_point_xy(dc, x0 + x, y0);
        vw_point_xy(dc, x0 - x, y0);
    } else {
        vw_point_xy(dc, x0 + x, y0 + y);
        vw_point_xy(dc, x0 - x, y0 + y);
        vw_point_xy(dc, x0 + x, y0 - y);
        vw_point_xy(dc, x0 - x, y0 - y);
    }
}

void vw_DrawEllipse(VDC *dc, int x0, int y0, int r1, int r2)
{
    int fxy, fx, fy, incx, incy, temp_x, temp_y;
    uint16_t delta_x, delta_y, distant_a, distant_b, circle_r, dot_start;
    
    DC_ADDORG(x0, y0);
    distant_a = r1;
    distant_b = r2;
    dot_start = 0;
    
    if (distant_a == 0 && distant_b == 0) {
        vw_point_xy(dc, x0, y0);
        return;
    }
    
    circle_r = (distant_a > distant_b) ? distant_a : distant_b;
    incx = -1;
    incy = 1;
    fy = 1;
    fx = 1 - 2 * circle_r;
    fxy = 0;
    delta_x = 0;
    delta_y = 0;
    temp_x = distant_a;
    temp_y = 0;
    
    vw_put_dot4(dc, x0, y0, temp_x, temp_y);
    
    do {
        if (fxy >= 0) {
            delta_x += distant_a;
            if (delta_x >= circle_r) {
                temp_x += incx;
                delta_x -= circle_r;
                if (temp_x + 1 != distant_a)
                    vw_put_dot4(dc, x0, y0, temp_x, temp_y);
            }
            fxy -= abs(fx);
            fx += 2;
            if (fx < 0 || fx >= 3) continue;
            incy = -incy;
            fy = -fy + 2;
            fxy = -fxy;
        } else {
            delta_y += distant_b;
            if (delta_y >= circle_r) {
                delta_y -= circle_r;
                temp_y += incy;
                if ((temp_y == 1 || temp_y == 2) && dot_start == 0) {
                    vw_put_dot4(dc, x0, y0, distant_a, temp_y);
                } else {
                    dot_start = 1;
                    vw_put_dot4(dc, x0, y0, temp_x, temp_y);
                }
            }
            fxy = fxy + abs(fy);
            fy += 2;
            if (fy < 0 || fy > 2) continue;
            incx = -incx;
            fx = -fx + 2;
            fxy = -fxy;
        }
    } while (temp_x);
}

/* ============== 位块传输 ============== */

void vw_BitBlt(VDC *dc, int xd, int yd, int w, int h,
               VDC *dcs, int xs, int ys, int mode)
{
    int x0, y0, x1, y1, ww, ddd, dds;
    uint32_t *ss, *dd, keycolor;
    
    DC_ADDORG(xd, yd);
    DC_ADDORGS(xs, ys);
    
    x0 = xd;
    y0 = yd;
    x1 = x0 + w - 1;
    y1 = y0 + h - 1;
    
    if (w < 1 || x0 > dc->clip.x1 || x1 < dc->clip.x0) return;
    if (h < 1 || y0 > dc->clip.y1 || y1 < dc->clip.y0) return;
    
    if (x0 < dc->clip.x0) x0 = dc->clip.x0;
    if (x1 > dc->clip.x1) x1 = dc->clip.x1;
    if (y0 < dc->clip.y0) y0 = dc->clip.y0;
    if (y1 > dc->clip.y1) y1 = dc->clip.y1;
    
    xs += x0 - xd;
    ys += y0 - yd;
    w = x1 - x0 + 1;
    
    if (mode == DRAW_COPY)
        goto xxx;
    
    ddd = dc->width - w;
    dds = dcs->width - w;
    dd = &dc->mem[y0 * dc->width + x0];
    ss = &dcs->mem[ys * dcs->width + xs];
    
    if (mode & DRAW_NOT) {
        mode &= ~DRAW_NOT;
        switch (mode) {
            case DRAW_XOR:
                while (y0++ <= y1) {
                    ww = w;
                    while (ww--)
                        *dd++ ^= *ss++ ^ XOR_COLOR;
                    dd += ddd;
                    ss += dds;
                }
                break;
            case DRAW_AND:
                while (y0++ <= y1) {
                    ww = w;
                    while (ww--)
                        *dd++ &= *ss++ ^ XOR_COLOR;
                    dd += ddd;
                    ss += dds;
                }
                break;
            case DRAW_OR:
                while (y0++ <= y1) {
                    ww = w;
                    while (ww--)
                        *dd++ |= *ss++ ^ XOR_COLOR;
                    dd += ddd;
                    ss += dds;
                }
                break;
            case DRAW_SPRITE:
                keycolor = dcs->keycolor;
                while (y0++ <= y1) {
                    ww = w;
                    while (ww--) {
                        if (*ss != keycolor)
                            *dd++ = *ss++ ^ XOR_COLOR;
                        else {
                            dd++;
                            ss++;
                        }
                    }
                    dd += ddd;
                    ss += dds;
                }
                break;
            default:
                while (y0++ <= y1) {
                    ww = w;
                    while (ww--)
                        *dd++ = *ss++ ^ XOR_COLOR;
                    dd += ddd;
                    ss += dds;
                }
                break;
        }
    } else {
        switch (mode) {
            case DRAW_XOR:
                while (y0++ <= y1) {
                    ww = w;
                    while (ww--)
                        *dd++ ^= *ss++;
                    dd += ddd;
                    ss += dds;
                }
                break;
            case DRAW_AND:
                while (y0++ <= y1) {
                    ww = w;
                    while (ww--)
                        *dd++ &= *ss++;
                    dd += ddd;
                    ss += dds;
                }
                break;
            case DRAW_OR:
                while (y0++ <= y1) {
                    ww = w;
                    while (ww--)
                        *dd++ |= *ss++;
                    dd += ddd;
                    ss += dds;
                }
                break;
            case DRAW_SPRITE:
                keycolor = dcs->keycolor;
                while (y0++ <= y1) {
                    ww = w;
                    while (ww--) {
                        if (*ss != keycolor)
                            *dd++ = *ss++;
                        else {
                            dd++;
                            ss++;
                        }
                    }
                    dd += ddd;
                    ss += dds;
                }
                break;
            default:
xxx:
                while (y0 <= y1) {
                    memcpy(&dc->mem[y0 * dc->width + x0],
                           &dcs->mem[ys * dcs->width + xs],
                           w << 2);
                    y0++;
                    ys++;
                }
                break;
        }
    }
}

/* ============== 文本输出 ============== */

/* 显示字符到位图缓冲区 */
static void showchar(int x, int y, uint32_t color, const unsigned char *font_data,
                     int size, int w, int h)
{
    int x1, y1, x2, i;
    unsigned char pattern;
    
    x1 = x;
    y1 = y;
    x2 = 0;
    
    while (size--) {
        pattern = *font_data++;
        if (pattern) {
            i = 8;
            while (i--) {
                if (pattern & 1)
                    FontMem[y1 * MAX_FONT_SIZE + x1] = color;
                x2++;
                if (x2 == w) {
                    x1 = x;
                    h--;
                    if (h == 0) return;
                    y1++;
                    x2 = 0;
                } else {
                    x1++;
                }
                pattern >>= 1;
            }
        } else {
            x2 += 8;
            while (x2 >= w) {
                h--;
                if (!h) return;
                y1++;
                x2 -= w;
            }
            x1 = x + x2;
        }
    }
}

/* 获取字体数据 (需要 font.c 支持) */
extern int GetFontData_os(uint16_t c, int font, unsigned char **ppCharData,
                          int *width, int *height);

/* 显示单个字符 */
static void DispFont(VDC *dc, uint16_t c, int x, int y, int mode, int *pw)
{
    uint32_t fgcolor, bgcolor;
    int i, w, h, num, font, hx;
    unsigned char *addr;
    
    fgcolor = dc->fgcolor;
    bgcolor = dc->bgcolor;
    font = dc->font;
    
    if (mode == DRAW_SPRITE || (font & FONT_BORDER)) {
        for (i = 0; i < 0x100; i++) {
            if (i != fgcolor && i != dc->bordercolor) {
                bgcolor = i;
                break;
            }
        }
        FontDc.keycolor = bgcolor;
    }
    
    hx = 16; /* 字体高度 */
    num = GetFontData_os(c, font, &addr, &w, &h);
    
    wmemset(&FontMem[MAX_FONT_SIZE], bgcolor, hx * MAX_FONT_SIZE);
    showchar(1, hx - h + 1, fgcolor, addr, num, w, h);
    
    if (font & FONT_BOLD) {
        showchar(2, hx - h + 1, fgcolor, addr, num, w, h);
        w++;
    }
    *pw = w;
    
    if (font & FONT_UNDERLINE)
        wmemset(&FontMem[(hx - 1) * MAX_FONT_SIZE + 1], fgcolor, w);
    
    vw_BitBlt(dc, x, y, w, hx, &FontDc, 1, 1, mode);
}

/* 从 GB2312 字符串获取 Unicode */
static uint16_t i_GetUniFromGbx(char **ps)
{
    unsigned char *p, c, c2;
    
    p = (unsigned char*)*ps;
    c = *p++;
    if (c == 0)
        return 0;
    if (c < 0x80) {
        (*ps)++;
        return c;
    }
    c2 = *p++;
    if (c >= 0xa1 && c <= 0xfe && c2 >= 0xa1 && c2 <= 0xfe) {
        (*ps) += 2;
        return (c << 8) | c2;
    }
    
    (*ps)++;
    return '?';
}

void vw_TextOut(VDC *dc, int font_x, int font_y, char *p, int num, int mode)
{
    char *pe;
    int w;
    
    DC_ADDORG(font_x, font_y);
    if (num >= 0)
        pe = p + num;
    else
        pe = (char*)-1;
    
    while (*p && p < pe) {
        if (font_x > dc->clip.x1) break;
        DispFont(dc, i_GetUniFromGbx(&p), font_x, font_y, mode, &w);
        font_x += w;
    }
}
