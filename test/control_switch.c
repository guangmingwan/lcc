#encoding utf8

// 测试switch语句
int main()
{
    int x;
    int count;
    
    printf("=== Test Switch Statement ===\n");
    
    // 测试1: 基本case匹配
    printf("\nTest 1: Basic case matching\n");
    x = 2;
    switch (x) {
        case 1:
            printf("x is 1\n");
            break;
        case 2:
            printf("x is 2\n");
            break;
        case 3:
            printf("x is 3\n");
            break;
        default:
            printf("x is unknown\n");
            break;
    }
    
    // 测试2: default分支
    printf("\nTest 2: Default case\n");
    x = 100;
    switch (x) {
        case 1:
            printf("x is 1\n");
            break;
        case 2:
            printf("x is 2\n");
            break;
        default:
            printf("x is %d (default)\n", x);
            break;
    }
    
    // 测试3: case穿透（无break）
    printf("\nTest 3: Fall-through\n");
    x = 1;
    count = 0;
    switch (x) {
        case 1:
            count = count + 1;
            printf("case 1, count=%d\n", count);
        case 2:
            count = count + 1;
            printf("case 2, count=%d\n", count);
        case 3:
            count = count + 1;
            printf("case 3, count=%d\n", count);
            break;
        default:
            printf("default\n");
            break;
    }
    printf("Final count=%d\n", count);
    
    // 测试4: switch中的break
    printf("\nTest 4: Break in switch\n");
    x = 2;
    switch (x) {
        case 1:
            printf("case 1\n");
            break;
        case 2:
            printf("case 2\n");
            break;
        case 3:
            printf("case 3\n");
            break;
    }
    printf("After switch\n");
    
    // 测试5: 连续case值
    printf("\nTest 5: Consecutive cases\n");
    x = 5;
    switch (x) {
        case 1:
        case 2:
        case 3:
            printf("x is 1, 2, or 3\n");
            break;
        case 4:
        case 5:
        case 6:
            printf("x is 4, 5, or 6\n");
            break;
        default:
            printf("x is other\n");
            break;
    }
    
    // 测试6: 嵌套switch
    printf("\nTest 6: Nested switch\n");
    x = 1;
    int y;
    y = 2;
    switch (x) {
        case 1:
            printf("outer: x=1\n");
            switch (y) {
                case 1:
                    printf("inner: y=1\n");
                    break;
                case 2:
                    printf("inner: y=2\n");
                    break;
            }
            break;
        case 2:
            printf("outer: x=2\n");
            break;
    }
    
    printf("\n=== All tests completed ===\n");
    getchar();
    return 0;
}
