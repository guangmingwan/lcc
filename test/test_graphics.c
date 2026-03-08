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
}
