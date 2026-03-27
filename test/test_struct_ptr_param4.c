#encoding utf8
/**
 * @file test_struct_ptr_param4.c
 * @brief 测试 LavaX - 使用全局数组替代参数传递
 */

typedef struct {
    int from_row;
    int from_col;
} InnerMove;

typedef struct {
    InnerMove move;
    int value;
} OuterStruct;

OuterStruct g_results[10];

int test_func(int count) {
    int fr;
    int fc;
    int i;
    
    for (i = 0; i < count; i++) {
        /* 使用全局数组 */
        fr = g_results[i].move.from_row;
        fc = g_results[i].move.from_col;
        printf("i=%d, fr=%d, fc=%d\n", i, fr, fc);
    }
    
    return 0;
}

int main() {
    g_results[0].move.from_row = 1;
    g_results[0].move.from_col = 2;
    g_results[0].value = 100;
    
    test_func(1);
    return 0;
}
