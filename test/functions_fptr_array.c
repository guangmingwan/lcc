#encoding utf8

#define void_func_t         void*
#define func_call(f, arg)   {_PUSH arg; _call(f);}
void _call(void* base)
{
    --base;
    memcpy((addr)&base + 4, (addr)&base - 5, 3);    //保护本函数BP栈
    memcpy((addr)&base - 5, (addr)&base, 3);        //修改return返回地址
    _PUSH((addr)&base - 5, (addr)&base + 4, 3);     //将原本函数BP栈重新压栈
}

__PFUNC void func0(addr str, int n)
{
    printf("func0:%s,%d\n", str, n);
}

__PFUNC void func1(addr str, int n)
{
    printf("func1:%s,%d\n", str, n);
}

__PFUNC void func2(addr str, int n)
{
    printf("func2:%s,%d\n", str, n);
}

__PFUNC void func3(addr str, int n)
{
    printf("func3:%s,%d\n", str, n);
}

void_func_t func[4] = {func0, func1, func2, func3};
void main()
{
    int i;
    int n;
    int m;
    char* msg = "hello";
    SetScreen(1);
    for (n = 0; n < 3000; n++)
    {
        m = n % 4;
        func_call(func[m], (msg, n));/* 传递参数调用1 */
    }
    for (i = 0; i < 3000; i++) {
        n = i%3;
        func[n]("hello world", i);  /* 传递参数调用2 */
    
    }
}
