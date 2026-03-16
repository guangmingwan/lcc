#encoding utf8

/* 综合图形测试 - 所有图形函数测试 */

void main()
{
    int i;

    ClearScreen();
    printf("=== 综合图形测试 ===\n");
    printf("按任意键开始...\n");
    getchar();

    /* 测试1: 基本绘图 */
    ClearScreen();
    printf("测试1: 基本绘图\n");

    /* Point - 点 */
    for (i = 0; i < 80; i++) {
        Point(i + 10, 25, 1);
    }
    TextOut(10, 30, "Point", 0x81);

    /* Line - 线 */
    Line(10, 40, 90, 40, 1);
    Line(10, 40, 50, 75, 1);
    Line(50, 75, 90, 40, 1);
    TextOut(95, 50, "Line", 0x81);

    /* Box - 空心矩形 */
    Box(110, 25, 160, 55, 0, 1);
    TextOut(118, 60, "Box", 0x81);

    /* Block - 实心矩形 */
    Block(110, 70, 160, 100, 1);
    TextOut(115, 105, "Block", 0x81);

    Refresh();
    getchar();

    /* 测试2: 圆和椭圆 */
    ClearScreen();
    printf("测试2: 圆和椭圆\n");

    /* Circle - 圆 */
    Circle(45, 50, 28, 0, 1);
    Circle(45, 50, 20, 1, 1);
    TextOut(22, 82, "Circle", 0x81);

    /* Ellipse - 椭圆 */
    Ellipse(115, 50, 40, 25, 0, 1);
    Ellipse(115, 50, 28, 16, 1, 1);
    TextOut(92, 82, "Ellipse", 0x81);

    Refresh();
    getchar();

    /* 测试3: XOR 模式 */
    ClearScreen();
    printf("测试3: XOR 模式\n");

    Block(25, 25, 80, 80, 1);
    Refresh();
    Delay(300);

    /* XOR 覆盖 */
    Block(40, 40, 100, 100, 2);
    Refresh();
    Delay(300);

    /* XOR 恢复 */
    Block(40, 40, 100, 100, 2);
    Refresh();

    getchar();

    /* 测试4: XDraw 滚动 */
    ClearScreen();
    printf("测试4: XDraw 滚动\n");

    Block(40, 40, 120, 80, 1);
    TextOut(58, 55, "SCROLL", 0x81);
    Refresh();

    for (i = 0; i < 25; i++) {
        XDraw(0);  /* 左移 */
        Refresh();
        Delay(30);
    }

    getchar();

    printf("测试完成!\n");
    getchar();
}
