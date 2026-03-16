#encoding utf8

/* GetBlock/GetPoint 测试 - 图形块操作测试 */

/* 存储图形块的缓冲区 */
char block_data[1024];

void main()
{
    int i, x, y, color;

    ClearScreen();
    printf("GetBlock/GetPoint 测试\n");
    printf("按任意键继续...\n");
    getchar();

    /* 测试1: GetPoint - 获取点颜色 */
    ClearScreen();
    printf("测试1: GetPoint\n");

    /* 画一些点 */
    Block(20, 20, 50, 50, 1);  /* 黑色块 */
    Block(60, 20, 90, 50, 0);  /* 白色块 */
    Refresh();

    /* 检测点的颜色 */
    color = GetPoint(35, 35);  /* 黑色块内的点 */
    printf("黑色块内点(35,35): %d\n", color);

    color = GetPoint(75, 35);  /* 白色块内的点 */
    printf("白色块内点(75,35): %d\n", color);

    color = GetPoint(100, 35); /* 空白区域 */
    printf("空白区域点(100,35): %d\n", color);

    getchar();

    /* 测试2: GetBlock - 获取图形块 */
    ClearScreen();
    printf("测试2: GetBlock\n");

    /* 画一个简单图案 */
    Block(10, 10, 40, 40, 1);
    Circle(25, 25, 12, 0, 0);
    TextOut(12, 20, "AB", 0x81);
    Refresh();

    /* 获取这个图案 */
    GetBlock(10, 10, 32, 32, 0, block_data);
    printf("已获取 32x32 图形块\n");
    getchar();

    /* 测试3: WriteBlock - 复制图形块 */
    ClearScreen();
    printf("测试3: WriteBlock 复制\n");

    /* 原图案 */
    Block(10, 10, 40, 40, 1);
    Circle(25, 25, 12, 0, 0);
    Refresh();

    /* 复制到新位置 */
    WriteBlock(50, 10, 32, 32, 1, block_data);
    WriteBlock(90, 10, 32, 32, 1, block_data);
    WriteBlock(10, 50, 32, 32, 1, block_data);
    WriteBlock(50, 50, 32, 32, 1, block_data);

    Refresh();
    printf("图形块已复制4次\n");
    getchar();

    /* 测试4: GetBlock 从屏幕获取 */
    ClearScreen();
    printf("测试4: 从屏幕获取图形\n");

    /* 画一个复杂图案 */
    for (i = 0; i < 6; i++) {
        Ellipse(70, 50, 25 + i * 2, 18 + i, 0, 1);
    }
    Refresh();
    Delay(500);

    /* 从屏幕获取 */
    GetBlock(35, 15, 64, 64, 0x40, block_data);  /* type=0x40 从屏幕获取 */
    printf("从屏幕获取 64x64 区域\n");
    getchar();

    /* 测试5: 图形镜像/翻转 */
    ClearScreen();
    printf("测试5: 图形翻转\n");

    /* 画一个不对称图案 */
    Block(10, 10, 35, 35, 1);
    Block(18, 18, 28, 28, 0);
    Refresh();

    /* 获取并复制 */
    GetBlock(10, 10, 25, 25, 0, block_data);

    WriteBlock(45, 10, 25, 25, 1, block_data);
    WriteBlock(80, 10, 25, 25, 2, block_data);  /* NOT 模式 */

    Refresh();
    getchar();

    /* 测试6: 不同 mode 的 WriteBlock */
    ClearScreen();
    printf("测试6: WriteBlock 模式\n");

    /* 准备一个测试图案 */
    Block(0, 0, 16, 16, 1);
    GetBlock(0, 0, 16, 16, 0, block_data);

    /* 先画一个背景 */
    Block(10, 35, 170, 115, 1);
    Refresh();
    Delay(300);

    /* mode=1 COPY */
    WriteBlock(18, 42, 16, 16, 1, block_data);
    TextOut(13, 62, "COPY", 0x81);

    /* mode=2 NOT */
    WriteBlock(60, 42, 16, 16, 2, block_data);
    TextOut(55, 62, "NOT", 0x81);

    /* mode=3 OR */
    WriteBlock(102, 42, 16, 16, 3, block_data);
    TextOut(97, 62, "OR", 0x81);

    /* mode=4 AND */
    WriteBlock(144, 42, 16, 16, 4, block_data);
    TextOut(137, 62, "AND", 0x81);

    /* mode=5 XOR */
    WriteBlock(80, 82, 16, 16, 5, block_data);
    TextOut(73, 102, "XOR", 0x81);

    Refresh();
    getchar();

    printf("GetBlock/GetPoint 测试完成!\n");
    getchar();
}
