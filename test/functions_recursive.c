// 递归函数测试
int fibonacci(int n)
{
    if (n <= 1) {
        return n;
    }
    return fibonacci(n-1) + fibonacci(n-2);
}

int factorial(int n)
{
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n-1);
}

void main()
{
    int i;
    int result;

    SetScreen(1);
    printf("=== Recursive Function Test ===\n");

    // 测试阶乘
    printf("\nFactorial:\n");
    for (i = 0; i <= 5; i++) {
        result = factorial(i);
        printf("factorial(%d) = %d\n", i, result);
    }

    // 测试斐波那契
    printf("\nFibonacci:\n");
    for (i = 0; i <= 10; i++) {
        result = fibonacci(i);
        printf("fibonacci(%d) = %d\n", i, result);
    }

    getchar();
}
