/**
 * 测试原生编译与字节码模式兼容性
 * 
 * 测试内容：
 * 1. 基本算术运算
 * 2. 变量声明和赋值
 * 3. 比较运算
 * 4. 逻辑运算
 * 5. 控制流
 * 6. 函数调用
 */

int add(int a, int b)
{
    return a + b;
}

int sub(int a, int b)
{
    return a - b;
}

int mul(int a, int b)
{
    return a * b;
}

int div_func(int a, int b)
{
    return a / b;
}

int mod_func(int a, int b)
{
    return a % b;
}

int max(int a, int b)
{
    if (a > b) return a;
    return b;
}

int min(int a, int b)
{
    if (a < b) return a;
    return b;
}

int abs_val(int x)
{
    if (x < 0) return -x;
    return x;
}

int factorial(int n)
{
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

int fibonacci(int n)
{
    if (n <= 1) return n;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

int main()
{
    int a, b, c, d;
    int result;
    
    /* 1. 基本算术测试 */
    a = 10;
    b = 3;
    
    result = add(a, b);
    /* 期望: 13 */
    
    result = sub(a, b);
    /* 期望: 7 */
    
    result = mul(a, b);
    /* 期望: 30 */
    
    result = div_func(a, b);
    /* 期望: 3 */
    
    result = mod_func(a, b);
    /* 期望: 1 */
    
    /* 2. 比较运算测试 */
    a = 5;
    b = 10;
    
    result = (a < b);  /* 期望: 1 */
    result = (a > b);  /* 期望: 0 */
    result = (a <= b); /* 期望: 1 */
    result = (a >= b); /* 期望: 0 */
    result = (a == b); /* 期望: 0 */
    result = (a != b); /* 期望: 1 */
    
    /* 3. 逻辑运算测试 */
    a = 1;
    b = 0;
    
    result = (a && b); /* 期望: 0 */
    result = (a || b); /* 期望: 1 */
    result = !a;       /* 期望: 0 */
    result = !b;       /* 期望: 1 */
    
    /* 4. 位运算测试 */
    a = 0x0F;
    b = 0xF0;
    
    result = (a & b);  /* 期望: 0 */
    result = (a | b);  /* 期望: 255 */
    result = (a ^ b);  /* 期望: 255 */
    result = ~a;       /* 期望: 0xFFFFFFF0 (或截断) */
    
    /* 5. 控制流测试 */
    result = max(10, 20);  /* 期望: 20 */
    result = min(10, 20);  /* 期望: 10 */
    result = abs_val(-5);  /* 期望: 5 */
    result = abs_val(5);   /* 期望: 5 */
    
    /* 6. 递归函数测试 */
    result = factorial(5);  /* 期望: 120 */
    result = fibonacci(10); /* 期望: 55 */
    
    /* 7. 循环测试 */
    result = 0;
    for (a = 1; a <= 10; a++) {
        result = result + a;
    }
    /* 期望: 55 (1+2+...+10) */
    
    /* 8. 数组测试 */
    {
        int arr[5];
        arr[0] = 1;
        arr[1] = 2;
        arr[2] = 3;
        arr[3] = 4;
        arr[4] = 5;
        
        result = 0;
        for (a = 0; a < 5; a++) {
            result = result + arr[a];
        }
        /* 期望: 15 */
    }
    
    return 0;
}
