typedef int PieceType;
typedef int Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef Piece Board[10][9];

Board g_board;

void init_board(void) {
    Piece *p;
    p = &g_board[0][0];
    p->type = 2;
    p->color = 1;
}

int main() {
    init_board();
    printf("type=%d,color=%d", g_board[0][0].type, g_board[0][0].color);
    return 0;
}
