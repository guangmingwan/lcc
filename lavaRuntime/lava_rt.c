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

/* Include lava_rt.h - now it will use standard ctype */
#include "lava_rt.h"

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
    SDL_RenderCopy(lava_bridge_renderer, lava_bridge_texture, NULL, &lava_bridge_dest);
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
    
// #ifdef LAVA_NATIVE_COMPILED
//     /* 原生桥接模式：自动创建 SDL 窗口 */
//     lava_bridge_window = SDL_CreateWindow(
//         "LavaX Native",
//         SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
//         640, 480,
//         0);
//     if (!lava_bridge_window) {
//         fprintf(stderr, "Lava bridge: Create window failed: %s\n", SDL_GetError());
//         free(g_screen_vdc.mem);
//         free(rt);
//         return NULL;
//     }
//     lava_bridge_renderer = SDL_CreateRenderer(lava_bridge_window, -1, 0);
//     lava_bridge_texture = SDL_CreateTexture(
//         lava_bridge_renderer,
//         SDL_PIXELFORMAT_BGRA8888,
//         SDL_TEXTUREACCESS_STREAMING,
//         width, height);
//     SDL_RenderSetScale(lava_bridge_renderer, LAVA_BRIDGE_SCALE, LAVA_BRIDGE_SCALE);
// #endif
    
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

/*============================================================================
 * 标准 I/O API
 *============================================================================*/

/* 前置声明 */
__attribute__((weak)) void lrt_poll_keys(void);

/* 键盘状态 - 保持与 LavaX 虚拟机模型一致 */
static int lrt_key_buffer[128] = {0};
static int lrt_key_head = 0;
static int lrt_key_tail = 0;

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
    /* 默认实现调用标准 getchar() 读取一个字符 */
    /* 对于图形环境，上层需要覆盖此函数处理 SDL 事件 */
    static int first = 1;
    if (first) {
        /* 禁用 stdio 缓冲 */
        setvbuf(stdin, NULL, _IONBF, 0);
        first = 0;
    }
    int c = getchar();
    if (c != EOF) {
        lrt_push_key(c);
    }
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

void lrt_gettime(int *t)
{
    /* t[0] = year, t[1] = month, t[2] = day, t[3] = hour, t[4] = minute, t[5] = second */
    time_t now = time(NULL);
    struct tm *tm;
#ifdef _WIN32
    tm = localtime(&now);
#else
    struct tm tm_buf;
    tm = localtime_r(&now, &tm_buf);
#endif
    t[0] = tm->tm_year + 1900;
    t[1] = tm->tm_mon + 1;
    t[2] = tm->tm_mday;
    t[3] = tm->tm_hour;
    t[4] = tm->tm_min;
    t[5] = tm->tm_sec;
}

void lrt_settime(int y, int m, int d, int h, int mi, int s)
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
    FILE *fp = fopen(addr_to_ptr(path), addr_to_ptr(mode));
    if (!fp) return 0;
    return fptr_to_addr(fp);
}

int lrt_fclose(addr fp)
{
    FILE *f = addr_to_fptr(fp);
    if (!f) return EOF;
    int ret = fclose(f);
    free_fptr_slot(fp);
    return ret;
}

lava_long lrt_fread(addr buf, lava_long size, lava_long nmemb, addr fp)
{
    FILE *f = addr_to_fptr(fp);
    if (!f) return 0;
    return (lava_long)fread(addr_to_ptr(buf), (size_t)size, (size_t)nmemb, f);
}

lava_long lrt_fwrite(addr buf, lava_long size, lava_long nmemb, addr fp)
{
    FILE *f = addr_to_fptr(fp);
    if (!f) return 0;
    return (lava_long)fwrite(addr_to_ptr(buf), (size_t)size, (size_t)nmemb, f);
}

int lrt_fseek(addr fp, lava_long offset, int whence)
{
    FILE *f = addr_to_fptr(fp);
    if (!f) return -1;
    return fseek(f, (long)offset, whence);
}

lava_long lrt_ftell(addr fp)
{
    FILE *f = addr_to_fptr(fp);
    if (!f) return 0;
    return (lava_long)ftell(f);
}

int lrt_feof(addr fp)
{
    FILE *f = addr_to_fptr(fp);
    if (!f) return 1;
    return feof(f);
}

void lrt_rewind(addr fp)
{
    FILE *f = addr_to_fptr(fp);
    if (f) rewind(f);
}

int lrt_fgetc(addr fp)
{
    FILE *f = addr_to_fptr(fp);
    if (!f) return EOF;
    return fgetc(f);
}

int lrt_fputc(int c, addr fp)
{
    FILE *f = addr_to_fptr(fp);
    if (!f) return EOF;
    return fputc(c, f);
}
