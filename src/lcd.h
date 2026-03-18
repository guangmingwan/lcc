/*
 * lcd.h - LCD 屏幕管理模块
 * 
 * 从 Lvm-linux 移植，提供:
 * - 调色板系统 (2色/16色/256色)
 * - 屏幕缓冲区管理
 * - 缩放算法 (ScaleX/Scale2X/Scale4X)
 */

#ifndef LCD_H
#define LCD_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* 默认屏幕尺寸 */
#define LCD_WIDTH       160
#define LCD_HEIGHT      80

/* 图形模式 */
enum {
    GRAPH_MODE_1BIT = 1,    /* 单色模式 */
    GRAPH_MODE_4BIT = 4,    /* 16色模式 */
    GRAPH_MODE_8BIT = 8     /* 256色模式 */
};

/* ============== 屏幕缓冲区 ============== */

/* 获取屏幕缓冲区指针 */
uint8_t* lcd_get_buffer(void);

/* 获取屏幕宽度 */
int lcd_get_width(void);

/* 获取屏幕高度 */
int lcd_get_height(void);

/* 设置屏幕尺寸 */
void lcd_set_size(int width, int height);

/* 清除屏幕 */
void lcd_clear(void);

/* ============== 调色板 ============== */

/* 设置2色调色板 */
void lcd_palette_2(void);

/* 设置16色调色板 */
void lcd_palette_16(void);

/* 设置256色调色板 */
void lcd_palette_256(void);

/* 根据图形模式设置调色板 */
void lcd_set_palette(void);

/* 自定义调色板 */
void lcd_set_custom_palette(uint8_t from, int num, uint8_t *addr);

/* 获取调色板颜色 */
uint32_t lcd_get_palette_color(int index);

/* 设置调色板颜色 */
void lcd_set_palette_color(int index, uint8_t r, uint8_t g, uint8_t b);

/* ============== 颜色转换 ============== */

/* 将调色板索引转换为 RGB 颜色 */
uint32_t lcd_index_to_color(uint8_t index);

/* ============== 缩放 ============== */

/* 设置缩放倍数 */
void lcd_set_zoom(int zoom);

/* 获取缩放倍数 */
int lcd_get_zoom(void);

/* 设置网格模式 */
void lcd_set_grid(int use_grid);

/* ============== 初始化 ============== */

/* 初始化 LCD 模块 */
void lcd_init(void);

/* 清理 LCD 模块 */
void lcd_cleanup(void);

#ifdef __cplusplus
}
#endif

#endif /* LCD_H */
