typedef int bool;

typedef enum {
    PIECE_EMPTY = 0,
    PIECE_KING,
    PIECE_ROOK,
    PIECE_CANNON,
    PIECE_KNIGHT,
    PIECE_ELEPHANT,
    PIECE_ADVISOR,
    PIECE_PAWN
} PieceType;

typedef enum {
    COLOR_NONE = -1,
    COLOR_RED = 0,
    COLOR_BLACK
} Color;

typedef struct {
    PieceType type;
    Color color;
} Piece;

typedef Piece Board[10][9];

typedef struct {
    int from_row, from_col;
    int to_row, to_col;
} Move;

typedef struct {
    Move move;
    Piece captured_piece;
} MoveRecord;

typedef struct {
    long hash;
    bool is_check;
    bool is_chase;
    Move move;
} PositionRecord;

typedef struct {
    Board board;
    Color current_player;
    bool in_check;
    int move_count;
    bool game_over;
    bool has_last_move;
    Move last_move;
    bool has_prev_move;
    Move prev_move;
    MoveRecord move_history[200];
    int history_count;
    int current_history_index;
    PositionRecord position_history[1000];
    int position_history_count;
} GameState;

Color get_opponent(Color color) {
    return color == COLOR_RED ? COLOR_BLACK : COLOR_RED;
}

int main() {
    GameState state;
    state.current_player = COLOR_RED;
    state.board[0][0].type = PIECE_KING;
    state.board[0][0].color = COLOR_RED;
    state.move_count = 0;
    state.game_over = 0;
    return 0;
}
