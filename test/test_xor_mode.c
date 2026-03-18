#encoding utf8

/* XOR 模式测试 - type=2 (160x100 屏幕) */

void main()
{
    ClearScreen();
    printf("XOR 模式测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* 先画一个黑色矩形 (160x100) */
    ClearScreen();
    printf("绘制黑色矩形...\n");
    Block(20, 20, 55, 45, 1);
    Refresh();
    Delay(500);

    /* 用 XOR 模式覆盖 (160x100) */
    printf("XOR 覆盖...\n");
    Block(30, 25, 55, 42, 2);
    Refresh();
    Delay(500);

    /* 再 XOR 一次恢复 (160x100) */
    printf("再次 XOR 恢复...\n");
    Block(30, 25, 55, 42, 2);
    Refresh();
    Delay(500);

    printf("XOR 模式测试完成!\n");
    getchar();
}
