#encoding utf8

/* 基本图形测试 - Block/Box/Line (160x100 屏幕) */

void main()
{
    ClearScreen();
    printf("基本图形测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* Block - 实心矩形 (160x100) */
    ClearScreen();
    printf("测试：Block\n");
    Block(10, 10, 35, 30, 1);
    Refresh();
    getchar();

    /* Box - 空心矩形 (160x100) */
    ClearScreen();
    printf("测试：Box\n");
    Box(45, 10, 70, 30, 0, 1);
    Box(80, 10, 110, 30, 1, 1);
    Refresh();
    getchar();

    /* Line - 直线 (160x100) */
    ClearScreen();
    printf("测试：Line\n");
    Line(10, 40, 100, 40, 1);
    Line(10, 40, 10, 75, 1);
    Refresh();
    getchar();

    printf("基本图形测试完成!\n");
    getchar();
}
