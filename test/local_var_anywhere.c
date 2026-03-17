#encoding utf8

// 测试案例：局部变量任意位置定义
// 编译命令：
//   默认模式（C89 风格）: lc test/局部变量任意位置.c -o test/局部变量任意位置.lav
//   混合声明模式 (C99)  : lc test/局部变量任意位置.c -o test/局部变量任意位置.lav -a

int main()
{
    printf("=== 测试局部变量任意位置定义 ===\n");
    
    // 情况 1: 在代码块开始处定义（两种方式都支持）
    int a = 1;
    printf("a = %d\n", a);
    
    // 情况 2: 在语句之后定义变量（需要 -a 参数）
    int b = 2;
    printf("b = %d\n", b);
    
    
    b = b + 1;
    int c = 3;  // 在赋值语句后定义
    printf("b = %d, c = %d\n", b, c);
    
    // 情况 3: 在 for 循环中
    for (int i = 0; i < 3; i++) {
        printf("i = %d\n", i);
        int j = i * 2;  // 在循环体内定义
        printf("j = %d\n", j);
    }
    
    // 情况 4: 混合声明和语句
    int sum = 0;
    sum = sum + 10;
    int temp = 20;  // 语句后声明
    sum = sum + temp;
    int result = sum;  // 再次在语句后声明
    printf("result = %d\n", result);
    
    // 情况 5: 在条件语句中
    if (result > 0) {
        int positive = 1;
        printf("positive flag = %d\n", positive);
    }
    
    printf("=== 测试完成 ===\n");
    getchar();
    return 0;
}
