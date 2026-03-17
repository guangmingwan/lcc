#encoding utf8

/* 数学函数测试 */
void main()
{
    int x;
    float f;
    
    SetScreen(0);
    
    /* 测试 abs */
    printf("=== abs 测试 ===\n");
    x = -5;
    printf("|%d|=%d\n", x, abs(x));
    x = 0;
    printf("|%d|=%d\n", x, abs(x));
    x = 5;
    printf("|%d|=%d\n", x, abs(x));
    
    /* 测试 Sin/Cos (返回值乘以1024) */
    printf("\n=== Sin/Cos 测试 ===\n");
    printf("Sin(0)=%d\n", Sin(0));
    printf("Sin(90)=%d\n", Sin(90));
    printf("Cos(0)=%d\n", Cos(0));
    printf("Cos(90)=%d\n", Cos(90));
    
    /* 测试浮点数格式 */
    printf("\n=== 浮点数测试 ===\n");
    f = 3.14159;
    printf("pi=%f\n", f);
    printf("pi=%.2f\n", f);
    printf("pi=%.4f\n", f);
    f = 2.71828;
    printf("e=%f\n", f);
    printf("e=%.3f\n", f);
    
    /* 测试 rand/srand */
    printf("\n=== rand 测试 ===\n");
    srand(12345);
    printf("rand1=%d\n", rand());
    printf("rand2=%d\n", rand());
    printf("rand3=%d\n", rand());
    
    printf("\n请按任意键继续...");
    getchar();
}
