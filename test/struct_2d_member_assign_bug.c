typedef struct {
    int type;
    int color;
} Piece;

#define BOARD_ROWS 10
#define BOARD_COLS 9

void copy_board(Piece board[BOARD_ROWS][BOARD_COLS])
{
    Piece test_board[BOARD_ROWS][BOARD_COLS];
    int copy_row;
    int copy_col;

    for (copy_row = 0; copy_row < BOARD_ROWS; copy_row++) {
        for (copy_col = 0; copy_col < BOARD_COLS; copy_col++) {
            test_board[copy_row][copy_col].type = board[copy_row][copy_col].type;
            test_board[copy_row][copy_col].color = board[copy_row][copy_col].color;
        }
    }
}

int main()
{
    Piece board[BOARD_ROWS][BOARD_COLS];
    board[0][0].type = 1;
    board[0][0].color = 2;
    copy_board(board);
    return 0;
}
