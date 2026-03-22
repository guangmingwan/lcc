int g_board_type[10][9];
int g_board_color[10][9];

void init_board(void) {
    g_board_type[0][0] = 2;  /* PIECE_ROOK */
    g_board_color[0][0] = 1;  /* COLOR_BLACK */
}

int main() {
    init_board();
    printf("type=%d,color=%d", g_board_type[0][0], g_board_color[0][0]);
    return 0;
}
