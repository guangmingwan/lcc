#define const
#define static

typedef int bool;
#define true 1
#define false 0

typedef int PieceType;
typedef int Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef Piece Board[10][9];

Board g_board;

int main() {
    g_board[0][0].type = 2;
    g_board[0][0].color = 1;
    printf("type=%d,color=%d", g_board[0][0].type, g_board[0][0].color);
    return 0;
}
