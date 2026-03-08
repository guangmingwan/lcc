/* 图形函数测试 - 需要 SDL2 模式 */
void main()
{
    int i;
    
    ClearScreen();
    
    /* 测试 Block - 实心矩形 */
    printf("测试 Block...\n");
    Block(10, 10, 50, 40, 1);
    
    /* 测试 Box - 空心矩形 */
    printf("测试 Box...\n");
    Box(60, 10, 100, 40, 0, 1);
    Box(110, 10, 150, 40, 1, 1);
    
    /* 测试 Line - 直线 */
    printf("测试 Line...\n");
    Line(10, 50, 150, 50, 1);
    Line(10, 50, 10, 100, 1);
    
    /* 测试 Circle - 圆 */
    printf("测试 Circle...\n");
    Circle(40, 80, 20, 0, 1);
    Circle(100, 80, 15, 1, 1);
    
    /* 测试 Point - 点 */
    printf("测试 Point...\n");
    for (i = 0; i < 20; i++) {
        Point(120 + i, 60 + i, 1);
    }
    
    /* 测试 Rectangle - 空心矩形 */
    printf("测试 Rectangle...\n");
    Rectangle(130, 70, 180, 110, 1);
    
    /* 测试 TextOut */
    printf("测试 TextOut...\n");
    TextOut(10, 120, "LavaX Test", 0x81);
    
    Refresh();
    printf("图形测试完成!\n");
    printf("请按任意键继续...");
    getchar();
    
    /* 测试 type=2 XOR 模式 */
    ClearScreen();
    printf("测试 type=2 XOR 模式...\n");
    
    /* 先画一个黑色矩形 */
    Block(20, 20, 80, 60, 1);
    Refresh();
    Delay(500);
    
    /* 用 XOR 模式覆盖，应该变成背景色 */
    Block(40, 30, 100, 70, 2);
    Refresh();
    Delay(500);
    
    /* 再 XOR 一次，应该恢复黑色 */
    Block(40, 30, 100, 70, 2);
    Refresh();
    Delay(500);
    
    /* 测试双缓冲 - 先画到缓冲区不显示 */
    ClearScreen();
    printf("测试双缓冲...\n");
    
    /* 这些图形不会立即显示 */
    Block(10, 10, 50, 50, 1);
    Block(60, 10, 100, 50, 1);
    
    printf("缓冲区已绘制，等待刷新...\n");
    Delay(1000);
    
    /* 调用 Refresh 后才显示 */
    Refresh();
    printf("已刷新显示!\n");
    
    printf("请按任意键继续...");
    getchar();
}
