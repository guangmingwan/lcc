/**
 * @file dialog.c
 * @brief LavaX 对话框实现
 * @author QWen
 * @date 2026
 */

#include "xiangqi.h"

/**
 * @brief 绘制游戏结束对话框
 * @param winner 获胜方: 1=红方, 2=黑方
 */
void draw_game_over_dialog(int winner)
{
    /* 绘制对话框背景 */
    Block(10, 40, 120, 95, 0);
    Rectangle(10, 40, 120, 95, 1);
    
    /* 标题 */
    TextOut(36, 45, "游戏结束", 0);
    
    /* 获胜方 */
    if(winner == 0) {
        TextOut(38, 60, "平局!", 0);
    }else if (winner == 1) {
        TextOut(38, 60, "红方赢!", 0);
    } else {
        TextOut(38, 60, "黑方赢!", 0);
    }   
    
    
    /* 提示 */
    TextOut(24, 76, "A:重开 B:退出", 0);
    
    Refresh();
}
