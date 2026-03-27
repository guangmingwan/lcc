#encoding utf8

// 数组基础测试
void main()
{
    int i;
    int arr[10];

    SetScreen(1);
    printf("=== Array Test ===\n");

    // 数组赋值和访问
    for (i = 0; i < 10; i++) {
        arr[i] = i * 10;
    }

    printf("Array values:\n");
    for (i = 0; i < 10; i++) {
        printf("arr[%d] = %d\n", i, arr[i]);
    }

    // 数组名作为地址
    printf("\nArray address test:\n");
    printf("arr = 0x%x\n", arr);
    printf("&arr[0] = 0x%x\n", &arr[0]);

    // 字符串数组
    char *strs[3];
    strs[0] = "Hello";
    strs[1] = "World";
    strs[2] = "Test";
    printf("\nString array:\n");
    for (i = 0; i < 3; i++) {
        printf("strs[%d] = \"%s\"\n", i, strs[i]);
    }
}
