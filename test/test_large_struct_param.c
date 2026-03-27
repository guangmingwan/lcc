#encoding utf8
// 测试：大结构体数组作为函数参数传递
// 问题：LavaX 在传递大型结构体数组作为函数参数时数据丢失
// 日期：2026-03-24

#define ROWS 10
#define COLS 9

typedef struct {
    int type;
    int color;
} Piece;

typedef Piece Board[ROWS][COLS];

Board g_board;  // 全局棋盘

// 使用参数传递棋盘
int read_board_param(Board board, int row, int col) {
    return board[row][col].type;
}

// 使用全局变量
int read_board_global(int row, int col) {
    return g_board[row][col].type;
}

void main() {
    int val_param;
    int val_global;
    
    // 初始化全局棋盘
    g_board[0][0].type = 1;
    g_board[0][0].color = 0;
    g_board[5][5].type = 7;
    g_board[5][5].color = 1;
    
    printf("=== 大结构体数组参数传递测试 ===\n");
    
    // 直接访问全局变量
    printf("直接访问 g_board[0][0].type = %d (期望 1)\n", g_board[0][0].type);
    printf("直接访问 g_board[5][5].type = %d (期望 7)\n", g_board[5][5].type);
    
    // 通过全局变量函数访问
    val_global = read_board_global(0, 0);
    printf("全局函数 read_board_global(0,0) = %d (期望 1)\n", val_global);
    
    val_global = read_board_global(5, 5);
    printf("全局函数 read_board_global(5,5) = %d (期望 7)\n", val_global);
    
    // 通过参数传递函数访问
    val_param = read_board_param(g_board, 0, 0);
    printf("参数传递 read_board_param(g_board,0,0) = %d (期望 1)\n", val_param);
    
    val_param = read_board_param(g_board, 5, 5);
    printf("参数传递 read_board_param(g_board,5,5) = %d (期望 7)\n", val_param);
    
    // 判断结果
    if (val_param == 7 && g_board[5][5].type == 7) {
        printf("\n测试通过：大结构体数组参数传递正常\n");
    } else {
        printf("\n测试失败：大结构体数组参数传递有问题\n");
        printf("g_board[5][5].type=%d, val_param=%d\n", g_board[5][5].type, val_param);
    }
    
    exit(0);
}
