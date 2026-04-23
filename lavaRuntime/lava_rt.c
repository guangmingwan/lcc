/**
 * @file lava_rt.c
 * @brief Lava Runtime 核心实现
 * 
 * 实现运行时上下文管理和 API 挂载
 */

#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#ifndef _WIN32
#include <dirent.h>
#include <linux/limits.h>
#endif

/* Include lava_rt.h - now it will use standard ctype */
#include "lava_rt.h"

#ifdef _WIN32
#include <windows.h>
#endif

/*============================================================================
 * 外部字体数据（来自 font.c）
 *============================================================================*/

extern const unsigned char lav_font[];
extern int utf8_to_gb(char* utf8, char* gb);

static const byte lrt_mes_font[][8] = {
    {0x38, 0x4c, 0xc6, 0xc6, 0xc6, 0x64, 0x38, 0x00},
    {0x18, 0x38, 0x18, 0x18, 0x18, 0x18, 0x7e, 0x00},
    {0x7c, 0xc6, 0x0e, 0x3c, 0x78, 0xe0, 0xfe, 0x00},
    {0x7e, 0x0c, 0x18, 0x3c, 0x06, 0xc6, 0x7c, 0x00},
    {0x1c, 0x3c, 0x6c, 0xcc, 0xfe, 0x0c, 0x0c, 0x00},
    {0xfc, 0xc0, 0xfc, 0x06, 0x06, 0xc6, 0x7c, 0x00},
    {0x3c, 0x60, 0xc0, 0xfc, 0xc6, 0xc6, 0x7c, 0x00},
    {0xfe, 0xc6, 0x0c, 0x18, 0x30, 0x30, 0x30, 0x00},
    {0x7c, 0xc6, 0xc6, 0x7c, 0xc6, 0xc6, 0x7c, 0x00},
    {0x7c, 0xc6, 0xc6, 0x7e, 0x06, 0x0c, 0x78, 0x00},
    {0x00, 0x30, 0x30, 0x00, 0x30, 0x30, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x30, 0x30, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00, 0x00},
    {0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0x00},
    {0x0c, 0x0c, 0x18, 0x10, 0x00, 0x60, 0x60, 0x00},
    {0x3c, 0x42, 0x99, 0xa1, 0xa1, 0x99, 0x42, 0x3c},
    {0x38, 0x6c, 0xc6, 0xc6, 0xfe, 0xc6, 0xc6, 0x00},
    {0xfc, 0xc6, 0xc6, 0xfc, 0xc6, 0xc6, 0xfc, 0x00},
    {0x3c, 0x66, 0xc0, 0xc0, 0xc0, 0x66, 0x3c, 0x00},
    {0xf8, 0xcc, 0xc6, 0xc6, 0xc6, 0xcc, 0xf8, 0x00},
    {0xfe, 0xc0, 0xc0, 0xfc, 0xc0, 0xc0, 0xfe, 0x00},
    {0xfe, 0xc0, 0xc0, 0xfc, 0xc0, 0xc0, 0xc0, 0x00},
    {0x3e, 0x60, 0xc0, 0xce, 0xc6, 0x66, 0x3e, 0x00},
    {0xc6, 0xc6, 0xc6, 0xfe, 0xc6, 0xc6, 0xc6, 0x00},
    {0x7e, 0x18, 0x18, 0x18, 0x18, 0x18, 0x7e, 0x00},
    {0x1e, 0x06, 0x06, 0x06, 0xc6, 0xc6, 0x7c, 0x00},
    {0xc6, 0xcc, 0xd8, 0xf0, 0xf8, 0xdc, 0xce, 0x00},
    {0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x7e, 0x00},
    {0xc6, 0xee, 0xfe, 0xfe, 0xd6, 0xc6, 0xc6, 0x00},
    {0xc6, 0xe6, 0xf6, 0xfe, 0xde, 0xce, 0xc6, 0x00},
    {0x7c, 0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0x7c, 0x00},
    {0xfc, 0xc6, 0xc6, 0xc6, 0xfc, 0xc0, 0xc0, 0x00},
    {0x7c, 0xc6, 0xc6, 0xc6, 0xde, 0xcc, 0x7a, 0x00},
    {0xfc, 0xc6, 0xc6, 0xce, 0xf8, 0xdc, 0xce, 0x00},
    {0x78, 0xcc, 0xc0, 0x7c, 0x06, 0xc6, 0x7c, 0x00},
    {0x7e, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00},
    {0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0x7c, 0x00},
    {0xc6, 0xc6, 0xc6, 0xee, 0x7c, 0x38, 0x10, 0x00},
    {0xc6, 0xc6, 0xd6, 0xfe, 0xfe, 0xee, 0xc6, 0x00},
    {0xc6, 0xee, 0x7c, 0x38, 0x7c, 0xee, 0xc6, 0x00},
    {0x66, 0x66, 0x66, 0x3c, 0x18, 0x18, 0x18, 0x00},
    {0xfe, 0x0e, 0x1c, 0x38, 0x70, 0xe0, 0xfe, 0x00},
    {0x18, 0x18, 0x18, 0xff, 0xff, 0x18, 0x18, 0x18},
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff}
};

/*============================================================================
 * 内部全局变量
 *============================================================================*/

/** 当前运行时上下文（单例模式） */
static LavaRuntime *g_runtime = NULL;

/** 帮助面板显示状态 */
static int g_keymap_overlay_visible = 0;

/** 屏幕 VDC */
static VDC g_screen_vdc = {0};

/** 全局变量数据区 */
byte gvar_data[0x10000] = {0};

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

static int lrt_overlay_font_index(int c)
{
    if (c >= 'a' && c <= 'z') {
        c = c - 'a' + 'A';
    }

    switch (c) {
    case '.':
        c = 0x3b;
        break;
    case ' ':
        c = 0x3c;
        break;
    case '-':
        c = 0x3d;
        break;
    case '/':
        c = 0x3e;
        break;
    case '!':
        c = 0x3f;
        break;
    case '+':
        c = 0x5b;
        break;
    case '_':
        c = 0x5c;
        break;
    default:
        break;
    }

    if (c < '0' || c > 0x5c) {
        return -1;
    }
    c -= '0';
    if (c < 0 || c >= (int)(sizeof(lrt_mes_font) / sizeof(lrt_mes_font[0]))) {
        return -1;
    }
    return c;
}

static u32 lrt_overlay_mix_half(u32 dst, u32 src)
{
    return 0xFF000000u | (((dst & 0x00FEFEFEu) >> 1) + ((src & 0x00FEFEFEu) >> 1));
}

static void lrt_overlay_fill_rect(u32 *pixels, int width, int height, int pitch_px,
                                  int x, int y, int w, int h, u32 color)
{
    int ix;
    int iy;
    int x0 = x;
    int y0 = y;
    int x1 = x + w;
    int y1 = y + h;

    if (!pixels || w <= 0 || h <= 0) {
        return;
    }
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > width) x1 = width;
    if (y1 > height) y1 = height;
    if (x0 >= x1 || y0 >= y1) {
        return;
    }

    for (iy = y0; iy < y1; iy++) {
        u32 *row = pixels + iy * pitch_px;
        for (ix = x0; ix < x1; ix++) {
            row[ix] = color;
        }
    }
}

static void lrt_overlay_fill_rect_blend(u32 *pixels, int width, int height, int pitch_px,
                                        int x, int y, int w, int h, u32 color)
{
    int ix;
    int iy;
    int x0 = x;
    int y0 = y;
    int x1 = x + w;
    int y1 = y + h;

    if (!pixels || w <= 0 || h <= 0) {
        return;
    }
    if (x0 < 0) x0 = 0;
    if (y0 < 0) y0 = 0;
    if (x1 > width) x1 = width;
    if (y1 > height) y1 = height;
    if (x0 >= x1 || y0 >= y1) {
        return;
    }

    for (iy = y0; iy < y1; iy++) {
        u32 *row = pixels + iy * pitch_px;
        for (ix = x0; ix < x1; ix++) {
            row[ix] = lrt_overlay_mix_half(row[ix], color);
        }
    }
}

static void lrt_overlay_draw_hline(u32 *pixels, int width, int height, int pitch_px,
                                   int x, int y, int w, u32 color)
{
    lrt_overlay_fill_rect(pixels, width, height, pitch_px, x, y, w, 1, color);
}

static void lrt_overlay_draw_vline(u32 *pixels, int width, int height, int pitch_px,
                                   int x, int y, int h, u32 color)
{
    lrt_overlay_fill_rect(pixels, width, height, pitch_px, x, y, 1, h, color);
}

static void lrt_overlay_draw_char(u32 *pixels, int width, int height, int pitch_px,
                                  int x, int y, int c, u32 color)
{
    int i;
    int j;
    int index = lrt_overlay_font_index(c);

    if (index < 0) {
        return;
    }

    for (i = 0; i < 8; i++) {
        byte row_bits = lrt_mes_font[index][i];
        int py = y + i;
        if (py < 0 || py >= height) {
            continue;
        }
        for (j = 0; j < 8; j++) {
            int px = x + j;
            if (px < 0 || px >= width) {
                continue;
            }
            if (row_bits & (0x80 >> j)) {
                pixels[py * pitch_px + px] = color;
            }
        }
    }
}

static void lrt_overlay_draw_string(u32 *pixels, int width, int height, int pitch_px,
                                    int x, int y, const char *text, u32 color)
{
    while (text && *text) {
        lrt_overlay_draw_char(pixels, width, height, pitch_px, x, y, *text, color);
        x += 8;
        text++;
    }
}

static void lrt_overlay_draw_char_scaled(u32 *pixels, int width, int height, int pitch_px,
                                         int x, int y, int c, int scale, u32 color)
{
    int i;
    int j;
    int sy;
    int sx;
    int index = lrt_overlay_font_index(c);

    if (index < 0 || scale <= 0) {
        return;
    }

    for (i = 0; i < 8; i++) {
        byte row_bits = lrt_mes_font[index][i];
        for (j = 0; j < 8; j++) {
            if (row_bits & (0x80 >> j)) {
                int px = x + j * scale;
                int py = y + i * scale;
                for (sy = 0; sy < scale; sy++) {
                    int dy = py + sy;
                    if (dy < 0 || dy >= height) {
                        continue;
                    }
                    for (sx = 0; sx < scale; sx++) {
                        int dx = px + sx;
                        if (dx < 0 || dx >= width) {
                            continue;
                        }
                        pixels[dy * pitch_px + dx] = color;
                    }
                }
            }
        }
    }
}

static void lrt_overlay_draw_string_scaled(u32 *pixels, int width, int height, int pitch_px,
                                           int x, int y, const char *text, int scale, u32 color)
{
    while (text && *text) {
        lrt_overlay_draw_char_scaled(pixels, width, height, pitch_px, x, y, *text, scale, color);
        x += 8 * scale;
        text++;
    }
}

/*============================================================================
 * 初始化与销毁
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
    g_keymap_overlay_visible = 0;
    
    /* 初始化图形库 */
    vw_Init();
    
    return rt;
}

LavaRuntime* lrt_get_global(void)
{
    return g_runtime;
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
    g_keymap_overlay_visible = 0;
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

/* 全局版本（原生模式使用） */
void lrt_set_fgcolor_global(int color)
{
    lrt_set_fgcolor(g_runtime, color);
}

void lrt_set_bgcolor_global(int color)
{
    lrt_set_bgcolor(g_runtime, color);
}

void lrt_set_palette_block(int start, int count, unsigned char *data)
{
    if (!g_runtime) return;
    for (int i = 0; i < count && start + i < 256; i++) {
        int idx = start + i;
        int r = data[i * 3];
        int g = data[i * 3 + 1];
        int b = data[i * 3 + 2];
        g_runtime->palette[idx] = RGB(r, g, b);
    }
}

/*============================================================================
 * LAVA 兼容 API
 *============================================================================*/

__attribute__((weak)) void lrt_begin_draw(void)
{
}

__attribute__((weak)) void lrt_end_draw(void)
{
}

void lrt_point(int x, int y, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    lrt_begin_draw();
    
    /* type: 0=背景色 1=前景色 2=XOR */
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
    lrt_end_draw();
}

void lrt_line(int x0, int y0, int x1, int y1, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    lrt_begin_draw();
    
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
    lrt_end_draw();
}

void lrt_box(int x0, int y0, int x1, int y1, int fill, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    lrt_begin_draw();
    
    u32 old = dc->fgcolor;
    int old_mode = dc->draw_mode;
    
    if (type == 0) {
        dc->fgcolor = dc->bgcolor;
    } else if (type == 2) {
        dc->draw_mode = DRAW_XOR;
    }
    
    if (fill) {
        vw_FillRect(dc, x0, y0, x1, y1);
    } else {
        vw_DrawRect(dc, x0, y0, x1, y1);
    }
    
    dc->draw_mode = old_mode;
    dc->fgcolor = old;
    lrt_end_draw();
}

void lrt_circle(int x, int y, int r, int fill, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    lrt_begin_draw();
    
    u32 old = dc->fgcolor;
    int old_mode = dc->draw_mode;
    if (type == 0) dc->fgcolor = dc->bgcolor;
    else if (type == 2) dc->draw_mode = DRAW_XOR;
    
    if (fill) {
        vw_FillCircle(dc, x, y, r);
    } else {
        vw_DrawCircle(dc, x, y, r);
    }
    
    dc->draw_mode = old_mode;
    dc->fgcolor = old;
    lrt_end_draw();
}

void lrt_ellipse(int x, int y, int a, int b, int fill, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    lrt_begin_draw();
    
    u32 old = dc->fgcolor;
    int old_mode = dc->draw_mode;
    if (type == 0) dc->fgcolor = dc->bgcolor;
    else if (type == 2) dc->draw_mode = DRAW_XOR;
    
    if (fill) {
        vw_FillEllipse(dc, x, y, a, b);
    } else {
        vw_DrawEllipse(dc, x, y, a, b);
    }
    
    dc->draw_mode = old_mode;
    dc->fgcolor = old;
    lrt_end_draw();
}

void lrt_textout(int x, int y, const char *str, int mode)
{
    char *gb_buf = NULL;
    const char *draw_str = str;
    int no_buf = mode & 0x40;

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

    lrt_begin_draw();
    vw_TextOut(dc, x, y, draw_str, -1, mode);
    lrt_end_draw();

    free(gb_buf);

    /* If no_buf flag is set (0x40), trigger refresh (like lavaVM) */
    if (no_buf) {
        lrt_refresh();
    }
}

void lrt_clear_screen(void)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    
    lrt_begin_draw();
    vw_ClearArea(dc);
    lrt_end_draw();
}

/* 默认空实现，使用弱符号允许用户空间覆盖 */
__attribute__((weak)) void lrt_refresh(void)
{
    /* 刷新显示需要 SDL 或平台层实现 */
    /* 这里只是占位符，实际实现由上层提供 */
}

/*============================================================================
 * 字体 API
 *============================================================================*/

int lrt_get_font_bitmap_ex(LavaRuntime *rt, int ch, int font, byte *buf, int buf_size)
{
    const byte *font_data;
    const byte *src;
    int bytes;

    if (!buf || buf_size <= 0) return 0;

    font_data = rt && rt->font_data ? rt->font_data : lav_font;

    if (ch >= 0 && ch < 0x80) {
        if (font == FONT_SMALL) {
            bytes = 12;
            if (buf_size < bytes) return 0;
            src = font_data + ch * 12;
            memcpy(buf, src, bytes);
            return 6;
        }

        bytes = 16;
        if (buf_size < bytes) return 0;
        src = font_data + 0x600 + ch * 16;
        memcpy(buf, src, bytes);
        return 8;
    }

    {
        unsigned char c1 = (unsigned char)(ch >> 8);
        unsigned char c2 = (unsigned char)ch;
        int index;

        if (c1 < 0xa1 || c1 > 0xfe || c2 < 0xa1 || c2 > 0xfe) return 0;

        if (c1 < 0xb0) index = (c1 - 0xa1) * 94 + (c2 - 0xa1);
        else index = (c1 - 0xa7) * 94 + (c2 - 0xa1);

        if (font == FONT_SMALL) {
            bytes = 24;
            if (buf_size < bytes) return 0;
            src = font_data + 0xe00 + index * 24;
            memcpy(buf, src, bytes);
            return 12;
        }

        bytes = 32;
        if (buf_size < bytes) return 0;

        src = font_data + 0x2d7d0 + index * 32;
        memcpy(buf, src, bytes);
        return 16;
    }
}

int lrt_get_font_bitmap(LavaRuntime *rt, int ch, byte *buf, int buf_size)
{
    return lrt_get_font_bitmap_ex(rt, ch, FONT_MEDIUM, buf, buf_size);
}



/*============================================================================
 * 扩展图形 API（新增）
 *============================================================================*/

 void lrt_set_screen(int mode)
{
    if (!g_runtime) return;
    g_runtime->graph_mode = (word)mode;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    switch (mode) {
        case 0:
            g_runtime->palette[0] = COLOR_BLACK;
            g_runtime->palette[1] = COLOR_WHITE;
            dc->fgcolor = COLOR_WHITE;
            dc->bgcolor = COLOR_BLACK;
            g_runtime->fgcolor = 1;
            g_runtime->bgcolor = 0;
            break;
        case 1:
            for (int i = 0; i < 16; i++) {
                int gray = i * 17;
                g_runtime->palette[i] = RGB(gray, gray, gray);
            }
            dc->fgcolor = g_runtime->palette[15];
            dc->bgcolor = g_runtime->palette[0];
            g_runtime->fgcolor = 15;
            g_runtime->bgcolor = 0;
            break;
        case 4:
            /* 16 color grayscale mode - same as lvm2: black background(0), white foreground(15) */
            for (int i = 0; i < 16; i++) {
                int gray = i * 17;
                g_runtime->palette[i] = RGB(gray, gray, gray);
            }
            dc->fgcolor = g_runtime->palette[15];
            dc->bgcolor = g_runtime->palette[0];
            g_runtime->fgcolor = 15;
            g_runtime->bgcolor = 0;
            break;
        default:
            for (int i = 0; i < 256; i++) {
                g_runtime->palette[i] = RGB(i, i, i);
            }
            dc->fgcolor = g_runtime->palette[255];
            dc->bgcolor = g_runtime->palette[0];
            g_runtime->fgcolor = 255;
            g_runtime->bgcolor = 0;
            break;
    }
}

void lrt_write_block(int x, int y, int w, int h, int mode, const byte *data)
{
    if (!g_runtime || !data || w <= 0 || h <= 0) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;

    int row_stride;
    lrt_begin_draw();

    // mode参数决定数据格式（不是graph_mode）
    // mode=0: 1bpp位图（每个像素1位）
    // mode=1: 4bpp位图（每字节2像素，高位在前）
    // 其他: 1字节1像素（调色板索引）
    if (mode == 0) {
        // 1-bit per pixel (bitmap)
        row_stride = (w + 7) >> 3;
        for (int dy = 0; dy < h; dy++) {
            for (int dx = 0; dx < w; dx++) {
                int px = x + dx, py = y + dy;
                if (px < dc->clip.x0 || px > dc->clip.x1 || py < dc->clip.y0 || py > dc->clip.y1) continue;

                int byte_idx = dy * row_stride + (dx >> 3);
                int bit_offset = 7 - (dx & 7);
                byte pixel = (data[byte_idx] >> bit_offset) & 1;
                u32 color = pixel ? dc->fgcolor : dc->bgcolor;
                dc->mem[py * dc->width + px] = color;
            }
        }
    } else if (mode == 1) {
        // 4-bit per pixel: 2 pixels per byte (high nibble first)
        row_stride = (w + 1) >> 1;
        for (int dy = 0; dy < h; dy++) {
            for (int dx = 0; dx < w; dx++) {
                int px = x + dx, py = y + dy;
                if (px < dc->clip.x0 || px > dc->clip.x1 || py < dc->clip.y0 || py > dc->clip.y1) continue;

                int byte_idx = dy * row_stride + (dx >> 1);
                int bit_offset = (dx & 1) ? 0 : 4;
                byte pixel = (data[byte_idx] >> bit_offset) & 0x0F;
                u32 color = (pixel < 16) ? g_runtime->palette[pixel] : dc->fgcolor;
                dc->mem[py * dc->width + px] = color;
            }
        }
    } else {
        // 8-bit per pixel: 1 byte per pixel
        row_stride = w;
        for (int dy = 0; dy < h; dy++) {
            for (int dx = 0; dx < w; dx++) {
                int px = x + dx, py = y + dy;
                if (px < dc->clip.x0 || px > dc->clip.x1 || py < dc->clip.y0 || py > dc->clip.y1) continue;

                int byte_idx = dy * row_stride + dx;
                byte pixel = data[byte_idx];
                u32 color = (pixel < 256) ? g_runtime->palette[pixel] : dc->fgcolor;
                dc->mem[py * dc->width + px] = color;
            }
        }
    }
    lrt_end_draw();
}

void lrt_get_block(int x, int y, int w, int h, int mode, byte *data)
{
    if (!g_runtime || !data || w <= 0 || h <= 0) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    for (int dy = 0; dy < h; dy++) {
        for (int dx = 0; dx < w; dx++) {
            int px = x + dx, py = y + dy, idx = dy * w + dx;
            if (px < 0 || px >= dc->width || py < 0 || py >= dc->height) { data[idx] = 0; continue; }
            u32 pixel = dc->mem[py * dc->width + px];
            if (mode == 0) {
                if (pixel != dc->bgcolor) data[idx/8] |= (1 << (7 - idx%8));
            } else {
                data[idx] = (((pixel >> 16) & 0xFF) + ((pixel >> 8) & 0xFF) + (pixel & 0xFF)) / 3;
            }
        }
    }
}

u32 lrt_get_pixel(int x, int y)
{
    if (!g_runtime) return 0;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return 0;
    return vw_GetPixel(dc, x, y);
}

void lrt_set_graph_mode(int mode)
{
    if (!g_runtime) return;
    lrt_begin_draw();
    g_runtime->graph_mode = (word)mode; // Update the graph mode in runtime
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (dc) vw_SetDrawMode(dc, mode);
    lrt_end_draw();
}

/* ========== 16色初始化 - 参照 lavaVM 实现 ========== */
void lrt_Color16Init(void)
{
    if (!g_runtime) return;
    
    int i;
    
    /* 设置 16 色模式调色板：0是白色，15是黑色 */
    for(i=0;i<16;i++) {
        int c = (15-i)*0x11;
        g_runtime->palette[i] = RGB(c, c, c);
    }
    
    /* 设置默认颜色：背景色 0（白色），前景色 15（黑色） */
    lrt_set_fgcolor_global(15);
    lrt_set_bgcolor_global(0);
    
    /* 设置图形模式为 16 色 */
    lrt_set_graph_mode(4);
}

/* ========== 256色初始化 - 参照 lavaVM 实现 ========== */
void lrt_Color256Init(void)
{
    if (!g_runtime) return;
    
    int i;
    
    /* 设置 256 色模式调色板 */
    /* 颜色 0: 黑色，255: 白色 */
    g_runtime->palette[0] = RGB(0, 0, 0);
    g_runtime->palette[255] = RGB(255, 255, 255);
    
    /* 225 色 (5红 x 9绿 x 5蓝) */
    unsigned char lv5[] = {0, 64, 128, 192, 255};
    unsigned char lv9[] = {0, 32, 64, 96, 128, 160, 192, 224, 255};
    for(i=0;i<225;i++) {
        int r = lv5[i%5];
        int g = lv9[i/25];
        int b = lv5[(i/5)%5];
        g_runtime->palette[16 + i] = RGB(r, g, b);
    }
    
    /* 设置默认颜色：背景色 0，前景色 255 */
    lrt_set_fgcolor_global(255);
    lrt_set_bgcolor_global(0);
    
    /* 设置图形模式为 256 色 */
    lrt_set_graph_mode(8);
}

void lrt_fade(int bright)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc || !dc->mem) return;
    lrt_begin_draw();
    if (bright < 0) bright = 0;
    if (bright > 100) bright = 100;
    int factor = bright * 256 / 100;
    for (int i = 0; i < dc->width * dc->height; i++) {
        u32 p = dc->mem[i];
        dc->mem[i] = RGBA((((p>>16)&0xFF)*factor)>>8, (((p>>8)&0xFF)*factor)>>8, ((p&0xFF)*factor)>>8, (p>>24)&0xFF);
    }
    lrt_end_draw();
}

void lrt_set_keymap_overlay_visible(int visible)
{
    g_keymap_overlay_visible = visible ? 1 : 0;
}

int lrt_toggle_keymap_overlay(void)
{
    g_keymap_overlay_visible = !g_keymap_overlay_visible;
    return g_keymap_overlay_visible;
}

int lrt_is_keymap_overlay_visible(void)
{
    return g_keymap_overlay_visible;
}

void lrt_draw_keymap_overlay_u32(u32 *pixels, int width, int height, int pitch)
{
    static const char *const keymap[][4] = {
        {"Arrows", "D-Pad", "Tab/PgUp", "L1"},
        {"L/Space", "A", "BS/PgDn", "R1"},
        {"K/LCtrl", "B", "F1", "KeyMap"},
        {"P/LShift", "X", "Select", "Menu"},
        {"O/LAlt", "Y", "6/Enter", "Start"},
        {"5/RCtrl", "SEL", "Alt+Ent", "Full"},
        {"SEL+START", "Exit", "ESC", "Exit"},
        {NULL, NULL, NULL, NULL}
    };
    static const char *title = "Key Mapping";
    static const char *footer = "F1 to hide";
    static const char *version = "LavaX Native";
    int pitch_px;
    int scale;
    int scaled_w;
    int scaled_h;
    int origin_x;
    int origin_y;
    int box_w = 235;
    int box_h = 140;
    int box_x;
    int box_y;
    int x;
    int y;
    int i;
    u32 bg_color = 0x90102020u;
    u32 border_color = 0xFFFFFFFFu;
    u32 key_color = 0xFFFFFF00u;
    u32 action_color = 0xFFFFFFFFu;
    u32 sep_color = 0xFF00FF00u;
    u32 footer_color = 0xFF7FFFFFu;
    u32 version_color = 0xFF7B7B7Bu;

    if (!pixels || width <= 0 || height <= 0 || pitch <= 0) {
        return;
    }

    pitch_px = pitch / (int)sizeof(u32);
    if (pitch_px <= 0) {
        return;
    }

    memset(pixels, 0, (size_t)pitch_px * (size_t)height * sizeof(u32));

    scale = width / 320;
    if (height / 240 < scale) {
        scale = height / 240;
    }
    if (scale < 1) {
        scale = 1;
    }

    scaled_w = 320 * scale;
    scaled_h = 240 * scale;
    origin_x = (width - scaled_w) / 2;
    origin_y = (height - scaled_h) / 2;
    box_x = origin_x + ((320 - box_w) / 2) * scale;
    box_y = origin_y + ((240 - box_h) / 2) * scale;

    lrt_overlay_fill_rect(pixels, width, height, pitch_px,
                          box_x, box_y, box_w * scale, box_h * scale, bg_color);

    for (x = 0; x < box_w; x++) {
        lrt_overlay_fill_rect(pixels, width, height, pitch_px,
                              box_x + x * scale, box_y, scale, scale, border_color);
        lrt_overlay_fill_rect(pixels, width, height, pitch_px,
                              box_x + x * scale, box_y + (box_h - 1) * scale, scale, scale, border_color);
    }
    for (y = 0; y < box_h; y++) {
        lrt_overlay_fill_rect(pixels, width, height, pitch_px,
                              box_x, box_y + y * scale, scale, scale, border_color);
        lrt_overlay_fill_rect(pixels, width, height, pitch_px,
                              box_x + (box_w - 1) * scale, box_y + y * scale, scale, scale, border_color);
    }

    lrt_overlay_draw_string_scaled(
        pixels, width, height, pitch_px,
        box_x + ((box_w - ((int)strlen(title) * 8)) / 2) * scale,
        box_y + 8 * scale,
        title, scale, border_color);

    lrt_overlay_fill_rect(pixels, width, height, pitch_px,
                          box_x + 2 * scale, box_y + 18 * scale,
                          (box_w - 4) * scale, scale, sep_color);

    lrt_overlay_fill_rect(pixels, width, height, pitch_px,
                          box_x + (box_w / 2) * scale, box_y + 19 * scale,
                          scale, (box_h - 46) * scale, sep_color);

    y = box_y + 23 * scale;
    for (i = 0; keymap[i][0]; i++) {
        lrt_overlay_draw_string_scaled(pixels, width, height, pitch_px,
                                       box_x + 6 * scale, y, keymap[i][0], scale, key_color);
        if (keymap[i][1] && keymap[i][1][0]) {
            lrt_overlay_draw_string_scaled(pixels, width, height, pitch_px,
                                           box_x + 72 * scale, y, keymap[i][1], scale, action_color);
        }
        if (keymap[i][2] && keymap[i][2][0]) {
            lrt_overlay_draw_string_scaled(pixels, width, height, pitch_px,
                                           box_x + (box_w / 2 + 6) * scale, y, keymap[i][2], scale, key_color);
        }
        if (keymap[i][3] && keymap[i][3][0]) {
            lrt_overlay_draw_string_scaled(pixels, width, height, pitch_px,
                                           box_x + (box_w / 2 + 72) * scale, y, keymap[i][3], scale, action_color);
        }
        y += 12 * scale;
    }

    lrt_overlay_fill_rect(pixels, width, height, pitch_px,
                          box_x + 2 * scale, box_y + (box_h - 28) * scale,
                          (box_w - 4) * scale, scale, sep_color);

    lrt_overlay_draw_string_scaled(
        pixels, width, height, pitch_px,
        box_x + ((box_w - ((int)strlen(footer) * 8)) / 2) * scale,
        box_y + (box_h - 20) * scale,
        footer, scale, footer_color);

    lrt_overlay_draw_string_scaled(
        pixels, width, height, pitch_px,
        box_x + ((box_w - ((int)strlen(version) * 8)) / 2) * scale,
        box_y + (box_h - 8) * scale,
        version, scale, version_color);
}

/**
 * lrt_init_data - 从 LAV 数据段初始化 gvar_data
 * @param data: LAV 数据段字节（不含头部前16字节）
 * @param len:  数据段长度
 *
 * 遍历数据段，处理 TK_PRESET (0x41) 指令将数据写入 gvar_data。
 * TK_PRESET 格式: opcode(1) + addr(2) + len(2) + data(len)
 */
void lrt_init_data(const unsigned char *data, int len)
{
    extern byte gvar_data[];
    int i = 0;
    while (i + 4 < len) {
        unsigned char op = data[i];
        if (op == 0x41) { /* TK_PRESET */
            int addr = data[i+1] | (data[i+2] << 8);
            int plen = data[i+3] | (data[i+4] << 8);
            /* addr 是 LavaX 地址（如 0x2000），需要转换为 gvar_data 偏移 */
            int offset = addr - 0x2000;  /* VAR_START_ADDR */
            if (plen >= 0 && offset >= 0 && offset + plen <= 0x10000 && i + 5 + plen <= len) {
                memcpy(gvar_data + offset, data + i + 5, plen);
            }
            i += 5 + plen;
        } else {
            break;
        }
    }
}

/**
 * lrt_stack_printf - native 后端 printf 包装
 *
 * 调用约定：rdi=n (参数个数), rsi=调用前rsp (指向参数区域)
 * 注意：call 指令会在栈上 push 返回地址，所以实际栈顶是返回地址。
 * rsi 指向返回地址下方，即第一个参数。
 * 但在函数内部，rsp 比 rsi 少 8（返回地址）。
 *
 * 栈布局（从 rsi 向高地址）:
 *   rsi+0       第 1 个参数 (arg1)
 *   rsi+8       第 2 个参数 (arg2)
 *   ...
 *   rsi+8*(n-2) 第 n-1 个参数
 *   rsi+8*(n-1) 格式字符串指针
 */
int lrt_stack_printf(long long n, long long *stack)
{
    if (n <= 0) return 0;
    const char *fmt = (const char *)stack[n - 1];
    int argc = (int)(n - 1);

    /* 解码 LavaX 编码地址为主机地址 */
    extern byte gvar_data[];
    long long args[6];
    for (int i = 0; i < argc && i < 6; i++) {
        long long val = stack[argc - 1 - i];
        unsigned long long uval = (unsigned long long)val;
        unsigned long long tag = uval >> 48;

        if (tag > 0 && tag <= 127) {
            long long offset = (long long)(uval << 16) >> 16;
            if (offset < 0) {
                /* 局部变量：保持原值 */
            } else {
                val = (long long)(size_t)(gvar_data + offset);
            }
        } else if (uval >= 0x2000 && uval < 0x10000) {
            /* LavaX 全局地址 */
            long long offset = uval - 0x2000;
            if (offset >= 0 && offset < 0x10000) {
                val = (long long)(size_t)(gvar_data + offset);
            }
        }
        args[i] = val;
    }

    switch (argc) {
        case 0: return printf(fmt);
        case 1: return printf(fmt, args[0]);
        case 2: return printf(fmt, args[0], args[1]);
        case 3: return printf(fmt, args[0], args[1], args[2]);
        case 4: return printf(fmt, args[0], args[1], args[2], args[3]);
        default: return printf(fmt, args[0], args[1], args[2], args[3], args[4]);
    }
}

/*============================================================================
 * 标准 I/O API
 *============================================================================*/

/* 前置声明 */
__attribute__((weak)) void lrt_poll_keys(void);

/* 键盘状态 - 保持与 LavaX 虚拟机模型一致 */
static int lrt_key_buffer[128] = {0};
static int lrt_key_head = 0;
static int lrt_key_tail = 0;

/* 外部声明 lav_key（由 bridge 代码定义） */
extern volatile unsigned char lav_key;

int lrt_putchar(int c)
{
    /* 默认实现输出到 stdout，上层可覆盖 */
    return putchar(c);
}

int lrt_getchar(void)
{
    /* 阻塞直到有按键 */
    while (lrt_key_head == lrt_key_tail) {
        lrt_poll_keys();
        lrt_delay(1);
    }
    int key = lrt_key_buffer[lrt_key_tail];
    lrt_key_tail = (lrt_key_tail + 1) % 128;
    return key;
}

int lrt_inkey(void)
{
    /* 非阻塞获取按键，返回 0 表示无按键 */
    lrt_poll_keys();
    
    /* 检查 lav_key（来自 SDL 事件循环） */
    if (lav_key >= 128) {
        int key = lav_key & 0x7F;
        lav_key = 0; // 清除按键状态
        return key;
    }
    
    /* 检查键盘缓冲区 */
    if (lrt_key_head == lrt_key_tail) {
        return 0;
    }
    int key = lrt_key_buffer[lrt_key_tail];
    lrt_key_tail = (lrt_key_tail + 1) % 128;
    return key;
}

int lrt_checkkey(int key)
{
    /* 检查特定按键是否按下 */
    lrt_poll_keys();
    int i = lrt_key_tail;
    while (i != lrt_key_head) {
        if (lrt_key_buffer[i] == key) {
            return 1;
        }
        i = (i + 1) % 128;
    }
    return 0;
}

void lrt_releasekey(int key)
{
    /* 从缓冲区移除指定按键 */
    int prev = lrt_key_tail;
    int curr = lrt_key_tail;
    while (curr != lrt_key_head) {
        if (lrt_key_buffer[curr] != key) {
            lrt_key_buffer[prev] = lrt_key_buffer[curr];
            prev = (prev + 1) % 128;
        }
        curr = (curr + 1) % 128;
    }
    lrt_key_head = prev;
}

/* 上层可以调用这个函数来推送按键事件 */
__attribute__((weak)) void lrt_push_key(int key)
{
    int next_head = (lrt_key_head + 1) % 128;
    if (next_head != lrt_key_tail) {
        lrt_key_buffer[lrt_key_head] = key;
        lrt_key_head = next_head;
    }
}

/* 上层需要实现这个来从系统获取按键事件 */
__attribute__((weak)) void lrt_poll_keys(void)
{
    /* 非阻塞实现，由 bridge 代码覆盖 */
}

/*============================================================================
 * 时间 API
 *============================================================================*/

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <sys/time.h>
#include <time.h>
#endif

void lrt_delay(unsigned int ms)
{
#ifdef _WIN32
    Sleep(ms);
#else
    usleep(ms * 1000);
#endif
}

unsigned int lrt_getms(void)
{
#ifdef _WIN32
    return GetTickCount();
#else
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000 + tv.tv_usec / 1000;
#endif
}

void lrt_gettime(byte *t)
{
    /* t[0] = year低8位, t[1] = year高8位, t[2] = month, t[3] = day, t[4] = hour, t[5] = minute, t[6] = second, t[7] = week */
    time_t now = time(NULL);
    struct tm *tm;
#ifdef _WIN32
    tm = localtime(&now);
#else
    struct tm tm_buf;
    tm = localtime_r(&now, &tm_buf);
#endif
    int year = tm->tm_year + 1900;
    t[0] = (byte)(year & 0xFF);      /* 年低8位 */
    t[1] = (byte)(year >> 8);       /* 年高8位 */
    t[2] = (byte)(tm->tm_mon + 1);  /* 月 */
    t[3] = (byte)tm->tm_mday;       /* 日 */
    t[4] = (byte)tm->tm_hour;        /* 时 */
    t[5] = (byte)tm->tm_min;         /* 分 */
    t[6] = (byte)tm->tm_sec;         /* 秒 */
    t[7] = (byte)tm->tm_wday;         /* 星期 */
}

void lrt_settime(uint8_t y, uint8_t m, uint8_t d, uint8_t h, uint8_t mi, uint8_t s)
{
    /* 大多数系统不允许用户空间设置时间，仅保留接口 */
    (void)y; (void)m; (void)d; (void)h; (void)mi; (void)s;
}

/*============================================================================
 * 随机数 API
 *============================================================================*/

int lrt_random(void)
{
    return rand();
}

void lrt_srandom(unsigned int seed)
{
    srand(seed);
}

/*============================================================================
 * 字符串 API
 *============================================================================*/

/* 辅助函数：将 LavaX 地址转换为主机指针 */
static inline char* addr_to_ptr(addr a)
{
    extern byte gvar_data[];
    if (a >= 0x2000 && a < 0x10000) {
        return (char*)(gvar_data + (a - 0x2000));
    }
    return (char*)(size_t)a;
}

lava_long lrt_strlen(addr str)
{
    return (lava_long)strlen(addr_to_ptr(str));
}

lava_long lrt_strcmp(addr str1, addr str2)
{
    return (lava_long)strcmp(addr_to_ptr(str1), addr_to_ptr(str2));
}

addr lrt_strcpy(addr dst, addr src)
{
    strcpy(addr_to_ptr(dst), addr_to_ptr(src));
    return dst;
}

addr lrt_strcat(addr dst, addr src)
{
    strcat(addr_to_ptr(dst), addr_to_ptr(src));
    return dst;
}

addr lrt_strchr(addr str, int c)
{
    char *result = strchr(addr_to_ptr(str), c);
    if (!result) return 0;
    /* 如果结果在 gvar_data 内部，返回 LavaX 地址 */
    extern byte gvar_data[];
    if (result >= (char*)gvar_data && result < (char*)gvar_data + 0x10000) {
        return (addr)(0x2000 + (result - (char*)gvar_data));
    }
    return (addr)(size_t)result;
}

addr lrt_strstr(addr haystack, addr needle)
{
    char *result = strstr(addr_to_ptr(haystack), addr_to_ptr(needle));
    if (!result) return 0;
    /* 如果结果在 gvar_data 内部，返回 LavaX 地址 */
    extern byte gvar_data[];
    if (result >= (char*)gvar_data && result < (char*)gvar_data + 0x10000) {
        return (addr)(0x2000 + (result - (char*)gvar_data));
    }
    return (addr)(size_t)result;
}

/*============================================================================
 * 字符判断 API
 *============================================================================*/

/* myctype.h already provides all the necessary macros and functions,
 * we just implement them with the correct function names */

int lrt_isalnum(int c)
{
    return isalnum(c);
}

int lrt_isalpha(int c)
{
    return isalpha(c);
}

int lrt_iscntrl(int c)
{
    return iscntrl(c);
}

int lrt_isdigit(int c)
{
    return isdigit(c);
}

int lrt_isgraph(int c)
{
    return isgraph(c);
}

int lrt_islower(int c)
{
    return islower(c);
}

int lrt_isprint(int c)
{
    return isprint(c);
}

int lrt_ispunct(int c)
{
    return ispunct(c);
}

int lrt_isspace(int c)
{
    return isspace(c);
}

int lrt_isupper(int c)
{
    return isupper(c);
}

int lrt_isxdigit(int c)
{
    return isxdigit(c);
}

int lrt_tolower(int c)
{
    return tolower(c);
}

int lrt_toupper(int c)
{
    return toupper(c);
}

/*============================================================================
 * 文件 API
 *============================================================================*/

/* 我们需要将 FILE* 封装为 LavaX 地址 */
#define MAX_OPEN_FILES 16
static FILE *lrt_open_files[MAX_OPEN_FILES] = {NULL};

static addr fptr_to_addr(FILE *fp)
{
    int i;
    for (i = 0; i < MAX_OPEN_FILES; i++) {
        if (lrt_open_files[i] == NULL) {
            lrt_open_files[i] = fp;
            /* 使用 0x10000 + slot 作为地址，避免与 gvar_data 冲突 */
            return (addr)(0x10000 + i);
        }
    }
    return 0; /* 超出最大打开文件数 */
}

static FILE* addr_to_fptr(addr a)
{
    int slot = a - 0x10000;
    if (slot >= 0 && slot < MAX_OPEN_FILES) {
        return lrt_open_files[slot];
    }
    return NULL;
}

static void free_fptr_slot(addr a)
{
    int slot = a - 0x10000;
    if (slot >= 0 && slot < MAX_OPEN_FILES) {
        lrt_open_files[slot] = NULL;
    }
}

addr lrt_fopen(addr path, addr mode)
{
    /* 处理路径和模式参数 - 支持两种情况：
     * 1. 字节码模式：path和mode是32位地址（0x2000-0xFFFF）
     * 2. 原生模式：path和mode是实际的char*指针（32位或64位）
     */
    char *path_str, *mode_str;
    
    /* 检查是否是有效的64位指针（通过检查地址范围） */
    if (path > 0x10000) {
        /* 原生模式：path是64位指针的低32位，直接转换为char* */
        path_str = (char*)(uintptr_t)path;
        mode_str = (char*)(uintptr_t)mode;
    } else {
        /* 字节码模式：path是32位地址，需要转换为指针 */
        path_str = addr_to_ptr(path);
        mode_str = addr_to_ptr(mode);
    }
    
    FILE *fp = fopen(path_str, mode_str);
    if (!fp) return 0;
    
    /* 无论什么模式，都返回文件描述符（int），因为游戏代码期望int类型的文件句柄 */
    return (addr)fileno(fp);
}

FILE* lrt_fopen_native(const char *path, const char *mode)
{
    FILE *fp = fopen(path, mode);
    if (!fp) return 0;
    return fp;
}

int lrt_fopen_native_int(const char *path, const char *mode)
{
    FILE *fp = fopen(path, mode);
    if (!fp) return 0;
    return fileno(fp);
}

int lrt_fclose(addr fp)
{
    /* fp是文件描述符（int），直接使用close关闭 */
    return close((int)fp);
}

lava_long lrt_fread(addr buf, lava_long size, lava_long nmemb, addr fp)
{
    /* fp是文件描述符（int），使用fdopen转换为FILE*进行读取 */
    FILE *f = fdopen((int)fp, "rb");
    if (!f) return 0;
    lava_long result = (lava_long)fread(addr_to_ptr(buf), (size_t)size, (size_t)nmemb, f);
    fclose(f);
    return result;
}

lava_long lrt_fwrite(addr buf, lava_long size, lava_long nmemb, addr fp)
{
    /* fp是文件描述符（int），使用fdopen转换为FILE*进行写入 */
    FILE *f = fdopen((int)fp, "wb");
    if (!f) return 0;
    lava_long result = (lava_long)fwrite(addr_to_ptr(buf), (size_t)size, (size_t)nmemb, f);
    fclose(f);
    return result;
}

int lrt_fseek(addr fp, lava_long offset, int whence)
{
    /* fp是文件描述符（int），使用lseek进行定位 */
    return lseek((int)fp, (long)offset, whence);
}

lava_long lrt_ftell(addr fp)
{
    /* fp是文件描述符（int），使用lseek获取当前位置 */
    return (lava_long)lseek((int)fp, 0, SEEK_CUR);
}

int lrt_feof(addr fp)
{
    /* fp是文件描述符（int），使用read检查是否到达文件末尾 */
    char buf[1];
    int n = read((int)fp, buf, 1);
    if (n == 0) return 1;
    lseek((int)fp, -1, SEEK_CUR);
    return 0;
}

void lrt_rewind(addr fp)
{
    /* fp是文件描述符（int），使用lseek重置到文件开头 */
    lseek((int)fp, 0, SEEK_SET);
}

int lrt_fgetc(addr fp)
{
    /* fp是文件描述符（int），使用read读取单个字符 */
    char c;
    int n = read((int)fp, &c, 1);
    if (n == 1) return (unsigned char)c;
    return EOF;
}

int lrt_fputc(int c, addr fp)
{
    /* fp是文件描述符（int），使用write写入单个字符 */
    char ch = (char)c;
    int n = write((int)fp, &ch, 1);
    if (n == 1) return c;
    return EOF;
}

/*============================================================================
 * 配置文件读取 API
 *============================================================================*/

char ExePath[260];

/* 跳过空格 */
char *skip_space(char *p) {
    while(*p == ' ' || *p == '\t') p++;
    return p;
}

/* 获取字符串 */
char *get_string(char *p,char *buf,int blen) {
    int len = 0;
    while(*p && *p != ' ' && *p != '\t' && *p != '=' && *p != '\n' && *p != '\r') {
        if(len < blen-1) buf[len++] = *p;
        p++;
    }
    buf[len] = 0;
    return p;
}

/* 跳到下一行 */
char *to_next_line(char *p) {
    while(*p && *p != '\n') p++;
    if(*p == '\n') p++;
    return p;
}

/* 配置项存储 */
static config_t configs[64];
static int num_configs = 0;

/* 设置配置项 */
void set_config(char *name,char *val) {
    int i;
    /* 临时取消定义宏，使用标准库函数 */
    #ifdef LAVA_NATIVE_COMPILED
    #undef strcmp
    #undef strcpy
    #endif
    for(i=0; i<num_configs; i++) {
        if(strcmp(configs[i].name, name) == 0) {
            strcpy(configs[i].val, val);
            return;
        }
    }
    if(num_configs < 64) {
        strcpy(configs[num_configs].name, name);
        strcpy(configs[num_configs].val, val);
        num_configs++;
    }
    /* 重新定义宏 */
    #ifndef LAVA_NATIVE_COMPILED
    #define strcmp(str1, str2) lrt_strcmp((addr)str1, (addr)str2)
    #define strcpy(dst, src) lrt_strcpy((addr)dst, (addr)src)
    #endif
}

/* 获取配置项 */
int ConfigKey(char *name, char *val) {
    int i;
    /* 临时取消定义宏，使用标准库函数 */
    #ifdef LAVA_NATIVE_COMPILED
    #undef strcmp
    #undef strcpy
    #endif
    for(i=0; i<num_configs; i++) {
        if(strcmp(configs[i].name, name) == 0) {
            strcpy(val, configs[i].val);
            return 1;
        }
    }
    /* 重新定义宏 */
    #ifndef LAVA_NATIVE_COMPILED
    #define strcmp(str1, str2) lrt_strcmp((addr)str1, (addr)str2)
    #define strcpy(dst, src) lrt_strcpy((addr)dst, (addr)src)
    #endif
    return 0;
}

/* 读取配置文件 - 1:1 复刻 lavaVM */
void ReadConfig(char *fname)
{
    FILE *fp;
    int len;
    char buf[MAX_CONFIG_SIZE];
    char name[64];
    char val[260];
    char *p;

    fp = native_fopen(fname, "rb");
    if (!fp) {
        return;
    }
    len = fread(buf, 1, MAX_CONFIG_SIZE-1, fp);
    fclose(fp);
    buf[len] = 0;

    p = buf;
    for(;;) {
        if (!p[0]) {
            break;
        }
        p = skip_space(p);
        p = get_string(p, name, sizeof(name));
        if (name[0]) {
            p = skip_space(p);
            if (*p == '=') {
                p = skip_space(p+1);
                p = get_string(p, val, sizeof(val));
                if (val[0]) {
                    set_config(name, val);
                }
            }
        }
        p = to_next_line(p);
    }
}

/*============================================================================
 * 路径处理 API
 *============================================================================*/

#ifndef _WIN32
static int findDir(char *out, char *path, char *dir, int lev, int max_lev) {
    struct stat st;
    char buf[PATH_MAX];
    DIR *d;
    struct dirent *ent;

    /* 临时取消定义宏，使用标准库函数 */
    #ifdef LAVA_NATIVE_COMPILED
    #undef strcpy
    #undef sprintf
    #endif
    sprintf(buf, "%s/%s", path, dir);
    if (!stat(buf, &st) && (st.st_mode & S_IFDIR)) {
        strcpy(out, path);
        return 1;
    }
    if (lev < max_lev) {
        d = opendir(path);
        if (d) {
            for (;;) {
                ent = readdir(d);
                if (!ent) {
                    break;
                }
                if (ent->d_name[0] == '.') {
                    continue;
                }
                sprintf(buf, "%s/%s", path, ent->d_name);
                if (!stat(buf, &st) && (st.st_mode & S_IFDIR) &&
                    findDir(out, buf, "LavaXOS", lev + 1, max_lev)) {
                    closedir(d);
                    return 1;
                }
            }
            closedir(d);
        }
    }
    /* 重新定义宏 */
    #ifndef LAVA_NATIVE_COMPILED
    #define strcpy(dst, src) lrt_strcpy((addr)dst, (addr)src)
    #endif
    return 0;
}
#endif /* _WIN32 */

FILE* native_fopen(const char* path, const char* mode)
{
    char full_path[512];
    char* p;
    char* q;

    if (path[0] == '/') {
        snprintf(full_path, sizeof(full_path), "%s%s", ExePath, path);
    } else if (path[0] && path[1] == ':') {
        if (path[2] == '/' || path[2] == '\\') {
            snprintf(full_path, sizeof(full_path), "%s/%s", ExePath, path + 3);
        } else {
            snprintf(full_path, sizeof(full_path), "%s/%s", ExePath, path);
        }
    } else {
        snprintf(full_path, sizeof(full_path), "%s/%s", ExePath, path);
    }

    p = full_path;
    q = full_path;
    while (*p) {
        if (*p == '/' && *(p+1) == '.') {
            if (*(p+2) == '.' && (*(p+3) == '/' || *(p+3) == '\0')) {
                if (q > full_path) {
                    q--;
                    while (q > full_path && *q != '/') {
                        q--;
                    }
                    if (q == full_path) {
                        q++;
                    }
                }
                p += 3;
            } else if (*(p+2) == '/' || *(p+2) == '\0') {
                p += 2;
            } else {
                *q++ = *p++;
            }
        } else {
            *q++ = *p++;
        }
    }
    *q = '\0';

    if (strncmp(full_path, ExePath, strlen(ExePath)) != 0) {
        fprintf(stderr, "[Lava bridge] Sandbox: Path traversal detected: %s -> %s\n", path, full_path);
        return NULL;
    }

    return fopen(full_path, mode);
}

void GetExePath() {

    /* Windows: 从 GetModuleFileName 获取并提取目录部分 */
    char *p, *p2 = NULL;
    #ifdef _WIN32
    GetModuleFileName(NULL, ExePath, 260);
    p = ExePath;
    while (*p) {
        if (*p == '\\')
            p2 = p; // 记录最后一个反斜杠位置
        p++;
    }
    *(p2 + 1) = 0; // 截断到目录名
    return;
    #elif defined(__linux__)
    if (getcwd(ExePath, sizeof(ExePath)) != NULL) {
        printf("Current working directory: %s\n", ExePath);
    } else {
        perror("getcwd");
    }
    #endif
}
