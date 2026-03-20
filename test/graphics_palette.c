#encoding utf8

/* 调色板和颜色测试 (160x100 屏幕) */

void main()
{
    int i, mode, old_mode;
    char palette[12];

    ClearScreen();
    printf("测试 1: 图形模式\n");

    old_mode = SetGraphMode(0);
    printf("当前图形模式：%d\n", old_mode);
    printf("(1=2 色，4=16 色，8=256 色)\n");
    printf("按任意键继续...\n");
    getchar();

    /* 测试 2: 16 色模式 (160x100) */
    ClearScreen();
    printf("测试 2: 16 色模式\n");

    mode = SetGraphMode(4);
    if (mode != 0) {
        printf("切换到 16 色模式\n");
        printf("原模式：%d\n", mode);
    } else {
        printf("不支持 16 色模式\n");
    }
    getchar();

    /* 测试 3: 前景色/背景色 (160x100) */
    ClearScreen();
    printf("测试 3: 前景色/背景色\n");

    SetBgColor(12);
    SetFgColor(2);

    ClearScreen();

    /* 画一些图形 (160x100) */
    Block(10, 10, 35, 35, 1);
    Box(45, 10, 70, 35, 0, 1);
    Circle(95, 22, 12, 1, 1);

    Refresh();
    getchar();

    /* 测试 4: 颜色渐变 (160x100) */
    ClearScreen();
    printf("测试 4: 颜色渐变\n");

    for (i = 0; i < 16; i++) {
        SetFgColor(i);
        Block(i * 9 + 5, 40, i * 9 + 12, 70, 1);
    }

    Refresh();
    getchar();

    /* 测试 5: 自定义调色板 (160x100) */
    ClearScreen();
    printf("测试 5: 自定义调色板\n");

    /* 设置 3 个自定义颜色 */
    palette[0] = 255; palette[1] = 0;   palette[2] = 0;   palette[3] = 0;   /* 红色 */
    palette[4] = 0;   palette[5] = 255; palette[6] = 0;   palette[7] = 0;   /* 绿色 */
    palette[8] = 0;   palette[9] = 0;   palette[10] = 255; palette[11] = 0;  /* 蓝色 */

    SetPalette(200, 3, palette);

    SetFgColor(200);
    Block(10, 10, 35, 35, 1);

    SetFgColor(201);
    Block(45, 10, 70, 35, 1);

    SetFgColor(202);
    Block(80, 10, 105, 35, 1);

    Refresh();
    getchar();

    /* 恢复原模式 */
    if (old_mode != 0) {
        SetGraphMode(old_mode);
    }

    printf("调色板测试完成!\n");
    getchar();
}
