/**
 * @file lava_rt_bridge.h
 * @brief LavaX 原生编译兼容头文件
 *
 * 提供与 LavaX 语法兼容的类型定义和函数声明，
 * 使 LavaX 代码可以直接用 gcc 编译为原生可执行文件。
 *
 * 用法：
 * #include "lava_rt_bridge.h"
 *
 * 然后使用 gcc 编译：
 * gcc test.c -o test -L. -llava-rt `pkg-config --libs sdl2`
 */

#ifndef LAVA_RT_BRIDGE_H
#define LAVA_RT_BRIDGE_H

/* 原生编译自动检测: __GNUC__ 表示 GCC 编译，即原生模式 */
#if defined(__GNUC__) && !defined(LAVA_NATIVE_COMPILED)
#define LAVA_NATIVE_COMPILED 1
#endif

/* 兼容 LavaX 特殊指令 - 需要提前定义
 * 让 GCC 将 #width 当做展开为空的宏，不会报错
 */
#if defined(__GNUC__)
#pragma push_macro("width")
#pragma push_macro("height")
#pragma push_macro("color")
#pragma push_macro("pen")
#pragma push_macro("autoscreen")
#pragma push_macro("watch")
#pragma push_macro("secret")
#pragma push_macro("loadall")
#pragma push_macro("bigram")
#pragma push_macro("encoding")
#define width(x)
#define height(x)
#define color(x)
#define pen(x)
#define autoscreen
#define watch
#define secret
#define loadall
#define bigram
#define encoding(x)
#endif

/* 如果是原生编译，需要先包含 SDL 来避免宏冲突 */
#ifdef LAVA_NATIVE_COMPILED
#include <SDL2/SDL.h>
#endif

/* 先包含标准头文件，避免宏冲突 */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#include "lava_rt.h"

/* ==================== 类型定义 ==================== */

/* LavaX 数据类型 - 使用别名而非重定义内置类型 */
typedef uint8_t lava_char; /* 8 位无符号整数 (0-255) */
typedef int16_t lava_int;  /* 16 位有符号整数 (-32768~32767) */
typedef int32_t lava_long; /* 32 位有符号整数 */
typedef float lava_float;  /* 32 位 IEEE 浮点数 */
typedef uint32_t addr;     /* 32 位内存地址 */

/* 指针操作宏（模拟 LavaX 语法） */
#define PTR(type, addr) (*((type *)addr))
#define IPTR(type, addr) (*((type *)addr))
#define LPTR(type, addr) (*((type *)addr))

/* ==================== 图形 API ==================== */

/* 屏幕控制 */
#define SetScreen(mode) lrt_set_screen(mode)
#define ClearScreen() lrt_clear_screen()
#define Refresh() lrt_refresh()

/* 图形绘制 */
#define Point(x, y, type) lrt_point(x, y, type)
#define Line(x0, y0, x1, y1, type) lrt_line(x0, y0, x1, y1, type)
#define Box(x0, y0, x1, y1, fill, type) lrt_box(x0, y0, x1, y1, fill, type)
#define Circle(x, y, r, fill, type) lrt_circle(x, y, r, fill, type)
#define Ellipse(x, y, a, b, fill, type) lrt_ellipse(x, y, a, b, fill, type)
#define Block(x0, y0, x1, y1, type) lrt_box(x0, y0, x1, y1, 1, type)

/* 文本 */
#define TextOut(x, y, str, mode) lrt_textout(x, y, (const char *)str, mode)
#define Locate(y, x) /* 预留，暂未实现 */

/* 图形块操作 */
#define WriteBlock(x, y, w, h, mode, data)                                     \
  lrt_write_block(x, y, w, h, mode, (const byte *)data)
#define GetBlock(x, y, w, h, mode, data)                                       \
  lrt_get_block(x, y, w, h, mode, (byte *)data)

/* 颜色控制 */
#define SetGraphMode(mode) lrt_set_graph_mode(mode)
#define SetFgColor(color) lrt_set_fgcolor_global(color)
#define SetBgColor(color) lrt_set_bgcolor_global(color)
#define SetPalette(index, r, g, b) lrt_set_palette(NULL, index, r, g, b)
#define Fade(bright) lrt_fade(bright)

/* ==================== 其他函数 ==================== */

/* 内存操作 */
#define malloc(size) malloc(size)
#define free(ptr) free(ptr)
#define memset(ptr, value, size) memset(ptr, value, size)
#define memcpy(dst, src, size) memcpy(dst, src, size)

/* 数学函数 - 取消我们的定义，使用标准库 */
#undef abs
#undef min
#undef max
/* 如果标准库没有提供，才定义 */
#ifndef abs
#define abs(x) ((x) < 0 ? -(x) : (x))
#endif
#ifndef min
#define min(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef max
#define max(a, b) ((a) > (b) ? (a) : (b))
#endif

/* ==================== 编译开关 ==================== */

/* 检测是否为原生编译 */
#define LAVA_NATIVE 1

/* 全局变量数据区 - 原生编译模式下的 gvar_data 定义 */
extern byte gvar_data[0x10000];

/* 兼容 LavaX 特殊指令 - 已经在前面定义 */

/* ==================== 原生模式自动初始化 ==================== */
/* 自动检测：用 GCC 编译 = 原生 bridge 模式
 * 自动生成完整 main 函数，包括 SDL 初始化、窗口创建、事件循环和清理。
 * 用户只需要写应用代码，完全和字节码模式写法一致。
 *
 * 使用方法（完全透明，用户不需要定义任何宏）:
 *   #include "lava_rt_bridge.h"
 *   int main() {
 *       // 用户应用代码...
 *   }
 *
 * - 当用 `gcc` 编译 → 原生可执行，自动处理所有初始化
 * - 当用 `lc` 编译 → 字节码，自动忽略初始化代码
 */

#ifdef LAVA_NATIVE_COMPILED

/* 需要在我们的宏定义之前包含 SDL */
#include <SDL2/SDL.h>
#include <stdlib.h>

/* 基础类型定义（和lavaVM保持一致） */
typedef unsigned char byte;     /* 8位无符号字节类型 */
typedef unsigned int u32;       /* 32位无符号整型 */

/* LCD 尺寸定义（和lavaVM保持一致） */
#define LCD_WIDTH	320
#define LCD_HEIGHT	240
#define MY_DATA_SIZE    0x100000 /* 1MB */

/* 声明外部字体（来自lavaRuntime/font.c） */
extern const unsigned char lav_font[];

/* 这些全局变量需要和lavaVM命名保持一致供用户代码访问 */
byte *ram_base = NULL;                /* RAM 基地址 */
byte *VRam = NULL;                    /* LavaX 程序 RAM */
byte *lav_fonts = NULL;               /* 字体数据指针 */
int s_year = 2022, s_month = 7, s_day = 15, s_hour = 9, s_min = 0, s_sec = 0; /* 日期时间 */

/* 全局 SDL 对象 - 由 bridge 管理 */
static SDL_Window   *lava_bridge_window = NULL;
static SDL_Renderer *lava_bridge_renderer = NULL;
static SDL_Texture  *lava_bridge_texture = NULL;

/* 默认缩放倍数 */
#ifndef LAVA_BRIDGE_SCALE
#define LAVA_BRIDGE_SCALE 3
#endif

/* 刷新同步锁（和lavaVM保持一致） */
static SDL_atomic_t can_refresh;

/* 覆盖 lrt_refresh - 实际刷新到 SDL 窗口，和lavaVM机制保持一致 */
__attribute__((weak)) void lrt_refresh(void)
{
    if (!lava_bridge_window || !lava_bridge_texture) return;
    
    LavaRuntime *rt = lrt_get_global();
    if (!rt) return;
    
    /* 使用原子锁避免并发刷新 */
    while (!SDL_AtomicGet(&can_refresh)) {
        SDL_Delay(1);
    }
    SDL_AtomicSet(&can_refresh, 0);
    
    VDC *vdc = lrt_get_screen(rt);
    int w = rt->screen_width;
    
    SDL_UpdateTexture(lava_bridge_texture, NULL, vdc->mem, w * sizeof(u32));
    SDL_RenderClear(lava_bridge_renderer);
    SDL_RenderCopy(lava_bridge_renderer, lava_bridge_texture, NULL, NULL);
    SDL_RenderPresent(lava_bridge_renderer);
    
    SDL_AtomicSet(&can_refresh, 1);
}

/*
 * SDL 需要 SDL_main，而 SDL 已经声明了 int SDL_main(int argc, char *argv[])
 * 所以我们提供真正的main，用户main改名为user_main
 */
#ifdef main
#undef main
#endif

#define main user_main

/* 声明用户main函数原型 */
extern int user_main(int argc, char *argv[]);

/* 用户线程入口函数 */
static int run_user_main(void *p) {
    (void)p;
    /* 运行用户main函数，和lavaVM运行字节码一样 */
    user_main(SDL_GetNumVideoDisplays(), NULL);
    return 0;
}

/* 真正的main函数 - 按照lavaVM的机制 */
int SDL_main(int argc, char *argv[]) {
    extern byte *lav_fonts;
    void initSystem(void);
    void Color256Init(void);
    extern byte *VRam;
    extern void ReadConfig(const char *path);
    
    _putenv("SDL_STDIO_REDIRECT=0");
    fprintf(stderr, "[Lava bridge] Initializing...\n");
    
    /* 初始化刷新同步锁（1=可以刷新，和lavaVM一致） */
    SDL_AtomicSet(&can_refresh, 1);
    
    /* 读取用户定义的尺寸，如果没有定义使用默认 */
    int width = 320;
    int height = 240;
    int color = 1;
    
    #ifdef LAVA_WIDTH
    width = LAVA_WIDTH;
    fprintf(stderr, "[Lava bridge] User defined width = %d\n", width);
    #endif
    
    #ifdef LAVA_HEIGHT
    height = LAVA_HEIGHT;
    fprintf(stderr, "[Lava bridge] User defined height = %d\n", height);
    #endif
    
    #ifdef LAVA_COLOR
    color = LAVA_COLOR;
    fprintf(stderr, "[Lava bridge] User defined color = %d (%d bits)\n", color, color);
    #endif
    
    /* 初始化 SDL */
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "[Lava bridge] ❌ SDL init failed: %s\n", SDL_GetError());
        exit(1);
    }
    fprintf(stderr, "[Lava bridge] ✓ SDL initialized\n");
    
    /* 创建窗口 */
    lava_bridge_window = SDL_CreateWindow(
        "LavaX Native",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        width * LAVA_BRIDGE_SCALE, height * LAVA_BRIDGE_SCALE,
        0);
    if (!lava_bridge_window) {
        fprintf(stderr, "[Lava bridge] ❌ Create window failed: %s\n", SDL_GetError());
        exit(1);
    }
    lava_bridge_renderer = SDL_CreateRenderer(lava_bridge_window, -1, 0);
    lava_bridge_texture = SDL_CreateTexture(
        lava_bridge_renderer,
        SDL_PIXELFORMAT_BGRA8888,
        SDL_TEXTUREACCESS_STREAMING,
        width, height);
    SDL_RenderSetScale(lava_bridge_renderer, LAVA_BRIDGE_SCALE, LAVA_BRIDGE_SCALE);
    
    fprintf(stderr, "[Lava bridge] ✓ Window created: %dx%d (scaled %dx%d)\n",
            width, height, width * LAVA_BRIDGE_SCALE, height * LAVA_BRIDGE_SCALE);
    
    /* ========== 按照 lavaVM 相同顺序初始化 ========== */
    
    /* 1. 设置字体指针（和lavaVM一致） */
    lav_fonts = (byte *)lav_font;
    fprintf(stderr, "[Lava bridge] ✓ Set font pointer\n");
    
    /* 2. 初始化系统 - 我们已经在前面完成了SDL初始化，这里不需要重复 */
    /* initSystem() in lavaVM just calls initSDL() which we've already done */
    fprintf(stderr, "[Lava bridge] ✓ System initialized\n");
    
    /* 3. 对于原生桥接，调色板由runtime管理，这里已经处理了 */
    /* Color256Init() is handled by lrt_set_graph_mode */
    fprintf(stderr, "[Lava bridge] ✓ Color system ready\n");
    
    /* 4. 设置默认日期时间已经完成（文件全局定义） */
    fprintf(stderr, "[Lava bridge] ✓ Date/time set\n");
    
    /* 5. 设置 RAM 指针（和lavaVM一致分配内存） */
    static u32 local_ram[LCD_WIDTH * LCD_HEIGHT / 4];
    static u32 lavax_ram[MY_DATA_SIZE / 4]; // 1MB
    ram_base = (byte *)local_ram; // 本地 RAM（显示缓冲）
    VRam = (byte *)lavax_ram;     // LavaX 程序 RAM
    fprintf(stderr, "[Lava bridge] ✓ RAM pointers set\n");
    
    /* 6. 如果用户还没创建 runtime，自动创建 */
    if (!lrt_get_global()) {
        fprintf(stderr, "[Lava bridge] Auto-creating LavaRuntime %dx%d\n", width, height);
        lrt_create(width, height, lav_fonts);
    }
    
    /* 7. 设置图形颜色模式 */
    lrt_set_graph_mode(color);
    fprintf(stderr, "[Lava bridge] ✓ Graphics mode set: %d\n", color);
    
    /* 配置读取对于原生编译可选 */
    fprintf(stderr, "[Lava bridge] ✓ Initialization complete\n");
    
    /* ========== 启动用户代码线程（和lavaVM机制完全一致） ========== */
    fprintf(stderr, "[Lava bridge] Starting user main thread...\n");
    SDL_CreateThread(run_user_main, NULL, NULL);
    
    /* ========== 主线程运行SDL事件循环（和lavaVM一致） ========== */
    fprintf(stderr, "[Lava bridge] Entering main event loop...\n");
    
    int running = 1;
    SDL_Event e;
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                fprintf(stderr, "[Lava bridge] Window closed, exiting...\n");
                running = 0;
            } else if (e.type == SDL_KEYDOWN && e.key.keysym.sym == SDLK_ESCAPE) {
                fprintf(stderr, "[Lava bridge] ESC pressed, exiting...\n");
                running = 0;
            }
        }
        SDL_Delay(10); /* ~100 FPS，和lavaVM一致 */
    }

    /* ========== 清理 ========== */
    fprintf(stderr, "[Lava bridge] Cleaning up...\n");
    
    if (lava_bridge_texture) SDL_DestroyTexture(lava_bridge_texture);
    if (lava_bridge_renderer) SDL_DestroyRenderer(lava_bridge_renderer);
    if (lava_bridge_window) SDL_DestroyWindow(lava_bridge_window);
    LavaRuntime *rt = lrt_get_global();
    if (rt) lrt_destroy(rt);
    SDL_Quit();
    
    fprintf(stderr, "[Lava bridge] ✓ Done, exit\n");
    return 0;
}

#else

/* 非原生编译，用户main就是main，不需要做任何事 */

#endif /* LAVA_NATIVE_COMPILED */

#endif /* LAVA_RT_BRIDGE_H */
