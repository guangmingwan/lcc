#encoding utf8

/* 双缓冲测试 - 缓冲区绘图与刷新 (160x100 屏幕) */

void main()
{
    ClearScreen();
    printf("双缓冲测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* 测试双缓冲 (160x100) */
    ClearScreen();
    printf("测试：双缓冲\n");

    /* 先画到缓冲区 */
    Block(10, 10, 35, 35, 1);
    Block(45, 10, 70, 35, 1);

    printf("缓冲区已绘制，等待刷新...\n");
    Delay(1000);

    /* 刷新显示 */
    Refresh();
    printf("已刷新显示!\n");

    getchar();

    printf("双缓冲测试完成!\n");
    getchar();
}
