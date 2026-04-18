// ==================== LavaX Chinese Chess AI - Core Functions ====================
// 走法生成（LavaX 兼容版 - 无三元运算符）

// ==================== 走法生成 ====================

// 生成将/帅走法
void ai_generate_king_moves(int x, int y, int piece, int is_red)
{
	int nx, ny, enemy_color;
	
	if (is_red != 0) { enemy_color = 2; } else { enemy_color = 1; }
	
	// 上
	nx = x; ny = y - 1;
	if (ai_is_in_palace(nx, ny, is_red) != 0) {
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		}
	}
	// 下
	nx = x; ny = y + 1;
	if (ai_is_in_palace(nx, ny, is_red) != 0) {
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		}
	}
	// 左
	nx = x - 1; ny = y;
	if (ai_is_in_palace(nx, ny, is_red) != 0) {
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		}
	}
	// 右
	nx = x + 1; ny = y;
	if (ai_is_in_palace(nx, ny, is_red) != 0) {
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		}
	}
}

// 生成车走法
void ai_generate_rook_moves(int x, int y, int piece, int is_red)
{
	int i, nx, ny, enemy_color;
	
	if (is_red != 0) { enemy_color = 2; } else { enemy_color = 1; }
	
	// 上
	for (i = 1; i <= 9; i++) {
		nx = x; ny = y - i;
		if (ny < 1) break;
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else {
			if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
			break;
		}
	}
	// 下
	for (i = 1; i <= 9; i++) {
		nx = x; ny = y + i;
		if (ny > 10) break;
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else {
			if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
			break;
		}
	}
	// 左
	for (i = 1; i <= 8; i++) {
		nx = x - i; ny = y;
		if (nx < 1) break;
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else {
			if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
			break;
		}
	}
	// 右
	for (i = 1; i <= 8; i++) {
		nx = x + i; ny = y;
		if (nx > 9) break;
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else {
			if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
			break;
		}
	}
}

// 生成炮走法
void ai_generate_cannon_moves(int x, int y, int piece, int is_red)
{
	int i, j, nx, ny, enemy_color;
	
	if (is_red != 0) { enemy_color = 2; } else { enemy_color = 1; }
	
	// 上
	for (i = 1; i <= 9; i++) {
		nx = x; ny = y - i;
		if (ny < 1) break;
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else {
			for (j = i + 1; j <= 9; j++) {
				nx = x; ny = y - j;
				if (ny < 1) break;
				if (ai_board[ny][nx] != 0) {
					if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
					break;
				}
			}
			break;
		}
	}
	// 下
	for (i = 1; i <= 9; i++) {
		nx = x; ny = y + i;
		if (ny > 10) break;
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else {
			for (j = i + 1; j <= 9; j++) {
				nx = x; ny = y + j;
				if (ny > 10) break;
				if (ai_board[ny][nx] != 0) {
					if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
					break;
				}
			}
			break;
		}
	}
	// 左
	for (i = 1; i <= 8; i++) {
		nx = x - i; ny = y;
		if (nx < 1) break;
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else {
			for (j = i + 1; j <= 8; j++) {
				nx = x - j; ny = y;
				if (nx < 1) break;
				if (ai_board[ny][nx] != 0) {
					if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
					break;
				}
			}
			break;
		}
	}
	// 右
	for (i = 1; i <= 8; i++) {
		nx = x + i; ny = y;
		if (nx > 9) break;
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else {
			for (j = i + 1; j <= 8; j++) {
				nx = x + j; ny = y;
				if (nx > 9) break;
				if (ai_board[ny][nx] != 0) {
					if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
					break;
				}
			}
			break;
		}
	}
}

// 生成马走法
void ai_generate_knight_moves(int x, int y, int piece, int is_red)
{
	int nx, ny, bx, by, enemy_color;
	
	if (is_red != 0) { enemy_color = 2; } else { enemy_color = 1; }
	
	// 右上
	bx = x + 1; by = y; nx = x + 1; ny = y - 2;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[by][bx] == 0) {
			if (ai_board[ny][nx] == 0) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
		}
	}
	// 右下
	bx = x + 1; by = y; nx = x + 1; ny = y + 2;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[by][bx] == 0) {
			if (ai_board[ny][nx] == 0) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
		}
	}
	// 左上
	bx = x - 1; by = y; nx = x - 1; ny = y - 2;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[by][bx] == 0) {
			if (ai_board[ny][nx] == 0) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
		}
	}
	// 左下
	bx = x - 1; by = y; nx = x - 1; ny = y + 2;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[by][bx] == 0) {
			if (ai_board[ny][nx] == 0) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
		}
	}
	// 上右
	bx = x; by = y - 1; nx = x + 2; ny = y - 1;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[by][bx] == 0) {
			if (ai_board[ny][nx] == 0) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
		}
	}
	// 上左
	bx = x; by = y - 1; nx = x - 2; ny = y - 1;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[by][bx] == 0) {
			if (ai_board[ny][nx] == 0) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
		}
	}
	// 下右
	bx = x; by = y + 1; nx = x + 2; ny = y + 1;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[by][bx] == 0) {
			if (ai_board[ny][nx] == 0) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
		}
	}
	// 下左
	bx = x; by = y + 1; nx = x - 2; ny = y + 1;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[by][bx] == 0) {
			if (ai_board[ny][nx] == 0) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
				if (ai_move_count < MAX_MOVES) {
					ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
					ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
					ai_move_count = ai_move_count + 1;
				}
			}
		}
	}
}

// 生成相/象走法
void ai_generate_elephant_moves(int x, int y, int piece, int is_red)
{
	int nx, ny, mx, my, enemy_color;
	
	if (is_red != 0) { enemy_color = 2; } else { enemy_color = 1; }
	
	// 右上
	mx = x + 1; my = y - 1; nx = x + 2; ny = y - 2;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[my][mx] == 0) {
			if (is_red != 0) {
				if (ny >= 6) {
					if (ai_board[ny][nx] == 0) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
				}
			} else {
				if (ny <= 5) {
					if (ai_board[ny][nx] == 0) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
				}
			}
		}
	}
	// 右下
	mx = x + 1; my = y + 1; nx = x + 2; ny = y + 2;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[my][mx] == 0) {
			if (is_red != 0) {
				if (ny >= 6) {
					if (ai_board[ny][nx] == 0) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
				}
			} else {
				if (ny <= 5) {
					if (ai_board[ny][nx] == 0) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
				}
			}
		}
	}
	// 左上
	mx = x - 1; my = y - 1; nx = x - 2; ny = y - 2;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[my][mx] == 0) {
			if (is_red != 0) {
				if (ny >= 6) {
					if (ai_board[ny][nx] == 0) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
				}
			} else {
				if (ny <= 5) {
					if (ai_board[ny][nx] == 0) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
				}
			}
		}
	}
	// 左下
	mx = x - 1; my = y + 1; nx = x - 2; ny = y + 2;
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[my][mx] == 0) {
			if (is_red != 0) {
				if (ny >= 6) {
					if (ai_board[ny][nx] == 0) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
				}
			} else {
				if (ny <= 5) {
					if (ai_board[ny][nx] == 0) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
						if (ai_move_count < MAX_MOVES) {
							ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
							ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
							ai_move_count = ai_move_count + 1;
						}
					}
				}
			}
		}
	}
}

// 生成士/仕走法
void ai_generate_advisor_moves(int x, int y, int piece, int is_red)
{
	int nx, ny, enemy_color;
	
	if (is_red != 0) { enemy_color = 2; } else { enemy_color = 1; }
	
	// 左上
	nx = x - 1; ny = y - 1;
	if (ai_is_in_palace(nx, ny, is_red) != 0) {
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		}
	}
	// 左下
	nx = x - 1; ny = y + 1;
	if (ai_is_in_palace(nx, ny, is_red) != 0) {
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		}
	}
	// 右上
	nx = x + 1; ny = y - 1;
	if (ai_is_in_palace(nx, ny, is_red) != 0) {
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		}
	}
	// 右下
	nx = x + 1; ny = y + 1;
	if (ai_is_in_palace(nx, ny, is_red) != 0) {
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		}
	}
}

// 生成兵/卒走法
void ai_generate_pawn_moves(int x, int y, int piece, int is_red)
{
	int nx, ny, enemy_color;
	
	if (is_red != 0) { enemy_color = 2; } else { enemy_color = 1; }
	
	// 前进
	nx = x;
	if (is_red != 0) { ny = y - 1; } else { ny = y + 1; }
	if (ai_is_valid_pos(nx, ny) != 0) {
		if (ai_board[ny][nx] == 0) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
			if (ai_move_count < MAX_MOVES) {
				ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
				ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
				ai_move_count = ai_move_count + 1;
			}
		}
	}
	
	// 过河后横走
	if (is_red != 0) {
		if (y <= 5) {
			nx = x - 1; ny = y;
			if (ai_is_valid_pos(nx, ny) != 0) {
				if (ai_board[ny][nx] == 0) {
					if (ai_move_count < MAX_MOVES) {
						ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
						ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
						ai_move_count = ai_move_count + 1;
					}
				} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
					if (ai_move_count < MAX_MOVES) {
						ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
						ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
						ai_move_count = ai_move_count + 1;
					}
				}
			}
			nx = x + 1; ny = y;
			if (ai_is_valid_pos(nx, ny) != 0) {
				if (ai_board[ny][nx] == 0) {
					if (ai_move_count < MAX_MOVES) {
						ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
						ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
						ai_move_count = ai_move_count + 1;
					}
				} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
					if (ai_move_count < MAX_MOVES) {
						ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
						ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
						ai_move_count = ai_move_count + 1;
					}
				}
			}
		}
	} else {
		if (y >= 6) {
			nx = x - 1; ny = y;
			if (ai_is_valid_pos(nx, ny) != 0) {
				if (ai_board[ny][nx] == 0) {
					if (ai_move_count < MAX_MOVES) {
						ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
						ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
						ai_move_count = ai_move_count + 1;
					}
				} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
					if (ai_move_count < MAX_MOVES) {
						ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
						ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
						ai_move_count = ai_move_count + 1;
					}
				}
			}
			nx = x + 1; ny = y;
			if (ai_is_valid_pos(nx, ny) != 0) {
				if (ai_board[ny][nx] == 0) {
					if (ai_move_count < MAX_MOVES) {
						ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
						ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
						ai_move_count = ai_move_count + 1;
					}
				} else if (ai_get_piece_color(ai_board[ny][nx]) != enemy_color) {
					if (ai_move_count < MAX_MOVES) {
						ai_from_x[ai_move_count] = x; ai_from_y[ai_move_count] = y;
						ai_to_x[ai_move_count] = nx; ai_to_y[ai_move_count] = ny;
						ai_move_count = ai_move_count + 1;
					}
				}
			}
		}
	}
}

// 生成所有合法走法
void ai_generate_moves(int color)
{
	int x, y, piece, is_red;
	
	ai_move_count = 0;
	is_red = (color == COLOR_RED) ? 1 : 0;
	
	for (y = 1; y <= 10; y++) {
		for (x = 1; x <= 9; x++) {
			piece = ai_board[y][x];
			if (piece == 0) continue;
			if (ai_get_piece_color(piece) != ai_get_enemy_color_from_is_red(is_red)) continue;
			
			switch (piece) {
				case 1: case 8:  // 将
					ai_generate_king_moves(x, y, piece, is_red);
					break;
				case 2: case 9:  // 车
					ai_generate_rook_moves(x, y, piece, is_red);
					break;
				case 3: case 10: // 炮
					ai_generate_cannon_moves(x, y, piece, is_red);
					break;
				case 4: case 11: // 马
					ai_generate_knight_moves(x, y, piece, is_red);
					break;
				case 5: case 12: // 象
					ai_generate_elephant_moves(x, y, piece, is_red);
					break;
				case 6: case 13: // 士
					ai_generate_advisor_moves(x, y, piece, is_red);
					break;
				case 7: case 14: // 兵
					ai_generate_pawn_moves(x, y, piece, is_red);
					break;
			}
		}
	}
}

// ==================== 执行和撤销走法 ====================

int ai_make_move(int from_col, int from_row, int to_col, int to_row)
{
	int captured;
	captured = ai_board[to_row][to_col];
	ai_board[to_row][to_col] = ai_board[from_row][from_col];
	ai_board[from_row][from_col] = 0;
	return captured;
}

void ai_undo_move(int from_col, int from_row, int to_col, int to_row, int captured)
{
	ai_board[from_row][from_col] = ai_board[to_row][to_col];
	ai_board[to_row][to_col] = captured;
}
