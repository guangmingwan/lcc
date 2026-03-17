#encoding utf8

/* 圆和点测试 - Circle/Point (160x100 屏幕) */

void main()
{
    int i;

    ClearScreen();
    printf("圆和点测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* Circle - 圆 (160x100) */
    ClearScreen();
    printf("测试：Circle\n");
    Circle(30, 40, 12, 0, 1);
    Circle(65, 40, 8, 1, 1);
    Refresh();
    getchar();

    /* Point - 点 (160x100) */
    ClearScreen();
    printf("测试：Point\n");
    for (i = 0; i < 12; i++) {
        Point(85 + i, 35 + i, 1);
    }
    Refresh();
    getchar();

    printf("圆和点测试完成!\n");
    getchar();
}
