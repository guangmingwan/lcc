#encoding utf8
// 测试 typedef 和 enum 功能

// 测试 enum 定义
typedef enum {
    DIFFICULTY_MENU_ACTIVE,
    DIFFICULTY_MENU_HIDDEN
} DifficultyMenuState;

enum {
    PIECE_EMPTY = 0,
    PIECE_KING,
    PIECE_ROOK,
    PIECE_CANNON,
    PIECE_KNIGHT,
    PIECE_ELEPHANT,
    PIECE_ADVISOR,
    PIECE_PAWN
};

// 测试带名称的 enum
typedef enum {
    COLOR_NONE = -1,
    COLOR_RED = 0,
    COLOR_BLACK
} Color;

// 测试 typedef 基本类型
typedef int INT32;
typedef char BYTE;
typedef long DWORD;

// 测试 typedef 指针类型
typedef char* PCHAR;
typedef int* PINT;

// 测试 typedef struct
typedef struct {
    int type;
    Color color;
} Piece;

// 定义一个 struct 用于 typedef
struct Point {
    int x;
    int y;
};

typedef struct Point Point;

int main() {
    INT32 a;
    BYTE b;
    DWORD c;
    PCHAR str;
    PINT ptr;
    Piece piece;
    Point pt;

    // 测试 enum 常量使用
    a = PIECE_KING;
    printf("a = %d\n", a);
    printf("PIECE_KING = %d\n", PIECE_KING);
    printf("PIECE_ROOK = %d\n", PIECE_ROOK);
    printf("PIECE_CANNON = %d\n", PIECE_CANNON);
    getchar();
    // 测试 enum 变量
    a = COLOR_RED;
    printf("COLOR_RED = %d\n", a);
    printf("COLOR_BLACK = %d\n", COLOR_BLACK);

    // 测试 typedef 类型变量
    a = 100;
    b = 'A';
    c = 0x12345678;
    printf("a = %d, b = %c, c = %x\n", a, b, c);
   getchar();
    // 测试 typedef struct
    piece.type = PIECE_KING;
    piece.color = COLOR_RED;
    printf("piece.type = %d, piece.color = %d\n", piece.type, piece.color);

    // 测试 typedef struct
    pt.x = 10;
    pt.y = 20;
    printf("pt.x = %d, pt.y = %d\n", pt.x, pt.y);
    getchar();
    return 0;
}
