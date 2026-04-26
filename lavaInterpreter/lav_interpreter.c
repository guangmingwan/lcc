/*
 * lav_interpreter.c - LavaX 字节码解释器
 * 
 * 用法：./lav_interpreter [-g] test.lav
 *   -g  启用SDL2图形模式
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
#include <ctype.h>
#include <math.h>
#ifdef _WIN32
#include <winsock2.h>   // Windows 用这个
#include <windows.h>
#include <fcntl.h>      // _open_osfhandle
#include <io.h>         // _fdopen
#else
#include <sys/select.h> // Linux/macOS 用原来的
#endif
#include <sys/stat.h>
#include <unistd.h>
#include "../common/platform.h"   /* 跨平台支持，Windows下UTF-8转GBK */
#include "../common/ldb.h"             /* 调试符号加载模块 */

/* gvar_data 全局数据区 - 用于 native 编译模式的 lrt_init_data */
typedef unsigned char byte;
byte gvar_data[0x10000];

extern int gb_to_utf8(char* gb, char* utf8);

/* 当前加载的 .lav 文件路径 (用于加载 .ldb) */
static char current_lav_path[1024] = "";

/* 文件句柄管理 */
#define MAX_FILES 16
static FILE *file_handles[MAX_FILES] = {NULL};
static char console_gbk_buf[256];
static int console_gbk_len = 0;

/* 单元测试模式 - 必须在 USE_SDL 块之前定义 */
int unit_test_mode = 0;          /* 单元测试模式标志 */
char unit_test_func[256] = "";   /* 测试函数名 */
char lav_prog_args[256] = "";    /* 传递给 LavaX 程序的参数 */
unsigned long unit_test_start_time = 0;  /* 测试开始时间 (毫秒) */
static int force_exit_lav = 0;

/* SDL1 图形支持 (条件编译) */
#ifdef USE_SDL

/* 在 SDL 加载前设置环境变量，禁用 stdout/stderr 重定向到文件 */
#if defined(_WIN32)
__attribute__((constructor)) static void disable_sdl_stdio_redirect(void) {
    _putenv("SDL_STDIO_REDIRECT=0");
}
#endif

#include <SDL/SDL.h>
#include <SDL/SDL_main.h>
#include "graph/vdc.h"
#include "lcd.h"
#include "font.h"

extern const unsigned char lav_font[];

/* 图形状态 - 使用新的 VDC 结构 */
static SDL_Surface *gui_surface = NULL;
static VDC *gui_vdc = NULL;                /* VDC 虚拟设备上下文 */
static int gui_width = 320;
static int gui_height = 240;
static int gui_initialized = 0;
static int gui_auto_refresh = 1;           /* 自动刷新标志，Refresh()后关闭 */
static int gui_scale = 2;                  /* 缩放倍数 */
static int gui_graph_mode = GRAPH_MODE_1BIT;
static int gui_fg_index = 15;
static int gui_bg_index = 0;
static uint32_t *gui_saved_mem = NULL;
static uint32_t *gui_help_mem = NULL;
static uint16_t gui_vk = 0x0fff;
static uint8_t gui_cur_keyb[128];
static uint8_t gui_old_keyb[128];
static uint8_t gui_lav_key = 0;
static int gui_show_keymap = 0;
static int gui_force_redraw = 0;
static int gui_dirty = 0;
static int gui_default_width = LCD_WIDTH;
static int gui_default_height = LCD_HEIGHT;
static int gui_default_graph_mode = GRAPH_MODE_1BIT;

void gui_refresh(void);

#define GUI_NDS_UP      64
#define GUI_NDS_DOWN    128
#define GUI_NDS_LEFT    32
#define GUI_NDS_RIGHT   16
#define GUI_NDS_A       1
#define GUI_NDS_B       2
#define GUI_NDS_SELECT  4
#define GUI_NDS_START   8
#define GUI_NDS_R1      256
#define GUI_NDS_L1      512
#define GUI_NDS_X       1024
#define GUI_NDS_Y       2048

static const uint8_t gui_key_code[] = {
    0, 0x14, 0x15, 0x17, 0x16, 0x0d, 0x1b, 0x1c, 0x1d, 0x13, 0x0e, 0x1f, 0x19,
    0, 0, 0, 0, 0, 0, 28, 29, 30, 31,
    'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p',
    'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', 13,
    'z', 'x', 'c', 'v', 'b', 'n', 'm', 19, 20, 14,
    25, 26, 18, 27, '0', '.', ' ', 23, 21, 22
};

static int gui_mode_mask(void)
{
    if (gui_graph_mode == GRAPH_MODE_8BIT) return 0xff;
    if (gui_graph_mode == GRAPH_MODE_4BIT) return 0x0f;
    return 0x01;
}

static int gui_palette_entries(void)
{
    if (gui_graph_mode == GRAPH_MODE_8BIT) return 256;
    if (gui_graph_mode == GRAPH_MODE_4BIT) return 16;
    return 2;
}

static int gui_fg_pixel_index(void)
{
    if (gui_graph_mode == GRAPH_MODE_1BIT) return 1;
    return gui_fg_index & gui_mode_mask();
}

static int gui_bg_pixel_index(void)
{
    if (gui_graph_mode == GRAPH_MODE_1BIT) return 0;
    return gui_bg_index & gui_mode_mask();
}

static uint32_t gui_palette_color(int index)
{
    if (gui_graph_mode == GRAPH_MODE_1BIT) {
        index = index ? 1 : 0;
    } else {
        index &= gui_mode_mask();
    }
    return lcd_get_palette_color(index);
}

static void gui_sync_colors(void)
{
    if (!gui_vdc) return;
    vw_SetBgColor(gui_vdc, gui_palette_color(gui_bg_pixel_index()));
    vw_SetFgColor(gui_vdc, gui_palette_color(gui_fg_pixel_index()));
}

static int gui_color_to_index(uint32_t color)
{
    int i;
    int count = gui_palette_entries();

    for (i = 0; i < count; i++) {
        if (gui_palette_color(i) == color) return i;
    }

    return gui_bg_pixel_index();
}

static int gui_get_pixel_index(int x, int y)
{
    if (!gui_vdc) return gui_bg_pixel_index();
    if (x < 0 || x >= gui_width || y < 0 || y >= gui_height) {
        return gui_bg_pixel_index();
    }
    return gui_color_to_index(gui_vdc->mem[y * gui_width + x]);
}

static void gui_set_pixel_index(int x, int y, int index)
{
    if (!gui_vdc) return;
    if (x < 0 || x >= gui_width || y < 0 || y >= gui_height) return;
    gui_vdc->mem[y * gui_width + x] = gui_palette_color(index);
}

static int gui_apply_type_to_index(int old_index, int type)
{
    if (type == 0) return gui_bg_pixel_index();
    if (type == 1) return gui_fg_pixel_index();
    if (type == 2) return old_index ^ gui_mode_mask();
    return gui_fg_pixel_index();
}

static void gui_plot_type(int x, int y, int type)
{
    int old_index = gui_get_pixel_index(x, y);
    gui_set_pixel_index(x, y, gui_apply_type_to_index(old_index, type));
}

static void gui_plot_raw_mode(int x, int y, int raw_mode, int src_index)
{
    int old_index;
    int new_index;
    int mask;

    if (!gui_vdc) return;
    if (x < 0 || x >= gui_width || y < 0 || y >= gui_height) return;

    old_index = gui_get_pixel_index(x, y);
    mask = gui_mode_mask();
    src_index &= mask;

    switch (raw_mode & 7) {
        case 2: /* NOT */
            new_index = src_index ^ mask;
            break;
        case 3: /* OR */
            new_index = old_index | src_index;
            break;
        case 4: /* AND */
            new_index = old_index & src_index;
            break;
        case 5: /* XOR */
            new_index = old_index ^ src_index;
            break;
        case 6: /* transparent copy */
            new_index = src_index ? src_index : old_index;
            break;
        case 0:
        case 1: /* COPY */
        default:
            new_index = src_index;
            break;
    }

    if (raw_mode & 8) {
        new_index ^= mask;
    }
    gui_set_pixel_index(x, y, new_index);
}

static int gui_vdc_mode_from_raw(int raw_mode)
{
    int base;

    switch (raw_mode & 7) {
        case 2: base = DRAW_COPY | DRAW_NOT; break;
        case 3: base = DRAW_OR; break;
        case 4: base = DRAW_AND; break;
        case 5: base = DRAW_XOR; break;
        case 6: base = DRAW_SPRITE; break;
        case 1:
        default:
            base = DRAW_COPY;
            break;
    }
    if (raw_mode & 8) base |= DRAW_NOT;
    return base;
}

static void gui_apply_graph_mode_defaults(int mode)
{
    gui_graph_mode = mode;
    gui_bg_index = 0;
    gui_fg_index = (mode == GRAPH_MODE_8BIT) ? 255 : 15;

    if (mode == GRAPH_MODE_8BIT) {
        lcd_palette_256();
    } else if (mode == GRAPH_MODE_4BIT) {
        lcd_palette_16();
    } else {
        lcd_palette_2();
    }
    gui_sync_colors();
}

static int gui_read_packed_pixel(const uint8_t *row, int px, int graph_mode)
{
    if (graph_mode == GRAPH_MODE_1BIT) {
        return (row[px >> 3] >> (7 - (px & 7))) & 1;
    }
    if (graph_mode == GRAPH_MODE_4BIT) {
        uint8_t packed = row[px >> 1];
        return (px & 1) ? (packed & 0x0f) : (packed >> 4);
    }
    return row[px];
}

static void gui_draw_bitmap_1bpp(int x, int y, int width, int height,
                                 const uint8_t *data, int stride,
                                 int raw_mode, int mirror_x)
{
    int py;
    int px;

    if (!data || width <= 0 || height <= 0) return;

    for (py = 0; py < height; py++) {
        const uint8_t *row = data + py * stride;
        for (px = 0; px < width; px++) {
            int sx = mirror_x ? (width - 1 - px) : px;
            int bit = (row[sx >> 3] >> (7 - (sx & 7))) & 1;
            int src_index = bit ? gui_fg_pixel_index() : gui_bg_pixel_index();
            gui_plot_raw_mode(x + px, y + py, raw_mode, src_index);
        }
    }
}

static void gui_draw_writeblock_pixels(int x, int y, int width, int height,
                                       const uint8_t *data, int graph_mode,
                                       int raw_mode, int mirror_x)
{
    int py;
    int px;
    int row_stride;

    if (!data || width <= 0 || height <= 0) return;

    if (graph_mode == GRAPH_MODE_1BIT) row_stride = (width + 7) >> 3;
    else if (graph_mode == GRAPH_MODE_4BIT) row_stride = (width + 1) >> 1;
    else row_stride = width;

    for (py = 0; py < height; py++) {
        const uint8_t *row = data + py * row_stride;
        for (px = 0; px < width; px++) {
            int sx = mirror_x ? (width - 1 - px) : px;
            int src_index = gui_read_packed_pixel(row, sx, graph_mode);
            gui_plot_raw_mode(x + px, y + py, raw_mode, src_index);
        }
    }
}

static const uint8_t *gui_get_legacy_ascii_6x12(uint8_t ch)
{
    return lav_font + ch * 12;
}

static const uint8_t *gui_get_legacy_ascii_8x16(uint8_t ch)
{
    return lav_font + 0x600 + ch * 16;
}

static const uint8_t *gui_get_legacy_gb12(uint8_t c1, uint8_t c2)
{
    if (c1 < 0xa1 || c1 > 0xfe || c2 < 0xa1 || c2 > 0xfe) return NULL;
    if (c1 < 0xb0) {
        return lav_font + 0x0e00 + (((c1 - 0xa1) * 94 + (c2 - 0xa1)) * 24);
    }
    return lav_font + 0x0e00 + (((c1 - 0xa7) * 94 + (c2 - 0xa1)) * 24);
}

static const uint8_t *gui_get_legacy_gb16(uint8_t c1, uint8_t c2)
{
    if (c1 < 0xa1 || c1 > 0xfe || c2 < 0xa1 || c2 > 0xfe) return NULL;
    if (c1 < 0xb0) {
        return lav_font + 0x2d7d0 + (((c1 - 0xa1) * 94 + (c2 - 0xa1)) * 32);
    }
    return lav_font + 0x2d7d0 + (((c1 - 0xa7) * 94 + (c2 - 0xa1)) * 32);
}

static int gui_keyid(uint8_t scan_code)
{
    int i;
    for (i = 1; i < (int)sizeof(gui_key_code); i++) {
        if (gui_key_code[i] == scan_code) return i;
    }
    return 0;
}

static uint8_t gui_keyval(uint8_t key_id)
{
    if (key_id < sizeof(gui_key_code)) return gui_key_code[key_id];
    return 0;
}

static void gui_update_keyboard_state(void)
{
    int i;

    memcpy(gui_old_keyb, gui_cur_keyb, sizeof(gui_cur_keyb));
    memset(gui_cur_keyb, 0, sizeof(gui_cur_keyb));

    if ((gui_vk & GUI_NDS_UP) == 0) gui_cur_keyb[1] = 1;
    if ((gui_vk & GUI_NDS_DOWN) == 0) gui_cur_keyb[2] = 1;
    if ((gui_vk & GUI_NDS_LEFT) == 0) gui_cur_keyb[3] = 1;
    if ((gui_vk & GUI_NDS_RIGHT) == 0) gui_cur_keyb[4] = 1;
    if ((gui_vk & GUI_NDS_A) == 0) gui_cur_keyb[5] = 1;
    if ((gui_vk & GUI_NDS_B) == 0) gui_cur_keyb[6] = 1;
    if ((gui_vk & GUI_NDS_SELECT) == 0) gui_cur_keyb[7] = 1;
    if ((gui_vk & GUI_NDS_START) == 0) gui_cur_keyb[8] = 1;
    if ((gui_vk & GUI_NDS_L1) == 0) gui_cur_keyb[9] = 1;
    if ((gui_vk & GUI_NDS_R1) == 0) gui_cur_keyb[10] = 1;
    if ((gui_vk & GUI_NDS_X) == 0) gui_cur_keyb[11] = 1;
    if ((gui_vk & GUI_NDS_Y) == 0) gui_cur_keyb[12] = 1;

    if (gui_lav_key < 128) {
        for (i = 1; i < (int)sizeof(gui_key_code); i++) {
            if (gui_cur_keyb[i] && !gui_old_keyb[i]) {
                gui_lav_key = gui_key_code[i] | 0x80;
                break;
            }
        }
    }
}

static void gui_handle_keydown(SDLKey sym, SDLMod mod)
{
    switch (sym) {
        case SDLK_UP: gui_vk &= ~GUI_NDS_UP; break;
        case SDLK_DOWN: gui_vk &= ~GUI_NDS_DOWN; break;
        case SDLK_LEFT: gui_vk &= ~GUI_NDS_LEFT; break;
        case SDLK_RIGHT: gui_vk &= ~GUI_NDS_RIGHT; break;
        case SDLK_l:
        case SDLK_SPACE: gui_vk &= ~GUI_NDS_A; break;
        case SDLK_k:
        case SDLK_LCTRL: gui_vk &= ~GUI_NDS_B; break;
        case SDLK_p:
        case SDLK_LSHIFT: gui_vk &= ~GUI_NDS_X; break;
        case SDLK_o:
        case SDLK_LALT: gui_vk &= ~GUI_NDS_Y; break;
        case SDLK_PAGEUP:
        case SDLK_TAB: gui_vk &= ~GUI_NDS_L1; break;
        case SDLK_PAGEDOWN:
        case SDLK_BACKSPACE: gui_vk &= ~GUI_NDS_R1; break;
        case SDLK_5:
        case SDLK_RCTRL:
            if ((gui_vk & (GUI_NDS_L1 | GUI_NDS_R1)) == GUI_NDS_R1) {
                /* reserved: grid toggle */
            } else if ((gui_vk & (GUI_NDS_L1 | GUI_NDS_R1)) == GUI_NDS_L1) {
                /* reserved: fps toggle */
            }
            gui_vk &= ~GUI_NDS_SELECT;
            break;
        case SDLK_6:
        case SDLK_RETURN:
            if ((mod & KMOD_ALT) && sym == SDLK_RETURN) {
                break;
            }
            if ((gui_vk & GUI_NDS_SELECT) == 0) {
                force_exit_lav = 1;
            }
            gui_vk &= ~GUI_NDS_START;
            break;
        case SDLK_ESCAPE:
            force_exit_lav = 1;
            gui_vk &= ~(GUI_NDS_L1 | GUI_NDS_R1 | GUI_NDS_START);
            break;
        case SDLK_F1:
            if (!gui_show_keymap) {
                if (gui_help_mem && gui_vdc) {
                    memcpy(gui_help_mem, gui_vdc->mem,
                           (size_t)gui_width * gui_height * sizeof(uint32_t));
                }
                gui_show_keymap = 1;
            } else {
                gui_show_keymap = 0;
                if (gui_help_mem && gui_vdc) {
                    memcpy(gui_vdc->mem, gui_help_mem,
                           (size_t)gui_width * gui_height * sizeof(uint32_t));
                }
            }
            gui_force_redraw = 1;
            break;
        default:
            break;
    }

    gui_update_keyboard_state();
}

static void gui_handle_keyup(SDLKey sym)
{
    switch (sym) {
        case SDLK_UP: gui_vk |= GUI_NDS_UP; break;
        case SDLK_DOWN: gui_vk |= GUI_NDS_DOWN; break;
        case SDLK_LEFT: gui_vk |= GUI_NDS_LEFT; break;
        case SDLK_RIGHT: gui_vk |= GUI_NDS_RIGHT; break;
        case SDLK_l:
        case SDLK_SPACE: gui_vk |= GUI_NDS_A; break;
        case SDLK_k:
        case SDLK_LCTRL: gui_vk |= GUI_NDS_B; break;
        case SDLK_p:
        case SDLK_LSHIFT: gui_vk |= GUI_NDS_X; break;
        case SDLK_o:
        case SDLK_LALT: gui_vk |= GUI_NDS_Y; break;
        case SDLK_PAGEUP:
        case SDLK_TAB: gui_vk |= GUI_NDS_L1; break;
        case SDLK_PAGEDOWN:
        case SDLK_BACKSPACE: gui_vk |= GUI_NDS_R1; break;
        case SDLK_5:
        case SDLK_RCTRL: gui_vk |= GUI_NDS_SELECT; break;
        case SDLK_6:
        case SDLK_RETURN: gui_vk |= GUI_NDS_START; break;
        case SDLK_ESCAPE: gui_vk |= (GUI_NDS_L1 | GUI_NDS_R1 | GUI_NDS_START); break;
        default:
            break;
    }

    gui_update_keyboard_state();
}

static void gui_pump_events(void)
{
    SDL_Event event;

    if (!gui_initialized) return;

    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            force_exit_lav = 1;
        } else if (event.type == SDL_KEYDOWN) {
            gui_handle_keydown(event.key.keysym.sym, event.key.keysym.mod);
        } else if (event.type == SDL_KEYUP) {
            gui_handle_keyup(event.key.keysym.sym);
        }
    }
}

static int gui_consume_key_event(void)
{
    gui_pump_events();
    if (gui_lav_key < 128) return 0;
    {
        int key = gui_lav_key & 0x7f;
        gui_lav_key &= 0x7f;
        return key;
    }
}

static int gui_check_key_state(int scan_code)
{
    int key_id;

    gui_pump_events();
    if (scan_code < 128) {
        key_id = gui_keyid((uint8_t)scan_code);
        if (key_id && gui_cur_keyb[key_id]) return 1;
        return 0;
    }

    for (key_id = 1; key_id < (int)sizeof(gui_key_code); key_id++) {
        if (gui_cur_keyb[key_id]) return gui_keyval((uint8_t)key_id);
    }
    return 0;
}

static void gui_release_key_state(int scan_code)
{
    int key_id;

    if (scan_code < 128) {
        key_id = gui_keyid((uint8_t)scan_code);
        if (key_id) {
            gui_cur_keyb[key_id] = 0;
            if (((uint8_t)scan_code | 0x80) == gui_lav_key) {
                gui_lav_key = (uint8_t)scan_code;
            }
        }
    } else {
        gui_lav_key = 0;
        memset(gui_cur_keyb, 0, sizeof(gui_cur_keyb));
        memset(gui_old_keyb, 0, sizeof(gui_old_keyb));
        gui_vk = 0x0fff;
    }
}

static void gui_draw_keymap_overlay(void)
{
    static const char *rows[][4] = {
        {"Arrows", "D-Pad", "Tab/PgUp", "L1"},
        {"L/Space", "A", "BS/PgDn", "R1"},
        {"K/LCtrl", "B", "5/RCtrl", "SEL"},
        {"P/LShift", "X", "6/Enter", "Start"},
        {"O/LAlt", "Y", "F1", "Help"},
        {"SEL+Start", "Exit", "Esc", "Quit"},
        {NULL, NULL, NULL, NULL}
    };
    int i;
    int y;
    int box_w;
    int box_h;
    int box_x;
    int box_y;

    if (!gui_vdc) return;

    box_w = (gui_width > 240) ? 235 : (gui_width - 12);
    box_h = (gui_height > 150) ? 140 : (gui_height - 12);
    box_x = (gui_width - box_w) / 2;
    box_y = (gui_height - box_h) / 2;

    vw_SetFgColor(gui_vdc, RGBA(20, 28, 44, 255));
    vw_FillRect(gui_vdc, box_x, box_y, box_x + box_w - 1, box_y + box_h - 1);
    vw_SetFgColor(gui_vdc, COLOR_WHITE);
    vw_DrawRect(gui_vdc, box_x, box_y, box_x + box_w - 1, box_y + box_h - 1);

    vw_SetFgColor(gui_vdc, COLOR_WHITE);
    font_draw_text(gui_vdc, "Key Mapping", -1, box_x + 12, box_y + 8, DRAW_COPY);

    vw_SetFgColor(gui_vdc, COLOR_GREEN);
    vw_DrawLine(gui_vdc, box_x + 4, box_y + 20, box_x + box_w - 5, box_y + 20);
    vw_DrawLine(gui_vdc, box_x + box_w / 2, box_y + 21, box_x + box_w / 2, box_y + box_h - 26);

    y = box_y + 28;
    for (i = 0; rows[i][0]; i++) {
        vw_SetFgColor(gui_vdc, COLOR_YELLOW);
        font_draw_text(gui_vdc, rows[i][0], -1, box_x + 6, y, DRAW_COPY);
        vw_SetFgColor(gui_vdc, COLOR_WHITE);
        font_draw_text(gui_vdc, rows[i][1], -1, box_x + 68, y, DRAW_COPY);
        vw_SetFgColor(gui_vdc, COLOR_YELLOW);
        font_draw_text(gui_vdc, rows[i][2], -1, box_x + box_w / 2 + 6, y, DRAW_COPY);
        vw_SetFgColor(gui_vdc, COLOR_WHITE);
        font_draw_text(gui_vdc, rows[i][3], -1, box_x + box_w / 2 + 68, y, DRAW_COPY);
        y += 12;
    }

    vw_SetFgColor(gui_vdc, COLOR_GREEN);
    vw_DrawLine(gui_vdc, box_x + 4, box_y + box_h - 24, box_x + box_w - 5, box_y + box_h - 24);

    vw_SetFgColor(gui_vdc, RGB(180, 255, 255));
    font_draw_text(gui_vdc, "F1 to hide", -1, box_x + 40, box_y + box_h - 20, DRAW_COPY);
    vw_SetFgColor(gui_vdc, RGB(190, 190, 190));
    font_draw_text(gui_vdc, "lvm1 compatibility", -1, box_x + 12, box_y + box_h - 10, DRAW_COPY);
}

static void gui_mark_dirty(void)
{
    gui_dirty = 1;
}

static void gui_flush_if_dirty(void)
{
    if (gui_dirty || gui_force_redraw) {
        gui_refresh();
    }
}

/* 8x8 位图字体 (ASCII 32-126) - 保留用于兼容 */
static const uint8_t font8x8[95][8] __attribute__((unused)) = {
    {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* space */
    {0x18,0x18,0x18,0x18,0x00,0x18,0x18,0x00}, /* ! */
    {0x6C,0x6C,0x24,0x00,0x00,0x00,0x00,0x00}, /* " */
    {0x6C,0x6C,0xFE,0x6C,0xFE,0x6C,0x6C,0x00}, /* # */
    {0x18,0x3E,0x58,0x38,0x1C,0x3A,0x3C,0x18}, /* $ */
    {0x00,0xC6,0xCC,0x18,0x30,0x66,0xC6,0x00}, /* % */
    {0x38,0x6C,0x38,0x76,0xDC,0xCC,0x76,0x00}, /* & */
    {0x18,0x18,0x30,0x00,0x00,0x00,0x00,0x00}, /* ' */
    {0x0C,0x18,0x30,0x30,0x30,0x18,0x0C,0x00}, /* ( */
    {0x30,0x18,0x0C,0x0C,0x0C,0x18,0x30,0x00}, /* ) */
    {0x00,0x66,0x3C,0xFF,0x3C,0x66,0x00,0x00}, /* * */
    {0x00,0x18,0x18,0x7E,0x18,0x18,0x00,0x00}, /* + */
    {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x30}, /* , */
    {0x00,0x00,0x00,0x7E,0x00,0x00,0x00,0x00}, /* - */
    {0x00,0x00,0x00,0x00,0x00,0x18,0x18,0x00}, /* . */
    {0x02,0x06,0x0C,0x18,0x30,0x60,0x40,0x00}, /* / */
    {0x3C,0x66,0x6E,0x7E,0x76,0x66,0x3C,0x00}, /* 0 */
    {0x18,0x38,0x18,0x18,0x18,0x18,0x7E,0x00}, /* 1 */
    {0x3C,0x66,0x06,0x1C,0x30,0x66,0x7E,0x00}, /* 2 */
    {0x3C,0x66,0x06,0x1C,0x06,0x66,0x3C,0x00}, /* 3 */
    {0x1C,0x3C,0x6C,0xCC,0xFE,0x0C,0x1E,0x00}, /* 4 */
    {0x7E,0x60,0x7C,0x06,0x06,0x66,0x3C,0x00}, /* 5 */
    {0x1C,0x30,0x60,0x7C,0x66,0x66,0x3C,0x00}, /* 6 */
    {0x7E,0x66,0x0C,0x18,0x18,0x18,0x18,0x00}, /* 7 */
    {0x3C,0x66,0x66,0x3C,0x66,0x66,0x3C,0x00}, /* 8 */
    {0x3C,0x66,0x66,0x3E,0x06,0x0C,0x38,0x00}, /* 9 */
    {0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x00}, /* : */
    {0x00,0x18,0x18,0x00,0x00,0x18,0x18,0x30}, /* ; */
    {0x0C,0x18,0x30,0x60,0x30,0x18,0x0C,0x00}, /* < */
    {0x00,0x00,0x7E,0x00,0x7E,0x00,0x00,0x00}, /* = */
    {0x30,0x18,0x0C,0x06,0x0C,0x18,0x30,0x00}, /* > */
    {0x3C,0x66,0x06,0x0C,0x18,0x00,0x18,0x00}, /* ? */
    {0x3C,0x66,0x6E,0x6A,0x6E,0x60,0x3C,0x00}, /* @ */
    {0x3C,0x66,0x66,0x7E,0x66,0x66,0x66,0x00}, /* A */
    {0x7C,0x66,0x66,0x7C,0x66,0x66,0x7C,0x00}, /* B */
    {0x3C,0x66,0x60,0x60,0x60,0x66,0x3C,0x00}, /* C */
    {0x78,0x6C,0x66,0x66,0x66,0x6C,0x78,0x00}, /* D */
    {0x7E,0x60,0x60,0x7C,0x60,0x60,0x7E,0x00}, /* E */
    {0x7E,0x60,0x60,0x7C,0x60,0x60,0x60,0x00}, /* F */
    {0x3C,0x66,0x60,0x6E,0x66,0x66,0x3E,0x00}, /* G */
    {0x66,0x66,0x66,0x7E,0x66,0x66,0x66,0x00}, /* H */
    {0x3C,0x18,0x18,0x18,0x18,0x18,0x3C,0x00}, /* I */
    {0x1E,0x0C,0x0C,0x0C,0x6C,0x6C,0x38,0x00}, /* J */
    {0x66,0x6C,0x78,0x70,0x78,0x6C,0x66,0x00}, /* K */
    {0x60,0x60,0x60,0x60,0x60,0x60,0x7E,0x00}, /* L */
    {0x63,0x77,0x7F,0x6B,0x63,0x63,0x63,0x00}, /* M */
    {0x66,0x76,0x7E,0x7E,0x6E,0x66,0x66,0x00}, /* N */
    {0x3C,0x66,0x66,0x66,0x66,0x66,0x3C,0x00}, /* O */
    {0x7C,0x66,0x66,0x7C,0x60,0x60,0x60,0x00}, /* P */
    {0x3C,0x66,0x66,0x66,0x6A,0x6C,0x36,0x00}, /* Q */
    {0x7C,0x66,0x66,0x7C,0x6C,0x66,0x66,0x00}, /* R */
    {0x3C,0x66,0x60,0x3C,0x06,0x66,0x3C,0x00}, /* S */
    {0x7E,0x18,0x18,0x18,0x18,0x18,0x18,0x00}, /* T */
    {0x66,0x66,0x66,0x66,0x66,0x66,0x3C,0x00}, /* U */
    {0x66,0x66,0x66,0x66,0x66,0x3C,0x18,0x00}, /* V */
    {0x63,0x63,0x63,0x6B,0x7F,0x77,0x63,0x00}, /* W */
    {0x66,0x66,0x3C,0x18,0x3C,0x66,0x66,0x00}, /* X */
    {0x66,0x66,0x66,0x3C,0x18,0x18,0x18,0x00}, /* Y */
    {0x7E,0x06,0x0C,0x18,0x30,0x60,0x7E,0x00}, /* Z */
    {0x3C,0x30,0x30,0x30,0x30,0x30,0x3C,0x00}, /* [ */
    {0x40,0x60,0x30,0x18,0x0C,0x06,0x02,0x00}, /* \ */
    {0x3C,0x0C,0x0C,0x0C,0x0C,0x0C,0x3C,0x00}, /* ] */
    {0x18,0x3C,0x66,0x00,0x00,0x00,0x00,0x00}, /* ^ */
    {0x00,0x00,0x00,0x00,0x00,0x00,0x7E,0x00}, /* _ */
    {0x30,0x18,0x0C,0x00,0x00,0x00,0x00,0x00}, /* ` */
    {0x00,0x00,0x3C,0x06,0x3E,0x66,0x3E,0x00}, /* a */
    {0x60,0x60,0x7C,0x66,0x66,0x66,0x7C,0x00}, /* b */
    {0x00,0x00,0x3C,0x60,0x60,0x60,0x3C,0x00}, /* c */
    {0x06,0x06,0x3E,0x66,0x66,0x66,0x3E,0x00}, /* d */
    {0x00,0x00,0x3C,0x66,0x7E,0x60,0x3C,0x00}, /* e */
    {0x1C,0x30,0x30,0x7C,0x30,0x30,0x30,0x00}, /* f */
    {0x00,0x00,0x3E,0x66,0x66,0x3E,0x06,0x3C}, /* g */
    {0x60,0x60,0x7C,0x66,0x66,0x66,0x66,0x00}, /* h */
    {0x18,0x00,0x38,0x18,0x18,0x18,0x3C,0x00}, /* i */
    {0x0C,0x00,0x1C,0x0C,0x0C,0x0C,0x6C,0x38}, /* j */
    {0x60,0x60,0x66,0x6C,0x78,0x6C,0x66,0x00}, /* k */
    {0x38,0x18,0x18,0x18,0x18,0x18,0x3C,0x00}, /* l */
    {0x00,0x00,0x66,0x7F,0x7F,0x6B,0x63,0x00}, /* m */
    {0x00,0x00,0x7C,0x66,0x66,0x66,0x66,0x00}, /* n */
    {0x00,0x00,0x3C,0x66,0x66,0x66,0x3C,0x00}, /* o */
    {0x00,0x00,0x7C,0x66,0x66,0x7C,0x60,0x60}, /* p */
    {0x00,0x00,0x3E,0x66,0x66,0x3E,0x06,0x06}, /* q */
    {0x00,0x00,0x7C,0x66,0x60,0x60,0x60,0x00}, /* r */
    {0x00,0x00,0x3E,0x60,0x3C,0x06,0x7C,0x00}, /* s */
    {0x30,0x30,0x7C,0x30,0x30,0x30,0x1C,0x00}, /* t */
    {0x00,0x00,0x66,0x66,0x66,0x66,0x3E,0x00}, /* u */
    {0x00,0x00,0x66,0x66,0x66,0x3C,0x18,0x00}, /* v */
    {0x00,0x00,0x63,0x6B,0x7F,0x3E,0x36,0x00}, /* w */
    {0x00,0x00,0x66,0x3C,0x18,0x3C,0x66,0x00}, /* x */
    {0x00,0x00,0x66,0x66,0x66,0x3E,0x0C,0x38}, /* y */
    {0x00,0x00,0x7E,0x0C,0x18,0x30,0x7E,0x00}, /* z */
    {0x0C,0x18,0x18,0x70,0x18,0x18,0x0C,0x00}, /* { */
    {0x18,0x18,0x18,0x18,0x18,0x18,0x18,0x00}, /* | */
    {0x30,0x18,0x18,0x0E,0x18,0x18,0x30,0x00}, /* } */
    {0x76,0xDC,0x00,0x00,0x00,0x00,0x00,0x00}, /* ~ */
};

/* 前向声明 */
static void gui_clear_screen(void);

/* 初始化SDL图形 */
int gui_init(int width, int height) {
    if (gui_initialized) return 0;
    
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        eprintf("SDL初始化失败: %s\n", SDL_GetError());
        return -1;
    }
    
#ifdef _WIN32
    /* SDL1 在 Windows 上会重定向 stdout/stderr 到文件，这里恢复到控制台 */
    freopen("CON", "w", stdout);
    freopen("CON", "w", stderr);
#endif
    
    gui_width = width;
    gui_height = height;

    /* 设置视频模式 - 支持 2x 缩放 */
    gui_surface = SDL_SetVideoMode(gui_width * gui_scale, gui_height * gui_scale, 32,
        SDL_SWSURFACE | SDL_DOUBLEBUF);

    if (!gui_surface) {
        eprintf("SDL视频模式设置失败: %s\n", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    /* 初始化新的图形模块 */
    vw_Init();                          /* 初始化图形库 */
    vw_SetFontData(lav_font);          /* 设置字体数据 */
    font_init();                        /* 初始化字体 */
    
    /* 创建 VDC 虚拟设备上下文 - 手动分配内存 */
    gui_vdc = (VDC*)malloc(sizeof(VDC));
    if (!gui_vdc) {
        eprintf("VDC 创建失败\n");
        SDL_Quit();
        return -1;
    }
    memset(gui_vdc, 0, sizeof(VDC));
    /* 为 VDC 分配像素缓冲区 */
    gui_vdc->mem = (u32*)calloc((size_t)gui_width * gui_height, sizeof(u32));
    if (!gui_vdc->mem) {
        eprintf("VDC 像素缓冲区分配失败\n");
        free(gui_vdc);
        gui_vdc = NULL;
        SDL_Quit();
        return -1;
    }
    gui_vdc->width = gui_width;
    gui_vdc->height = gui_height;
    gui_vdc->depth = 32;  /* 32位颜色 */
    /* 初始化默认状态 */
    vw_SetFgColor(gui_vdc, COLOR_WHITE);
    vw_SetBgColor(gui_vdc, COLOR_BLACK);
    vw_SetArea(gui_vdc, 0, 0, gui_width - 1, gui_height - 1);
    
    /* 初始化 LCD 缓冲区和调色板 */
    lcd_init();
    lcd_set_size(gui_width, gui_height);
    gui_saved_mem = (u32*)calloc((size_t)gui_width * gui_height, sizeof(u32));
    if (!gui_saved_mem) {
        free(gui_vdc->mem);
        free(gui_vdc);
        gui_vdc = NULL;
        lcd_cleanup();
        font_cleanup();
        SDL_Quit();
        eprintf("图形缓冲区分配失败\n");
        return -1;
    }
    gui_help_mem = (u32*)calloc((size_t)gui_width * gui_height, sizeof(u32));
    if (!gui_help_mem) {
        free(gui_saved_mem);
        gui_saved_mem = NULL;
        free(gui_vdc->mem);
        free(gui_vdc);
        gui_vdc = NULL;
        lcd_cleanup();
        font_cleanup();
        SDL_Quit();
        eprintf("帮助缓冲区分配失败\n");
        return -1;
    }
    vw_SetKeyColor(gui_vdc, 0xFF000000);
    gui_apply_graph_mode_defaults(gui_default_graph_mode);
    gui_vk = 0x0fff;
    memset(gui_cur_keyb, 0, sizeof(gui_cur_keyb));
    memset(gui_old_keyb, 0, sizeof(gui_old_keyb));
    gui_lav_key = 0;
    gui_show_keymap = 0;
    gui_force_redraw = 0;
    gui_dirty = 0;

    gui_initialized = 1;
    gui_clear_screen();
    printf("SDL图形初始化成功: %dx%d (缩放 %dx)\n", gui_width, gui_height, gui_scale);
    return 0;
}

/* 清理SDL图形 */
void gui_cleanup(void) {
    if (!gui_initialized) return;

    free(gui_saved_mem);
    gui_saved_mem = NULL;
    free(gui_help_mem);
    gui_help_mem = NULL;
    if (gui_vdc) {
        free(gui_vdc->mem);
        free(gui_vdc);
        gui_vdc = NULL;
    }
    lcd_cleanup();
    font_cleanup();
    SDL_Quit();

    gui_initialized = 0;
}

/* 更新显示 */
void gui_refresh(void) {
    int need_second_pass;

    if (!gui_initialized || !gui_vdc) return;

    need_second_pass = gui_force_redraw;
    gui_force_redraw = 0;
    gui_pump_events();

    /* 将 VDC 像素数据缩放并复制到 SDL 屏幕 */
    SDL_LockSurface(gui_surface);
    uint32_t *screen_pixels = (uint32_t*)gui_surface->pixels;
    int screen_pitch = gui_surface->pitch / 4;
    uint32_t *src_pixels = gui_vdc->mem;

    /* 使用 LCD 缩放算法或简单缩放 */
    if (gui_scale == 2) {
        /* 2x 缩放 */
        for (int y = 0; y < gui_height; y++) {
            for (int x = 0; x < gui_width; x++) {
                uint32_t pixel = src_pixels[y * gui_width + x];
                screen_pixels[(y * 2) * screen_pitch + (x * 2)] = pixel;
                screen_pixels[(y * 2) * screen_pitch + (x * 2) + 1] = pixel;
                screen_pixels[(y * 2 + 1) * screen_pitch + (x * 2)] = pixel;
                screen_pixels[(y * 2 + 1) * screen_pitch + (x * 2) + 1] = pixel;
            }
        }
    } else if (gui_scale == 3) {
        /* 3x 缩放 */
        for (int y = 0; y < gui_height; y++) {
            for (int x = 0; x < gui_width; x++) {
                uint32_t pixel = src_pixels[y * gui_width + x];
                for (int dy = 0; dy < 3; dy++) {
                    for (int dx = 0; dx < 3; dx++) {
                        screen_pixels[(y * 3 + dy) * screen_pitch + (x * 3 + dx)] = pixel;
                    }
                }
            }
        }
    } else {
        /* 其他缩放倍数 - 简单复制 */
        for (int y = 0; y < gui_height; y++) {
            for (int x = 0; x < gui_width; x++) {
                uint32_t pixel = src_pixels[y * gui_width + x];
                for (int dy = 0; dy < gui_scale; dy++) {
                    for (int dx = 0; dx < gui_scale; dx++) {
                        screen_pixels[(y * gui_scale + dy) * screen_pitch + (x * gui_scale + dx)] = pixel;
                    }
                }
            }
        }
    }

    if (gui_show_keymap) {
        gui_draw_keymap_overlay();
    }
    SDL_UnlockSurface(gui_surface);
    SDL_Flip(gui_surface);

    if (gui_force_redraw && !need_second_pass) {
        gui_refresh();
        return;
    }
    gui_dirty = 0;
}

/* 设置像素点 (支持 type=0/1/2 模式) - 兼容旧代码 */
static inline void gui_set_pixel(int x, int y, int type) {
    if (!gui_vdc) return;
    
    switch (type) {
        case 0:  /* 背景色 */
            vw_DrawPixel(gui_vdc, x, y);
            gui_vdc->mem[y * gui_width + x] = gui_vdc->bgcolor;
            break;
        case 1:  /* 前景色 */
            vw_DrawPixel(gui_vdc, x, y);
            break;
        case 2:  /* XOR 取反 */
            {
                int old_mode = gui_vdc->draw_mode;
                vw_SetDrawMode(gui_vdc, DRAW_XOR);
                vw_DrawPixel(gui_vdc, x, y);
                vw_SetDrawMode(gui_vdc, old_mode);
            }
            break;
        default:
            vw_DrawPixel(gui_vdc, x, y);
            break;
    }
}

/* 设置像素点颜色 (直接指定 RGBA 颜色) */
static inline void gui_set_pixel_color(int x, int y, uint32_t color) {
    if (!gui_vdc) return;
    if (x < 0 || x >= gui_width || y < 0 || y >= gui_height) return;
    uint32_t old_fg = vw_SetFgColor(gui_vdc, color);
    vw_DrawPixel(gui_vdc, x, y);
    vw_SetFgColor(gui_vdc, old_fg);
}

/* 处理SDL事件 (非阻塞) */
int gui_poll_event(void) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            return -1;  /* 窗口关闭 */
        }
    }
    return 0;
}

/* 清屏 */
void gui_clear_screen(void) {
    if (!gui_initialized || !gui_vdc) return;
    gui_sync_colors();
    vw_ClearArea(gui_vdc);
    gui_refresh();
}

/* 设置颜色 (RGB) - 文曲星风格灰度色调 */
uint32_t gui_color(int color) {
    return gui_palette_color(color);
}

/* 画点 (type: 0=背景色, 1=前景色, 2=XOR取反) */
void gui_draw_point(int x, int y, int type) {
    gui_plot_type(x, y, type);
}

/* 画线 (Bresenham算法) */
void gui_draw_line(int x1, int y1, int x2, int y2, int type) {
    int dx, sx, dy, sy, err, e2;

    if (!gui_initialized || !gui_vdc) return;

    dx = abs(x2 - x1);
    sx = x1 < x2 ? 1 : -1;
    dy = -abs(y2 - y1);
    sy = y1 < y2 ? 1 : -1;
    err = dx + dy;

    for (;;) {
        gui_plot_type(x1, y1, type);
        if (x1 == x2 && y1 == y2) break;
        e2 = err << 1;
        if (e2 >= dy) {
            err += dy;
            x1 += sx;
        }
        if (e2 <= dx) {
            err += dx;
            y1 += sy;
        }
    }
}

/* 画矩形 */
void gui_draw_box(int x1, int y1, int x2, int y2, int mode, int type) {
    int x, y, t;

    if (!gui_initialized || !gui_vdc) return;
    if (x1 > x2) { t = x1; x1 = x2; x2 = t; }
    if (y1 > y2) { t = y1; y1 = y2; y2 = t; }

    if (mode) {
        for (y = y1; y <= y2; y++) {
            for (x = x1; x <= x2; x++) {
                gui_plot_type(x, y, type);
            }
        }
    } else {
        for (x = x1; x <= x2; x++) {
            gui_plot_type(x, y1, type);
            gui_plot_type(x, y2, type);
        }
        for (y = y1; y <= y2; y++) {
            gui_plot_type(x1, y, type);
            gui_plot_type(x2, y, type);
        }
    }
}

/* 画圆 (中点圆算法) */
void gui_draw_circle(int cx, int cy, int r, int fill, int type) {
    uint32_t old_fg;
    int old_mode;

    if (!gui_initialized || !gui_vdc) return;
    if (r < 0) return;

    old_fg = gui_vdc->fgcolor;
    old_mode = gui_vdc->draw_mode;
    vw_SetFgColor(gui_vdc, (type == 0) ? gui_palette_color(gui_bg_pixel_index())
                                       : gui_palette_color(gui_fg_pixel_index()));
    vw_SetDrawMode(gui_vdc, (type == 2) ? DRAW_XOR : DRAW_COPY);
    if (fill) vw_FillCircle(gui_vdc, cx, cy, r);
    else vw_DrawCircle(gui_vdc, cx, cy, r);
    vw_SetDrawMode(gui_vdc, old_mode);
    vw_SetFgColor(gui_vdc, old_fg);
}

/* 填充区域 */
void gui_draw_fill(int x1, int y1, int x2, int y2, int type) {
    gui_draw_box(x1, y1, x2, y2, 1, type);
}

void gui_draw_ellipse(int cx, int cy, int rx, int ry, int fill, int type) {
    uint32_t old_fg;
    int old_mode;

    if (!gui_initialized || !gui_vdc) return;
    if (rx < 0 || ry < 0) return;

    old_fg = gui_vdc->fgcolor;
    old_mode = gui_vdc->draw_mode;
    vw_SetFgColor(gui_vdc, (type == 0) ? gui_palette_color(gui_bg_pixel_index())
                                       : gui_palette_color(gui_fg_pixel_index()));
    vw_SetDrawMode(gui_vdc, (type == 2) ? DRAW_XOR : DRAW_COPY);
    if (fill) vw_FillEllipse(gui_vdc, cx, cy, rx, ry);
    else vw_DrawEllipse(gui_vdc, cx, cy, rx, ry);
    vw_SetDrawMode(gui_vdc, old_mode);
    vw_SetFgColor(gui_vdc, old_fg);
}

void gui_draw_text_mode(int x, int y, const char *str, int mode) {
    const unsigned char *p = (const unsigned char *)str;
    int raw_mode = mode & 0x0f;
    int mirror_x = (mode & 0x20) ? 1 : 0;

    if (!gui_initialized || !gui_vdc || !str) return;

    while (*p) {
        if (mode & 0x80) {
            if (*p < 0x80) {
                gui_draw_bitmap_1bpp(x, y, 8, 16, gui_get_legacy_ascii_8x16(*p),
                                     1, raw_mode, mirror_x);
                x += 8;
                p++;
            } else if (p[1]) {
                const uint8_t *glyph = gui_get_legacy_gb16(p[0], p[1]);
                if (glyph) {
                    gui_draw_bitmap_1bpp(x, y, 16, 16, glyph, 2, raw_mode, mirror_x);
                }
                x += 16;
                p += 2;
            } else {
                break;
            }
        } else {
            if (*p < 0x80) {
                gui_draw_bitmap_1bpp(x, y, 6, 12, gui_get_legacy_ascii_6x12(*p),
                                     1, raw_mode, mirror_x);
                x += 6;
                p++;
            } else if (p[1]) {
                const uint8_t *glyph = gui_get_legacy_gb12(p[0], p[1]);
                if (glyph) {
                    gui_draw_bitmap_1bpp(x, y, 12, 12, glyph, 2, raw_mode, mirror_x);
                }
                x += 12;
                p += 2;
            } else {
                break;
            }
        }
    }
}

/* 绘制字符 (8x8位图字体) - 使用新字体模块 */
void gui_draw_char(int x, int y, char c, uint32_t color) {
    if (!gui_initialized || !gui_vdc) return;
    if (c < 32 || c > 126) return;
    
    uint32_t old_fg = vw_SetFgColor(gui_vdc, color);
    font_draw_char(gui_vdc, c, x, y, DRAW_COPY);
    vw_SetFgColor(gui_vdc, old_fg);
}

/* 绘制字符串 - 支持中文 */
void gui_draw_text(int x, int y, const char *str, int color) {
    if (!gui_initialized || !gui_vdc) return;
    
    /* 使用前景色绘制，确保与背景色有对比 */
    uint32_t c = gui_color(color);
    uint32_t old_fg = vw_SetFgColor(gui_vdc, c);
    
    /* 使用新的字体模块绘制文本，支持中文 */
    font_draw_text(gui_vdc, str, -1, x, y, DRAW_COPY);
    
    vw_SetFgColor(gui_vdc, old_fg);
}

/* 获取按键状态 (返回文曲星键码) */
int gui_check_key(int mode) {
    if (!gui_initialized) return 0;
    if (force_exit_lav) return -1;
    return gui_check_key_state(mode);
}

/* 绘制单元测试信息面板 */
void draw_unit_test_info(void) {
    if (!unit_test_mode || !gui_initialized || !gui_vdc) return;
    
    char buf[256];
    char time_buf[16];
    int box_w = 280, box_h = 60;
    int box_x = (gui_width - box_w) / 2;
    int box_y = (gui_height - box_h) / 2;
    
    /* 计算流逝时间 */
#ifdef _WIN32
    unsigned long elapsed_ms = GetTickCount() - unit_test_start_time;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    unsigned long current_time = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
    unsigned long elapsed_ms = current_time - unit_test_start_time;
#endif
    unsigned int total_sec = elapsed_ms / 1000;
    unsigned int hh = total_sec / 3600;
    unsigned int mm = (total_sec % 3600) / 60;
    unsigned int ss = total_sec % 60;
    sprintf(time_buf, "%02u:%02u:%02u", hh, mm, ss);
    
    /* 绘制半透明背景 */
    uint32_t old_fg = gui_vdc->fgcolor;
    uint32_t old_bg = gui_vdc->bgcolor;
    uint32_t old_key = gui_vdc->keycolor;
    
    vw_SetBgColor(gui_vdc, 0xFF183050);  /* 深蓝色背景 */
    vw_SetFgColor(gui_vdc, 0xFFFFFFFF);  /* 白色前景 */
    vw_FillRect(gui_vdc, box_x, box_y, box_x + box_w - 1, box_y + box_h - 1);
    
    /* 绘制边框 */
    vw_SetFgColor(gui_vdc, 0xFFFFFFFF);
    vw_DrawRect(gui_vdc, box_x, box_y, box_x + box_w - 1, box_y + box_h - 1);
    
    /* 标题 "Unit Test" */
    vw_SetFgColor(gui_vdc, 0xFFFFFFFF);
    font_draw_text(gui_vdc, "Unit Test", -1, box_x + 10, box_y + 8, DRAW_COPY);
    
    /* 显示测试函数名 */
    vw_SetFgColor(gui_vdc, 0xFFFFFF00);  /* 黄色 */
    font_draw_text(gui_vdc, "Func:", -1, box_x + 10, box_y + 24, DRAW_COPY);
    vw_SetFgColor(gui_vdc, 0xFFFFFFFF);
    snprintf(buf, sizeof(buf), "%s", unit_test_func);
    buf[30] = '\0';
    font_draw_text(gui_vdc, buf, -1, box_x + 60, box_y + 24, DRAW_COPY);
    
    /* 显示流逝时间 */
    vw_SetFgColor(gui_vdc, 0xFFFFFF00);  /* 黄色 */
    font_draw_text(gui_vdc, "Time:", -1, box_x + 10, box_y + 40, DRAW_COPY);
    vw_SetFgColor(gui_vdc, 0xFFC0C0C0);  /* 浅灰色 */
    font_draw_text(gui_vdc, time_buf, -1, box_x + 60, box_y + 40, DRAW_COPY);
    
    /* 恢复颜色设置 */
    vw_SetFgColor(gui_vdc, old_fg);
    vw_SetBgColor(gui_vdc, old_bg);
    vw_SetKeyColor(gui_vdc, old_key);
}

#endif /* USE_SDL2 */

/* 字节码定义 (与 lvm2 的 codes 数组完全一致) */
enum { CONCHAR=1,CONINT,CONLONG,VCHAR,VINT,VLONG,GCHAR,GINT,GLONG,
		ACHAR,AINT,ALONG,CONSTRING,LVCHAR,LVINT,LVLONG,
		LGCHAR,LGINT,LGLONG,LACHAR,LAINT,LALONG,
		/* 注意: lvm2 codes[23]=push_along(重复), codes[24]=push_lalong(重复) */
		/* lvm1 原来定义为 OFFSET=23, LOFFSET=24，这是错误的！ */
		ALONG_ALIAS,LALONG_ALIAS,LLONG,TK_TEXT,TK_GRAPH,
		TK_sub,TK_inc,TK_dec,TK_INC,TK_DEC,TK_ADD,TK_SUB,
		TK_and,TK_or,TK_not,TK_xor,TK_AND,TK_OR,TK_NOT,
		TK_MUL,TK_DIV,TK_MOD,TK_LSHIFT,TK_RSHIFT,
		TK_EQL,TK_NEQ,TK_LEQ,TK_GEQ,TK_GT,TK_LS,
		TK_LET,TK_PTR,TK_CPTR,TK_pop,TK_JMPE,TK_JMPN,TK_JMP,
		TK_SETSP,TK_CALL,TK_ADDBP,TK_SUBBP,TK_EXIT,TK_PRESET,
		TK_GBUF,TK_SECRET,TK_LOADALL,TK_QADD,TK_QSUB,TK_QMUL,TK_QDIV,
		TK_QMOD,TK_QLSHIFT,TK_QRSHIFT,TK_QEQU,TK_QNEQ,TK_QGREAT,
		TK_QLESS,TK_QGE,TK_QLE,TK_IPTR,TK_LPTR,
		TK_IcF,TK_FcI,TK_ADDff,TK_ADDf,TK_ADD0f,TK_SUBff,TK_SUBf,TK_SUB0f,
		TK_MULff,TK_MULf,TK_MUL0f,TK_DIVff,TK_DIVf,TK_DIV0f,TK_subf,
		TK_LSf,TK_GTf,TK_EQLf,TK_NEQf,TK_LEQf,TK_GEQf,
		TK_f0,TK_CIPTR,TK_CLPTR,TK_LcC,TK_LcI,TK_LETX,TK_AX,TK_IDX,
		TK_PASS,TK_VOID,TK_DEBUG,TK_FUNCID=116,
		/* 系统调用 (>=128) */
		TK_PUTCHAR=128,TK_GETCHAR,TK_PRINTF,TK_STRCPY,TK_STRLEN,
		TK_SETSCREEN,TK_UPDATELCD,TK_DELAY,TK_WRITEBLOCK,
		TK_REFRESH,TK_TEXTOUT,TK_BLOCK,TK_RECTANGLE,TK_EXIT0,
		TK_CLEARSCREEN,TK_ABS,TK_RAND,TK_SRAND,TK_LOCATE,TK_INKEY,
		TK_POINT,TK_GETPOINT,TK_LINE,TK_BOX,TK_CIRCLE,TK_ELLIPSE,
		TK_BEEP,TK_ISALNUM,TK_ISALPHA,TK_ISCNTRL,TK_ISDIGIT,
		TK_ISGRAPH,TK_ISLOWER,TK_ISPRINT,TK_ISPUNCT,TK_ISSPACE,TK_ISUPPER,
		TK_ISXDIGIT,TK_STRCAT,TK_STRCHR,TK_STRCMP,TK_STRSTR,
		TK_TOLOWER,TK_TOUPPER,TK_MEMSET,TK_MEMCPY,TK_FOPEN,TK_FCLOSE,
		TK_FREAD,TK_FWRITE,TK_FSEEK,TK_FTELL,TK_FEOF,TK_REWIND,
		TK_GETC,TK_PUTC,TK_SPRINTF,TK_MAKEDIR,TK_DELETEFILE,TK_GETMS,
		TK_CHECKKEY,TK_MEMMOVE,TK_CRC16,TK_JIAMI,TK_CHDIR,TK_FILELIST,
		TK_GETTIME,TK_SETTIME,TK_GETWORD,TK_XDRAW,TK_RELEASEKEY,
		TK_GETBLOCK,TK_SIN,TK_COS,TK_FILL,TK_SETGRAPH,TK_SETBG,
		TK_SETFG,TK_SETLIST,TK_FADE,TK_EXEC,TK_FINDFILE,TK_GETFILENUM,
		TK_SYSTEM,TK_MATH,TK_SETPALETTE,TK_GETCMDLINE,TK_OEM
};

/* 变量类型定义 */
#define TYPE_CHAR   1
#define TYPE_INT    2
#define TYPE_LONG   4
#define TYPE_FLOAT  8

/* 操作码名称查找表 */
static const char *opcode_names[] = {
    /* 0x00 */ "nop",
    /* 0x01 */ "push_char",
    /* 0x02 */ "push_int",
    /* 0x03 */ "push_long",
    /* 0x04 */ "push_vchar",
    /* 0x05 */ "push_vint",
    /* 0x06 */ "push_vlong",
    /* 0x07 */ "push_gchar",
    /* 0x08 */ "push_gint",
    /* 0x09 */ "push_glong",
    /* 0x0A */ "push_achar",
    /* 0x0B */ "push_aint",
    /* 0x0C */ "push_along",
    /* 0x0D */ "push_string",
    /* 0x0E */ "push_lvchar",
    /* 0x0F */ "push_lvint",
    /* 0x10 */ "push_lvlong",
    /* 0x11 */ "push_lgchar",
    /* 0x12 */ "push_lgint",
    /* 0x13 */ "push_lglong",
    /* 0x14 */ "push_lachar",
    /* 0x15 */ "push_laint",
    /* 0x16 */ "push_lalong",
    /* 0x17 */ "push_along_alias",
    /* 0x18 */ "push_lalong_alias",
    /* 0x19 */ "push_llong",
    /* 0x1A */ "push_text",
    /* 0x1B */ "push_graph",
    /* 0x1C */ "TK_sub",
    /* 0x1D */ "TK_inc",
    /* 0x1E */ "TK_dec",
    /* 0x1F */ "TK_INC",
    /* 0x20 */ "TK_DEC",
    /* 0x21 */ "TK_ADD",
    /* 0x22 */ "TK_SUB",
    /* 0x23 */ "TK_and",
    /* 0x24 */ "TK_or",
    /* 0x25 */ "TK_not",
    /* 0x26 */ "TK_xor",
    /* 0x27 */ "TK_AND",
    /* 0x28 */ "TK_OR",
    /* 0x29 */ "TK_NOT",
    /* 0x2A */ "TK_MUL",
    /* 0x2B */ "TK_DIV",
    /* 0x2C */ "TK_MOD",
    /* 0x2D */ "TK_LSHIFT",
    /* 0x2E */ "TK_RSHIFT",
    /* 0x2F */ "TK_EQL",
    /* 0x30 */ "TK_NEQ",
    /* 0x31 */ "TK_LEQ",
    /* 0x32 */ "TK_GEQ",
    /* 0x33 */ "TK_GT",
    /* 0x34 */ "TK_LS",
    /* 0x35 */ "TK_LET",
    /* 0x36 */ "TK_PTR",
    /* 0x37 */ "TK_CPTR",
    /* 0x38 */ "TK_pop",
    /* 0x39 */ "TK_JMPE",
    /* 0x3A */ "TK_JMPN",
    /* 0x3B */ "TK_JMP",
    /* 0x3C */ "TK_SETSP",
    /* 0x3D */ "TK_CALL",
    /* 0x3E */ "TK_ADDBP",
    /* 0x3F */ "TK_SUBBP",
    /* 0x40 */ "TK_EXIT",
    /* 0x41 */ "TK_PRESET",
    /* 0x42 */ "TK_GBUF",
    /* 0x43 */ "TK_SECRET",
    /* 0x44 */ "TK_LOADALL",
    /* 0x45 */ "TK_QADD",
    /* 0x46 */ "TK_QSUB",
    /* 0x47 */ "TK_QMUL",
    /* 0x48 */ "TK_QDIV",
    /* 0x49 */ "TK_QMOD",
    /* 0x4A */ "TK_QLSHIFT",
    /* 0x4B */ "TK_QRSHIFT",
    /* 0x4C */ "TK_QEQU",
    /* 0x4D */ "TK_QNEQ",
    /* 0x4E */ "TK_QGREAT",
    /* 0x4F */ "TK_QLESS",
    /* 0x50 */ "TK_QGE",
    /* 0x51 */ "TK_QLE",
    /* 0x52 */ "TK_IPTR",
    /* 0x53 */ "TK_LPTR",
    /* 0x54 */ "TK_IcF",
    /* 0x55 */ "TK_FcI",
    /* 0x56 */ "TK_ADDff",
    /* 0x57 */ "TK_ADDf",
    /* 0x58 */ "TK_ADD0f",
    /* 0x59 */ "TK_SUBff",
    /* 0x5A */ "TK_SUBf",
    /* 0x5B */ "TK_SUB0f",
    /* 0x5C */ "TK_MULff",
    /* 0x5D */ "TK_MULf",
    /* 0x5E */ "TK_MUL0f",
    /* 0x5F */ "TK_DIVff",
    /* 0x60 */ "TK_DIVf",
    /* 0x61 */ "TK_DIV0f",
    /* 0x62 */ "TK_subf",
    /* 0x63 */ "TK_LSf",
    /* 0x64 */ "TK_GTf",
    /* 0x65 */ "TK_EQLf",
    /* 0x66 */ "TK_NEQf",
    /* 0x67 */ "TK_LEQf",
    /* 0x68 */ "TK_GEQf",
    /* 0x69 */ "TK_f0",
    /* 0x6A */ "TK_CIPTR",
    /* 0x6B */ "TK_CLPTR",
    /* 0x6C */ "TK_LcC",
    /* 0x6D */ "TK_LcI",
    /* 0x6E */ "TK_LETX",
    /* 0x6F */ "push_ax",
    /* 0x70 */ "cal_idx",
    /* 0x71 */ "TK_PASS",
    /* 0x72 */ "TK_VOID",
    /* 0x73 */ "TK_DEBUG",
    /* 0x74 */ "TK_FUNCID"
};

static inline const char *get_opcode_name(uint8_t opcode) {
    if (opcode < sizeof(opcode_names) / sizeof(opcode_names[0])) {
        return opcode_names[opcode];
    }
    if (opcode >= 128) {
        return "syscall";
    }
    return "???";
}

/* RamBits 全局变量 */
int RamBits = 16;  /* 默认 16 位 */

/* 调试选项 */
int debug_mode = 0;      /* -d 调试模式 */
int verbose_mode = 0;    /* -v 详细调试模式 */
int step_mode = 0;       /* -s 单步模式 */
int gui_mode = 0;        /* -g SDL2图形模式 */
int break_count = 0;     /* 断点数量 */
int breakpoints[64];     /* 断点地址列表 */

/* 保存最后弹出的值（用于 TK_JMPE/TK_JMPN） */
static int32_t last_popped_value = 0;

/* 解释器状态 - 重构为匹配 Lvm-linux 的双栈架构 */
typedef struct {
    /* === Lvm-linux 兼容字段 === */
    uint8_t *lRam;          /* 统一内存 (包含代码、数据、局部变量) */
    size_t lRam_size;       /* lRam 大小 */
    uint8_t *pLAVA;         /* 代码段起始指针 */
    uint8_t *lPC;           /* 程序计数器 (指向代码中的位置) */
    int RamBits;            /* 地址位数 (16/24/32) */
    
    /* 表达式求值栈 - 所有值都压入这里 */
    uint8_t *eval_stack;    /* 表达式栈基地址 */
    uint8_t eval_top;       /* 与 lvm2 一致：8 位环形栈偏移 */
    uint8_t call_eval_top[1024]; /* 每层函数进入时的求值栈高度 */
    int call_depth;
    uint32_t fp_cleanup_skip_ip;  /* 特殊函数指针清理块的跳过位置 */
    
    /* 局部变量栈 */
    uint32_t local_bp;      /* 局部变量基地址 (在 lRam 中) */
    uint32_t local_sp;      /* 局部变量栈顶 (在 lRam 中) */
    
    /* 全局变量数据区 */
    uint32_t data_start;    /* 全局变量起始地址 (在 lRam 中) */
    
    /* === 原有字段 (保留用于向后兼容) === */
    uint8_t *code;          /* 代码段指针 (等于 pLAVA) */
    size_t code_size;
    int32_t *stack;         /* 运行时栈 (废弃，使用 eval_stack) */
    size_t stack_size;
    int32_t sp;             /* 栈指针 (废弃) */
    int32_t bp;             /* 基址指针 (废弃，使用 local_bp) */
    int32_t ip;             /* 指令指针 (废弃，使用 lPC) */
    uint8_t *data;          /* 数据段指针 (等于 lRam + data_start) */
    size_t data_size;
    uint8_t *local_vars;    /* 局部变量 (废弃，使用 lRam + local_bp) */
    size_t local_vars_size;
    int exit_code;          /* 程序退出码 */
    int running;            /* 运行状态 */
    
    /* === 调试支持字段 === */
    int func_stack[1024];   /* 函数调用栈 */
    long line_stack[1024];  /* 行号调用栈 */
    int func_top;           /* 函数调用栈顶 */
    int cur_funcid;         /* 当前函数 ID */
    long d_line;            /* 当前行号 */
    long call_line_stack[1024]; /* 调用位置行号栈 */
    int call_line_top;      /* 调用位置行号栈顶 */
} Interpreter;

/* 地址解析辅助函数
 * 全局变量基址: 0x2000 (VAR_START_ADDR)
 * 0x0000-0x1FFF: 局部变量区域
 * 0x2000-0xFFFF: 全局变量区域（数据段）
 */
static inline uint8_t* resolve_addr(Interpreter *interp, int32_t addr) {
    /* 优先使用 lRam 统一内存（Lvm-linux 兼容方式） */
    if (interp->lRam && addr >= 0 && addr < (int32_t)interp->lRam_size) {
        return interp->lRam + addr;
    }
    /* 后备方案：分离的内存区域 */
    if (addr >= 0x2000 && addr < 0x2000 + (int32_t)interp->data_size) {
        /* 全局变量区域 */
        return interp->data + addr - 0x2000;
    } else if (addr >= 0x10 && addr < (int32_t)interp->code_size) {
        /* 代码段地址（字符串常量） */
        return interp->code + addr;
    } else if (addr >= 0 && addr < (int32_t)interp->local_vars_size) {
        /* 局部变量区域 */
        return interp->local_vars + addr;
    }
    return NULL;
}

/* 变量信息结构 (与编译器中的 struct svar 对应) */
typedef struct {
    int32_t type;
    int32_t bytes;
    int32_t addr;
    int32_t func_id;
    int32_t param[10];
    int32_t attrib[10];
    char name[32];
    int32_t type0;
} VarInfo;

/* 函数原型 */
int interpreter_init(Interpreter *interp, const char *filename);
void interpreter_cleanup(Interpreter *interp);
int interpreter_run(Interpreter *interp);
int32_t stack_pop(Interpreter *interp);
void stack_push(Interpreter *interp, int32_t value);
int32_t execute_syscall(Interpreter *interp, int32_t func_id);

/* ========== Lvm-linux 兼容的内存操作函数 ========== */

/* 从 lRam 读取一个字节 */
static inline uint8_t lRamRead(Interpreter *interp, uint32_t addr) {
    if (addr >= interp->lRam_size) {
        eprintf("错误：lRamRead 越界访问 addr=0x%X (size=0x%zX)\n", addr, interp->lRam_size);
        ldb_print_backtrace(interp->func_stack, interp->line_stack, interp->func_top, interp->ip, interp->d_line);
        interp->running = 0;
        return 0;
    }
    return interp->lRam[addr];
}

/* 向 lRam 写入一个字节 */
static inline void lRamWrite(Interpreter *interp, uint32_t addr, uint8_t val) {
    if (addr >= interp->lRam_size) {
        eprintf("错误：lRamWrite 越界访问 addr=0x%X (size=0x%zX)\n", addr, interp->lRam_size);
        ldb_print_backtrace(interp->func_stack, interp->line_stack, interp->func_top, interp->ip, interp->d_line);
        interp->running = 0;
        return;
    }
    interp->lRam[addr] = val;
}

static inline uint8_t eval_pos(uint32_t pos) {
    return (uint8_t)pos;
}

static inline int32_t eval_read32(Interpreter *interp, uint32_t pos) {
    return *(int32_t*)(interp->eval_stack + eval_pos(pos));
}

static inline void eval_write32(Interpreter *interp, uint32_t pos, int32_t val) {
    *(int32_t*)(interp->eval_stack + eval_pos(pos)) = val;
}

static inline int16_t eval_read16(Interpreter *interp, uint32_t pos) {
    return *(int16_t*)(interp->eval_stack + eval_pos(pos));
}

static inline void eval_write16(Interpreter *interp, uint32_t pos, int16_t val) {
    *(int16_t*)(interp->eval_stack + eval_pos(pos)) = val;
}

/* 从表达式栈弹出一个 32 位值 (Lvm-linux 的 get_val) */
static inline int32_t get_val(Interpreter *interp) {
    interp->eval_top = eval_pos(interp->eval_top - 4);
    return eval_read32(interp, interp->eval_top);
}

/* 向表达式栈压入一个 32 位值 (Lvm-linux 的 put_val) */
static inline void put_val(Interpreter *interp, int32_t val) {
    eval_write32(interp, interp->eval_top, val);
    interp->eval_top = eval_pos(interp->eval_top + 4);
}

static int decode_file_handle(int handle) {
    uint8_t raw = (uint8_t)handle;
    if (raw >= 0x80 && raw < 0x80 + MAX_FILES) {
        return raw - 0x80;
    }
    return -1;
}

static void flush_console_gbk(void) {
    if (console_gbk_len <= 0) {
        return;
    }
    console_gbk_buf[console_gbk_len] = '\0';
#ifdef _WIN32
    fputs(console_gbk_buf, stdout);
#else
    {
        char utf8_buf[512];
        gb_to_utf8(console_gbk_buf, utf8_buf);
        fputs(utf8_buf, stdout);
    }
#endif
    memset(console_gbk_buf, 0, sizeof(console_gbk_buf));
    console_gbk_len = 0;
}

static void console_put_byte(uint8_t c) {
    // GBK 编码规则：
    // 高字节: 0x81-0xFE
    // 低字节: 0x40-0xFE (包括 0x40-0x7E 和 0x80-0xFE)
    // 
    // 当缓存中有高字节时，下一个字节必须被视为低字节，
    // 即使它 < 0x80（如 "馬" = 0xF1 0x52，低字节 0x52 < 0x80）
    if (console_gbk_len > 0) {
        // 缓存中有高字节，这个字节是低字节
        console_gbk_buf[console_gbk_len++] = (char)c;
        flush_console_gbk();
        return;
    }
    
    // 缓存为空
    if (c < 0x80 || c == '\n' || c == '\r') {
        // ASCII 字符或换行
        putchar(c);
        return;
    }
    
    // GBK 高字节，缓存起来等待低字节
    if (console_gbk_len >= (int)sizeof(console_gbk_buf) - 2) {
        flush_console_gbk();
    }
    console_gbk_buf[console_gbk_len++] = (char)c;
}

static void console_put_text(const char *s) {
    while (s && *s) {
        console_put_byte((uint8_t)*s++);
    }
}

static const char *map_vm_path(const char *path, char *buf, size_t buf_size) {
    const char *rel = path;
    if (!path || !*path || buf_size == 0) {
        return path;
    }

    if (strncmp(path, "/2/", 3) == 0) {
        rel = path + 3;
    } else if (path[0] == '/') {
        rel = path + 1;
    } else {
        return path;
    }

    if (snprintf(buf, buf_size, "%s", rel) >= (int)buf_size) {
        buf[buf_size - 1] = '\0';
    }
    return buf;
}

static uint32_t skip_cstring_in_code(uint8_t *code, uint32_t pos, uint32_t code_size) {
    if (pos >= code_size || code[pos] != CONSTRING) {
        return pos;
    }
    pos++;
    while (pos < code_size && code[pos] != 0) {
        pos++;
    }
    if (pos < code_size) {
        pos++;
    }
    return pos;
}

static int looks_like_fp_cleanup_block(uint8_t *code, uint32_t code_size, uint32_t ip) {
    uint32_t pos = ip;

    if (pos + 3 >= code_size || code[pos] != LVINT) {
        return 0;
    }
    pos += 3;
    pos = skip_cstring_in_code(code, pos, code_size);
    if (pos + 3 >= code_size || code[pos] != LVINT) {
        return 0;
    }
    pos += 3;
    if (pos >= code_size || code[pos] != TK_pop) {
        return 0;
    }
    pos += 1;
    if (pos + 5 >= code_size || code[pos] != CONLONG) {
        return 0;
    }
    pos += 5;
    if (pos >= code_size || (code[pos] != TK_inc && code[pos] != TK_dec &&
                             code[pos] != TK_INC && code[pos] != TK_DEC)) {
        return 0;
    }
    pos += 1;
    if (pos + 4 >= code_size || code[pos] != TK_pop || code[pos + 1] != TK_JMP) {
        return 0;
    }
    return 1;
}

static int map_syscall_id(int func_id) {
    /* Lvm-linux 系统调用号映射到 Lc-linux 枚举值 */
    static const int syscall_map[] = {
        TK_PUTCHAR,    /* 128: putchar */
        TK_GETCHAR,    /* 129: getchar */
        TK_PRINTF,     /* 130: printf */
        TK_STRCPY,     /* 131: strcpy */
        TK_STRLEN,     /* 132: strlen */
        TK_SETSCREEN,  /* 133: setscreen */
        TK_UPDATELCD,  /* 134: updatelcd */
        TK_DELAY,      /* 135: delay */
        TK_WRITEBLOCK, /* 136: writeblock */
        0,             /* 137: scroll_to_lcd - 未定义 */
        TK_TEXTOUT,    /* 138: textout */
        TK_BLOCK,      /* 139: block */
        TK_RECTANGLE,  /* 140: rectangle */
        TK_EXIT0,      /* 141: exit0 */
        TK_CLEARSCREEN,/* 142: clearscreen */
        TK_ABS,        /* 143: abs */
        TK_RAND,       /* 144: rand */
        TK_SRAND,      /* 145: srand */
        TK_LOCATE,     /* 146: locate */
        TK_INKEY,      /* 147: inkey */
        TK_POINT,      /* 148: point */
        TK_GETPOINT,   /* 149: getpoint */
        TK_LINE,       /* 150: line */
        TK_BOX,        /* 151: box */
        TK_CIRCLE,     /* 152: circle */
        TK_ELLIPSE,    /* 153: ellipse */
        TK_BEEP,       /* 154: beep */
        TK_ISALNUM,    /* 155: isalnum */
        TK_ISALPHA,    /* 156: isalpha */
        TK_ISCNTRL,    /* 157: iscntrl */
        TK_ISDIGIT,    /* 158: isdigit */
        TK_ISGRAPH,    /* 159: isgraph */
        TK_ISLOWER,    /* 160: islower */
        TK_ISPRINT,    /* 161: isprint */
        TK_ISPUNCT,    /* 162: ispunct */
        TK_ISSPACE,    /* 163: isspace */
        TK_ISUPPER,    /* 164: isupper */
        TK_ISXDIGIT,   /* 165: isxdigit */
        TK_STRCAT,     /* 166: strcat */
        TK_STRCHR,     /* 167: strchr */
        TK_STRCMP,     /* 168: strcmp */
        TK_STRSTR,     /* 169: strstr */
        TK_TOLOWER,    /* 170: tolower */
        TK_TOUPPER,    /* 171: toupper */
        TK_MEMSET,     /* 172: memset */
        TK_MEMCPY,     /* 173: memcpy */
        TK_FOPEN,      /* 174: fopen */
        TK_FCLOSE,     /* 175: fclose */
        TK_FREAD,      /* 176: fread */
        TK_FWRITE,     /* 177: fwrite */
        TK_FSEEK,      /* 178: fseek */
        TK_FTELL,      /* 179: ftell */
        TK_FEOF,       /* 180: feof */
        TK_REWIND,     /* 181: rewind */
        TK_GETC,       /* 182: getc */
        TK_PUTC,       /* 183: putc */
        TK_SPRINTF,    /* 184: sprintf */
        TK_MAKEDIR,    /* 185: makedir */
        TK_DELETEFILE, /* 186: deletefile */
        TK_GETMS,      /* 187: getms */
        TK_CHECKKEY,   /* 188: checkkey */
        TK_MEMMOVE,    /* 189: memmove */
        TK_CRC16,      /* 190: crc16 */
        0,             /* 191: jiami - 未定义 */
        TK_CHDIR,      /* 192: chdir */
        TK_FILELIST,   /* 193: filelist */
        TK_GETTIME,    /* 194: gettime */
        TK_SETTIME,    /* 195: settime */
        TK_GETWORD,    /* 196: getword */
        TK_XDRAW,      /* 197: xdraw */
        TK_RELEASEKEY, /* 198: releasekey */
        TK_GETBLOCK,   /* 199: getblock */
        TK_SIN,        /* 200: sin */
        TK_COS,        /* 201: cos */
        TK_FILL,       /* 202: fill */
        TK_SETGRAPH,   /* 203: setgraph */
        TK_SETBG,      /* 204: setbg */
        TK_SETFG,      /* 205: setfg */
        0,             /* 206: setlist - 未定义 */
        TK_FADE,       /* 207: fade */
        0,             /* 208: exec - 未定义 */
        TK_FINDFILE,   /* 209: findfile */
        0,             /* 210: getfilenum - 未定义 */
        0,             /* 211: system - 未定义 */
        TK_MATH,       /* 212: math */
        TK_SETPALETTE, /* 213: setpalette */
        0,             /* 214: getcmdline - 未定义 */
    };

    if (func_id >= 128 && func_id < 128 + (int)(sizeof(syscall_map) / sizeof(syscall_map[0]))) {
        int mapped_id = syscall_map[func_id - 128];
        if (mapped_id != 0) {
            return mapped_id;
        }
    }

    return func_id;
}

static int syscall_returns_value(int func_id) {
    if (func_id == 137) {
        return 0;
    }

    switch (map_syscall_id(func_id)) {
        case TK_PUTCHAR:
        case TK_PRINTF:
        case TK_STRCPY:
        case TK_SETSCREEN:
        case TK_UPDATELCD:
        case TK_DELAY:
        case TK_WRITEBLOCK:
        case TK_TEXTOUT:
        case TK_BLOCK:
        case TK_RECTANGLE:
        case TK_EXIT0:
        case TK_CLEARSCREEN:
        case TK_SRAND:
        case TK_LOCATE:
        case TK_POINT:
        case TK_LINE:
        case TK_BOX:
        case TK_CIRCLE:
        case TK_ELLIPSE:
        case TK_BEEP:
        case TK_RELEASEKEY:
        case TK_XDRAW:
        case TK_FILL:
        case TK_SETPALETTE:
        case TK_MEMSET:
        case TK_MEMCPY:
        case TK_MEMMOVE:
            return 0;
        default:
            return 1;
    }
}

static inline int decode_lvalue_type(int32_t encoded, int ram_bits) {
    return (ram_bits > 16) ? ((encoded >> 24) & 0x7F) : ((encoded >> 16) & 0x7F);
}

static inline uint32_t decode_lvalue_addr(Interpreter *interp, int32_t encoded) {
    if (interp->RamBits > 16) {
        uint32_t addr = (uint32_t)encoded & 0xFFFFFF;
        if (encoded & 0x80000000) {
            addr = (addr + interp->local_bp) & 0xFFFFFF;
        }
        return addr;
    }

    uint32_t addr = (uint32_t)encoded & 0xFFFF;
    if (encoded & 0x800000) {
        addr = (addr + interp->local_bp) & 0xFFFF;
    }
    return addr;
}

static inline uint32_t decode_index_addr(Interpreter *interp, int32_t raw_index) {
    /* 与 lvm2 一致：只取低位，不进行符号扩展 */
    if (interp->RamBits > 16) {
        return (uint32_t)(raw_index & 0xFFFFFF);
    }
    return (uint32_t)(raw_index & 0xFFFF);
}

static inline int32_t stack_word_at(Interpreter *interp, uint32_t pos) {
    if (interp->RamBits > 16) {
        return eval_read32(interp, pos) & 0xFFFFFF;
    }
    return eval_read32(interp, pos) & 0xFFFF;
}

/* 从表达式栈弹出一个 16 位值 */
static inline int16_t get_val16(Interpreter *interp) {
    interp->eval_top = eval_pos(interp->eval_top - 2);
    return eval_read16(interp, interp->eval_top);
}

/* 向表达式栈压入一个 16 位值 */
static inline void put_val16(Interpreter *interp, int16_t val) {
    eval_write16(interp, interp->eval_top, val);
    interp->eval_top = eval_pos(interp->eval_top + 2);
}

/* 从表达式栈弹出一个字节 */
static inline uint8_t get_val8(Interpreter *interp) {
    interp->eval_top = eval_pos(interp->eval_top - 1);
    return interp->eval_stack[interp->eval_top];
}

/* 向表达式栈压入一个字节 */
static inline void put_val8(Interpreter *interp, uint8_t val) {
    interp->eval_stack[interp->eval_top] = val;
    interp->eval_top = eval_pos(interp->eval_top + 1);
}

/* ========== 原有的栈操作函数 (向后兼容) ========== */

/* 从栈弹出值 */
int32_t stack_pop(Interpreter *interp) {
    return get_val(interp);
}

/* 压入值到栈 */
void stack_push(Interpreter *interp, int32_t value) {
    put_val(interp, value);
}

/* 从数据段读取值 */
int32_t data_read(Interpreter *interp, int32_t addr, int32_t type) {
    if (interp->lRam && addr >= 0 && addr < (int32_t)interp->lRam_size) {
        switch (type & 0xFF) {
            case TYPE_CHAR:
                return lRamRead(interp, (uint32_t)addr);
            case TYPE_INT:
                return (int16_t)(lRamRead(interp, (uint32_t)addr) |
                                 (lRamRead(interp, (uint32_t)addr + 1) << 8));
            case TYPE_LONG:
            default:
                return lRamRead(interp, (uint32_t)addr) |
                       (lRamRead(interp, (uint32_t)addr + 1) << 8) |
                       (lRamRead(interp, (uint32_t)addr + 2) << 16) |
                       (lRamRead(interp, (uint32_t)addr + 3) << 24);
        }
    }

    /* 地址映射：全局变量地址 0x2000+ 映射到数据段偏移 0+ */
    int32_t data_offset = (addr >= 0x2000) ? (addr - 0x2000) : addr;
    
    if (data_offset < 0 || data_offset >= (int32_t)interp->data_size) {
        eprintf("错误：data_read 越界访问 addr=%d (offset=%d, size=%zu)\n", addr, data_offset, interp->data_size);
        ldb_print_backtrace(interp->func_stack, interp->line_stack, interp->func_top, interp->ip, interp->d_line);
        interp->running = 0;
        return 0;
    }
    switch (type & 0xFF) {
        case TYPE_CHAR:
            return interp->data[data_offset];
        case TYPE_INT:
            return *(int16_t*)(interp->data + data_offset);
        case TYPE_LONG:
            return *(int32_t*)(interp->data + data_offset);
        default:
            return *(int32_t*)(interp->data + data_offset);
    }
}

/* 向数据段写入值 */
void data_write(Interpreter *interp, int32_t addr, int32_t value, int32_t type) {
    if (interp->lRam && addr >= 0 && addr < (int32_t)interp->lRam_size) {
        switch (type & 0xFF) {
            case TYPE_CHAR:
                lRamWrite(interp, (uint32_t)addr, (uint8_t)value);
                break;
            case TYPE_INT:
                lRamWrite(interp, (uint32_t)addr, value & 0xFF);
                lRamWrite(interp, (uint32_t)addr + 1, (value >> 8) & 0xFF);
                break;
            case TYPE_LONG:
            default:
                lRamWrite(interp, (uint32_t)addr, value & 0xFF);
                lRamWrite(interp, (uint32_t)addr + 1, (value >> 8) & 0xFF);
                lRamWrite(interp, (uint32_t)addr + 2, (value >> 16) & 0xFF);
                lRamWrite(interp, (uint32_t)addr + 3, (value >> 24) & 0xFF);
                break;
        }
        return;
    }

    /* 地址映射：全局变量地址 0x2000+ 映射到数据段偏移 0+ */
    int32_t data_offset = (addr >= 0x2000) ? (addr - 0x2000) : addr;
    
    if (data_offset < 0 || data_offset >= (int32_t)interp->data_size) {
        eprintf("错误：data_write 越界访问 addr=%d (offset=%d, size=%zu)\n", addr, data_offset, interp->data_size);
        ldb_print_backtrace(interp->func_stack, interp->line_stack, interp->func_top, interp->ip, interp->d_line);
        interp->running = 0;
        return;
    }
    switch (type & 0xFF) {
        case TYPE_CHAR:
            interp->data[data_offset] = (uint8_t)value;
            break;
        case TYPE_INT:
            *(int16_t*)(interp->data + data_offset) = (int16_t)value;
            break;
        case TYPE_LONG:
            *(int32_t*)(interp->data + data_offset) = value;
            break;
        default:
            *(int32_t*)(interp->data + data_offset) = value;
    }
}

/* 执行系统调用 */
int32_t execute_syscall(Interpreter *interp, int32_t func_id) {
    int32_t args[10];
    int32_t result = 0;
    int i;
    
    func_id = map_syscall_id(func_id);
    
    /* 根据函数 ID 获取参数个数 */
    /* 注意：-1 表示变参函数（如 printf） */
    int param_count = 0;
    switch (func_id) {
        case TK_PUTCHAR: param_count = 1; break;
        case TK_GETCHAR: param_count = 0; break;
        case TK_PRINTF: param_count = -1; break;  /* 变参函数 */
        case TK_STRCPY: param_count = 2; break;
        case TK_STRLEN: param_count = 1; break;
        case TK_STRCAT: param_count = 2; break;
        case TK_STRCHR: param_count = 2; break;
        case TK_STRCMP: param_count = 2; break;
        case TK_STRSTR: param_count = 2; break;
        case TK_ABS: param_count = 1; break;
        case TK_RAND: param_count = 0; break;
        case TK_SRAND: param_count = 1; break;
        case TK_DELAY: param_count = 1; break;
        case TK_GETMS: param_count = 0; break;
        case TK_EXIT0: param_count = 1; break;
        case TK_MEMSET: param_count = 3; break;
        case TK_MEMCPY: param_count = 3; break;
        case TK_MEMMOVE: param_count = 3; break;
        case TK_SPRINTF: param_count = -1; break;  /* 变参函数 */
        case TK_TOLOWER: param_count = 1; break;
        case TK_TOUPPER: param_count = 1; break;
        case TK_ISALNUM:
        case TK_ISALPHA:
        case TK_ISCNTRL:
        case TK_ISDIGIT:
        case TK_ISGRAPH:
        case TK_ISLOWER:
        case TK_ISPRINT:
        case TK_ISPUNCT:
        case TK_ISSPACE:
        case TK_ISUPPER:
        case TK_ISXDIGIT:
            param_count = 1; break;
        case TK_LOCATE: param_count = 2; break;
        case TK_BEEP: param_count = 2; break;
        case TK_SIN:
        case TK_COS:
            param_count = 1; break;
        case TK_SETSCREEN: param_count = 1; break;  /* 只需要 color 参数 */
        case TK_UPDATELCD: param_count = 0; break;  /* 更新LCD显示 */
        case TK_WRITEBLOCK: param_count = 6; break; /* x, y, w, h, mode, data_addr */
        case TK_REFRESH: param_count = 0; break;    /* 刷新屏幕 */
        case TK_FILELIST: param_count = 3; break;   /* path, buffer, size */
        case TK_FINDFILE: param_count = 2; break;   /* pattern, buffer */
        case TK_TEXTOUT: param_count = 4; break;    /* x, y, str, mode */
        case TK_BOX: param_count = 6; break;        /* x1, y1, x2, y2, mode, color */
        case TK_POINT: param_count = 3; break;      /* x, y, color */
        case TK_LINE: param_count = 5; break;       /* x1, y1, x2, y2, color */
        case TK_CIRCLE: param_count = 5; break;     /* x, y, r, reserved, color */
        case TK_FILL: param_count = 5; break;       /* x1, y1, x2, y2, color */
        case TK_CLEARSCREEN: param_count = 0; break;
        case TK_CHECKKEY: param_count = 1; break;   /* mode */
        case TK_INKEY: param_count = 0; break;      /* 非阻塞读按键 */
        case TK_FOPEN: param_count = 2; break;      /* filename, mode */
        case TK_FCLOSE: param_count = 1; break;     /* fp */
        case TK_FREAD: param_count = 4; break;      /* buf, size, n, fp */
        case TK_FWRITE: param_count = 4; break;     /* buf, size, n, fp */
        case TK_FSEEK: param_count = 3; break;      /* fp, offset, origin */
        case TK_FTELL: param_count = 1; break;      /* fp */
        case TK_FEOF: param_count = 1; break;       /* fp */
        case TK_REWIND: param_count = 1; break;     /* fp */
        case TK_GETC: param_count = 1; break;       /* fp */
        case TK_PUTC: param_count = 2; break;       /* ch, fp */
        case TK_CRC16: param_count = 2; break;      /* mem, len */
        case TK_MAKEDIR: param_count = 1; break;    /* path */
        case TK_DELETEFILE: param_count = 1; break; /* filename */
        case TK_CHDIR: param_count = 1; break;      /* path */
        case TK_BLOCK: param_count = 5; break;      /* x1, y1, x2, y2, type */
        case TK_RECTANGLE: param_count = 5; break;  /* x1, y1, x2, y2, type */
        case TK_ELLIPSE: param_count = 6; break;    /* x, y, a, b, fill, type */
        case TK_GETPOINT: param_count = 2; break;   /* x, y */
        case TK_GETBLOCK: param_count = 6; break;   /* x, y, w, h, type, data */
        case TK_XDRAW: param_count = 1; break;      /* mode */
        case TK_GETTIME: param_count = 1; break;    /* buffer_addr */
        case TK_SETTIME: param_count = 1; break;    /* time_addr */
        case TK_SETGRAPH: param_count = 1; break;   /* mode */
        case TK_SETFG: param_count = 1; break;      /* color */
        case TK_SETBG: param_count = 1; break;      /* color */
        case TK_SETPALETTE: param_count = 3; break; /* start, num, pal_addr */
        case TK_FADE: param_count = 1; break;       /* bright */
        case TK_MATH: param_count = 1; break;       /* 数学函数模式 */
        case TK_GETCMDLINE: param_count = 1; break; /* addr */
        case TK_RELEASEKEY: param_count = 1; break; /* key */
        default:
            /* 未知系统调用，尝试获取参数 */
            param_count = 0;
            break;
    }
    
    /* 对于非变参函数，从栈中获取参数 */
    if (param_count > 0) {
        if (debug_mode) {
            eprintf("[SYSCALL] 获取 %d 个参数, eval_top=%d\n", param_count, interp->eval_top);
        }
        for (i = param_count - 1; i >= 0; i--) {
            args[i] = stack_pop(interp);
        }
        if (debug_mode) {
            eprintf("[SYSCALL] 参数获取后 eval_top=%d\n", interp->eval_top);
        }
    }
    
    /* 执行系统调用 */
    switch (func_id) {
        case TK_PUTCHAR:
            console_put_byte((uint8_t)args[0]);
            fflush(stdout);
            result = args[0];
            break;
        case TK_GETCHAR:
#ifdef USE_SDL
            if (gui_mode) {
                result = 0;
                while (!result && interp->running) {
                    result = gui_consume_key_event();
                    if (result) break;
                    if (force_exit_lav) {
                        interp->running = 0;
                        return 0;
                    }
                    gui_flush_if_dirty();
                    SDL_Delay(10);
                }
                return result;
            } else
#endif
            {
                result = getchar();
            }
            break;
        case TK_PRINTF:
            {
                /* Lvm-linux 兼容的参数获取方式 */
                int32_t param_count = get_val(interp);  /* 获取参数个数 */
                int extra_params = param_count - 1;      /* 除了 fmt_str 外的参数个数 */
                int32_t params[10];
                int32_t fmt_addr;
                const char *fmt;
                int param_idx = 0;
                
                /* 调试：打印 get_val 后的栈状态 */
                if (debug_mode) {
                    eprintf("[printf] get_val 后: eval_top=%u, param_count=%d\n", 
                            interp->eval_top, param_count);
                    eprintf("  eval_stack[eval_top]=0x%x\n", eval_read32(interp, interp->eval_top));
                }
                
                /* 跳过参数区域，让 eval_top 指向 fmt_str */
                /* lvm2: eval_top -= (param_count << 2) */
                interp->eval_top = eval_pos(interp->eval_top - (param_count << 2));
                
                /* 获取 fmt_str 地址 */
                fmt_addr = stack_word_at(interp, interp->eval_top);
                if (interp->RamBits <= 16 && !resolve_addr(interp, fmt_addr)) {
                    int32_t alt_fmt_addr = stack_word_at(interp, interp->eval_top + 4);
                    if (resolve_addr(interp, alt_fmt_addr)) {
                        interp->eval_top = eval_pos(interp->eval_top + 4);
                        fmt_addr = alt_fmt_addr;
                    }
                }
                
                /* 设置参数读取位置 */
                int func_x = interp->eval_top;
                
                /* 调试输出 */
                if (debug_mode) {
                    eprintf("[printf] fmt_addr=0x%x, param_count=%d, extra_params=%d, func_x=0x%x\n", 
                            fmt_addr, param_count, extra_params, func_x);
                    eprintf("  eval_top 调整后=%u\n", interp->eval_top);
                    /* 打印栈上所有元素 */
                    for (int j = 0; j < param_count + 2 && j < 8; j++) {
                        int32_t val = eval_read32(interp, interp->eval_top + j * 4);
                        eprintf("  stack[%d]=0x%x (%d)\n", j, val, val);
                    }
                }
                
                /* 预读取所有参数 */
                for (int i = 0; i < extra_params && i < 10; i++) {
                    func_x += 4;
                    params[i] = stack_word_at(interp, func_x);
                    if (debug_mode) {
                        eprintf("  params[%d]=0x%x (%d)\n", i, params[i], params[i]);
                    }
                }
                
                fmt = (const char*)resolve_addr(interp, fmt_addr);
                if (!fmt) {
                    fmt = "";
                    eprintf("[printf] 无效的格式字符串地址: 0x%x\n", fmt_addr);
                }
                
                while (*fmt) {
                    if (*fmt == '%') {
                        fmt++;
                        
                        /* 解析格式修饰符: [flags][width][.precision]type */
                        char format_buf[16];
                        int fi = 0;
                        format_buf[fi++] = '%';
                        
                        /* flags: -, +, space, #, 0 */
                        while (*fmt == '-' || *fmt == '+' || *fmt == ' ' || *fmt == '#' || *fmt == '0') {
                            format_buf[fi++] = *fmt++;
                        }
                        
                        /* width: 数字 */
                        while (*fmt >= '0' && *fmt <= '9') {
                            format_buf[fi++] = *fmt++;
                        }
                        
                        /* precision: .数字 */
                        if (*fmt == '.') {
                            format_buf[fi++] = *fmt++;
                            while (*fmt >= '0' && *fmt <= '9') {
                                format_buf[fi++] = *fmt++;
                            }
                        }
                        
                        /* type */
                        format_buf[fi] = '\0';
                        
                        switch (*fmt) {
                            case 'd':
                            case 'i':
                                if (param_idx < extra_params) {
                                    char out[64];
                                    char f[20];
                                    sprintf(f, "%sd", format_buf);
                                    snprintf(out, sizeof(out), f, params[param_idx++]);
                                    console_put_text(out);
                                }
                                fmt++;
                                break;
                            case 'x':
                                if (param_idx < extra_params) {
                                    char out[64];
                                    char f[20];
                                    sprintf(f, "%sx", format_buf);
                                    snprintf(out, sizeof(out), f, params[param_idx++]);
                                    console_put_text(out);
                                }
                                fmt++;
                                break;
                            case 'X':
                                if (param_idx < extra_params) {
                                    char out[64];
                                    char f[20];
                                    sprintf(f, "%sX", format_buf);
                                    snprintf(out, sizeof(out), f, params[param_idx++]);
                                    console_put_text(out);
                                }
                                fmt++;
                                break;
                            case 'o':
                                if (param_idx < extra_params) {
                                    char out[64];
                                    char f[20];
                                    sprintf(f, "%so", format_buf);
                                    snprintf(out, sizeof(out), f, params[param_idx++]);
                                    console_put_text(out);
                                }
                                fmt++;
                                break;
                            case 'u':
                                if (param_idx < extra_params) {
                                    char out[64];
                                    char f[20];
                                    sprintf(f, "%su", format_buf);
                                    snprintf(out, sizeof(out), f, params[param_idx++]);
                                    console_put_text(out);
                                }
                                fmt++;
                                break;
                            case 'c':
                                if (param_idx < extra_params) {
                                    console_put_byte((uint8_t)params[param_idx++]);
                                }
                                fmt++;
                                break;
                            case 's':
                                if (param_idx < extra_params) {
                                    int32_t str_addr = params[param_idx++];
                                    const char *str = (const char*)resolve_addr(interp, str_addr);
                                    if (debug_mode) {
                                        eprintf("[printf %%s] str_addr=0x%x, str=%p, lRam=%p, lRam_size=%zu\n", 
                                                str_addr, str, (void*)interp->lRam, interp->lRam_size);
                                        if (str) {
                                            eprintf("  str[0]=0x%02x, str[1]=0x%02x, str[2]=0x%02x\n", 
                                                    (unsigned char)str[0], (unsigned char)str[1], (unsigned char)str[2]);
                                        }
                                    }
                                    if (str) {
                                        console_put_text(str);
                                    }
                                }
                                fmt++;
                                break;
                            case '%':
                                console_put_byte('%');
                                fmt++;
                                break;
                            case '.':
                                /* 处理精度修饰符如 %.1f */
                                {
                                    fmt++; /* 跳过 '.' */
                                    int precision = 0;
                                    while (*fmt >= '0' && *fmt <= '9') {
                                        precision = precision * 10 + (*fmt - '0');
                                        fmt++;
                                    }
                                    if (*fmt == 'f') {
                                        if (param_idx < extra_params) {
                                            char out[64];
                                            float fval;
                                            int32_t ival = params[param_idx++];
                                            memcpy(&fval, &ival, sizeof(float));
                                            snprintf(out, sizeof(out), "%.*f", precision, fval);
                                            console_put_text(out);
                                        }
                                        fmt++;
                                    }
                                }
                                break;
                            case 'f':
                                if (param_idx < extra_params) {
                                    char out[64];
                                    /* 将整数位模式转换为浮点数 */
                                    float fval;
                                    int32_t ival = params[param_idx++];
                                    memcpy(&fval, &ival, sizeof(float));
                                    snprintf(out, sizeof(out), "%f", fval);
                                    console_put_text(out);
                                }
                                fmt++;
                                break;
                            case 'l':
                                fmt++;
                                if (*fmt == 'd') {
                                    if (param_idx < extra_params) {
                                        char out[64];
                                        snprintf(out, sizeof(out), "%ld", (long)params[param_idx++]);
                                        console_put_text(out);
                                    }
                                    fmt++;
                                } else if (*fmt == 'x') {
                                    if (param_idx < extra_params) {
                                        char out[64];
                                        snprintf(out, sizeof(out), "%lx", (long)params[param_idx++]);
                                        console_put_text(out);
                                    }
                                    fmt++;
                                } else {
                                    console_put_byte('l');
                                }
                                break;
                            default:
                                console_put_byte('%');
                                break;
                        }
                    } else {
                        console_put_byte((uint8_t)*fmt);
                        fmt++;
                    }
                }
                flush_console_gbk();
                fflush(stdout);
                result = 0;
                if (debug_mode) {
                    eprintf("[printf] 调用后栈状态: SP=%d\n", interp->sp);
                }
            }
            break;
        case TK_ABS:
            result = args[0] < 0 ? -args[0] : args[0];
            break;
        case TK_RAND:
            result = rand() & 0x7FFF;
            break;
        case TK_SRAND:
            srand(args[0]);
            result = 0;
            break;
        case TK_DELAY:
#ifdef USE_SDL
            /* SDL模式：使用 SDL_Delay 并刷新窗口 */
            if (gui_mode && gui_vdc) {
                Uint32 start_time = SDL_GetTicks();
                Uint32 delay_ms = args[0];
                int quit_requested = 0;
                while (SDL_GetTicks() - start_time < delay_ms && !quit_requested) {
                    gui_flush_if_dirty();
                    /* 处理 SDL 事件 */
                    SDL_Event event;
                    while (SDL_PollEvent(&event)) {
                        if (event.type == SDL_QUIT) {
                            interp->running = 0;
                            quit_requested = 1;
                            break;
                        }
                    }
                    SDL_Delay(16); /* 约 60 FPS */
                }
                if (quit_requested) {
                    result = 0;
                    break;
                }
            } else
#endif
            {
                /* 非GUI模式：使用 usleep */
                usleep(args[0] * 1000);
            }
            result = 0;
            break;
        case TK_GETMS:
            result = (int)(clock() * 1000 / CLOCKS_PER_SEC);
            break;
        case TK_EXIT0:
            interp->exit_code = args[0];
            interp->running = 0;
            result = 0;
            break;
        case TK_MEMSET:
            /* memset(dest, value, count) */
            {
                uint8_t *dest_ptr = resolve_addr(interp, args[0]);
                int val = args[1] & 0xFF;
                int count = args[2];
                
                if (dest_ptr) {
                    memset(dest_ptr, val, count);
                }
                result = args[0];
            }
            break;
        case TK_MEMCPY:
            /* memcpy(dest, src, count) */
            {
                uint8_t *dest_ptr = resolve_addr(interp, args[0]);
                uint8_t *src_ptr = resolve_addr(interp, args[1]);
                int count = args[2];
                
                if (dest_ptr && src_ptr) {
                    memcpy(dest_ptr, src_ptr, count);
                }
                result = args[0];
            }
            break;
        case TK_MEMMOVE:
            /* memmove(dest, src, count) */
            {
                uint8_t *dest_ptr = resolve_addr(interp, args[0]);
                uint8_t *src_ptr = resolve_addr(interp, args[1]);
                int count = args[2];
                
                if (dest_ptr && src_ptr) {
                    memmove(dest_ptr, src_ptr, count);
                }
                result = args[0];
            }
            break;
        case TK_STRCPY:
            /* strcpy(dest, src) */
            {
                char *dest_str = (char*)resolve_addr(interp, args[0]);
                const char *src_str = (const char*)resolve_addr(interp, args[1]);
                
                if (dest_str && src_str) {
                    strcpy(dest_str, src_str);
                    result = args[0];
                } else {
                    result = 0;
                }
            }
            break;
        case TK_STRLEN:
            /* strlen(s) - 返回字符串长度 */
            {
                int32_t str_addr = args[0];
                const char *str;
                
                /* 判断地址来源：
                 * 0x0000-0x1FFF: 局部变量区域
                 * 0x2000-0xFFFF: 全局变量区域（数据段）
                 * 其他: 代码段地址（字符串常量）
                 */
                if (str_addr >= 0x2000 && str_addr < 0x2000 + (int32_t)interp->data_size) {
                    /* 全局变量区域（数据段）- 需要减去基址 */
                    str = (const char*)(interp->data + str_addr - 0x2000);
                } else if (str_addr >= 0x10 && str_addr < (int32_t)interp->code_size) {
                    /* 代码段地址（字符串常量） */
                    str = (const char*)(interp->code + str_addr);
                } else if (str_addr < (int)interp->local_vars_size) {
                    /* 局部变量区域 */
                    str = (const char*)(interp->local_vars + str_addr);
                } else {
                    str = "";
                }
                
                result = strlen(str);
            }
            break;
        case TK_STRCAT:
            /* strcat(dest, src) */
            {
                int32_t dest = args[0];
                int32_t src = args[1];
                char *dest_str = (char*)resolve_addr(interp, dest);
                const char *src_str = (const char*)resolve_addr(interp, src);
                
                if (dest_str && src_str) {
                    strcat(dest_str, src_str);
                    result = dest;
                } else {
                    result = 0;
                }
            }
            break;
        case TK_STRCHR:
            /* strchr(s, c) */
            {
                int32_t str_addr = args[0];
                int ch = args[1] & 0xFF;
                const char *str = (const char*)resolve_addr(interp, str_addr);
                char *found;
                
                if (str) {
                    found = strchr(str, ch);
                    result = found ? (found - str) + str_addr : 0;
                } else {
                    result = 0;
                }
            }
            break;
        case TK_STRCMP:
            /* strcmp(s1, s2) */
            {
                const char *s1 = (const char*)resolve_addr(interp, args[0]);
                const char *s2 = (const char*)resolve_addr(interp, args[1]);
                
                if (s1 && s2) {
                    result = strcmp(s1, s2);
                } else {
                    result = 0;
                }
            }
            break;
        case TK_STRSTR:
            /* strstr(haystack, needle) */
            {
                const char *haystack = (const char*)resolve_addr(interp, args[0]);
                const char *needle = (const char*)resolve_addr(interp, args[1]);
                char *found;
                
                if (haystack && needle) {
                    found = strstr(haystack, needle);
                    result = found ? (found - haystack) + args[0] : 0;
                } else {
                    result = 0;
                }
            }
            break;
        case TK_TOLOWER:
            result = tolower(args[0] & 0xFF);
            break;
        case TK_TOUPPER:
            result = toupper(args[0] & 0xFF);
            break;
        case TK_ISALNUM:
            result = isalnum(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISALPHA:
            result = isalpha(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISCNTRL:
            result = iscntrl(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISDIGIT:
            result = isdigit(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISGRAPH:
            result = isgraph(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISLOWER:
            result = islower(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISPRINT:
            result = isprint(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISPUNCT:
            result = ispunct(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISSPACE:
            result = isspace(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISUPPER:
            result = isupper(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_ISXDIGIT:
            result = isxdigit(args[0] & 0xFF) ? -1 : 0;
            break;
        case TK_LOCATE:
            /* locate(x, y) - 设置光标位置，简化实现 */
            result = 0;
            break;
        case TK_BEEP:
            /* beep(freq, duration) - 简化实现 */
            result = 0;
            break;
        case TK_SIN:
            /* sin(x) - 返回 sin(deg) * 1024 */
            result = (int32_t)(sin(args[0] * 3.14159265 / 180.0) * 1024);
            break;
        case TK_COS:
            /* cos(x) - 返回 cos(deg) * 1024 */
            result = (int32_t)(cos(args[0] * 3.14159265 / 180.0) * 1024);
            break;
        case TK_RELEASEKEY:
            /* ReleaseKey(key) - 释放按键 */
#ifdef USE_SDL
            if (gui_mode) {
                gui_release_key_state(args[0]);
            }
#endif
            result = 0;
            break;
        case TK_FILELIST:
            /* FileList(path, buffer, size) - 简化实现 */
            result = 0;  /* 返回文件数量 */
            break;
        case TK_FINDFILE:
            /* FindFile(pattern, buffer) - 简化实现 */
            result = 0;  /* 返回是否找到 */
            break;
        case TK_SPRINTF:
            /* sprintf - 变参函数 */
            {
                int32_t param_count = stack_pop(interp);
                int extra_params = param_count - 2;
                int32_t params[10];
                int32_t dest_addr, fmt_addr;
                const char *fmt;
                char *dest_str;
                int param_idx = 0;
                char outbuf[1024];
                int outpos = 0;

                interp->eval_top = eval_pos(interp->eval_top - (param_count << 2));
                dest_addr = stack_word_at(interp, interp->eval_top);
                fmt_addr = stack_word_at(interp, interp->eval_top + 4);
                if (interp->RamBits <= 16 && !resolve_addr(interp, fmt_addr)) {
                    int32_t alt_dest_addr = stack_word_at(interp, interp->eval_top + 4);
                    int32_t alt_fmt_addr = stack_word_at(interp, interp->eval_top + 8);
                    if (resolve_addr(interp, alt_fmt_addr)) {
                        interp->eval_top = eval_pos(interp->eval_top + 4);
                        dest_addr = alt_dest_addr;
                        fmt_addr = alt_fmt_addr;
                    }
                }
                for (int i = 0; i < extra_params && i < 10; i++) {
                    params[i] = stack_word_at(interp, interp->eval_top + 8 + i * 4);
                }

                fmt = (const char*)resolve_addr(interp, fmt_addr);
                dest_str = (char*)resolve_addr(interp, dest_addr);
                if (!fmt || !dest_str) {
                    result = 0;
                    break;
                }
                
                while (*fmt && outpos < (int)sizeof(outbuf) - 1) {
                    if (*fmt == '%') {
                        fmt++;
                        switch (*fmt) {
                            case 'd':
                                if (param_idx < extra_params) {
                                    outpos += sprintf(outbuf + outpos, "%d", params[param_idx++]);
                                }
                                fmt++;
                                break;
                            case 'x':
                                if (param_idx < extra_params) {
                                    outpos += sprintf(outbuf + outpos, "%x", params[param_idx++]);
                                }
                                fmt++;
                                break;
                            case 'X':
                                if (param_idx < extra_params) {
                                    outpos += sprintf(outbuf + outpos, "%X", params[param_idx++]);
                                }
                                fmt++;
                                break;
                            case 'c':
                                if (param_idx < extra_params) {
                                    outbuf[outpos++] = (char)params[param_idx++];
                                }
                                fmt++;
                                break;
                            case 's':
                                if (param_idx < extra_params) {
                                    int32_t str_addr = params[param_idx++];
                                    const char *str = (const char*)resolve_addr(interp, str_addr);
                                    if (str) {
                                        while (*str && outpos < (int)sizeof(outbuf) - 1) {
                                            outbuf[outpos++] = *str++;
                                        }
                                    }
                                }
                                fmt++;
                                break;
                            case '%':
                                outbuf[outpos++] = '%';
                                fmt++;
                                break;
                            default:
                                outbuf[outpos++] = '%';
                                break;
                        }
                    } else {
                        outbuf[outpos++] = *fmt++;
                    }
                }
                outbuf[outpos] = '\0';
                strcpy(dest_str, outbuf);
                result = outpos;
            }
            break;
        case TK_TEXTOUT:
            /* TextOut(x, y, str, mode) - 在指定位置输出文本 */
            {
                int32_t x = args[0], y = args[1];
                int32_t str_addr = args[2];
                int32_t mode = args[3];  /* mode: 颜色/样式 */
                const char *str = (const char*)resolve_addr(interp, str_addr);
                if (!str) str = "";
#ifdef USE_SDL
                if (gui_mode) {
                    if (verbose_mode) {
                        eprintf("[TextOut] 坐标(%d,%d), 文本=\"%s\", mode=0x%02X\n",
                                x, y, str, mode);
                    }
                    gui_draw_text_mode(x, y, str, mode);
                    gui_mark_dirty();
                } else
#endif
                {
                    /* 终端模式：忽略坐标，直接输出 */
                    printf("%s", str);
                    fflush(stdout);
                }
                result = 0;
            }
            break;
        case TK_BOX:
            /* Box(x1, y1, x2, y2, mode, color) - 画矩形 */
#ifdef USE_SDL
            if (gui_mode) {
                gui_draw_box(args[0], args[1], args[2], args[3], args[4], args[5]);
                gui_mark_dirty();
            }
#endif
            result = 0;
            break;
        case TK_LINE:
            /* Line(x1, y1, x2, y2, color) - 画线 */
#ifdef USE_SDL
            if (gui_mode) {
                if (verbose_mode) {
                    eprintf( "[Line] (%d,%d)->(%d,%d), color=%d\n",
                            args[0], args[1], args[2], args[3], args[4]);
                }
                gui_draw_line(args[0], args[1], args[2], args[3], args[4]);
                gui_mark_dirty();
            }
#endif
            result = 0;
            break;
        case TK_POINT:
            /* Point(x, y, color) - 画点 */
#ifdef USE_SDL
            if (gui_mode) {
                if (verbose_mode) {
                    eprintf( "[Point] (%d,%d), color=%d\n",
                            args[0], args[1], args[2]);
                }
                gui_draw_point(args[0], args[1], args[2]);
                gui_mark_dirty();
            }
#endif
            result = 0;
            break;
        case TK_CIRCLE:
            /* Circle(x, y, r, reserved, color) - 画圆 */
#ifdef USE_SDL
            if (gui_mode) {
                if (verbose_mode) {
                    eprintf("[Circle] 中心(%d,%d), 半径=%d, fill=%d, color=%d\n",
                            args[0], args[1], args[2], args[3], args[4]);
                }
                gui_draw_circle(args[0], args[1], args[2], args[3], args[4]);
                gui_mark_dirty();
            }
#endif
            result = 0;
            break;
        case TK_FILL:
            /* Fill(x1, y1, x2, y2, color) - 填充区域 */
#ifdef USE_SDL
            if (gui_mode) {
                if (verbose_mode) {
                    eprintf("[Fill] 区域(%d,%d)-(%d,%d), color=%d\n",
                            args[0], args[1], args[2], args[3], args[4]);
                }
                gui_draw_fill(args[0], args[1], args[2], args[3], args[4]);
                gui_mark_dirty();
            }
#endif
            result = 0;
            break;
        case TK_CLEARSCREEN:
            /* ClearScreen() - 清屏 */
#ifdef USE_SDL
            if (gui_mode) {
                if (verbose_mode) {
                    eprintf("[ClearScreen] 清除屏幕\n");
                }
                gui_clear_screen();
                gui_mark_dirty();
            } else
#endif
            {
                printf("\033[2J\033[H");  /* ANSI 清屏 */
                fflush(stdout);
            }
            result = 0;
            break;
        case TK_CHECKKEY:
            /* CheckKey(mode) - 检测按键 */
#ifdef USE_SDL
            if (gui_mode) {
                result = gui_check_key_state(args[0]);
                if (force_exit_lav) {
                    interp->running = 0;
                }
            } else
#endif
            {
                result = 0;  /* 终端模式返回0 */
            }
            break;
        case TK_SETSCREEN:
            /* SetScreen(color) - 只需要一个参数 */
#ifdef USE_SDL
            if (gui_mode && !gui_initialized) {
                gui_init(LCD_WIDTH, LCD_HEIGHT);  /* 使用默认屏幕大小 */
            }
#endif
            result = 0;
            break;
        case TK_WRITEBLOCK:
            /* WriteBlock(x, y, width, height, type, data_addr) - 写图块
             * Lvm-linux 参数顺序: data, type, height, width, y, x (从栈顶往下)
             * LavaX 调用: WriteBlock(x, y, w, h, type, data)
             * 栈顺序(从底到顶): x, y, w, h, type, data
             * 弹出顺序: data, type, h, w, y, x
             * 所以: args[0]=x, args[1]=y, args[2]=w, args[3]=h, args[4]=type, args[5]=data
             * type: bit6=1直接画屏幕, bit3=1取反, bit2-0: 1=copy 2=not 3=or 4=and 5=xor 6=透明
             */
#ifdef USE_SDL
            if (gui_mode) {
                int bx = args[0], by = args[1];
                int bw = args[2], bh = args[3];
                int btype = args[4];
                int32_t data_addr = args[5];
                uint8_t *data_ptr = resolve_addr(interp, data_addr);

                if (data_ptr && bw > 0 && bh > 0) {
                    gui_draw_writeblock_pixels(bx, by, bw, bh, data_ptr,
                                               gui_graph_mode, btype & 0x0f,
                                               (btype & 0x20) ? 1 : 0);
                    gui_mark_dirty();
                    if (btype & 0x40) gui_refresh();
                }
                result = 0;
                break;
            }
#endif
            result = 0;
            break;
        case TK_REFRESH:
            /* Refresh() - 刷新屏幕显示 */
#ifdef USE_SDL
            if (gui_mode) {
                if (verbose_mode) {
                    eprintf( "[Refresh] 刷新屏幕显示\n");
                }
                gui_refresh();
            }
#endif
            result = 0;
            break;
        case TK_UPDATELCD:
            /* UpdateLCD() - 更新LCD显示（同Refresh） */
#ifdef USE_SDL
            if (gui_mode) {
                gui_refresh();
            }
#endif
            result = 0;
            break;
        case TK_INKEY: {
            /* Inkey() - 非阻塞读取按键 */
            result = 0;
#ifdef USE_SDL
            if (gui_mode) {
                result = gui_consume_key_event();
                if (force_exit_lav) {
                    interp->running = 0;
                    result = 0;
                }
                break;
            }
#endif
            fd_set readfds;
            struct timeval tv;
            FD_ZERO(&readfds);
            FD_SET(STDIN_FILENO, &readfds);
            tv.tv_sec = 0;
            tv.tv_usec = 0;
            if (select(1, &readfds, NULL, NULL, &tv) > 0) {
                result = getchar();
            }
            break;
        }
        case TK_FOPEN:
            /* fopen(filename, mode) - 返回文件句柄 */
            {
                const char *filename = (const char*)resolve_addr(interp, args[0]);
                const char *mode = (const char*)resolve_addr(interp, args[1]);
                char pathbuf[1024];
                
                if (filename && mode) {
                    const char *host_path = map_vm_path(filename, pathbuf, sizeof(pathbuf));
                    FILE *fp = fopen(host_path, mode);
                    if (fp) {
                        /* 查找空闲文件句柄槽 */
                        int slot;
                        for (slot = 0; slot < MAX_FILES; slot++) {
                            if (file_handles[slot] == NULL) break;
                        }
                        if (slot < MAX_FILES) {
                            file_handles[slot] = fp;
                            result = 0x80 + slot;
                        } else {
                            fclose(fp);
                            result = 0;
                        }
                    } else {
                        result = 0;
                    }
                } else {
                    result = 0;
                }
            }
            break;
        case TK_FCLOSE:
            /* fclose(fp) */
            {
                int slot = decode_file_handle(args[0]);
                if (slot >= 0 && file_handles[slot]) {
                    fclose(file_handles[slot]);
                    file_handles[slot] = NULL;
                    result = -1;
                } else {
                    result = 0;
                }
            }
            break;
        case TK_FREAD:
            /* fread(buf, size, n, fp) - 返回读取字节数 */
            {
                char *buf = (char*)resolve_addr(interp, args[0]);
                /* int size = args[1]; */  /* 忽略size，使用n */
                int n = args[2];
                int slot = decode_file_handle(args[3]);
                
                if (buf && slot >= 0 && file_handles[slot]) {
                    result = fread(buf, 1, n, file_handles[slot]);
                } else {
                    result = 0;
                }
            }
            break;
        case TK_FWRITE:
            /* fwrite(buf, size, n, fp) */
            {
                const char *buf = (const char*)resolve_addr(interp, args[0]);
                /* int size = args[1]; */  /* 忽略size，使用n */
                int n = args[2];
                int slot = decode_file_handle(args[3]);
                
                if (buf && slot >= 0 && file_handles[slot]) {
                    result = fwrite(buf, 1, n, file_handles[slot]);
                } else {
                    result = 0;
                }
            }
            break;
        case TK_FSEEK:
            /* fseek(fp, offset, origin) */
            {
                int slot = decode_file_handle(args[0]);
                long offset = args[1];
                int origin = args[2];
                
                if (slot >= 0 && file_handles[slot]) {
                    result = fseek(file_handles[slot], offset, origin);
                    if (result == 0) {
                        result = ftell(file_handles[slot]);
                    } else {
                        result = -1;
                    }
                } else {
                    result = -1;
                }
            }
            break;
        case TK_FTELL:
            /* ftell(fp) */
            {
                int slot = decode_file_handle(args[0]);
                if (slot >= 0 && file_handles[slot]) {
                    result = ftell(file_handles[slot]);
                } else {
                    result = -1;
                }
            }
            break;
        case TK_FEOF:
            /* feof(fp) */
            {
                int slot = decode_file_handle(args[0]);
                if (slot >= 0 && file_handles[slot]) {
                    result = feof(file_handles[slot]) ? -1 : 0;
                } else {
                    result = 0;
                }
            }
            break;
        case TK_REWIND:
            /* rewind(fp) */
            {
                int slot = decode_file_handle(args[0]);
                if (slot >= 0 && file_handles[slot]) {
                    rewind(file_handles[slot]);
                }
                result = 0;
            }
            break;
        case TK_GETC:
            /* getc(fp) */
            {
                int slot = decode_file_handle(args[0]);
                if (slot >= 0 && file_handles[slot]) {
                    result = getc(file_handles[slot]);
                } else {
                    result = -1;
                }
            }
            break;
        case TK_PUTC:
            /* putc(ch, fp) */
            {
                int ch = args[0];
                int slot = decode_file_handle(args[1]);
                if (slot >= 0 && file_handles[slot]) {
                    result = putc(ch, file_handles[slot]);
                } else {
                    result = -1;
                }
            }
            break;
        case TK_CRC16:
            /* Crc16(mem, len) */
            {
                uint8_t *data = resolve_addr(interp, args[0]);
                int len = args[1];
                
                if (data) {
                    /* CRC16-CCITT 计算 */
                    uint16_t crc = 0x0000;
                    for (int i = 0; i < len; i++) {
                        crc ^= data[i] << 8;
                        for (int j = 0; j < 8; j++) {
                            if (crc & 0x8000) crc = (crc << 1) ^ 0x1021;
                            else crc <<= 1;
                        }
                    }
                    result = crc;
                } else {
                    result = 0;
                }
            }
            break;
        case TK_MAKEDIR:
            /* MakeDir(path) */
            {
                const char *path = (const char*)resolve_addr(interp, args[0]);
                char pathbuf[1024];
                if (path) {
                    const char *host_path = map_vm_path(path, pathbuf, sizeof(pathbuf));
                    #ifdef _WIN32
                        result = mkdir(host_path) == 0 ? -1 : 0;
                    #else
                        result = mkdir(host_path, 0755) == 0 ? -1 : 0;
                    #endif
                } else {
                    result = 0;
                }
            }
            break;
        case TK_DELETEFILE:
            /* DeleteFile(filename) */
            {
                const char *path = (const char*)resolve_addr(interp, args[0]);
                char pathbuf[1024];
                if (path) {
                    const char *host_path = map_vm_path(path, pathbuf, sizeof(pathbuf));
                    result = remove(host_path) == 0 ? -1 : 0;
                } else {
                    result = 0;
                }
            }
            break;
        case TK_CHDIR:
            /* ChDir(path) */
            {
                const char *path = (const char*)resolve_addr(interp, args[0]);
                char pathbuf[1024];
                if (path) {
                    const char *host_path = map_vm_path(path, pathbuf, sizeof(pathbuf));
                    result = chdir(host_path) == 0 ? -1 : 0;
                } else {
                    result = 0;
                }
            }
            break;
        case TK_BLOCK:
            /* Block(x1, y1, x2, y2, type) - 实心矩形 */
#ifdef USE_SDL
            if (gui_mode) {
                int x1 = args[0], y1 = args[1], x2 = args[2], y2 = args[3];
                int type = args[4];
                if (x1 > x2) { int t = x1; x1 = x2; x2 = t; }
                if (y1 > y2) { int t = y1; y1 = y2; y2 = t; }

                if (verbose_mode) {
                    eprintf( "[Block] 实心矩形: (%d,%d)-(%d,%d), type=%d, 大小=%dx%d\n",
                            x1, y1, x2, y2, type, x2-x1+1, y2-y1+1);
                }

                for (int y = y1; y <= y2; y++) {
                    for (int x = x1; x <= x2; x++) {
                        gui_set_pixel(x, y, type);
                    }
                }
                gui_mark_dirty();
            }
#endif
            result = 0;
            break;
        case TK_RECTANGLE:
            /* Rectangle(x1, y1, x2, y2, type) - 空心矩形 */
#ifdef USE_SDL
            if (gui_mode) {
                int x1 = args[0], y1 = args[1], x2 = args[2], y2 = args[3];
                int type = args[4];
                if (x1 > x2) { int t = x1; x1 = x2; x2 = t; }
                if (y1 > y2) { int t = y1; y1 = y2; y2 = t; }

                if (verbose_mode) {
                    eprintf( "[Rectangle] 空心矩形: (%d,%d)-(%d,%d), type=%d\n",
                            x1, y1, x2, y2, type);
                }

                /* 画四条边 */
                for (int x = x1; x <= x2; x++) {
                    gui_set_pixel(x, y1, type);
                    gui_set_pixel(x, y2, type);
                }
                for (int y = y1; y <= y2; y++) {
                    gui_set_pixel(x1, y, type);
                    gui_set_pixel(x2, y, type);
                }
                gui_mark_dirty();
            }
#endif
            result = 0;
            break;
        case TK_ELLIPSE:
            /* Ellipse(x, y, a, b, fill, type) - 椭圆 */
#ifdef USE_SDL
            if (gui_mode && gui_vdc) {
                gui_draw_ellipse(args[0], args[1], args[2], args[3], args[4], args[5]);
                gui_mark_dirty();
            }
#endif
            result = 0;
            break;
        case TK_GETPOINT:
            /* GetPoint(x, y) - 获取点的颜色 */
#ifdef USE_SDL
            if (gui_mode && gui_vdc) {
                int x = args[0], y = args[1];
                result = gui_get_pixel_index(x, y);
            } else
#endif
            {
                result = 0;
            }
            break;
        case TK_GETBLOCK:
            /* GetBlock(x, y, w, h, type, data) - 获取图形块 */
#ifdef USE_SDL
            if (gui_mode && gui_vdc) {
                int x = args[0], y = args[1];
                int w = args[2], h = args[3];
                int row_stride;
                int dx, dy;
                int32_t data_addr = args[5];
                uint8_t *data = resolve_addr(interp, data_addr);

                if (gui_graph_mode == GRAPH_MODE_1BIT) row_stride = (w + 7) >> 3;
                else if (gui_graph_mode == GRAPH_MODE_4BIT) row_stride = (w + 1) >> 1;
                else row_stride = w;

                if (data && w > 0 && h > 0) {
                    memset(data, 0, (size_t)row_stride * h);
                    for (dy = 0; dy < h; dy++) {
                        for (dx = 0; dx < w; dx++) {
                            int idx = gui_get_pixel_index(x + dx, y + dy);
                            if (gui_graph_mode == GRAPH_MODE_1BIT) {
                                if (idx & 1) data[dy * row_stride + (dx >> 3)] |= 1 << (7 - (dx & 7));
                            } else if (gui_graph_mode == GRAPH_MODE_4BIT) {
                                uint8_t *cell = &data[dy * row_stride + (dx >> 1)];
                                if (dx & 1) *cell |= (uint8_t)(idx & 0x0f);
                                else *cell |= (uint8_t)((idx & 0x0f) << 4);
                            } else {
                                data[dy * row_stride + dx] = (uint8_t)idx;
                            }
                        }
                    }
                    result = (int)((size_t)row_stride * h);
                } else {
                    result = 0;
                }
            } else
#endif
            {
                result = 0;
            }
            break;
        case TK_XDRAW:
            /* XDraw(mode) - 全屏特效
             * mode=0: 左移
             * mode=1: 右移
             * mode=2: 上移
             * mode=3: 下移
             * mode=4: 左右反转
             * mode=5: 上下反转
             * mode=6: 屏幕保存到缓冲区
             */
#ifdef USE_SDL
            if (gui_mode && gui_vdc) {
                int mode = args[0];
                int x, y;
                uint32_t temp;
                
                switch (mode) {
                    case 0:  /* 左移 */
                        for (y = 0; y < gui_height; y++) {
                            for (x = 0; x < gui_width - 1; x++) {
                                gui_vdc->mem[y * gui_width + x] = gui_vdc->mem[y * gui_width + x + 1];
                            }
                            gui_vdc->mem[y * gui_width + gui_width - 1] = gui_vdc->bgcolor;
                        }
                        break;
                    case 1:  /* 右移 */
                        for (y = 0; y < gui_height; y++) {
                            for (x = gui_width - 1; x > 0; x--) {
                                gui_vdc->mem[y * gui_width + x] = gui_vdc->mem[y * gui_width + x - 1];
                            }
                            gui_vdc->mem[y * gui_width] = gui_vdc->bgcolor;
                        }
                        break;
                    case 2:  /* 上移 */
                        for (y = 0; y < gui_height - 1; y++) {
                            for (x = 0; x < gui_width; x++) {
                                gui_vdc->mem[y * gui_width + x] = gui_vdc->mem[(y + 1) * gui_width + x];
                            }
                        }
                        for (x = 0; x < gui_width; x++) {
                            gui_vdc->mem[(gui_height - 1) * gui_width + x] = gui_vdc->bgcolor;
                        }
                        break;
                    case 3:  /* 下移 */
                        for (y = gui_height - 1; y > 0; y--) {
                            for (x = 0; x < gui_width; x++) {
                                gui_vdc->mem[y * gui_width + x] = gui_vdc->mem[(y - 1) * gui_width + x];
                            }
                        }
                        for (x = 0; x < gui_width; x++) {
                            gui_vdc->mem[x] = gui_vdc->bgcolor;
                        }
                        break;
                    case 4:  /* 左右反转 */
                        for (y = 0; y < gui_height; y++) {
                            for (x = 0; x < gui_width / 2; x++) {
                                temp = gui_vdc->mem[y * gui_width + x];
                                gui_vdc->mem[y * gui_width + x] = gui_vdc->mem[y * gui_width + gui_width - 1 - x];
                                gui_vdc->mem[y * gui_width + gui_width - 1 - x] = temp;
                            }
                        }
                        break;
                    case 5:  /* 上下反转 */
                        for (y = 0; y < gui_height / 2; y++) {
                            for (x = 0; x < gui_width; x++) {
                                temp = gui_vdc->mem[y * gui_width + x];
                                gui_vdc->mem[y * gui_width + x] = gui_vdc->mem[(gui_height - 1 - y) * gui_width + x];
                                gui_vdc->mem[(gui_height - 1 - y) * gui_width + x] = temp;
                            }
                        }
                        break;
                    case 6:  /* 屏幕保存 (已在 VDC 中) */
                        if (gui_saved_mem) {
                            memcpy(gui_saved_mem, gui_vdc->mem,
                                   (size_t)gui_width * gui_height * sizeof(uint32_t));
                        }
                    default:
                        break;
                }
                gui_mark_dirty();
                result = mode;
            } else
#endif
            {
                result = 0;
            }
            break;
        case TK_GETTIME:
            /* GetTime(buffer) - 获取当前时间
             * 返回格式: buffer[0]=时, buffer[1]=分, buffer[2]=秒
             */
            {
                uint8_t *buf = resolve_addr(interp, args[0]);
                if (buf) {
                    time_t now = time(NULL);
                    struct tm *t = localtime(&now);
                    buf[0] = t->tm_hour;
                    buf[1] = t->tm_min;
                    buf[2] = t->tm_sec;
                    result = 0;
                } else {
                    result = -1;
                }
            }
            break;
        case TK_SETTIME:
            /* SetTime(time_addr) - 设置系统时间 (通常无权限，忽略) */
            result = -1;  /* 不支持设置时间 */
            break;
        case TK_SETGRAPH:
            /* SetGraphMode(mode) - 设置图形模式
             * mode=1: 2色模式
             * mode=4: 16色模式
             * mode=8: 256色模式
             * mode=0: 获取当前模式
             */
#ifdef USE_SDL
            if (gui_mode && gui_vdc) {
                int mode = args[0];
                int old_mode = gui_graph_mode;

                if (mode == 0) {
                    result = old_mode;
                } else if (mode == 1 || mode == 4 || mode == 8) {
                    if (mode != gui_graph_mode) {
                        gui_apply_graph_mode_defaults(mode);
                        gui_clear_screen();
                    }
                    result = old_mode;
                } else {
                    result = 0;
                }
            } else
#endif
            {
                result = 0;
            }
            break;
        case TK_SETFG:
            /* SetFgColor(color) - 设置前景色 */
#ifdef USE_SDL
            if (gui_mode && gui_vdc) {
                int color = args[0];
                int old_color = gui_fg_index;

                gui_fg_index = color & ((gui_graph_mode == GRAPH_MODE_8BIT) ? 0xff : 0x0f);
                gui_sync_colors();
                result = old_color;
            } else
#endif
            {
                result = 0;
            }
            break;
        case TK_SETBG:
            /* SetBgColor(color) - 设置背景色 */
#ifdef USE_SDL
            if (gui_mode && gui_vdc) {
                int color = args[0];
                int old_color = gui_bg_index;

                gui_bg_index = color & ((gui_graph_mode == GRAPH_MODE_8BIT) ? 0xff : 0x0f);
                gui_sync_colors();
                result = old_color;
            } else
#endif
            {
                result = 0;
            }
            break;
        case TK_SETPALETTE:
            /* SetPalette(start, num, pal_addr) - 设置调色板 */
#ifdef USE_SDL
            if (gui_mode) {
                int start = args[0];
                int num = args[1];
                int32_t pal_addr = args[2];
                uint8_t *pal_data = resolve_addr(interp, pal_addr);
                
                if (pal_data && num > 0) {
                    /* 设置调色板 - 通过 LCD 模块 */
                    lcd_set_custom_palette(start, num, pal_data);
                    result = num;
                } else {
                    result = 0;
                }
            } else
#endif
            {
                result = 0;
            }
            break;
        case TK_FADE:
            /* Fade(bright) - 淡入淡出效果 */
#ifdef USE_SDL
            if (gui_mode && gui_vdc) {
                int bright = args[0];
                int x, y;
                int min_index;

                if (bright < 0) bright = 0;
                if (bright > 15) bright = 15;
                if (gui_graph_mode == GRAPH_MODE_1BIT) {
                    result = 0;
                } else {
                    min_index = 15 - bright;
                    for (y = 0; y < gui_height; y++) {
                        for (x = 0; x < gui_width; x++) {
                            int idx = gui_get_pixel_index(x, y);
                            if (idx < min_index) idx = min_index;
                            gui_set_pixel_index(x, y, idx);
                        }
                    }
                    gui_mark_dirty();
                    result = bright;
                }
            } else
#endif
            {
                result = 0;
            }
            break;
        case TK_GETCMDLINE:
            /* GetCmdLine(addr) - 获取命令行参数 */
            {
                int32_t addr = args[0];
                uint8_t *dest = resolve_addr(interp, addr);
                if (dest) {
                    /* 构建命令行字符串：文件名 + 测试函数名 */
                    const char *filename = strrchr(interp->code_size ? "test.lav" : "test.lav", '/');
                    if (filename) filename++; else filename = "test.lav";
                    
                    /* 复制文件名和测试参数 */
                    strncpy((char*)dest, filename, 255);
                    if (lav_prog_args[0] != '\0') {
                        strncat((char*)dest, " ", 255 - strlen((char*)dest));
                        strncat((char*)dest, lav_prog_args, 255 - strlen((char*)dest));
                    }
                    result = strlen((char*)dest);
                } else {
                    result = 0;
                }
            }
            break;
        case TK_EXEC:
            /* Exec(filename, cmdline, attrib) - 执行另一个 LAV 程序
             * 参数：args[0] = filename 地址, args[1] = cmdline 地址, args[2] = attrib
             * 返回：成功返回 0，失败返回 -1
             * 注意：lvm1 是单程序模式，不支持嵌套执行，直接返回 -1
             */
            {
                if (verbose_mode) {
                    int32_t filename_addr = args[0];
                    int32_t cmdline_addr = args[1];
                    int attrib = args[2];
                    uint8_t *filename = resolve_addr(interp, filename_addr);
                    uint8_t *cmdline = resolve_addr(interp, cmdline_addr);
                    eprintf( "[TK_EXEC] 尝试执行: %s, 参数: %s, attrib=%d\n", 
                            filename ? (char*)filename : "(null)",
                            cmdline ? (char*)cmdline : "(null)",
                            attrib);
                }
                /* lvm1 单程序模式不支持嵌套执行 */
                result = -1;
            }
            break;
        default:
            /* 未定义的系统调用（如 251, 255 等保留/扩展调用），静默返回 0 */
            if (verbose_mode) {
                eprintf( "[SYSCALL] 未定义的系统调用: %d (0x%02X), 返回 0\n", func_id, func_id);
            }
            result = 0;
    }
    
    return result;
}

/* 执行单条指令 */
int execute_instruction(Interpreter *interp) {
    uint8_t *code = interp->code;
    int32_t ip = interp->ip;
    uint8_t opcode;
    int32_t operand;
    int32_t a, b, result;
    uint32_t instruction_start_ip = ip;  /* 记录指令起始地址用于 trace */
    
    /* 指令历史追踪 - 记录最近 16 条指令的地址 */
    static uint32_t ip_history[16];
    static int ip_history_idx = 0;
    ip_history[ip_history_idx & 15] = (uint32_t)ip;
    ip_history_idx++;
    
    static int call_count = 0;
    call_count++;
    if (debug_mode && call_count <= 5) {
        eprintf( "[DEBUG] execute_instruction 第%d次调用, interp->ip=0x%04X\n", call_count, interp->ip);
    }

    if (ip >= (int32_t)interp->code_size) {
        eprintf( "错误：指令指针超出范围! ip=0x%04X (%d), code_size=0x%zX (%zu)\n",
                 ip, ip, interp->code_size, interp->code_size);
        eprintf( "  最近指令历史:\n");
        for (int i = 0; i < 16; i++) {
            int idx = (ip_history_idx - 16 + i) & 15;
            if (ip_history[idx] < (uint32_t)interp->code_size) {
                eprintf( "    0x%04X: opcode=0x%02X\n", ip_history[idx], code[ip_history[idx]]);
            }
        }
        eprintf( "  local_bp=0x%04X, local_sp=0x%04X, eval_top=%d\n",
                 interp->local_bp, interp->local_sp, interp->eval_top);
        ldb_print_backtrace(interp->func_stack, interp->line_stack, interp->func_top, ip, interp->d_line);
        interp->running = 0;
        return -1;
    }

    if (interp->fp_cleanup_skip_ip == (uint32_t)ip &&
        looks_like_fp_cleanup_block(code, interp->code_size, (uint32_t)ip)) {
        ip += 3;  /* 跳过前置的 LVINT */
        ip = (int32_t)skip_cstring_in_code(code, (uint32_t)ip, interp->code_size);
        interp->fp_cleanup_skip_ip = 0;
    }

    opcode = code[ip++];
    
    /* 指令追踪调试 - 显示栈变化 */
    uint32_t old_eval_top = interp->eval_top;
    
    /* 读取操作数 (根据 RamBits 决定 2 或 3 字节) */
    #define READ_OPERAND() do { \
        operand = code[ip] | (code[ip+1] << 8); \
        ip += 2; \
        if (RamBits > 16) { \
            operand |= (code[ip] << 16); \
            ip += 1; \
        } \
    } while(0)
    
    /* 读取 2 字节操作数 (用于快速运算指令) */
    #define READ_OPERAND2() do { \
        operand = code[ip] | (code[ip+1] << 8); \
        ip += 2; \
    } while(0)
    
    /* 读取 4 字节操作数 */
    #define READ_OPERAND32() do { \
        operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16) | (code[ip+3] << 24); \
        ip += 4; \
    } while(0)
    
    switch (opcode) {
        /* 常量加载 */
        case CONCHAR:
            operand = code[ip++];
            stack_push(interp, (uint8_t)operand);  /* 使用无符号 8 位 */
            break;
        case CONINT:
            operand = code[ip] | (code[ip+1] << 8);
            ip += 2;
            stack_push(interp, (int16_t)operand);
            break;
        case CONLONG:
            READ_OPERAND32();
            /* 检查是否有存储编码 (高位标志) */
            /* 编译器生成的顺序：CONLONG(编码) -> CONCHAR(值) -> TK_LET */
            /* 所以这里只是将编码值压栈，由 TK_LET 来执行实际存储 */
            /* 0x820000 = LVINT 存储，0x810000 = LVCHAR 存储，0x840000 = LVLONG 存储 */
            /* 0x20000 = VINT 存储，0x10000 = VCHAR 存储，0x40000 = VLONG 存储 */
            stack_push(interp, operand);
            break;

        /* 全局变量加载指令 - 从全局变量地址读取值并压栈
         * 注意：VCHAR/VINT/VLONG 在 lvm2 中是 push_vchar/push_vint/push_vlong
         * 它们是加载指令，不是存储指令！
         */
        case VCHAR:
            READ_OPERAND();
            {
                uint8_t val = (uint8_t)data_read(interp, operand, TYPE_CHAR);
                stack_push(interp, val);
            }
            break;
        case VINT:
            READ_OPERAND();
            {
                int16_t val = data_read(interp, operand, TYPE_INT);
                stack_push(interp, val);
            }
            break;
        case VLONG:
            READ_OPERAND();
            {
                int32_t val = data_read(interp, operand, TYPE_LONG);
                stack_push(interp, val);
            }
            break;

        /* 字符串常量加载 - 字符串嵌入在代码流中 */
        case CONSTRING:
            /* 字符串直接跟在操作码后面，以 null 结尾 */
            /* 将字符串地址压栈 (指向代码段中的字符串) */
            stack_push(interp, ip);
            /* 跳过字符串 (找到 null 终止符) */
            while (code[ip] != 0) ip++;
            ip++;  /* 跳过 null 终止符 */
            break;

        /* 全局数组元素加载 */
        case GCHAR:
            READ_OPERAND();
            {
                int32_t index = stack_pop(interp);
                uint32_t addr = operand + decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                uint8_t val = (uint8_t)data_read(interp, addr, TYPE_CHAR);
                if (debug_mode) {
                    eprintf("  [GCHAR] operand=0x%04X, index=%d, addr=0x%04X, val=%d\n",
                            operand, index, addr, val);
                }
                stack_push(interp, val);
            }
            break;
        case GINT:
            READ_OPERAND();
            {
                int32_t index = stack_pop(interp);
                uint32_t addr = operand + decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                int16_t val = data_read(interp, addr, TYPE_INT);
                if (debug_mode) {
                    eprintf("  [GINT] operand=0x%04X, index=%d, addr=0x%04X, val=%d\n",
                            operand, index, addr, val);
                }
                stack_push(interp, val);
            }
            break;
        case GLONG:
            READ_OPERAND();
            {
                int32_t index = stack_pop(interp);
                uint32_t addr = operand + decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                int32_t val = data_read(interp, addr, TYPE_LONG);
                if (debug_mode) {
                    eprintf("  [GLONG] operand=0x%04X, index=%d, addr=0x%04X, val=%d\n",
                            operand, index, addr, val);
                }
                stack_push(interp, val);
            }
            break;

        /* 全局数组元素地址加载 */
        case ACHAR:
            READ_OPERAND();
            {
                int32_t index = stack_pop(interp);
                uint32_t addr = operand + decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                stack_push(interp, addr | (1 << 16));
                if (debug_mode) {
                    eprintf("  [ACHAR] operand=0x%04X, index=%d, addr=0x%04X\n",
                            operand, index, addr);
                }
            }
            break;
        case AINT:
            READ_OPERAND();
            {
                int32_t index = stack_pop(interp);
                uint32_t addr = operand + decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                stack_push(interp, addr | (2 << 16));
                if (debug_mode) {
                    eprintf("  [AINT] operand=0x%04X, index=%d, addr=0x%04X\n",
                            operand, index, addr);
                }
            }
            break;
        case ALONG:
            READ_OPERAND();
            {
                int32_t index = stack_pop(interp);
                uint32_t addr = operand + decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                stack_push(interp, addr);
                if (debug_mode) {
                    eprintf("  [ALONG] operand=0x%04X, index=%d, addr=0x%04X\n",
                            operand, index, addr);
                }
            }
            break;
            
        /* 局部变量加载 (相对于 local_bp) - Lvm-linux 模式 */
        case LVCHAR:
            READ_OPERAND();
            {
                /* operand 是相对于 local_bp 的偏移量 */
                uint32_t addr = interp->local_bp + operand;
                uint8_t val = lRamRead(interp, addr);
                put_val(interp, val);  /* 压入表达式栈 */
                if (debug_mode && operand < 20) {
                    eprintf( "  [LVCHAR] offset=%d, local_bp=0x%04X, addr=0x%04X, val=%d\n",
                            operand, interp->local_bp, addr, val);
                }
            }
            break;
        case LVINT:
            READ_OPERAND();
            {
                uint32_t addr = interp->local_bp + operand;
                int16_t val = (int16_t)(lRamRead(interp, addr) | (lRamRead(interp, addr + 1) << 8));
                put_val(interp, val);
                if (debug_mode) {
                    eprintf( "  [LVINT] offset=%d, local_bp=0x%04X, addr=0x%04X, val=%d\n",
                            operand, interp->local_bp, addr, val);
                }
            }
            break;
        case LVLONG:
            READ_OPERAND();
            {
                uint32_t addr = interp->local_bp + operand;
                int32_t val = lRamRead(interp, addr) |
                              (lRamRead(interp, addr + 1) << 8) |
                              (lRamRead(interp, addr + 2) << 16) |
                              (lRamRead(interp, addr + 3) << 24);
                put_val(interp, val);
                if (debug_mode && operand < 20) {
                    eprintf( "  [LVLONG] offset=%d, local_bp=0x%04X, addr=0x%04X, val=%d\n",
                            operand, interp->local_bp, addr, val);
                }
            }
            break;

        /* LGINT/LGCHAR/LGLONG: 读取局部数组元素
         * lvm2 的 push_lgint 实现：
         * 1. get_lgaddr() 计算地址 = 偏移 + local_bp + 栈顶索引
         * 2. 从该地址读取值并压栈
         * 
         * 这是数组访问 arr[i] 的关键指令！
         */
        case LGCHAR:
            {
                READ_OPERAND();
                int32_t index = stack_pop(interp);  /* 弹出索引 */
                uint32_t addr = interp->local_bp + operand + decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                uint8_t val = lRamRead(interp, addr);
                stack_push(interp, val);
                if (debug_mode) {
                    eprintf("  [LGCHAR] local_bp=0x%04X + operand=%d + index=%d = addr=0x%04X, val=%d\n",
                            interp->local_bp, operand, index, addr, val);
                }
            }
            break;
        case LGINT:
            {
                READ_OPERAND();
                int32_t index = stack_pop(interp);  /* 弹出索引 */
                uint32_t addr = interp->local_bp + operand + decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                int16_t val = (int16_t)(lRamRead(interp, addr) | (lRamRead(interp, addr + 1) << 8));
                stack_push(interp, val);
                if (debug_mode) {
                    eprintf("  [LGINT] local_bp=0x%04X + operand=%d + index=%d = addr=0x%04X, val=%d\n",
                            interp->local_bp, operand, index, addr, val);
                }
            }
            break;
        case LGLONG:
            {
                READ_OPERAND();
                int32_t index = stack_pop(interp);  /* 弹出索引 */
                uint32_t addr = interp->local_bp + operand + decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                int32_t val = lRamRead(interp, addr) | 
                              (lRamRead(interp, addr + 1) << 8) |
                              (lRamRead(interp, addr + 2) << 16) |
                              (lRamRead(interp, addr + 3) << 24);
                stack_push(interp, val);
                if (debug_mode) {
                    eprintf("  [LGLONG] local_bp=0x%04X + operand=%d + index=%d = addr=0x%04X, val=%d\n",
                            interp->local_bp, operand, index, addr, val);
                }
            }
            break;

        /* 地址加载指令 - 用于数组访问
         * LACHAR/LAINT/LALONG 计算地址并压入带标志的地址值
         * 在 lvm2 的 get_lgaddr() 中：
         * 1. 读取偏移操作数
         * 2. 地址 = 偏移 + local_bp + 栈顶索引值（弹出）
         * 然后压入地址，格式为 offset | (1 << 16) 或其他标志
         */
        case LACHAR:
        case LAINT:
        case LALONG:
            {
                READ_OPERAND();
                /* 从栈上弹出索引值 */
                int32_t index = stack_pop(interp);
                uint32_t addr = interp->local_bp + operand + decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                int32_t tagged_addr = (int32_t)addr;

                if (opcode == LACHAR) {
                    tagged_addr |= (1 << 16);
                } else if (opcode == LAINT) {
                    tagged_addr |= (2 << 16);
                }

                stack_push(interp, tagged_addr);
                if (debug_mode) {
                    eprintf( "  [LACHAR/LAINT/LALONG] operand=%d, index=%d, local_bp=0x%04X, addr=0x%04X, pushed=0x%08X\n",
                            operand, index, interp->local_bp, addr, (uint32_t)tagged_addr);
                }
            }
            break;

        /* 别名指令 (lvm2 codes[23]=push_along, codes[24]=push_lalong) */
        case ALONG_ALIAS:
            READ_OPERAND();
            {
                int32_t index = stack_pop(interp);
                uint32_t addr = operand + decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                stack_push(interp, addr);
                if (debug_mode) {
                    eprintf("  [ALONG_ALIAS] operand=0x%04X, index=%d, addr=0x%04X\n",
                            operand, index, addr);
                }
            }
            break;
        case LALONG_ALIAS:
            READ_OPERAND();
            {
                int32_t index = stack_pop(interp);
                uint32_t addr = interp->local_bp + operand + decode_index_addr(interp, index);
                /* 地址掩码，与 lvm2 一致 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                stack_push(interp, addr);
                if (debug_mode) {
                    eprintf("  [LALONG_ALIAS] operand=%d, index=%d, local_bp=0x%04X, addr=0x%04X\n",
                            operand, index, interp->local_bp, addr);
                }
            }
            break;
        case LLONG:
            /* LLONG 压入局部变量的绝对地址 */
            READ_OPERAND();
            {
                uint32_t addr = interp->local_bp + operand;
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;
                stack_push(interp, addr);
            }
            break;

        /* 自增自减指令 */
        case TK_inc:
        case TK_dec:
        case TK_INC:
        case TK_DEC:
            a = stack_pop(interp);
            if ((a & 0xFF000000) != 0 || (a & 0x00FF0000) != 0) {
                int var_type = decode_lvalue_type(a, RamBits);
                uint32_t addr = decode_lvalue_addr(interp, a);
                int current_val;
                int delta = (opcode == TK_dec || opcode == TK_DEC) ? -1 : 1;

                switch (var_type) {
                    case 1:
                        current_val = lRamRead(interp, addr);
                        break;
                    case 2:
                        current_val = (int16_t)(lRamRead(interp, addr) | (lRamRead(interp, addr + 1) << 8));
                        break;
                    case 4:
                    case 0:
                    default:
                        current_val = lRamRead(interp, addr) |
                                      (lRamRead(interp, addr + 1) << 8) |
                                      (lRamRead(interp, addr + 2) << 16) |
                                      (lRamRead(interp, addr + 3) << 24);
                        break;
                }

                if (opcode == TK_INC || opcode == TK_DEC) {
                    stack_push(interp, current_val);
                }

                current_val += delta;

                switch (var_type) {
                    case 1:
                        lRamWrite(interp, addr, (uint8_t)current_val);
                        break;
                    case 2:
                        lRamWrite(interp, addr, current_val & 0xFF);
                        lRamWrite(interp, addr + 1, (current_val >> 8) & 0xFF);
                        break;
                    case 4:
                    case 0:
                    default:
                        lRamWrite(interp, addr, current_val & 0xFF);
                        lRamWrite(interp, addr + 1, (current_val >> 8) & 0xFF);
                        lRamWrite(interp, addr + 2, (current_val >> 16) & 0xFF);
                        lRamWrite(interp, addr + 3, (current_val >> 24) & 0xFF);
                        break;
                }

                if (opcode == TK_inc || opcode == TK_dec) {
                    stack_push(interp, current_val);
                }
            } else {
                if (opcode == TK_inc || opcode == TK_INC) {
                    stack_push(interp, a + 1);
                } else {
                    stack_push(interp, a - 1);
                }
            }
            break;

        /* 算术运算 */
        case TK_ADD:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a + b);
            break;
        case TK_SUB:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a - b);
            break;
        case TK_MUL:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a * b);
            break;
        case TK_DIV:
            b = stack_pop(interp);
            a = stack_pop(interp);
            if (b == 0) {
                eprintf( "错误：除零!\n");
                ldb_print_backtrace(interp->func_stack, interp->line_stack, interp->func_top, ip, interp->d_line);
                interp->running = 0;
                return -1;
            }
            stack_push(interp, a / b);
            break;
        case TK_MOD:
            b = stack_pop(interp);
            a = stack_pop(interp);
            if (b == 0) {
                eprintf( "错误：模零!\n");
                ldb_print_backtrace(interp->func_stack, interp->line_stack, interp->func_top, ip, interp->d_line);
                interp->running = 0;
                return -1;
            }
            stack_push(interp, a % b);
            break;
        case TK_LSHIFT:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, b < 0 ? 0 : (b == 0 ? a : a << b));
            break;
        case TK_RSHIFT:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, b < 0 ? 0 : (b == 0 ? a : (uint32_t)a >> b));
            break;
            
        /* 位运算 */
        case TK_and:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a & b);
            break;
        case TK_or:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a | b);
            break;
        case TK_xor:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a ^ b);
            break;
        case TK_not:
            a = stack_pop(interp);
            stack_push(interp, ~a);
            break;
        case TK_sub:
            /* 一元负号 */
            a = stack_pop(interp);
            stack_push(interp, -a);
            break;
            
        /* 逻辑运算 */
        case TK_AND:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, (a && b) ? -1 : 0);
            break;
        case TK_OR:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, (a || b) ? -1 : 0);
            break;
        case TK_NOT:
            a = stack_pop(interp);
            stack_push(interp, a ? 0 : -1);
            break;
            
        /* 比较运算 */
        case TK_EQL:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a == b ? -1 : 0);
            break;
        case TK_NEQ:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a != b ? -1 : 0);
            break;
        case TK_GT:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a > b ? -1 : 0);
            break;
        case TK_LS:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a < b ? -1 : 0);
            break;
        case TK_GEQ:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a >= b ? -1 : 0);
            break;
        case TK_LEQ:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a <= b ? -1 : 0);
            break;
            
        /* 控制流 */
        case TK_JMP:
            /* TK_JMP 后总是 3 字节地址 (lvm2 的 c_jmp 总是读取 3 字节) */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
            if (looks_like_fp_cleanup_block(code, interp->code_size, (uint32_t)operand)) {
                interp->eval_top = 0;
                interp->fp_cleanup_skip_ip = (uint32_t)operand;
            }
            if (debug_mode) {
                eprintf( "[TK_JMP] 从 0x%04X 跳转到 0x%04X\n", instruction_start_ip, operand);
            }
            ip = operand;
            if (debug_mode) {
                eprintf( "[TK_JMP] 跳转后 ip=0x%04X, code[ip]=0x%02X\n", ip, code[ip]);
            }
            break;

        /* TK_LET: 变量赋值指令 (RamBits=16) */
        /* 栈格式：[存储编码] [要存储的值] */
        /* 存储编码格式: 0x00tt0000 | offset */
        /*   - 高 8 位: 类型标志 (0x81=LVCHAR, 0x82=LVINT, 0x84=LVLONG) */
        /*   - 低 16 位: 偏移量 */
        /* 在 lvm2 的 c_let() 中：
         * - 如果 (offset & 0x800000) != 0，是局部变量，地址 = local_bp + (offset & 0xFFFF)
         * - 否则是全局变量，地址 = offset
         * - 类型 t = (encoding >> 16) & 0x7f
         */
        case TK_LET:
            a = stack_pop(interp);  /* 要存储的值 */
            b = stack_pop(interp);  /* 存储编码 */
            
            {
                int var_type = decode_lvalue_type(b, RamBits);
                uint32_t addr = decode_lvalue_addr(interp, b);
                
                if (debug_mode) {
                    eprintf( "  [TK_LET] b=0x%08X, var_type=0x%02X, addr=0x%04X, val=%d\n",
                            b, var_type, addr, a);
                }

                switch (var_type) {
                    case 1:  /* CHAR (1 字节) */
                        lRamWrite(interp, addr, (uint8_t)a);
                        break;
                    case 2:  /* INT (2 字节) */
                        lRamWrite(interp, addr, a & 0xFF);
                        lRamWrite(interp, addr + 1, (a >> 8) & 0xFF);
                        break;
                    case 4:  /* LONG */
                    case 0:  /* LONG */
                    default:
                        lRamWrite(interp, addr, a & 0xFF);
                        lRamWrite(interp, addr + 1, (a >> 8) & 0xFF);
                        lRamWrite(interp, addr + 2, (a >> 16) & 0xFF);
                        lRamWrite(interp, addr + 3, (a >> 24) & 0xFF);
                        break;
                }
            }
            stack_push(interp, a);
            break;

        /* TK_LETX: 扩展变量赋值 (RamBits>16) */
        case TK_LETX:
            operand = code[ip++];
            b = stack_pop(interp);  /* 被赋值 */
            a = stack_pop(interp);  /* 目标地址 */
            if (operand & 0x80) {
                a += interp->local_bp;
            }
            /* 地址掩码，确保在有效范围内 */
            if (RamBits > 16) a &= 0xFFFFFF;
            else a &= 0xFFFF;
            switch (operand & 0x7F) {
                case 1:  /* CHAR */
                    lRamWrite(interp, (uint32_t)a, (uint8_t)b);
                    break;
                case 2:  /* INT */
                    lRamWrite(interp, (uint32_t)a, b & 0xFF);
                    lRamWrite(interp, (uint32_t)a + 1, (b >> 8) & 0xFF);
                    break;
                default: /* LONG */
                    lRamWrite(interp, (uint32_t)a, b & 0xFF);
                    lRamWrite(interp, (uint32_t)a + 1, (b >> 8) & 0xFF);
                    lRamWrite(interp, (uint32_t)a + 2, (b >> 16) & 0xFF);
                    lRamWrite(interp, (uint32_t)a + 3, (b >> 24) & 0xFF);
                    break;
            }
            stack_push(interp, b);
            break;
            
        case TK_JMPE:
            /* TK_JMPE 后是 3 字节地址 */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
            /* 使用 last_popped_value（编译器在 JMPE 前生成 pop） */
            a = last_popped_value;
            if (debug_mode) {
                eprintf( "[TK_JMPE] test value=%d, jump to 0x%04X if zero\n", a, operand);
            }
            if (a == 0) {
                ip = operand;
            }
            break;
        case TK_JMPN:
            /* TK_JMPN 后是 3 字节地址 */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
            /* 使用 last_popped_value（编译器在 JMPN 前生成 pop） */
            a = last_popped_value;
            if (debug_mode) {
                eprintf( "[TK_JMPN] test value=%d, jump to 0x%04X if non-zero\n", a, operand);
            }
            if (a != 0) {
                ip = operand;
            }
            break;
        case TK_CALL:
            /* TK_CALL 后总是 3 字节地址 (lvm2 的 c_call 总是读取 3 字节) */
            operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
            ip += 3;
            /* 判断是系统调用还是函数调用：
             * - 如果地址在代码段范围内（>= 0x10 且 < code_size），是函数调用
             * - 否则是系统调用
             * 注意：TK_PUTCHAR=128，但代码地址也可以大于 128
             */
            if (operand >= 0x10 && operand < (int32_t)interp->code_size) {
                /* 函数调用：保存返回地址到 lRam (Lvm-linux 模式) */
                uint32_t return_addr = ip;  /* 返回地址是下一条指令 */
                
                if (verbose_mode) {
                    eprintf( "  [TK_CALL] 调用函数 0x%04X, 返回地址=0x%04X, local_sp=0x%04X\n",
                            operand, return_addr, interp->local_sp);
                }
                
                /* 保存调用位置的行号到 call_line_stack */
                if (interp->call_line_top < 1024) {
                    interp->call_line_stack[interp->call_line_top++] = interp->d_line;
                }
                
                /* 写入返回地址到 lRam[local_sp...] */
                lRamWrite(interp, interp->local_sp, return_addr & 0xFF);
                lRamWrite(interp, interp->local_sp + 1, (return_addr >> 8) & 0xFF);
                lRamWrite(interp, interp->local_sp + 2, (return_addr >> 16) & 0xFF);
                
                /* 跳转到目标地址 */
                ip = operand;
            } else {
                /* 系统调用 */
                if (debug_mode) {
                    eprintf( "[TK_CALL] 系统调用: func_id=%d (0x%x), eval_top=%d\n", operand, operand, interp->eval_top);
                }
                result = execute_syscall(interp, operand);
                put_val(interp, result);
                if (debug_mode) {
                    eprintf( "[TK_CALL] 系统调用返回: result=%d, eval_top=%d\n", result, interp->eval_top);
                }
            }
            break;
        case TK_EXIT:
            /* 程序退出或顶层函数返回 */
            if (interp->local_bp > 0) {
                /* 有函数栈帧，应该使用 TK_SUBBP 返回 */
                /* 但如果直接遇到 TK_EXIT，尝试恢复 */
                uint32_t return_addr = lRamRead(interp, interp->local_bp) |
                                       (lRamRead(interp, interp->local_bp + 1) << 8) |
                                       (lRamRead(interp, interp->local_bp + 2) << 16);
                
                if (return_addr >= 0x10 && return_addr < (uint32_t)interp->code_size) {
                    /* 有效返回地址，执行返回 */
                    uint32_t old_local_bp = lRamRead(interp, interp->local_bp + 3) |
                                            (lRamRead(interp, interp->local_bp + 4) << 8);
                    interp->local_sp = interp->local_bp;
                    interp->local_bp = old_local_bp;
                    ip = return_addr;
                } else {
                    interp->running = 0;
                }
            } else {
                /* 没有函数栈帧，直接退出 */
                interp->running = 0;
            }
            break;
        case TK_ADDBP:
            /* TK_ADDBP - 函数入口，分配局部变量空间并复制参数
             * Lvm-linux 的 add_bp() 实现：
             * 1. 保存旧的 local_bp 到 lRam[local_bp+3..5]
             * 2. 设置新的 local_bp = local_sp
             * 3. 读取 local_var_size，设置 local_sp = local_bp + local_var_size
             * 4. 从 eval_stack 复制参数到 lRam[local_bp+5+i...] (RamBits=16)
             */
            {
                uint32_t old_local_bp = interp->local_bp;
                int local_var_size;
                int many;  /* 参数数量 */
                
                /* 设置新的 local_bp = local_sp */
                interp->local_bp = interp->local_sp;
                
                if (verbose_mode) {
                    eprintf( "  [TK_ADDBP] old_bp=0x%04X, new_bp=0x%04X, local_sp=0x%04X\n",
                            old_local_bp, interp->local_bp, interp->local_sp);
                }
                
                /* 检查 local_bp 是否在有效范围内 */
                if (interp->local_bp >= interp->lRam_size) {
                    eprintf( "错误：TK_ADDBP local_bp 超出范围! local_bp=0x%04X, lRam_size=0x%zX\n",
                             interp->local_bp, interp->lRam_size);
                    ldb_print_backtrace(interp->func_stack, interp->line_stack, interp->func_top, ip, interp->d_line);
                    interp->running = 0;
                    return -1;
                }
                
                /* 保存旧的 local_bp 到 lRam[local_bp+3..5] */
                lRamWrite(interp, interp->local_bp + 3, old_local_bp & 0xFF);
                lRamWrite(interp, interp->local_bp + 4, (old_local_bp >> 8) & 0xFF);
                if (RamBits > 16) {
                    lRamWrite(interp, interp->local_bp + 5, (old_local_bp >> 16) & 0xFF);
                }
                
                /* 读取局部变量区大小 */
                if (RamBits > 16) {
                    local_var_size = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
                    ip += 3;
                } else {
                    local_var_size = code[ip] | (code[ip+1] << 8);
                    ip += 2;
                }
                
                /* 设置新的 local_sp = local_bp + local_var_size */
                interp->local_sp = interp->local_bp + local_var_size;
                
                /* 读取参数数量 */
                many = code[ip++];
                
                /* 从 eval_stack 复制参数 */
                if (many > 0) {
                    int num_bytes = many * 4;
                    int dest_offset = (RamBits == 32) ? 8 : (RamBits > 16 ? 6 : 5);
                    
                    interp->eval_top = eval_pos(interp->eval_top - num_bytes);
                    uint8_t src_pos = interp->eval_top;
                    
                    if (debug_mode) {
                        eprintf( "  [TK_ADDBP] local_bp=0x%04X, local_sp=0x%04X, lvs=%d, many=%d\n",
                                interp->local_bp, interp->local_sp, local_var_size, many);
                        eprintf( "  [TK_ADDBP] 复制 %d 字节参数从 eval_stack[%d] 到 lRam[0x%04X]\n",
                                num_bytes, src_pos, interp->local_bp + dest_offset);
                    }
                    
                    for (int i = 0; i < num_bytes; i++) {
                        lRamWrite(interp, interp->local_bp + dest_offset + i, 
                                  interp->eval_stack[eval_pos(src_pos + i)]);
                    }
                    
                    if (debug_mode && many > 0) {
                        /* 打印参数值 */
                        for (int p = 0; p < many && p < 4; p++) {
                            int32_t val = eval_read32(interp, src_pos + p * 4);
                            eprintf( "    param[%d] = %d (0x%08X)\n", p, val, val);
                        }
                    }
                }

                if (interp->call_depth < (int)(sizeof(interp->call_eval_top) / sizeof(interp->call_eval_top[0]))) {
                    interp->call_eval_top[interp->call_depth++] = interp->eval_top;
                }
            }
            break;
        case TK_SUBBP:
            /* TK_SUBBP - 函数返回，恢复 local_bp 和跳转到返回地址
             * Lvm-linux 的 sub_bp() 实现：
             * 1. 恢复 local_sp = local_bp
             * 2. 从 lRam[local_bp+0..2] 读取返回地址
             * 3. 从 lRam[local_bp+3..5] 恢复旧的 local_bp
             * 4. 跳转到返回地址
             */
            if (interp->local_bp > 0) {
                uint32_t return_addr;
                uint32_t old_local_bp;
                
                /* 恢复 local_sp */
                interp->local_sp = interp->local_bp;
                
                /* 从 lRam 读取返回地址 */
                return_addr = lRamRead(interp, interp->local_bp) |
                              (lRamRead(interp, interp->local_bp + 1) << 8) |
                              (lRamRead(interp, interp->local_bp + 2) << 16);
                
                /* 恢复旧的 local_bp */
                old_local_bp = lRamRead(interp, interp->local_bp + 3) |
                               (lRamRead(interp, interp->local_bp + 4) << 8);
                if (RamBits > 16) {
                    old_local_bp |= (lRamRead(interp, interp->local_bp + 5) << 16);
                }
                
                interp->local_bp = old_local_bp;
                
                if (debug_mode || verbose_mode) {
                    eprintf( "  [TK_SUBBP] 返回: IP=0x%04X, old_local_bp=0x%04X, local_bp=0x%04X, eval_top=%d\n", 
                            return_addr, old_local_bp, interp->local_bp, interp->eval_top);
                }

                /* 验证返回地址有效性 */
                if (return_addr >= (uint32_t)interp->code_size) {
                    eprintf( "错误：TK_SUBBP 返回地址无效! return_addr=0x%04X, code_size=0x%zX\n", 
                             return_addr, interp->code_size);
                    eprintf( "  local_bp=0x%04X, lRam[local_bp..+2]=0x%02X 0x%02X 0x%02X\n",
                             interp->local_bp,
                             lRamRead(interp, interp->local_bp),
                             lRamRead(interp, interp->local_bp + 1),
                             lRamRead(interp, interp->local_bp + 2));
                    
                    /* 打印 GDB 风格 backtrace */
                    ldb_print_backtrace(interp->func_stack, interp->line_stack, interp->func_top, return_addr, interp->d_line);
                    
                    interp->running = 0;
                    return -1;
                }
                
                /* 恢复函数 ID 和行号 */
                if (interp->func_top > 0) {
                    interp->func_top--;
                    interp->cur_funcid = interp->func_stack[interp->func_top];
                    interp->d_line = interp->line_stack[interp->func_top];
                }
                
                /* 弹出调用位置行号栈 */
                if (interp->call_line_top > 0) {
                    interp->call_line_top--;
                }

                if (interp->call_depth > 0) {
                    uint32_t base_eval_top = interp->call_eval_top[--interp->call_depth];
                    if (interp->eval_top == base_eval_top &&
                        return_addr < (uint32_t)interp->code_size &&
                        code[return_addr] == TK_pop) {
                        put_val(interp, 0);
                    }
                }
                
                ip = return_addr;
            } else {
                /* 顶层函数返回，程序结束 */
                interp->running = 0;
            }
            break;
        case TK_SETSP:
            /* TK_SETSP 后是 2 字节地址 (RamBits=16) 或 3 字节 (RamBits>16) */
            if (RamBits > 16) {
                operand = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
                ip += 3;
            } else {
                operand = code[ip] | (code[ip+1] << 8);
                ip += 2;
            }
            /* 设置 local_sp 为操作数值 (Lvm-linux 模式) */
            interp->local_sp = operand;
            interp->local_bp = 0;  /* 初始 local_bp */
            if (debug_mode) {
                eprintf( "  [TK_SETSP] local_sp=0x%04X\n", operand);
            }
            break;
        case TK_pop:
            if (debug_mode) {
                eprintf( "[TK_pop] eval_top=%d -> %d\n", interp->eval_top, interp->eval_top - 4);
            }
            a = stack_pop(interp);
            last_popped_value = a;  /* 保存弹出的值供 TK_JMPE/TK_JMPN 使用 */
            break;
            
        /* 类型转换 */
        case TK_IcF:
            a = stack_pop(interp);
            /* float 支持暂缺 */
            stack_push(interp, a);
            break;
        case TK_FcI:
            a = stack_pop(interp);
            stack_push(interp, a);
            break;
        case TK_LcC:
            /* long 转 char */
            a = stack_pop(interp);
            stack_push(interp, (uint8_t)a);
            break;
        case TK_LcI:
            /* long 转 int */
            a = stack_pop(interp);
            stack_push(interp, (int16_t)a);
            break;
            
        /* 特殊操作码 */
        case TK_PASS:
            /* TK_PASS 有一个 1 字节操作数（用于参数对齐） */
            ip++;  /* 跳过操作数 */
            break;
        case TK_VOID:
            /* 无操作 */
            break;
        case TK_DEBUG:
            /* 调试 - 读取并存储行号 */
            READ_OPERAND();
            interp->d_line = operand;
            break;
        case TK_FUNCID:
            /* 函数 ID - 设置新 ID 并保存到 func_stack */
            READ_OPERAND();
            interp->cur_funcid = operand;
            if (interp->func_top < 1024) {
                interp->func_stack[interp->func_top] = interp->cur_funcid;
                /* 使用 call_line_stack 中保存的调用位置行号 */
                if (interp->call_line_top > 0) {
                    interp->line_stack[interp->func_top] = interp->call_line_stack[interp->call_line_top - 1];
                } else {
                    interp->line_stack[interp->func_top] = interp->d_line;
                }
                interp->func_top++;
            }
            break;
        case TK_PRESET: {
            /* TK_PRESET: 内存初始化指令
             * 格式: TK_PRESET + address(2/3字节) + length(2字节) + data(length字节)
             * 用于直接初始化全局变量区域到 lRam
             */
            int preset_addr, preset_len;
            if (RamBits > 16) {
                preset_addr = code[ip] | (code[ip+1] << 8) | (code[ip+2] << 16);
                ip += 3;
            } else {
                preset_addr = code[ip] | (code[ip+1] << 8);
                ip += 2;
            }
            preset_len = code[ip] | (code[ip+1] << 8);
            ip += 2;
            /* 将数据复制到 lRam (不是 data 数组!) */
            for (int i = 0; i < preset_len && preset_addr + i < (int32_t)interp->lRam_size; i++) {
                lRamWrite(interp, preset_addr + i, code[ip + i]);
            }
            ip += preset_len;
            break;
        }
        case TK_GBUF:
        case TK_SECRET:
        case TK_LOADALL:
            /* 特殊平台指令 - 简化处理 */
            break;
            
        /* 指针操作 */
        case TK_PTR:
            /* 指针解引用 - 从栈顶地址读取 char */
            a = stack_pop(interp);
            if (RamBits > 16) a &= 0xFFFFFF;
            else a &= 0xFFFF;
            stack_push(interp, lRamRead(interp, (uint32_t)a));
            break;
        case TK_CPTR:
            /* 常量指针 - 从栈顶地址读取 char */
            a = stack_pop(interp);
            READ_OPERAND();
            a += operand;
            if (RamBits > 16) a &= 0xFFFFFF;
            else a &= 0xFFFF;
            stack_push(interp, lRamRead(interp, (uint32_t)a));
            break;
        case TK_IPTR:
            /* int 指针 - 从栈顶地址读取 int */
            a = stack_pop(interp);
            if (RamBits > 16) a &= 0xFFFFFF;
            else a &= 0xFFFF;
            stack_push(interp, (int16_t)(lRamRead(interp, (uint32_t)a) |
                                         (lRamRead(interp, (uint32_t)a + 1) << 8)));
            break;
        case TK_LPTR:
            /* long 指针 - 从栈顶地址读取 long */
            a = stack_pop(interp);
            if (RamBits > 16) a &= 0xFFFFFF;
            else a &= 0xFFFF;
            stack_push(interp, lRamRead(interp, (uint32_t)a) |
                                 (lRamRead(interp, (uint32_t)a + 1) << 8) |
                                 (lRamRead(interp, (uint32_t)a + 2) << 16) |
                                 (lRamRead(interp, (uint32_t)a + 3) << 24));
            break;
        case TK_CIPTR:
            /* 常量 int 指针 - 从栈顶地址加偏移读取 int */
            a = stack_pop(interp);
            READ_OPERAND();
            a += operand;
            if (RamBits > 16) a &= 0xFFFFFF;
            else a &= 0xFFFF;
            stack_push(interp, (int16_t)(lRamRead(interp, (uint32_t)a) |
                                         (lRamRead(interp, (uint32_t)a + 1) << 8)));
            break;
        case TK_CLPTR:
            /* 常量 long 指针 - 从栈顶地址加偏移读取 long */
            a = stack_pop(interp);
            READ_OPERAND();
            a += operand;
            if (RamBits > 16) a &= 0xFFFFFF;
            else a &= 0xFFFF;
            stack_push(interp, lRamRead(interp, (uint32_t)a) |
                                 (lRamRead(interp, (uint32_t)a + 1) << 8) |
                                 (lRamRead(interp, (uint32_t)a + 2) << 16) |
                                 (lRamRead(interp, (uint32_t)a + 3) << 24));
            break;
            
        /* 数组操作 */
        case TK_AX:
            /* push_ax - 压入全局数组元素地址
             * 与 lvm2 的 push_ax 一致：
             * 1. 从字节码读取基地址
             * 2. 从栈弹出索引
             * 3. 压入计算出的地址
             */
            {
                uint32_t base_addr;
                int32_t index;
                /* 读取基地址 (2 或 3 字节) */
                base_addr = code[ip] | (code[ip+1] << 8);
                ip += 2;
                if (RamBits > 16) {
                    base_addr |= (code[ip] << 16);
                    ip++;
                }
                /* 从栈弹出索引 */
                index = stack_pop(interp);
                /* 计算地址：基地址 + 索引 */
                base_addr += decode_index_addr(interp, index);
                /* 地址掩码 */
                if (RamBits > 16) base_addr &= 0xFFFFFF;
                else base_addr &= 0xFFFF;
                stack_push(interp, base_addr);
            }
            break;
        case TK_IDX:
            /* 带自增/自减的数组索引访问，编码与 lvm2 cal_idx 一致 */
            {
                uint8_t mode = code[ip++];
                int32_t addr = stack_pop(interp);
                int size = mode & 0x1F;
                int op = (mode >> 5) & 0x03;

                if (mode & 0x80) {
                    addr += interp->local_bp;
                }
                /* 地址掩码 */
                if (RamBits > 16) addr &= 0xFFFFFF;
                else addr &= 0xFFFF;

                switch (size) {
                    case 1:
                        a = lRamRead(interp, addr);
                        break;
                    case 2:
                        a = (int16_t)(lRamRead(interp, addr) | (lRamRead(interp, addr + 1) << 8));
                        break;
                    default:
                        a = lRamRead(interp, addr) |
                            (lRamRead(interp, addr + 1) << 8) |
                            (lRamRead(interp, addr + 2) << 16) |
                            (lRamRead(interp, addr + 3) << 24);
                        break;
                }

                if (op == 0 || op == 1) {
                    stack_push(interp, a);
                    a += (op == 0) ? 1 : -1;
                } else {
                    a += (op == 2) ? 1 : -1;
                    stack_push(interp, a);
                }

                switch (size) {
                    case 1:
                        lRamWrite(interp, addr, (uint8_t)a);
                        break;
                    case 2:
                        lRamWrite(interp, addr, a & 0xFF);
                        lRamWrite(interp, addr + 1, (a >> 8) & 0xFF);
                        break;
                    default:
                        lRamWrite(interp, addr, a & 0xFF);
                        lRamWrite(interp, addr + 1, (a >> 8) & 0xFF);
                        lRamWrite(interp, addr + 2, (a >> 16) & 0xFF);
                        lRamWrite(interp, addr + 3, (a >> 24) & 0xFF);
                        break;
                }
            }
            break;
            
        /* 浮点运算 (简化处理，暂时作为整数处理) */
        case TK_ADDff:
        case TK_ADDf:
        case TK_ADD0f:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a + b);
            break;
        case TK_SUBff:
        case TK_SUBf:
        case TK_SUB0f:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a - b);
            break;
        case TK_MULff:
        case TK_MULf:
        case TK_MUL0f:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a * b);
            break;
        case TK_DIVff:
        case TK_DIVf:
        case TK_DIV0f:
            b = stack_pop(interp);
            a = stack_pop(interp);
            if (b == 0) {
                eprintf( "错误：浮点除零!\n");
                ldb_print_backtrace(interp->func_stack, interp->line_stack, interp->func_top, ip, interp->d_line);
                stack_push(interp, 0);
            } else {
                stack_push(interp, a / b);
            }
            break;
        case TK_subf:
            a = stack_pop(interp);
            stack_push(interp, -a);
            break;
        case TK_LSf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a < b ? -1 : 0);
            break;
        case TK_GTf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a > b ? -1 : 0);
            break;
        case TK_EQLf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a == b ? -1 : 0);
            break;
        case TK_NEQf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a != b ? -1 : 0);
            break;
        case TK_LEQf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a <= b ? -1 : 0);
            break;
        case TK_GEQf:
            b = stack_pop(interp);
            a = stack_pop(interp);
            stack_push(interp, a >= b ? -1 : 0);
            break;
        case TK_f0:
            /* float 转 0 */
            stack_pop(interp);
            stack_push(interp, 0);
            break;

        /* 快速运算指令 (操作码 69-81) - 操作数总是 2 字节 */
        case TK_QADD:  /* 69 */
            a = stack_pop(interp);
            READ_OPERAND2();
            {
                int32_t result_val = a + (int16_t)operand;
                if (debug_mode && (operand >= 0x2000 || operand > 100)) {
                    eprintf( "  [TK_QADD] %d + %d (0x%04X) = %d (0x%04X)\n", 
                            a, (int16_t)operand, operand, result_val, result_val);
                }
                stack_push(interp, result_val);
            }
            break;
        case TK_QSUB:  /* 70 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a - (int16_t)operand);
            break;
        case TK_QMUL:  /* 71 */
            a = stack_pop(interp);
            READ_OPERAND2();
            {
                int32_t result_val = a * (int16_t)operand;
                if (debug_mode && operand == 40) {
                    eprintf( "  [TK_QMUL] %d * %d = %d (iObjectID calculation)\n", a, (int16_t)operand, result_val);
                }
                stack_push(interp, result_val);
            }
            break;
        case TK_QDIV:  /* 72 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a / (int16_t)operand);
            break;
        case TK_QMOD:  /* 73 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a % (int16_t)operand);
            break;
        case TK_QLSHIFT:  /* 74 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a << (int16_t)operand);
            break;
        case TK_QRSHIFT:  /* 75 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, (int32_t)a >> (int16_t)operand);
            break;
        case TK_QEQU:  /* 76 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a == (int16_t)operand ? 1 : 0);
            break;
        case TK_QNEQ:  /* 77 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a != (int16_t)operand ? 1 : 0);
            break;
        case TK_QGREAT:  /* 78 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a > (int16_t)operand ? 1 : 0);
            break;
        case TK_QLESS:  /* 79 */
            a = stack_pop(interp);
            READ_OPERAND2();
            result = a < (int16_t)operand ? 1 : 0;
            stack_push(interp, result);
            if (debug_mode) {
                eprintf( "  [TK_QLESS] %d < %d = %d\n", a, (int16_t)operand, result);
            }
            break;
        case TK_QGE:  /* 80 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a >= (int16_t)operand ? 1 : 0);
            break;
        case TK_QLE:  /* 81 */
            a = stack_pop(interp);
            READ_OPERAND2();
            stack_push(interp, a <= (int16_t)operand ? 1 : 0);
            break;

        /* 系统调用 (操作码 >= TK_PUTCHAR=128) */
        default:
            if (opcode >= TK_PUTCHAR) {
                /* 直接执行系统调用 */
                /* 注意：lvm2 的系统调用函数会自己决定是否压栈返回值
                 * 如 c_getchar 会调用 put_val()，但 c_printf 不会
                 * 所以这里不再自动 stack_push */
                if (debug_mode) {
                    eprintf( "[SYSCALL] opcode=0x%02X (%d), eval_top=%d\n", opcode, opcode, interp->eval_top);
                }
                result = execute_syscall(interp, opcode);
                if (syscall_returns_value(opcode)) {
                    put_val(interp, result);
                }
                if (debug_mode) {
                    eprintf( "[SYSCALL] 返回 result=%d, eval_top=%d\n", result, interp->eval_top);
                }
            } else if (opcode == 0x00) {
                /* 0x00 可能是编译器生成的填充字节，作为 NOP 处理 */
            } else {
                eprintf( "警告：未知操作码 0x%02X (%d) 在地址 %d\n", opcode, opcode, ip - 1);
            }
            break;
    }
    
    #undef READ_OPERAND
    
    /* 指令追踪调试 - 显示栈变化 */
    if (verbose_mode && interp->eval_top != old_eval_top) {
        eprintf( "[TRACE] IP=0x%04X, opcode=0x%02X [%s], eval_top: %d -> %d (delta=%+d)\n", 
                instruction_start_ip, opcode, get_opcode_name(opcode), old_eval_top, interp->eval_top, (int)(interp->eval_top - old_eval_top));
    }
    
    if (debug_mode && opcode == TK_JMP) {
        eprintf( "[DEBUG] 保存 ip=0x%04X 到 interp->ip\n", ip);
    }
    interp->ip = ip;
    return 0;
}

/* 初始化解释器 */
int interpreter_init(Interpreter *interp, const char *filename) {
    FILE *fp;
    size_t bytes_read;
    uint8_t header[16];
    
    memset(interp, 0, sizeof(Interpreter));
    
    fp = fopen(filename, "rb");
    if (!fp) {
        eprintf( "错误：无法打开文件 '%s'\n", filename);
        return -1;
    }
    
    /* 读取文件头 */
    bytes_read = fread(header, 1, 16, fp);
    if (bytes_read < 16) {
        eprintf( "错误：文件头不完整\n");
        fclose(fp);
        return -1;
    }
    
    /* 验证魔数 "LAV\0x12" */
    if (header[0] != 'L' || header[1] != 'A' || header[2] != 'V' || header[3] != 0x12) {
        eprintf( "错误：无效的 LAV 文件格式 (魔数不匹配)\n");
        fclose(fp);
        return -1;
    }
    
    /* 从文件头偏移 8 读取 RamBits 设置 (bit7=1 表示 32 位) */
    if (header[8] & 0x80) {
        RamBits = 32;
    } else {
        RamBits = 16;
    }

    /* 获取文件大小 */
    fseek(fp, 0, SEEK_END);
    interp->code_size = ftell(fp);
    fseek(fp, 0, SEEK_SET);

    /* 分配代码段内存 */
    interp->code = (uint8_t*)malloc(interp->code_size);
    if (!interp->code) {
        eprintf( "错误：内存分配失败\n");
        fclose(fp);
        return -1;
    }

    /* 读取整个文件到代码段 */
    if (fread(interp->code, 1, interp->code_size, fp) != (size_t)interp->code_size) {}
    fclose(fp);

    /* 首先分配 lRam (统一内存空间) */
    /* lRam 内存布局:
     * - 0x000000 - 0x001FFF: 保留/代码区
     * - 0x002000 - 0x00FFFF: 全局变量区 (data)
     * - 0x010000 - 0x0BFFFF: 局部变量栈 (local_bp/local_sp)
     * - 0x0C0000 - 0x0FFFFF: 表达式栈 (eval_stack)
     */
    interp->lRam_size = 0x100000;  /* 1MB，与 lvm2 的 MY_DATA_SIZE 一致 */
    interp->lRam = (uint8_t*)calloc(1, interp->lRam_size);
    if (!interp->lRam) {
        eprintf( "错误：lRam 内存分配失败\n");
        free(interp->code);
        return -1;
    }
    
    /* 将代码段复制到 lRam 开头（用于字符串常量访问）*/
    if (interp->code_size > 0 && interp->code_size < interp->lRam_size) {
        memcpy(interp->lRam, interp->code, interp->code_size);
        if (debug_mode) {
            eprintf("[init] 复制 %zu 字节代码段到 lRam[0]\n", interp->code_size);
        }
    }
    
    /* 设置数据段指针指向 lRam + 0x2000 */
    interp->data_size = (RamBits > 16) ? 0x200000 : 0x10000;  /* 2MB 或 64KB */
    if (interp->data_size > interp->lRam_size - 0x2000) {
        interp->data_size = interp->lRam_size - 0x2000;  /* 限制在 lRam 范围内 */
    }
    interp->data = interp->lRam + 0x2000;  /* 指向 lRam 中的全局变量区 */
    interp->data_start = 0x2000;
    
    /* 分配表达式栈 (映射到 lRam 的高端，确保不与 local_sp 冲突)
     * lvm2 中 eval_stack 是虚拟地址 0x1b00，但 lvm1 使用单独指针
     * 放在 lRam 高端（如 0xC0000），给 local_sp 留出足够空间
     */
    interp->eval_stack = interp->lRam + 0xC0000;  /* 表达式栈在 lRam 的 768KB 处 */
    interp->eval_top = 0;
    
    /* 初始化局部变量栈指针
     * local_sp 由字节码中的 TK_SETSP 指令设置
     * 初始值设为 0，等待 TK_SETSP 设置实际值
     */
    interp->local_bp = 0;  /* 初始为 0，在函数调用时设置 */
    interp->local_sp = 0;  /* 初始为 0，由 TK_SETSP 设置 */
    
    /* 执行所有 TK_PRESET 指令来初始化全局变量
     * TK_PRESET 格式: [TK_PRESET][addr(2/3字节)][length(2字节)][data...]
     * 这些指令通常在代码段开头，在 TK_SETSP 之前
     * 
     * 重要：必须正确解析 TK_PRESET 序列，不能简单地搜索 TK_SETSP
     * 因为 TK_PRESET 的数据中可能包含 0x3C 字节（看起来像 TK_SETSP）
     */
    uint32_t scan_ip = 0x10;  /* 从文件头后开始扫描 */
    int preset_count = 0;
    uint32_t code_start_addr = 0;  /* 记录代码段开始位置 */
    
    while (scan_ip < interp->code_size) {
        if (interp->code[scan_ip] == TK_PRESET) {
            /* 找到 TK_PRESET 指令 */
            uint32_t preset_addr;
            uint16_t preset_len;
            
            scan_ip++;  /* 跳过 TK_PRESET 操作码 */
            
            /* 读取目标地址 */
            if (RamBits > 16) {
                preset_addr = interp->code[scan_ip] | 
                              (interp->code[scan_ip+1] << 8) | 
                              (interp->code[scan_ip+2] << 16);
                scan_ip += 3;
            } else {
                preset_addr = interp->code[scan_ip] | (interp->code[scan_ip+1] << 8);
                scan_ip += 2;
            }
            
            /* 读取数据长度 */
            preset_len = interp->code[scan_ip] | (interp->code[scan_ip+1] << 8);
            scan_ip += 2;
            
            /* 复制数据到 lRam (直接使用虚拟地址) */
            /* preset_addr 是 lRam 中的虚拟地址（如 0x2000） */
            uint32_t data_offset = (preset_addr >= 0x2000) ? (preset_addr - 0x2000) : preset_addr;
            if (data_offset + preset_len <= interp->data_size) {
                memcpy(interp->data + data_offset, interp->code + scan_ip, preset_len);
                preset_count++;
                if (debug_mode) {
                    eprintf( "[TK_PRESET] 复制 %d 字节到 data[0x%x] (虚拟地址 0x%x)\n", 
                            preset_len, data_offset, preset_addr);
                    /* 打印前16字节数据内容 */
                    eprintf( "[TK_PRESET] 数据内容(前16字节): ");
                    int debug_print_len = preset_len < 16 ? preset_len : 16;
                    for (int i = 0; i < debug_print_len; i++) {
                        eprintf( "%02X ", interp->code[scan_ip + i]);
                    }
                    eprintf( "\n");
                }
            } else {
                eprintf( "[TK_PRESET] 警告：地址超出数据段范围! offset=0x%x, len=%d, size=0x%x\n",
                        data_offset, preset_len, (int)interp->data_size);
            }
            
            scan_ip += preset_len;  /* 跳过数据 */
        } else if (interp->code[scan_ip] == TK_SETSP) {
            /* 遇到真正的 TK_SETSP，说明预设数据段结束，代码段开始 */
            code_start_addr = scan_ip;
            break;
        } else {
            scan_ip++;
        }
    }
    
    if (preset_count > 0) {
        printf("已初始化 %d 个全局变量数据块\n", preset_count);
    }

    /* 查找程序入口点 (TK_SETSP 已在上面找到) */
    uint32_t main_addr;
    
    if (code_start_addr == 0) {
        eprintf( "错误：找不到 TK_SETSP 指令\n");
        free(interp->code);
        if (interp->lRam) free(interp->lRam);
        return -1;
    }
    
    /* TK_SETSP 地址参数根据 RamBits 是 2 或 3 字节
     * TK_JMP 后的跳转地址总是 3 字节 (lvm2 行为)
     */
    {
        uint32_t jmp_pos = code_start_addr + 1 + (RamBits > 16 ? 3 : 2);
        if (jmp_pos + 4 <= interp->code_size && interp->code[jmp_pos] == TK_JMP) {
            /* TK_JMP 后总是 3 字节地址 */
            main_addr = interp->code[jmp_pos + 1] | 
                        (interp->code[jmp_pos + 2] << 8) | 
                        (interp->code[jmp_pos + 3] << 16);
        } else {
            main_addr = code_start_addr;
        }
    }
    
    /* 分配栈空间 (64KB) */
    interp->stack_size = 0x10000;
    interp->stack = (int32_t*)calloc(1, interp->stack_size * sizeof(int32_t));
    if (!interp->stack) {
        eprintf( "错误：栈内存分配失败\n");
        free(interp->code);
        if (interp->lRam) free(interp->lRam);
        return -1;
    }
    
    /* 分配局部变量空间 (字节寻址) */
    interp->local_vars_size = 0x4000;  /* 16KB，支持更大的结构体数组 */
    interp->local_vars = (uint8_t*)calloc(1, interp->local_vars_size);
    if (!interp->local_vars) {
        eprintf( "错误：局部变量内存分配失败\n");
        free(interp->code);
        if (interp->lRam) free(interp->lRam);
        free(interp->stack);
        return -1;
    }
    
    /* ========== 初始化双栈架构 ========== */
    
    /* lRam 已经在前面分配了，这里只需要设置指针 */
    /* 表达式栈映射到 lRam 的高端 */
    interp->eval_stack = interp->lRam + 0x20000;
    interp->eval_top = 0;
    
    /* 初始化局部变量栈指针 */
    interp->local_bp = 0;  /* 初始为 0，在函数调用时设置 */
    interp->local_sp = 0x10000;  /* 局部变量栈起始位置 */
    
    /* 设置程序计数器 */
    interp->pLAVA = interp->code;
    interp->lPC = interp->code + code_start_addr;
    interp->RamBits = RamBits;
    
    /* ========== 初始化原有字段 (向后兼容) ========== */
    
    /* 初始化寄存器 */
    interp->ip = code_start_addr;  /* 从代码段的第一条指令开始执行 (TK_SETSP) */
    interp->sp = 0;
    interp->bp = 0;
    interp->exit_code = 0;
    interp->running = 1;
    
    /* 初始化随机数种子 */
    srand((unsigned int)time(NULL));

    gui_default_width = interp->code[9] ? (interp->code[9] << 4) : LCD_WIDTH;
    gui_default_height = interp->code[10] ? (interp->code[10] << 4) : LCD_HEIGHT;
    switch (interp->code[8] & 0x60) {
        case 0x40:
            gui_default_graph_mode = GRAPH_MODE_4BIT;
            break;
        case 0x60:
            gui_default_graph_mode = GRAPH_MODE_8BIT;
            break;
        default:
            gui_default_graph_mode = GRAPH_MODE_1BIT;
            break;
    }
    
    printf("LAV 解释器：已加载 '%s'\n", filename);
    printf("  代码大小：%zu 字节\n", interp->code_size);
    printf("  代码起始：0x%04X\n", code_start_addr);
    printf("  入口地址：0x%04X\n", main_addr);
    printf("  RamBits: %d\n", RamBits);
    if (gui_mode) {
        printf("  图形模式: %d, 屏幕: %dx%d\n",
               gui_default_graph_mode, gui_default_width, gui_default_height);
    }
    
    /* 保存 .lav 文件路径并尝试加载调试符号 */
    strncpy(current_lav_path, filename, sizeof(current_lav_path) - 1);
    current_lav_path[sizeof(current_lav_path) - 1] = '\0';
    
    if (ldb_load(filename) == 0) {
        printf("  调试符号: 已加载 .ldb 文件\n");
    }
    
    return 0;
}

/* 清理解释器 */
void interpreter_cleanup(Interpreter *interp) {
    if (interp->code) free(interp->code);
    /* data 指向 lRam 内部，不需要单独释放 */
    if (interp->stack) free(interp->stack);
    if (interp->local_vars) free(interp->local_vars);
    if (interp->lRam) free(interp->lRam);
    memset(interp, 0, sizeof(Interpreter));
}

/* 检查是否命中断点 */
int check_breakpoint(int ip) {
    for (int i = 0; i < break_count; i++) {
        if (breakpoints[i] == ip) {
            return 1;
        }
    }
    return 0;
}

/* 打印调试状态 */
void print_debug_state(Interpreter *interp) {
    printf("\n--- 调试状态 ---\n");
    printf("IP: 0x%04X  local_bp: 0x%04X  local_sp: 0x%04X  eval_top: %d\n", 
           interp->ip, interp->local_bp, interp->local_sp, interp->eval_top);
    printf("表达式栈顶: ");
    for (int i = interp->eval_top - 4; i >= 0 && i >= (int)interp->eval_top - 20; i -= 4) {
        int32_t val = *(int32_t*)(interp->eval_stack + i);
        printf("%d ", val);
    }
    printf("\n");
}

/* 运行解释器 */
int interpreter_run(Interpreter *interp) {
    int max_instructions = 100000000000;  /* 防止无限循环 */
    int count = 0;
    clock_t start_time = clock();

    printf("开始执行...\n");
    if (verbose_mode) {
        printf("[DEBUG] 调试模式已启用，将显示详细调试信息\n");
        printf("[DEBUG] 数据段大小: %zu, 局部变量: %zu, 栈大小: %zu\n",
               interp->data_size, interp->local_vars_size, interp->stack_size);
    }

    /* 单元测试模式下的上次刷新时间 */
#ifdef _WIN32
    unsigned long last_unit_test_refresh = 0;
#else
    unsigned long last_unit_test_refresh = 0;
#endif

    while (interp->running && count < max_instructions) {
        /* 断点检查 */
        if (break_count > 0 && check_breakpoint(interp->ip)) {
            printf("\n*** 断点命中 at 0x%04X ***\n", interp->ip);
            print_debug_state(interp);
            step_mode = 1;  /* 进入单步模式 */
        }
        
        /* 单步模式 */
        if (step_mode) {
            print_debug_state(interp);
            printf("按 Enter 继续，q 退出，c 继续(关闭单步): ");
            int c = getchar();
            if (c == 'q') {
                printf("用户中断\n");
                break;
            } else if (c == 'c') {
                step_mode = 0;
            }
        }
        
        if (execute_instruction(interp) < 0) {
            break;
        }
        count++;
        
        /* 单元测试模式：定期刷新单元测试信息显示 */
#ifdef USE_SDL
        if (unit_test_mode && gui_mode && gui_initialized) {
#ifdef _WIN32
            unsigned long current_time = GetTickCount();
#else
            struct timespec ts;
            clock_gettime(CLOCK_MONOTONIC, &ts);
            unsigned long current_time = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
#endif
            if (current_time - last_unit_test_refresh >= 250) {
                draw_unit_test_info();
                gui_refresh();
                last_unit_test_refresh = current_time;
            }
        }
#endif
    }
    
    if (count >= max_instructions) {
        eprintf( "警告：达到最大指令数限制，程序可能陷入无限循环\n");
    }

    clock_t end_time = clock();
    double elapsed_time = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    printf("执行结束，共执行 %d 条指令\n", count);
    if (verbose_mode) {
        printf("[DEBUG] 执行时间: %.3f 秒, 速度: %.0f 指令/秒\n",
               elapsed_time, count / elapsed_time);
        printf("[DEBUG] 最终栈状态: SP=%d, BP=%d\n", interp->sp, interp->bp);
    }

    return interp->exit_code;
}

/* 主函数 */
int main(int argc, char *argv[]) {
    Interpreter interp;
    int result;
    char *filename = NULL;
    /* 提取程序名（仅文件名，不含路径） */
    const char *prog_name = argv[0];
    const char *p = strrchr(argv[0], '/');
    if (p) prog_name = p + 1;
    p = strrchr(argv[0], '\\');
    if (p) prog_name = p + 1;

#ifdef _WIN32
    /* Windows: 初始化 Winsock (select 需要) */
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        eprintf( "WSAStartup 失败\n");
        return 1;
    }
#endif

    /* 解析命令行参数 */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-s") == 0 || strcmp(argv[i], "--step") == 0) {
            step_mode = 1;
        } else if (strcmp(argv[i], "-d") == 0 || strcmp(argv[i], "--debug") == 0) {
            debug_mode = 1;
            step_mode = 1;
        } else if (strcmp(argv[i], "-v") == 0 || strcmp(argv[i], "--verbose") == 0) {
            debug_mode = 1;  /* 只启用调试输出，不启用单步 */
            verbose_mode = 1;  /* 详细模式：显示更多调试信息 */
        } else if (strcmp(argv[i], "-g") == 0 || strcmp(argv[i], "--gui") == 0) {
            gui_mode = 1;
#ifdef USE_SDL
            printf("GUI模式已启用 (SDL2)\n");
#else
            eprintf( "警告：解释器未编译SDL支持，-g 选项无效\n");
            gui_mode = 0;
#endif
        } else if (strcmp(argv[i], "-b") == 0 || strcmp(argv[i], "--break") == 0) {
            if (i + 1 < argc) {
                int addr = (int)strtol(argv[++i], NULL, 0);
                if (break_count < 64) {
                    breakpoints[break_count++] = addr;
                    printf("设置断点: 0x%04X\n", addr);
                }
            }
        } else if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            printf("用法：%s [选项] <file.lav> [test_func]\n", prog_name);
            printf("\nLavaX 字节码解释器\n\n");
            printf("选项:\n");
            printf("  -s, --step       单步执行模式\n");
            printf("  -d, --debug      调试模式（自动启用单步）\n");
            printf("  -v, --verbose    详细输出模式（只打印调试信息，不单步）\n");
            printf("  -g, --gui        启用SDL2图形模式\n");
            printf("  -b, --break <addr>  设置断点地址（十六进制或十进制）\n");
            printf("  -h, --help       显示帮助信息\n");
            printf("\n单元测试模式:\n");
            printf("  %s <file.lav> <test_func>  # 运行指定的测试函数\n", prog_name);
            printf("  %s -g <file.lav> <test_func>  # 图形模式运行测试\n", prog_name);
            printf("\n示例:\n");
            printf("  %s test.lav              # 正常运行程序\n", prog_name);
            printf("  %s test.lav test_main    # 运行 test_main 函数\n", prog_name);
            printf("  %s -g game.lav test_ai   # 图形模式运行 AI 测试\n", prog_name);
            return 0;
        } else if (argv[i][0] != '-') {
            if (filename == NULL) {
                filename = argv[i];
            } else if (unit_test_func[0] == '\0') {
                /* 第二个非选项参数：测试函数名 */
                unit_test_mode = 1;
                strncpy(unit_test_func, argv[i], sizeof(unit_test_func) - 1);
                printf("Unit test mode: func=%s\n", unit_test_func);
            }
        }
    }
    
    if (filename == NULL) {
        printf("用法：%s [选项] <file.lav> [test_func]\n", prog_name);
        printf("使用 -h 查看帮助\n");
        return 1;
    }
    
    /* 如果是单元测试模式，记录开始时间并构建程序参数 */
    if (unit_test_mode) {
#ifdef _WIN32
        unit_test_start_time = GetTickCount();
#else
        struct timespec ts;
        clock_gettime(CLOCK_MONOTONIC, &ts);
        unit_test_start_time = ts.tv_sec * 1000 + ts.tv_nsec / 1000000;
#endif
        /* 构建传递给程序的命令行参数 */
        snprintf(lav_prog_args, sizeof(lav_prog_args), "%s", unit_test_func);
    }

    {
        const char *slash = strrchr(filename, '/');
        const char *bslash = strrchr(filename, '\\');
        const char *sep = slash;
        char dirbuf[1024];

        if (bslash && (!sep || bslash > sep)) {
            sep = bslash;
        }
        if (sep) {
            size_t dirlen = (size_t)(sep - filename);
            if (dirlen >= sizeof(dirbuf)) {
                dirlen = sizeof(dirbuf) - 1;
            }
            memcpy(dirbuf, filename, dirlen);
            dirbuf[dirlen] = '\0';
            if (dirbuf[0] != '\0') {
                chdir(dirbuf);
                filename = sep + 1;
            }
        }
    }
    
    if (interpreter_init(&interp, filename) < 0) {
        return 1;
    }
    
#ifdef USE_SDL
    /* GUI模式自动初始化窗口 */
    if (gui_mode) {
        if (gui_init(gui_default_width, gui_default_height) < 0) {
            eprintf( "图形初始化失败，回退到终端模式\n");
            gui_mode = 0;
        }
    }
#endif
    
    result = interpreter_run(&interp);
    
    interpreter_cleanup(&interp);

#ifdef USE_SDL
    if (gui_mode) {
        printf("\n按任意键关闭窗口...\n");
        SDL_Event event;
        while (1) {
            SDL_WaitEvent(&event);
            if (event.type == SDL_QUIT || event.type == SDL_KEYDOWN) break;
        }
        gui_cleanup();
    }
#endif

#ifdef _WIN32
    WSACleanup();
#endif

    return result;
}
