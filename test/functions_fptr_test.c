#encoding utf8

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

void* funcs[3] = {func0, func1, func2};

void main()
{
    SetScreen(1);
    printf("Test func pointer array\n");
    
    // Test constant index call
    funcs[0](100);
    funcs[1](101);
    funcs[2](102);
    
    printf("Done\n");
    getchar();
}
