#encoding utf8

// 测试案例：复杂的 #define 宏定义
// 演示 LavaX 编译器支持的各种复杂宏定义场景

// ============================================
// 1. 带参数的宏 - 函数式宏
// ============================================
#define SQUARE(x)       ((x) * (x))
#define CUBE(x)         ((x) * (x) * (x))
#define POWER2(x)       SQUARE(x)
#define POWER3(x)       CUBE(x)

// 多参数宏
#define ADD(a, b)       ((a) + (b))
#define SUB(a, b)       ((a) - (b))
#define MUL(a, b)       ((a) * (b))
#define DIV(a, b)       ((a) / (b))
#define MOD(a, b)       ((a) % (b))

// 多参数复杂运算
#define DISTANCE(x1, y1, x2, y2)  (ADD(SQUARE((x2)-(x1)), SQUARE((y2)-(y1))))
#define MIDPOINT(a, b)  (((a) + (b)) / 2)

// ============================================
// 2. 宏的嵌套和递归
// ============================================
#define DOUBLE(x)       ADD((x), (x))
#define QUADRUPLE(x)    DOUBLE(DOUBLE(x))

#define INC(x)          ((x) + 1)
#define DEC(x)          ((x) - 1)
#define INC2(x)         INC(INC(x))
#define DEC2(x)         DEC(DEC(x))

// ============================================
// 3. 条件编译风格的宏（使用三目）
// ============================================
#define SWAP(a, b)      do { int _t = a; a = b; b = _t; } while(0)
#define GET_MAX(a, b)   ((a) > (b) ? (a) : (b))
#define GET_MIN(a, b)   ((a) < (b) ? (a) : (b))

// 条件执行宏
#define WHEN_POSITIVE(x)    ((x) > 0 ? (x) : 0)
#define WHEN_NEGATIVE(x)    ((x) < 0 ? -(x) : 0)

// ============================================
// 4. 位操作宏
// ============================================
#define BIT_SET(x, n)   ((x) | (1 << (n)))
#define BIT_CLEAR(x, n) ((x) & ~(1 << (n)))
#define BIT_TOGGLE(x, n) ((x) ^ (1 << (n)))
#define BIT_TEST(x, n)  (((x) & (1 << (n))) != 0)

#define GET_BIT(x, n)   (((x) >> (n)) & 1)
#define SET_BIT(x, n)   ((x) |= (1 << (n)))
#define CLR_BIT(x, n)   ((x) &= ~(1 << (n)))

// 位域宏
#define LOW_BYTE(x)     ((x) & 0xFF)
#define HIGH_BYTE(x)    (((x) >> 8) & 0xFF)
#define MAKE_WORD(h, l) (((h) << 8) | ((l) & 0xFF))

// ============================================
// 5. 结构体相关宏
// ============================================
#define OFFSET_OF(type, member)  ((int)&(((type*)0)->member))
#define CONTAINER_OF(ptr, type, member) \
    ((type*)((int)(ptr) - OFFSET_OF(type, member)))

// 数组宏
#define ARRAY_SIZE(arr)   (sizeof(arr) / sizeof((arr)[0]))
#define ARRAY_LAST(arr)   ((arr)[ARRAY_SIZE(arr) - 1])

// ============================================
// 6. 调试和日志宏
// ============================================
#define LOG_INT(name, val)  printf("%s = %d\n", name, val)
#define LOG_HEX(name, val)  printf("%s = 0x%x\n", name, val)

// 断言风格宏
#define ASSERT_TRUE(x)  do { if (!(x)) printf("ASSERT FAILED: " #x "\n"); } while(0)
#define ASSERT_FALSE(x) do { if (x) printf("ASSERT FAILED: NOT " #x "\n"); } while(0)

// ============================================
// 7. 循环辅助宏
// ============================================
#define REPEAT_2(x)     x x
#define REPEAT_3(x)     REPEAT_2(x) x
#define REPEAT_4(x)     REPEAT_2(REPEAT_2(x))
#define REPEAT_8(x)     REPEAT_4(REPEAT_4(x))

#define FOREACH_2(action, a, b)     action(a); action(b)
#define FOREACH_3(action, a, b, c)  FOREACH_2(action, a, b); action(c)

// ============================================
// 8. 类型转换和计算宏
// ============================================
#define TO_INT(x)       ((int)(x))
#define TO_FLOAT(x)     ((float)(x))

#define PERCENT(part, total)    (((part) * 100) / (total))
#define RATIO(a, b)             ((a) * 100 / (b))

// 数学常数宏
#define PI              314159/100000
#define PI2             (PI * 2)
#define HALF_PI         (PI / 2)

// ============================================
// 9. 复杂表达式宏
// ============================================
#define CLAMP(x, lo, hi)    ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))
#define LERP(a, b, t)       ((a) + ((b) - (a)) * (t) / 100)
#define MAP(x, in_min, in_max, out_min, out_max) \
    (((x) - (in_min)) * ((out_max) - (out_min)) / ((in_max) - (in_min)) + (out_min))

// 饱和运算宏
#define SAT_ADD(a, b, max)  CLAMP((a) + (b), 0, (max))
#define SAT_SUB(a, b, min)  CLAMP((a) - (b), (min), 255)

// ============================================
// 10. 状态机和标志位宏
// ============================================
#define FLAG_NONE     0
#define FLAG_READ     1
#define FLAG_WRITE    2
#define FLAG_EXEC     4
#define FLAG_ALL      (FLAG_READ | FLAG_WRITE | FLAG_EXEC)

#define HAS_FLAG(flags, f)    (((flags) & (f)) == (f))
#define ADD_FLAG(flags, f)    ((flags) |= (f))
#define REM_FLAG(flags, f)    ((flags) &= ~(f))
#define TOG_FLAG(flags, f)    ((flags) ^= (f))

// 状态转换宏
#define STATE_IDLE      0
#define STATE_RUNNING   1
#define STATE_PAUSED    2
#define STATE_STOPPED   3

#define TRANSITION(cur, next)   ((cur) = (next))
#define IS_STATE(cur, s)        ((cur) == (s))

int main()
{
    int a, b, c, d;
    int flags, state;
    
    printf("=== 复杂宏定义测试 ===\n\n");
    
    // 1. 基础运算宏
    printf("--- 基础运算宏 ---\n");
    a = 15;
    printf("SQUARE(%d) = %d\n", a, SQUARE(a));
    printf("CUBE(%d) = %d\n", a, CUBE(a));
    
    a = 20; b = 7;
    printf("ADD(%d, %d) = %d\n", a, b, ADD(a, b));
    printf("MUL(%d, %d) = %d\n", a, b, MUL(a, b));
    printf("MOD(%d, %d) = %d\n", a, b, MOD(a, b));
    
    // 2. 嵌套宏
    printf("\n--- 嵌套宏 ---\n");
    a = 5;
    printf("DOUBLE(%d) = %d\n", a, DOUBLE(a));
    printf("QUADRUPLE(%d) = %d\n", a, QUADRUPLE(a));
    printf("INC2(%d) = %d\n", a, INC2(a));
    
    // 3. 位操作宏
    printf("\n--- 位操作宏 ---\n");
    a = 0x0A;  // 0000 1010
    printf("BIT_SET(0x%x, 2) = 0x%x\n", a, BIT_SET(a, 2));
    printf("BIT_CLEAR(0xFF, 4) = 0x%x\n", 0xFF, BIT_CLEAR(0xFF, 4));
    printf("BIT_TEST(0x%x, 3) = %d\n", a, BIT_TEST(a, 3));
    
    a = 0x1234;
    printf("LOW_BYTE(0x%x) = 0x%x\n", a, LOW_BYTE(a));
    printf("HIGH_BYTE(0x%x) = 0x%x\n", a, HIGH_BYTE(a));
    b = 0x56;
    printf("MAKE_WORD(0x%x, 0x%x) = 0x%x\n", a, b, MAKE_WORD(HIGH_BYTE(a), b));
    
    // 4. 条件宏
    printf("\n--- 条件宏 ---\n");
    a = -42;
    printf("WHEN_POSITIVE(%d) = %d\n", a, WHEN_POSITIVE(a));
    printf("WHEN_NEGATIVE(%d) = %d\n", a, WHEN_NEGATIVE(a));
    
    a = 100; b = 200;
    printf("GET_MAX(%d, %d) = %d\n", a, b, GET_MAX(a, b));
    printf("GET_MIN(%d, %d) = %d\n", a, b, GET_MIN(a, b));
    
    // 5. 范围宏
    printf("\n--- 范围宏 ---\n");
    a = 150;
    printf("CLAMP(%d, 0, 100) = %d\n", a, CLAMP(a, 0, 100));
    a = 50; b = 100; c = 75;
    printf("MAP(%d, 0, 100, 0, 255) = %d\n", c, MAP(c, 0, 100, 0, 255));
    
    // 6. 标志位宏
    printf("\n--- 标志位宏 ---\n");
    flags = FLAG_NONE;
    printf("初始 flags = 0x%x\n", flags);
    ADD_FLAG(flags, FLAG_READ);
    printf("ADD_FLAG(READ) = 0x%x\n", flags);
    ADD_FLAG(flags, FLAG_WRITE);
    printf("ADD_FLAG(WRITE) = 0x%x\n", flags);
    printf("HAS_FLAG(READ) = %d\n", HAS_FLAG(flags, FLAG_READ));
    printf("HAS_FLAG(EXEC) = %d\n", HAS_FLAG(flags, FLAG_EXEC));
    REM_FLAG(flags, FLAG_READ);
    printf("REM_FLAG(READ) = 0x%x\n", flags);
    
    // 7. 状态机宏
    printf("\n--- 状态机宏 ---\n");
    state = STATE_IDLE;
    printf("初始状态 = %d\n", state);
    TRANSITION(state, STATE_RUNNING);
    printf("TRANSITION(RUNNING) = %d, IS_STATE = %d\n", state, IS_STATE(state, STATE_RUNNING));
    TRANSITION(state, STATE_PAUSED);
    printf("TRANSITION(PAUSED) = %d, IS_STATE = %d\n", state, IS_STATE(state, STATE_PAUSED));
    
    // 8. 饱和运算
    printf("\n--- 饱和运算 ---\n");
    a = 200; b = 100;
    printf("SAT_ADD(%d, %d, 255) = %d\n", a, b, SAT_ADD(a, b, 255));
    a = 50; b = 100;
    printf("SAT_SUB(%d, %d, 0) = %d\n", a, b, SAT_SUB(a, b, 0));
    
    // 9. 百分比和比率
    printf("\n--- 百分比和比率 ---\n");
    a = 75; b = 100;
    printf("PERCENT(%d, %d) = %d%%\n", a, b, PERCENT(a, b));
    a = 3; b = 4;
    printf("RATIO(%d, %d) = %d%%\n", a, b, RATIO(a, b));
    
    // 10. 复杂组合测试
    printf("\n--- 复杂组合测试 ---\n");
    a = 10; b = 20; c = 30;
    d = ADD(MUL(a, b), CUBE(c));
    printf("ADD(MUL(%d,%d), CUBE(%d)) = %d\n", a, b, c, d);
    
    a = 0x0F; b = 0xF0;
    c = MAKE_WORD(HIGH_BYTE(b), LOW_BYTE(a));
    printf("MAKE_WORD(HIGH(0x%x), LOW(0x%x)) = 0x%x\n", b, a, c);
    
    printf("\n=== 测试完成 ===\n");
    getchar();
    return 0;
}
