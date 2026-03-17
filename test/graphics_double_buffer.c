#encoding utf8

/* 双缓冲测试 - 缓冲区绘图与刷新 (160x100 屏幕) */

void main()
{
    ClearScreen();
    printf("双缓冲测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* 先在缓冲区画图，不刷新 (160x100) */
    ClearScreen();
    printf("在缓冲区绘图...\n");
    Block(15, 15, 60, 50, 1);
    Circle(40, 35, 12, 1, 0);
    TextOut(18, 55, "Buffer", 0x81);

    printf("缓冲区已绘制，等待 1 秒...\n");
    Delay(1000);

    /* 刷新显示 */
    Refresh();
    printf("已刷新显示!\n");
    getchar();

    printf("双缓冲测试完成!\n");
    getchar();
}
