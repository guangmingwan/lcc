
#define BOARD_ROWS 10
#define BOARD_COLS 9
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
    unsigned long long hash;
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
extern const int PIECE_VALUES_PY[];
extern const int PIECE_VALUES_FC[];

// 动态获取棋子价值（根据开局阶段调整）
int get_piece_value_dynamic(PieceType type, int move_count);
// 设置当前回合数

// 棋子中文名称
extern const char* PIECE_NAMES[];

// 位置加成表
extern int POSITION_BONUS[BOARD_ROWS][BOARD_COLS];

// 函数声明
Color get_opponent(Color color);
bool is_in_palace(int row, int col, Color color);
bool can_attack_square(const Board board, int row, int col, Color attacker_color);
int evaluate_position(const Board board, Color color);
void initialize_position_bonus();
const char* get_piece_char(Piece piece);
bool is_in_check(const Board board, Color color);
bool has_piece_under_threat(const Board board, Color color);  // 检查是否有棋子被威胁
bool has_capture_opportunity(const Board board, Color color);  // 检查是否有吃子机会
bool has_check_opportunity(const Board board, Color color);  // 检查是否有将军机会
bool is_facing_kings(const Board board);
bool find_king(const Board board, Color color, int *row, int *col);
bool is_valid_move_basic(const Board board, int from_row, int from_col, int to_row, int to_col);
 
int generate_moves(const Board board, Color color, Move *moves, int max_moves);
bool move_causes_chase(const Board board, Move move, Color color);
bool make_move(Board board, int from_row, int from_col, int to_row, int to_col);
char* move_to_notation(Move move, char* buffer);
char* move_to_chinese_notation(Move move, const Board board, char* buffer);  // 标准棋谱记法
bool is_valid_move(const Board board, int from_row, int from_col, int to_row, int to_col);
void init_board(Board board);
void print_board(const Board board);
unsigned long long compute_board_hash(const Board board);
void init_position_history(GameState* state);
bool is_valid_position(int row, int col);
void record_move_to_history(GameState* state, Move move);
bool is_perpetual_check(GameState* state);
bool is_perpetual_chase(GameState* state);
void add_to_move_history(Move move);
void reset_search_history(void);  // 重置搜索历史（调试用）
Move ai_move(GameState* state, int max_depth, int timeout_seconds);

// 求和判断
bool should_ai_accept_draw(const Board board);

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
int see_evaluate(const Board board, Move move, Color color);


