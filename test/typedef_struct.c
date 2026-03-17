// 简单测试 typedef struct
typedef struct {
    int type;
    int color;
} Piece;

int main() {
    Piece piece;
    
    piece.type = 1;
    piece.color = 2;
    printf("piece.type = %d, piece.color = %d\n", piece.type, piece.color);
    getchar();
    return 0;
}
