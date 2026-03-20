#encoding utf8

// 简单的测试程序 - 用于解释器测试

int main()
{
    int a, b, c;
    
    printf("=== LAV 解释器测试 ===\n");
    
    // 测试 1: 基本运算
    a = 10;
    b = 20;
    c = a + b;
    printf("测试 1: %d + %d = %d\n", a, b, c);
    
    // 测试 2: 乘法
    c = a * b;
    printf("测试 2: %d * %d = %d\n", a, b, c);
    
    // 测试 3: 减法
    c = b - a;
    printf("测试 3: %d - %d = %d\n", b, a, c);
    
    // 测试 4: 除法
    c = b / a;
    printf("测试 4: %d / %d = %d\n", b, a, c);
    
    // 测试 5: 混合运算
    c = (a + b) * 2;
    printf("测试 5: (%d + %d) * 2 = %d\n", a, b, c);
    
    // 测试 6: 自增
    a = a + 1;
    printf("测试 6: a++ => %d\n", a);
    
    // 测试 7: 比较
    if (a < b) {
        printf("测试 7: %d < %d 成立\n", a, b);
    }
    
    // 测试 8: 循环
    a = 0;
    while (a < 5) {
        printf("测试 8: 循环计数 %d\n", a);
        a = a + 1;
    }
    
    // 测试 9: for 循环
    for (a = 0; a < 3; a = a + 1) {
        printf("测试 9: for 循环 %d\n", a);
    }
    
    printf("=== 测试完成 ===\n");
    getchar();
    return 0;
}
