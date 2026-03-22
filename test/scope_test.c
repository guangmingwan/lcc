// 作用域冲突详细测试
#encoding utf8

// 全局变量
int g_value = 100;
int g_x = 10;
int g_y = 20;

void test1_param_and_global(int a, int b) {
    // 参数名与全局变量不同名
    printf("test1: 参数 a=%d, b=%d\n", a, b);
    printf("test1: 全局 g_value=%d\n", g_value);
    int sum = a + b + g_value;
    printf("test1: sum = a + b + g_value = %d\n", sum);
}

void test2_local_var() {
    // 局部变量与全局变量不同名
    int local_x = g_x + 5;  // 使用全局 g_x
    printf("test2: 局部 local_x = g_x + 5 = %d\n", local_x);
    printf("test2: 全局 g_x=%d, g_y=%d\n", g_x, g_y);
}

void test3_modify_global() {
    // 修改全局变量
    g_x = 999;
    g_y = 888;
    printf("test3: 修改后 g_x=%d, g_y=%d\n", g_x, g_y);
}

void test4_nested_scope() {
    int x = 50;  // 局部变量
    printf("test4: 外层 x=%d\n", x);
    printf("test4: 外层访问全局 g_x=%d\n", g_x);
    
    {
        int y = 60;  // 内层局部变量
        printf("test4: 内层 x=%d, y=%d\n", x, y);
        printf("test4: 内层 g_x=%d, g_y=%d\n", g_x, g_y);
        printf("test4: 内层 x+y=%d\n", x + y);
    }
    
    printf("test4: 回到外层 x=%d, 全局 g_y=%d\n", x, g_y);
}

void test5_func_param(int p, int q) {
    // 参数计算
    int result = p * q;
    printf("test5: 参数 p=%d, q=%d, p*q=%d\n", p, q, result);
    printf("test5: 全局 g_x=%d, g_y=%d\n", g_x, g_y);
}

void test6_same_name_diff_func() {
    int result = 111;
    printf("test6: result=%d\n", result);
}

void test7_same_name_diff_func2() {
    int result = 222;
    printf("test7: result=%d\n", result);
}

void test8_loop_scope() {
    int i = 100;
    printf("test8: 循环前 i=%d\n", i);
    
    int j;
    for (j = 0; j < 3; j = j + 1) {
        printf("test8: 循环 j=%d\n", j);
    }
    
    printf("test8: 循环后 i=%d\n", i);
}

void test9_global_after_modify() {
    printf("test9: 全局 g_value=%d, g_x=%d, g_y=%d\n", g_value, g_x, g_y);
}

void test10_block_scope_detail() {
    int a = 1;
    printf("test10: 最外层 a=%d\n", a);
    
    {
        int b = 2;
        printf("test10: 第一层 a=%d, b=%d\n", a, b);
        
        {
            int c = 3;
            printf("test10: 第二层 a=%d, b=%d, c=%d\n", a, b, c);
            printf("test10: 第二层 a+b+c=%d\n", a + b + c);
        }
        
        printf("test10: 回到第一层 a=%d, b=%d\n", a, b);
    }
    
    printf("test10: 回到最外层 a=%d\n", a);
}

void main() {
    printf("========== 作用域冲突详细测试 ==========\n\n");
    
    printf("[测试 1] 函数参数与全局变量\n");
    test1_param_and_global(50, 60);
    printf("main 中全局 g_value=%d\n\n", g_value);
    
    printf("[测试 2] 局部变量访问全局变量\n");
    test2_local_var();
    printf("\n");
    
    printf("[测试 3] 修改全局变量\n");
    test3_modify_global();
    printf("main 中 g_x=%d, g_y=%d\n\n", g_x, g_y);
    
    printf("[测试 4] 嵌套作用域\n");
    test4_nested_scope();
    printf("\n");
    
    printf("[测试 5] 函数参数计算\n");
    test5_func_param(3, 4);
    printf("main 中全局 g_x=%d, g_y=%d\n\n", g_x, g_y);
    
    printf("[测试 6-7] 不同函数同名变量\n");
    test6_same_name_diff_func();
    test7_same_name_diff_func2();
    printf("\n");
    
    printf("[测试 8] 循环作用域\n");
    test8_loop_scope();
    printf("\n");
    
    printf("[测试 9] 验证全局变量最终值\n");
    test9_global_after_modify();
    printf("\n");
    
    printf("[测试 10] 代码块作用域详解\n");
    test10_block_scope_detail();
    printf("\n");
    
    printf("========== 测试完成 ==========\n");
}
