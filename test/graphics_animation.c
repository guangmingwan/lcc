#encoding utf8

/* 动画演示 - 弹跳球 (160x100 屏幕) */

void main()
{
    int i, x, y;

    ClearScreen();
    printf("弹跳球动画测试\n");
    printf("按任意键开始...\n");
    getchar();

    x = 10;
    y = 50;

    for (i = 0; i < 60; i++) {
        ClearScreen();

        /* 弹跳球 (160x100) */
        Circle(x, y, 8, 1, 1);

        /* 轨迹线 (160x100) */
        Line(5, 70, 135, 70, 1);

        Refresh();

        /* 简单弹跳 */
        x = x + 2;
        if (x > 125) x = 10;
        y = 50 + (int)(Sin(i * 10) / 30);

        Delay(30);
    }

    ClearScreen();
    printf("动画测试完成!\n");
    getchar();
}
