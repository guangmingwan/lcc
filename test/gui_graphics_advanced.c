#encoding utf8

/* 综合图形测试 - 所有图形函数完整测试 */

/* 自定义调色板数据 */
char my_palette[16] = {
    255, 0, 0, 0,    /* 红色 */
    0, 255, 0, 0,    /* 绿色 */
    0, 0, 255, 0,    /* 蓝色 */
    255, 255, 0, 0   /* 黄色 */
};

/* 位图数据: 16x16 箭头 */
char arrow_bmp[] = {
    0x00, 0x01,  /*        # */
    0x00, 0x03,  /*       ## */
    0x00, 0x07,  /*      ### */
    0x00, 0x0F,  /*     #### */
    0x00, 0x1F,  /*    ##### */
    0x00, 0x3F,  /*   ###### */
    0x00, 0x7F,  /*  ####### */
    0x00, 0xFF,  /* ######## */
    0x00, 0x7F,  /*  ####### */
    0x00, 0x3F,  /*   ###### */
    0x00, 0x1F,  /*    ##### */
    0x00, 0x0F,  /*     #### */
    0x00, 0x07,  /*      ### */
    0x00, 0x03,  /*       ## */
    0x00, 0x01,  /*        # */
    0x00, 0x00   /*          */
};

void main()
{
    int i, x, y, r, mode;

    ClearScreen();
    printf("=== 综合图形测试 ===\n");
    printf("按任意键开始...\n");
    getchar();

    /* ========== Part 1: 基本绘图 ========== */
    ClearScreen();
    printf("Part 1: 基本绘图\n");

    /* Point - 点 */
    for (i = 0; i < 80; i++) {
        Point(i + 10, 25, 1);
    }
    TextOut(10, 30, "Point", 0x81);

    /* Line - 线 */
    Line(10, 40, 90, 40, 1);
    Line(10, 40, 50, 75, 1);
    Line(50, 75, 90, 40, 1);
    TextOut(95, 50, "Line", 0x81);

    /* Box - 空心矩形 */
    Box(105, 25, 155, 55, 0, 1);
    TextOut(113, 60, "Box", 0x81);

    /* Block - 实心矩形 */
    Block(105, 70, 155, 100, 1);
    TextOut(110, 105, "Block", 0x81);

    Refresh();
    getchar();

    /* ========== Part 2: 圆和椭圆 ========== */
    ClearScreen();
    printf("Part 2: 圆和椭圆\n");

    /* Circle - 圆 */
    Circle(45, 50, 28, 0, 1);   /* 空心圆 */
    Circle(45, 50, 20, 1, 1);   /* 填充圆 */
    TextOut(22, 82, "Circle", 0x81);

    /* Ellipse - 椭圆 */
    Ellipse(115, 50, 40, 25, 0, 1);  /* 空心横椭圆 */
    Ellipse(115, 50, 28, 16, 1, 1);  /* 填充椭圆 */
    TextOut(92, 82, "Ellipse", 0x81);

    /* Rectangle - 空心矩形 (缓冲区) */
    Rectangle(10, 100, 170, 150, 1);
    TextOut(60, 118, "Rectangle", 0x81);

    Refresh();
    getchar();

    /* ========== Part 3: 文本和位图 ========== */
    ClearScreen();
    printf("Part 3: 文本和位图\n");

    /* TextOut - 大字体 */
    TextOut(10, 18, "TextOut Big", 0x81);

    /* TextOut - 小字体 */
    TextOut(10, 35, "TextOut Small", 0x01);

    /* TextOut - 不同模式 */
    TextOut(10, 50, "Normal", 0x81);      /* 正常 */
    TextOut(70, 50, "Invert", 0x89);      /* 反显 */
    TextOut(130, 50, "XOR", 0x85);        /* XOR */

    /* WriteBlock - 位图 */
    WriteBlock(18, 70, 16, 16, 1, arrow_bmp);
    WriteBlock(45, 70, 16, 16, 2, arrow_bmp);  /* NOT */
    WriteBlock(72, 70, 16, 16, 3, arrow_bmp);  /* OR */

    TextOut(10, 90, "WriteBlock", 0x81);

    Refresh();
    getchar();

    /* ========== Part 4: 颜色和调色板 ========== */
    ClearScreen();
    printf("Part 4: 颜色和调色板\n");

    /* 切换到16色模式 */
    mode = SetGraphMode(4);
    if (mode != 0) {
        printf("16色模式 (原模式:%d)\n", mode);

        /* 显示16种灰度 */
        for (i = 0; i < 16; i++) {
            SetFgColor(i);
            Block(i * 10 + 5, 35, i * 10 + 13, 65, 1);
        }

        /* 自定义调色板 */
        SetPalette(100, 4, my_palette);

        SetFgColor(100);
        Block(18, 75, 55, 110, 1);

        SetFgColor(101);
        Block(60, 75, 97, 110, 1);

        SetFgColor(102);
        Block(102, 75, 139, 110, 1);

        SetFgColor(103);
        Block(144, 75, 180, 110, 1);

        TextOut(20, 118, "Custom Palette", 0x81);
    }

    Refresh();
    getchar();

    /* ========== Part 5: 绘图模式测试 ========== */
    ClearScreen();
    printf("Part 5: 绘图模式\n");

    /* type=0 白色/背景色 */
    Block(10, 18, 55, 48, 0);
    TextOut(13, 52, "type=0", 0x81);

    /* type=1 黑色/前景色 */
    Block(65, 18, 110, 48, 1);
    TextOut(68, 52, "type=1", 0x81);

    /* type=2 XOR/取反 */
    Block(120, 18, 170, 48, 1);  /* 先画黑色 */
    Block(128, 26, 162, 42, 2);  /* XOR */
    TextOut(125, 52, "type=2", 0x81);

    /* XOR 动画演示 */
    printf("XOR 动画演示...\n");
    for (i = 0; i < 10; i++) {
        Block(40, 85, 130, 145, 1);
        Refresh();
        Delay(200);

        Block(40, 85, 130, 145, 2);
        Refresh();
        Delay(200);
    }

    getchar();

    /* ========== Part 6: 双缓冲测试 ========== */
    ClearScreen();
    printf("Part 6: 双缓冲\n");

    /* 先在缓冲区画图，不刷新 */
    Block(18, 18, 80, 65, 1);
    Circle(50, 42, 20, 1, 0);
    TextOut(25, 72, "Buffer (no refresh)", 0x81);

    printf("缓冲区已绘制，等待1秒...\n");
    Delay(1000);

    /* 刷新显示 */
    Refresh();
    printf("已刷新显示!\n");
    getchar();

    /* ========== Part 7: XDraw 特效 ========== */
    ClearScreen();
    printf("Part 7: XDraw 特效\n");

    Block(40, 40, 120, 95, 1);
    TextOut(58, 60, "XDraw", 0x81);
    Refresh();

    printf("左移滚动...\n");
    for (i = 0; i < 25; i++) {
        XDraw(0);
        Refresh();
        Delay(30);
    }

    printf("右移滚动...\n");
    for (i = 0; i < 25; i++) {
        XDraw(1);
        Refresh();
        Delay(30);
    }

    getchar();

    /* ========== Part 8: 动画演示 ========== */
    ClearScreen();
    printf("Part 8: 动画演示\n");

    x = 10;
    y = 65;

    for (i = 0; i < 80; i++) {
        ClearScreen();

        /* 弹跳球 */
        Circle(x, y, 12, 1, 1);

        /* 轨迹线 */
        Line(10, 80, 170, 80, 1);

        Refresh();

        /* 简单弹跳 */
        x = x + 2;
        if (x > 155) x = 10;
        y = 65 + (int)(Sin(i * 10) / 40);

        Delay(30);
    }

    ClearScreen();
    printf("=== 测试完成! ===\n");
    printf("按任意键退出...\n");
    getchar();
}
