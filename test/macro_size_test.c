#define BOARD_ROWS 10
#define BOARD_COLS 9

typedef int PieceType;
typedef int Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef Piece Board[BOARD_ROWS][BOARD_COLS];

Board g_board;

int main() {
    g_board[0][0].type = 2;
    g_board[0][0].color = 1;
    printf("type=%d,color=%d", g_board[0][0].type, g_board[0][0].color);
    return 0;
}
