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

int main() {
    Board board;
    board[0][0].type = PIECE_KING;
    board[0][0].color = COLOR_RED;
    return 0;
}
