/**
 * @file main.c
 * @brief LavaX 虚拟机主程序入口 - SDL2 版本
 *
 * 本文件是 LavaX 虚拟机 (lvm2) 的主程序入口，负责：
 * - SDL2 库的初始化（视频、游戏控制器、触摸设备）
 * - 窗口和渲染器的创建与管理
 * - 键盘、手柄、触摸事件的处理和映射
 * - 主循环逻辑（事件轮询、帧率控制、屏幕刷新）
 * - FPS 显示功能
 * - 单元测试模式支持
 * - 全屏/窗口模式切换
 *
 * 主要函数：
 * - main(): 程序入口，解析命令行参数，初始化系统
 * - initSDL(): 初始化 SDL2 子系统
 * - sdlLoop(): 主事件循环
 * - HardwareRefresh(): 硬件刷新屏幕
 * - checkKey(): 处理键盘和手柄输入
 *
 * 依赖关系：
 * - SDL2 库（视频、游戏控制器、触摸）
 * - lava.c: 字节码解释器核心 (main_loop)
 * - graph_vw.c: 图形库
 * - lcd.c: 调色板和缩放算法
 * - file.c: 文件系统
 * - hardware.c: 硬件抽象层
 * - platform.h: 跨平台支持
 *
 * @author LeeSoft
 * @date 2003-2026
 */

#include "../common/platform.h" /* 跨平台支持，Windows下UTF-8转GBK */
#include "base.h"
#include "type.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_syswm.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* 使用 SDL 原子操作实现刷新同步锁 */
/**
 * @brief 刷新同步锁（SDL 原子整数）
 *
 * 使用 SDL 原子操作实现线程安全的刷新锁：
 * - 1 表示可以刷新（空闲状态）
 * - 0 表示正在刷新中（锁定状态）
 *
 * 相比 volatile int，SDL_atomic_t 提供了：
 * - 内存屏障保证（避免编译器/CPU 重排序）
 * - 原子性保证（避免竞态条件）
 * - 跨平台一致性
 */
static SDL_atomic_t can_refresh;



#ifdef USE_SDL2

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
#endif

/* ========== 平台相关头文件和宏定义 ========== */

#ifdef _WIN32
#undef main /* 取消 SDL 的 main 宏重定义 */
#include <direct.h>
#include <imm.h>
#include <windows.h>

#define getcwd _getcwd /* Windows 使用 _getcwd */
#else
#include <unistd.h>
#endif

#ifdef _WIN32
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
static void close_window_ime(SDL_Window *window) {
  (void)window;
}
#endif

/**
 * @brief 判断是否使用无缩放纹理模式
 *
 * 当屏幕尺寸较小时（Windows: 宽<=240且高<240，其他平台: 宽高均<=160），
 * 直接使用全屏表面渲染，避免缩放带来的性能开销和画质损失。
 */
#ifdef _WIN32
#define NO_SCALE_TEXTURE ((ScreenWidth <= 240 && ScreenHeight < 240))
#else
#define NO_SCALE_TEXTURE ((ScreenWidth <= 160 && ScreenHeight <= 160))
#endif

/**
 * @brief 判断当前控制器是否为 Xbox 系列
 *
 * Xbox 控制器的 A/B 和 X/Y 按钮布局与 Nintendo/PlayStation 相反，
 * 需要特殊处理以提供一致的按键体验。
 */
#define IS_XBOX_CONTROLLER                                                     \
  (controllerType == SDL_CONTROLLER_TYPE_XBOX360 ||                            \
   controllerType == SDL_CONTROLLER_TYPE_XBOXONE)

/* ========== 外部变量和函数声明 ========== */

/* 来自 lava.c - 字节码解释器 */
extern byte *ram_base;                /* RAM 基地址 */
extern byte use_grid;                 /* 网格显示开关 */
extern int ScreenWidth, ScreenHeight; /* 当前屏幕尺寸 */

/* 来自 font.c - 字体数据 */
extern unsigned char lav_font[];

/* 来自 lava.c - 主循环 */
extern void main_loop();

/* 来自 file.c - 文件操作 */
extern FILE *fopen_gb(char *filename, char *mode); /* 支持 GBK 路径的文件打开 */
extern int utf8_to_gb(char *utf8, char *gb);       /* UTF-8 转 GBK 编码 */

/* 来自 graph_vw.c - 图形刷新 */
extern void DmaRefresh(SDL_Surface *gScreenSurface);

/* 来自 gui.c - 虚拟手柄界面 */
extern void gui_init(SDL_Renderer *sdlRenderer, int width, int height);
extern void gui_render(SDL_Renderer *sdlRenderer);
extern int gui_finger(SDL_Event *e);

/* 来自本文件 - 窗口调整 */
void Adjust_Window(int width, int height, int force);

/* ========== 全局变量定义 ========== */

/** @brief 字体数据指针，指向内置字库 */
byte *lav_fonts;

/**
 * @brief 虚拟按键状态
 *
 * 16位无符号整数，每一位代表一个按键的状态：
 * - 位为 0 表示按键按下
 * - 位为 1 表示按键释放
 *
 * 按键位定义见 base.h 中的 NDS_* 宏
 * 初始值 0xffff 表示所有按键都处于释放状态
 */
static unsigned int vk = 0xffff;

/**
 * @brief 本地 RAM 缓冲区（用于显示缓冲）
 *
 * 大小为 LCD_WIDTH * LCD_HEIGHT 像素，用于存储屏幕内容。
 * 使用 u32 类型确保 4 字节对齐，这在 ARM 架构上很重要，
 * 否则可能导致内存访问错误或性能下降。
 */
static u32 local_ram[LCD_WIDTH * LCD_HEIGHT / 4];

/**
 * @brief LavaX 程序数据 RAM
 *
 * 大小为 MY_DATA_SIZE（通常为 1MB），用于存储 LavaX 程序的运行时数据。
 * 同样使用 u32 类型确保对齐。
 */
static u32 lavax_ram[MY_DATA_SIZE / 4]; // 1MB

/* ========== SDL 相关全局变量 ========== */

/** @brief 主屏幕 Surface（原始分辨率，通常 320x240） */
SDL_Surface *gScreenSurface = NULL;

/** @brief 全屏 Surface（窗口/全屏分辨率） */
SDL_Surface *gScreenSurfaceFull = NULL;

/** @brief 当前用于渲染的 Surface */
SDL_Surface *gCurrSurface = NULL;

/** @brief SDL 窗口句柄 */
static SDL_Window *sdlWindow;

/** @brief SDL 渲染器句柄 */
static SDL_Renderer *sdlRenderer;

/* 默认缩放倍数 */
#ifndef LAVA_SCALE
#define LAVA_SCALE 1
#endif

/** @brief 游戏控制器句柄 */
static SDL_GameController *gGameController = NULL;

/** @brief 窗口宽度（像素） */
static int windowWidth, windowHeight;

/** @brief 控制器类型（用于区分 Xbox/PlayStation/Nintendo 等） */
static SDL_GameControllerType controllerType;

/**
 * @brief 需要刷新标志
 *
 * 当屏幕内容改变时设置此标志，主循环会据此触发刷新。
 */
int need_refresh = 1;

/**
 * @brief 刷新模式
 *
 * - REFRESH_MODE_ASYN: 异步刷新模式（默认）
 * - REFRESH_MODE_SYN_DELAY: 同步延迟刷新模式
 */
int refresh_mode = REFRESH_MODE_ASYN;

/**
 * @brief 强制退出 LavaX 程序标志
 *
 * 当用户按下退出组合键（Select+Start 或 ESC）时设置，
 * 字节码解释器会检测此标志并退出当前程序。
 */
int force_exit_lav = 0;

/**
 * @brief 单程序模式标志
 *
 * 当命令行直接指定 .lav 文件时为 1，
 * 程序退出时整个虚拟机也会退出（不返回 Shell）。
 */
int single_program_mode = 0; // 单程序模式：命令行指定.lav文件时退出lvm2

/**
 * @brief 详细模式标志
 *
 * 默认启用，将所有调试信息输出到控制台。
 */
int verbose_mode = 0; // 默认启用详细模式

/** @brief 显示按键映射帮助标志 */
static int show_keymap = 0;

/**
 * @brief 需要 270 度旋转标志
 *
 * 当窗口宽度小于高度时（竖屏设备），需要旋转画面。
 */
static int need_rotate_270 = 0;

/**
 * @brief 全屏模式标志
 *
 * 1 表示全屏模式，0 表示窗口模式。
 * 默认为全屏模式。
 */
static int is_fullscreen = 1; // 默认全屏模式

#ifdef _WIN32
/** @brief 系统默认宽度（仅 Windows） */
static int sys_width = 320;
/** @brief 系统默认高度（仅 Windows） */
static int sys_height = 240;
#endif

/**
 * @brief 可执行文件所在目录路径
 *
 * 用于定位 LavaXOS 系统目录和资源文件。
 */
char ExePath[260];

/* ========== FPS 显示相关变量 ========== */

/** @brief FPS 统计起始时间 */
static int fps_st = 0;

/** @brief 是否显示 FPS */
static int show_fps = 0;

/** @brief 当前秒内需要的帧数（由程序请求） */
static int fps_need_frames_curr, fps_frames_curr;

/* ========== 单元测试模式相关全局变量 ========== */

/** @brief 是否为单元测试模式 */
static int unit_test_mode = 0;

/** @brief 测试目录路径 */
static char unit_test_dir[260] = "";

/** @brief 测试函数名 */
char unit_test_func[256] = "";

/** @brief 测试开始时间（毫秒） */
static unsigned int unit_test_start_tick = 0;

/** @brief FPS 统计：需要的帧数和实际帧数 */
static int fps_need_frames, fps_frames;

/* ========== 消息显示字体数据 ========== */

/**
 * @brief 8x8 像素字符点阵数据
 *
 * 用于在屏幕上显示 FPS、按键映射等调试信息。
 * 每个字符 8 字节，每字节代表一行像素。
 */
static byte mesCHAR[][8] = {
    {0x38, 0x4c, 0xc6, 0xc6, 0xc6, 0x64, 0x38, 0x00}, // 0
    {0x18, 0x38, 0x18, 0x18, 0x18, 0x18, 0x7e, 0x00}, // 1
    {0x7c, 0xc6, 0x0e, 0x3c, 0x78, 0xe0, 0xfe, 0x00}, // 2
    {0x7e, 0x0c, 0x18, 0x3c, 0x06, 0xc6, 0x7c, 0x00}, // 3
    {0x1c, 0x3c, 0x6c, 0xcc, 0xfe, 0x0c, 0x0c, 0x00}, // 4
    {0xfc, 0xc0, 0xfc, 0x06, 0x06, 0xc6, 0x7c, 0x00}, // 5
    {0x3c, 0x60, 0xc0, 0xfc, 0xc6, 0xc6, 0x7c, 0x00}, // 6
    {0xfe, 0xc6, 0x0c, 0x18, 0x30, 0x30, 0x30, 0x00}, // 7
    {0x7c, 0xc6, 0xc6, 0x7c, 0xc6, 0xc6, 0x7c, 0x00}, // 8
    {0x7c, 0xc6, 0xc6, 0x7e, 0x06, 0x0c, 0x78, 0x00}, // 9
    {0x00, 0x30, 0x30, 0x00, 0x30, 0x30, 0x00, 0},    //:
    {0x00, 0x00, 0x00, 0x00, 0x30, 0x30, 0x00, 0},    //.
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0},    //
    {0x00, 0x00, 0x00, 0xff, 0x00, 0x00, 0x00, 0},    //-
    {0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80, 0},    // /
    {0x0c, 0x0c, 0x18, 0x10, 0x00, 0x60, 0x60, 0},    //!
    {0x3c, 0x42, 0x99, 0xa1, 0xa1, 0x99, 0x42, 0x3c},
    {0x38, 0x6c, 0xc6, 0xc6, 0xfe, 0xc6, 0xc6, 0x00}, // A
    {0xfc, 0xc6, 0xc6, 0xfc, 0xc6, 0xc6, 0xfc, 0x00}, // B
    {0x3c, 0x66, 0xc0, 0xc0, 0xc0, 0x66, 0x3c, 0x00}, // C
    {0xf8, 0xcc, 0xc6, 0xc6, 0xc6, 0xcc, 0xf8, 0x00}, // D
    {0xfe, 0xc0, 0xc0, 0xfc, 0xc0, 0xc0, 0xfe, 0x00}, // E
    {0xfe, 0xc0, 0xc0, 0xfc, 0xc0, 0xc0, 0xc0, 0x00}, // F
    {0x3e, 0x60, 0xc0, 0xce, 0xc6, 0x66, 0x3e, 0x00}, // G
    {0xc6, 0xc6, 0xc6, 0xfe, 0xc6, 0xc6, 0xc6, 0x00}, // H
    {0x7e, 0x18, 0x18, 0x18, 0x18, 0x18, 0x7e, 0x00}, // I
    {0x1e, 0x06, 0x06, 0x06, 0xc6, 0xc6, 0x7c, 0x00}, // J
    {0xc6, 0xcc, 0xd8, 0xf0, 0xf8, 0xdc, 0xce, 0x00}, // K
    {0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x7e, 0x00}, // L
    {0xc6, 0xee, 0xfe, 0xfe, 0xd6, 0xc6, 0xc6, 0x00}, // M
    {0xc6, 0xe6, 0xf6, 0xfe, 0xde, 0xce, 0xc6, 0x00}, // N
    {0x7c, 0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0x7c, 0x00}, // O
    {0xfc, 0xc6, 0xc6, 0xc6, 0xfc, 0xc0, 0xc0, 0x00}, // P
    {0x7c, 0xc6, 0xc6, 0xc6, 0xde, 0xcc, 0x7a, 0x00}, // Q
    {0xfc, 0xc6, 0xc6, 0xce, 0xf8, 0xdc, 0xce, 0x00}, // R
    {0x78, 0xcc, 0xc0, 0x7c, 0x06, 0xc6, 0x7c, 0x00}, // S
    {0x7e, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00}, // T
    {0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0xc6, 0x7c, 0x00}, // U
    {0xc6, 0xc6, 0xc6, 0xee, 0x7c, 0x38, 0x10, 0x00}, // V
    {0xc6, 0xc6, 0xd6, 0xfe, 0xfe, 0xee, 0xc6, 0x00}, // W
    {0xc6, 0xee, 0x7c, 0x38, 0x7c, 0xee, 0xc6, 0x00}, // X
    {0x66, 0x66, 0x66, 0x3c, 0x18, 0x18, 0x18, 0x00}, // Y
    {0xfe, 0x0e, 0x1c, 0x38, 0x70, 0xe0, 0xfe, 0x00}, // Z
    {0x18, 0x18, 0x18, 0xff, 0xff, 0x18, 0x18, 0x18}, //+
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xff}  // _
};

/**
 * @brief 在 Surface 上绘制单个字符
 *
 * 使用内置的 8x8 点阵字体绘制一个字符。
 *
 * @param g        目标像素缓冲区指针
 * @param pad      每行像素后的填充字节数（pitch - 8*PIXEL_SIZE）
 * @param c        要绘制的字符（ASCII）
 * @param color    前景色（字符颜色）
 * @param bkcolor  背景色，-1 表示透明背景
 */
static void mesDrawChar(byte *g, int pad, int c, int color, int bkcolor) {
  int i, j, mask;
  int transparent = (bkcolor == -1);

  // 将小写字母转换为大写（字体数据只有大写）
  if (c >= 'a' && c <= 'z') {
    c = c - 'a' + 'A';
  }

  // 将字符映射到字体数据索引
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
  case '_':
    c = 0x5c;
    break; // 0x5c = 92, 92-'0'=44，索引 44 是下划线
  case '!':
    c = 0x3f;
    break;
  case '/':
    c = 0x3e;
    break;
  case '+':
    c = 0x5b;
    break; // 0x5b = 91, 91-'0'=43，索引 43 是 + 号
  }
  c -= '0';

  // 逐像素绘制字符
  for (i = 0; i < 8; i++) {
    mask = 0x80; // 从最高位开始
    for (j = 0; j < 8; j++) {
      if (mesCHAR[c][i] & mask)
        *(PIXEL_TYPE *)g = color; // 绘制前景色
      else if (!transparent)
        *(PIXEL_TYPE *)g = bkcolor; // 绘制背景色（非透明模式）
      g += PIXEL_SIZE;
      mask >>= 1;
    }
    g += pad - 8 * PIXEL_SIZE; // 跳到下一行
  }
}

/**
 * @brief 在 Surface 上绘制字符串
 *
 * 使用 mesDrawChar 逐个绘制字符，形成字符串。
 *
 * @param g        目标像素缓冲区指针
 * @param pad      每行像素后的填充字节数
 * @param s        要绘制的字符串（ASCII）
 * @param color    前景色
 * @param bkcolor  背景色，-1 表示透明背景
 */
static void mesDrawString(byte *g, int pad, char *s, int color, int bkcolor) {
  while (*s) {
    mesDrawChar(g, pad, *s, color, bkcolor);
    g += 8 * PIXEL_SIZE; // 移动到下一个字符位置（8像素宽）
    s++;
  }
}

/**
 * @brief 绘制按键映射帮助面板
 *
 * 在屏幕中央显示一个半透明面板，列出所有键盘和手柄按键映射。
 * 用户按 F1 键可以切换显示/隐藏。
 *
 * 面板内容包括：
 * - 键盘到游戏按键的映射
 * - 手柄按键映射
 * - 特殊组合键（退出、FPS显示、网格等）
 * - 版本信息
 */
static void draw_keymap_sdl() {
  byte *g;
  int x, y, i, j;
  // 居中面板：更宽以便于阅读
  int box_w = 235, box_h = 140;
  int box_x = (LCD_WIDTH - box_w) / 2;
  int box_y = (LCD_HEIGHT - box_h) / 2;

  // 四列布局：按键1、动作1、按键2、动作2
  char *keymap[][4] = {{"Arrows", "D-Pad", "Tab/PgUp", "L1"},
                       {"L/Space", "A", "BS/PgDn", "R1"},
                       {"K/LCtrl", "B", "L1+SEL", "FPS"},
                       {"P/LShift", "X", "R1+SEL", "Grid"},
                       {"O/LAlt", "Y", "Select", "Menu"},
                       {"5/RCtrl", "SEL", "6/Enter", "Start"},
                       {"SEL+START", "Exit", "Alt+Ent", "Full"},
                       {NULL, NULL, NULL, NULL}};

  // 绘制半透明背景（50% 透明度）
  for (y = box_y; y < box_y + box_h; y++) {
    g = (byte *)gCurrSurface->pixels + y * gCurrSurface->pitch +
        box_x * PIXEL_SIZE;
    for (x = 0; x < box_w; x++) {
#if PIXEL_SIZE == 1
      // 8位色模式：直接填充黑色
      *g = 0;
#elif PIXEL_SIZE == 2
      // 16位色模式：Alpha 混合
      // RGB565: 提取 R,G,B，混合后重组
      {
        PIXEL_TYPE dst = *(PIXEL_TYPE *)g;
        PIXEL_TYPE src = 0x1082; // 深蓝灰色 (R=8, G=16, B=4)
        int r = (((src >> 11) & 0x1F) + ((dst >> 11) & 0x1F)) / 2;
        int g2 = (((src >> 5) & 0x3F) + ((dst >> 5) & 0x3F)) / 2;
        int b = ((src & 0x1F) + (dst & 0x1F)) / 2;
        *(PIXEL_TYPE *)g = (r << 11) | (g2 << 5) | b;
      }
#else
      // 32位色模式：简单 50% 混合
      *(PIXEL_TYPE *)g = ((*(PIXEL_TYPE *)g & 0xFEFEFEFE) >> 1) | 0x20202020;
#endif
      g += PIXEL_SIZE;
    }
  }

  // 绘制边框（白色）
  for (x = 0; x < box_w; x++) {
    // 上边框
    g = (byte *)gCurrSurface->pixels + box_y * gCurrSurface->pitch +
        (box_x + x) * PIXEL_SIZE;
    *(PIXEL_TYPE *)g = 0xffff;
    // 下边框
    g = (byte *)gCurrSurface->pixels +
        (box_y + box_h - 1) * gCurrSurface->pitch + (box_x + x) * PIXEL_SIZE;
    *(PIXEL_TYPE *)g = 0xffff;
  }
  for (y = 0; y < box_h; y++) {
    // 左边框
    g = (byte *)gCurrSurface->pixels + (box_y + y) * gCurrSurface->pitch +
        box_x * PIXEL_SIZE;
    *(PIXEL_TYPE *)g = 0xffff;
    // 右边框
    g = (byte *)gCurrSurface->pixels + (box_y + y) * gCurrSurface->pitch +
        (box_x + box_w - 1) * PIXEL_SIZE;
    *(PIXEL_TYPE *)g = 0xffff;
  }

  // 标题 "Key Mapping"（透明背景：-1）
  g = (byte *)gCurrSurface->pixels + (box_y + 8) * gCurrSurface->pitch +
      (box_x + (box_w - 88) / 2) * PIXEL_SIZE;
  mesDrawString(g, gCurrSurface->pitch, "Key Mapping", 0xffff, -1);

  // 标题下分隔线（绿色）
  for (j = 2; j < box_w - 2; j++) {
    g = (byte *)gCurrSurface->pixels + (box_y + 18) * gCurrSurface->pitch +
        (box_x + j) * PIXEL_SIZE;
#if PIXEL_SIZE == 2
    *(PIXEL_TYPE *)g = 0x7e0; // 绿色
#else
    *(PIXEL_TYPE *)g = 0xffff;
#endif
  }

  // 中央垂直分隔线（延伸到底部分隔线）
  for (j = 19; j < box_h - 27; j++) {
    g = (byte *)gCurrSurface->pixels + (box_y + j) * gCurrSurface->pitch +
        (box_x + box_w / 2) * PIXEL_SIZE;
#if PIXEL_SIZE == 2
    *(PIXEL_TYPE *)g = 0x7e0;
#else
    *(PIXEL_TYPE *)g = 0xffff;
#endif
  }

  // 按键映射内容 - 四列布局（两组），透明背景
  y = box_y + 23;
  for (i = 0; keymap[i][0]; i++) {
    // 第一列：按键名（黄色）
    g = (byte *)gCurrSurface->pixels + y * gCurrSurface->pitch +
        (box_x + 6) * PIXEL_SIZE;
    mesDrawString(g, gCurrSurface->pitch, keymap[i][0], 0xffe0, -1);
    // 第二列：动作名（白色）
    g = (byte *)gCurrSurface->pixels + y * gCurrSurface->pitch +
        (box_x + 72) * PIXEL_SIZE;
    mesDrawString(g, gCurrSurface->pitch, keymap[i][1], 0xffff, -1);
    // 第三列：按键名（黄色）
    g = (byte *)gCurrSurface->pixels + y * gCurrSurface->pitch +
        (box_x + box_w / 2 + 6) * PIXEL_SIZE;
    mesDrawString(g, gCurrSurface->pitch, keymap[i][2], 0xffe0, -1);
    // 第四列：动作名（白色）
    g = (byte *)gCurrSurface->pixels + y * gCurrSurface->pitch +
        (box_x + box_w / 2 + 72) * PIXEL_SIZE;
    mesDrawString(g, gCurrSurface->pitch, keymap[i][3], 0xffff, -1);
    y += 12;
  }

  // 底部分隔线（在 F1 提示上方）
  for (j = 2; j < box_w - 2; j++) {
    g = (byte *)gCurrSurface->pixels +
        (box_y + box_h - 28) * gCurrSurface->pitch + (box_x + j) * PIXEL_SIZE;
#if PIXEL_SIZE == 2
    *(PIXEL_TYPE *)g = 0x7e0;
#else
    *(PIXEL_TYPE *)g = 0xffff;
#endif
  }

  // 底部提示：F1 隐藏
  g = (byte *)gCurrSurface->pixels +
      (box_y + box_h - 20) * gCurrSurface->pitch +
      (box_x + (box_w - 64) / 2) * PIXEL_SIZE;
  mesDrawString(g, gCurrSurface->pitch, "F1 to hide", 0x7fff, -1);

  // 版本信息
  g = (byte *)gCurrSurface->pixels + (box_y + box_h - 8) * gCurrSurface->pitch +
      (box_x + (box_w - 104) / 2) * PIXEL_SIZE;
  mesDrawString(g, gCurrSurface->pitch, "lvm2 v0.1 LeeSoft", 0x7bef, -1);
}

/**
 * @brief 绘制 FPS 计数器
 *
 * 在屏幕右上角显示当前帧率信息。
 * 格式为 "实际帧数/请求帧数"，例如 "60/60"。
 *
 * FPS 显示可以通过 L1+Select 组合键切换开关。
 */
static void draw_fps() {
  char buf[20];
  byte *g;

  // 格式化 FPS 字符串
  sprintf(buf, "%02d/%02d", fps_frames, fps_need_frames);

  // 计算显示位置（右上角）
  g = (byte *)gCurrSurface->pixels +
      (gCurrSurface->w - strlen(buf) * 8) * PIXEL_SIZE;

  // 针对不同屏幕尺寸调整垂直位置
  if (ScreenWidth == 160 && ScreenHeight == 80) {
    g += gCurrSurface->pitch * 40;
  } else if (ScreenWidth == 240 && ScreenHeight == 160) {
    g += gCurrSurface->pitch * 40 - 40 * PIXEL_SIZE;
  }

  // 绘制 FPS 文本
#if PIXEL_SIZE == 1
  // 8位色：红色前景，青色背景
  mesDrawString(g, gCurrSurface->pitch, buf, 240, 254);
#elif PIXEL_SIZE == 2
  // 16位色：绿色前景，黑色背景
  mesDrawString(g, gCurrSurface->pitch, buf, 0x7e0, 0);
#else
  // 32位色：白色前景，黑色背景
  mesDrawString(g, gCurrSurface->pitch, buf, 0xffffffff, 0);
#endif
}

/**
 * @brief 绘制单元测试信息面板
 *
 * 在单元测试模式下，在屏幕中央显示测试相关信息：
 * - 测试函数名
 * - 已运行时间（时:分:秒 格式）
 * - 测试目录路径
 *
 * 面板会定期刷新（约每秒 4 次）以更新时间显示。
 */
static void draw_unit_test_info() {
  if (!unit_test_mode)
    return;

  byte *g;
  char buf[256];
  char time_buf[16];
  int box_w = 280, box_h = 80;

  // 使用 gCurrSurface 的实际尺寸来计算居中位置
  int surf_w = gCurrSurface ? gCurrSurface->w : LCD_WIDTH;
  int surf_h = gCurrSurface ? gCurrSurface->h : LCD_HEIGHT;
  int box_x = (surf_w - box_w) / 2;
  int box_y = (surf_h - box_h) / 2;
  int x, y;

  // 计算流逝时间
  unsigned int elapsed_ms = SDL_GetTicks() - unit_test_start_tick;
  unsigned int total_sec = elapsed_ms / 1000;
  unsigned int hh = total_sec / 3600;
  unsigned int mm = (total_sec % 3600) / 60;
  unsigned int ss = total_sec % 60;
  sprintf(time_buf, "%02u:%02u:%02u", hh, mm, ss);

  // 绘制半透明背景
  for (y = box_y; y < box_y + box_h; y++) {
    g = (byte *)gCurrSurface->pixels + y * gCurrSurface->pitch +
        box_x * PIXEL_SIZE;
    for (x = 0; x < box_w; x++) {
#if PIXEL_SIZE == 2
      {
        PIXEL_TYPE dst = *(PIXEL_TYPE *)g;
        PIXEL_TYPE src = 0x1082; // 深蓝色
        int r = (((src >> 11) & 0x1F) + ((dst >> 11) & 0x1F)) / 2;
        int g2 = (((src >> 5) & 0x3F) + ((dst >> 5) & 0x3F)) / 2;
        int b = ((src & 0x1F) + (dst & 0x1F)) / 2;
        *(PIXEL_TYPE *)g = (r << 11) | (g2 << 5) | b;
      }
#elif PIXEL_SIZE == 1
      *g = 0;
#else
      *(PIXEL_TYPE *)g = ((*(PIXEL_TYPE *)g & 0xFEFEFEFE) >> 1) | 0x20202020;
#endif
      g += PIXEL_SIZE;
    }
  }

  // 绘制边框（白色）
  for (x = 0; x < box_w; x++) {
    g = (byte *)gCurrSurface->pixels + box_y * gCurrSurface->pitch +
        (box_x + x) * PIXEL_SIZE;
    *(PIXEL_TYPE *)g = 0xffff;
    g = (byte *)gCurrSurface->pixels +
        (box_y + box_h - 1) * gCurrSurface->pitch + (box_x + x) * PIXEL_SIZE;
    *(PIXEL_TYPE *)g = 0xffff;
  }
  for (y = 0; y < box_h; y++) {
    g = (byte *)gCurrSurface->pixels + (box_y + y) * gCurrSurface->pitch +
        box_x * PIXEL_SIZE;
    *(PIXEL_TYPE *)g = 0xffff;
    g = (byte *)gCurrSurface->pixels + (box_y + y) * gCurrSurface->pitch +
        (box_x + box_w - 1) * PIXEL_SIZE;
    *(PIXEL_TYPE *)g = 0xffff;
  }

  // 标题 "Unit Test"
  g = (byte *)gCurrSurface->pixels + (box_y + 8) * gCurrSurface->pitch +
      (box_x + (box_w - 72) / 2) * PIXEL_SIZE;
  mesDrawString(g, gCurrSurface->pitch, "Unit Test", 0xffff, -1);

  // 标题下分隔线（绿色）
  for (x = 2; x < box_w - 2; x++) {
    g = (byte *)gCurrSurface->pixels + (box_y + 18) * gCurrSurface->pitch +
        (box_x + x) * PIXEL_SIZE;
#if PIXEL_SIZE == 2
    *(PIXEL_TYPE *)g = 0x7e0;
#else
    *(PIXEL_TYPE *)g = 0xffff;
#endif
  }

  // 显示测试函数名
  g = (byte *)gCurrSurface->pixels + (box_y + 26) * gCurrSurface->pitch +
      (box_x + 10) * PIXEL_SIZE;
  mesDrawString(g, gCurrSurface->pitch, "Func:", 0xffe0, -1);
  g = (byte *)gCurrSurface->pixels + (box_y + 26) * gCurrSurface->pitch +
      (box_x + 50) * PIXEL_SIZE;
  snprintf(buf, sizeof(buf), "%s", unit_test_func);
  buf[30] = '\0'; // 限制长度，防止超出面板
  mesDrawString(g, gCurrSurface->pitch, buf, 0xffff, -1);

  // 显示流逝时间
  g = (byte *)gCurrSurface->pixels + (box_y + 42) * gCurrSurface->pitch +
      (box_x + 10) * PIXEL_SIZE;
  mesDrawString(g, gCurrSurface->pitch, "Time:", 0xffe0, -1);
  g = (byte *)gCurrSurface->pixels + (box_y + 42) * gCurrSurface->pitch +
      (box_x + 50) * PIXEL_SIZE;
  mesDrawString(g, gCurrSurface->pitch, time_buf, 0x7fff, -1);

  // 显示测试目录（如果空间允许）
  g = (byte *)gCurrSurface->pixels + (box_y + 58) * gCurrSurface->pitch +
      (box_x + 10) * PIXEL_SIZE;
  mesDrawString(g, gCurrSurface->pitch, "Dir:", 0xffe0, -1);
  g = (byte *)gCurrSurface->pixels + (box_y + 58) * gCurrSurface->pitch +
      (box_x + 40) * PIXEL_SIZE;
  strncpy(buf, unit_test_dir, sizeof(buf) - 1);
  buf[sizeof(buf) - 1] = '\0';
  buf[28] = '\0'; // 限制长度
  mesDrawString(g, gCurrSurface->pitch, buf, 0x7bef, -1);
}

/* ========== Windows 平台特定函数 ========== */

#ifdef _WIN32

/**
 * @brief 设置系统默认宽度（仅 Windows）
 * @param w 宽度值
 */
void SetSysWidth(int w) {
  if (w > 0) {
    sys_width = w;
  }
}

/**
 * @brief 设置系统默认高度（仅 Windows）
 * @param h 高度值
 */
void SetSysHeight(int h) {
  if (h > 0) {
    sys_height = h;
  }
}

#endif

/* ========== POSIX 平台特定函数 ========== */

#ifndef _WIN32
#include <dirent.h>
#include <linux/limits.h>

/**
 * @brief 查找目录中第一个 .lav 文件
 *
 * 遍历指定目录，查找第一个 .lav 扩展名的普通文件。
 * 当命令行参数为目录时使用此函数。
 *
 * @param out     输出缓冲区，存储找到的文件完整路径
 * @param dirPath 要搜索的目录路径
 * @return 找到返回 1，未找到返回 0
 */
static int findFirstLavFile(char *out, const char *dirPath) {
  DIR *d;
  struct dirent *ent;
  struct stat st;
  char path[PATH_MAX];
  int found = 0;

  d = opendir(dirPath);
  if (!d)
    return 0;

  while ((ent = readdir(d)) != NULL) {
    // 跳过隐藏文件和当前/上级目录
    if (ent->d_name[0] == '.')
      continue;

    // 检查是否是 .lav 文件
    char *ext = strrchr(ent->d_name, '.');
    if (ext && strcmp(ext, ".lav") == 0) {
      snprintf(path, sizeof(path), "%s/%s", dirPath, ent->d_name);
      // 确保是普通文件
      if (stat(path, &st) == 0 && (st.st_mode & S_IFREG)) {
        strcpy(out, path);
        found = 1;
        break;
      }
    }
  }

  closedir(d);
  return found;
}

/**
 * @brief 递归查找包含指定目录的路径
 *
 * 从指定路径开始，递归搜索（最多 max_lev 层）包含目标目录的路径。
 * 用于自动定位 LavaXOS 系统目录。
 *
 * @param out     输出缓冲区，存储找到的父目录路径
 * @param path    当前搜索路径
 * @param dir     要查找的目标目录名
 * @param lev     当前递归层级
 * @param max_lev 最大递归层级
 * @return 找到返回 1，未找到返回 0
 */
static int findDir(char *out, char *path, char *dir, int lev, int max_lev) {
  struct stat st;
  char buf[PATH_MAX];
  DIR *d;
  struct dirent *ent;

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
            findDir(out, buf, dir, lev + 1, max_lev)) {
          closedir(d);
          return 1;
        }
      }
      closedir(d);
    }
  }
  return 0;
}
#else
#define PATH_MAX 260

/**
 * @brief 查找目录中第一个 .lav 文件（Windows 实现）
 *
 * 扫描指定目录，返回找到的第一个 .lav 文件的完整路径。
 *
 * @param out     输出缓冲区，存储找到的 .lav 文件路径
 * @param dirPath 要扫描的目录路径
 * @return 1 表示找到 .lav 文件，0 表示未找到
 */
static int findFirstLavFile(char *out, const char *dirPath) {
  WIN32_FIND_DATAA findData;
  HANDLE hFind;
  char searchPath[PATH_MAX];
  char fullPath[PATH_MAX];

  // 构造搜索路径：dirPath\*.lav
  snprintf(searchPath, sizeof(searchPath), "%s\\*.lav", dirPath);

  hFind = FindFirstFileA(searchPath, &findData);
  if (hFind == INVALID_HANDLE_VALUE) {
    return 0;
  }

  // 找到第一个 .lav 文件
  do {
    // 跳过隐藏文件和系统文件
    if (findData.cFileName[0] == '.') {
      continue;
    }

    // 确保是普通文件而不是目录
    if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
      continue;
    }

    // 构造完整路径
    snprintf(fullPath, sizeof(fullPath), "%s\\%s", dirPath, findData.cFileName);
    strcpy(out, fullPath);

    FindClose(hFind);
    return 1;
  } while (FindNextFileA(hFind, &findData));

  FindClose(hFind);
  return 0;
}
#endif

/**
 * @brief 获取可执行文件所在目录路径
 *
 * 根据不同平台获取 lvm2 可执行文件所在的目录，
 * 用于定位 LavaXOS 系统目录和相关资源文件。
 *
 * Windows: 使用 GetModuleFileName 获取
 * Linux/其他: 按优先级搜索以下位置：
 *   1. ./LavaXOS
 *   2. /mnt/SDCARD/LavaXOS
 *   3. /media/sdcard/LavaXOS
 *   4. /mnt/LavaXOS
 *   5. /storage/emulated/0/LavaXOS (Android)
 *   6. /media 下递归搜索 LavaXOS
 *   7. 根目录递归搜索 LavaXOS
 *   8. 默认 /media/QEMU VVFAT (QEMU 虚拟设备)
 */
void GetExePath() {
#ifdef _WIN32
  /* Windows: 从 GetModuleFileName 获取并提取目录部分 */
  char *p, *p2 = NULL;

  GetModuleFileName(ExePath, 260);
  p = ExePath;
  while (*p) {
    if (*p == '\\')
      p2 = p; // 记录最后一个反斜杠位置
    p++;
  }
  *(p2 + 1) = 0; // 截断到目录名
#else
  /* Linux/POSIX: 按优先级搜索 LavaXOS 目录 */
  struct stat st;
  if (!stat("./LavaXOS", &st) && (st.st_mode & S_IFDIR)) {
    strcpy(ExePath, ".");
  } else if (!stat("/mnt/SDCARD/LavaXOS", &st) && (st.st_mode & S_IFDIR)) {
    strcpy(ExePath, "/mnt/SDCARD");
  } else if (!stat("/media/sdcard/LavaXOS", &st) && (st.st_mode & S_IFDIR)) {
    strcpy(ExePath, "/media/sdcard");
  } else if (!stat("/mnt/LavaXOS", &st) && (st.st_mode & S_IFDIR)) {
    strcpy(ExePath, "/mnt");
  } else if (!stat("/storage/emulated/0/LavaXOS", &st) &&
             (st.st_mode & S_IFDIR)) {
    strcpy(ExePath, "/storage/emulated/0");
  } else if (findDir(ExePath, "/media", "LavaXOS", 0, 2)) {
  } else if (findDir(ExePath, "/", "LavaXOS", 0, 4)) {
  } else {
    strcpy(ExePath, "/media/QEMU VVFAT"); // QEMU 默认路径
  }
#endif
}

#ifndef _WIN32
/**
 * @brief 设置当前工作目录（POSIX 版本）
 * @param dir 目标目录路径
 */
void SetCurrentDirectory(char *dir) { chdir(dir); }
#endif

/**
 * @brief 检查是否请求退出当前程序
 *
 * 检测 force_exit_lav 标志，该标志由退出组合键设置。
 * 字节码解释器在循环中调用此函数来判断是否应该退出。
 *
 * @return 1 表示需要退出，0 表示继续运行
 */
int CheckExitKey() {
  // return (vk & (NDS_L1 | NDS_R1 | NDS_START)) == 0;
  if (force_exit_lav) {
    force_exit_lav = 0; // 重置标志
    return 1;
  }
  return 0;
}

/**
 * @brief 从文件指针加载完整的 .lav 文件内容
 *
 * 将整个文件读入内存，返回分配的缓冲区指针。
 * 调用者负责释放内存。
 *
 * @param fp 已打开的文件指针
 * @return 成功返回文件内容缓冲区，失败返回 NULL
 */
static byte *LavOpen(FILE *fp) {
  long filelen;
  byte *lav;

  /* 获取文件大小 */
  fseek(fp, 0, SEEK_END);
  filelen = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  /* 分配内存（额外 1 字节用于安全终止） */
  lav = malloc(filelen + 1);
  if (!lav) {
    dprintf("memory not enough(%ld) for load lav!\n", filelen + 1);
    fclose(fp);
    return NULL;
  }

  /* 读取文件内容 */
  filelen = fread(lav, 1, filelen, fp);
  *(lav + filelen) = 0; // 确保字符串终止
  fclose(fp);
  return lav;
}

/**
 * @brief 使用 UTF-8 路径打开 LavaX 程序文件
 *
 * 直接使用 UTF-8 编码的文件路径打开文件，
 * 用于处理命令行传入的文件路径（命令行参数通常是 UTF-8 编码）。
 *
 * 首先验证文件是否为有效的 LavaX 字节码文件（检查文件头），
 * 然后加载整个文件到内存。
 *
 * @param fname UTF-8 编码的文件路径
 * @return 成功返回文件内容缓冲区，失败返回 NULL
 */
byte *TaskOpenUtf8(char *fname) {
  FILE *fp;
  long SizeRead;
  byte t[32];

  if ((fp = fopen(fname, "rb")) == NULL) {
    mylog("Can not open %s!\n", fname);
    return NULL;
  }

  /* 读取并验证文件头 */
  fseek(fp, 0, SEEK_SET);
  SizeRead = fread(t, 1, 16, fp);
  if (t[0] == 'L' && t[1] == 'A' && t[2] == 'V' && t[3] == 18 &&
      SizeRead == 16) {
    return LavOpen(fp); // 有效文件，加载内容
  } else {
    mylog("Not valid LavaX file %s!\n", fname);
    fclose(fp);
    return NULL;
  }
}

/**
 * @brief 使用系统默认编码路径打开 LavaX 程序文件
 *
 * 使用 fopen_gb 打开文件，支持 Windows 下的 GBK 路径。
 * 用于打开系统内置程序（如 Shell）。
 *
 * @param fname 文件路径（可能是 GBK 编码）
 * @return 成功返回文件内容缓冲区，失败返回 NULL
 */
byte *TaskOpen(char *fname) {
  FILE *fp;
  long SizeRead;
  byte t[32];

  if ((fp = fopen_gb(fname, "rb")) == NULL) {
    mylog("Can not open %s!\n", fname);
    return NULL;
  }

  /* 读取并验证文件头 */
  fseek(fp, 0, SEEK_SET);
  SizeRead = fread(t, 1, 16, fp);
  if (t[0] == 'L' && t[1] == 'A' && t[2] == 'V' && t[3] == 18 &&
      SizeRead == 16) {
    return LavOpen(fp); // 有效文件，加载内容
  } else {
    mylog("Not valid LavaX file %s!\n", fname);
    fclose(fp);
    return NULL;
  }
}

/* ========== 命令行参数相关全局变量 ========== */

/** @brief 命令行传入的 .lav 文件路径（UTF-8 编码） */
char lavFilePath[260] = "";

/** @brief 传递给 LavaX 程序的额外命令行参数 */
char lavProgArgs[256] = "";

/**
 * @brief 初始化 Shell 程序
 *
 * 初始化文件系统，设置 RAM 指针，加载初始程序。
 * 如果命令行指定了 .lav 文件，则直接加载该文件；
 * 否则加载默认的 Shell 程序 (LavaXOS/System/ShellX.sys)。
 *
 * @return 成功返回程序字节码缓冲区，失败返回 NULL
 */
byte *shell_init() {
  filesys_init(); // 文件系统初始化
  lRam = VRam;
  task_lev = 0;

  // 如果命令行指定了 .lav 文件（UTF-8 编码），直接打开
  if (lavFilePath[0] != '\0') {
    // 设置根目录为 .lav 文件所在目录
    // 这样程序可以找到 LavaData 等子目录
    // 注意：虚拟机内部中文是 GBK 编码，所以 RootPath 必须是 GBK
    char rootPath[260];
    char rootPathGbk[260];
    char *p;
    strcpy(rootPath, lavFilePath);
    p = strrchr(rootPath, '/');
    if (!p) {
      p = strrchr(rootPath, '\\');  // Windows 反斜杠
    }
    if (p) {
      *p = '\0'; // 截断到目录
#ifdef _WIN32
      // Windows: 使用 Windows API 将 UTF-8 正确转换为 GBK
      wchar_t wPath[260];
      int wlen = MultiByteToWideChar(CP_UTF8, 0, rootPath, -1, wPath, 260);
      if (verbose_mode)
        mylog("[IO] UTF-8 rootPath: %s (wide chars: %d)\n", rootPath, wlen);
      int glen = WideCharToMultiByte(936, 0, wPath, -1, rootPathGbk, 260, NULL, NULL);
      if (verbose_mode)
        mylog("[IO] WideCharToMultiByte returned: %d bytes\n", glen);
      // 统一路径分隔符为正斜杠（虚拟机内部使用）
      char *q = rootPathGbk;
      while (*q) {
        if (*q == '\\') *q = '/';
        q++;
      }
#else
      // Linux/POSIX: 使用内置转换函数
      utf8_to_gb(rootPath, rootPathGbk);
#endif
      if (verbose_mode)
        mylog("[IO] Setting root path (GBK): %s\n", rootPathGbk);
      SetRoot(rootPathGbk);
    }
    return TaskOpenUtf8(lavFilePath);
  }

  // 默认加载系统 Shell
  return TaskOpen("LavaXOS/System/ShellX.sys");
}

/**
 * @brief 设置 SDL 纹理缩放质量
 *
 * 设置 SDL_HINT_RENDER_SCALE_QUALITY 提示，
 * 控制纹理缩放时使用的插值算法：
 * - 0: 最近邻插值（快速，像素风格）
 * - 1: 线性插值（平滑，但可能模糊）
 *
 * @param quality 0 或 1
 */
static void setScaleQuality(int quality) {
  static int old_quality = -1;
  if (quality != old_quality) {
    old_quality = quality;
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, quality ? "1" : "0");
  }
}

/**
 * @brief 初始化游戏控制器
 *
 * 检测并打开已连接的游戏控制器（手柄）。
 * 支持多个控制器，但只使用第一个检测到的游戏控制器。
 * 记录控制器类型用于按键映射（Xbox 控制器按键布局不同）。
 */
static void set_controler() {
  int n;
  // 关闭已有的控制器
  if (gGameController) {
    SDL_GameControllerClose(gGameController);
    gGameController = 0;
    controllerType = 0;
  }

  // 检查连接的摇杆数量
  n = SDL_NumJoysticks();
  if (n < 1) {
    mylog("Warning: No joysticks connected!\n");
  } else {
    int i;
    int id = -1;
    // 查找第一个支持游戏控制器接口的设备
    for (i = 0; i < n; i++) {
      if (SDL_IsGameController(i)) {
        id = i;
        break;
      } else {
        printf("Joystick %d %s is not game controller\n", i,
               SDL_JoystickNameForIndex(i));
      }
    }
    if (id < 0) {
      printf("Warning: No game controller connected!\n");
    } else {
      // 打开游戏控制器
      gGameController = SDL_GameControllerOpen(id);
      if (gGameController == NULL) {
        printf("Warning: Unable to open game controller! SDL Error: %s\n",
               SDL_GetError());
      } else {
        // 记录控制器类型（用于区分 Xbox/PlayStation/Nintendo）
        controllerType = SDL_GameControllerGetType(gGameController);
        mylog("gGameController %d\n", controllerType);
      }
    }
  }
}

/**
 * @brief 切换全屏/窗口模式
 *
 * 在全屏和窗口模式之间切换。
 * 窗口模式固定为 640x480 分辨率。
 * 切换后重新获取窗口尺寸并重建全屏 Surface。
 */
static void toggleFullscreen() {
  if (is_fullscreen) {
    // 切换到窗口模式
    SDL_SetWindowFullscreen(sdlWindow, 0);
    SDL_SetWindowSize(sdlWindow, 640, 480);
    is_fullscreen = 0;
  } else {
    // 切换到全屏模式
    SDL_SetWindowFullscreen(sdlWindow, SDL_WINDOW_FULLSCREEN_DESKTOP);
    is_fullscreen = 1;
  }

  // 获取新的窗口尺寸
  SDL_GetWindowSize(sdlWindow, &windowWidth, &windowHeight);

  // 重新创建全屏 Surface
  if (gScreenSurfaceFull) {
    SDL_FreeSurface(gScreenSurfaceFull);
    gScreenSurfaceFull = NULL;
  }
}

/**
 * @brief 初始化全屏 Surface 和 GUI
 *
 * 创建指定尺寸的全屏 Surface，并初始化虚拟手柄 GUI。
 *
 * @param w Surface 宽度
 * @param h Surface 高度
 */
static void initFullScreen(int w, int h) {
  windowWidth = w;
  windowHeight = h;
  gScreenSurfaceFull = SDL_CreateRGBSurface(0, windowWidth, windowHeight,
                                            8 * PIXEL_SIZE, 0, 0, 0, 0);
  gui_init(sdlRenderer, windowWidth, windowHeight);
}

/**
 * @brief 延迟初始化全屏 Surface
 *
 * 获取当前窗口尺寸，如果有效则创建全屏 Surface。
 * 用于在需要时才创建全屏 Surface（延迟初始化）。
 */
static void initFullScreen2() {
  int w, h;
  w = h = 0;
  SDL_GetWindowSize(sdlWindow, &w, &h);
  if (w > 0 && h > 0) {
    // 如果窗口是竖屏，交换宽高并设置旋转标志
    if (w < h) {
      int t = w;
      w = h;
      h = t;
    }
    initFullScreen(w, h);
  }
}

/**
 * @brief 初始化 SDL2 子系统
 *
 * 初始化 SDL2 的视频、摇杆和游戏控制器子系统。
 * 创建窗口和渲染器，根据桌面分辨率决定使用全屏还是窗口模式。
 * 创建主屏幕 Surface。
 *
 * 窗口模式策略：
 * - 桌面分辨率 > 1024x600：使用 640x480 窗口模式
 * - 桌面分辨率 <= 1024x600：使用全屏模式
 *
 * 对于竖屏设备（如 Miyoo Mini），会自动旋转画面 270 度。
 */
void initSDL() {
  /* 初始化 SDL 子系统 */
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK | SDL_INIT_GAMECONTROLLER) <
      0) {
    mylog("SDL could not initialize! SDL Error: %s\n", SDL_GetError());
    exit(1);
  }

  /* 初始化游戏控制器 */
  set_controler();

  /* 注册退出时清理 SDL */
  atexit(SDL_Quit);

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
      sdlWindow = SDL_CreateWindow("LavaX VM", SDL_WINDOWPOS_UNDEFINED,
                                   SDL_WINDOWPOS_UNDEFINED, windowWidth,
                                   windowHeight, SDL_WINDOW_OPENGL);
    } else {
      // 低分辨率设备：使用全屏模式
      windowWidth = 0;
      windowHeight = 0;
      sdlWindow =
          SDL_CreateWindow("LavaX VM", SDL_WINDOWPOS_UNDEFINED,
                           SDL_WINDOWPOS_UNDEFINED, windowWidth, windowHeight,
                           SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_OPENGL);
      SDL_GetWindowSize(sdlWindow, &windowWidth, &windowHeight);
      mylog("Window size %d x %d\n", windowWidth, windowHeight);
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
    mylog("Desktop size %d x %d\n", desktopWidth, desktopHeight);

    /* 根据桌面分辨率决定窗口/全屏模式 */
    if (desktopWidth > 1024 || desktopHeight > 600) {
      // 高分辨率显示器：使用窗口模式
      windowWidth = 640;
      windowHeight = 480;
      sdlWindow = SDL_CreateWindow("LavaX VM", SDL_WINDOWPOS_UNDEFINED,
                                   SDL_WINDOWPOS_UNDEFINED, windowWidth,
                                   windowHeight, SDL_WINDOW_OPENGL);
      if (!sdlWindow) {
        mylog("Couldn't create SDL window: %s\n", SDL_GetError());
        mylog("Trying software rendering...\n");
        sdlWindow = SDL_CreateWindow("LavaX VM", SDL_WINDOWPOS_UNDEFINED,
                                     SDL_WINDOWPOS_UNDEFINED, windowWidth,
                                     windowHeight, 0);
      }
      if (!sdlWindow) {
        mylog("Fatal: Couldn't create SDL window at all!\n");
        exit(1);
      }
      mylog("Window mode: %d x %d\n", windowWidth, windowHeight);
    } else {
      // 低分辨率设备：使用全屏模式
      windowWidth = 0;
      windowHeight = 0;
      sdlWindow =
          SDL_CreateWindow("LavaX SDL", SDL_WINDOWPOS_UNDEFINED,
                           SDL_WINDOWPOS_UNDEFINED, windowWidth, windowHeight,
                           SDL_WINDOW_FULLSCREEN_DESKTOP | SDL_WINDOW_OPENGL);
      SDL_GetWindowSize(sdlWindow, &windowWidth, &windowHeight);
      mylog("Fullscreen mode: %d x %d\n", windowWidth, windowHeight);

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
    mylog("Couldn't create SDL renderer: %s\n", SDL_GetError());
  }
  SDL_RenderSetScale(sdlRenderer, LAVA_SCALE, LAVA_SCALE);
  /* 创建主屏幕 Surface（原始分辨率，通常 320x240） */
  gScreenSurface = SDL_CreateRGBSurface(0, LCD_WIDTH, LCD_HEIGHT,
                                        8 * PIXEL_SIZE, 0, 0, 0, 0);
  if (gScreenSurface == NULL) {
    mylog("Couldn't set 320x240x8 video mode: %s\n", SDL_GetError());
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

/**
 * @brief 初始化工作目录
 *
 * 获取可执行文件所在目录并切换到该目录，
 * 确保程序能正确找到资源文件。
 */
static void initWorkDir() {
  GetExePath();
  printf("root = %s\n", ExePath);
  SetCurrentDirectory(ExePath);
}

/**
 * @brief 初始化系统
 *
 * 调用 SDL 初始化函数，准备图形环境。
 */
static void initSystem() {
  // initWorkDir();
  initSDL();
}

/**
 * @brief 字节码解释器线程入口函数
 *
 * 在独立线程中运行字节码解释器主循环。
 * SDL_CreateThread 使用此函数作为线程入口。
 *
 * @param p 未使用的参数
 * @return 始终返回 0
 */
static int runVm(void *p) {
  main_loop();
  return 0;
}

/**
 * @brief 清除所有按键状态
 *
 * 将虚拟按键状态重置为全部释放状态。
 * 在切换程序或重置状态时调用。
 */
void clearAllKey() { vk = 0xfff; }

/**
 * @brief 处理键盘和手柄输入事件
 *
 * 将 SDL 键盘和手柄事件转换为虚拟按键状态。
 * 支持以下输入：
 * - 键盘：方向键、字母键、功能键等
 * - 手柄：D-Pad、ABXY 按钮、肩键等
 *
 * 特殊组合键处理：
 * - Alt+Enter：切换全屏/窗口模式
 * - Select+Start：退出程序
 * - L1+Select：显示 FPS
 * - R1+Select：显示网格
 * - F1：显示按键映射帮助
 *
 * @param e SDL 事件指针
 */
static void checkKey(SDL_Event *e) {
  switch (e->type) {
  case SDL_KEYDOWN:
    // mylog("key %d\n",e->key.keysym.sym);
    switch (e->key.keysym.sym) {
    case SDLK_UP:
      vk &= ~NDS_UP; // 位清零表示按下
      break;
    case SDLK_DOWN:
      vk &= ~NDS_DOWN;
      break;
    case SDLK_LEFT:
      vk &= ~NDS_LEFT;
      break;
    case SDLK_RIGHT:
      vk &= ~NDS_RIGHT;
      break;
    case SDLK_l:
    case SDLK_SPACE:
      vk &= ~NDS_A; // A 按钮
      break;
    case SDLK_k:
    case SDLK_LCTRL:
      vk &= ~NDS_B; // B 按钮
      break;
    case SDLK_p:
    case SDLK_LSHIFT:
      vk &= ~NDS_X; // X 按钮
      break;
    case SDLK_o:
    case SDLK_LALT:
      vk &= ~NDS_Y; // Y 按钮
      break;
    case SDLK_5:
    case SDLK_RCTRL:
      // Select 键 + L1/R1 组合
      if ((vk & (NDS_L1 | NDS_R1)) == NDS_R1) {
        // R1+Select：切换网格显示
        use_grid ^= 1;
        need_refresh = 1;
        SDL_AtomicSet(&can_refresh, 1);
        HardwareRefresh();
      } else if ((vk & (NDS_L1 | NDS_R1)) == NDS_L1) {
        // L1+Select：切换 FPS 显示
        show_fps ^= 1;
        need_refresh = 1;
        SDL_AtomicSet(&can_refresh, 1);
        HardwareRefresh();
      }
      vk &= ~NDS_SELECT;
      break;
    case SDLK_6:
    case SDLK_RETURN:
      // Alt+Enter：切换全屏
      if ((e->key.keysym.mod & KMOD_ALT) && e->key.keysym.sym == SDLK_RETURN) {
        toggleFullscreen();
      } else if ((vk & NDS_SELECT) == 0) {
        // Select+Start：退出
        force_exit_lav = 1;
      }
      vk &= ~NDS_START;
      break;
    case SDLK_PAGEUP:
    case SDLK_TAB:
      vk &= ~NDS_L1; // L1 肩键
      break;
    case SDLK_PAGEDOWN:
    case SDLK_BACKSPACE:
      vk &= ~NDS_R1; // R1 肩键
      break;
    case SDLK_ESCAPE:
      // ESC 直接退出
      force_exit_lav = 1;
      vk &= ~(NDS_L1 | NDS_R1 | NDS_START);
      break;
    case SDLK_F1:
      // F1：切换按键映射显示
      show_keymap ^= 1;
      need_refresh = 1;
      SDL_AtomicSet(&can_refresh, 1); // 确保可以刷新
      HardwareRefresh();              // 强制立即刷新
      break;
    default:
      break;
    }
    break;
  case SDL_KEYUP:
    // 按键释放时设置对应位为 1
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

  /* ========== 游戏控制器事件处理 ========== */
  case SDL_CONTROLLERBUTTONDOWN:
    // mylog("button %d\n",e->cbutton.button);
    switch (e->cbutton.button) {
    case SDL_CONTROLLER_BUTTON_DPAD_UP:
      vk &= ~NDS_UP;
      break;
    case SDL_CONTROLLER_BUTTON_DPAD_DOWN:
      vk &= ~NDS_DOWN;
      break;
    case SDL_CONTROLLER_BUTTON_DPAD_LEFT:
      vk &= ~NDS_LEFT;
      break;
    case SDL_CONTROLLER_BUTTON_DPAD_RIGHT:
      vk &= ~NDS_RIGHT;
      break;
    case SDL_CONTROLLER_BUTTON_A:
      // Xbox 控制器 A/B 布局与 Nintendo 相反
      if (IS_XBOX_CONTROLLER)
        vk &= ~NDS_B;
      else
        vk &= ~NDS_A;
      break;
    case SDL_CONTROLLER_BUTTON_B:
      if (IS_XBOX_CONTROLLER)
        vk &= ~NDS_A;
      else
        vk &= ~NDS_B;
      break;
    case SDL_CONTROLLER_BUTTON_X:
      if (IS_XBOX_CONTROLLER)
        vk &= ~NDS_Y;
      else
        vk &= ~NDS_X;
      break;
    case SDL_CONTROLLER_BUTTON_Y:
      if (IS_XBOX_CONTROLLER)
        vk &= ~NDS_X;
      else
        vk &= ~NDS_Y;
      break;
    case SDL_CONTROLLER_BUTTON_BACK:
      // Back 按钮映射为 Select
      if ((vk & (NDS_L1 | NDS_R1)) == NDS_R1) {
        use_grid ^= 1;
        need_refresh = 1;
        SDL_AtomicSet(&can_refresh, 1);
        HardwareRefresh();
      } else if ((vk & (NDS_L1 | NDS_R1)) == NDS_L1) {
        show_fps ^= 1;
        need_refresh = 1;
        SDL_AtomicSet(&can_refresh, 1);
        HardwareRefresh();
      }
      vk &= ~NDS_SELECT;
      break;
    case SDL_CONTROLLER_BUTTON_START:
      // Start 按钮
      if ((vk & NDS_SELECT) == 0) {
        // Select+Start：退出
        force_exit_lav = 1;
      }
      vk &= ~NDS_START;
      break;
    case SDL_CONTROLLER_BUTTON_LEFTSHOULDER:
      vk &= ~NDS_L1; // L1 肩键
      break;
    case SDL_CONTROLLER_BUTTON_RIGHTSHOULDER:
      vk &= ~NDS_R1; // R1 肩键
      break;
      // default:
      // mylog("button: %x\n", e->jbutton.button);
    }
    break;
  case SDL_CONTROLLERBUTTONUP:
    // 手柄按键释放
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
      if (IS_XBOX_CONTROLLER)
        vk |= NDS_B;
      else
        vk |= NDS_A;
      vk |= NDS_Y;
      break;
    case SDL_CONTROLLER_BUTTON_B:
      if (IS_XBOX_CONTROLLER)
        vk |= NDS_A;
      else
        vk |= NDS_B;
      vk |= NDS_B;
      break;
    case SDL_CONTROLLER_BUTTON_X:
      if (IS_XBOX_CONTROLLER)
        vk |= NDS_Y;
      else
        vk |= NDS_X;
      vk |= NDS_X;
      break;
    case SDL_CONTROLLER_BUTTON_Y:
      if (IS_XBOX_CONTROLLER)
        vk |= NDS_X;
      else
        vk |= NDS_Y;
      vk |= NDS_A;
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
    }
    break;
  }
}

/**
 * @brief 处理触摸事件（虚拟手柄）
 *
 * 将触摸事件转换为虚拟按键状态。
 * 用于在触摸屏设备上显示虚拟手柄按钮。
 *
 * @param e SDL 触摸事件指针
 */
void check_finger(SDL_Event *e) {
  int key = gui_finger(e);
  if (key) {
    if (e->type == SDL_FINGERDOWN) {
      switch (key) {
      case NDS_START:
        // Start + 组合键处理
        if ((vk & (NDS_L1 | NDS_R1)) == 0) {
          force_exit_lav = 1;
        }
        break;
      }
      vk &= ~key; // 按下
    } else if (e->type == SDL_FINGERUP) {
      vk |= key; // 释放
    }
  }
}

/**
 * @brief 硬件屏幕刷新
 *
 * 将虚拟屏幕内容渲染到实际显示器。
 * 处理调色板设置、画面缩放、旋转、叠加层绘制等。
 *
 * 刷新流程：
 * 1. 等待刷新锁
 * 2. 设置调色板
 * 3. 选择合适的 Surface（原尺寸或全屏）
 * 4. 调用 DmaRefresh 复制屏幕数据
 * 5. 绘制叠加层（FPS、按键映射、单元测试信息）
 * 6. 创建纹理并渲染到窗口
 * 7. 处理缩放和旋转
 * 8. 显示渲染结果
 */
void HardwareRefresh() {
  SDL_Rect srcrect, dstrect;
  int sw, sh, ww, wh;

  // 如果 SDL 表面还未创建，跳过刷新
  if (!gScreenSurface) {
    return;
  }

  // 等待刷新锁（避免并发刷新）
  // 使用原子读取 + 忙等待，但加入 SDL_Delay 让出 CPU 时间片
  while (!SDL_AtomicGet(&can_refresh)) {
    SDL_Delay(1);
  }
  SDL_AtomicSet(&can_refresh, 0);
  need_refresh = 0;

  // 设置调色板
  SetSDLPalette();

  // 选择渲染目标 Surface
  if (NO_SCALE_TEXTURE) {
    // 小屏幕：使用全屏 Surface（无缩放）
    if (!gScreenSurfaceFull) {
      initFullScreen2();
    }
    gCurrSurface = gScreenSurfaceFull;
  } else {
    // 正常屏幕：使用原始尺寸 Surface
    gCurrSurface = gScreenSurface;
  }

  // 检查当前表面是否有效
  if (!gCurrSurface) {
    SDL_AtomicSet(&can_refresh, 1);
    return;
  }

  // 复制屏幕数据到 Surface
  DmaRefresh(gCurrSurface);

  // 绘制叠加层
  if (show_fps) {
    draw_fps();
  }
  if (show_keymap) {
    draw_keymap_sdl();
  }
  if (unit_test_mode) {
    draw_unit_test_info();
  }

  // 清除渲染器并创建纹理
  SDL_RenderClear(sdlRenderer);
  SDL_Texture *sdlTexture =
      SDL_CreateTextureFromSurface(sdlRenderer, gCurrSurface);

  // 计算源矩形（屏幕中心区域）
  if (NO_SCALE_TEXTURE) {
    sw = gCurrSurface->w;
    sh = gCurrSurface->h;
  } else {
    sw = ScreenWidth;
    sh = ScreenHeight;
  }
  srcrect.x = (gCurrSurface->w - sw) >> 1;
  srcrect.y = (gCurrSurface->h - sh) >> 1;
  srcrect.w = sw;
  srcrect.h = sh;

  // 计算目标矩形（保持宽高比缩放到窗口）
#if 0
	// 整数放大模式（保持像素清晰）
	int sx = windowWidth / sw;
	int sy = windowHeight / sh;
	if (sx > sy) sx = sy;
	ww = sw * sx;
	wh = sh * sx;
#else
  // 自适应缩放模式
  ww = windowWidth;
  wh = ww * sh / sw;
  if (wh > windowHeight) {
    wh = windowHeight;
    ww = sw * wh / sh;
  }
#endif

  // 居中显示
  dstrect.x = (windowWidth - ww) >> 1;
  dstrect.y = (windowHeight - wh) >> 1;
  dstrect.w = ww;
  dstrect.h = wh;

  // 渲染纹理（处理旋转）
  if (need_rotate_270) {
    // 竖屏设备：旋转 270 度
    dstrect.x += (windowHeight - windowWidth) >> 1;
    dstrect.y -= (windowHeight - windowWidth) >> 1;
    SDL_RenderCopyEx(sdlRenderer, sdlTexture, &srcrect, &dstrect, 270, NULL,
                     SDL_FLIP_NONE);
  } else {
    SDL_RenderCopy(sdlRenderer, sdlTexture, &srcrect, &dstrect);
  }

  // 销毁临时纹理
  SDL_DestroyTexture(sdlTexture);

  // 渲染虚拟手柄（如果没有物理手柄）
  /*if (!gGameController) {
      //没有手柄才显示虚拟手柄
  gui_render(sdlRenderer);
  }*/

  // 显示渲染结果
  SDL_RenderPresent(sdlRenderer);

  // 更新 FPS 计数
  ++fps_frames_curr;

  // 释放刷新锁
  SDL_AtomicSet(&can_refresh, 1);
}

/**
 * @brief 请求屏幕刷新
 *
 * 由字节码解释器调用，通知主循环需要刷新屏幕。
 * 同时更新帧计数器。
 */
void LavaNeedRefresh() {
  need_refresh = 1;
  ++fps_need_frames_curr;
}

/**
 * @brief SDL 主事件循环
 *
 * 主程序循环，负责：
 * - 处理 SDL 事件（键盘、手柄、触摸、窗口）
 * - 更新虚拟按键状态
 * - 触发屏幕刷新
 * - 控制帧率
 * - 检测退出条件
 *
 * 循环在以下情况退出：
 * - SDL_QUIT 事件
 * - force_exit_lav 标志被设置
 * - Select+Start 组合键按下
 */
void sdlLoop() {
  SDL_Event e;
  int quit = 0;
  int tick;
  unsigned int restore_tick = 0xffffffff;

  while (!quit && !force_exit_lav) {
    tick = SDL_GetTicks();

    // FPS 统计（每秒更新一次）
    if (fps_st == 0) {
      fps_st = tick;
    } else if (tick - fps_st >= 1000) {
      fps_need_frames = fps_need_frames_curr;
      fps_frames = fps_frames_curr;
      fps_need_frames_curr = fps_frames_curr = 0;
      fps_st = tick;
    }

    // 处理所有待处理事件
    while (SDL_PollEvent(&e) != 0) {
      switch (e.type) {
      case SDL_QUIT:
        // 用户请求退出（如关闭窗口）
        quit = 1;
        break;
      case SDL_KEYDOWN:
      case SDL_KEYUP:
      case SDL_CONTROLLERBUTTONDOWN:
      case SDL_CONTROLLERBUTTONUP:
        // 键盘和手柄按键事件
        checkKey(&e);
        break;
      case SDL_CONTROLLERDEVICEADDED:
      case SDL_CONTROLLERDEVICEREMOVED:
        // 手柄热插拔事件
        set_controler();
        break;
      case SDL_FINGERDOWN:
      case SDL_FINGERUP:
        // 触摸事件（虚拟手柄）
        mylog("touch!\n");
        /*if (gGameController) {
            //有手柄就不处理虚拟手柄
            break;
        }
        if (!gScreenSurfaceFull) {
                                initFullScreen2();
        }
        check_finger(&e);*/
        break;
      case SDL_WINDOWEVENT:
        // mylog("window event %d %d\n", e.window.event, e.window.windowID);
        restore_tick = tick;
        if (e.window.event == SDL_WINDOWEVENT_FOCUS_GAINED) {
          close_window_ime(sdlWindow);
        }
        if (e.window.event == SDL_WINDOWEVENT_RESIZED) {
          // mylog("window resized %d,%d",e.window.data1,e.window.data2);
          if (!gScreenSurfaceFull) {
            if (e.window.data1 >= windowWidth &&
                e.window.data2 >= windowHeight) {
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
        }
        break;
      }
    }

    // 检测 Select+Start 组合键退出
    if ((vk & (NDS_SELECT | NDS_START)) == 0) {
      quit = 1;
    }

    // 更新虚拟手柄状态
    SetGamePad(vk);

    // 刷新屏幕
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

    // 单元测试模式：定期刷新以更新时间显示（约每秒 4 次）
    static unsigned int last_unit_test_refresh = 0;
    if (unit_test_mode && SDL_AtomicGet(&can_refresh)) {
      unsigned int current_tick = SDL_GetTicks();
      if (current_tick - last_unit_test_refresh >= 250) {
        HardwareRefresh();
        last_unit_test_refresh = current_tick;
      }
    }

    // 帧率控制
    tick = SDL_GetTicks() - tick;
    if (refresh_mode == REFRESH_MODE_ASYN) {
      // 异步模式：目标约 100 FPS
      if (tick >= 0 && tick < 10) {
        SDL_Delay(10 - tick);
      }
    } else {
      // 同步模式：目标约 60 FPS
      if (tick >= 0 && tick < 16) {
        SDL_Delay(16 - tick);
      }
    }
  }
}

/**
 * @brief 日志输出函数
 *
 * 线程安全的日志输出，支持格式化字符串。
 * 在所有平台输出到标准输出。
 *
 * @param format 格式化字符串
 * @param ... 可变参数
 */
void mylog(const char *format, ...) {
  char buffer[1024];
  va_list args;
  va_start(args, format);
  vsnprintf(buffer, 1024, format, args);
  va_end(args);

#ifdef _WIN32
  printf("%s", buffer);
#else
  printf("%s", buffer);
  // FILE* fp = fopen("log.txt","ab");
  // fprintf(fp,"%s",buffer);
  // fclose(fp);
#endif
}

#ifdef _WIN32
/**
 * @brief 设置 DPI 感知（仅 Windows）
 *
 * 在高 DPI 显示器上避免模糊缩放。
 * 调用 Windows API 设置进程 DPI 感知级别。
 */
static void DpiAwareness() {
#if _WIN32_WINNT <= 0x0601
  typedef int(CALLBACK * LPFNREGISTER)(void *);
#else
  typedef int(CALLBACK * LPFNREGISTER)(DPI_AWARENESS_CONTEXT);
#endif
  HMODULE hModule = GetModuleHandle("user32.dll");
  if (hModule) {
    LPFNREGISTER func =
        (LPFNREGISTER)GetProcAddress(hModule, "SetProcessDpiAwarenessContext");
    if (func) {
#if _WIN32_WINNT <= 0x0601
      func((void *)-4);
#else
      func(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);
#endif
    }
  }
}
#endif

/**
 * @brief 程序主入口
 *
 * 解析命令行参数，初始化系统，启动字节码解释器。
 *
 * 命令行参数格式：
 * - lvm2 -h / --help：显示帮助信息
 * - lvm2 -v / --verbose：启用详细模式
 * - lvm2 <file.lav>：运行指定的 .lav 文件
 * - lvm2 <directory>：打开目录中第一个 .lav 文件
 * - lvm2 <file.lav> <func>：单元测试模式
 * - lvm2 <directory> <func>：单元测试模式
 *
 * @param argc 参数数量
 * @param args 参数数组
 * @return 0 表示成功，非 0 表示错误
 */
int main(int argc, char *args[]) {
  struct stat st;

  // 初始化刷新同步锁（1=可以刷新）
  SDL_AtomicSet(&can_refresh, 1);

#ifdef _WIN32
  DpiAwareness(); // Windows: 设置 DPI 感知
#endif
#ifdef __ANDROID__
  // Android: 请求存储权限
  if (!SDL_AndroidRequestPermission(
          "android.permission.WRITE_EXTERNAL_STORAGE")) {
    mylog("No write permission for external storage!");
    return 1;
  }
#endif

  // 无参数时打印帮助信息
  if (argc == 1) {
    printf("LavaX虚拟机 v2.0 版权所有 (C) 2003-2026 LeeSoft\n");
    printf("错误：没有指定输入文件\n");
    printf("使用 'lvm2 -h' 或 'lvm2 --help' 查看帮助信息\n");
    return 1;
  }

  // ========== 解析命令行参数 ==========
  int arg_i;
  char unit_test_dir_temp[260] = ""; // 临时保存单元测试目录
  int lav_file_found = 0;            // 是否找到了 .lav 文件

  for (arg_i = 1; arg_i < argc; arg_i++) {
    const char *arg = args[arg_i];

    // 显示帮助信息
    if (strcmp(arg, "-h") == 0 || strcmp(arg, "--help") == 0) {
      printf("Usage: %s [-v] <path>\n", args[0]);
      printf("  -v         Enable IO debug output\n");
      printf("  path       Path to a .lav file or a directory containing .lav "
             "files.\n");
      printf("\nUnit Test Mode:\n");
      printf("  %s <test_dir> <test_func>  # Run unit test\n", args[0]);
      printf("  %s <file.lav> <test_func>  # Run unit test with .lav file\n",
             args[0]);
      printf("\nExamples:\n");
      printf("  %s game.lav          # Open specific .lav file\n", args[0]);
      printf("  %s -v game.lav       # Open with IO debug\n", args[0]);
      printf("  %s /path/to/games/   # Open first .lav file in directory\n",
             args[0]);
      printf("  %s /path/to/test testFunc  # Run unit test\n", args[0]);
      printf("  %s test.lav testFunc  # Run unit test with .lav file\n",
             args[0]);
      return 0;
    }

    // 启用详细模式
    if (strcmp(arg, "-v") == 0 || strcmp(arg, "--verbose") == 0) {
      verbose_mode = 1;
      mylog("Verbose mode enabled\n");
      continue;
    }

    // 保存原始参数（用于单元测试函数名，不转绝对路径）
    const char *original_arg = args[arg_i];

    // 用于存储绝对路径（需要保持生命周期）
    char absPathBuffer[PATH_MAX + 256];

    // 将相对路径转换为绝对路径（在 initWorkDir 改变工作目录之前）
    // Unix: 以 / 开头；Windows: 以盘符开头如 D: 或 D:\ 或 D:/
    int is_absolute = (arg[0] == '/') ||
                      (arg[0] != '\0' && arg[1] == ':' &&
                       (arg[2] == '\\' || arg[2] == '/' || arg[2] == '\0'));

    if (!is_absolute) {
      char cwd[PATH_MAX];
      if (getcwd(cwd, sizeof(cwd)) != NULL) {
        snprintf(absPathBuffer, sizeof(absPathBuffer), "%s/%s", cwd, arg);
        arg = absPathBuffer;
      }
    }

    // 检查路径是否存在
    if (stat(arg, &st) == 0) {
      if (st.st_mode & S_IFDIR) {
        // 参数是目录：查找第一个 .lav 文件
        mylog("Checking directory for .lav files: %s\n", arg);
        if (!findFirstLavFile(lavFilePath, arg)) {
          // 目录中没有 .lav 文件，可能是单元测试模式
          strncpy(unit_test_dir_temp, arg, sizeof(unit_test_dir_temp) - 1);
          mylog("No .lav file found in directory, may be unit test dir: %s\n",
                arg);
        }
      } else if (st.st_mode & S_IFREG) {
        // 参数是文件：检查是否为 .lav 文件
        const char *ext = strrchr(arg, '.');
        if (ext && strcmp(ext, ".lav") == 0) {
          strcpy(lavFilePath, arg);
          lav_file_found = 1;
          single_program_mode = 1;
        } else {
          mylog("File is not a .lav file: %s\n", arg);
        }
      }
    } else {
      // 参数不是有效路径
      if (lav_file_found && unit_test_func[0] == '\0') {
        // 已找到 .lav 文件且还没有测试函数名，此参数为测试函数名
        unit_test_mode = 1;
        strncpy(unit_test_func, original_arg, sizeof(unit_test_func) - 1);
        // 追加到程序参数
        if (lavProgArgs[0] != '\0')
          strcat(lavProgArgs, " ");
        strncat(lavProgArgs, original_arg,
                sizeof(lavProgArgs) - strlen(lavProgArgs) - 1);
        unit_test_start_tick = SDL_GetTicks();
        mylog("Unit test mode: func=%s\n", unit_test_func);
      } else if (lavFilePath[0] != '\0') {
        // 已有 .lav 文件，此参数为程序参数
        if (lavProgArgs[0] != '\0')
          strcat(lavProgArgs, " ");
        strncat(lavProgArgs, arg,
                sizeof(lavProgArgs) - strlen(lavProgArgs) - 1);
      } else if (unit_test_dir_temp[0] != '\0') {
        // 已有单元测试目录，此参数为测试函数名
        unit_test_mode = 1;
        strncpy(unit_test_dir, unit_test_dir_temp, sizeof(unit_test_dir) - 1);
        strncpy(unit_test_func, original_arg, sizeof(unit_test_func) - 1);
        // 追加到程序参数
        if (lavProgArgs[0] != '\0')
          strcat(lavProgArgs, " ");
        strncat(lavProgArgs, original_arg,
                sizeof(lavProgArgs) - strlen(lavProgArgs) - 1);
        unit_test_start_tick = SDL_GetTicks();
        mylog("Unit test mode: dir=%s, func=%s\n", unit_test_dir,
              unit_test_func);
      } else {
        mylog("Path not found: %s\n", arg);
      }
    }
  }

  // 错误处理：没有找到有效的 .lav 文件
  if (argc > 1 && lavFilePath[0] == '\0') {
    fprintf(stderr, "Error: No .lav file specified or file not found.\n");
    fprintf(stderr, "Usage: %s <file.lav> [test_func]\n", args[0]);
    exit(1);
  }

  // ========== 系统初始化 ==========
  initWorkDir(); // 设置工作目录
#ifdef _WIN32
  ReadConfig("Config.ini"); // Windows: 读取配置
#endif

  // 设置字体指针
  lav_fonts = (byte *)lav_font;

  // 初始化 SDL 和图形系统
  initSystem();
  Color256Init(); // 初始化 256 色调色板

  // 设置默认日期时间（用于 LavaX 程序）
  s_year = 2022;
  s_month = 7;
  s_day = 15;
  s_hour = 9;
  s_min = 0;
  s_sec = 0;

  // 设置 RAM 指针
  ram_base = (byte *)local_ram; // 本地 RAM（显示缓冲）
  VRam = (byte *)lavax_ram;     // LavaX 程序 RAM

  // 读取系统配置
  ReadConfig("LavaXOS/System/Config.ini");

  // 启动字节码解释器线程
  SDL_CreateThread(runVm, NULL, NULL);

  // 运行主事件循环
  sdlLoop();

  // 初始化时已调用 atexit(SDL_Quit)，不需要再调 SDL_Quit()
  // SDL_Quit();
  // exit(0);

  return 0;
}
