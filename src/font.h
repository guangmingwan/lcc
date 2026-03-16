/*
 * font.h - 字体支持模块
 * 
 * 提供 ASCII 和 GB2312 中文字体支持
 */

#ifndef FONT_H
#define FONT_H

#include <stdint.h>
#include "graph_vw.h"  /* VDC 结构 */

#ifdef __cplusplus
extern "C" {
#endif

/* 字体高度 */
#define FONT_HEIGHT     16
#define FONT8_HEIGHT    8

/* 字体数据指针 */
extern const unsigned char *ascii8;     /* 8x8 ASCII 字体 */
extern const unsigned char *gbfont16;   /* 16x16 GB2312 中文字体 */

/* ============== 字体数据加载 ============== */

/* 
 * 加载字体数据
 * 从外部文件加载 GB2312 字库
 * 返回: 0 成功, -1 失败
 */
int font_load(const char *font_file);

/* 
 * 初始化字体模块
 * 使用内置 ASCII 字体
 */
void font_init(void);

/* 
 * 清理字体模块
 */
void font_cleanup(void);

/* ============== 字体数据访问 ============== */

/*
 * 获取字符的字体数据
 * c: 字符编码 (ASCII 或 GB2312)
 * font: 字体样式 (FONT_MEDIUM 等)
 * ppCharData: 输出字体数据指针
 * width: 输出字体宽度
 * height: 输出字体高度
 * 返回: 字体数据字节数
 */
int GetFontData_os(uint16_t c, int font, unsigned char **ppCharData,
                   int *width, int *height);

/*
 * 获取字体高度
 */
int GetFontHeight_os(int font);

/* ============== 字体绘制函数 ============== */

/*
 * 绘制单个字符
 * dc: 目标 VDC
 * c: 字符 (ASCII)
 * x, y: 绘制位置
 * mode: 绘图模式 (DRAW_COPY 等)
 */
void font_draw_char(VDC *dc, char c, int x, int y, int mode);

/*
 * 绘制文本字符串
 * dc: 目标 VDC
 * str: 文本字符串 (支持 GB2312 中文)
 * num: 最大字符数 (-1 表示不限制)
 * x, y: 绘制位置
 * mode: 绘图模式 (DRAW_COPY 等)
 */
void font_draw_text(VDC *dc, const char *str, int num, int x, int y, int mode);

#ifdef __cplusplus
}
#endif

#endif /* FONT_H */
