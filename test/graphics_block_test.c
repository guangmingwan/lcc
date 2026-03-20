#encoding utf8

/* GetBlock/GetPoint 测试 - 图形块操作 (160x100 屏幕) */

/* 存储图形块的缓冲区 */
char block_data[512];

void main()
{
    int i, x, y, color;

    ClearScreen();
    printf("GetBlock/GetPoint 测试\n");
    printf("按任意键继续...\n");
    getchar();

    /* 测试 1: GetPoint (160x100) */
    ClearScreen();
    printf("测试 1: GetPoint\n");

    /* 画一些点 */
    Block(15, 15, 40, 40, 1);  /* 黑色块 */
    Block(50, 15, 75, 40, 0);  /* 白色块 */
    Refresh();

    /* 检测点的颜色 */
    color = GetPoint(27, 27);  /* 黑色块内的点 */
    printf("黑色块内点 (27,27): %d\n", color);

    color = GetPoint(62, 27);  /* 白色块内的点 */
    printf("白色块内点 (62,27): %d\n", color);

    color = GetPoint(90, 27);  /* 空白区域 */
    printf("空白区域点 (90,27): %d\n", color);

    getchar();

    /* 测试 2: GetBlock (160x100) */
    ClearScreen();
    printf("测试 2: GetBlock\n");

    /* 画一个简单图案 */
    Block(10, 10, 35, 35, 1);
    Circle(22, 22, 10, 0, 0);
    Refresh();

    /* 获取这个图案 */
    GetBlock(10, 10, 28, 28, 0, block_data);
    printf("已获取 28x28 图形块\n");
    getchar();

    /* 测试 3: WriteBlock 复制 (160x100) */
    ClearScreen();
    printf("测试 3: WriteBlock 复制\n");

    /* 原图案 */
    Block(10, 10, 35, 35, 1);
    Circle(22, 22, 10, 0, 0);
    Refresh();

    /* 复制到新位置 */
    WriteBlock(45, 10, 28, 28, 1, block_data);
    WriteBlock(80, 10, 28, 28, 1, block_data);
    WriteBlock(10, 45, 28, 28, 1, block_data);
    WriteBlock(45, 45, 28, 28, 1, block_data);

    Refresh();
    printf("图形块已复制 4 次\n");
    getchar();

    /* 测试 4: GetBlock 从屏幕获取 (160x100) */
    ClearScreen();
    printf("测试 4: 从屏幕获取图形\n");

    /* 画一个复杂图案 */
    for (i = 0; i < 4; i++) {
        Ellipse(55, 35, 15 + i, 10 + i, 0, 1);
    }
    Refresh();
    Delay(500);

    /* 从屏幕获取 */
    GetBlock(30, 15, 40, 40, 0x40, block_data);
    printf("从屏幕获取 40x40 区域\n");
    getchar();

    /* 测试 5: 图形翻转 (160x100) */
    ClearScreen();
    printf("测试 5: 图形翻转\n");

    /* 画一个不对称图案 */
    Block(10, 10, 30, 30, 1);
    Block(16, 16, 24, 24, 0);
    Refresh();

    /* 获取并复制 */
    GetBlock(10, 10, 20, 20, 0, block_data);

    WriteBlock(40, 10, 20, 20, 1, block_data);
    WriteBlock(70, 10, 20, 20, 2, block_data);  /* NOT 模式 */

    Refresh();
    getchar();

    /* 测试 6: 不同 mode 的 WriteBlock (160x100) */
    ClearScreen();
    printf("测试 6: WriteBlock 模式\n");

    /* 准备一个测试图案 */
    Block(0, 0, 12, 12, 1);
    GetBlock(0, 0, 12, 12, 0, block_data);

    /* 先画一个背景 */
    Block(8, 30, 130, 75, 1);
    Refresh();
    Delay(300);

    /* mode=1 COPY */
    WriteBlock(15, 35, 12, 12, 1, block_data);
    TextOut(12, 52, "C", 0x81);

    /* mode=2 NOT */
    WriteBlock(45, 35, 12, 12, 2, block_data);
    TextOut(42, 52, "N", 0x81);

    /* mode=3 OR */
    WriteBlock(75, 35, 12, 12, 3, block_data);
    TextOut(72, 52, "O", 0x81);

    /* mode=4 AND */
    WriteBlock(105, 35, 12, 12, 4, block_data);
    TextOut(102, 52, "A", 0x81);

    /* mode=5 XOR */
    WriteBlock(60, 60, 12, 12, 5, block_data);
    TextOut(57, 77, "X", 0x81);

    Refresh();
    getchar();

    printf("GetBlock/GetPoint 测试完成!\n");
    getchar();
}
