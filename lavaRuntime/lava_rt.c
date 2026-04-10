/**
 * @file lava_rt.c
 * @brief Lava Runtime 核心实现
 * 
 * 实现运行时上下文管理和 API 封装
 */

#include "lava_rt.h"
#include <stdlib.h>
#include <string.h>

/*============================================================================
 * 外部字体数据（来自 font.c）
 *============================================================================*/

extern const unsigned char lav_font[];
extern int utf8_to_gb(char* utf8, char* gb);

/*============================================================================
 * 内部全局状态
 *============================================================================*/

/** 当前运行时上下文（单例模式） */
static LavaRuntime *g_runtime = NULL;

/** 屏幕 VDC */
static VDC g_screen_vdc = {0};

static int has_high_bit_bytes(const char *str)
{
    const unsigned char *p = (const unsigned char*)str;
    while (*p) {
        if (*p & 0x80) {
            return 1;
        }
        p++;
    }
    return 0;
}

static int is_valid_utf8_string(const char *str)
{
    const unsigned char *p = (const unsigned char*)str;

    while (*p) {
        if (*p < 0x80) {
            p++;
            continue;
        }

        if ((*p & 0xE0) == 0xC0) {
            if (p[1] == 0 || (p[1] & 0xC0) != 0x80) {
                return 0;
            }
            if (*p < 0xC2) {
                return 0;
            }
            p += 2;
            continue;
        }

        if ((*p & 0xF0) == 0xE0) {
            if (p[1] == 0 || p[2] == 0) {
                return 0;
            }
            if ((p[1] & 0xC0) != 0x80 || (p[2] & 0xC0) != 0x80) {
                return 0;
            }
            if (*p == 0xE0 && p[1] < 0xA0) {
                return 0;
            }
            if (*p == 0xED && p[1] >= 0xA0) {
                return 0;
            }
            p += 3;
            continue;
        }

        return 0;
    }

    return 1;
}

/*============================================================================
 * 初始化/销毁
 *============================================================================*/

LavaRuntime* lrt_create(int width, int height, const byte *font_data)
{
    LavaRuntime *rt = (LavaRuntime*)calloc(1, sizeof(LavaRuntime));
    if (!rt) return NULL;
    
    /* 屏幕配置 */
    rt->screen_width = width;
    rt->screen_height = height;
    rt->color_depth = 16;  /* 默认 16 位色 */
    
    /* 分配屏幕 VDC 内存 */
    g_screen_vdc.width = width;
    g_screen_vdc.height = height;
    g_screen_vdc.mem = (u32*)calloc(width * height, sizeof(u32));
    if (!g_screen_vdc.mem) {
        free(rt);
        return NULL;
    }
    
    /* 设置裁剪区域 */
    g_screen_vdc.clip.x0 = 0;
    g_screen_vdc.clip.y0 = 0;
    g_screen_vdc.clip.x1 = width - 1;
    g_screen_vdc.clip.y1 = height - 1;
    
    /* 默认颜色 */
    g_screen_vdc.fgcolor = COLOR_WHITE;
    g_screen_vdc.bgcolor = COLOR_BLACK;
    
    rt->screen_vdc = &g_screen_vdc;
    
    /* 字体数据：若为 NULL 则使用内置字体 */
    if (!font_data) {
        font_data = lav_font;  /* 使用 font.c 中的内置字体 */
    }
    rt->font_data = font_data;
    vw_SetFontData(font_data);
    
    /* 默认调色板（灰度） */
    for (int i = 0; i < 256; i++) {
        rt->palette[i] = RGB(i, i, i);
    }
    
    g_runtime = rt;
    
    /* 初始化图形库 */
    vw_Init();
    
    return rt;
}

void lrt_destroy(LavaRuntime *rt)
{
    if (!rt) return;
    
    if (g_screen_vdc.mem) {
        free(g_screen_vdc.mem);
        g_screen_vdc.mem = NULL;
    }
    
    free(rt);
    g_runtime = NULL;
}

/*============================================================================
 * 图形 API
 *============================================================================*/

VDC* lrt_get_screen(LavaRuntime *rt)
{
    if (!rt) return NULL;
    return (VDC*)rt->screen_vdc;
}

void lrt_set_palette(LavaRuntime *rt, int index, int r, int g, int b)
{
    if (!rt || index < 0 || index >= 256) return;
    rt->palette[index] = RGB(r, g, b);
}

void lrt_set_fgcolor(LavaRuntime *rt, int color)
{
    if (!rt) return;
    VDC *dc = (VDC*)rt->screen_vdc;
    if (dc && color >= 0 && color < 256) {
        dc->fgcolor = rt->palette[color];
        rt->fgcolor = color;
    }
}

void lrt_set_bgcolor(LavaRuntime *rt, int color)
{
    if (!rt) return;
    VDC *dc = (VDC*)rt->screen_vdc;
    if (dc && color >= 0 && color < 256) {
        dc->bgcolor = rt->palette[color];
        rt->bgcolor = color;
    }
}

/*============================================================================
 * LAVA 兼容 API
 *============================================================================*/

void lrt_point(int x, int y, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    
    /* type: 0=背景色, 1=前景色, 2=XOR */
    switch (type) {
        case 0:
            {
                u32 old = dc->fgcolor;
                dc->fgcolor = dc->bgcolor;
                vw_DrawPixel(dc, x, y);
                dc->fgcolor = old;
            }
            break;
        case 2:
            {
                int old = dc->draw_mode;
                dc->draw_mode = DRAW_XOR;
                vw_DrawPixel(dc, x, y);
                dc->draw_mode = old;
            }
            break;
        default:
            vw_DrawPixel(dc, x, y);
    }
}

void lrt_line(int x0, int y0, int x1, int y1, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    
    switch (type) {
        case 0:
            {
                u32 old = dc->fgcolor;
                dc->fgcolor = dc->bgcolor;
                vw_DrawLine(dc, x0, y0, x1, y1);
                dc->fgcolor = old;
            }
            break;
        case 2:
            {
                int old = dc->draw_mode;
                dc->draw_mode = DRAW_XOR;
                vw_DrawLine(dc, x0, y0, x1, y1);
                dc->draw_mode = old;
            }
            break;
        default:
            vw_DrawLine(dc, x0, y0, x1, y1);
    }
}

void lrt_box(int x0, int y0, int x1, int y1, int fill, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    
    u32 old = dc->fgcolor;
    
    if (type == 0) {
        dc->fgcolor = dc->bgcolor;
    }
    
    if (fill) {
        vw_FillRect(dc, x0, y0, x1, y1);
    } else {
        vw_DrawRect(dc, x0, y0, x1, y1);
    }
    
    dc->fgcolor = old;
}

void lrt_circle(int x, int y, int r, int fill, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    
    u32 old = dc->fgcolor;
    if (type == 0) dc->fgcolor = dc->bgcolor;
    
    if (fill) {
        vw_FillCircle(dc, x, y, r);
    } else {
        vw_DrawCircle(dc, x, y, r);
    }
    
    dc->fgcolor = old;
}

void lrt_ellipse(int x, int y, int a, int b, int fill, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    
    u32 old = dc->fgcolor;
    if (type == 0) dc->fgcolor = dc->bgcolor;
    
    if (fill) {
        vw_FillEllipse(dc, x, y, a, b);
    } else {
        vw_DrawEllipse(dc, x, y, a, b);
    }
    
    dc->fgcolor = old;
}

void lrt_textout(int x, int y, const char *str, int mode)
{
    char *gb_buf = NULL;
    const char *draw_str = str;

    if (!g_runtime || !str) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;

    /* The renderer consumes ASCII + GB2312/GBK bytes.
     * Accept UTF-8 literals from modern source files by converting first. */
    if (has_high_bit_bytes(str) && is_valid_utf8_string(str)) {
        size_t len = strlen(str);
        gb_buf = (char*)malloc(len + 1);
        if (gb_buf && utf8_to_gb((char*)str, gb_buf)) {
            draw_str = gb_buf;
        } else {
            free(gb_buf);
            gb_buf = NULL;
        }
    }

    vw_TextOut(dc, x, y, draw_str, -1, mode);

    free(gb_buf);
}

void lrt_clear_screen(void)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    
    vw_ClearArea(dc);
}

void lrt_refresh(void)
{
    /* 刷新逻辑需要 SDL 或平台层实现 */
    /* 这里只是占位符，实际实现由上层提供 */
}

/*============================================================================
 * 字体 API
 *============================================================================*/

int lrt_get_font_bitmap(LavaRuntime *rt, int ch, byte *buf, int buf_size)
{
    /* TODO: 实现字体位图获取 */
    (void)rt;
    (void)ch;
    (void)buf;
    (void)buf_size;
    return 0;
}
