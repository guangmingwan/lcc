#encoding utf8
/**
 * @file test_struct_ptr_param2.c
 * @brief 测试 LavaX 对结构体指针参数的解决方案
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

int test_func(OuterStruct results[], int count) {
    int fr;
    int fc;
    int i;
    int mr;
    int mc;
    int v;
    
    for (i = 0; i < count; i++) {
        /* 先访问第一层成员到临时变量 */
        mr = results[i].move.from_row;
        mc = results[i].move.from_col;
        v = results[i].value;
        printf("i=%d, mr=%d, mc=%d, v=%d\n", i, mr, mc, v);
    }
    
    return 0;
}

int main() {
    g_results[0].move.from_row = 1;
    g_results[0].move.from_col = 2;
    g_results[0].value = 100;
    
    test_func(g_results, 1);
    return 0;
}
