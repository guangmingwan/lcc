#encoding utf8

// 测试 enum 各种用法
// 1. 无encoding 2. 有encoding 3. 无初始值 4. 简单初始值 5. 单个初始化 6. 多成员

// 测试1: enum 无初始值，默认从0开始
enum {
    VALUE_A,
    VALUE_B
};

// 测试2: enum 有初始值 = 0
enum {
    VALUE_C = 0,
    VALUE_D
};

// 测试3: enum 初始值 = 1
enum {
    VALUE_E = 1,
    VALUE_F
};

// 测试4: enum 单个成员初始化
enum {
    VALUE_G = 1
};

// 测试5: 多成员 enum 测试
enum {
    PIECE_EMPTY = 0,
    PIECE_KING,
    PIECE_ROOK
};

int main() {
    int a,b,c,d,e,f,g;

    // 无初始值
    a = VALUE_A;
    b = VALUE_B;
    printf("VALUE_A=%d, VALUE_B=%d\n", a, b);

    // =0 初始
    c = VALUE_C;
    d = VALUE_D;
    printf("VALUE_C=%d, VALUE_D=%d\n", c, d);

    // =1 初始
    e = VALUE_E;
    f = VALUE_F;
    printf("VALUE_E=%d, VALUE_F=%d\n", e, f);

    // 单个初始化
    g = VALUE_G;
    printf("VALUE_G=%d\n", g);

    // 多成员enum
    printf("PIECE_EMPTY=%d, PIECE_KING=%d, PIECE_ROOK=%d\n",
           PIECE_EMPTY, PIECE_KING, PIECE_ROOK);
    return 0;
}
