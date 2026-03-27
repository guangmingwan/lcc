#encoding utf8
/**
 * @file test_nested_struct_access.c
 * @brief 测试 LavaX 对嵌套结构体成员访问的支持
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

int main() {
    int fr;
    int fc;
    int val;
    
    /* 测试嵌套结构体成员访问 */
    g_results[0].move.from_row = 1;
    g_results[0].move.from_col = 2;
    g_results[0].value = 100;
    
    /* 尝试读取 */
    fr = g_results[0].move.from_row;
    fc = g_results[0].move.from_col;
    val = g_results[0].value;
    
    printf("fr=%d, fc=%d, val=%d\n", fr, fc, val);
    return 0;
}
