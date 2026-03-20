#encoding utf8

/* 颜色和调色板测试 - SetGraphMode/SetPalette/SetFgColor/SetBgColor (160x100 屏幕) */

/* 自定义调色板数据 */
char my_palette[16] = {
    255, 0, 0, 0,    /* 红色 */
    0, 255, 0, 0,    /* 绿色 */
    0, 0, 255, 0,    /* 蓝色 */
    255, 255, 0, 0   /* 黄色 */
};

void main()
{
    int i, mode, old_mode;

    ClearScreen();
    printf("颜色和调色板测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* 切换到 16 色模式 (160x100) */
    ClearScreen();
    printf("测试：16 色模式\n");
    mode = SetGraphMode(4);
    if (mode != 0) {
        printf("16 色模式 (原模式:%d)\n", mode);

        /* 显示 16 种灰度 (160x100) */
        for (i = 0; i < 16; i++) {
            SetFgColor(i);
            Block(i * 9 + 5, 30, i * 9 + 12, 55, 1);
        }

        /* 自定义调色板 (160x100) */
        SetPalette(100, 4, my_palette);

        SetFgColor(100);
        Block(10, 60, 30, 85, 1);

        SetFgColor(101);
        Block(35, 60, 55, 85, 1);

        SetFgColor(102);
        Block(60, 60, 80, 85, 1);

        SetFgColor(103);
        Block(85, 60, 105, 85, 1);

        TextOut(10, 88, "Palette", 0x81);
    } else {
        printf("不支持 16 色模式\n");
    }

    Refresh();
    getchar();

    /* 恢复原模式 */
    if (old_mode != 0) {
        SetGraphMode(old_mode);
    }

    printf("颜色测试完成!\n");
    getchar();
}
