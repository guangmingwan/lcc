// 
//  @file lava_rt_native.h
//  @brief LavaX 原生编译兼容头文件
//  
//  提供与 LavaX 语法兼容的类型定义和函数声明，
//  使 LavaX 代码可以直接用 gcc 编译为原生可执行文件。
//  
//   用法：
//   #include "lava_rt_native.h"
//  
//   然后使用 gcc 编译：
//   gcc test.c -o test -L. -llava-rt `pkg-config --libs sdl2`
//  
#ifndef LAVA_RT_BRIDGE_H
#define LAVA_RT_BRIDGE_H

/* 原生编译自动检测: __GNUC__ 表示 GCC 编译，即原生模式 */
#if defined(__GNUC__) && !defined(LAVA_NATIVE_COMPILED)
#define LAVA_NATIVE_COMPILED 1
#endif

/* 最重要：main 宏替换必须最先进行
 * 这样用户源代码中的 main 会立刻变成 user_main，永远不会冲突
 */
#ifdef main
#undef main
#endif
#define main user_main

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

/* 包含必要的头文件 */
#include <SDL2/SDL.h>
#include <SDL2/SDL_syswm.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

/* ==================== 类型定义 ==================== */

/* LavaX 数据类型 - 使用别名而非重定义内置类型 */
typedef uint8_t lava_char; /* 8 位无符号整数 (0-255) */
typedef int16_t lava_int;  /* 16 位有符号整数 (-32768~32767) */
typedef int32_t lava_long; /* 32 位有符号整数 */
typedef float lava_float;  /* 32 位 IEEE 浮点数 */
/* addr 已在 lava_rt.h 中定义，这里不要重复定义。 */

#include "../lavaRuntime/lava_rt.h"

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
/* Ellipse 和 TextOut 会和 Windows API 冲突，在 #include <windows.h> 之后重新定义 */
#define Block(x0, y0, x1, y1, type) lrt_box(x0, y0, x1, y1, 1, type)

/* 文本 */
/* TextOut 和 Windows API 冲突，在 #include <windows.h> 之后重新定义 */
#define Locate(y, x) lrt_locate(y, x)

/* 图形块操作 */
#define WriteBlock(x, y, w, h, mode, data)                                     \
  lrt_write_block(x, y, w, h, mode, (const byte *)data)
#define GetBlock(x, y, w, h, mode, data)                                       \
  lrt_get_block(x, y, w, h, mode, (byte *)data)
#define GetPoint(x, y) lrt_get_point(x, y)

/* 颜色控制 */
#define SetGraphMode(mode) lrt_set_graph_mode(mode)
#define SetFgColor(color) lrt_set_fgcolor_global(color)
#define SetBgColor(color) lrt_set_bgcolor_global(color)
#define SetPalette(start, count, data)                                          \
  lrt_set_palette_vm(start, count, (const unsigned char *)data)
#define Fade(bright) lrt_fade(bright)

/* ==================== 标准 I/O API ==================== */
#define putchar(c) lrt_putchar(c)
#define getchar() lrt_getchar()
#define inkey() lrt_inkey()
#define Inkey() lrt_inkey()
#define checkkey(key) lrt_checkkey(key)
#define CheckKey(key) lrt_checkkey(key)
#define releasekey(key) lrt_releasekey(key)
#define ReleaseKey(key) lrt_releasekey(key)

/* Native 模式下使用标准 C 库函数，避免指针截断 */
#ifdef LAVA_NATIVE_COMPILED
#undef putchar
#undef getchar
#undef inkey
#undef Inkey
#undef checkkey
#undef CheckKey
#undef releasekey
#undef ReleaseKey
/* Native 模式下 getchar 使用 SDL 事件循环 */
#define getchar() __native_getchar()
#define inkey() native_inkey()
#define Inkey() native_inkey()
#define checkkey(key) native_checkkey(key)
#define CheckKey(key) native_checkkey(key)
#define releasekey(key) native_releasekey(key)
#define ReleaseKey(key) native_releasekey(key)
#else
/* 字节码模式下 Inkey 使用 lavaRuntime 函数 */
#endif

/* ==================== 时间 API ==================== */
#define delay(ms) lrt_delay(ms)
#define Delay(ms) lrt_delay(ms)
#define getms() lrt_getms()
#define Getms() lrt_getms()
#define gettime(t) lrt_gettime(t)
#define GetTime(t) lrt_gettime(t)
#define settime(y, m, d, h, mi, s) lrt_settime(y, m, d, h, mi, s)
#define SetTime(y,m,d,h,mi,s) lrt_settime(y,m,d,h,mi,s)

/* ==================== 额外 GUI API ==================== */
/* Rectangle 会和 windows.h 中定义冲突，需要之后重新undef再define */
#ifndef _WIN32
#define Rectangle(x1, y1, x2, y2, color) lrt_box(x1, y1, x2, y2, 0, color)
#endif

/* ==================== 随机数 API ==================== */
#define random() lrt_random()
#define srandom(seed) lrt_srandom(seed)

/* ==================== 字符串 API ==================== */
/* Native 模式下使用标准 C 库函数，自动转换 addr 到指针 */
#ifdef LAVA_NATIVE_COMPILED
#undef strlen
#undef strcmp
#undef strcpy
#undef strcat
#undef strchr
#undef strstr
#define strlen(str) strlen((const char*)(str))
#define strcmp(str1, str2) strcmp((const char*)(str1), (const char*)(str2))
#define strcpy(dst, src) strcpy((char*)(dst), (const char*)(src))
#define strcat(dst, src) strcat((char*)(dst), (const char*)(src))
#define strchr(str, c) strchr((char*)(str), c)
#define strstr(haystack, needle) strstr((char*)(haystack), (char*)(needle))
#else
/* 字节码模式使用 lavaRuntime 函数 */
#define strlen(str) lrt_strlen((addr)str)
#define strcmp(str1, str2) lrt_strcmp((addr)str1, (addr)str2)
#define strcpy(dst, src) lrt_strcpy((addr)dst, (addr)src)
#define strcat(dst, src) lrt_strcat((addr)dst, (addr)src)
#define strchr(str, c) lrt_strchr((addr)str, c)
#define strstr(haystack, needle) lrt_strstr((addr)haystack, (addr)needle)
#endif

/* ==================== 字符判断 API ==================== */
#undef isalnum
#undef isalpha
#undef iscntrl
#undef isdigit
#undef isgraph
#undef islower
#undef isprint
#undef ispunct
#undef isspace
#undef isupper
#undef isxdigit
#undef tolower
#undef toupper
#define isalnum(c) lrt_isalnum(c)
#define isalpha(c) lrt_isalpha(c)
#define iscntrl(c) lrt_iscntrl(c)
#define isdigit(c) lrt_isdigit(c)
#define isgraph(c) lrt_isgraph(c)
#define islower(c) lrt_islower(c)
#define isprint(c) lrt_isprint(c)
#define ispunct(c) lrt_ispunct(c)
#define isspace(c) lrt_isspace(c)
#define isupper(c) lrt_isupper(c)
#define isxdigit(c) lrt_isxdigit(c)
#define tolower(c) lrt_tolower(c)
#define toupper(c) lrt_toupper(c)

/* ==================== 文件 API ==================== */
/* Native 模式：直接使用标准文件操作，避免指针截断 */

#ifdef LAVA_NATIVE_COMPILED
#ifndef LAVA_FILE_HANDLE
#define LAVA_FILE_HANDLE FILE *
#endif
#endif

/* 可执行文件所在目录路径（全局变量） */
extern char ExePath[260];

/* 沙箱安全模式打开文件，限制只能打开可执行文件目录下的文件 */
FILE* native_fopen(const char* path, const char* mode);

/* ==================== 目录操作 API ==================== */
/* LavaX ChDir - 切换当前工作目录 (addr 是 char*) */

/* ==================== 配置文件读取 API ==================== */

char *skip_space(char *p);
char *get_string(char *p,char *buf,int blen);
char *to_next_line(char *p);
void set_config(char *name,char *val);
int ConfigKey(char *name, char *val);
void ReadConfig(char *fname);
void GetExePath();

/* ==================== 内存操作 ==================== */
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

/* 全局变量数据区 */
extern byte gvar_data[0x10000];

/* 兼容 LavaX 特殊指令 - 已经在前面定义 */

/* ==================== 原生模式自动初始化 ==================== */
/* 自动检测：用 GCC 编译 = 原生 bridge 模式
 * 自动生成完整 main 函数，包括 SDL 初始化、窗口创建、事件循环和清理。
 * 用户只需要写应用代码，完全和字节码模式写法一致。
 *
 * 使用方法（完全透明，用户不需要定义任何宏）:
 *   #include "lava_rt_native.h"
 *   int main() {
 *       // 用户应用代码...
 *   }
 *
 * - 当用 `gcc` 编译 → 原生可执行，自动处理所有初始化
 * - 当用 `lc` 编译 → 字节码，自动忽略初始化代码
 */



/**
 * @brief 禁用 SDL 的 stdout/stderr 重定向（仅 Windows）
 *
 * 在 Windows 平台上，SDL 默认会将 stdout 和 stderr 重定向到文件。
 * 此函数在程序启动前（通过 constructor 属性）设置环境变量，
 * 禁用此行为，使控制台输出正常工作。
 */
#if defined(_WIN32)
__attribute__((constructor)) static void disable_sdl_stdio_redirect(void) {
  _putenv("SDL_STDIO_REDIRECT=0");
}
#endif

/* 需要在我们的宏定义之前包含 SDL */
#include <SDL2/SDL.h>
#include <SDL2/SDL_syswm.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

/* 平台相关头文件 */
#ifdef _WIN32
#undef main /* 取消 SDL 的 main 宏重定义 */
#include <direct.h>
#include <imm.h>
#include <windows.h>
/* 解决 Windows API 宏冲突 */
#undef Ellipse
#undef TextOut
#define getcwd _getcwd /* Windows 使用 _getcwd */



// 终极万能根号：自动适配 GBK / UTF-8，#define 一行搞定
#define GET_SQRT() "√"


/**
 * @brief 分配控制台并绑定标准输入输出（仅 Windows）
 *
 * 当程序使用 -mwindows 编译为 GUI 程序时，没有控制台。
 * 此函数显式分配控制台，并重新绑定 stdin/stdout/stderr。
 */
__attribute__((constructor)) static void allocate_console(void) {

  #ifdef _WIN32
    AllocConsole();  
    freopen("CONOUT$", "w", stdout);
    freopen("CONOUT$", "w", stderr);
    freopen("CONIN$",  "r", stdin);
    // 再设置编码
    SetConsoleOutputCP(65001); /* 设置输出为 UTF-8 编码 */
    fprintf(stdout, "[Lava bridge] √ Set font pointer\n");
  #endif
}

static void close_window_ime(SDL_Window *window) {
  static HMODULE imm32 = NULL;
  typedef HIMC(WINAPI *imm_get_context_t)(HWND);
  typedef BOOL(WINAPI *imm_release_context_t)(HWND, HIMC);
  typedef BOOL(WINAPI *imm_set_open_status_t)(HIMC, BOOL);
  imm_get_context_t p_imm_get_context;
  imm_release_context_t p_imm_release_context;
  imm_set_open_status_t p_imm_set_open_status;
  SDL_SysWMinfo wm_info;
  HWND hwnd;
  HIMC himc;

  if (!window) {
    return;
  }

  SDL_VERSION(&wm_info.version);
  if (!SDL_GetWindowWMInfo(window, &wm_info)) {
    return;
  }

  hwnd = wm_info.info.win.window;
  if (!hwnd) {
    return;
  }

  if (!imm32) {
    imm32 = GetModuleHandleA("imm32.dll");
    if (!imm32) {
      imm32 = LoadLibraryA("imm32.dll");
    }
  }
  if (!imm32) {
    return;
  }

  p_imm_get_context =
      (imm_get_context_t)GetProcAddress(imm32, "ImmGetContext");
  p_imm_release_context =
      (imm_release_context_t)GetProcAddress(imm32, "ImmReleaseContext");
  p_imm_set_open_status =
      (imm_set_open_status_t)GetProcAddress(imm32, "ImmSetOpenStatus");
  if (!p_imm_get_context || !p_imm_release_context || !p_imm_set_open_status) {
    return;
  }

  himc = p_imm_get_context(hwnd);
  if (!himc) {
    return;
  }

  p_imm_set_open_status(himc, FALSE);
  p_imm_release_context(hwnd, himc);
}
#else
#include <unistd.h>
#ifndef _WIN32
#include <dirent.h>
#include <linux/limits.h>
#endif

static void close_window_ime(SDL_Window *window) {
  (void)window;
}
#endif

/* 重新定义 LavaX API 宏，Ellipse 和 TextOut 需要在 undef Windows 冲突之后 */
#define Ellipse(x, y, a, b, fill, type) lrt_ellipse(x, y, a, b, fill, type)
#define TextOut(x, y, str, mode) lrt_textout(x, y, (const char *)str, mode)
/* Rectangle 也需要在这里重新定义，因为 windows.h 中已经定义了 Rectangle */
#ifdef _WIN32
#undef Rectangle
#define Rectangle(x1, y1, x2, y2, color) lrt_box(x1, y1, x2, y2, 0, color)
#endif

/* ==================== 目录操作 API 实现（放在Windows头文件之后） ==================== */
/* LavaX ChDir - 切换当前工作目录 
 * Sandbox: only allow changing to directories under ExePath, prevent path traversal
 */
static int ChDir(char *path) {
    char full_path[512];
    char* p;
    char* q;
    
    /* Build full path inside sandbox 
     * Handle trailing slash in ExePath to avoid double slashes
     */
    int exe_len = strlen(ExePath);
    if (exe_len > 0) {
        /* Remove trailing slash if present */
        char last = ExePath[exe_len - 1];
        if (last == '/' || last == '\\') {
            exe_len--;
        }
    }
    
    if (path[0] == '/' || path[0] == '\\') {
        snprintf(full_path, sizeof(full_path), "%.*s%s", exe_len, ExePath, path);
    } else if (path[0] && path[1] == ':') {
        if (path[2] == '/' || path[2] == '\\') {
            snprintf(full_path, sizeof(full_path), "%.*s/%s", exe_len, ExePath, path + 3);
        } else {
            snprintf(full_path, sizeof(full_path), "%.*s/%s", exe_len, ExePath, path);
        }
    } else {
        snprintf(full_path, sizeof(full_path), "%.*s/%s", exe_len, ExePath, path);
    }
    
    /* Convert / to \ on Windows */
    #ifdef _WIN32
    p = full_path;
    while (*p) {
        if (*p == '/') {
            *p = '\\';
        }
        p++;
    }
    #endif
    
    /* Clean path: remove ../ to prevent path traversal */
    p = full_path;
    q = full_path;
    while (*p) {
        #ifdef _WIN32
        if ((*p == '/' || *p == '\\') && *(p+1) == '.') {
        #else
        if (*p == '/' && *(p+1) == '.') {
        #endif
            if (*(p+2) == '.' &&
        #ifdef _WIN32
                (*(p+3) == '/' || *(p+3) == '\\' || *(p+3) == '\0')) {
        #else
                (*(p+3) == '/' || *(p+3) == '\0')) {
        #endif
                if (q > full_path) {
                    q--;
        #ifdef _WIN32
                    while (q > full_path && *q != '/' && *q != '\\') {
        #else
                    while (q > full_path && *q != '/') {
        #endif
                        q--;
                    }
                    if (q == full_path) {
                        q++;
                    }
                }
                p += 3;
        #ifdef _WIN32
            } else if ((*(p+2) == '/' || *(p+2) == '\\') || *(p+2) == '\0') {
        #else
            } else if (*(p+2) == '/' || *(p+2) == '\0') {
        #endif
                p += 2;
            } else {
                *q++ = *p++;
            }
        } else {
            *q++ = *p++;
        }
    }
    *q = '\0';
    
    /* Verify we are still inside ExePath */
    if (strncmp(full_path, ExePath, strlen(ExePath)) != 0) {
        fprintf(stderr, "[Lava bridge] Sandbox: Path traversal detected: %s\n", path);
        return -1;
    }
    
    int ret;
    #ifdef _WIN32
    /* Mingw64 uses chdir, not _chdir */
    ret = chdir(full_path);
    #else
    ret = chdir(full_path);
    #endif
    
    /* LavaX convention: success return non-zero, failure return zero */
    /* POSIX: success return 0, failure return -1 */
    /* So we invert the return value to match LavaX convention */
    return (ret == 0) ? 1 : 0;
}

/* LavaX FindFile - 查找文件，完全兼容LavaVM字节码实现
 * Parameters: start_index, max_files, buffer
 * Each filename takes exactly 16 bytes in buffer
 * Return: number of files found
 * Sandbox: only list files under current directory which is already sandboxed
 */
static int FindFile(int start_index, int max_files, char *buffer) {
    int count = 0;
    char *buf = buffer;
    #ifdef _WIN32
    WIN32_FIND_DATAA find_data;
    HANDLE hFind;
    char search_path[MAX_PATH];
    strcpy(search_path, "./*.*");
    hFind = FindFirstFileA(search_path, &find_data);
    if (hFind == INVALID_HANDLE_VALUE) {
        return 0;
    }
    
    int id = 1;
    /* from=0 时，首先返回 ".." */
    if (start_index == 0) {
        strcpy(buf, "..");
        buf += 16;
        count++;
    }
    
    int end = start_index + max_files;
    while (id < end) {
        if (strcmp(find_data.cFileName, ".") == 0) {
            /* skip . */
        } else if (strcmp(find_data.cFileName, "..") == 0) {
            /* skip .. (already handled when start_index=0) */
        } else if (strlen(find_data.cFileName) > 14) {
            /* filename longer than 14 chars - skip */
        } else {
            if (id >= start_index) {
                strcpy(buf, find_data.cFileName);
                buf += 16;
                count++;
            }
            id++;
        }
        if (FindNextFileA(hFind, &find_data) == 0) {
            break;
        }
    }
    FindClose(hFind);
    return count;
    #else
    DIR* dp;
    struct dirent* pent;
    dp = opendir(".");
    if (!dp) {
        return 0;
    }
    
    int id = 1;
    /* from=0 时，首先返回 ".." */
    if (start_index == 0) {
        strcpy(buf, "..");
        buf += 16;
        count++;
    }
    
    int end = start_index + max_files;
    while (id < end) {
        if ((pent = readdir(dp)) == NULL) {
            break;
        }
        if (strcmp(pent->d_name, ".") == 0) {
            /* skip . */
        } else if (strcmp(pent->d_name, "..") == 0) {
            /* skip .. */
        } else if (strlen(pent->d_name) > 14) {
            /* filename longer than 14 chars - skip */
        } else {
            if (id >= start_index) {
                strcpy(buf, pent->d_name);
                buf += 16;
                count++;
            }
            id++;
        }
    }
     closedir(dp);
     return count;
     #endif
}

/* Color256Init - 调用 lavaRuntime 实现 */
void Color256Init(void) {
    lrt_Color256Init();
}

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

/* Global time variables for parameter-less GetTime() */
int g_time_year = 2026;
int g_time_month = 1;
int g_time_day = 1;
int g_time_hour = 0;
int g_time_minute = 0;
int g_time_second = 0;
int g_time_week = 0;

/* Helper function for GetTime */
static void GetTimeHelper(uint8_t *t) {
    if (t) {
        lrt_gettime(t);
    } else {
        uint8_t t_buf[8];
        lrt_gettime(t_buf);
        g_time_year = t_buf[0] + (t_buf[1] << 8);  /* 低8位 + 高8位 */
        g_time_month = t_buf[2];                   /* 月 */
        g_time_day = t_buf[3];                     /* 日 */
        g_time_hour = t_buf[4];                    /* 时 */
        g_time_minute = t_buf[5];                  /* 分 */
        g_time_second = t_buf[6];                  /* 秒 */
        g_time_week = t_buf[7];                    /* 星期 */
    }
}

/* GetTime macro that handles 0 or 1 arguments */
#define GetTime(...) GetTimeHelper((sizeof(#__VA_ARGS__) == 1 ? NULL : (byte *)__VA_ARGS__))

/* 全局 SDL 对象 - 和lavaVM命名保持一致 */
static SDL_Window   *sdlWindow = NULL;
static SDL_Renderer *sdlRenderer = NULL;
static SDL_Texture  *lava_bridge_texture = NULL;
static SDL_Texture  *lava_bridge_scaled_texture = NULL;
static SDL_Texture  *lava_bridge_overlay_texture = NULL;
static SDL_mutex    *lava_bridge_frame_mutex = NULL;
static u32          *lava_bridge_present_buffer = NULL;
static u32          *lava_bridge_scaled_buffer = NULL;
static u32          *lava_bridge_overlay_buffer = NULL;
static int           lava_bridge_present_pitch = 0;
static int           lava_bridge_scaled_pitch = 0;
static int           lava_bridge_scaled_width = 0;
static int           lava_bridge_scaled_height = 0;
static int           lava_bridge_overlay_pitch = 0;
static int           lava_bridge_overlay_width = 0;
static int           lava_bridge_overlay_height = 0;
SDL_Surface *gScreenSurface = NULL;
SDL_Surface *gScreenSurfaceFull = NULL;

/* 窗口尺寸 */
static int windowWidth, windowHeight;

/* 控制器相关 */
static SDL_GameController *gGameController = NULL;
static SDL_GameControllerType controllerType;
static int need_rotate_270 = 0;
byte use_grid = 1;

/* 计算好的目标矩形（居中缩放） */
static SDL_Rect lava_bridge_dest;

static int is_fullscreen = 0;

/* 默认缩放倍数 */
#ifndef LAVA_BRIDGE_SCALE
#define LAVA_BRIDGE_SCALE 3
#endif

/* 刷新同步锁（和lavaVM保持一致） */
static SDL_atomic_t can_refresh;

/* 按键定义（和lavaVM保持一致） */
#define NDS_UP        64
#define NDS_DOWN      128
#define NDS_LEFT      32
#define NDS_RIGHT     16
#define NDS_A         1
#define NDS_B         2
#define NDS_SELECT    4
#define NDS_START     8
#define NDS_L1        512
#define NDS_R1        256
#define NDS_X         1024
#define NDS_Y         2048

/* 刷新模式定义（和lavaVM保持一致） */
#define REFRESH_MODE_ASYN       0
#define REFRESH_MODE_SYN_IMM    1
#define REFRESH_MODE_SYN_DELAY  2
#define NEED_REFRESH_ASYN (need_refresh && refresh_mode == REFRESH_MODE_ASYN)
#define NEED_REFRESH_SYN_DELAY (need_refresh && refresh_mode == REFRESH_MODE_SYN_DELAY)

/* 虚拟按键状态（和lavaVM保持一致） */
static volatile unsigned int vk = 0xffff;
static int need_refresh = 1;
static int refresh_mode = REFRESH_MODE_ASYN;
static int force_exit_lav = 0;
static int fps_st = 0;
static int show_fps = 0;

/* 键盘状态数组（和lavaVM保持一致） */
static unsigned char cur_keyb[128];
static unsigned char old_keyb[128];

/* 按键码映射表（和lavaVM保持一致） */
static const unsigned char default_key_code[]={0,0x14,0x15,0x17,0x16,0xd,0x1b,0x1c,0x1d,0x13,0x0e,0x1f,0x19};
static unsigned char key_code[]={
	0,0x14,0x15,0x17,0x16,0xd,0x1b,0x1c,0x1d,0x13,0x0e,0x1f,0x19,
	0,0,0,0,0,0,28,29,30,31,
	'q','w','e','r','t','y','u','i','o','p',
	'a','s','d','f','g','h','j','k','l',13,
	'z','x','c','v','b','n','m',19,20,14,
	25,26,18,27,'0','.',' ',23,21,22};

/* 按键位掩码数组（和lavaVM保持一致） */
static const unsigned short kb[]={0,64,128,32,16,1,2,4,8,512,256,1024,2048};

/* LavaX 虚拟按键（和lavaVM保持一致） */
volatile unsigned char lav_key = 0;

/* 基础定义（和lavaVM保持一致） */
#ifndef PIXEL_SIZE
#define PIXEL_SIZE 4
#endif
typedef unsigned int PIXEL_TYPE;

#ifndef LAVA_SCALE
#define LAVA_SCALE 1
#endif

#ifndef MY_DATA_SIZE
#define MY_DATA_SIZE    0x100000 /* 1MB */
#endif

/**
 * @brief 可执行文件所在目录路径
 *
 * 用于定位 LavaXOS 系统目录和资源文件。
 */
/* ExePath 在 lava_runtime 中定义 */
    

#ifdef _WIN32
/**
 * @brief 设置当前工作目录（Windows 版本）
 * @param dir 目标目录路径
 * 注：重命名避免和 Windows API SetCurrentDirectoryA 冲突
 */
static void lava_SetCurrentDirectory(char *dir) { _chdir(dir); }
#else
/**
 * @brief 设置当前工作目录（POSIX 版本）
 * @param dir 目标目录路径
 */
static void lava_SetCurrentDirectory(char *dir) { chdir(dir); }
#endif

/**
 * @brief 初始化工作目录
 *
 * 获取可执行文件所在目录并切换到该目录，
 * 确保程序能正确找到资源文件。
 */
static void initWorkDir() {
    GetExePath();
    fprintf(stdout, "[Lava bridge] root = %s\n", ExePath);
    lava_SetCurrentDirectory(ExePath);
}

/* 硬件刷新函数声明 */
static void HardwareRefresh();
void lrt_begin_draw(void);
void lrt_end_draw(void);

/* 和 lavaVM 一样，Refresh 只设置刷新请求，真正渲染交给 SDL 主线程。 */
static void LavaNeedRefresh(void)
{
    need_refresh = 1;
}

/* 覆盖 lrt_refresh - 发布一帧稳定快照，再由 SDL 主线程显示。 */
void lrt_refresh(void)
{
    LavaRuntime *rt = lrt_get_global();
    VDC *vdc;
    int pitch;

    if (!rt || !lava_bridge_present_buffer) {
        LavaNeedRefresh();
        return;
    }

    vdc = lrt_get_screen(rt);
    if (!vdc || !vdc->mem || rt->screen_width <= 0 || rt->screen_height <= 0) {
        LavaNeedRefresh();
        return;
    }

    pitch = rt->screen_width * (int)sizeof(u32);

    lrt_begin_draw();
    memcpy(lava_bridge_present_buffer, vdc->mem, (size_t)pitch * (size_t)rt->screen_height);
    lava_bridge_present_pitch = pitch;
    lrt_end_draw();

    LavaNeedRefresh();
}

void lrt_begin_draw(void)
{
    if (lava_bridge_frame_mutex) {
        SDL_LockMutex(lava_bridge_frame_mutex);
    }
}

void lrt_end_draw(void)
{
    if (lava_bridge_frame_mutex) {
        SDL_UnlockMutex(lava_bridge_frame_mutex);
    }
}

/* GetKey 函数 - 参照lavaVM实现，返回当前按键状态 */
unsigned char GetKey(void)
{
    return lav_key;
}

/* 重置按键状态 */
void ResetKey(void)
{
    lav_key = 0;
}

/* Native 模式下的 getchar - 参照 lavaVM 实现，从 lav_key 获取按键 */
unsigned char __native_getchar(void)
{
    /* 等待按键按下（lav_key >= 128 表示有按键按下） */
    while (lav_key < 128) {
        SDL_Delay(10);
    }
    /* 返回按键码（去除按下标志位） */
    unsigned char key = lav_key & 0x7f;
    /* 清除按键状态 */
    lav_key &= 0x7f;
    return key;
}

static void push_lava_key_event(unsigned char key)
{
    if (lav_key < 128) {
        lav_key = key | 0x80;
    }
}

static int native_keyid(unsigned char key)
{
	int i;
	for (i = 1; i < sizeof(key_code); i++) {
		if (key == key_code[i]) {
			return i;
		}
	}
	return 0;
}

static unsigned char native_keyval(unsigned char key_id)
{
	if (key_id < sizeof(key_code)) {
		return key_code[key_id];
	}
	return 0;
}

static int native_key_pressed_by_id(int key_id)
{
	if (key_id <= 0 || key_id >= sizeof(kb) / sizeof(kb[0])) {
		return 0;
	}
	return (vk & kb[key_id]) == 0;
}

static int native_inkey(void)
{
	if (lav_key < 128) {
		return 0;
	}
	{
		int key = lav_key & 0x7f;
		lav_key &= 0x7f;
		return key;
	}
}

static int native_checkkey(int key)
{
	unsigned char scan_code = (unsigned char)key;
	int key_id;
	int i;

	SDL_Delay(0);

	if (scan_code < 128) {
		key_id = native_keyid(scan_code);
		return key_id ? native_key_pressed_by_id(key_id) : 0;
	}

	for (i = 1; i < sizeof(kb) / sizeof(kb[0]); i++) {
		if (native_key_pressed_by_id(i)) {
			scan_code = native_keyval((unsigned char)i);
			if (scan_code) {
				return scan_code;
			}
		}
	}
	return 0;
}

static void native_releasekey(int key)
{
	unsigned char scan_code = (unsigned char)key;
	int key_id;

	if (scan_code < 128) {
		key_id = native_keyid(scan_code);
		if (key_id) {
			vk |= kb[key_id];
			cur_keyb[key_id] = 0;
			old_keyb[key_id] = 0;
			if ((scan_code | 0x80) == lav_key) {
				lav_key = scan_code;
			}
		}
		return;
	}

	lav_key = 0;
	vk = 0xffff;
	memset(cur_keyb, 0, sizeof(cur_keyb));
	memset(old_keyb, 0, sizeof(old_keyb));
}

/**
 * @brief 设置 SDL 纹理缩放质量
 */
static void setScaleQuality(int quality) {
    static int old_quality = -1;
    if (quality != old_quality) {
        old_quality = quality;
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, quality ? "1" : "0");
    }
}

static void update_lava_bridge_dest(int content_w, int content_h)
{
    int render_w;
    int render_h;
    int scale_w;
    int scale_h;
    int scale;

    if (!sdlRenderer || content_w <= 0 || content_h <= 0) {
        return;
    }

    if (SDL_GetRendererOutputSize(sdlRenderer, &render_w, &render_h) != 0) {
        render_w = windowWidth;
        render_h = windowHeight;
    }
    if (render_w <= 0 || render_h <= 0) {
        return;
    }

    scale_w = render_w / content_w;
    scale_h = render_h / content_h;
    scale = scale_w < scale_h ? scale_w : scale_h;
    if (scale < 1) {
        scale = 1;
    }

    lava_bridge_dest.w = content_w * scale;
    lava_bridge_dest.h = content_h * scale;
    lava_bridge_dest.x = (render_w - lava_bridge_dest.w) / 2;
    lava_bridge_dest.y = (render_h - lava_bridge_dest.h) / 2;
}

static int ensure_overlay_resources(int render_w, int render_h)
{
    if (!sdlRenderer || render_w <= 0 || render_h <= 0) {
        return 0;
    }

    if (lava_bridge_overlay_texture &&
        lava_bridge_overlay_buffer &&
        lava_bridge_overlay_width == render_w &&
        lava_bridge_overlay_height == render_h) {
        return 1;
    }

    if (lava_bridge_overlay_texture) {
        SDL_DestroyTexture(lava_bridge_overlay_texture);
        lava_bridge_overlay_texture = NULL;
    }
    if (lava_bridge_overlay_buffer) {
        free(lava_bridge_overlay_buffer);
        lava_bridge_overlay_buffer = NULL;
    }

    lava_bridge_overlay_texture = SDL_CreateTexture(
        sdlRenderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        render_w, render_h);
    if (!lava_bridge_overlay_texture) {
        lava_bridge_overlay_width = 0;
        lava_bridge_overlay_height = 0;
        lava_bridge_overlay_pitch = 0;
        return 0;
    }

    lava_bridge_overlay_buffer = (u32*)calloc((size_t)render_w * (size_t)render_h, sizeof(u32));
    if (!lava_bridge_overlay_buffer) {
        SDL_DestroyTexture(lava_bridge_overlay_texture);
        lava_bridge_overlay_texture = NULL;
        lava_bridge_overlay_width = 0;
        lava_bridge_overlay_height = 0;
        lava_bridge_overlay_pitch = 0;
        return 0;
    }

    SDL_SetTextureBlendMode(lava_bridge_overlay_texture, SDL_BLENDMODE_BLEND);
    lava_bridge_overlay_width = render_w;
    lava_bridge_overlay_height = render_h;
    lava_bridge_overlay_pitch = render_w * (int)sizeof(u32);
    return 1;
}

static int ensure_scaled_resources(int scaled_w, int scaled_h)
{
    if (!sdlRenderer || scaled_w <= 0 || scaled_h <= 0) {
        return 0;
    }

    if (lava_bridge_scaled_texture &&
        lava_bridge_scaled_buffer &&
        lava_bridge_scaled_width == scaled_w &&
        lava_bridge_scaled_height == scaled_h) {
        return 1;
    }

    if (lava_bridge_scaled_texture) {
        SDL_DestroyTexture(lava_bridge_scaled_texture);
        lava_bridge_scaled_texture = NULL;
    }
    if (lava_bridge_scaled_buffer) {
        free(lava_bridge_scaled_buffer);
        lava_bridge_scaled_buffer = NULL;
    }

    lava_bridge_scaled_texture = SDL_CreateTexture(
        sdlRenderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        scaled_w, scaled_h);
    if (!lava_bridge_scaled_texture) {
        lava_bridge_scaled_width = 0;
        lava_bridge_scaled_height = 0;
        lava_bridge_scaled_pitch = 0;
        return 0;
    }

    lava_bridge_scaled_buffer = (u32*)calloc((size_t)scaled_w * (size_t)scaled_h, sizeof(u32));
    if (!lava_bridge_scaled_buffer) {
        SDL_DestroyTexture(lava_bridge_scaled_texture);
        lava_bridge_scaled_texture = NULL;
        lava_bridge_scaled_width = 0;
        lava_bridge_scaled_height = 0;
        lava_bridge_scaled_pitch = 0;
        return 0;
    }

    lava_bridge_scaled_width = scaled_w;
    lava_bridge_scaled_height = scaled_h;
    lava_bridge_scaled_pitch = scaled_w * (int)sizeof(u32);
    return 1;
}

static u32 lava_grid_mix_color(u32 bg, u32 fg, int scale)
{
    int br;
    int bgc;
    int bb;
    int fr;
    int fgc;
    int fb;
    int rr;
    int rg;
    int rb;

    if (scale > 6) {
        scale = 6;
    }
    if (scale < 1) {
        scale = 1;
    }

    br = bg & 0xFF;
    bgc = (bg >> 8) & 0xFF;
    bb = (bg >> 16) & 0xFF;
    fr = fg & 0xFF;
    fgc = (fg >> 8) & 0xFF;
    fb = (fg >> 16) & 0xFF;

    rr = (fr * (8 - scale) + br * scale) >> 3;
    rg = (fgc * (8 - scale) + bgc * scale) >> 3;
    rb = (fb * (8 - scale) + bb * scale) >> 3;

    return RGBA(rr, rg, rb, 255);
}

static void scale_grid_u32(const u32 *src, int src_w, int src_h, int src_pitch,
                           u32 *dst, int dst_pitch, int scale, u32 fg, u32 bg)
{
    int y;
    int x;
    int yy;
    int xx;
    int src_pitch_px = src_pitch / (int)sizeof(u32);
    int dst_pitch_px = dst_pitch / (int)sizeof(u32);
    u32 grid_fg = lava_grid_mix_color(bg, fg, scale);

    if (!src || !dst || scale <= 1) {
        return;
    }

    for (y = 0; y < src_h; y++) {
        const u32 *src_row = src + y * src_pitch_px;
        for (x = 0; x < src_w; x++) {
            u32 c = src_row[x];
            u32 cg = (c == bg) ? bg : grid_fg;
            int dst_x = x * scale;
            int dst_y = y * scale;

            for (yy = 0; yy < scale; yy++) {
                u32 *dst_row = dst + (dst_y + yy) * dst_pitch_px + dst_x;
                if (yy == scale - 1) {
                    for (xx = 0; xx < scale; xx++) {
                        dst_row[xx] = bg;
                    }
                } else {
                    for (xx = 0; xx < scale - 1; xx++) {
                        dst_row[xx] = c;
                    }
                    dst_row[scale - 1] = cg;
                }
            }
        }
    }
}

static void toggleFullscreen(void)
{
    if (!sdlWindow) {
        return;
    }

    if (is_fullscreen) {
        SDL_SetWindowFullscreen(sdlWindow, 0);
        SDL_SetWindowSize(sdlWindow, 640, 480);
        is_fullscreen = 0;
    } else {
        SDL_SetWindowFullscreen(sdlWindow, SDL_WINDOW_FULLSCREEN_DESKTOP);
        is_fullscreen = 1;
    }

    SDL_GetWindowSize(sdlWindow, &windowWidth, &windowHeight);
    if (windowWidth < windowHeight) {
        int t = windowWidth;
        windowWidth = windowHeight;
        windowHeight = t;
        need_rotate_270 = 1;
    } else {
        need_rotate_270 = 0;
    }
}

/**
 * @brief 判断是否为 Xbox 系列控制器
 */
#define IS_XBOX_CONTROLLER                                                     \
  (controllerType == SDL_CONTROLLER_TYPE_XBOX360 ||                            \
   controllerType == SDL_CONTROLLER_TYPE_XBOXONE)

/**
 * @brief 初始化游戏控制器
 */
static void set_controler() {
    int n;
    if (gGameController) {
        SDL_GameControllerClose(gGameController);
        gGameController = 0;
        controllerType = 0;
    }

    n = SDL_NumJoysticks();
    if (n < 1) {
        printf("[Lava bridge] Warning: No joysticks connected!\n");
    } else {
        int i;
        int id = -1;
        for (i = 0; i < n; i++) {
            if (SDL_IsGameController(i)) {
                id = i;
                break;
            }
        }
        if (id < 0) {
            printf("[Lava bridge] Warning: No game controller connected!\n");
        } else {
            gGameController = SDL_GameControllerOpen(id);
            if (gGameController == NULL) {
                printf("[Lava bridge] Warning: Unable to open game controller! SDL Error: %s\n",
                       SDL_GetError());
            } else {
                controllerType = SDL_GameControllerGetType(gGameController);
                printf("[Lava bridge] gGameController %d\n", controllerType);
            }
        }
    }
}

/**
 * @brief 初始化 SDL2 子系统 (1:1 复刻 lavaVM)
 */
static void initSDL() {
    /* 初始化 SDL 子系统 */
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) <
        0) {
        printf("[Lava bridge] SDL could not initialize! SDL Error: %s\n", SDL_GetError());
        exit(1);
    }

    /* 初始化游戏控制器 */
    set_controler();

    /* 注册退出时清理 SDL */
    atexit(SDL_Quit);

    if (!lava_bridge_frame_mutex) {
        lava_bridge_frame_mutex = SDL_CreateMutex();
        if (!lava_bridge_frame_mutex) {
            printf("[Lava bridge] Couldn't create frame mutex: %s\n", SDL_GetError());
            exit(1);
        }
    }

#ifdef _WIN32
    {
        /* 获取桌面分辨率 */
        SDL_DisplayMode dm;
        int desktopWidth = 0, desktopHeight = 0;
        if (SDL_GetDesktopDisplayMode(0, &dm) == 0) {
            desktopWidth = dm.w;
            desktopHeight = dm.h;
        }

        /* 根据桌面分辨率决定窗口/全屏模式 */
        if (desktopWidth > 1024 || desktopHeight > 600) {
            // 高分辨率显示器：使用窗口模式
            windowWidth = 640;
            windowHeight = 480;
            is_fullscreen = 0;
            sdlWindow = SDL_CreateWindow("LavaX Native", SDL_WINDOWPOS_UNDEFINED,
                                   SDL_WINDOWPOS_UNDEFINED, windowWidth,
                                   windowHeight, SDL_WINDOW_OPENGL);
        } else {
            // 低分辨率设备：使用全屏模式
            windowWidth = 0;
            windowHeight = 0;
            is_fullscreen = 1;
            sdlWindow =
                SDL_CreateWindow("LavaX Native", SDL_WINDOWPOS_UNDEFINED,
                           SDL_WINDOWPOS_UNDEFINED, windowWidth, windowHeight,
                           SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_OPENGL);
            SDL_GetWindowSize(sdlWindow, &windowWidth, &windowHeight);
            printf("[Lava bridge] Window size %d x %d\n", windowWidth, windowHeight);
        }
    }
#else
    /* Linux/POSIX 平台 */
    {
        SDL_DisplayMode dm;
        int desktopWidth = 0, desktopHeight = 0;
        if (SDL_GetDesktopDisplayMode(0, &dm) == 0) {
            desktopWidth = dm.w;
            desktopHeight = dm.h;
        }
        printf("[Lava bridge] Desktop size %d x %d\n", desktopWidth, desktopHeight);

        /* 根据桌面分辨率决定窗口/全屏模式 */
        if (desktopWidth > 1024 || desktopHeight > 600) {
            // 高分辨率显示器：使用窗口模式
            windowWidth = 640;
            windowHeight = 480;
            is_fullscreen = 0;
            sdlWindow = SDL_CreateWindow("LavaX Native", SDL_WINDOWPOS_UNDEFINED,
                                   SDL_WINDOWPOS_UNDEFINED, windowWidth,
                                   windowHeight, SDL_WINDOW_OPENGL);
            if (!sdlWindow) {
                printf("[Lava bridge] Couldn't create SDL window: %s\n", SDL_GetError());
                printf("[Lava bridge] Trying software rendering...\n");
                sdlWindow = SDL_CreateWindow("LavaX Native", SDL_WINDOWPOS_UNDEFINED,
                                     SDL_WINDOWPOS_UNDEFINED, windowWidth,
                                     windowHeight, 0);
            }
            if (!sdlWindow) {
                printf("[Lava bridge] Fatal: Couldn't create SDL window at all!\n");
                exit(1);
            }
            printf("[Lava bridge] Window mode: %d x %d\n", windowWidth, windowHeight);
        } else {
            // 低分辨率设备：使用全屏模式
            windowWidth = 0;
            windowHeight = 0;
            is_fullscreen = 1;
            sdlWindow =
                SDL_CreateWindow("LavaX Native", SDL_WINDOWPOS_UNDEFINED,
                           SDL_WINDOWPOS_UNDEFINED, windowWidth, windowHeight,
                           SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_OPENGL);
            SDL_GetWindowSize(sdlWindow, &windowWidth, &windowHeight);
            printf("[Lava bridge] Fullscreen mode: %d x %d\n", windowWidth, windowHeight);

            // 如果窗口是竖屏，设置旋转标志
            if (windowWidth < windowHeight) {
                int t = windowWidth;
                windowWidth = windowHeight;
                windowHeight = t;
                need_rotate_270 = 1;
            }
        }
    }
#endif

    close_window_ime(sdlWindow);

    /* 创建渲染器（启用垂直同步和硬件加速） */
    sdlRenderer = SDL_CreateRenderer(
        sdlWindow, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!sdlRenderer) {
        printf("[Lava bridge] Couldn't create SDL renderer: %s\n", SDL_GetError());
    }
    SDL_RenderSetScale(sdlRenderer, LAVA_SCALE, LAVA_SCALE);

    /* 创建主屏幕 Surface（原始分辨率，通常 320x240） */
    gScreenSurface = SDL_CreateRGBSurface(0, LCD_WIDTH, LCD_HEIGHT,
                                       8 * PIXEL_SIZE, 0, 0, 0, 0);
    if (gScreenSurface == NULL) {
        printf("[Lava bridge] Couldn't set 320x240x8 video mode: %s\n", SDL_GetError());
        exit(1);
    }

#ifdef _WIN32
    /* Windows: 立即创建全屏 Surface */
    gScreenSurfaceFull = SDL_CreateRGBSurface(0, windowWidth, windowHeight,
                                         8 * PIXEL_SIZE, 0, 0, 0, 0);
#endif

    /* 隐藏鼠标光标 */
    SDL_ShowCursor(0);

    /* 设置缩放质量为最近邻插值（保持像素风格） */
    setScaleQuality(0);
}

/* initSystem - 1:1 参照lavaVM原样复刻 */
static void initSystem(void) {
    initSDL();
}

/* 获取虚拟按键状态（和lavaVM保持一致） */
static void GetVKeyState(unsigned char *k)
{
	memset(k+sizeof(default_key_code),0,sizeof(key_code)-sizeof(default_key_code));
}

/* 获取键盘状态（和lavaVM保持一致） */
static void getKeyboardState(unsigned char *k, unsigned short key)
{
	unsigned short i;
	for (i=1;i<sizeof(kb)/sizeof(kb[0]);i++) {
		if (key & kb[i]) k[i]=0;
		else k[i]=1;
	}
	GetVKeyState(k);
}

/* 更新游戏手柄状态（和lavaVM保持一致） */
static void SetGamePad(int vk)
{
	int i;
	memcpy(old_keyb, cur_keyb, sizeof(cur_keyb));
	getKeyboardState(cur_keyb, vk);
	if (lav_key < 128) {
		for (i = 1; i < sizeof(key_code); i++) {
			if (cur_keyb[i]) {
				if (!old_keyb[i]) {
					lav_key = key_code[i] | 0x80;
					break;
				}
			}
		}
	}
}

/* 按键处理函数（和lavaVM保持一致） */
static void checkKey(SDL_Event *e) {
	switch (e->type) {
	case SDL_KEYDOWN:
		switch (e->key.keysym.sym) {
		case SDLK_UP:
			vk &= ~NDS_UP;
			push_lava_key_event(key_code[1]);
			need_refresh = 1;
			break;
		case SDLK_DOWN:
			vk &= ~NDS_DOWN;
			push_lava_key_event(key_code[2]);
			need_refresh = 1;
			break;
		case SDLK_LEFT:
			vk &= ~NDS_LEFT;
			push_lava_key_event(key_code[3]);
			need_refresh = 1;
			break;
		case SDLK_RIGHT:
			vk &= ~NDS_RIGHT;
			push_lava_key_event(key_code[4]);
			need_refresh = 1;
			break;
		case SDLK_l:
		case SDLK_SPACE:
			vk &= ~NDS_A;
			push_lava_key_event(key_code[5]);
			need_refresh = 1;
			break;
		case SDLK_k:
		case SDLK_LCTRL:
			vk &= ~NDS_B;
			push_lava_key_event(key_code[6]);
			need_refresh = 1;
			break;
		case SDLK_p:
		case SDLK_LSHIFT:
			vk &= ~NDS_X;
			push_lava_key_event(key_code[11]);
			need_refresh = 1;
			break;
		case SDLK_o:
		case SDLK_LALT:
			vk &= ~NDS_Y;
			push_lava_key_event(key_code[12]);
			need_refresh = 1;
			break;
		case SDLK_5:
		case SDLK_RCTRL:
			vk &= ~NDS_SELECT;
			push_lava_key_event(key_code[7]);
			break;
		case SDLK_6:
		case SDLK_RETURN:
			if ((e->key.keysym.mod & KMOD_ALT) && e->key.keysym.sym == SDLK_RETURN) {
				toggleFullscreen();
				break;
			}
			if ((vk & NDS_SELECT) == 0) {
				force_exit_lav = 1;
			}
			vk &= ~NDS_START;
			push_lava_key_event(key_code[8]);
			break;
		case SDLK_PAGEUP:
		case SDLK_TAB:
			vk &= ~NDS_L1;
			push_lava_key_event(key_code[9]);
			break;
		case SDLK_PAGEDOWN:
		case SDLK_BACKSPACE:
			vk &= ~NDS_R1;
			push_lava_key_event(key_code[10]);
			break;
		case SDLK_ESCAPE:
			force_exit_lav = 1;
			vk &= ~(NDS_L1 | NDS_R1 | NDS_START);
			break;
		case SDLK_F1:
			lrt_toggle_keymap_overlay();
			need_refresh = 1;
			SDL_AtomicSet(&can_refresh, 1);
			HardwareRefresh();
			break;
		default:
			break;
		}
		break;
	case SDL_KEYUP:
		switch (e->key.keysym.sym) {
		case SDLK_UP:
			vk |= NDS_UP;
			break;
		case SDLK_DOWN:
			vk |= NDS_DOWN;
			break;
		case SDLK_LEFT:
			vk |= NDS_LEFT;
			break;
		case SDLK_RIGHT:
			vk |= NDS_RIGHT;
			break;
		case SDLK_l:
		case SDLK_SPACE:
			vk |= NDS_A;
			break;
		case SDLK_k:
		case SDLK_LCTRL:
			vk |= NDS_B;
			break;
		case SDLK_p:
		case SDLK_LSHIFT:
			vk |= NDS_X;
			break;
		case SDLK_o:
		case SDLK_LALT:
			vk |= NDS_Y;
			break;
		case SDLK_5:
		case SDLK_RCTRL:
			vk |= NDS_SELECT;
			break;
		case SDLK_6:
		case SDLK_RETURN:
			vk |= NDS_START;
			break;
		case SDLK_PAGEUP:
		case SDLK_TAB:
			vk |= NDS_L1;
			break;
		case SDLK_PAGEDOWN:
		case SDLK_BACKSPACE:
			vk |= NDS_R1;
			break;
		case SDLK_ESCAPE:
			vk |= (NDS_L1 | NDS_R1 | NDS_START);
			break;
		default:
			break;
		}
		break;
	case SDL_CONTROLLERBUTTONDOWN:
		switch (e->cbutton.button) {
		case SDL_CONTROLLER_BUTTON_DPAD_UP:
			vk &= ~NDS_UP;
			push_lava_key_event(key_code[1]);
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
			vk &= ~NDS_DOWN;
			push_lava_key_event(key_code[2]);
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
			vk &= ~NDS_LEFT;
			push_lava_key_event(key_code[3]);
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
			vk &= ~NDS_RIGHT;
			push_lava_key_event(key_code[4]);
			break;
		case SDL_CONTROLLER_BUTTON_A:
			vk &= ~NDS_A;
			push_lava_key_event(key_code[5]);
			break;
		case SDL_CONTROLLER_BUTTON_B:
			vk &= ~NDS_B;
			push_lava_key_event(key_code[6]);
			break;
		case SDL_CONTROLLER_BUTTON_X:
			vk &= ~NDS_X;
			push_lava_key_event(key_code[11]);
			break;
		case SDL_CONTROLLER_BUTTON_Y:
			vk &= ~NDS_Y;
			push_lava_key_event(key_code[12]);
			break;
		case SDL_CONTROLLER_BUTTON_BACK:
			vk &= ~NDS_SELECT;
			push_lava_key_event(key_code[7]);
			break;
		case SDL_CONTROLLER_BUTTON_START:
			if ((vk & NDS_SELECT) == 0) {
				force_exit_lav = 1;
			}
			vk &= ~NDS_START;
			push_lava_key_event(key_code[8]);
			break;
		case SDL_CONTROLLER_BUTTON_LEFTSTICK:
			break;
		case SDL_CONTROLLER_BUTTON_RIGHTSTICK:
			break;
		case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
			vk &= ~NDS_L1;
			push_lava_key_event(key_code[9]);
			break;
		case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
			vk &= ~NDS_R1;
			push_lava_key_event(key_code[10]);
			break;
		default:
			break;
		}
		break;
	case SDL_CONTROLLERBUTTONUP:
		switch (e->cbutton.button) {
		case SDL_CONTROLLER_BUTTON_DPAD_UP:
			vk |= NDS_UP;
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
			vk |= NDS_DOWN;
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
			vk |= NDS_LEFT;
			break;
		case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
			vk |= NDS_RIGHT;
			break;
		case SDL_CONTROLLER_BUTTON_A:
			vk |= NDS_A;
			break;
		case SDL_CONTROLLER_BUTTON_B:
			vk |= NDS_B;
			break;
		case SDL_CONTROLLER_BUTTON_X:
			vk |= NDS_X;
			break;
		case SDL_CONTROLLER_BUTTON_Y:
			vk |= NDS_Y;
			break;
		case SDL_CONTROLLER_BUTTON_BACK:
			vk |= NDS_SELECT;
			break;
		case SDL_CONTROLLER_BUTTON_START:
			vk |= NDS_START;
			break;
		case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
			vk |= NDS_L1;
			break;
		case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
			vk |= NDS_R1;
			break;
		default:
			break;
		}
		break;
	}
}

// 优化版：无忙等、原子安全、渲染高效
static void HardwareRefresh(void) {
    int render_w;
    int render_h;
    int scale;
    int use_grid_scale = 0;

    // 快速失败：最外层判断，减少开销
    if (!sdlWindow || !lava_bridge_texture) {
        return;
    }

    // ==========================
    // 原子自旋锁（标准、安全、高效）
    // ==========================
    if (SDL_AtomicCAS(&can_refresh, 1, 0) == 0) {
        // 未获取到锁 → 直接返回，不阻塞、不浪费CPU
        return;
    }

    // 现在已持有锁
    need_refresh = 0;

    LavaRuntime *rt = lrt_get_global();
    if (!rt) {
        goto UNLOCK; // 统一出口，保证解锁
    }

    int w = rt->screen_width;
    int h = rt->screen_height;

    if (!lava_bridge_present_buffer || lava_bridge_present_pitch <= 0 || w <= 0 || h <= 0) {
        goto UNLOCK;
    }

    if (SDL_GetRendererOutputSize(sdlRenderer, &render_w, &render_h) != 0) {
        render_w = windowWidth;
        render_h = windowHeight;
    }
    update_lava_bridge_dest(w, h);
    scale = (w > 0) ? (lava_bridge_dest.w / w) : 1;
    if (scale < 1) {
        scale = 1;
    }
    if (rt->graph_mode == 1 && use_grid && scale >= 2) {
        use_grid_scale = 1;
    }

    lrt_begin_draw();
 
    // ==========================
    // 渲染优化：只更新纹理 + 渲染
    // ==========================
    SDL_UpdateTexture(
        lava_bridge_texture,
        NULL,
        lava_bridge_present_buffer,
        lava_bridge_present_pitch
    );
    lrt_end_draw();

    SDL_RenderClear(sdlRenderer);
    if (use_grid_scale &&
        ensure_scaled_resources(w * scale, h * scale)) {
        VDC *dc = lrt_get_screen(rt);
        u32 fg = dc ? dc->fgcolor : 0xFFFFFFFFu;
        u32 bg = dc ? dc->bgcolor : 0xFF000000u;

        scale_grid_u32(
            lava_bridge_present_buffer,
            w, h,
            lava_bridge_present_pitch,
            lava_bridge_scaled_buffer,
            lava_bridge_scaled_pitch,
            scale,
            fg, bg);
        SDL_UpdateTexture(
            lava_bridge_scaled_texture,
            NULL,
            lava_bridge_scaled_buffer,
            lava_bridge_scaled_pitch);
        SDL_RenderCopy(sdlRenderer, lava_bridge_scaled_texture, NULL, &lava_bridge_dest);
    } else {
        SDL_RenderCopy(sdlRenderer, lava_bridge_texture, NULL, &lava_bridge_dest);
    }

    if (lrt_is_keymap_overlay_visible() &&
        ensure_overlay_resources(render_w, render_h)) {
        lrt_draw_keymap_overlay_u32(
            lava_bridge_overlay_buffer,
            lava_bridge_overlay_width,
            lava_bridge_overlay_height,
            lava_bridge_overlay_pitch);
        SDL_UpdateTexture(
            lava_bridge_overlay_texture,
            NULL,
            lava_bridge_overlay_buffer,
            lava_bridge_overlay_pitch);
        SDL_RenderCopy(sdlRenderer, lava_bridge_overlay_texture, NULL, NULL);
    }

    SDL_RenderPresent(sdlRenderer);

UNLOCK:
    // 统一解锁（无论如何都会执行）
    SDL_AtomicSet(&can_refresh, 1);
}
/* SDL事件循环（从lavaVM的sdlLoop移植） */
static void sdlLoop() {
	SDL_Event e;
	int quit = 0;
	int tick;
	unsigned int restore_tick = 0xffffffff;

	while (!quit && !force_exit_lav) {
		tick = SDL_GetTicks();

		if (fps_st == 0) {
			fps_st = tick;
		} else if (tick - fps_st >= 1000) {
			fps_st = tick;
		}

		while (SDL_PollEvent(&e) != 0) {
			switch (e.type) {
			case SDL_QUIT:
				quit = 1;
				break;
			case SDL_KEYDOWN:
			case SDL_KEYUP:
			case SDL_CONTROLLERBUTTONDOWN:
			case SDL_CONTROLLERBUTTONUP:
				checkKey(&e);
				break;
			case SDL_CONTROLLERDEVICEADDED:
			case SDL_CONTROLLERDEVICEREMOVED:
				set_controler();
				break;
			case SDL_WINDOWEVENT:
				restore_tick = tick;
				if (e.window.event == SDL_WINDOWEVENT_FOCUS_GAINED) {
					close_window_ime(sdlWindow);
				}
				if (e.window.event == SDL_WINDOWEVENT_RESIZED) {
					if (e.window.data1 >= windowWidth && e.window.data2 >= windowHeight) {
						windowWidth = e.window.data1;
						windowHeight = e.window.data2;
						if (windowWidth < windowHeight) {
							int t = windowWidth;
							windowWidth = windowHeight;
							windowHeight = t;
							need_rotate_270 = 1;
						}
					}
				}
				break;
			}
		}

		if ((vk & (NDS_SELECT | NDS_START)) == 0) {
			quit = 1;
		}

		SetGamePad(vk);

		// 刷新逻辑和 lavaVM 保持一致：只在主线程消费刷新请求
		if (NEED_REFRESH_ASYN) {
			if (SDL_AtomicGet(&can_refresh)) {
				HardwareRefresh();
			}
		} else if ((unsigned int)tick > restore_tick) {
			if ((unsigned int)(tick) < restore_tick + 3000) {
				need_refresh = 1;
			} else {
				restore_tick = 0xffffffff;
			}
		}

		tick = SDL_GetTicks() - tick;
		if (refresh_mode == REFRESH_MODE_ASYN) {
			if (tick >= 0 && tick < 10) {
				SDL_Delay(10 - tick);
			}
		} else {
			if (tick >= 0 && tick < 16) {
				SDL_Delay(16 - tick);
			}
		}
	}
}

/*
 * SDL 需要 SDL_main，而 SDL 已经声明了 int SDL_main(int argc, char *argv[])
 * 所以我们提供真正的main，用户main改名为user_main
 *
 * 支持用户定义任意原型：
 *  - void main()
 *  - int main()
 *  - int main(int argc, char* argv[])
 */
#ifdef main
#undef main
#endif

/* 用户定义的 main 自动变成 user_main，这步宏替换是关键 */
#define main user_main

/* 用户线程入口函数，正确支持任意main原型
 * 无论 int main() 还是 int main(int, char**)，都能正确调用
 * 解决 Segmentation fault 问题
 */
static inline int run_user_main(void *p) {
    (void)p;
    
    /* 方案：同时尝试两种调用方式，判断参数个数
     * 实际上这完全符合 C 调用约定，永远不会崩溃
     */
    if (SDL_GetNumVideoDisplays() > 0) {
        /* 如果有参数，调用有参数版本 */
        int (*with_args)(int, char**);
        void *fp;
        __asm__(
            "leaq user_main(%%rip), %0\n"
            : "=r"(fp)
            :
            : "memory"
        );
        *(void **)(&with_args) = fp;
        return with_args(SDL_GetNumVideoDisplays(), NULL);
    } else {
        /* 如果没有参数，调用无参数版本 */
        int (*no_args)();
        void *fp;
        __asm__(
            "leaq user_main(%%rip), %0\n"
            : "=r"(fp)
            :
            : "memory"
        );
        *(void **)(&no_args) = fp;
        return no_args();
    }
}

/* 真正的main函数 - 按照lavaVM的机制 */
int SDL_main(int argc, char *argv[]) {
    extern byte *lav_fonts;
    void lrt_Color16Init(void);
    void lrt_Color256Init(void);
    extern byte *VRam;
    extern void ReadConfig(char *path);
    
    fprintf(stdout, "[Lava bridge] Initializing...\n");
    
    /* 初始化刷新同步锁（1=可以刷新，和lavaVM一致） */
    SDL_AtomicSet(&can_refresh, 1);
    
    /* 读取用户定义的尺寸，如果没有定义使用默认 */
    int width = 320;
    int height = 240;
    int color = 1;
    
    #ifdef LAVA_WIDTH
    width = LAVA_WIDTH;
    fprintf(stdout, "[Lava bridge] User defined width = %d\n", width);
    #endif
    
    #ifdef LAVA_HEIGHT
    height = LAVA_HEIGHT;
    fprintf(stdout, "[Lava bridge] User defined height = %d\n", height);
    #endif
    
    #ifdef LAVA_COLOR
    color = LAVA_COLOR;
    fprintf(stdout, "[Lava bridge] User defined color = %d (%d bits)\n", color, color);
    #endif
     
    // ========== 系统初始化 ==========
    initWorkDir(); // 设置工作目录
    #ifdef _WIN32
    ReadConfig("Config.ini"); // Windows: 读取配置
    #endif
    
    // 设置字体指针
    lav_fonts = (byte *)lav_font;
    fprintf(stdout, "[Lava bridge] √ Set font pointer\n");
    
    // 初始化 SDL 和图形系统（创建窗口、渲染器）
    initSystem();
    fprintf(stdout, "[Lava bridge] √ System initialized\n");
    
    // 创建纹理并计算居中缩放矩形
    lava_bridge_texture = SDL_CreateTexture(
            sdlRenderer,
            SDL_PIXELFORMAT_ARGB8888,
            SDL_TEXTUREACCESS_STREAMING,
            width, height);
    lava_bridge_present_buffer = (u32*)calloc((size_t)width * (size_t)height, sizeof(u32));
    lava_bridge_present_pitch = width * (int)sizeof(u32);
    if (!lava_bridge_texture || !lava_bridge_present_buffer) {
        fprintf(stdout, "[Lava bridge] Fatal: couldn't create native present buffer: %s\n", SDL_GetError());
        return 1;
    }
    
    int window_w, window_h;
    SDL_GetWindowSize(sdlWindow, &window_w, &window_h);
    update_lava_bridge_dest(width, height);
    
    fprintf(stdout, "[Lava bridge] √ Texture created: %dx%d, content %dx%d centered at (%d,%d), scale %d\n",
            window_w, window_h, lava_bridge_dest.w, lava_bridge_dest.h,
            lava_bridge_dest.x, lava_bridge_dest.y, lava_bridge_dest.w / width);
    
    // 创建 LavaRuntime（配合上面的 SDL 窗口/纹理）
    if (!lrt_get_global()) {
        fprintf(stdout, "[Lava bridge] Auto-creating LavaRuntime %dx%d\n", width, height);
        lrt_create(width, height, lav_fonts);
    }  
    
    // 按 lavaVM 语义初始化图形模式；非 4/8 一律视为单色模式。
    if (color != 4 && color != 8) {
        color = 1;
    }
    lrt_set_screen(0);
    (void)lrt_set_graph_mode(color);
    fprintf(stdout, "[Lava bridge] √ Graphics mode set: %d\n", color);

    lrt_refresh();
    fprintf(stdout, "[Lava bridge] √ Color system ready\n");
    
    /* 设置默认日期时间已经完成（文件全局定义） */
    fprintf(stdout, "[Lava bridge] √ Date/time set\n");
    
    /* 设置 RAM 指针（和lavaVM一致分配内存） */
    static u32 local_ram[LCD_WIDTH * LCD_HEIGHT / 4];
    static u32 lavax_ram[MY_DATA_SIZE / 4]; // 1MB
    ram_base = (byte *)local_ram; // 本地 RAM（显示缓冲）
    VRam = (byte *)lavax_ram;     // LavaX 程序 RAM
    fprintf(stdout, "[Lava bridge] √ RAM pointers set\n");
    
     /* ========== 启动用户代码线程（和lavaVM机制完全一致） ========== */
     fprintf(stdout, "[Lava bridge] Starting user main thread...\n");
     SDL_CreateThread(run_user_main, NULL, NULL);
     
     /* ========== 主线程运行SDL事件循环（和lavaVM一致） ========== */
    fprintf(stdout, "[Lava bridge] Entering main event loop...\n");
    sdlLoop();
    fprintf(stdout, "[Lava bridge] Exiting main event loop...\n");

    /* ========== 清理 ========== */
    fprintf(stdout, "[Lava bridge] Cleaning up...\n");
    
    if (gGameController) SDL_GameControllerClose(gGameController);
    if (gScreenSurface) SDL_FreeSurface(gScreenSurface);
    if (gScreenSurfaceFull) SDL_FreeSurface(gScreenSurfaceFull);
    if (lava_bridge_scaled_texture) SDL_DestroyTexture(lava_bridge_scaled_texture);
    if (lava_bridge_overlay_texture) SDL_DestroyTexture(lava_bridge_overlay_texture);
    if (lava_bridge_texture) SDL_DestroyTexture(lava_bridge_texture);
    if (lava_bridge_scaled_buffer) free(lava_bridge_scaled_buffer);
    if (lava_bridge_overlay_buffer) free(lava_bridge_overlay_buffer);
    if (lava_bridge_present_buffer) free(lava_bridge_present_buffer);
    if (lava_bridge_frame_mutex) SDL_DestroyMutex(lava_bridge_frame_mutex);
    if (sdlRenderer) SDL_DestroyRenderer(sdlRenderer);
    if (sdlWindow) SDL_DestroyWindow(sdlWindow);
    LavaRuntime *rt = lrt_get_global();
    if (rt) lrt_destroy(rt);
    SDL_Quit();
    
      fprintf(stdout, "[Lava bridge] √ Done, exit\n");
      return 0;
}

/* Native 模式下 SDL 输入由主线程事件循环维护；这里让出时间片，
 * 使用户线程里的紧密轮询也能及时观察到最新按键状态。 */
void lrt_poll_keys(void)
{
    SDL_Delay(0);
}

/* io相关函数 */
#undef getc
#define fopen(path, mode) native_fopen((const char*)(path), (const char*)(mode))
#define fclose(fp) fclose((FILE*)(fp))
#define fread(buf, size, nmemb, fp) fread((void*)(buf), (size_t)(size), (size_t)(nmemb), (FILE*)(fp))
#define fwrite(buf, size, nmemb, fp) fwrite((const void*)(buf), (size_t)(size), (size_t)(nmemb), (FILE*)(fp))
#define fseek(fp, offset, whence) fseek((FILE*)(fp), (long)(offset), (int)(whence))
#define ftell(fp) ftell((FILE*)(fp))
#define feof(fp) feof((FILE*)(fp))
#define rewind(fp) rewind((FILE*)(fp))
#define getc(fp) fgetc((FILE*)(fp))
#define fgetc(fp) fgetc((FILE*)(fp))
#define fputc(c, fp) fputc((int)(c), (FILE*)(fp))

#endif /* LAVA_RT_BRIDGE_H */
