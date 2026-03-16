#encoding utf8

/* 全屏特效测试 - XDraw() 函数测试 */

void main()
{
    int i;

    /* 初始化: 画一些测试图形 */
    ClearScreen();
    printf("全屏特效测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* 画测试图案 */
    ClearScreen();
    Block(10, 10, 80, 65, 1);
    Circle(130, 50, 32, 1, 1);
    Line(10, 80, 160, 80, 1);
    TextOut(40, 95, "XDraw Test", 0x81);

    printf("初始图案已绘制\n");
    Refresh();
    getchar();

    /* 测试1: 左移 (mode=0) */
    ClearScreen();
    printf("测试1: 左移滚动\n");

    Block(40, 40, 120, 80, 1);
    TextOut(50, 50, "LEFT", 0x81);
    Refresh();
    Delay(500);

    for (i = 0; i < 40; i++) {
        XDraw(0);  /* 左移 */
        Refresh();
        Delay(30);
    }
    getchar();

    /* 测试2: 右移 (mode=1) */
    ClearScreen();
    printf("测试2: 右移滚动\n");

    Block(40, 40, 120, 80, 1);
    TextOut(50, 50, "RIGHT", 0x81);
    Refresh();
    Delay(500);

    for (i = 0; i < 40; i++) {
        XDraw(1);  /* 右移 */
        Refresh();
        Delay(30);
    }
    getchar();

    /* 测试3: 上移 (mode=2) */
    ClearScreen();
    printf("测试3: 上移滚动\n");

    Block(40, 65, 120, 125, 1);
    TextOut(55, 82, "UP", 0x81);
    Refresh();
    Delay(500);

    for (i = 0; i < 32; i++) {
        XDraw(2);  /* 上移 */
        Refresh();
        Delay(30);
    }
    getchar();

    /* 测试4: 下移 (mode=3) */
    ClearScreen();
    printf("测试4: 下移滚动\n");

    Block(40, 10, 120, 65, 1);
    TextOut(55, 28, "DOWN", 0x81);
    Refresh();
    Delay(500);

    for (i = 0; i < 32; i++) {
        XDraw(3);  /* 下移 */
        Refresh();
        Delay(30);
    }
    getchar();

    /* 测试5: 左右反转 (mode=4) */
    ClearScreen();
    printf("测试5: 左右反转\n");

    Block(18, 40, 80, 80, 1);
    TextOut(26, 50, "MIRROR", 0x81);
    Refresh();
    Delay(500);

    XDraw(4);  /* 左右反转 */
    Refresh();
    getchar();

    /* 再反转回来 */
    XDraw(4);
    Refresh();
    getchar();

    /* 测试6: 上下反转 (mode=5) */
    ClearScreen();
    printf("测试6: 上下反转\n");

    Block(40, 18, 120, 65, 1);
    TextOut(52, 32, "FLIP", 0x81);
    Refresh();
    Delay(500);

    XDraw(5);  /* 上下反转 */
    Refresh();
    getchar();

    /* 再反转回来 */
    XDraw(5);
    Refresh();
    getchar();

    /* 测试7: 保存屏幕到缓冲区 (mode=6) */
    ClearScreen();
    printf("测试7: 屏幕保存\n");

    Block(25, 25, 140, 100, 1);
    Circle(82, 62, 32, 0, 0);
    TextOut(58, 52, "SAVE", 0x81);
    Refresh();

    XDraw(6);  /* 保存到缓冲区 */
    printf("已保存到缓冲区\n");
    getchar();

    /* 清屏后恢复 */
    ClearScreen();
    printf("清屏后恢复...\n");
    Refresh();
    Delay(500);

    /* 此时缓冲区仍有图像，Refresh 会显示 */
    Refresh();
    printf("从缓冲区恢复!\n");
    getchar();

    printf("全屏特效测试完成!\n");
    getchar();
}
