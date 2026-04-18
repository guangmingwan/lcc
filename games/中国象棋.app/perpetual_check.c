/**
 * @file perpetual_check.c
 * @brief 中国象棋长将检测和判负
 * @author QWen 3.5 千问大模型
 * @date 2026
 * 
 * 项目：中国象棋 (FC Chess)
 * 描述：基于 SDL2 的中国象棋游戏，包含 AI 对战、棋谱加载/导出等功能
 */

#include "xiangqi.h"
#include <stdio.h>
#include <string.h>

// Zobrist哈希表用于快速计算局面哈希值
static unsigned long long zobrist_table[BOARD_ROWS][BOARD_COLS][2][8];
static bool zobrist_initialized = false;

// 简单的随机数生成器（用于Zobrist哈希）
static unsigned long long rand64(void) {
    static unsigned long long seed = 123456789ULL;
    seed ^= seed << 13;
    seed ^= seed >> 7;
    seed ^= seed << 17;
    return seed;
}

// 初始化Zobrist哈希表
void init_zobrist(void) {
    if (zobrist_initialized) return;
    
    for (int row = 0; row < BOARD_ROWS; row++) {
        for (int col = 0; col < BOARD_COLS; col++) {
            for (int color = 0; color < 2; color++) {
                for (int type = 0; type < 8; type++) {
                    zobrist_table[row][col][color][type] = rand64();
                }
            }
        }
    }
    zobrist_initialized = true;
}

// 计算棋盘的哈希值
unsigned long long compute_board_hash(const Board board) {
    if (!zobrist_initialized) {
        init_zobrist();
    }
    
    unsigned long long hash = 0;
    for (int row = 0; row < BOARD_ROWS; row++) {
        for (int col = 0; col < BOARD_COLS; col++) {
            Piece piece = board[row][col];
            if (piece.type != PIECE_EMPTY) {
                hash ^= zobrist_table[row][col][piece.color][piece.type];
            }
        }
    }
    return hash;
}

// 检测某个棋子是否被捉（被攻击且价值比攻击者高）
bool is_piece_chased(const Board board, int row, int col, Color chaser_color) {
    Piece target = board[row][col];
    if (target.type == PIECE_EMPTY || target.color == chaser_color) {
        return false;
    }
    
    // 将帅不算被捉（将军是另一种情况）
    if (target.type == PIECE_KING) {
        return false;
    }
    
    // 检查是否被chaser_color的棋子攻击
    for (int r = 0; r < BOARD_ROWS; r++) {
        for (int c = 0; c < BOARD_COLS; c++) {
            Piece attacker = board[r][c];
            if (attacker.type != PIECE_EMPTY && attacker.color == chaser_color) {
                // 检查攻击者是否能吃到目标
                if (is_valid_move_basic(board, r, c, row, col)) {
                    // 捉的定义：攻击价值较高或相等的子
                    if (PIECE_VALUES_PY[target.type] >= PIECE_VALUES_PY[attacker.type]) {
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

// 检测某个走法是否造成捉子
bool move_causes_chase(const Board board, Move move, Color current_color) {
    // 临时棋盘模拟走法
    Board temp_board;
    memcpy(temp_board, board, sizeof(Board));
    
    // 执行走法
    temp_board[move.to_row][move.to_col] = temp_board[move.from_row][move.from_col];
    temp_board[move.from_row][move.from_col].type = PIECE_EMPTY;
    temp_board[move.from_row][move.from_col].color = COLOR_NONE;
    
    Color opponent = get_opponent(current_color);
    
    // 检查对方是否有棋子被捉
    for (int row = 0; row < BOARD_ROWS; row++) {
        for (int col = 0; col < BOARD_COLS; col++) {
            if (temp_board[row][col].color == opponent) {
                if (is_piece_chased(temp_board, row, col, current_color)) {
                    return true;
                }
            }
        }
    }
    return false;
}

// 检测长将：同一方连续将军形成循环局面
bool is_perpetual_check(GameState* state) {
    if (state->position_history_count < 6) {
        return false;  // 至少需要3个回合（6步棋）才能判断循环
    }

    // 确定当前玩家
    Color currentPlayer = state->current_player;

        // 确定当前玩家的走法在历史记录中的索引模式
    // 红方的走法总是在偶数索引 [0, 2, 4, ...]
    // 黑方的走法总是在奇数索引 [1, 3, 5, ...]
    int currentPlayerMod = (currentPlayer == COLOR_RED) ? 0 : 1;

    // 检查当前玩家是否连续将军对手
    int consecutive_checks_by_current = 0;

    // 从最新的走法开始倒序检查当前玩家的走法
    for (int i = state->position_history_count - 1; i >= 0; i--) {
        // 检查是否是当前玩家的走法
        if (i % 2 == currentPlayerMod) {
            PositionRecord* record = &state->position_history[i];
            
            if (record->is_check) {  // 如果这步棋造成对手被将军（即连续将军）
                consecutive_checks_by_current++;
            } else {
                break;  // 不是连续将军，中断检查
            }
        }
    }

    // 如果当前玩家连续将军达到3次或以上，检查是否形成循环局面
    if (consecutive_checks_by_current >= 3) {
        // 检查是否存在重复局面（循环）
        // 检查当前玩家的走法中是否有重复的局面哈希
        for (int i = 0; i < state->position_history_count - 2; i++) {
            if (i % 2 == currentPlayerMod) {  // 当前玩家的走法
                for (int j = i + 2; j < state->position_history_count; j++) {
                    if (j % 2 == currentPlayerMod &&  // 也是当前玩家的走法
                        state->position_history[i].hash == state->position_history[j].hash) {
                        return true;  // 发现重复局面且有连续将军
                    }
                }
            }
        }
    }

    return false;
}

// 检测长捉：连续捉子4次以上且回到原始局面
bool is_perpetual_chase(GameState* state) {
    if (state->position_history_count < 8) {
        return false;  // 至少需要4个回合（8步棋）才能判断
    }
    
    // 获取当前局面哈希
    unsigned long long current_hash = compute_board_hash(state->board);
    
    // 统计当前走棋方连续捉子的次数
    int chase_count = 0;
    // Color current_color = state->current_player;  // UNUSED: 当前未被使用
    
    // 从历史记录中倒序查找
    for (int i = state->position_history_count - 1; i >= 0; i--) {
        PositionRecord* record = &state->position_history[i];
        
        // 只看当前走棋方的走法（间隔2步）
        if ((state->position_history_count - i) % 2 == 1) {
            if (record->is_chase) {
                chase_count++;
                
                // 检查是否回到之前的局面
                if (record->hash == current_hash && chase_count >= 3) {
                    return true;  // 连续捉子3次且回到原局面，判定为长捉
                }
            } else {
                break;  // 中断了连续捉子
            }
        }
    }
    
    return false;
}

// 记录走法到历史（含将军和捉子信息）
void record_move_to_history(GameState* state, Move move) {
    if (state->position_history_count >= MAX_POSITION_HISTORY) {
        // 历史记录满了，移除最早的记录
        memmove(&state->position_history[0], &state->position_history[1], 
                sizeof(PositionRecord) * (MAX_POSITION_HISTORY - 1));
        state->position_history_count--;
    }
    
    // 计算走法后的局面哈希
    unsigned long long hash = compute_board_hash(state->board);
    
    // 检测是否造成将军
    Color opponent = get_opponent(state->current_player);
    bool is_check = is_in_check(state->board, opponent);
    
    // 检测是否造成捉子（在走法之前检测）
    bool is_chase = move_causes_chase(state->board, move, state->current_player);
    
    // 添加到历史记录
    PositionRecord record = {
        .hash = hash,
        .move = move,
        .is_check = is_check,
        .is_chase = is_chase
    };
    
    state->position_history[state->position_history_count++] = record;
}

// 初始化历史记录
void init_position_history(GameState* state) {
    state->position_history_count = 0;
    init_zobrist();
}

// 悔棋功能 - 撤销一步棋
void undo_move_game(GameState* state) {
    if (!state || state->current_history_index <= 0) return;

    // 获取上一步棋的记录（包含吃子信息）
    MoveRecord last_record = state->move_history[state->current_history_index - 1];
    Move last_move = last_record.move;
    Piece captured_piece = last_record.captured_piece;

    // 获取当前在目标位置的棋子（即移动过来的棋子）
    Piece moving_piece = state->board[last_move.to_row][last_move.to_col];

    // 撤销移动：将棋子移回原位
    state->board[last_move.from_row][last_move.from_col] = moving_piece;

    // 恢复被吃掉的棋子（如果有）
    if (captured_piece.type != PIECE_EMPTY) {
        state->board[last_move.to_row][last_move.to_col] = captured_piece;
    } else {
        // 如果没有吃子，目标位置设为空
        state->board[last_move.to_row][last_move.to_col].type = PIECE_EMPTY;
        state->board[last_move.to_row][last_move.to_col].color = COLOR_NONE;
    }

    // 减少当前历史索引
    state->current_history_index--;

    // 恢复历史标记
    if (state->current_history_index > 0) {
        state->last_move = state->move_history[state->current_history_index - 1].move;
        state->has_last_move = true;
    } else {
        state->has_last_move = false;
    }

    // 恢复当前玩家
    state->current_player = get_opponent(state->current_player);

    // 减少走棋计数
    state->move_count--;

    // 重置游戏结束状态
    state->game_over = false;

    // 重置 position_history 到上一步
    if (state->position_history_count > 0) {
        state->position_history_count--;
    }
}

// 向前功能 - 恢复一步棋（与 undo 相反）
void redo_move_game(GameState* state) {
    if (!state || state->current_history_index >= state->history_count) return;

    // 获取当前索引的走棋记录
    MoveRecord record = state->move_history[state->current_history_index];
    Move move = record.move;

    // 获取当前在起始位置的棋子（即要移动的棋子）
    Piece moving_piece = state->board[move.from_row][move.from_col];

    // 执行移动：将棋子移到目标位置
    state->board[move.to_row][move.to_col] = moving_piece;

    // 清空起始位置
    state->board[move.from_row][move.from_col].type = PIECE_EMPTY;
    state->board[move.from_row][move.from_col].color = COLOR_NONE;

    // 增加当前历史索引
    state->current_history_index++;

    // 更新最后一步标记
    state->last_move = move;
    state->has_last_move = true;

    // 切换当前玩家
    state->current_player = get_opponent(state->current_player);

    // 增加走棋计数
    state->move_count++;

    // 更新 position_history
    if (state->position_history_count < MAX_POSITION_HISTORY) {
        PositionRecord* pos_rec = &state->position_history[state->position_history_count];
        pos_rec->hash = compute_board_hash(state->board);
        pos_rec->is_check = is_in_check(state->board, state->current_player);
        pos_rec->is_chase = false;  // 简化处理
        pos_rec->move = move;
        state->position_history_count++;
    }

    // 检查是否将死
    if (is_in_check(state->board, state->current_player)) {
        // 检查是否被将死
        Move moves[MAX_MOVES];
        int move_count = generate_moves(state->board, state->current_player, moves, MAX_MOVES);
        if (move_count == 0) {
            state->game_over = true;
        }
    }
}

// 初始化游戏状态（包括悔棋索引）
void init_game_state(GameState* state) {
    state->current_history_index = 0;
    state->history_count = 0;
    state->move_count = 0;
    state->game_over = false;
    state->has_last_move = false;
    state->position_history_count = 0;
    state->in_check = false;
}
