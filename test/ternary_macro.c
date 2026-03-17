#encoding utf8

// 测试案例：三目运算符的 #define 宏
// 演示使用三目运算符定义宏的各种场景

// 基础三目宏
#define MAX(a, b)   ((a) > (b) ? (a) : (b))
#define MIN(a, b)   ((a) < (b) ? (a) : (b))
#define ABS(x)      ((x) >= 0 ? (x) : -(x))

// 三目宏嵌套
#define MAX3(a, b, c)   MAX(MAX(a, b), c)
#define MIN3(a, b, c)   MIN(MIN(a, b), c)

// 符号判断宏
#define SIGN(x)     ((x) > 0 ? 1 : ((x) < 0 ? -1 : 0))
#define IS_POSITIVE(x)  ((x) > 0 ? 1 : 0)
#define IS_NEGATIVE(x)  ((x) < 0 ? 1 : 0)

// 条件选择宏
#define CHOOSE(cond, a, b)  ((cond) ? (a) : (b))

// 范围检查宏
#define IN_RANGE(x, low, high)  ((x) >= (low) && (x) <= (high) ? 1 : 0)
#define CLAMP(x, low, high)     ((x) < (low) ? (low) : ((x) > (high) ? (high) : (x)))

// 位操作三目宏
#define IS_EVEN(x)  ((x) & 1 ? 0 : 1)
#define IS_ODD(x)   ((x) & 1 ? 1 : 0)

int main()
{
    int a, b, c;
    
    printf("=== 三目宏测试 ===\n");
    
    // 测试 MAX/MIN
    a = 10;
    b = 20;
    printf("MAX(%d, %d) = %d\n", a, b, MAX(a, b));
    printf("MIN(%d, %d) = %d\n", a, b, MIN(a, b));
    
    // 测试 ABS
    a = -15;
    printf("ABS(%d) = %d\n", a, ABS(a));
    a = 15;
    printf("ABS(%d) = %d\n", a, ABS(a));
    
    // 测试 MAX3/MIN3
    a = 5;
    b = 15;
    c = 10;
    printf("MAX3(%d, %d, %d) = %d\n", a, b, c, MAX3(a, b, c));
    printf("MIN3(%d, %d, %d) = %d\n", a, b, c, MIN3(a, b, c));
    
    // 测试 SIGN
    a = 100;
    printf("SIGN(%d) = %d\n", a, SIGN(a));
    a = -50;
    printf("SIGN(%d) = %d\n", a, SIGN(a));
    a = 0;
    printf("SIGN(%d) = %d\n", a, SIGN(a));
    
    // 测试 IS_POSITIVE / IS_NEGATIVE
    a = 42;
    printf("IS_POSITIVE(%d) = %d\n", a, IS_POSITIVE(a));
    a = -42;
    printf("IS_NEGATIVE(%d) = %d\n", a, IS_NEGATIVE(a));
    
    // 测试 CHOOSE
    b = 1;
    printf("CHOOSE(1, %d, %d) = %d\n", a, b, CHOOSE(1, a, b));
    printf("CHOOSE(0, %d, %d) = %d\n", a, b, CHOOSE(0, a, b));
    
    // 测试 IN_RANGE
    a = 50;
    printf("IN_RANGE(%d, 0, 100) = %d\n", a, IN_RANGE(a, 0, 100));
    a = 150;
    printf("IN_RANGE(%d, 0, 100) = %d\n", a, IN_RANGE(a, 0, 100));
    
    // 测试 CLAMP
    a = 150;
    printf("CLAMP(%d, 0, 100) = %d\n", a, CLAMP(a, 0, 100));
    a = -50;
    printf("CLAMP(%d, 0, 100) = %d\n", a, CLAMP(a, 0, 100));
    a = 50;
    printf("CLAMP(%d, 0, 100) = %d\n", a, CLAMP(a, 0, 100));
    
    // 测试 IS_EVEN / IS_ODD
    a = 8;
    printf("IS_EVEN(%d) = %d\n", a, IS_EVEN(a));
    a = 7;
    printf("IS_ODD(%d) = %d\n", a, IS_ODD(a));
    
    // 测试嵌套三目表达式
    a = 10;
    b = 20;
    c = MAX(a, b) > 15 ? MAX(a, b) : MIN(a, b);
    printf("嵌套三目：MAX(%d,%d)>15 ? MAX : MIN = %d\n", a, b, c);
    
    printf("=== 测试完成 ===\n");
    getchar();
    return 0;
}
