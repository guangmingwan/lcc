/**
 * @file move_parser.c
 * @brief 中文象棋走法解析器
 * @author QWen 3.5 千问大模型
 * @date 2026
 * 
 * 项目：中国象棋 (FC Chess)
 * 描述：基于 SDL2 的中国象棋游戏，包含 AI 对战、棋谱加载/导出等功能
 */

#include "xiangqi.h"

#include <stdio.h>
#include <string.h>

/**
 * 解析并执行中文象棋走法字符串
 * @param gui GUI状态指针
 * @param move_str 中文走法字符串，如"车九平八"
 * @param color 当前走棋方颜色
 * @return 执行成功返回true，失败返回false
 */
bool parse_and_execute_move(GuiState* gui, const char* move_str, Color color) {
#ifdef GUI_ENABLED
    // 显示走法
    add_debug_message(gui, move_str);
#else
    // 简单输出到控制台
    printf("走法：%s\n", move_str);
#endif

    // 查找棋子类型
    PieceType piece_type = PIECE_EMPTY;

    if (strncmp(move_str, "车", 3) == 0 || strncmp(move_str, "車", 3) == 0) piece_type = PIECE_ROOK;
    else if (strncmp(move_str, "马", 3) == 0 || strncmp(move_str, "馬", 3) == 0) piece_type = PIECE_KNIGHT;
    else if (strncmp(move_str, "炮", 3) == 0 || strncmp(move_str, "砲", 3) == 0 || strncmp(move_str, "包", 3) == 0) piece_type = PIECE_CANNON;
    else if (strncmp(move_str, "相", 3) == 0 || strncmp(move_str, "象", 3) == 0) piece_type = PIECE_ELEPHANT;
    else if (strncmp(move_str, "仕", 3) == 0 || strncmp(move_str, "士", 3) == 0) piece_type = PIECE_ADVISOR;
    else if (strncmp(move_str, "帅", 3) == 0 || strncmp(move_str, "将", 3) == 0) piece_type = PIECE_KING;
    else if (strncmp(move_str, "兵", 3) == 0 || strncmp(move_str, "卒", 3) == 0) piece_type = PIECE_PAWN;
    else {
#ifdef GUI_ENABLED
        add_debug_message(gui, "  × 未识别棋子类型");
#endif
        return false;
    }

    // 找到己方该类型的棋子，根据走法描述确定是哪一个
    int from_row = -1, from_col = -1;
    int target_col_from_desc = -1;  // 走法中描述的列号

    // 解析列号（可能是阿拉伯数字或中文数字）
    // 先跳过可能的空格，找到列号位置
    int idx = 0;
    // 跳过棋子名（3 字节）
    idx += 3;
    // 跳过空格
    while (move_str[idx] == ' ') idx++;
    
    // 检查当前字节是否是阿拉伯数字
    if (move_str[idx] >= '0' && move_str[idx] <= '9') {
        // 阿拉伯数字，1 字节
        target_col_from_desc = move_str[idx] - '0';
    } else {
        // 中文数字，3 字节，需要特殊处理
        if (strncmp(move_str+idx, "一", 3) == 0) target_col_from_desc = 1;
        else if (strncmp(move_str+idx, "二", 3) == 0) target_col_from_desc = 2;
        else if (strncmp(move_str+idx, "三", 3) == 0) target_col_from_desc = 3;
        else if (strncmp(move_str+idx, "四", 3) == 0) target_col_from_desc = 4;
        else if (strncmp(move_str+idx, "五", 3) == 0) target_col_from_desc = 5;
        else if (strncmp(move_str+idx, "六", 3) == 0) target_col_from_desc = 6;
        else if (strncmp(move_str+idx, "七", 3) == 0) target_col_from_desc = 7;
        else if (strncmp(move_str+idx, "八", 3) == 0) target_col_from_desc = 8;
        else if (strncmp(move_str+idx, "九", 3) == 0) target_col_from_desc = 9;
    }

    // 找到匹配的棋子
    for (int i = 0; i < BOARD_ROWS; i++) {
        for (int j = 0; j < BOARD_COLS; j++) {
            Piece p = gui->game_state->board[i][j];
            if (p.type == piece_type && p.color == color) {
                // 对于有数字描述的走法，需要匹配列号
                if (target_col_from_desc >= 0) {
                    // 红方：从右到左 1-9 对应 j=8,7,6,5,4,3,2,1,0 => desc_col = 9 - j
                    // 黑方：从左到右 1-9 对应 j=0,1,2,3,4,5,6,7,8 => desc_col = j + 1
                    int desc_col = (color == COLOR_RED) ? (9 - j) : (j + 1);
                    if (desc_col == target_col_from_desc) {
                        from_row = i;
                        from_col = j;
                        break;
                    }
                } else {
                    // 没有数字描述，使用第一个找到的
                    from_row = i;
                    from_col = j;
                    break;
                }
            }
        }
        if (from_row != -1) break;
    }

    if (from_row == -1) {
        char msg[128];
        snprintf(msg, sizeof(msg), "  × 未找到棋子");
#ifdef GUI_ENABLED
        add_debug_message(gui, msg);
#endif
        return false;
    }

    // 解析移动方式和目标
    // 跳过棋子名和列号，找到移动类型（平/进/退）
    int move_type_idx = idx;
    // 跳过列号（阿拉伯数字 1 字节，中文数字 3 字节）
    if (move_str[idx] >= '0' && move_str[idx] <= '9') {
        move_type_idx += 1;
    } else {
        move_type_idx += 3;
    }
    // 跳过空格
    while (move_str[move_type_idx] == ' ') move_type_idx++;
    
    const char* move_type = move_str + move_type_idx;

    int to_row = -1, to_col = -1;

    if (strncmp(move_type, "平", 3) == 0) {
        // 横向移动
        to_row = from_row;
        // 目标位置可能是阿拉伯数字或中文数字
        int target = -1;
        char t = move_type[3];
        if (t >= '0' && t <= '9') target = t - '0';
        else {
            // 中文数字
            if (strncmp(move_type+3, "一", 3) == 0) target = 1;
            else if (strncmp(move_type+3, "二", 3) == 0) target = 2;
            else if (strncmp(move_type+3, "三", 3) == 0) target = 3;
            else if (strncmp(move_type+3, "四", 3) == 0) target = 4;
            else if (strncmp(move_type+3, "五", 3) == 0) target = 5;
            else if (strncmp(move_type+3, "六", 3) == 0) target = 6;
            else if (strncmp(move_type+3, "七", 3) == 0) target = 7;
            else if (strncmp(move_type+3, "八", 3) == 0) target = 8;
            else if (strncmp(move_type+3, "九", 3) == 0) target = 9;
        }
        // 根据颜色转换为目标列
        // 红方：一路=j=8, 二路=j=7, ..., 九路=j=0 => to_col = 9 - target
        // 黑方：1 路=j=0, 2 路=j=1, ..., 9 路=j=8 => to_col = target - 1
        if (color == COLOR_RED) {
            to_col = 9 - target;
        } else {
            to_col = target - 1;
        }
    } else if (strncmp(move_type, "进", 3) == 0) {
        // 前进
        if (piece_type == PIECE_PAWN) {
            to_col = from_col;
            to_row = (color == COLOR_RED) ? from_row - 1 : from_row + 1;
        } else if (piece_type == PIECE_KNIGHT) {
            // 马走日：横向差 2 格则纵向 1 格，横向差 1 格则纵向 2 格
            // 目标列号
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 计算横向差
            int col_diff = (to_col > from_col) ? (to_col - from_col) : (from_col - to_col);
            // 马走日：横向差 2 格则纵向 1 格，横向差 1 格则纵向 2 格
            if (col_diff == 2) {
                to_row = (color == COLOR_RED) ? from_row - 1 : from_row + 1;
            } else {
                to_row = (color == COLOR_RED) ? from_row - 2 : from_row + 2;
            }
        } else if (piece_type == PIECE_CANNON || piece_type == PIECE_ROOK) {
            // 炮/车纵向移动
            to_col = from_col;
            // 解析步数（可能是阿拉伯数字或中文数字）
            int steps = 1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') {
                steps = t - '0';
            } else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) steps = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) steps = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) steps = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) steps = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) steps = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) steps = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) steps = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) steps = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) steps = 9;
            }
            to_row = (color == COLOR_RED) ? from_row - steps : from_row + steps;
        } else if (piece_type == PIECE_ELEPHANT) {
            // 象走田：根据目标路数计算列号
            // "象 7 进 5"表示 7 路的象进到 5 路
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 象走田：前进 2 格
            to_row = (color == COLOR_RED) ? from_row - 2 : from_row + 2;
        } else if (piece_type == PIECE_ADVISOR) {
            // 士走斜线：根据目标路数计算列号
            // "士 4 进 5"表示 4 路的士进到 5 路
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 士前进 1 格
            to_row = (color == COLOR_RED) ? from_row - 1 : from_row + 1;
        } else if (piece_type == PIECE_KING) {
            // 将/帅进退：和车炮一样，只是每次只走 1 格
            // "帅五进一"表示五路的帅前进 1 格
            to_col = from_col;  // 列不变
            to_row = (color == COLOR_RED) ? from_row - 1 : from_row + 1;  // 前进 1 格
        }
    } else if (strncmp(move_type, "退", 3) == 0) {
        // 后退
        if (piece_type == PIECE_CANNON || piece_type == PIECE_ROOK) {
            to_col = from_col;
            // 步数可能是阿拉伯数字或中文数字
            char target = move_type[3];
            int steps = 1;
            if (target >= '0' && target <= '9') steps = target - '0';
            else {
                if (strncmp(move_type+3, "一", 3) == 0) steps = 1;
                else if (strncmp(move_type+3, "二", 3) == 0) steps = 2;
                else if (strncmp(move_type+3, "三", 3) == 0) steps = 3;
                else if (strncmp(move_type+3, "四", 3) == 0) steps = 4;
                else if (strncmp(move_type+3, "五", 3) == 0) steps = 5;
                else if (strncmp(move_type+3, "六", 3) == 0) steps = 6;
                else if (strncmp(move_type+3, "七", 3) == 0) steps = 7;
                else if (strncmp(move_type+3, "八", 3) == 0) steps = 8;
                else if (strncmp(move_type+3, "九", 3) == 0) steps = 9;
            }
            to_row = (color == COLOR_RED) ? from_row + steps : from_row - steps;
        } else if (piece_type == PIECE_ELEPHANT) {
            // 象走田：根据目标路数计算列号
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 象走田：后退 2 格
            to_row = (color == COLOR_RED) ? from_row + 2 : from_row - 2;
        } else if (piece_type == PIECE_ADVISOR) {
            // 士走斜线：根据目标路数计算列号
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 士后退 1 格
            to_row = (color == COLOR_RED) ? from_row + 1 : from_row - 1;
        } else if (piece_type == PIECE_KNIGHT) {
            // 马退：根据目标路数计算列号
            // "马五退三"表示 5 路的马退到 3 路
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 计算横向差，决定纵向步数
            int col_diff = (to_col > from_col) ? (to_col - from_col) : (from_col - to_col);
            // 马走日：横向差 2 格则纵向 1 格，横向差 1 格则纵向 2 格
            if (col_diff == 2) {
                to_row = (color == COLOR_RED) ? from_row + 1 : from_row - 1;
            } else {
                to_row = (color == COLOR_RED) ? from_row + 2 : from_row - 2;
            }
        } else if (piece_type == PIECE_KING) {
            // 将/帅退：和车炮一样，只是每次只走 1 格
            to_col = from_col;  // 列不变
            to_row = (color == COLOR_RED) ? from_row + 1 : from_row - 1;  // 后退 1 格
        }
    }
    
    if (to_row < 0 || to_row >= BOARD_ROWS || to_col < 0 || to_col >= BOARD_COLS) {
        char msg[128];
        snprintf(msg, sizeof(msg), "  × 不合法：(%d,%d)->(%d,%d)", from_row, from_col, to_row, to_col);
#ifdef GUI_ENABLED
        add_debug_message(gui, msg);
#endif
        return false;
    }
    
    // 先检查走法是否合法
    if (!is_valid_move(gui->game_state->board, from_row, from_col, to_row, to_col)) {
        char msg[128];
        snprintf(msg, sizeof(msg), "  × 不合法：(%d,%d)->(%d,%d)", from_row, from_col, to_row, to_col);
#ifdef GUI_ENABLED
        add_debug_message(gui, msg);
#endif
        return false;
    }
    
    // 执行走棋
    make_move(gui->game_state->board, from_row, from_col, to_row, to_col);

    // 显示成功
    char msg[128];
    snprintf(msg, sizeof(msg), "  √ 合法：(%d,%d)->(%d,%d)", from_row, from_col, to_row, to_col);
#ifdef GUI_ENABLED
    add_debug_message(gui, msg);
#endif

    // 记录到历史
    if (gui->game_state->history_count < MAX_HISTORY) {
        Move m = {from_row, from_col, to_row, to_col};
        gui->game_state->move_history[gui->game_state->history_count].move = m;
        gui->game_state->move_history[gui->game_state->history_count].captured_piece.type = PIECE_EMPTY;
        gui->game_state->move_history[gui->game_state->history_count].captured_piece.color = COLOR_NONE;
        gui->game_state->history_count++;
        gui->game_state->current_history_index = gui->game_state->history_count;
    }
    
    gui->game_state->move_count++;
    // 保存当前 last_move 到 prev_move
    if (gui->game_state->has_last_move) {
        gui->game_state->has_prev_move = true;
        gui->game_state->prev_move = gui->game_state->last_move;
    }
    gui->game_state->has_last_move = true;
    gui->game_state->last_move = (Move){from_row, from_col, to_row, to_col};
    return true;
}

/**
 * 解析并执行中文象棋走法字符串（适配GameState版本）
 * @param state 游戏状态指针
 * @param move_str 中文走法字符串，如"车九平八"
 * @param color 当前走棋方颜色
 * @return 执行成功返回true，失败返回false
 */
bool parse_and_execute_move_gamestate(GameState* state, const char* move_str, Color color) {
    // 检查是否有"前/后"前缀
    bool has_front_prefix = false;  // "前"
    bool has_back_prefix = false;   // "后"
    int prefix_len = 0;
    
    if (strncmp(move_str, "前", 3) == 0) {
        has_front_prefix = true;
        prefix_len = 3;
    } else if (strncmp(move_str, "后", 3) == 0) {
        has_back_prefix = true;
        prefix_len = 3;
    }

    // 查找棋子类型（跳过前缀）
    const char* move_ptr = move_str + prefix_len;
    
    PieceType piece_type = PIECE_EMPTY;

    if (strncmp(move_ptr, "车", 3) == 0 || strncmp(move_ptr, "車", 3) == 0) piece_type = PIECE_ROOK;
    else if (strncmp(move_ptr, "马", 3) == 0 || strncmp(move_ptr, "馬", 3) == 0) piece_type = PIECE_KNIGHT;
    else if (strncmp(move_ptr, "炮", 3) == 0 || strncmp(move_ptr, "砲", 3) == 0 || strncmp(move_ptr, "包", 3) == 0) piece_type = PIECE_CANNON;
    else if (strncmp(move_ptr, "相", 3) == 0 || strncmp(move_ptr, "象", 3) == 0) piece_type = PIECE_ELEPHANT;
    else if (strncmp(move_ptr, "仕", 3) == 0 || strncmp(move_ptr, "士", 3) == 0) piece_type = PIECE_ADVISOR;
    else if (strncmp(move_ptr, "帅", 3) == 0 || strncmp(move_ptr, "将", 3) == 0) piece_type = PIECE_KING;
    else if (strncmp(move_ptr, "兵", 3) == 0 || strncmp(move_ptr, "卒", 3) == 0) piece_type = PIECE_PAWN;
    else return false;

    // 找到己方该类型的棋子，根据走法描述确定是哪一个
    int from_row = -1, from_col = -1;
    int target_col_from_desc = -1;  // 走法中描述的列号

    // 解析列号（可能是阿拉伯数字或中文数字）
    // 先跳过可能的空格，找到列号位置
    int idx = 0;
    // 跳过棋子名（3 字节）
    idx += 3;
    // 跳过空格
    while (move_str[idx] == ' ') idx++;

    // 检查当前字节是否是阿拉伯数字
    if (move_str[idx] >= '0' && move_str[idx] <= '9') {
        // 阿拉伯数字，1 字节
        target_col_from_desc = move_str[idx] - '0';
    } else {
        // 中文数字，3 字节，需要特殊处理
        if (strncmp(move_str+idx, "一", 3) == 0) target_col_from_desc = 1;
        else if (strncmp(move_str+idx, "二", 3) == 0) target_col_from_desc = 2;
        else if (strncmp(move_str+idx, "三", 3) == 0) target_col_from_desc = 3;
        else if (strncmp(move_str+idx, "四", 3) == 0) target_col_from_desc = 4;
        else if (strncmp(move_str+idx, "五", 3) == 0) target_col_from_desc = 5;
        else if (strncmp(move_str+idx, "六", 3) == 0) target_col_from_desc = 6;
        else if (strncmp(move_str+idx, "七", 3) == 0) target_col_from_desc = 7;
        else if (strncmp(move_str+idx, "八", 3) == 0) target_col_from_desc = 8;
        else if (strncmp(move_str+idx, "九", 3) == 0) target_col_from_desc = 9;
    }

    // 处理"前/后"前缀的情况
    if (has_front_prefix || has_back_prefix) {
        // "前/后"表示同一路数（纵线）有多个相同棋子
        // 红方：路数 = 9 - 列号；黑方：路数 = 列号 + 1
        // 对于"后马退六"这种，target_col_from_desc 是目标路数，不是当前路数
        // 所以这里只需要找到所有该类型的棋子，然后按路数分组
        
        // 首先收集所有该类型的棋子，按路数分组
        int road_candidates[10][10];  // road_candidates[road][index] = row*10+col
        int road_count[10] = {0};     // 每个路数的棋子数量
        
        for (int i = 0; i < BOARD_ROWS; i++) {
            for (int j = 0; j < BOARD_COLS; j++) {
                Piece p = state->board[i][j];
                if (p.type == piece_type && p.color == color) {
                    int road = (color == COLOR_RED) ? (9 - j) : (j + 1);
                    if (road >= 1 && road <= 9) {
                        road_candidates[road][road_count[road]++] = i * 10 + j;
                    }
                }
            }
        }
        
        // 如果指定了路数（如"后马五退六"），只考虑该路数的棋子
        // 如果没有指定路数（如"后马退六"），需要在所有有重复的路数中找
        int candidates[10];
        int candidate_count = 0;
        
        if (target_col_from_desc >= 0) {
            // 有指定路数，如"后马五退六"中的"五"
            int road = target_col_from_desc;
            for (int c = 0; c < road_count[road]; c++) {
                candidates[candidate_count++] = road_candidates[road][c];
            }
        } else {
            // 没有指定路数，如"后马退六"
            // 需要在所有有多个棋子的路数中找
            for (int road = 1; road <= 9; road++) {
                if (road_count[road] >= 2) {
                    // 这个路数有多个棋子，可以加前缀区分
                    for (int c = 0; c < road_count[road]; c++) {
                        candidates[candidate_count++] = road_candidates[road][c];
                    }
                }
            }
        }

        if (candidate_count == 0) {
            // 没有同路数的多个棋子，尝试在所有棋子中找最前/后的
            int all_candidates[10];
            int all_count = 0;
            for (int i = 0; i < BOARD_ROWS; i++) {
                for (int j = 0; j < BOARD_COLS; j++) {
                    Piece p = state->board[i][j];
                    if (p.type == piece_type && p.color == color) {
                        all_candidates[all_count++] = i * 10 + j;
                    }
                }
            }
            
            if (all_count == 0) {
                return false;
            } else if (all_count == 1) {
                from_row = all_candidates[0] / 10;
                from_col = all_candidates[0] % 10;
            } else {
                // 多个棋子，找最前或最后的
                int max_row = -1, min_row = BOARD_ROWS;
                int best_col = -1;
                for (int c = 0; c < all_count; c++) {
                    int r = all_candidates[c] / 10;
                    int j = all_candidates[c] % 10;
                    if (r > max_row) { max_row = r; best_col = j; }
                    if (r < min_row) { min_row = r; }
                }
                if (color == COLOR_RED) {
                    // 红方：前=row 小，后=row 大
                    if (has_front_prefix) {
                        from_row = min_row;
                    } else {
                        from_row = max_row;
                    }
                } else {
                    // 黑方：前=row 大，后=row 小
                    if (has_front_prefix) {
                        from_row = max_row;
                    } else {
                        from_row = min_row;
                    }
                }
                from_col = best_col;
            }
        } else if (candidate_count == 1) {
            // 只有一个棋子，直接使用
            from_row = candidates[0] / 10;
            from_col = candidates[0] % 10;
        } else {
            // 多个棋子在同一（或某些）路数，需要根据"前/后"选择
            // "前"=靠近对方，"后"=靠近自己
            // 红方（从下往上攻）：row 小=前（靠近黑方），row 大=后（靠近自己）
            // 黑方（从上往下攻）：row 大=前（靠近红方），row 小=后（靠近自己）
            int max_row = -1, min_row = BOARD_ROWS;
            int best_col = -1;
            
            for (int c = 0; c < candidate_count; c++) {
                int r = candidates[c] / 10;
                int j = candidates[c] % 10;
                if (r > max_row) { max_row = r; best_col = j; }
                if (r < min_row) { min_row = r; }
            }
            
            if (color == COLOR_RED) {
                // 红方：前=row 小，后=row 大
                if (has_front_prefix) {
                    from_row = min_row;
                } else {
                    from_row = max_row;
                }
            } else {
                // 黑方：前=row 大，后=row 小
                if (has_front_prefix) {
                    from_row = max_row;
                } else {
                    from_row = min_row;
                }
            }
            from_col = best_col;
        }
    } else {
        // 没有前缀，使用原有逻辑
        // 找到匹配的棋子
        for (int i = 0; i < BOARD_ROWS; i++) {
            for (int j = 0; j < BOARD_COLS; j++) {
                Piece p = state->board[i][j];
                if (p.type == piece_type && p.color == color) {
                    // 对于有数字描述的走法，需要匹配列号
                    if (target_col_from_desc >= 0) {
                        // 红方：从右到左 1-9 对应 j=8,7,6,5,4,3,2,1,0 => desc_col = 9 - j
                        // 黑方：从左到右 1-9 对应 j=0,1,2,3,4,5,6,7,8 => desc_col = j + 1
                        int desc_col = (color == COLOR_RED) ? (9 - j) : (j + 1);
                        if (desc_col == target_col_from_desc) {
                            from_row = i;
                            from_col = j;
                            break;
                        }
                    } else {
                        // 没有数字描述，使用第一个找到的
                        from_row = i;
                        from_col = j;
                        break;
                    }
                }
            }
            if (from_row != -1) break;
        }
    }

    if (from_row == -1) {
        return false;
    }

    // 解析移动方式和目标
    // 跳过棋子名和列号，找到移动类型（平/进/退）
    // 注意：如果有"前/后"前缀，需要从 prefix_len 之后开始计算
    // 对于"后马退六"这种，没有列号在棋子名后，因为前后缀已经指定了棋子
    int move_type_idx = prefix_len;  // 从前缀之后开始
    // 跳过棋子名（3 字节）
    move_type_idx += 3;
    // 跳过空格
    while (move_str[move_type_idx] == ' ') move_type_idx++;
    
    // 检查是否有列号：如果有前/后前缀，则没有列号；否则检查是否有数字
    bool has_col_number = (prefix_len == 0) &&
                          ((move_str[move_type_idx] >= '0' && move_str[move_type_idx] <= '9') ||
                           strncmp(move_str+move_type_idx, "一", 3) == 0 ||
                           strncmp(move_str+move_type_idx, "二", 3) == 0 ||
                           strncmp(move_str+move_type_idx, "三", 3) == 0 ||
                           strncmp(move_str+move_type_idx, "四", 3) == 0 ||
                           strncmp(move_str+move_type_idx, "五", 3) == 0 ||
                           strncmp(move_str+move_type_idx, "六", 3) == 0 ||
                           strncmp(move_str+move_type_idx, "七", 3) == 0 ||
                           strncmp(move_str+move_type_idx, "八", 3) == 0 ||
                           strncmp(move_str+move_type_idx, "九", 3) == 0);
    
    if (has_col_number) {
        // 跳过列号（阿拉伯数字 1 字节，中文数字 3 字节）
        if (move_str[move_type_idx] >= '0' && move_str[move_type_idx] <= '9') {
            move_type_idx += 1;
        } else {
            move_type_idx += 3;
        }
        // 跳过空格
        while (move_str[move_type_idx] == ' ') move_type_idx++;
    }

    const char* move_type = move_str + move_type_idx;

    int to_row = -1, to_col = -1;

    if (strncmp(move_type, "平", 3) == 0) {
        // 横向移动
        to_row = from_row;
        // 目标位置可能是阿拉伯数字或中文数字
        int target = -1;
        // 跳过"平"字（3 字节）和可能的空格
        int t_idx = 3;
        while (move_type[t_idx] == ' ') t_idx++;
        
        char t = move_type[t_idx];
        if (t >= '0' && t <= '9') target = t - '0';
        else {
            // 中文数字
            if (strncmp(move_type+t_idx, "一", 3) == 0) target = 1;
            else if (strncmp(move_type+t_idx, "二", 3) == 0) target = 2;
            else if (strncmp(move_type+t_idx, "三", 3) == 0) target = 3;
            else if (strncmp(move_type+t_idx, "四", 3) == 0) target = 4;
            else if (strncmp(move_type+t_idx, "五", 3) == 0) target = 5;
            else if (strncmp(move_type+t_idx, "六", 3) == 0) target = 6;
            else if (strncmp(move_type+t_idx, "七", 3) == 0) target = 7;
            else if (strncmp(move_type+t_idx, "八", 3) == 0) target = 8;
            else if (strncmp(move_type+t_idx, "九", 3) == 0) target = 9;
        }
        // 根据颜色转换为目标列
        if (color == COLOR_RED) {
            to_col = 9 - target;
        } else {
            to_col = target - 1;
        }
    } else if (strncmp(move_type, "进", 3) == 0) {
        // 前进
        if (piece_type == PIECE_PAWN) {
            to_col = from_col;
            to_row = (color == COLOR_RED) ? from_row - 1 : from_row + 1;
        } else if (piece_type == PIECE_KNIGHT) {
            // 马走日：横向差 2 格则纵向 1 格，横向差 1 格则纵向 2 格
            // 目标列号
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 计算横向差
            int col_diff = (to_col > from_col) ? (to_col - from_col) : (from_col - to_col);
            // 马走日：横向差 2 格则纵向 1 格，横向差 1 格则纵向 2 格
            if (col_diff == 2) {
                to_row = (color == COLOR_RED) ? from_row - 1 : from_row + 1;
            } else {
                to_row = (color == COLOR_RED) ? from_row - 2 : from_row + 2;
            }
        } else if (piece_type == PIECE_CANNON || piece_type == PIECE_ROOK) {
            // 炮/车纵向移动
            to_col = from_col;
            // 解析步数（可能是阿拉伯数字或中文数字）
            int steps = 1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') {
                steps = t - '0';
            } else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) steps = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) steps = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) steps = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) steps = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) steps = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) steps = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) steps = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) steps = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) steps = 9;
            }
            to_row = (color == COLOR_RED) ? from_row - steps : from_row + steps;
        } else if (piece_type == PIECE_ELEPHANT) {
            // 象走田：根据目标路数计算列号
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 象走田：前进 2 格
            to_row = (color == COLOR_RED) ? from_row - 2 : from_row + 2;
        } else if (piece_type == PIECE_ADVISOR) {
            // 士走斜线：根据目标路数计算列号
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 士前进 1 格
            to_row = (color == COLOR_RED) ? from_row - 1 : from_row + 1;
        } else if (piece_type == PIECE_KING) {
            // 将/帅进退：和车炮一样，只是每次只走 1 格
            to_col = from_col;  // 列不变
            to_row = (color == COLOR_RED) ? from_row - 1 : from_row + 1;  // 前进 1 格
        }
    } else if (strncmp(move_type, "退", 3) == 0) {
        // 后退
        if (piece_type == PIECE_CANNON || piece_type == PIECE_ROOK) {
            to_col = from_col;
            // 步数可能是阿拉伯数字或中文数字
            char target = move_type[3];
            int steps = 1;
            if (target >= '0' && target <= '9') steps = target - '0';
            else {
                if (strncmp(move_type+3, "一", 3) == 0) steps = 1;
                else if (strncmp(move_type+3, "二", 3) == 0) steps = 2;
                else if (strncmp(move_type+3, "三", 3) == 0) steps = 3;
                else if (strncmp(move_type+3, "四", 3) == 0) steps = 4;
                else if (strncmp(move_type+3, "五", 3) == 0) steps = 5;
                else if (strncmp(move_type+3, "六", 3) == 0) steps = 6;
                else if (strncmp(move_type+3, "七", 3) == 0) steps = 7;
                else if (strncmp(move_type+3, "八", 3) == 0) steps = 8;
                else if (strncmp(move_type+3, "九", 3) == 0) steps = 9;
            }
            to_row = (color == COLOR_RED) ? from_row + steps : from_row - steps;
        } else if (piece_type == PIECE_ELEPHANT) {
            // 象走田：根据目标路数计算列号
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 象走田：后退 2 格
            to_row = (color == COLOR_RED) ? from_row + 2 : from_row - 2;
        } else if (piece_type == PIECE_ADVISOR) {
            // 士走斜线：根据目标路数计算列号
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 士后退 1 格
            to_row = (color == COLOR_RED) ? from_row + 1 : from_row - 1;
        } else if (piece_type == PIECE_KNIGHT) {
            // 马退：根据目标路数计算列号
            int target_col = -1;
            int t_idx = 3;
            while (move_type[t_idx] == ' ') t_idx++;
            char t = move_type[t_idx];
            if (t >= '0' && t <= '9') target_col = t - '0';
            else {
                if (strncmp(move_type+t_idx, "一", 3) == 0) target_col = 1;
                else if (strncmp(move_type+t_idx, "二", 3) == 0) target_col = 2;
                else if (strncmp(move_type+t_idx, "三", 3) == 0) target_col = 3;
                else if (strncmp(move_type+t_idx, "四", 3) == 0) target_col = 4;
                else if (strncmp(move_type+t_idx, "五", 3) == 0) target_col = 5;
                else if (strncmp(move_type+t_idx, "六", 3) == 0) target_col = 6;
                else if (strncmp(move_type+t_idx, "七", 3) == 0) target_col = 7;
                else if (strncmp(move_type+t_idx, "八", 3) == 0) target_col = 8;
                else if (strncmp(move_type+t_idx, "九", 3) == 0) target_col = 9;
            }
            // 根据颜色转换为目标列
            if (color == COLOR_RED) {
                to_col = 9 - target_col;
            } else {
                to_col = target_col - 1;
            }
            // 计算横向差，决定纵向步数
            int col_diff = (to_col > from_col) ? (to_col - from_col) : (from_col - to_col);
            // 马走日：横向差 2 格则纵向 1 格，横向差 1 格则纵向 2 格
            if (col_diff == 2) {
                to_row = (color == COLOR_RED) ? from_row + 1 : from_row - 1;
            } else {
                to_row = (color == COLOR_RED) ? from_row + 2 : from_row - 2;
            }
        } else if (piece_type == PIECE_KING) {
            // 将/帅退：和车炮一样，只是每次只走 1 格
            to_col = from_col;  // 列不变
            to_row = (color == COLOR_RED) ? from_row + 1 : from_row - 1;  // 后退 1 格
        }
    }
    
    if (to_row < 0 || to_row >= BOARD_ROWS || to_col < 0 || to_col >= BOARD_COLS) {
        return false;
    }
    
    // 先检查走法是否合法
    if (!is_valid_move(state->board, from_row, from_col, to_row, to_col)) {
        return false;
    }

    // 记录被吃的棋子（用于悔棋）
    Piece captured = state->board[to_row][to_col];

    // 执行走棋
    make_move(state->board, from_row, from_col, to_row, to_col);

    // 记录到历史
    if (state->history_count < MAX_HISTORY) {
        Move m = {from_row, from_col, to_row, to_col};
        state->move_history[state->history_count].move = m;
        state->move_history[state->history_count].captured_piece = captured;
        state->history_count++;
        state->current_history_index = state->history_count;
    }
    
    state->move_count++;
    state->has_last_move = true;
    state->last_move = (Move){from_row, from_col, to_row, to_col};
    return true;
}
