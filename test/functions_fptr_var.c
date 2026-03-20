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
    int i;
    int y;
    SetScreen(1);
    printf("Test function pointer array with variable index\n");
    
    for (i = 0; i < 3000; i++) {
        y = i % 3;
        funcs[y](i);
    }
    
    printf("Done\n");
    getchar();
}
