/**
 * @file lava_rt.c
 * @brief Lava Runtime 核心实现
 * 
 * 实现运行时上下文管理和 API 挂载
 */

#include "lava_rt.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

/*============================================================================
 * 外部字体数据（来自 font.c）
 *============================================================================*/

extern const unsigned char lav_font[];
extern int utf8_to_gb(char* utf8, char* gb);

/*============================================================================
 * 内部全局变量
 *============================================================================*/

/** 当前运行时上下文（单例模式） */
static LavaRuntime *g_runtime = NULL;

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

/*============================================================================
 * 初始化与销毁
 *============================================================================*/

/* 如果是原生编译且开启自动桥接，自动创建窗口 */
#ifdef LAVA_NATIVE_COMPILED
#include <SDL2/SDL.h>
static SDL_Window   *lava_bridge_window = NULL;
static SDL_Renderer *lava_bridge_renderer = NULL;
static SDL_Texture  *lava_bridge_texture = NULL;

/* 默认缩放倍数 */
#ifndef LAVA_BRIDGE_SCALE
#define LAVA_BRIDGE_SCALE 3
#endif

/* 覆盖 lrt_refresh - 自动刷新到 SDL 窗口 */
__attribute__((weak)) void lrt_refresh(void)
{
    if (!lava_bridge_window || !lava_bridge_texture) return;
    
    LavaRuntime *rt = lrt_get_global();
    if (!rt) return;
    
    VDC *vdc = lrt_get_screen(rt);
    int w = rt->screen_width;
    
    SDL_UpdateTexture(lava_bridge_texture, NULL, vdc->mem, w * sizeof(u32));
    SDL_RenderClear(lava_bridge_renderer);
    SDL_RenderCopy(lava_bridge_renderer, lava_bridge_texture, NULL, NULL);
    SDL_RenderPresent(lava_bridge_renderer);
}
#endif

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
    
#ifdef LAVA_NATIVE_COMPILED
    /* 原生桥接模式：自动创建 SDL 窗口 */
    lava_bridge_window = SDL_CreateWindow(
        "LavaX Native",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        width * LAVA_BRIDGE_SCALE, height * LAVA_BRIDGE_SCALE,
        0);
    if (!lava_bridge_window) {
        fprintf(stderr, "Lava bridge: Create window failed: %s\n", SDL_GetError());
        free(g_screen_vdc.mem);
        free(rt);
        return NULL;
    }
    lava_bridge_renderer = SDL_CreateRenderer(lava_bridge_window, -1, 0);
    lava_bridge_texture = SDL_CreateTexture(
        lava_bridge_renderer,
        SDL_PIXELFORMAT_BGRA8888,
        SDL_TEXTUREACCESS_STREAMING,
        width, height);
    SDL_RenderSetScale(lava_bridge_renderer, LAVA_BRIDGE_SCALE, LAVA_BRIDGE_SCALE);
#endif
    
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

void lrt_point(int x, int y, int type)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    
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
            break;
        case 1:
            for (int i = 0; i < 16; i++) {
                int gray = i * 17;
                g_runtime->palette[i] = RGB(gray, gray, gray);
            }
            break;
        default:
            for (int i = 0; i < 256; i++) {
                g_runtime->palette[i] = RGB(i, i, i);
            }
            break;
    }
}

void lrt_write_block(int x, int y, int w, int h, int mode, const byte *data)
{
    if (!g_runtime || !data || w <= 0 || h <= 0) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc) return;
    for (int dy = 0; dy < h; dy++) {
        for (int dx = 0; dx < w; dx++) {
            int px = x + dx, py = y + dy;
            if (px < dc->clip.x0 || px > dc->clip.x1 || py < dc->clip.y0 || py > dc->clip.y1) continue;
            int idx = dy * w + dx;
            byte pixel = (mode == 0) ? ((data[idx/8] >> (7 - idx%8)) & 1) : data[idx];
            u32 color = (pixel < 256) ? g_runtime->palette[pixel] : dc->fgcolor;
            dc->mem[py * dc->width + px] = color;
        }
    }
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
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (dc) vw_SetDrawMode(dc, mode);
}

void lrt_fade(int bright)
{
    if (!g_runtime) return;
    VDC *dc = (VDC*)g_runtime->screen_vdc;
    if (!dc || !dc->mem) return;
    if (bright < 0) bright = 0;
    if (bright > 100) bright = 100;
    int factor = bright * 256 / 100;
    for (int i = 0; i < dc->width * dc->height; i++) {
        u32 p = dc->mem[i];
        dc->mem[i] = RGBA((((p>>16)&0xFF)*factor)>>8, (((p>>8)&0xFF)*factor)>>8, ((p&0xFF)*factor)>>8, (p>>24)&0xFF);
    }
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
