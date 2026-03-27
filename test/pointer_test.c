typedef int PieceType;
typedef int Color;

typedef struct
{
    PieceType type;
    Color color;
} Piece;

typedef Piece Board[10][9];

Board g_board;
int array_int[10][9];
void init_board(void)
{
    Piece *p;
    int *pint;
    Piece newP;
    pint = &array_int[0][0];
    *pint = 1;

    printf("pint=%d\n", *pint);

    array_int[0][0] = 2;

    printf("pint=%d\n", *pint);

    printf("array_int[0][0]=%d\n", array_int[0][0]);

    newP.type = 3;
    newP.color = 2;
    g_board[0][0] = newP;

    p = &g_board[1][1];
    (*p).type = 4;
    p->color = 3;
}

int main()
{
    init_board();
    printf("type=%d,color=%d\n", g_board[0][0].type, g_board[0][0].color);
    printf("type=%d,color=%d\n", g_board[1][1].type, g_board[1][1].color);
    return 0;
}
