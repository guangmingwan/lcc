#encoding utf8

/* Rectangle 和 TextOut 测试 (160x100 屏幕) */

void main()
{
    ClearScreen();
    printf("Rectangle 和 TextOut 测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* Rectangle - 空心矩形 (160x100) */
    ClearScreen();
    printf("测试：Rectangle\n");
    Rectangle(85, 35, 140, 70, 1);
    Refresh();
    getchar();

    /* TextOut (160x100) */
    ClearScreen();
    printf("测试：TextOut\n");
    TextOut(10, 80, "LavaX", 0x81);
    Refresh();
    getchar();

    printf("测试完成!\n");
    getchar();
}
