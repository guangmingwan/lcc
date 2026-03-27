#encoding utf8
/**
 * @file test_extern_no_extern.c
 * @brief 测试 LavaX 兼容写法：不使用 extern
 * 
 * LavaX 的解决方案：
 * - 不使用 extern 声明
 * - 变量只在一个地方定义
 * - 如果需要共享，在需要的地方直接定义（LavaX 是单文件编译）
 */

/* 正确的 LavaX 写法：直接定义变量 */
int g_shared_var = 42;
extern int g_shared_var;
int main() {
    printf("g_shared_var = %d\n", g_shared_var);
    g_shared_var = 100;
    printf("after modify, g_shared_var = %d\n", g_shared_var);
    return 0;
}
