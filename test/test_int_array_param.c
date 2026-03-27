/**
 * @file test_int_array_param.c
 * @brief 测试 int 数组作为函数参数传递
 * 
 * 测试目标：验证 LavaX 编译器是否正确支持 int 数组参数传递
 */

#encoding utf8
/* 全局 int 数组 */
int g_int_array[10];

/* 初始化全局数组 */
void init_global_array()
{
    int i;
    for (i = 0; i < 10; i++) {
        g_int_array[i] = i * 10;
    }
}

/* 打印全局数组 */
void print_global_array()
{
    int i;
    printf("全局数组: ");
    for (i = 0; i < 10; i++) {
        printf("%d ", g_int_array[i]);
    }
    printf("\n");
}

/* 测试：int 数组作为参数传递 */
void print_int_array_param(int arr[10])
{
    int i;
    printf("参数数组: ");
    for (i = 0; i < 10; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

/* 测试：修改 int 数组参数 */
void modify_int_array_param(int arr[])
{
    int i;
    printf("修改参数数组...\n");
    for (i = 0; i < 10; i++) {
        arr[i] = arr[i] + 100;
    }
}

int main()
{
    int local_array[10];
    int i;
    
    printf("=== int 数组参数传递测试 ===\n\n");
    
    /* 初始化局部数组 */
    printf("1. 初始化局部数组\n");
    for (i = 0; i < 10; i++) {
        local_array[i] = i + 1;
    }
    printf("局部数组: ");
    for (i = 0; i < 10; i++) {
        printf("%d ", local_array[i]);
    }
    printf("\n\n");
    
    /* 测试：传递全局数组给函数 */
    printf("2. 测试传递全局数组\n");
    init_global_array();
    print_global_array();
    printf("调用 print_int_array_param(g_int_array):\n");
    print_int_array_param(g_int_array);
    printf("\n");
    
    /* 测试：传递局部数组给函数 */
    printf("3. 测试传递局部数组\n");
    printf("调用 print_int_array_param(local_array):\n");
    print_int_array_param(local_array);
    printf("\n");
    
    /* 测试：修改参数数组 */
    printf("4. 测试修改参数数组\n");
    printf("修改前 local_array: ");
    for (i = 0; i < 10; i++) {
        printf("%d ", local_array[i]);
    }
    printf("\n");
    
    modify_int_array_param(&local_array);
    
    printf("修改后 local_array: ");
    for (i = 0; i < 10; i++) {
        printf("%d ", local_array[i]);
    }
    printf("\n\n");
    
    /* 测试结果 */
    printf("=== 测试完成 ===\n");
    printf("如果所有输出正确，说明 int 数组参数传递正常工作\n");
    
    return 0;
}
