#bigram
int g_difficulty_confirmed = 0;
int g_difficulty_selected = 0; // 0=未选择，1=简单，2=中级，3=困难
/**
 * @brief 处理难度选择菜单的键盘事件
 * @param key 按键值 (0x14=上，0x15=下，0x0D=确认，0x1B=取消)
 * @return 0=未确认，1=已确认
 */
int handle_difficulty_menu_key(char key)
{
    if (key == 0x14)
    {
        /* Up - 向上选择 */
        if (g_difficulty_selected > 1)
        {
            g_difficulty_selected--;
        }
        else
        {
            g_difficulty_selected = 3;
        }
        return 0;
    }
    else if (key == 0x15)
    {
        /* Down - 向下选择 */
        if (g_difficulty_selected < 3)
        {
            g_difficulty_selected++;
        }
        else
        {
            g_difficulty_selected = 1;
        }
        return 0;
    }
    else if (key == 0x0D)
    {
        /* A/确认 */
        g_difficulty_confirmed = 1;
        return 1;
    }
    else if (key == 0x1B)
    {
        /* B/取消 - 默认中级 */
        if (g_difficulty_selected == 0)
        {
            g_difficulty_selected = 2;
        }
        g_difficulty_confirmed = 1;
        return 1;
    }
    return 0;
}
int main() {
    
    int key;
    while (g_difficulty_confirmed == 0)
    {
        key = getchar();

        if (key != 0)
        {
            handle_difficulty_menu_key(key);

            if (g_difficulty_confirmed == 0)
            {
                /* 重新绘制菜单 */
                //draw_difficulty_menu();
                //Refresh();
            }
        }
    }
    printf("quiting...\n");
}