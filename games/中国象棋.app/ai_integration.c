// ==================== LavaX Chinese Chess AI - Integration ====================

// 注意：所有全局变量已在 main.lava 中定义

// AI 思考并走出一步棋
void ai_think_and_move(int is_red)
{
	int color, depth;
	
	// 复制棋盘
	ai_copy_board();
	
	// 设置颜色
	if (is_red != 0) {
		color = COLOR_RED;
	} else {
		color = COLOR_BLACK;
	}
	
	// 设置搜索深度
	depth = 2;  // 简化版 AI 使用深度 2
	
	// 初始化
	ai_init_structures();
	
	// 获取最佳走法
	ai_get_best_move(color, depth);
	
	// 执行走法
	if (ai_result_best_from_x != 0) {
		sel_x = ai_result_best_from_x;
		sel_y = ai_result_best_from_y;
		cur_x = ai_result_best_to_x;
		cur_y = ai_result_best_to_y;
		do_move(ai_result_best_from_x, ai_result_best_from_y, ai_result_best_to_x, ai_result_best_to_y);
	}
}

void do_move(int from_col, int from_row, int to_col, int to_row)
{
	int piece;
	int captured;
	
	piece = chess_map[from_row][from_col];
	captured = chess_map[to_row][to_col];
	
	chess_map[to_row][to_col] = piece;
	chess_map[from_row][from_col] = 0;
	
	log_move(from_col, from_row, to_col, to_row, 0, piece);
}
