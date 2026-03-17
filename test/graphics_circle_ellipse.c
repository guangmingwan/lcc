#encoding utf8

/* 圆和椭圆测试 - Circle/Ellipse/Rectangle (160x100 屏幕) */

void main()
{
    ClearScreen();
    printf("圆和椭圆测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* Circle - 圆 (160x100) */
    ClearScreen();
    printf("测试：Circle\n");
    Circle(35, 35, 18, 0, 1);   /* 空心圆 */
    Circle(35, 35, 12, 1, 1);   /* 填充圆 */
    TextOut(15, 58, "Circle", 0x81);
    Refresh();
    getchar();

    /* Ellipse - 椭圆 (160x100) */
    ClearScreen();
    printf("测试：Ellipse\n");
    Ellipse(100, 35, 25, 15, 0, 1);  /* 空心横椭圆 */
    Ellipse(100, 35, 18, 10, 1, 1);  /* 填充椭圆 */
    TextOut(75, 55, "Ellipse", 0x81);
    Refresh();
    getchar();

    /* Rectangle - 空心矩形 (160x100) */
    ClearScreen();
    printf("测试：Rectangle\n");
    Rectangle(10, 65, 100, 95, 1);
    TextOut(40, 78, "Rectangle", 0x81);
    Refresh();
    getchar();

    printf("圆和椭圆测试完成!\n");
    getchar();
}
