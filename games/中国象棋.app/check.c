// ==================== ai_cchess_eval.lava ====================
// cchess-fc AI 模块 - 局面评估
// 移植自 cchess-fc check.c 和 ai.c

// ==================== 棋子类型映射 ====================
// 棋子编号: 1=红车, 2=红马, 3=红象, 4=红士, 5=红帅, 6=红炮, 7=红兵
//          8=黑车, 9=黑马, 10=黑象, 11=黑士, 12=黑将, 13=黑炮, 14=黑卒
// 棋子类型: KING=1, ROOK=2, CANNON=3, KNIGHT=4, ELEPHANT=5, ADVISOR=6, PAWN=7

// 获取棋子类型 (返回 CC_PIECE_* 常量)
int cc_get_piece_type(int piece)
{
    if (piece == 1 || piece == 8) return CC_PIECE_ROOK;      // 车
    if (piece == 2 || piece == 9) return CC_PIECE_KNIGHT;    // 马
    if (piece == 3 || piece == 10) return CC_PIECE_ELEPHANT; // 象
    if (piece == 4 || piece == 11) return CC_PIECE_ADVISOR;  // 士
    if (piece == 5 || piece == 12) return CC_PIECE_KING;     // 将/帅
    if (piece == 6 || piece == 13) return CC_PIECE_CANNON;   // 炮
    if (piece == 7 || piece == 14) return CC_PIECE_PAWN;     // 兵/卒
    return 0;
}

// ==================== 位置加分 ====================
// 使用完整的位置加权表（已在 main_cchess.c 中定义和初始化）

int cc_get_position_bonus(int piece, int col, int row)
{
    int piece_type, is_red;
    
    piece_type = cc_get_piece_type(piece);
    is_red = (cc_get_piece_color(piece) == 1) ? 1 : 0;
    
    return cc_get_piece_position_value(piece_type, row, col, is_red);
}

// ==================== 将军检测 ====================

// 找到将/帅位置
void cc_find_king(int color)
{
    int col, row, piece, is_red;

    is_red = (color == CC_COLOR_RED) ? 1 : 0;

    for (row = 0; row <= 9; row++) {
        for (col = 0; col <= 8; col++) {
            piece = cc_ai_board[row][col];
            if (piece == 0) continue;

            if (is_red != 0) {
                if (piece == 5) {  // 红帅
                    cc_king_col = col;
                    cc_king_row = row;
                    return;
                }
            } else {
                if (piece == 12) {  // 黑将
                    cc_king_col = col;
                    cc_king_row = row;
                    return;
                }
            }
        }
    }
    cc_king_col = 0;
    cc_king_row = 0;
}

// 检查棋子是否能攻击到指定位置（简化版走法验证）
// 注意：这个函数必须在 is_square_attacked 和 cc_get_min_attacker 之前定义
int cc_can_piece_attack(int from_col, int from_row, int to_col, int to_row, int piece)
{
    int dcol, drow, abs_dcol, abs_drow;
    int is_red_piece;  // 用于士/象的红黑判断

    dcol = to_col - from_col;
    drow = to_row - from_row;
    abs_dcol = ABS(dcol);
    abs_drow = ABS(drow);

    // 车 (1, 8)
    if (piece == 1 || piece == 8) {
        if (dcol != 0 && drow != 0) return 0;
        if (cc_has_piece_between(from_row, from_col, to_row, to_col) == 0) return 1;
        return 0;
    }
    // 炮 (6, 13)
    if (piece == 6 || piece == 13) {
        if (dcol != 0 && drow != 0) return 0;
        if (cc_count_pieces_between(from_row, from_col, to_row, to_col) == 1) return 1;
        return 0;
    }
    // 马 (2, 9)
    if (piece == 2 || piece == 9) {
        if ((abs_dcol == 1 && abs_drow == 2) || (abs_dcol == 2 && abs_drow == 1)) {
            if (cc_is_horse_blocked(from_row, from_col, to_row, to_col) == 0) return 1;
        }
        return 0;
    }
    // 将/帅 (5, 12)
    if (piece == 5 || piece == 12) {
        if (abs_dcol + abs_drow == 1) return 1;
        return 0;
    }
    // 士 (4, 11)
    if (piece == 4 || piece == 11) {
        if (abs_dcol == 1 && abs_drow == 1) {
            is_red_piece = (piece == 4) ? 1 : 0;
            if (cc_is_in_palace(to_row, to_col, is_red_piece) != 0) return 1;
        }
        return 0;
    }
    // 象 (3, 10)
    if (piece == 3 || piece == 10) {
        if (abs_dcol == 2 && abs_drow == 2) {
            if (cc_is_elephant_blocked(from_row, from_col, to_row, to_col) == 0) {
                // 检查是否过河
                is_red_piece = (piece == 3) ? 1 : 0;
                if (is_red_piece != 0) {
                    if (to_row >= 5) return 1;
                } else {
                    if (to_row <= 4) return 1;
                }
            }
        }
        return 0;
    }
    // 兵/卒 (7, 14)
    if (piece == 7 || piece == 14) {
        // 红兵 (7)
        if (piece == 7) {
            if (drow == -1 && dcol == 0) return 1;
            if (from_row <= 4 && drow == 0 && abs_dcol == 1) return 1;
        }
        // 黑卒 (14)
        else {
            if (drow == 1 && dcol == 0) return 1;
            if (from_row >= 5 && drow == 0 && abs_dcol == 1) return 1;
        }
        return 0;
    }

    return 0;
}

// 检查位置是否被对方攻击
int is_square_attacked(int col, int row, int attacker_color)
{
    int from_col, from_row, piece, is_red_attacker, dcol, drow, abs_dcol, abs_drow;

    is_red_attacker = (attacker_color == CC_COLOR_RED) ? 1 : 0;

    for (from_row = 0; from_row <= 9; from_row++) {
        for (from_col = 0; from_col <= 8; from_col++) {
            piece = cc_ai_board[from_row][from_col];
            if (piece == 0) continue;
            
            // 检查是否是攻击方的棋子
            if (is_red_attacker != 0) {
                if (cc_get_piece_color(piece) != 1) continue;
            } else {
                if (cc_get_piece_color(piece) != 2) continue;
            }

            dcol = col - from_col;
            drow = row - from_row;
            abs_dcol = ABS(dcol);
            abs_drow = ABS(drow);

            // 车 (1, 8)
            if (piece == 1 || piece == 8) {
                if (dcol != 0 && drow != 0) continue;
                if (cc_has_piece_between(from_col, from_row, col, row) == 0) return 1;
            }
            // 炮 (6, 13)
            else if (piece == 6 || piece == 13) {
                if (dcol != 0 && drow != 0) continue;
                if (cc_count_pieces_between(from_col, from_row, col, row) == 1) return 1;
            }
            // 马 (2, 9)
            else if (piece == 2 || piece == 9) {
                if ((abs_dcol == 1 && abs_drow == 2) || (abs_dcol == 2 && abs_drow == 1)) {
                    if (cc_is_horse_blocked(from_col, from_row, col, row) == 0) return 1;
                }
            }
            // 将/帅 (5, 12) - 将帅不能直接吃子，这里只检测攻击范围
            else if (piece == 5 || piece == 12) {
                if (abs_dcol + abs_drow == 1) return 1;
            }
            // 士 (4, 11)
            else if (piece == 4 || piece == 11) {
                if (abs_dcol == 1 && abs_drow == 1) {
                    if (cc_is_in_palace(row, col, is_red_attacker) != 0) return 1;
                }
            }
            // 兵/卒 (7, 14)
            else if (piece == 7 || piece == 14) {
                // 红兵 (7)
                if (piece == 7) {
                    // 红兵只能向上攻击
                    if (drow == -1 && dcol == 0) return 1;
                    // 过河后可以横吃
                    if (from_row <= 4 && drow == 0 && abs_dcol == 1) return 1;
                }
                // 黑卒 (14)
                else {
                    // 黑卒只能向下攻击
                    if (drow == 1 && dcol == 0) return 1;
                    // 过河后可以横吃
                    if (from_row >= 5 && drow == 0 && abs_dcol == 1) return 1;
                }
            }
        }
    }
    return 0;
}

// 检查是否将军
int cc_is_in_check(int color)
{
    cc_find_king(color);
    if (cc_king_col == 0 && cc_king_row == 0) return 0;
    return is_square_attacked(cc_king_col, cc_king_row, cc_get_opponent(color));
}

// ==================== 局面评估 ====================
// 移植自 cchess-fc check.c evaluate_position

int cc_ai_evaluate_position(int color)
{
    int col, row, piece, piece_value, position_value, total_score, is_red, piece_type;

    total_score = 0;

    for (row = 0; row <= 9; row++) {
        for (col = 0; col <= 8; col++) {
            piece = cc_ai_board[row][col];
            if (piece == 0) continue;

            piece_type = cc_get_piece_type(piece);
            is_red = cc_get_piece_color(piece);

            // 获取棋子基础价值
            piece_value = cc_get_piece_value(piece);

            // 获取位置价值（使用完整的位置加权表）
            position_value = cc_get_position_bonus(piece, col, row);

            // 红方加分，黑方减分
            if (is_red == 1) {
                total_score = total_score + piece_value + position_value;
            } else {
                total_score = total_score - piece_value - position_value;
            }
        }
    }

    // 根据评估方向返回分数
    return (color == CC_COLOR_RED) ? total_score : -total_score;
}

// ==================== 攻击和防御检测 ====================
// 移植自 cchess-fc ai.c

// 获取攻击指定位置的最小价值棋子信息
// 返回值存储在全局变量中: cc_attack_piece_row, cc_attack_piece_col, cc_attack_piece_value
int cc_attack_piece_row;
int cc_attack_piece_col;
int cc_attack_piece_value;

int cc_get_min_attacker(int col, int row, int attacker_color)
{
    int from_col, from_row, piece, is_red_attacker;
    int min_value, min_row, min_col, piece_value;

    is_red_attacker = (attacker_color == CC_COLOR_RED) ? 1 : 0;
    min_value = 10000;
    min_row = -1;
    min_col = -1;

    for (from_row = 0; from_row <= 9; from_row++) {
        for (from_col = 0; from_col <= 8; from_col++) {
            piece = cc_ai_board[from_row][from_col];
            if (piece == 0) continue;

            // 检查是否是攻击方的棋子
            if (is_red_attacker != 0) {
                if (cc_get_piece_color(piece) != 1) continue;
            } else {
                if (cc_get_piece_color(piece) != 2) continue;
            }

            // 检查是否能攻击到目标位置
            if (cc_can_piece_attack(from_col, from_row, col, row, piece) == 0) continue;

            piece_value = cc_get_piece_value(piece);
            if (piece_value < min_value) {
                min_value = piece_value;
                min_row = from_row;
                min_col = from_col;
            }
        }
    }

    cc_attack_piece_row = min_row;
    cc_attack_piece_col = min_col;
    cc_attack_piece_value = min_value;

    return (min_row >= 0) ? 1 : 0;
}

// 检查位置是否有己方棋子保护（有根）
int cc_is_square_defended(int col, int row, int defender_color)
{
    int from_col, from_row, piece, is_red_defender;

    is_red_defender = (defender_color == CC_COLOR_RED) ? 1 : 0;

    for (from_row = 0; from_row <= 9; from_row++) {
        for (from_col = 0; from_col <= 8; from_col++) {
            // 跳过被检查的位置
            if (from_row == row && from_col == col) continue;

            piece = cc_ai_board[from_row][from_col];
            if (piece == 0) continue;

            // 检查是否是防守方的棋子
            if (is_red_defender != 0) {
                if (cc_get_piece_color(piece) != 1) continue;
            } else {
                if (cc_get_piece_color(piece) != 2) continue;
            }

            // 检查是否能攻击到目标位置（保护）
            if (cc_can_piece_attack(from_col, from_row, col, row, piece) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

// ==================== 走法安全性评估 ====================
// 移植自 cchess-fc ai.c move_is_safe

// 检查走法是否安全（不会导致大子被吃）
int cc_move_is_safe(int from_col, int from_row, int to_col, int to_row, int color)
{
    int piece, target, piece_value, target_value;
    int opponent, min_attacker_value, captured, attacked;

    piece = cc_ai_board[from_row][from_col];
    target = cc_ai_board[to_row][to_col];
    opponent = cc_get_opponent(color);
    attacked = 0;

    // 将/帅绝对不能送到被攻击的位置
    if (cc_get_piece_type(piece) == CC_PIECE_KING) {
        // 模拟走子后检查
        captured = cc_ai_make_move_internal(from_col, from_row, to_col, to_row);
        attacked = is_square_attacked(to_col, to_row, opponent);
        cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
        return (attacked == 0) ? 1 : 0;
    }

    // 模拟走子
    captured = cc_ai_make_move_internal(from_col, from_row, to_col, to_row);

    // 检查目标位置是否被对方攻击
    if (is_square_attacked(to_col, to_row, opponent) == 0) {
        cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
        return 1;  // 安全
    }

    piece_value = cc_get_piece_value(piece);

    // 如果是吃子走法
    if (target != 0) {
        target_value = cc_get_piece_value(target);

        // 获取攻击目标位置的最小价值敌方棋子
        if (cc_get_min_attacker(to_col, to_row, opponent) != 0) {
            // 如果吃的子价值高于可能被吃的子，允许走
            if (target_value >= piece_value) {
                cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
                return 1;
            }
            // 如果会被低价值棋子攻击，检查是否划算
            if (target_value >= cc_attack_piece_value) {
                cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
                return 1;
            }
        }
    }

    // 非吃子走法：检查是否是有根的（有保护）
    if (cc_is_square_defended(to_col, to_row, color) != 0) {
        cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
        return 1;  // 有保护，安全
    }

    // 兵/卒允许主动牺牲
    if (cc_get_piece_type(piece) == CC_PIECE_PAWN) {
        cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
        return 1;
    }

    // 士/象允许移动到被攻击位置（防守需要）
    if (cc_get_piece_type(piece) == CC_PIECE_ADVISOR || cc_get_piece_type(piece) == CC_PIECE_ELEPHANT) {
        cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
        return 1;
    }

    cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
    return 0;  // 不安全
}

// ==================== SEE 静态交换评估 ====================
// 移植自 cchess-fc ai.c

// 获取棋子攻击价值（用于 SEE，与基础价值略有不同）
int cc_get_piece_attack_value(int piece_type)
{
    if (piece_type == CC_PIECE_KING) return 10000;
    if (piece_type == CC_PIECE_ROOK) return 90;
    if (piece_type == CC_PIECE_CANNON) return 45;
    if (piece_type == CC_PIECE_KNIGHT) return 40;
    if (piece_type == CC_PIECE_ELEPHANT) return 20;
    if (piece_type == CC_PIECE_ADVISOR) return 20;
    if (piece_type == CC_PIECE_PAWN) return 10;
    return 0;
}

// SEE 主函数：评估吃子走法的交换价值
// 返回净收益（正数表示有利）
int cc_see_evaluate(int from_col, int from_row, int to_col, int to_row, int color)
{
    int from_piece, target_piece, from_type, target_type;
    int opponent, see_value, captured;
    
    from_piece = cc_ai_board[from_row][from_col];
    target_piece = cc_ai_board[to_row][to_col];
    
    // 如果不是吃子，返回 0
    if (target_piece == 0) {
        return 0;
    }
    
    from_type = cc_get_piece_type(from_piece);
    target_type = cc_get_piece_type(target_piece);
    
    opponent = cc_get_opponent(color);
    
    // 模拟走子
    captured = cc_ai_make_move_internal(from_col, from_row, to_col, to_row);
    
    // 检查对手是否能反吃
    if (cc_get_min_attacker(to_col, to_row, opponent) != 0) {
        // 对手有反吃能力，计算交换价值
        // 简化版：直接用攻击价值计算
        see_value = cc_get_piece_attack_value(target_type) - cc_get_piece_attack_value(from_type);
        
        // 如果对手反吃的棋子价值更低，我们可能亏损
        if (cc_attack_piece_value < cc_get_piece_attack_value(from_type)) {
            see_value = see_value - (cc_get_piece_attack_value(from_type) - cc_attack_piece_value);
        }
    } else {
        // 对手无法反吃，净收益就是吃的子价值
        see_value = cc_get_piece_attack_value(target_type);
    }
    
    // 撤销走子
    cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
    
    return see_value;
}

// ==================== 绝杀检测 ====================
// 简化版：检查是否能连续将军

// 检查是否被将死（无解将走法）
int cc_is_checkmate(int color)
{
    int i, from_col, from_row, to_col, to_row, captured;
    int move_count, has_escape;
    
    // 生成所有走法
    cc_ai_generate_all_moves(color);
    move_count = cc_ai_move_count;
    
    if (move_count == 0) {
        return 1;  // 无棋可走，被将死
    }
    
    has_escape = 0;
    
    // 检查是否有解将走法
    for (i = 0; i < move_count; i++) {
        from_col = cc_ai_from_col[i];
        from_row = cc_ai_from_row[i];
        to_col = cc_ai_to_col[i];
        to_row = cc_ai_to_row[i];
        
        // 模拟走子
        captured = cc_ai_make_move_internal(from_col, from_row, to_col, to_row);
        
        // 检查是否仍然被将军
        if (cc_is_in_check(color) == 0) {
            has_escape = 1;
            cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
            break;
        }
        
        cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
    }
    
    return (has_escape == 0) ? 1 : 0;
}

// 检查是否能连续将军（简化版，最多检查 3 步）
int cc_can_continuous_check(int from_col, int from_row, int to_col, int to_row, int attacker_color, int depth)
{
    int captured, defender_color, result;
    
    if (depth > 3) {
        return 0;  // 超过最大深度
    }
    
    defender_color = cc_get_opponent(attacker_color);
    
    // 模拟走子
    captured = cc_ai_make_move_internal(from_col, from_row, to_col, to_row);
    
    // 检查是否将军
    if (cc_is_in_check(defender_color) == 0) {
        cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
        return 0;  // 不将军
    }
    
    // 检查是否将死
    if (cc_is_checkmate(defender_color) != 0) {
        cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
        return depth;  // 找到连杀
    }
    
    // 递归检查下一步
    // 注意：由于 LavaX 限制，这里简化处理
    cc_ai_undo_move_internal(from_col, from_row, to_col, to_row, captured);
    
    return 0;
}

// ==================== 长将检测 ====================

// 计算棋盘局面哈希值（简化版）
int cc_calculate_position_hash()
{
    int hash, row, col, piece;
    hash = 0;
    for (row = 0; row <= 9; row++) {
        for (col = 0; col <= 8; col++) {
            piece = cc_ai_board[row][col];
            hash = hash * 31 + piece;
        }
    }
    return hash;
}

// 重置局面历史
void cc_reset_position_history()
{
    cc_hash_history_count = 0;
    cc_continuous_check_count = 0;
}

// 记录当前局面
void cc_record_position()
{
    int hash;
    hash = cc_calculate_position_hash();
    if (cc_hash_history_count < 50) {
        cc_position_hash_history[cc_hash_history_count] = hash;
        cc_hash_history_count = cc_hash_history_count + 1;
    }
}

// 检测是否是长将（连续将军导致重复局面）
// 返回值：1=长将（和棋），0=正常
int cc_is_perpetual_check(int current_color)
{
    int hash, i, count, opponent_color;
    
    hash = cc_calculate_position_hash();
    count = 0;
    
    // 检查当前局面是否已出现过
    for (i = 0; i < cc_hash_history_count; i++) {
        if (cc_position_hash_history[i] == hash) {
            count = count + 1;
        }
    }
    
    // 如果局面重复3次以上
    if (count >= 3) {
        // 检查是否是连续将军
        opponent_color = cc_get_opponent(current_color);
        if (cc_is_in_check(opponent_color) != 0) {
            return 1;  // 长将
        }
    }
    
    return 0;
}

// 检测是否是长捉（简化版，只检测连续将军）
// 返回值：1=长捉（和棋），0=正常
int cc_is_long_chase()
{
    // 简化实现：连续将军超过6次视为长将
    if (cc_continuous_check_count > 6) {
        return 1;
    }
    return 0;
}
