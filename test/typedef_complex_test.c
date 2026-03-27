#encoding utf8
#define BOARD_ROWS 10
#define BOARD_COLS 9

typedef int bool;
#define MAX_MOVES 200
#define MAX_DEPTH 5  // 根据 FC 硬件限制，最大搜索深度 5 层
#define MAX_HISTORY 200

// 杀手走法和历史启发相关常量
#define KILLER_MOVES_PER_DEPTH 2  // 每层存储 2 个杀手走法
#define HISTORY_TABLE_SIZE 14 * 9 * 10 * 9  // 棋子类型*起始位置*目标位置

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

typedef Piece Board[BOARD_ROWS][BOARD_COLS];

typedef struct {
    int from_row, from_col;
    int to_row, to_col;
} Move;

// 悔棋记录结构（包含吃子信息）
typedef struct {
    Move move;
    Piece captured_piece;  // 被吃掉的棋子
} MoveRecord;

#define MAX_POSITION_HISTORY 1000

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
    bool has_prev_move;  // 是否有上一步走法
    Move prev_move;      // 上一步走法（用于显示双方走棋标记）
    MoveRecord move_history[MAX_HISTORY];  // 使用 MoveRecord 记录吃子信息
    int history_count;
    int current_history_index;  // 当前悔棋位置索引（支持向前/向后悔棋）
    PositionRecord position_history[MAX_POSITION_HISTORY];
    int position_history_count;
} GameState;

// 棋子价值表
// extern const int PIECE_VALUES_PY[];  // 编译器不支持 extern const
// extern const int PIECE_VALUES_FC[];

// 动态获取棋子价值（根据开局阶段调整）
int get_piece_value_dynamic(PieceType type, int move_count);
// 设置当前回合数

// 棋子中文名称
// extern char* PIECE_NAMES[];  // 编译器不支持 extern const

// 位置加成表
// extern int POSITION_BONUS[BOARD_ROWS][BOARD_COLS];  // 编译器不支持 extern

// 函数声明
Color get_opponent(Color color);
bool is_in_palace(int row, int col, Color color);
bool can_attack_square(Board board, int row, int col, Color attacker_color);
int evaluate_position(Board board, Color color);
void initialize_position_bonus();
char* get_piece_char(Piece piece);
bool is_in_check(Board board, Color color);
bool has_piece_under_threat(Board board, Color color);  // 检查是否有棋子被威胁
bool has_capture_opportunity(Board board, Color color);  // 检查是否有吃子机会
bool has_check_opportunity(Board board, Color color);  // 检查是否有将军机会
bool is_facing_kings(Board board);
bool find_king(Board board, Color color, int *row, int *col);
bool is_valid_move_basic(Board board, int from_row, int from_col, int to_row, int to_col);
 
int generate_moves(Board board, Color color, Move *moves, int max_moves);
bool move_causes_chase(Board board, Move move, Color color);
bool make_move(Board board, int from_row, int from_col, int to_row, int to_col);
char* move_to_notation(Move move, char* buffer);
char* move_to_chinese_notation(Move move, Board board, char* buffer);  // 标准棋谱记法
bool is_valid_move(Board board, int from_row, int from_col, int to_row, int to_col);
void init_board(Board board);
void print_board(Board board);
long compute_board_hash(Board board);
void init_position_history(GameState* state);
bool is_valid_position(int row, int col);
void record_move_to_history(GameState* state, Move move);
bool is_perpetual_check(GameState* state);
bool is_perpetual_chase(GameState* state);
void add_to_move_history(Move move);
void reset_search_history(void);  // 重置搜索历史（调试用）
Move ai_move(GameState* state, int max_depth, int timeout_seconds);

// 求和判断
bool should_ai_accept_draw(Board board);

// 悔棋功能
void undo_move_game(GameState* state);      // 撤销一步
void redo_move_game(GameState* state);      // 恢复一步（向前）
void init_game_state(GameState* state);     // 初始化游戏状态

// 历史记录
void reset_history_length(void);

// 杀手走法和历史启发
typedef struct {
    Move moves[KILLER_MOVES_PER_DEPTH];
    int count;
} KillerMove;

typedef struct {
    int from_row, from_col, to_row, to_col;
    int value;
} HistoryEntry;

// 杀手走法表和历史启发表管理
void init_killer_moves(void);
void init_history_table(void);
void add_killer_move(Move move, int depth);
void update_history_table(Move move, int depth, int bonus);
int get_history_value(Move move);
KillerMove* get_killer_moves_at_depth(int depth);

// SEE 静态交换评估
int see_evaluate(Board board, Move move, Color color);

int main() {
    // 1. typedef int bool - 基本类型别名
    bool is_valid = 1;
    bool is_game_over = 0;
    
    // 2. typedef enum PieceType - 枚举类型
    PieceType piece_type;
    piece_type = PIECE_KING;
    PieceType piece2 = PIECE_ROOK;
    PieceType piece3 = PIECE_CANNON;
    PieceType piece4 = PIECE_KNIGHT;
    PieceType piece5 = PIECE_ELEPHANT;
    PieceType piece6 = PIECE_ADVISOR;
    PieceType piece7 = PIECE_PAWN;
    PieceType piece8 = PIECE_EMPTY;
    
    // 3. typedef enum Color - 枚举类型
    Color color;
    color = COLOR_RED;
    Color color2 = COLOR_BLACK;
    Color color3 = COLOR_NONE;
    
    // 4. typedef struct Piece - 结构体类型
    Piece piece;
    piece.type = PIECE_ROOK;
    piece.color = COLOR_RED;
    
    Piece black_king;
    black_king.type = PIECE_KING;
    black_king.color = COLOR_BLACK;
    
    Piece empty_piece;
    empty_piece.type = PIECE_EMPTY;
    empty_piece.color = COLOR_NONE;
    
    // 5. typedef Piece Board[BOARD_ROWS][BOARD_COLS] - 数组类型别名
    Board board;
    // 初始化棋盘
    int i, j;
    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            board[i][j].type = PIECE_EMPTY;
            board[i][j].color = COLOR_NONE;
        }
    }
    // 放置一些棋子
    board[0][0].type = PIECE_ROOK;
    board[0][0].color = COLOR_BLACK;
    board[9][0].type = PIECE_ROOK;
    board[9][0].color = COLOR_RED;
    board[0][4].type = PIECE_KING;
    board[0][4].color = COLOR_BLACK;
    board[9][4].type = PIECE_KING;
    board[9][4].color = COLOR_RED;
    
    // 6. typedef struct Move - 结构体类型
    Move move;
    move.from_row = 9;
    move.from_col = 0;
    move.to_row = 7;
    move.to_col = 0;
    
    Move move2;
    move2.from_row = 0;
    move2.from_col = 1;
    move2.to_row = 2;
    move2.to_col = 2;
    
    // 7. typedef struct MoveRecord - 包含嵌套结构体
    MoveRecord record;
    record.move = move;
    record.captured_piece.type = PIECE_PAWN;
    record.captured_piece.color = COLOR_BLACK;
    
    MoveRecord record2;
    record2.move.from_row = 7;
    record2.move.from_col = 7;
    record2.move.to_row = 5;
    record2.move.to_col = 7;
    record2.captured_piece.type = PIECE_EMPTY;
    record2.captured_piece.color = COLOR_NONE;
    
    // 8. typedef struct PositionRecord - 包含多种类型成员
    PositionRecord pos_record;
    pos_record.hash = 12345678L;
    pos_record.is_check = 1;
    pos_record.is_chase = 0;
    pos_record.move = move;
    
    PositionRecord pos_record2;
    pos_record2.hash = 87654321L;
    pos_record2.is_check = 0;
    pos_record2.is_chase = 1;
    pos_record2.move.from_row = 2;
    pos_record2.move.from_col = 1;
    pos_record2.move.to_row = 3;
    pos_record2.move.to_col = 3;
    
    // 9. typedef struct GameState - 复杂结构体（包含数组、嵌套结构体等）
    GameState game_state;
    // 初始化棋盘
    for (i = 0; i < BOARD_ROWS; i++) {
        for (j = 0; j < BOARD_COLS; j++) {
            game_state.board[i][j].type = PIECE_EMPTY;
            game_state.board[i][j].color = COLOR_NONE;
        }
    }
    game_state.current_player = COLOR_RED;
    game_state.in_check = 0;
    game_state.move_count = 0;
    game_state.game_over = 0;
    game_state.has_last_move = 0;
    game_state.last_move = move;
    game_state.has_prev_move = 1;
    game_state.prev_move = move2;
    game_state.history_count = 0;
    game_state.current_history_index = -1;
    game_state.position_history_count = 0;
    
    // 设置一些历史记录
    game_state.move_history[0].move = move;
    game_state.move_history[0].captured_piece = piece;
    game_state.history_count = 1;
    
    // 设置位置历史
    game_state.position_history[0] = pos_record;
    game_state.position_history_count = 1;
    
    // 10. typedef struct KillerMove - 包含数组的结构体
    KillerMove killer;
    killer.moves[0] = move;
    killer.moves[1] = move2;
    killer.count = 2;
    
    KillerMove killer2;
    killer2.moves[0].from_row = 0;
    killer2.moves[0].from_col = 0;
    killer2.moves[0].to_row = 1;
    killer2.moves[0].to_col = 0;
    killer2.count = 1;
    
    // 11. typedef struct HistoryEntry - 简单结构体
    HistoryEntry history;
    history.from_row = 9;
    history.from_col = 0;
    history.to_row = 7;
    history.to_col = 0;
    history.value = 100;
    
    HistoryEntry history2;
    history2.from_row = 0;
    history2.from_col = 1;
    history2.to_row = 2;
    history2.to_col = 2;
    history2.value = 50;

    printf("typedef_complex: piece=%d/%d move=%d,%d->%d,%d\n",
        piece.type, piece.color,
        move.from_row, move.from_col, move.to_row, move.to_col);
    printf("record.move=%d,%d->%d,%d pos.hash=%d history=%d killer=%d\n",
        record.move.from_row, record.move.from_col,
        record.move.to_row, record.move.to_col,
        (int)pos_record.hash, game_state.position_history_count, killer.count);
    printf("PASS OK!\n");
    
    return 0;
}
