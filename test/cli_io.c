#encoding utf8

/* 输入输出函数测试 */
void main()
{
    char c;
    
    SetScreen(0);
    
    /* 测试 printf */
    printf("=== printf 测试 ===\n");
    printf("整数: %d\n", 12345);
    printf("负数: %d\n", -6789);
    printf("字符: %c\n", 'A');
    printf("字符串: %s\n", "Hello");
    printf("百分号: 100%%\n");
    
    /* 测试 putchar */
    printf("\n=== putchar 测试 ===\n");
    putchar('O');
    putchar('K');
    putchar('\n');
    
    /* 测试 Locate */
    printf("\n=== Locate 测试 ===\n");
    Locate(5, 10);
    printf("定位到第5行第10列");
    
    /* 测试 SetScreen */
    printf("\n=== SetScreen 测试 ===\n");
    printf("按任意键切换到小字体...\n");
    getchar();
    SetScreen(1);
    printf("这是小字体模式\n");
    printf("按任意键切换回大字体...\n");
    getchar();
    SetScreen(0);
    printf("已恢复大字体\n");
    
    printf("\n请按任意键继续...");
    getchar();
}
