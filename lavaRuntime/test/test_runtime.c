/**
 * @file test_runtime.c
 * @brief Lava Runtime 独立测试程序
 *
 * 验证 Runtime 可以脱离虚拟机独立运行。
 */

#include <stdio.h>
#include <stdlib.h>
#include "lava_rt.h"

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

static int save_bmp(VDC *dc, const char *filename)
{
    FILE *fp = fopen(filename, "wb");
    if (!fp) {
        fprintf(stderr, "Failed to open %s for writing\n", filename);
        return -1;
    }

    {
        int width = dc->width;
        int height = dc->height;
        int row_size = width * 4;
        int pad_size = (4 - (row_size % 4)) % 4;
        int file_size = 54 + (row_size + pad_size) * height;
        unsigned char pad[4] = {0};
        int y;
        BMPFILEHEADER file_header = {0};
        BMPINFOHEADER info_header = {0};

        file_header.bfType = 0x4D42;
        file_header.bfSize = file_size;
        file_header.bfOffBits = 54;

        info_header.biSize = 40;
        info_header.biWidth = width;
        info_header.biHeight = -height;
        info_header.biPlanes = 1;
        info_header.biBitCount = 32;
        info_header.biCompression = 0;
        info_header.biSizeImage = (row_size + pad_size) * height;

        fwrite(&file_header, sizeof(file_header), 1, fp);
        fwrite(&info_header, sizeof(info_header), 1, fp);

        for (y = 0; y < height; y++) {
            fwrite(&dc->mem[y * width], row_size, 1, fp);
            fwrite(pad, pad_size, 1, fp);
        }

        printf("Saved: %s (%dx%d)\n", filename, width, height);
    }

    fclose(fp);
    return 0;
}

int main(int argc, char *argv[])
{
    LavaRuntime *rt;
    VDC *screen;

    (void)argc;
    (void)argv;
    //独立测试
    printf("=== Lava Runtime \xB6\xC0\xC1\xA2\xB2\xE2\xCA\xD4 ===\n\n");

    rt = lrt_create(320, 240, NULL);
    if (!rt) {
        fprintf(stderr, "Failed to create runtime\n");
        return 1;
    }
    printf("Runtime created: 320x240\n");

    screen = lrt_get_screen(rt);
    if (!screen) {
        fprintf(stderr, "Failed to get screen VDC\n");
        lrt_destroy(rt);
        return 1;
    }

    printf("\nTest 1: Setting palette...\n");
    lrt_set_palette(rt, 0,   0,   0,   0);
    lrt_set_palette(rt, 1, 255, 255, 255);
    lrt_set_palette(rt, 2, 255,   0,   0);
    lrt_set_palette(rt, 3,   0, 255,   0);
    lrt_set_palette(rt, 4,   0,   0, 255);
    lrt_set_palette(rt, 5, 255, 255,   0);

    printf("Test 2: Clearing screen...\n");
    lrt_set_bgcolor(rt, 0);
    lrt_clear_screen();

    printf("Test 3: Drawing shapes...\n");
    lrt_set_fgcolor(rt, 1);
    lrt_box(10, 10, 309, 229, 0, 1);

    lrt_set_fgcolor(rt, 2);
    lrt_box(20, 20, 100, 80, 1, 1);

    lrt_set_fgcolor(rt, 3);
    lrt_circle(200, 60, 40, 1, 1);

    lrt_set_fgcolor(rt, 4);
    lrt_ellipse(60, 180, 40, 25, 0, 1);

    lrt_set_fgcolor(rt, 5);
    lrt_line(120, 100, 280, 200, 1);

    printf("Test 4: XOR mode drawing...\n");
    lrt_line(120, 200, 280, 100, 2);

    printf("Test 5: Text output...\n");
    lrt_set_fgcolor(rt, 1);
    lrt_textout(20, 20, "Hello Runtime!", 0);

    printf("Test 6: Chinese text...\n");
    lrt_set_fgcolor(rt, 5);
    lrt_textout(20, 50, "中文测试", 0);

    printf("Test 7: Mixed text...\n");
    lrt_set_fgcolor(rt, 3);
    lrt_textout(20, 80, "ABC中文XYZ", 0);

    printf("Test 8: More text...\n");
    lrt_set_fgcolor(rt, 2);
    lrt_textout(20, 110, "Font Test 123", 0);
    lrt_set_fgcolor(rt, 4);
    lrt_textout(20, 140, "你好世界", 0);

    printf("\nSaving result to test_output.bmp...\n");
    if (save_bmp(screen, "test_output.bmp") == 0) {
        printf("Test completed successfully!\n");
    } else {
        printf("Test completed (BMP save failed)\n");
    }

    lrt_destroy(rt);
    printf("\nRuntime destroyed.\n");

    return 0;
}
