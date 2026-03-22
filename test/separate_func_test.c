#define const
#define static

typedef int bool;
#define true 1
#define false 0

#define PIECE_ROOK 2
#define COLOR_BLACK 1
typedef int PieceType;
typedef int Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef Piece Board[10][9];

Board g_board;

void init_board(void) {
    g_board[0][0].type = PIECE_ROOK;
    g_board[0][0].color = COLOR_BLACK;
}

int main() {
    init_board();
    printf("type=%d,color=%d", g_board[0][0].type, g_board[0][0].color);
    return 0;
}
