// break 和 continue 测试
void main()
{
    int i;
    int count;

    SetScreen(1);
    printf("=== Break/Continue Test ===\n");

    // 测试 break
    printf("\n--- Break test ---\n");
    count = 0;
    for (i = 0; i < 10; i++) {
        count++;
        if (i == 5) {
            break;
        }
    }
    printf("break: count=%d (expected 6)\n", count);

    // 测试 continue
    printf("\n--- Continue test ---\n");
    count = 0;
    for (i = 0; i < 5; i++) {
        if (i == 2) {
            continue;
        }
        count++;
    }
    printf("continue: count=%d (expected 4)\n", count);

    // 嵌套循环的 break
    printf("\n--- Nested break test ---\n");
    for (i = 0; i < 3; i++) {
        int j;
        for (j = 0; j < 10; j++) {
            if (j == 2) {
                break;
            }
        }
        printf("i=%d, j stopped at %d\n", i, j);
    }

    getchar();
}
