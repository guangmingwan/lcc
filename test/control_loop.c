// 循环测试: while, for
void main()
{
    int i;
    int sum;

    SetScreen(1);
    printf("=== Loop Test ===\n");

    // while 循环
    printf("\n--- While test ---\n");
    i = 0;
    sum = 0;
    while (i <= 10) {
        sum += i;
        i++;
    }
    printf("sum of 0..10 = %d (expected 55)\n", sum);

    // for 循环
    printf("\n--- For test ---\n");
    sum = 0;
    for (i = 0; i <= 10; i++) {
        sum += i;
    }
    printf("sum of 0..10 = %d (expected 55)\n", sum);

    // 嵌套循环
    printf("\n--- Nested loop ---\n");
    for (i = 0; i < 3; i++) {
        int j;
        for (j = 0; j < 3; j++) {
            printf("(%d,%d) ", i, j);
        }
        printf("\n");
    }

    // do-while 循环
    printf("\n--- Do-while test ---\n");
    i = 0;
    sum = 0;
    do {
        sum += i;
        i++;
    } while (i <= 10);
    printf("sum of 0..10 = %d (expected 55)\n", sum);

    getchar();
}
