#encoding utf8

/* 绘图模式测试 - type=0/1/2 (背景色/前景色/XOR) (160x100 屏幕) */

void main()
{
    int i;

    ClearScreen();
    printf("绘图模式测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* type=0 白色/背景色 (160x100) */
    ClearScreen();
    printf("测试：type=0 背景色\n");
    Block(5, 15, 40, 40, 0);
    TextOut(8, 45, "type=0", 0x81);
    Refresh();
    getchar();

    /* type=1 黑色/前景色 (160x100) */
    ClearScreen();
    printf("测试：type=1 前景色\n");
    Block(50, 15, 85, 40, 1);
    TextOut(53, 45, "type=1", 0x81);
    Refresh();
    getchar();

    /* type=2 XOR/取反 (160x100) */
    ClearScreen();
    printf("测试：type=2 XOR\n");
    Block(95, 15, 145, 40, 1);  /* 先画黑色 */
    Block(105, 20, 140, 38, 2);  /* XOR */
    TextOut(100, 45, "type=2", 0x81);
    Refresh();
    getchar();

    /* XOR 动画演示 (160x100) */
    ClearScreen();
    printf("XOR 动画演示...\n");
    for (i = 0; i < 10; i++) {
        Block(30, 55, 110, 90, 1);
        Refresh();
        Delay(200);

        Block(30, 55, 110, 90, 2);
        Refresh();
        Delay(200);
    }

    getchar();

    printf("绘图模式测试完成!\n");
    getchar();
}
