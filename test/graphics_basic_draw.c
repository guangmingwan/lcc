#encoding utf8
#color 4
/* 基本绘图测试 - Point/Line/Box/Block (160x100 屏幕) */

void main()
{
    int i;

    ClearScreen();
    printf("基本绘图测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* Point - 点 (160x100) */
    ClearScreen();
    Refresh();
    printf("测试：Point\n");
    for (i = 0; i < 40; i++) {
        //Point(i + 5, 15, 2);
        Point(rand()%160,rand()%80,1);
    }
    TextOut(5, 20, "Point", 0x81);
    //Refresh();
    getchar();

    /* Line - 线 (160x100) */
    ClearScreen();
    printf("测试：Line\n");
    Line(5, 30, 80, 30, 2);
    Line(5, 30, 5, 60, 2);
    Line(5, 60, 80, 30, 2);
    TextOut(85, 40, "Line", 0x81);
    Refresh();
    getchar();

    /* Box - 空心矩形 (160x100) */
    ClearScreen();
    printf("测试：Box\n");
    Box(90, 20, 140, 45, 0, 2);
    TextOut(95, 50, "Box", 0x81);
    Refresh();
    getchar();

    /* Block - 实心矩形 (160x100) */
    ClearScreen();
    printf("测试：Block\n");
    Block(90, 55, 140, 85, 2);
    TextOut(95, 88, "Block", 0x81);
    Refresh();
    getchar();

    printf("基本绘图测试完成!\n");
    getchar();
}
