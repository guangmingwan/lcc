#encoding utf8
// 测试：使用引用传递大结构体数组
// LavaX 引用可以用于函数形参，避免值传递的问题
// 日期：2026-03-24

#define ROWS 10
#define COLS 9

typedef struct {
    int type;
    int color;
} Piece;

typedef Piece Board[ROWS][COLS];

Board g_board;  // 全局棋盘

// 使用引用传递棋盘（LavaX 特性）
int read_board_ref(Board &board, int row, int col) {
    return board[row][col].type;
}

// 使用值传递棋盘
int read_board_value(Board board, int row, int col) {
    return board[row][col].type;
}

// 使用全局变量
int read_board_global(int row, int col) {
    return g_board[row][col].type;
}

void main() {
    int val_ref;
    int val_value;
    int val_global;
    
    // 初始化全局棋盘
    g_board[0][0].type = 1;
    g_board[0][0].color = 0;
    g_board[5][5].type = 7;
    g_board[5][5].color = 1;
    
    printf("=== 引用传递 vs 值传递测试 ===\n");
    
    // 直接访问全局变量
    printf("g_board[5][5].type = %d (期望 7)\n", g_board[5][5].type);
    
    // 通过全局变量函数访问
    val_global = read_board_global(5, 5);
    printf("全局函数 = %d (期望 7)\n", val_global);
    
    // 通过值传递函数访问
    val_value = read_board_value(g_board, 5, 5);
    printf("值传递 = %d (期望 7)\n", val_value);
    
    // 通过引用传递函数访问
    val_ref = read_board_ref(g_board, 5, 5);
    printf("引用传递 = %d (期望 7)\n", val_ref);
    
    // 判断结果
    if (val_ref == 7) {
        printf("\n测试通过：引用传递正常工作\n");
    } else {
        printf("\n测试失败：引用传递有问题\n");
    }
    
    exit(0);
}
