#encoding utf8

/* 全屏特效测试 - XDraw() 函数 (160x100 屏幕) */

void main()
{
    int i;

    ClearScreen();
    printf("全屏特效测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* 画测试图案 (160x100) */
    ClearScreen();
    Block(10, 10, 60, 50, 1);
    Circle(100, 35, 20, 1, 1);
    Line(10, 60, 130, 60, 1);
    TextOut(35, 70, "XDraw", 0x81);

    printf("初始图案已绘制\n");
    Refresh();
    getchar();

    /* 测试 1: 左移 (160x100) */
    ClearScreen();
    printf("测试 1: 左移滚动\n");

    Block(30, 30, 90, 65, 1);
    TextOut(45, 42, "LEFT", 0x81);
    Refresh();
    Delay(500);

    for (i = 0; i < 25; i++) {
        XDraw(0);
        Refresh();
        Delay(30);
    }
    getchar();

    /* 测试 2: 右移 (160x100) */
    ClearScreen();
    printf("测试 2: 右移滚动\n");

    Block(30, 30, 90, 65, 1);
    TextOut(42, 42, "RIGHT", 0x81);
    Refresh();
    Delay(500);

    for (i = 0; i < 25; i++) {
        XDraw(1);
        Refresh();
        Delay(30);
    }
    getchar();

    /* 测试 3: 上移 (160x100) */
    ClearScreen();
    printf("测试 3: 上移滚动\n");

    Block(30, 40, 90, 85, 1);
    TextOut(45, 58, "UP", 0x81);
    Refresh();
    Delay(500);

    for (i = 0; i < 20; i++) {
        XDraw(2);
        Refresh();
        Delay(30);
    }
    getchar();

    /* 测试 4: 下移 (160x100) */
    ClearScreen();
    printf("测试 4: 下移滚动\n");

    Block(30, 10, 90, 50, 1);
    TextOut(45, 22, "DOWN", 0x81);
    Refresh();
    Delay(500);

    for (i = 0; i < 20; i++) {
        XDraw(3);
        Refresh();
        Delay(30);
    }
    getchar();

    /* 测试 5: 左右反转 (160x100) */
    ClearScreen();
    printf("测试 5: 左右反转\n");

    Block(18, 30, 65, 65, 1);
    TextOut(26, 42, "MIRROR", 0x81);
    Refresh();
    Delay(500);

    XDraw(4);
    Refresh();
    getchar();

    XDraw(4);
    Refresh();
    getchar();

    /* 测试 6: 上下反转 (160x100) */
    ClearScreen();
    printf("测试 6: 上下反转\n");

    Block(30, 18, 90, 55, 1);
    TextOut(42, 30, "FLIP", 0x81);
    Refresh();
    Delay(500);

    XDraw(5);
    Refresh();
    getchar();

    XDraw(5);
    Refresh();
    getchar();

    /* 测试 7: 保存屏幕 (160x100) */
    ClearScreen();
    printf("测试 7: 屏幕保存\n");

    Block(20, 20, 100, 70, 1);
    Circle(60, 45, 18, 0, 0);
    TextOut(42, 40, "SAVE", 0x81);
    Refresh();

    XDraw(6);
    printf("已保存到缓冲区\n");
    getchar();

    ClearScreen();
    printf("清屏后恢复...\n");
    Refresh();
    Delay(500);

    Refresh();
    printf("从缓冲区恢复!\n");
    getchar();

    printf("全屏特效测试完成!\n");
    getchar();
}
