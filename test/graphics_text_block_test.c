#encoding utf8

/* 文本和位图测试 - TextOut/WriteBlock (160x100 屏幕) */

/* 位图数据：16x16 箭头 */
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
    ClearScreen();
    printf("文本和位图测试\n");
    printf("按任意键开始...\n");
    getchar();

    /* TextOut - 大字体 (160x100) */
    ClearScreen();
    printf("测试：TextOut 大字体\n");
    TextOut(5, 10, "Big", 0x81);
    Refresh();
    getchar();

    /* TextOut - 小字体 (160x100) */
    ClearScreen();
    printf("测试：TextOut 小字体\n");
    TextOut(5, 25, "Small Font", 0x01);
    Refresh();
    getchar();

    /* TextOut - 不同模式 (160x100) */
    ClearScreen();
    printf("测试：TextOut 模式\n");
    TextOut(5, 40, "N", 0x81);      /* 正常 */
    TextOut(30, 40, "I", 0x89);      /* 反显 */
    TextOut(55, 40, "X", 0x85);        /* XOR */
    Refresh();
    getchar();

    /* WriteBlock - 位图 (160x100) */
    ClearScreen();
    printf("测试：WriteBlock\n");
    WriteBlock(10, 55, 16, 16, 1, arrow_bmp);
    WriteBlock(35, 55, 16, 16, 2, arrow_bmp);  /* NOT */
    WriteBlock(60, 55, 16, 16, 3, arrow_bmp);  /* OR */
    TextOut(5, 75, "WriteBlock", 0x81);
    Refresh();
    getchar();

    printf("文本和位图测试完成!\n");
    getchar();
}
