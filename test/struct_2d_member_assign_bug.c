#encoding utf8

typedef struct {
    int type;
    int color;
} Piece;

#define BOARD_ROWS 10
#define BOARD_COLS 9
Piece board[BOARD_ROWS][BOARD_COLS] = {0,1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};  // 初始化棋盘，示例数据
int array[2][5] = 
    {1,2,3,4,5,
    6,7,8,9,10};
char g_msg[] = "Hello world!";
void copy_board(Piece test_board[BOARD_ROWS][BOARD_COLS])
{
    
    int copy_row;
    int copy_col;
    printf("%s\n", g_msg);
    printf("===copy_board called===\n");
    printf("read global array from array[0][1] = %d\n", array[0][1]);
    printf("board[0][0].type = %d\n", board[0][0].type);
    printf("board[0][0].color = %d\n", board[0][0].color);
    printf("===copy_board starting===\n");
    for (copy_row = 0; copy_row < BOARD_ROWS; copy_row++) {
        for (copy_col = 0; copy_col < BOARD_COLS; copy_col++) {
            test_board[copy_row][copy_col].type = board[copy_row][copy_col].type;
            test_board[copy_row][copy_col].color = board[copy_row][copy_col].color;
            
        }
    }
    printf("===copy_board done===\n");
}
int main()
{
    Piece test_board[BOARD_ROWS][BOARD_COLS];
    board[0][0].type = 1;
    board[0][0].color = 2;
    printf("read global board from main\n");
    printf("board[0][0].type = %d\n", board[0][0].type);
    printf("board[0][0].color = %d\n", board[0][0].color);

    copy_board(&test_board);

    printf("read global board from main\n");
    printf("board[0][0].type = %d\n", board[0][0].type);
    printf("board[0][0].color = %d\n", board[0][0].color);



    test_board[0][0].type = 3;
    test_board[0][0].color = 4;
    printf("read local test_board from main\n");
    printf("test_board[0][0].type = %d\n", test_board[0][0].type);
    printf("test_board[0][0].color = %d\n", test_board[0][0].color);


    board[0][0].type = 3;
    board[0][0].color = 4;
    printf("read local board from main\n");
    printf("board[0][0].type = %d\n", board[0][0].type);
    printf("board[0][0].color = %d\n", board[0][0].color);

    printf("test_board[0][0].type = %d\n", test_board[0][0].type);
    printf("test_board[0][0].color = %d\n", test_board[0][0].color);

    return 0;
}
