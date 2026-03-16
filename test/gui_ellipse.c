#encoding utf8

/* 椭圆绘制测试 - Ellipse() 函数全面测试 */

void main()
{
    int i, cx, cy;

    ClearScreen();
    printf("椭圆绘制测试\n");
    printf("按任意键继续...\n");
    getchar();

    /* 测试1: 不同大小的空心椭圆 */
    ClearScreen();
    printf("测试1: 不同大小空心椭圆\n");

    Ellipse(50, 50, 40, 25, 0, 1);  /* 横椭圆 */
    Ellipse(130, 50, 25, 40, 0, 1); /* 竖椭圆 */
    Ellipse(90, 110, 35, 35, 0, 1); /* 圆形(特殊椭圆) */

    Refresh();
    getchar();

    /* 测试2: 不同大小的填充椭圆 */
    ClearScreen();
    printf("测试2: 不同大小填充椭圆\n");

    Ellipse(50, 50, 35, 20, 1, 1);  /* 填充横椭圆 */
    Ellipse(130, 50, 20, 35, 1, 1); /* 填充竖椭圆 */
    Ellipse(90, 110, 28, 28, 1, 1); /* 填充圆形 */

    Refresh();
    getchar();

    /* 测试3: 椭圆嵌套 */
    ClearScreen();
    printf("测试3: 椭圆嵌套\n");

    cx = 90;
    cy = 65;
    for (i = 5; i <= 40; i = i + 8) {
        Ellipse(cx, cy, i, i * 3 / 4, 0, 1);
    }

    Refresh();
    getchar();

    /* 测试4: 椭圆重叠效果 */
    ClearScreen();
    printf("测试4: 椭圆重叠\n");

    Ellipse(60, 65, 50, 35, 1, 1);
    Ellipse(120, 65, 50, 35, 1, 1);
    Ellipse(90, 100, 35, 50, 1, 1);

    Refresh();
    getchar();

    /* 测试5: type=2 XOR 模式 */
    ClearScreen();
    printf("测试5: XOR 模式椭圆\n");

    /* 先画填充椭圆 */
    Ellipse(60, 65, 40, 30, 1, 1);
    Refresh();
    Delay(500);

    /* XOR 模式叠加 */
    Ellipse(120, 65, 40, 30, 1, 2);
    Refresh();
    Delay(500);

    /* 再 XOR 一次恢复 */
    Ellipse(120, 65, 40, 30, 1, 2);
    Refresh();

    getchar();

    /* 测试6: 极端椭圆 */
    ClearScreen();
    printf("测试6: 极端椭圆\n");

    Ellipse(50, 40, 50, 8, 0, 1);   /* 扁椭圆 */
    Ellipse(130, 40, 12, 40, 0, 1); /* 窄椭圆 */
    Ellipse(90, 110, 45, 6, 1, 1);  /* 填充扁椭圆 */

    Refresh();
    getchar();

    /* 测试7: 动画椭圆 */
    ClearScreen();
    printf("测试7: 动画椭圆\n");

    for (i = 10; i <= 40; i = i + 2) {
        ClearScreen();
        Ellipse(90, 80, i, i * 2 / 3, 1, 1);
        Ellipse(90, 80, i + 4, i * 2 / 3 + 2, 0, 1);
        Refresh();
        Delay(50);
    }

    getchar();

    printf("椭圆测试完成!\n");
    getchar();
}
