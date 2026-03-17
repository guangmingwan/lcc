#encoding utf8

/* 椭圆绘制测试 - Ellipse() 函数 (160x100 屏幕) */

void main()
{
    int i, cx, cy;

     
    printf("椭圆绘制测试\n");
    printf("测试 1: 空心椭圆\n");
    printf("按任意键继续...\n");
    
    getchar();

    /* 测试 1: 不同大小的空心椭圆 (160x100) */
    
    ClearScreen();
    Refresh();
    Ellipse(80,40,60,30,0,1);
    Ellipse(80,40,20,30,1,1);

    //Ellipse(40, 35, 25, 15, 0, 1);  /* 横椭圆 */
    //Ellipse(100, 35, 15, 25, 0, 1); /* 竖椭圆 */

    
    getchar();

    ClearScreen();
    Refresh();
    /* 测试 2: 填充椭圆 (160x100) */
     
    printf("测试 2: 填充椭圆\n");

    Ellipse(40, 35, 20, 12, 1, 1);  /* 填充横椭圆 */
    Ellipse(100, 35, 12, 20, 1, 1); /* 填充竖椭圆 */

    
    getchar();

    /* 测试 3: 椭圆嵌套 (160x100) */
    ClearScreen();
    Refresh();

    printf("测试 3: 椭圆嵌套\n");

    cx = 70;
    cy = 45;
    for (i = 5; i <= 25; i = i + 5) {
        Ellipse(cx, cy, i, i * 3 / 4, 0, 1);
    }

    getchar();

    ClearScreen();
    Refresh();
   

    /* 测试 4: 椭圆重叠 (160x100) */
    
    printf("测试 4: 椭圆重叠\n");

    Ellipse(50, 45, 25, 18, 1, 1);
    Ellipse(90, 45, 25, 18, 1, 1);
    Refresh();
    
    getchar();

    /* 测试 5: XOR 模式椭圆 (160x100) */
    ClearScreen();
    Refresh();

    printf("测试 5: XOR 模式\n");

    Ellipse(50, 45, 20, 15, 1, 1);
    Refresh();
    Delay(500);

    Ellipse(90, 45, 20, 15, 1, 2);
    Refresh();
    Delay(500);

    Ellipse(90, 45, 20, 15, 1, 2);
    Refresh();

    getchar();

    /* 测试 6: 极端椭圆 (160x100) */
    ClearScreen();
    Refresh();
    printf("测试 6: 极端椭圆\n");

    Ellipse(40, 30, 30, 6, 0, 1);   /* 扁椭圆 */
    Ellipse(100, 30, 8, 25, 0, 1);  /* 窄椭圆 */

    Refresh();
    getchar();

    /* 测试 7: 动画椭圆 (160x100) */
    ClearScreen();
    Refresh();
    printf("测试 7: 动画椭圆\n");
    getchar();
    ClearScreen();
    Refresh();
    for (i = 8; i <= 25; i = i + 2) {
        ClearScreen();        
        Ellipse(70, 45, i, i * 2 / 3, 1, 1);
        Ellipse(70, 45, i + 3, i * 2 / 3 + 1, 0, 1);
        Refresh();
        Delay(50);
    }

    getchar();
    ClearScreen();
    Refresh();
    printf("椭圆测试完成!\n");
    getchar();
}
