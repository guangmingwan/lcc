#encoding utf8

typedef int PieceType;
typedef int Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef Piece Board[10][9];

Board g_board;  /* 全局变量, 成员是 int 类型 */

int main() {
    g_board[0][0].type = 2;  /* PIECE_ROOK */
    g_board[0][0].color = 1;  /* COLOR_BLACK */
    printf("type=%d,color=%d", g_board[0][0].type, g_board[0][0].color);
    return 0;
}
