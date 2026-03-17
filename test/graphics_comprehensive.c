#encoding utf8

/* 综合图形测试 - 所有图形函数 (160x100 屏幕) */

void main()
{
    int i;

    ClearScreen();
    printf("综合图形测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* 测试 1: 基本绘图 (160x100) */
    ClearScreen();
    printf("测试 1: 基本绘图\n");

    /* Point - 点 */
    for (i = 0; i < 50; i++) {
        Point(i + 5, 18, 1);
    }
    TextOut(5, 23, "Point", 0x81);

    /* Line - 线 */
    Line(5, 32, 70, 32, 1);
    Line(5, 32, 5, 58, 1);
    Line(5, 58, 70, 32, 1);
    TextOut(75, 40, "Line", 0x81);

    /* Box - 空心矩形 */
    Box(85, 18, 135, 42, 0, 1);
    TextOut(90, 47, "Box", 0x81);

    /* Block - 实心矩形 */
    Block(85, 52, 135, 80, 1);
    TextOut(90, 83, "Block", 0x81);

    Refresh();
    getchar();

    /* 测试 2: 圆和椭圆 (160x100) */
    ClearScreen();
    printf("测试 2: 圆和椭圆\n");

    /* Circle - 圆 */
    Circle(35, 38, 18, 0, 1);
    Circle(35, 38, 12, 1, 1);
    TextOut(15, 60, "Circle", 0x81);

    /* Ellipse - 椭圆 */
    Ellipse(95, 38, 28, 18, 0, 1);
    Ellipse(95, 38, 20, 12, 1, 1);
    TextOut(75, 60, "Ellipse", 0x81);

    Refresh();
    getchar();

    /* 测试 3: XOR 模式 (160x100) */
    ClearScreen();
    printf("测试 3: XOR 模式\n");

    Block(20, 20, 65, 60, 1);
    Refresh();
    Delay(300);

    /* XOR 覆盖 */
    Block(30, 28, 75, 68, 2);
    Refresh();
    Delay(300);

    /* XOR 恢复 */
    Block(30, 28, 75, 68, 2);
    Refresh();

    getchar();

    /* 测试 4: XDraw 滚动 (160x100) */
    ClearScreen();
    printf("测试 4: XDraw 滚动\n");

    Block(30, 30, 90, 65, 1);
    TextOut(45, 42, "SCROLL", 0x81);
    Refresh();

    for (i = 0; i < 15; i++) {
        XDraw(0);
        Refresh();
        Delay(30);
    }

    getchar();

    printf("测试完成!\n");
    getchar();
}
