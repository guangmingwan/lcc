// 逻辑运算测试: &&, ||, !
void main()
{
    int a, b, c;
    int true_count = 0;
    int false_count = 0;

    SetScreen(1);
    printf("=== Logical Operations Test ===\n");

    // 逻辑与 &&
    a = 1;
    b = 1;
    c = a && b;
    if (c) true_count++;
    printf("1 && 1 = %d\n", c);

    a = 1;
    b = 0;
    c = a && b;
    if (!c) false_count++;
    printf("1 && 0 = %d\n", c);

    // 逻辑或 ||
    a = 0;
    b = 0;
    c = a || b;
    if (!c) false_count++;
    printf("0 || 0 = %d\n", c);

    a = 0;
    b = 1;
    c = a || b;
    if (c) true_count++;
    printf("0 || 1 = %d\n", c);

    // 逻辑非 !
    a = 1;
    c = !a;
    if (!c) false_count++;
    printf("!1 = %d\n", c);

    a = 0;
    c = !a;
    if (c) true_count++;
    printf("!0 = %d\n", c);

    // 短路求值测试
    a = 0;
    b = 0;
    c = a && (b = 1);  // b 不应该被赋值
    printf("a=%d, b=%d (b should stay 0)\n", a, b);

    a = 1;
    b = 0;
    c = a || (b = 1);  // b 不应该被赋值
    printf("a=%d, b=%d (b should stay 0)\n", a, b);

    // 混合表达式
    a = 5;
    b = 3;
    c = (a > 3) && (b < 5);
    printf("(5 > 3) && (3 < 5) = %d\n", c);

    getchar();
}
