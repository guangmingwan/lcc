#encoding utf8

typedef int bool;
#define true 1
#define false 0

#define BOARD_ROWS 10
#define BOARD_COLS 9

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

typedef struct {
    int from_row, from_col;
    int to_row, to_col;
} Move;

Color get_opponent(Color color)
{
    if (color == COLOR_RED) {
        return COLOR_BLACK;
    }
    return COLOR_RED;
}

bool is_square_attacked(Piece board[BOARD_ROWS][BOARD_COLS], int target_row, int target_col, Color attacker_color)
{
    board[0][0].type = board[0][0].type;
    target_row = target_row;
    target_col = target_col;
    attacker_color = attacker_color;
    return false;
}

int get_piece_value_dynamic(PieceType type, int move_count)
{
    type = type;
    move_count = move_count;
    return 1;
}

char* get_piece_char(Piece* piece)
{
    piece = piece;
    return "P";
}

void make_move(Piece board[BOARD_ROWS][BOARD_COLS], int from_row, int from_col, int to_row, int to_col)
{
    board[to_row][to_col].type = board[from_row][from_col].type;
    board[to_row][to_col].color = board[from_row][from_col].color;
    board[from_row][from_col].type = PIECE_EMPTY;
    board[from_row][from_col].color = COLOR_NONE;
}

int evaluate_move_safety(Piece board[BOARD_ROWS][BOARD_COLS], Move move, Color color)
{
    Piece from_piece;
    Piece temp_board[BOARD_ROWS][BOARD_COLS];
    Color opponent;
    int safety_score;
    bool was_attacked;
    bool still_attacked_by_any;
    int before_other_loss;
    int after_other_loss;
    int saved_loss;
    int piece_value;
    int r;
    int c;
    int pr;
    int pc;
    Piece friendly;
    Piece protector;
    bool has_protection;
    int copy_row;
    int copy_col;

    from_piece.type = board[move.from_row][move.from_col].type;
    from_piece.color = board[move.from_row][move.from_col].color;
    printf("评估 %s 走棋的安全性 %d,%d -> %d,%d\n", get_piece_char(&from_piece), move.from_row, move.from_col, move.to_row, move.to_col);

    for (copy_row = 0; copy_row < BOARD_ROWS; copy_row++) {
        for (copy_col = 0; copy_col < BOARD_COLS; copy_col++) {
            temp_board[copy_row][copy_col].type = board[copy_row][copy_col].type;
            temp_board[copy_row][copy_col].color = board[copy_row][copy_col].color;
        }
    }

    make_move(temp_board, move.from_row, move.from_col, move.to_row, move.to_col);

    opponent = get_opponent(color);
    safety_score = 0;

    switch (from_piece.type) {
        case PIECE_ROOK: safety_score += 100; break;
        case PIECE_KNIGHT: safety_score += 90; break;
        case PIECE_CANNON: safety_score += 85; break;
        case PIECE_ELEPHANT: safety_score += 50; break;
        case PIECE_ADVISOR: safety_score += 50; break;
        case PIECE_KING: safety_score += 30; break;
        case PIECE_PAWN: safety_score += 10; break;
        default: break;
    }

    was_attacked = is_square_attacked(board, move.from_row, move.from_col, opponent);
    if (was_attacked) {
        still_attacked_by_any = is_square_attacked(temp_board, move.to_row, move.to_col, opponent);
        if (!still_attacked_by_any) {
            before_other_loss = 0;
            for (r = 0; r < BOARD_ROWS; r++) {
                for (c = 0; c < BOARD_COLS; c++) {
                    if (r == move.from_row && c == move.from_col) {
                        continue;
                    }
                    friendly.type = board[r][c].type;
                    friendly.color = board[r][c].color;
                    if (friendly.color == color && friendly.type != PIECE_EMPTY) {
                        if (is_square_attacked(board, r, c, opponent)) {
                            has_protection = false;
                            for (pr = 0; pr < BOARD_ROWS; pr++) {
                                for (pc = 0; pc < BOARD_COLS; pc++) {
                                    protector.type = board[pr][pc].type;
                                    protector.color = board[pr][pc].color;
                                    if (protector.color == color && protector.type != PIECE_EMPTY) {
                                        has_protection = true;
                                        break;
                                    }
                                }
                                if (has_protection) {
                                    break;
                                }
                            }
                            if (!has_protection) {
                                before_other_loss += get_piece_value_dynamic(friendly.type, 0);
                            }
                        }
                    }
                }
            }

            after_other_loss = 0;
            for (r = 0; r < BOARD_ROWS; r++) {
                for (c = 0; c < BOARD_COLS; c++) {
                    if (r == move.to_row && c == move.to_col) {
                        continue;
                    }
                    friendly.type = temp_board[r][c].type;
                    friendly.color = temp_board[r][c].color;
                    if (friendly.color == color && friendly.type != PIECE_EMPTY) {
                        if (is_square_attacked(temp_board, r, c, opponent)) {
                            has_protection = false;
                            for (pr = 0; pr < BOARD_ROWS; pr++) {
                                for (pc = 0; pc < BOARD_COLS; pc++) {
                                    protector.type = temp_board[pr][pc].type;
                                    protector.color = temp_board[pr][pc].color;
                                    if (protector.color == color && protector.type != PIECE_EMPTY) {
                                        has_protection = true;
                                        break;
                                    }
                                }
                                if (has_protection) {
                                    break;
                                }
                            }
                            if (!has_protection) {
                                after_other_loss += get_piece_value_dynamic(friendly.type, 0);
                            }
                        }
                    }
                }
            }

            saved_loss = before_other_loss - after_other_loss;
            safety_score += saved_loss;
            if (saved_loss > 0) {
                safety_score += saved_loss;
                piece_value = get_piece_value_dynamic(from_piece.type, 0);
                safety_score += piece_value + 100;
            }
        }
    }

    return safety_score;
}

int main()
{
    Piece board[BOARD_ROWS][BOARD_COLS];
    Move move;

    board[0][0].type = PIECE_ROOK;
    board[0][0].color = COLOR_RED;
    move.from_row = 0;
    move.from_col = 0;
    move.to_row = 0;
    move.to_col = 1;
    return evaluate_move_safety(board, move, COLOR_RED);
}
