// 测试 enum 常量值
enum {
    PIECE_EMPTY = 0,
    PIECE_KING,
    PIECE_ROOK
};

int main() {
    int a;
    
    printf("PIECE_EMPTY = %d\n", PIECE_EMPTY);
    printf("PIECE_KING = %d\n", PIECE_KING);
    printf("PIECE_ROOK = %d\n", PIECE_ROOK);
    
    a = PIECE_KING;
    printf("a = %d\n", a);
    getchar();
    return 0;
}
