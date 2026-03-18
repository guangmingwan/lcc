#encoding utf8

/*#define void_func_t         void*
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
    int n;SetScreen(1);
    for (n = 0; n < 3000; n++)
    {
        func_call(func[n&3], ("hello world", n));
    }
    getchar();
}

*/

#include "my_macros.h"

void disp_stack()
{
    int a[2];
    printf("\n&a=%d", a);
}

void test(int x, int y, ...)
{
    int n;
    va_list ap;
    va_start_ex(ap, y, 2);
    printf("\nx:%d,y:%d\n", x, y);
    for (n = 0; n < 3; n++)
    {
        printf("%d,", va_arg(ap, int));
    }
    va_end(ap);
}

void main()
{
    SetScreen(1);
    disp_stack();
    test(4, 3, 123, 456, -1);
    disp_stack();
    printf("请按任意键继续...");
    getchar();
}
