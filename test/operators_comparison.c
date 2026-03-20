// 比较运算测试
void main()
{
    int a, b;

    SetScreen(1);
    printf("=== Comparison Test ===\n");

    a = 5;
    b = 3;

    printf("a=%d, b=%d\n", a, b);
    printf("a == b: %d\n", a == b);
    printf("a != b: %d\n", a != b);
    printf("a >  b: %d\n", a > b);
    printf("a <  b: %d\n", a < b);
    printf("a >= b: %d\n", a >= b);
    printf("a <= b: %d\n", a <= b);

    // 测试负数
    a = -5;
    b = -3;
    printf("\na=%d, b=%d\n", a, b);
    printf("a == b: %d\n", a == b);
    printf("a >  b: %d\n", a > b);
    printf("a <  b: %d\n", a < b);

    // 混合运算
    a = 5;
    b = 3;
    if (a > b && a != b) {
        printf("\na > b && a != b: true\n");
    }

    getchar();
}
