/**
 * @file test_runtime.c
 * @brief Lava Runtime 独立测试程序
 * 
 * 验证 Runtime 可脱离虚拟机独立运行
 */

#include <stdio.h>
#include <stdlib.h>
#include "lava_rt.h"

/* 简单的 BMP 文件头结构 */
#pragma pack(push, 1)
typedef struct {
    unsigned short bfType;
    unsigned int bfSize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffBits;
} BMPFILEHEADER;

typedef struct {
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
} BMPINFOHEADER;
#pragma pack(pop)

/**
 * @brief 保存 VDC 内容为 BMP 文件
 */
int save_bmp(VDC *dc, const char *filename)
{
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Failed to open %s for writing\n", filename);
        return -1;
    }
    
    int width = dc->width;
    int height = dc->height;
    int row_size = width * 4;  /* BGRA = 4 bytes per pixel */
    int pad_size = (4 - (row_size % 4)) % 4;
    int file_size = 54 + (row_size + pad_size) * height;
    
    /* 文件头 */
    BMPFILEHEADER file_header = {0};
    file_header.bfType = 0x4D42;  /* "BM" */
    file_header.bfSize = file_size;
    file_header.bfOffBits = 54;
    
    /* 信息头 */
    BMPINFOHEADER info_header = {0};
    info_header.biSize = 40;
    info_header.biWidth = width;
    info_header.biHeight = -height;  /* 负数表示从上到下存储 */
    info_header.biPlanes = 1;
    info_header.biBitCount = 32;
    info_header.biCompression = 0;
    info_header.biSizeImage = (row_size + pad_size) * height;
    
    fwrite(&file_header, sizeof(file_header), 1, fp);
    fwrite(&info_header, sizeof(info_header), 1, fp);
    
    /* 像素数据（biHeight 为负，从上到下存储）
     * VDC 存储格式: BGRA (位0-7=B, 位8-15=G, 位16-23=R, 位24-31=A)
     * BMP 32位格式: 也是 BGRA，直接写入即可 */
    unsigned char pad[4] = {0};
    for (int y = 0; y < height; y++) {
        fwrite(&dc->mem[y * width], row_size, 1, fp);
        fwrite(pad, pad_size, 1, fp);
    }
    
    fclose(fp);
    printf("Saved: %s (%dx%d)\n", filename, width, height);
    return 0;
}

int main(int argc, char *argv[])
{
    printf("=== Lava Runtime 独立测试 ===\n\n");
    
    /* 创建运行时上下文 */
    LavaRuntime *rt = lrt_create(320, 240, NULL);
    if (!rt) {
        fprintf(stderr, "Failed to create runtime\n");
        return 1;
    }
    printf("Runtime created: 320x240\n");
    
    /* 获取屏幕 VDC */
    VDC *screen = lrt_get_screen(rt);
    if (!screen) {
        fprintf(stderr, "Failed to get screen VDC\n");
        lrt_destroy(rt);
        return 1;
    }
    
    /* 测试 1: 设置调色板 */
    printf("\nTest 1: Setting palette...\n");
    lrt_set_palette(rt, 0,   0,   0,   0);    /* 黑色 */
    lrt_set_palette(rt, 1, 255, 255, 255);    /* 白色 */
    lrt_set_palette(rt, 2, 255,   0,   0);    /* 红色 */
    lrt_set_palette(rt, 3,   0, 255,   0);    /* 绿色 */
    lrt_set_palette(rt, 4,   0,   0, 255);    /* 蓝色 */
    lrt_set_palette(rt, 5, 255, 255,   0);    /* 黄色 */
    
    /* 测试 2: 清屏 */
    printf("Test 2: Clearing screen...\n");
    lrt_set_bgcolor(rt, 0);  /* 黑色背景 */
    lrt_clear_screen();
    
    /* 测试 3: 绘制图形 */
    printf("Test 3: Drawing shapes...\n");
    
    /* 白色边框 */
    lrt_set_fgcolor(rt, 1);
    lrt_box(10, 10, 309, 229, 0, 1);
    
    /* 红色实心矩形 */
    lrt_set_fgcolor(rt, 2);
    lrt_box(20, 20, 100, 80, 1, 1);
    
    /* 绿色实心圆 */
    lrt_set_fgcolor(rt, 3);
    lrt_circle(200, 60, 40, 1, 1);
    
    /* 蓝色边框椭圆 */
    lrt_set_fgcolor(rt, 4);
    lrt_ellipse(60, 180, 40, 25, 0, 1);
    
    /* 黄色线段 */
    lrt_set_fgcolor(rt, 5);
    lrt_line(120, 100, 280, 200, 1);
    
    /* 测试 4: XOR 模式绘制 */
    printf("Test 4: XOR mode drawing...\n");
    lrt_line(120, 200, 280, 100, 2);  /* XOR 模式 */
    
    /* 测试 5: 文本输出 */
    printf("Test 5: Text output...\n");
    lrt_set_fgcolor(rt, 1);  /* 白色文字 */
    lrt_textout(20, 20, "Hello Runtime!", 0);
    
    /* 测试 6: 中文输出 (GBK编码) */
    printf("Test 6: Chinese text (GBK)...\n");
    lrt_set_fgcolor(rt, 5);  /* 黄色 */
    /* GBK编码的中文: "中文测试" = \xD6\xD0\xCE\xC4\xB2\xE2\xCA\xD4 */
    lrt_textout(20, 50, "\xD6\xD0\xCE\xC4\xB2\xE2\xCA\xD4", 0);
    
    /* 测试 7: 混合文本 */
    printf("Test 7: Mixed text...\n");
    lrt_set_fgcolor(rt, 3);  /* 绿色 */
    lrt_textout(20, 80, "ABC\xD6\xD0\xCE\xC4""XYZ", 0);  /* ABC中文XYZ */
    
    /* 测试 8: 不同位置的文字 */
    lrt_set_fgcolor(rt, 2);  /* 红色 */
    lrt_textout(20, 110, "Font Test 123", 0);
    lrt_set_fgcolor(rt, 4);  /* 蓝色 */
    lrt_textout(20, 140, "\xC4\xFA\xBA\xC3\xCA\xC0\xBD\xE7", 0);  /* 您好世界 */
    
    /* 保存为 BMP 文件 */
    printf("\nSaving result to test_output.bmp...\n");
    if (save_bmp(screen, "test_output.bmp") == 0) {
        printf("Test completed successfully!\n");
    } else {
        printf("Test completed (BMP save failed)\n");
    }
    
    /* 清理 */
    lrt_destroy(rt);
    printf("\nRuntime destroyed.\n");
    
    return 0;
}
