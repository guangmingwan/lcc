/*
 * lcd.c - LCD 屏幕管理模块实现
 * 
 * 从 Lvm-linux 移植，提供调色板和缩放功能
 */

#include "lcd.h"
#include <stdlib.h>
#include <string.h>

/* ============== 内部状态 ============== */

static int screen_width = LCD_WIDTH;
static int screen_height = LCD_HEIGHT;
static uint8_t *screen_buffer = NULL;

/* 调色板 (256 * 3 bytes for RGB) */
static uint8_t palette[256 * 3];
static uint32_t palette32[256];  /* 32位颜色缓存 */
static int palette_changed = 1;

/* 图形模式 */
static int graph_mode = GRAPH_MODE_4BIT;

/* 缩放设置 */
static int zoom = 2;
static int use_grid = 1;

/* 系统预设调色板 */
static const uint8_t sys_palette[] = {
    /* KEY 调色 (索引0-1) */
    0x00, 0x00, 0x00,  /* 0: 黑色 */
    0xbf, 0xbf, 0xbf,  /* 1: 浅灰 */
    /* MESS 调色 (索引2-3) */
    0x00, 0x00, 0x00,  /* 2: 黑色 */
    0x00, 0xff, 0x00,  /* 3: 绿色 */
    /* 黑绿2色 (索引4-5) */
    0xad, 0xc1, 0xad,  /* 4: 浅绿 */
    0x00, 0x00, 0x00,  /* 5: 黑色 */
    /* 黑白2色 (索引6-7) */
    0xff, 0xff, 0xff,  /* 6: 白色 */
    0x00, 0x00, 0x00   /* 7: 黑色 */
};

/* 灰度级别表 */
static const uint8_t lv9[] = {0, 0x20, 0x40, 0x60, 0x80, 0xa0, 0xc0, 0xe0, 0xff};
static const uint8_t lv5[] = {0, 0x40, 0x80, 0xc0, 0xff};

/* ============== 屏幕缓冲区 ============== */

uint8_t* lcd_get_buffer(void)
{
    return screen_buffer;
}

int lcd_get_width(void)
{
    return screen_width;
}

int lcd_get_height(void)
{
    return screen_height;
}

void lcd_set_size(int width, int height)
{
    screen_width = width;
    screen_height = height;
    
    /* 重新分配缓冲区 */
    if (screen_buffer) {
        free(screen_buffer);
    }
    screen_buffer = (uint8_t*)calloc(LCD_WIDTH * LCD_HEIGHT, 1);
}

void lcd_clear(void)
{
    if (screen_buffer) {
        memset(screen_buffer, (graph_mode == GRAPH_MODE_8BIT) ? 0 : 255,
               LCD_WIDTH * LCD_HEIGHT);
    }
}

/* ============== 调色板 ============== */

/* 更新32位颜色缓存 */
static void calc_palette(void)
{
    int i, k;
    
    palette_changed = 0;
    k = 0;
    for (i = 0; i < 256; i++) {
        palette32[i] = (uint32_t)(
            palette[k] |           /* B */
            (palette[k + 1] << 8) |  /* G */
            (palette[k + 2] << 16) | /* R */
            0xFF000000              /* A */
        );
        k += 3;
    }
}

void lcd_palette_2(void)
{
    /* 黑白或黑绿 */
    palette[254 * 3] = palette[254 * 3 + 1] = palette[254 * 3 + 2] = 0;
    palette[255 * 3] = palette[255 * 3 + 1] = palette[255 * 3 + 2] = 0;
    
    /* 默认使用黑绿 */
    memcpy(palette, sys_palette + 12, 6);
    
    palette[2 * 3] = sys_palette[12] / 2;
    palette[2 * 3 + 1] = sys_palette[13] / 2;
    palette[2 * 3 + 2] = sys_palette[14] / 2;
    
    palette_changed = 1;
}

void lcd_palette_16(void)
{
    int i;
    
    palette[254 * 3] = palette[254 * 3 + 1] = palette[254 * 3 + 2] = 0;
    palette[255 * 3] = palette[255 * 3 + 1] = palette[255 * 3 + 2] = 0;
    
    /* 16级灰度 */
    for (i = 0; i < 16; i++) {
        palette[i * 3] = palette[i * 3 + 1] = palette[i * 3 + 2] = (15 - i) * 0x11;
    }
    
    palette_changed = 1;
}

void lcd_palette_256(void)
{
    int i;
    
    palette[0] = palette[1] = palette[2] = 0;
    palette[254 * 3] = palette[254 * 3 + 1] = palette[254 * 3 + 2] = 0;
    palette[255 * 3] = palette[255 * 3 + 1] = palette[255 * 3 + 2] = 255;
    
    /* 256色调色板 (5-5-5 格式变种) */
    for (i = 0; i < 225; i++) {
        palette[(i + 16) * 3] = lv5[(i / 5) % 5];      /* R */
        palette[(i + 16) * 3 + 1] = lv9[i / 25];       /* G */
        palette[(i + 16) * 3 + 2] = lv5[i % 5];        /* B */
    }
    
    palette_changed = 1;
}

void lcd_set_palette(void)
{
    palette[255 * 3] = palette[255 * 3 + 1] = palette[255 * 3 + 2] = 0;
    
    switch (graph_mode) {
        case GRAPH_MODE_4BIT:
            lcd_palette_16();
            break;
        case GRAPH_MODE_8BIT:
            lcd_palette_256();
            break;
        default:
            lcd_palette_2();
            break;
    }
}

void lcd_set_custom_palette(uint8_t from, int num, uint8_t *addr)
{
    int i;
    uint8_t R, G, B;
    
    for (i = from; i < from + num; i++) {
        R = *addr++;
        G = *addr++;
        B = *addr++;
        addr++;  /* 跳过保留字节 */
        
        palette[i * 3] = B;
        palette[i * 3 + 1] = G;
        palette[i * 3 + 2] = R;
    }
    
    palette_changed = 1;
}

uint32_t lcd_get_palette_color(int index)
{
    if (palette_changed) {
        calc_palette();
    }
    if (index >= 0 && index < 256) {
        return palette32[index];
    }
    return 0;
}

void lcd_set_palette_color(int index, uint8_t r, uint8_t g, uint8_t b)
{
    if (index >= 0 && index < 256) {
        palette[index * 3] = b;
        palette[index * 3 + 1] = g;
        palette[index * 3 + 2] = r;
        palette_changed = 1;
    }
}

/* ============== 颜色转换 ============== */

uint32_t lcd_index_to_color(uint8_t index)
{
    return lcd_get_palette_color(index);
}

/* ============== 缩放 ============== */

void lcd_set_zoom(int z)
{
    zoom = z;
}

int lcd_get_zoom(void)
{
    return zoom;
}

void lcd_set_grid(int grid)
{
    use_grid = grid;
}

/* ============== 初始化 ============== */

void lcd_init(void)
{
    screen_buffer = (uint8_t*)calloc(LCD_WIDTH * LCD_HEIGHT, 1);
    lcd_set_palette();
}

void lcd_cleanup(void)
{
    if (screen_buffer) {
        free(screen_buffer);
        screen_buffer = NULL;
    }
}
