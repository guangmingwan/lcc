#encoding utf8

typedef int bool;

typedef enum {
    PIECE_EMPTY = 0,
    PIECE_KING,
    PIECE_ROOK
} PieceType;

typedef enum {
    COLOR_RED = 0,
    COLOR_BLACK
} Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef Piece Board[10][9];

typedef struct {
    Board board;
    Color current_player;
} GameState;

GameState g_state;  /* 全局变量 */

int main() {
    g_state.current_player = COLOR_RED;
    g_state.board[0][0].type = PIECE_ROOK;
    g_state.board[0][0].color = COLOR_BLACK;
    printf("type=%d,color=%d", g_state.board[0][0].type, g_state.board[0][0].color);
    return 0;
}
