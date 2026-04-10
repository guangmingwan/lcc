/* Native 编译全面测试 */
int main()
{
    int a;
    int b;
    int i;
    int sum;
    int result;
    
    /* 基本变量 */
    a = 10;
    b = 3;
    
    /* 算术运算测试 */
    result = a + b;      /* 13 */
    result = a - b;      /* 7 */
    result = a * b;      /* 30 */
    result = a / b;      /* 3 */
    result = a % b;      /* 1 */
    
    /* 位运算测试 */
    result = a & b;      /* 2 */
    result = a | b;      /* 11 */
    result = a ^ b;      /* 9 */
    result = a << 2;     /* 40 */
    result = a >> 1;     /* 5 */
    
    /* 比较运算测试 */
    result = (a == b);   /* 0 */
    result = (a != b);   /* 1 */
    result = (a > b);    /* 1 */
    result = (a < b);    /* 0 */
    result = (a >= b);   /* 1 */
    result = (a <= b);   /* 0 */
    
    /* 逻辑运算测试 */
    result = (a && b);   /* 1 */
    result = (a || b);   /* 1 */
    result = !a;         /* 0 */
    
    /* if-else 测试 */
    if (a > b) {
        result = 100;
    } else {
        result = 200;
    }
    /* result = 100 */
    
    /* 循环测试 */
    sum = 0;
    i = 1;
    while (i <= 10) {
        sum = sum + i;
        i = i + 1;
    }
    /* sum = 55 (1+2+...+10) */
    
    /* 嵌套 if 测试 */
    if (sum > 50) {
        if (sum == 55) {
            result = 255;  /* 最终结果 */
        } else {
            result = 150;
        }
    } else {
        result = 50;
    }
    
    return result;  /* 255 */
}
