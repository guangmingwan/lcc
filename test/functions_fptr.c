#encoding utf8

// 函数指针测试
// 1. 常量索引调用 2. 变量索引调用 3. 函数指针数组

void func0(int n)
{
    printf("func0: n=%d\n", n);
}

void func1(int n)
{
    printf("func1: n=%d\n", n);
}

void func2(int n)
{
    printf("func2: n=%d\n", n);
}

// 简单函数指针数组
void* funcs[3] = {func0, func1, func2};

void main()
{
    int i;
    int y;
    SetScreen(1);
    printf("Test function pointer array\n");

    // 测试1: 常量索引调用
    printf("\n=== Constant index call ===\n");
    funcs[0](100);
    funcs[1](101);
    funcs[2](102);

    // 测试2: 变量索引调用
    printf("\n=== Variable index call ===\n");
    for (i = 0; i < 3; i++) {
        y = i % 3;
        funcs[y](i * 10);
    }

    printf("\nDone\n");
}
