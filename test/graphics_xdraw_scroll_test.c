#encoding utf8

/* XDraw 滚动特效测试 - 左移/右移 (160x100 屏幕) */

void main()
{
    int i;

    ClearScreen();
    printf("XDraw 滚动测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* 初始图案 (160x100) */
    ClearScreen();
    Block(30, 30, 90, 70, 1);
    TextOut(45, 45, "XDraw", 0x81);
    Refresh();

    /* 左移滚动 (160x100) */
    printf("左移滚动...\n");
    for (i = 0; i < 15; i++) {
        XDraw(0);
        Refresh();
        Delay(30);
    }
    getchar();

    /* 右移滚动 (160x100) */
    ClearScreen();
    Block(30, 30, 90, 70, 1);
    TextOut(45, 45, "XDraw", 0x81);
    Refresh();

    printf("右移滚动...\n");
    for (i = 0; i < 15; i++) {
        XDraw(1);
        Refresh();
        Delay(30);
    }

    getchar();

    printf("XDraw 滚动测试完成!\n");
    getchar();
}
