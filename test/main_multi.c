#include "multi_include_test.h"

Board g_board;

void init_board(void) {
    g_board[0][0].type = PIECE_ROOK;
    g_board[0][0].color = COLOR_BLACK;
}

int main() {
    printf("before: type=%d\n", g_board[0][0].type);
    init_board();
    printf("after: type=%d,color=%d", g_board[0][0].type, g_board[0][0].color);
    return 0;
}
