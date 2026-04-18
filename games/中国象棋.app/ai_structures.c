// ==================== LavaX Chinese Chess AI - Structures ====================
// 辅助函数（全局变量已在主文件中定义）

// ==================== 常量定义 ====================
#define MAX_MOVES 200
#define MAX_DEPTH 64

// 棋子类型
#define PIECE_EMPTY 0
#define PIECE_KING 1
#define PIECE_ROOK 2
#define PIECE_CANNON 3
#define PIECE_KNIGHT 4
#define PIECE_ELEPHANT 5
#define PIECE_ADVISOR 6
#define PIECE_PAWN 7

// 颜色定义
#define COLOR_NONE -1
#define COLOR_RED 0
#define COLOR_BLACK 1

// ==================== 辅助函数 ====================

int ai_get_opponent(int color)
{
	return (color == COLOR_RED) ? COLOR_BLACK : COLOR_RED;
}

int ai_is_valid_pos(int x, int y)
{
	return (x >= 1 && x <= 9 && y >= 1 && y <= 10) ? 1 : 0;
}

int ai_get_piece_color(int piece)
{
	return (piece == 0) ? 0 : (IS_RED(piece) ? 1 : 2);
}

int ai_get_enemy_color_from_is_red(int is_red)
{
	return (is_red) ? 2 : 1;
}

int ai_get_piece_value(int piece)
{
	return (piece >= 0 && piece <= 14) ? cc_piece_value_table[piece] : 0;
}

int ai_is_in_palace(int x, int y, int is_red)
{
	if (x < 4 || x > 6) return 0;
	int min_y = is_red ? 8 : 1;
	int max_y = is_red ? 10 : 3;
	return (y >= min_y && y <= max_y) ? 1 : 0;
}

void ai_init_structures()
{
	ai_move_count = 0;
	ai_evaluated_positions = 0;
}

int ai_has_piece_between(int x1, int y1, int x2, int y2)
{
	int dx, dy, x, y, steps, i, dir;
	
	dx = x2 - x1;
	dy = y2 - y1;
	
	if (dx != 0 && dy != 0) return -1;
	
	steps = ABS(dx != 0 ? dx : dy);
	dir = SIGN(dx != 0 ? dx : dy);
	
	if (dx != 0) {
		x = x1 + dir;
		for (i = 0; i < steps - 1; i++) {
			if (ai_board[y1][x] != 0) return 1;
			x = x + dir;
		}
	} else {
		y = y1 + dir;
		for (i = 0; i < steps - 1; i++) {
			if (ai_board[y][x1] != 0) return 1;
			y = y + dir;
		}
	}
	return 0;
}

int ai_is_horse_blocked(int x1, int y1, int x2, int y2)
{
	int dx, dy;
	dx = x2 - x1;
	dy = y2 - y1;
	
	if (dx == 2) { if (ai_board[y1][x1+1] != 0) return 1; }
	if (dx == -2) { if (ai_board[y1][x1-1] != 0) return 1; }
	if (dy == 2) { if (ai_board[y1+1][x1] != 0) return 1; }
	if (dy == -2) { if (ai_board[y1-1][x1] != 0) return 1; }
	return 0;
}

int ai_is_elephant_blocked(int x1, int y1, int x2, int y2)
{
	return ai_board[(y1 + y2) / 2][(x1 + x2) / 2] != 0 ? 1 : 0;
}

void ai_copy_board()
{
	int i, j;
	for (i = 0; i < 12; i++) {
		for (j = 0; j < 11; j++) {
			ai_board[i][j] = chess_map[i][j];
		}
	}
}

int ai_count_pieces_between(int x1, int y1, int x2, int y2)
{
	int dx, dy, x, y, steps, i, dir, count;
	
	dx = x2 - x1;
	dy = y2 - y1;
	
	if (dx != 0 && dy != 0) return 0;
	
	count = 0;
	steps = ABS(dx != 0 ? dx : dy);
	dir = SIGN(dx != 0 ? dx : dy);
	
	if (dx != 0) {
		x = x1 + dir;
		for (i = 0; i < steps - 1; i++) {
			if (ai_board[y1][x] != 0) count = count + 1;
			x = x + dir;
		}
	} else {
		y = y1 + dir;
		for (i = 0; i < steps - 1; i++) {
			if (ai_board[y][x1] != 0) count = count + 1;
			y = y + dir;
		}
	}
	
	return count;
}
