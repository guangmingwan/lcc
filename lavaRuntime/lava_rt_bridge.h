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
 * gcc test.c -o test -L. -llava-rt
 */

#ifndef LAVA_RT_BRIDGE_H
#define LAVA_RT_BRIDGE_H

#include "lava_rt.h"
#include <stdint.h>
#include <stdio.h>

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

/* 数学函数 */
#define abs(x) ((x) < 0 ? -(x) : (x))
#define min(a, b) ((a) < (b) ? (a) : (b))
#define max(a, b) ((a) > (b) ? (a) : (b))

/* ==================== 编译开关 ==================== */

/* 检测是否为原生编译 */
#define LAVA_NATIVE 1

/* 全局变量数据区 - 原生编译模式下的 gvar_data 定义 */
extern byte gvar_data[0x10000];

/* 兼容 LavaX 特殊指令 - 使用条件编译处理 */
#if defined(__GNUC__)
/* GCC 编译器：忽略 # 指令 */
#define width(x)    /* 预留 */
#define height(x)   /* 预留 */
#define color(x)    /* 预留 */
#define pen(x)      /* 预留 */
#define autoscreen  /* 预留 */
#define watch       /* 预留 */
#define secret      /* 预留 */
#define loadall     /* 预留 */
#define bigram      /* 预留 */
#define encoding(x) /* 预留 */
#endif

#endif /* LAVA_RT_BRIDGE_H */
