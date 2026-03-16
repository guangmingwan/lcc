#encoding utf8

/* 图形函数测试 - 需要 SDL2 模式 */
void main()
{
    int i;

    ClearScreen();

    /* 测试 Block - 实心矩形 */
    printf("测试 Block...\n");
    Block(10, 10, 40, 35, 1);

    /* 测试 Box - 空心矩形 */
    printf("测试 Box...\n");
    Box(50, 10, 80, 35, 0, 1);
    Box(90, 10, 120, 35, 1, 1);

    /* 测试 Line - 直线 */
    printf("测试 Line...\n");
    Line(10, 40, 120, 40, 1);
    Line(10, 40, 10, 80, 1);

    /* 测试 Circle - 圆 */
    printf("测试 Circle...\n");
    Circle(35, 65, 16, 0, 1);
    Circle(80, 65, 12, 1, 1);

    /* 测试 Point - 点 */
    printf("测试 Point...\n");
    for (i = 0; i < 16; i++) {
        Point(100 + i, 55 + i, 1);
    }

    /* 测试 Rectangle - 空心矩形 */
    printf("测试 Rectangle...\n");
    Rectangle(105, 60, 145, 90, 1);

    /* 测试 TextOut */
    printf("测试 TextOut...\n");
    TextOut(10, 95, "LavaX Test", 0x81);

    Refresh();
    printf("图形测试完成!\n");
    printf("请按任意键继续...");
    getchar();

    /* 测试 type=2 XOR 模式 */
    ClearScreen();
    printf("测试 type=2 XOR 模式...\n");

    /* 先画一个黑色矩形 */
    Block(20, 20, 65, 50, 1);
    Refresh();
    Delay(500);

    /* 用 XOR 模式覆盖，应该变成背景色 */
    Block(35, 28, 80, 55, 2);
    Refresh();
    Delay(500);

    /* 再 XOR 一次，应该恢复黑色 */
    Block(35, 28, 80, 55, 2);
    Refresh();
    Delay(500);

    /* 测试双缓冲 - 先画到缓冲区不显示 */
    ClearScreen();
    printf("测试双缓冲...\n");

    /* 这些图形不会立即显示 */
    Block(10, 10, 40, 40, 1);
    Block(50, 10, 80, 40, 1);

    printf("缓冲区已绘制，等待刷新...\n");
    Delay(1000);

    /* 调用 Refresh 后才显示 */
    Refresh();
    printf("已刷新显示!\n");

    printf("请按任意键继续...");
    getchar();
}
