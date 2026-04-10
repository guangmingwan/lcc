/**
 * @file lava_rt.c
 * @brief Lava Runtime 鏍稿績瀹炵幇
 * 
 * 瀹炵幇杩愯鏃朵笂涓嬫枃绠＄悊鍜?API 灏佽
 */

#include "lava_rt.h"
#include <stdlib.h>
#include <string.h>

/*============================================================================
 * 澶栭儴瀛椾綋鏁版嵁锛堟潵鑷?font.c锛?
 *============================================================================*/

extern const unsigned char lav_font[];
extern int utf8_to_gb(char* utf8, char* gb);

/*============================================================================
 * 鍐呴儴鍏ㄥ眬鐘舵€?
 *============================================================================*/

/** 褰撳墠杩愯鏃朵笂涓嬫枃锛堝崟渚嬫ā寮忥級 */
static LavaRuntime *g_runtime = NULL;

/** 灞忓箷 VDC */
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
 * 鍒濆鍖?閿€姣?
 *============================================================================*/

LavaRuntime* lrt_create(int width, int height, const byte *font_data)
{
    LavaRuntime *rt = (LavaRuntime*)calloc(1, sizeof(LavaRuntime));
    if (!rt) return NULL;
    
    /* 灞忓箷閰嶇疆 */
    rt->screen_width = width;
    rt->screen_height = height;
    rt->color_depth = 16;  /* 榛樿 16 浣嶈壊 */
    
    /* 鍒嗛厤灞忓箷 VDC 鍐呭瓨 */
    g_screen_vdc.width = width;
    g_screen_vdc.height = height;
    g_screen_vdc.mem = (u32*)calloc(width * height, sizeof(u32));
    if (!g_screen_vdc.mem) {
        free(rt);
        return NULL;
    }
    
    /* 璁剧疆瑁佸壀鍖哄煙 */
    g_screen_vdc.clip.x0 = 0;
    g_screen_vdc.clip.y0 = 0;
    g_screen_vdc.clip.x1 = width - 1;
    g_screen_vdc.clip.y1 = height - 1;
    
    /* 榛樿棰滆壊 */
    g_screen_vdc.fgcolor = COLOR_WHITE;
    g_screen_vdc.bgcolor = COLOR_BLACK;
    
    rt->screen_vdc = &g_screen_vdc;
    
    /* 瀛椾綋鏁版嵁锛氳嫢涓?NULL 鍒欎娇鐢ㄥ唴缃瓧浣?*/
    if (!font_data) {
        font_data = lav_font;  /* 浣跨敤 font.c 涓殑鍐呯疆瀛椾綋 */
    }
    rt->font_data = font_data;
    vw_SetFontData(font_data);
    
    /* 榛樿璋冭壊鏉匡紙鐏板害锛?*/
    for (int i = 0; i < 256; i++) {
        rt->palette[i] = RGB(i, i, i);
    }
    
    g_runtime = rt;
    
    /* 鍒濆鍖栧浘褰㈠簱 */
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
 * 鍥惧舰 API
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
 * LAVA 鍏煎 API
 *============================================================================*/

void lrt_point(int x, int y, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    
    /* type: 0=鑳屾櫙鑹? 1=鍓嶆櫙鑹? 2=XOR */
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
    /* 鍒锋柊閫昏緫闇€瑕?SDL 鎴栧钩鍙板眰瀹炵幇 */
    /* 杩欓噷鍙槸鍗犱綅绗︼紝瀹為檯瀹炵幇鐢变笂灞傛彁渚?*/
}

/*============================================================================
 * 瀛椾綋 API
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


