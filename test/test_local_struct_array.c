#encoding utf8
/**
 * @file test_local_struct_array.c
 * @brief 测试 LavaX 编译器对局部结构体数组的处理
 * 
 * 问题：局部结构体数组变量没有正确初始化或复制
 * 
 * 测试场景：
 * 1. 定义一个包含两个成员的结构体
 * 2. 创建全局结构体数组和局部结构体数组
 * 3. 将全局数组复制到局部数组
 * 4. 验证局部数组是否正确复制
 */
#encoding utf8

/* 定义结构体 */
typedef struct {
    int type;
    int color;
} Piece;

/* 定义棋盘类型 */
#define BOARD_ROWS 10
#define BOARD_COLS 9
typedef Piece Board[BOARD_ROWS][BOARD_COLS];

/* 全局棋盘 */
Board g_board;

/* 全局临时棋盘 */
Board g_temp_board;

/* 初始化全局棋盘 */
void init_global_board()
{
    int i, j;
    for (i = 0; i < BOARD_ROWS; i++)
    {
        for (j = 0; j < BOARD_COLS; j++)
        {
            g_board[i][j].type = 0;
            g_board[i][j].color = 2;
        }
    }
    
    /* 设置一些特殊值 */
    g_board[0][4].type = 1;  /* 黑将 */
    g_board[0][4].color = 1;
    g_board[9][4].type = 1;  /* 红帅 */
    g_board[9][4].color = 0;
    g_board[7][7].type = 3;  /* 红炮 */
    g_board[7][7].color = 0;
}

/**
 * 测试1: 验证全局数组的复制
 * 使用全局临时棋盘
 */
int test_global_array_copy()
{
    int i, j;
    int errors = 0;
    
    printf("=== 测试1: 全局数组复制 ===\n");
    
    /* 复制全局棋盘到全局临时棋盘 */
    for (i = 0; i < BOARD_ROWS; i++)
    {
        for (j = 0; j < BOARD_COLS; j++)
        {
            g_temp_board[i][j].type = g_board[i][j].type;
            g_temp_board[i][j].color = g_board[i][j].color;
        }
    }
    
    /* 验证复制结果 */
    printf("验证全局临时棋盘:\n");
    printf("  g_temp_board[0][4]: type=%d, color=%d (期望: type=1, color=1)\n", 
           g_temp_board[0][4].type, g_temp_board[0][4].color);
    printf("  g_temp_board[9][4]: type=%d, color=%d (期望: type=1, color=0)\n", 
           g_temp_board[9][4].type, g_temp_board[9][4].color);
    printf("  g_temp_board[7][7]: type=%d, color=%d (期望: type=3, color=0)\n", 
           g_temp_board[7][7].type, g_temp_board[7][7].color);
    
    if (g_temp_board[0][4].type != 1 || g_temp_board[0][4].color != 1)
    {
        printf("  [错误] g_temp_board[0][4] 复制失败!\n");
        errors++;
    }
    if (g_temp_board[9][4].type != 1 || g_temp_board[9][4].color != 0)
    {
        printf("  [错误] g_temp_board[9][4] 复制失败!\n");
        errors++;
    }
    if (g_temp_board[7][7].type != 3 || g_temp_board[7][7].color != 0)
    {
        printf("  [错误] g_temp_board[7][7] 复制失败!\n");
        errors++;
    }
    
    if (errors == 0)
    {
        printf("  [通过] 全局数组复制测试通过!\n");
    }
    
    return errors;
}

/**
 * 测试2: 验证局部数组的复制
 * 使用局部结构体数组 - 这是问题所在
 */
int test_local_array_copy()
{
    int i, j;
    int errors = 0;
    
    /* 声明局部结构体数组 */
    Piece local_board[BOARD_ROWS][BOARD_COLS];
    
    printf("\n=== 测试2: 局部数组复制 ===\n");
    
    /* 复制全局棋盘到局部棋盘 */
    printf("复制全局棋盘到局部棋盘...\n");
    for (i = 0; i < BOARD_ROWS; i++)
    {
        for (j = 0; j < BOARD_COLS; j++)
        {
            local_board[i][j].type = g_board[i][j].type;
            local_board[i][j].color = g_board[i][j].color;
        }
    }
    
    /* 验证复制结果 */
    printf("验证局部棋盘:\n");
    printf("  local_board[0][4]: type=%d, color=%d (期望: type=1, color=1)\n", 
           local_board[0][4].type, local_board[0][4].color);
    printf("  local_board[9][4]: type=%d, color=%d (期望: type=1, color=0)\n", 
           local_board[9][4].type, local_board[9][4].color);
    printf("  local_board[7][7]: type=%d, color=%d (期望: type=3, color=0)\n", 
           local_board[7][7].type, local_board[7][7].color);
    
    if (local_board[0][4].type != 1 || local_board[0][4].color != 1)
    {
        printf("  [错误] local_board[0][4] 复制失败!\n");
        errors++;
    }
    if (local_board[9][4].type != 1 || local_board[9][4].color != 0)
    {
        printf("  [错误] local_board[9][4] 复制失败!\n");
        errors++;
    }
    if (local_board[7][7].type != 3 || local_board[7][7].color != 0)
    {
        printf("  [错误] local_board[7][7] 复制失败!\n");
        errors++;
    }
    
    if (errors == 0)
    {
        printf("  [通过] 局部数组复制测试通过!\n");
    }
    else
    {
        printf("  [失败] 局部数组复制测试失败! 这是 LavaX 编译器的 bug!\n");
    }
    
    return errors;
}

/**
 * 测试3: 验证局部数组修改后的读取
 */
int test_local_array_modify()
{
    int i, j;
    int errors = 0;
    
    /* 声明局部结构体数组 */
    Piece local_board[BOARD_ROWS][BOARD_COLS];
    
    printf("\n=== 测试3: 局部数组修改后读取 ===\n");
    
    /* 复制全局棋盘到局部棋盘 */
    for (i = 0; i < BOARD_ROWS; i++)
    {
        for (j = 0; j < BOARD_COLS; j++)
        {
            local_board[i][j].type = g_board[i][j].type;
            local_board[i][j].color = g_board[i][j].color;
        }
    }
    
    printf("修改前: local_board[5][5]: type=%d, color=%d\n", 
           local_board[5][5].type, local_board[5][5].color);
    
    /* 修改局部数组 */
    local_board[5][5].type = 3;
    local_board[5][5].color = 0;
    
    printf("修改后: local_board[5][5]: type=%d, color=%d (期望: type=3, color=0)\n", 
           local_board[5][5].type, local_board[5][5].color);
    
    /* 再次验证原来的值是否还在 */
    printf("验证其他位置:\n");
    printf("  local_board[0][4]: type=%d, color=%d (期望: type=1, color=1)\n", 
           local_board[0][4].type, local_board[0][4].color);
    printf("  local_board[9][4]: type=%d, color=%d (期望: type=1, color=0)\n", 
           local_board[9][4].type, local_board[9][4].color);
    
    if (local_board[5][5].type != 3 || local_board[5][5].color != 0)
    {
        printf("  [错误] local_board[5][5] 修改后读取失败!\n");
        errors++;
    }
    if (local_board[0][4].type != 1 || local_board[0][4].color != 1)
    {
        printf("  [错误] local_board[0][4] 在修改其他位置后值改变!\n");
        errors++;
    }
    if (local_board[9][4].type != 1 || local_board[9][4].color != 0)
    {
        printf("  [错误] local_board[9][4] 在修改其他位置后值改变!\n");
        errors++;
    }
    
    if (errors == 0)
    {
        printf("  [通过] 局部数组修改测试通过!\n");
    }
    else
    {
        printf("  [失败] 局部数组修改测试失败! 这是 LavaX 编译器的 bug!\n");
    }
    
    return errors;
}

/**
 * 测试4: 作为参数传递给函数
 * 使用 typedef 定义的数组类型 Board 作为参数
 **/
void modify_board_in_func(Board board, int row, int col, int new_type, int new_color)
{
    board[row][col].type = new_type;
    board[row][col].color = new_color;
}

int test_board_as_parameter()
{
    int i, j;
    int errors = 0;
    
    /* 声明局部结构体数组 */
    Piece local_board[BOARD_ROWS][BOARD_COLS];
    
    printf("\n=== 测试4: 结构体数组作为参数传递 ===\n");
    
    /* 复制全局棋盘到局部棋盘 */
    for (i = 0; i < BOARD_ROWS; i++)
    {
        for (j = 0; j < BOARD_COLS; j++)
        {
            local_board[i][j].type = g_board[i][j].type;
            local_board[i][j].color = g_board[i][j].color;
        }
    }
    
    printf("传递前: local_board[3][3]: type=%d, color=%d\n", 
    local_board[3][3].type, local_board[3][3].color);
    
    /* 将局部数组传递给函数并修改，使用 & 取地址 */
    modify_board_in_func(local_board, 3, 3, 7, 0);
    
    printf("传递后: local_board[3][3]: type=%d, color=%d (期望: type=7, color=0)\n", 
           local_board[3][3].type, local_board[3][3].color);
    
    if (local_board[3][3].type != 7 || local_board[3][3].color != 0)
    {
        printf("  [错误] 结构体数组作为参数传递后修改失败!\n");
        errors++;
    }
    
    if (errors == 0)
    {
        printf("  [通过] 结构体数组参数传递测试通过!\n");
    }
    else
    {
        printf("  [失败] 结构体数组参数传递测试失败!\n");
    }
    
    return errors;
}

/**
 * 测试5: 使用显式数组形式作为参数
 * 参数形式: Piece board[][BOARD_COLS]
 **/
void modify_board_explicit(Piece board[][BOARD_COLS], int row, int col, int new_type, int new_color)
{
    board[row][col].type = new_type;
    board[row][col].color = new_color;
}

int test_explicit_array_param()
{
    int i, j;
    int errors = 0;
    
    /* 声明局部结构体数组 */
    Piece local_board[BOARD_ROWS][BOARD_COLS];
    
    printf("\n=== 测试5: 显式数组形式作为参数 (Piece board[][BOARD_COLS]) ===\n");
    
    /* 复制全局棋盘到局部棋盘 */
    for (i = 0; i < BOARD_ROWS; i++)
    {
        for (j = 0; j < BOARD_COLS; j++)
        {
            local_board[i][j].type = g_board[i][j].type;
            local_board[i][j].color = g_board[i][j].color;
        }
    }
    
    printf("传递前: local_board[6][6]: type=%d, color=%d\n", 
    local_board[6][6].type, local_board[6][6].color);
    
    /* 将局部数组传递给函数并修改 */
    modify_board_explicit(local_board, 6, 6, 5, 1);
    
    printf("传递后: local_board[6][6]: type=%d, color=%d (期望: type=5, color=1)\n", 
           local_board[6][6].type, local_board[6][6].color);
    
    if (local_board[6][6].type != 5 || local_board[6][6].color != 1)
    {
        printf("  [错误] 显式数组参数传递后修改失败!\n");
        errors++;
    }
    
    if (errors == 0)
    {
        printf("  [通过] 显式数组参数传递测试通过!\n");
    }
    else
    {
        printf("  [失败] 显式数组参数传递测试失败!\n");
    }
    
    return errors;
}

int main()
{
    int total_errors = 0;
    int test_errors;
    
    printf("============================================\n");
    printf("LavaX 编译器局部结构体数组测试\n");
    printf("============================================\n\n");
    
    /* 初始化全局棋盘 */
    printf("初始化全局棋盘...\n");
    init_global_board();
    printf("全局棋盘初始化完成:\n");
    printf("  g_board[0][4]: type=%d, color=%d (黑将)\n", 
           g_board[0][4].type, g_board[0][4].color);
    printf("  g_board[9][4]: type=%d, color=%d (红帅)\n", 
           g_board[9][4].type, g_board[9][4].color);
    printf("  g_board[7][7]: type=%d, color=%d (红炮)\n", 
           g_board[7][7].type, g_board[7][7].color);
    printf("\n");
    
    /* 运行测试 */
    test_errors = test_global_array_copy();
    total_errors += test_errors;
    
    test_errors = test_local_array_copy();
    total_errors += test_errors;
    
    test_errors = test_local_array_modify();
    total_errors += test_errors;
    
    test_errors = test_board_as_parameter();
    total_errors += test_errors;
    
    test_errors = test_explicit_array_param();
    total_errors += test_errors;
    
    /* 输出总结 */
    printf("\n============================================\n");
    printf("测试总结\n");
    printf("============================================\n");
    if (total_errors == 0)
    {
        printf("所有测试通过! LavaX 编译器对局部结构体数组的处理正确。\n");
    }
    else
    {
        printf("发现 %d 个错误! LavaX 编译器在处理局部结构体数组时存在问题。\n", total_errors);
        printf("\n建议修复:\n");
        printf("1. 检查局部结构体数组的内存分配\n");
        printf("2. 检查结构体成员的复制是否正确\n");
        printf("3. 考虑使用全局数组替代局部结构体数组\n");
    }
    
    return total_errors;
}
