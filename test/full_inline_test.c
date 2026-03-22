#define const
#define static

typedef int bool;
#define true 1
#define false 0

#define BOARD_ROWS 10
#define BOARD_COLS 9

#define PIECE_EMPTY 0
#define PIECE_KING 1
#define PIECE_ROOK 2
typedef int PieceType;

#define COLOR_RED 0
#define COLOR_BLACK 1
typedef int Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef Piece Board[BOARD_ROWS][BOARD_COLS];

Board g_board;

void init_board(void) {
    g_board[0][0].type = PIECE_ROOK;
    g_board[0][0].color = COLOR_BLACK;
}

int main() {
    printf("before: type=%d\n", g_board[0][0].type);
    init_board();
    printf("after: type=%d,color=%d", g_board[0][0].type, g_board[0][0].color);
    return 0;
}
