#encoding utf8

/* 调色板和颜色测试 - SetGraphMode/SetPalette/SetFgColor/SetBgColor */

void main()
{
    int i, mode, old_mode;
    char palette[12];  /* 3 colors * 4 bytes */

    /* 测试1: 获取当前图形模式 */
    ClearScreen();
    printf("测试1: 图形模式\n");

    old_mode = SetGraphMode(0);  /* 获取当前模式 */
    printf("当前图形模式: %d\n", old_mode);
    printf("(1=2色, 4=16色, 8=256色)\n");
    printf("按任意键继续...\n");
    getchar();

    /* 测试2: 16色模式 */
    ClearScreen();
    printf("测试2: 16色灰度模式\n");

    mode = SetGraphMode(4);  /* 16色模式 */
    if (mode != 0) {
        printf("切换到16色模式\n");
        printf("原模式: %d\n", mode);
    } else {
        printf("不支持16色模式\n");
    }
    getchar();

    /* 测试3: 设置前景色和背景色 */
    ClearScreen();
    printf("测试3: 前景色/背景色\n");

    /* 设置背景色为浅灰 */
    SetBgColor(12);  /* 16色模式: 0-15 */
    /* 设置前景色为深灰 */
    SetFgColor(2);

    ClearScreen();  /* 用新背景色清屏 */

    /* 画一些图形测试颜色 */
    Block(10, 10, 40, 40, 1);   /* 用前景色画实心矩形 */
    Box(50, 10, 80, 40, 0, 1);  /* 空心矩形 */
    Circle(105, 25, 16, 1, 1);  /* 填充圆 */

    Refresh();
    getchar();

    /* 测试4: 不同颜色组合 */
    ClearScreen();
    printf("测试4: 颜色渐变\n");

    for (i = 0; i < 16; i++) {
        SetFgColor(i);
        Block(i * 11 + 5, 40, i * 11 + 14, 80, 1);
    }

    Refresh();
    getchar();

    /* 测试5: 自定义调色板 */
    ClearScreen();
    printf("测试5: 自定义调色板\n");

    /* 设置3个自定义颜色 (RGB格式) */
    palette[0] = 255; palette[1] = 0;   palette[2] = 0;   palette[3] = 0;   /* 红色 */
    palette[4] = 0;   palette[5] = 255; palette[6] = 0;   palette[7] = 0;   /* 绿色 */
    palette[8] = 0;   palette[9] = 0;   palette[10] = 255; palette[11] = 0;  /* 蓝色 */

    SetPalette(200, 3, palette);  /* 从索引200开始设置3个颜色 */

    SetFgColor(200);
    Block(10, 10, 55, 55, 1);

    SetFgColor(201);
    Block(65, 10, 110, 55, 1);

    SetFgColor(202);
    Block(120, 10, 165, 55, 1);

    Refresh();
    getchar();

    /* 测试6: 256色模式 (如果支持) */
    ClearScreen();
    printf("测试6: 256色模式\n");

    mode = SetGraphMode(8);  /* 256色模式 */
    if (mode != 0) {
        printf("切换到256色模式\n");

        /* 显示256色调色板 */
        for (i = 0; i < 256; i++) {
            SetFgColor(i);
            Block((i % 26) * 5 + 10, (i / 26) * 5 + 25,
                  (i % 26) * 5 + 14, (i / 26) * 5 + 29, 1);
        }
        Refresh();
    } else {
        printf("不支持256色模式\n");
    }
    getchar();

    /* 恢复原模式 */
    if (old_mode != 0) {
        SetGraphMode(old_mode);
    }

    printf("调色板测试完成!\n");
    getchar();
}
