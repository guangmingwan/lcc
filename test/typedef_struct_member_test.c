typedef int bool;

typedef enum {
    PIECE_EMPTY = 0,
    PIECE_KING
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

int main() {
    GameState state;
    state.current_player = COLOR_RED;
    state.board[0][0].type = PIECE_KING;
    state.board[0][0].color = COLOR_RED;
    printf("%d,%d", state.board[0][0].type, state.board[0][0].color);
    return 0;
}
