#ifndef LCD_W
#define LCD_W   160
#endif

#ifndef LCD_H
#define LCD_H   80
#endif

#define USE_AUTO_PY     //自动跳过空码
//#define USE_SCREEN_SAVE   //InputBox时保护最后一行屏幕内容
//#define USE_NEG_DOT     //输入数字时允许负数和小数点
#define USE_QUEWEI      //允许区位输入法
#define USE_EXTRA1      //允许大写字母, 比如ua或者uua
#define USE_EXTRA2      //允许希腊字母, 比如ia或者iia

#ifndef _ime_getchar
#define _ime_getchar    getchar
#endif

#ifndef KEY_ESC
#define KEY_ESC     27
#endif
#ifndef KEY_HELP
#define KEY_HELP	25
#endif
#ifndef KEY_ENTER
#define KEY_ENTER   13
#endif
#ifndef KEY_UP
#define KEY_UP      20
#endif
#ifndef KEY_DOWN
#define KEY_DOWN    21
#endif
#ifndef KEY_RIGHT
#define KEY_RIGHT   22
#endif
#ifndef KEY_LEFT
#define KEY_LEFT    23
#endif
#ifndef KEY_F1
#define KEY_F1      28
#endif
#ifndef KEY_F2
#define KEY_F2      29
#endif
#ifndef KEY_F3
#define KEY_F3      30
#endif
#ifndef KEY_F4
#define KEY_F4      31
#endif
#ifndef KEY_SPACE
#define KEY_SPACE   32
#endif
#ifndef KEY_PAGEUP
#define	KEY_PAGEUP		19
#endif
#ifndef KEY_PAGEDOWN
#define	KEY_PAGEDOWN	14
#endif

#ifdef USE_TI89
extern char pfont_w, pfont_h, pfont_size;
#else
#define pfont_w     6
#define pfont_h     12
#define pfont_size  0x00
#endif

char lava_GetWordMode = 0;
char IME_fp = 0;

int qw2gb(addr qwc, addr buf)
{
    char gb[4];
    if (strlen(qwc) != 4)
    {
        return  -1;
    }
    gb[0] = *(qwc + 0) *10+*(qwc + 1) - 368;
    gb[1] = *(qwc + 2) *10+*(qwc + 3) - 368;
    gb[2] = 0;
    if (gb[0] > 160 && gb[1] > 160)
    {
        strcpy(buf, gb);
    }
    else
    {
        return  -1;
    }
    return gb[1] << 8 | gb[0];
}

long py2gb(int id, addr ims, addr buf)
{
    char fds[80];
    char fp_py;
    addr ptr;
    int max, pos, num, len;
    //   *buf=0;
    len = strlen(ims);
    if (id < 0 || len <= 0 || len > 6)
    {
        return  -1;
    }
#ifdef USE_QUEWEI
    if (*ims == 'v')
    {
        if (qw2gb(ims + 1, buf) == -1)
        {
            return  -1;
        }
        else
        {
            return 0x00010001;
        }
    }
#endif
#ifdef USE_EXTRA1
    if (*ims == 'u')
    {
        if (len == 2)
        {
            num = *(ims + 1);
        }
        else
        if (len == 3 && *(ims + 1) == 'u')
        {
            num = *(ims + 2);
        }
        else
        {
            return  -1;
        }
        if (num >= 'a' && num <= 'z')
        {
            *buf = 163;
            *(buf + 1) = len * 32 + 32 + num;
        }
        else
        if (num >= '1' && num <= '9')
        {
            *buf = 162;
            *(buf + 1) = len * 52 + 24 + num;
        }
        else
        {
            return -1;
        }
        *(buf + 2) = 0;
        return 0x00010001;
    }
#endif
#ifdef USE_EXTRA2
    if (*ims == 'i')
    {
        if (len == 2)
        {
            num = *(ims + 1);
        }
        else
        if (len == 3 && *(ims + 1) == 'i')
        {
            num = *(ims + 2);
        }
        else
        {
            return  -1;
        }
        if (num >= 'a' && num <= 'x')
        {
            *buf = 166;
            *(buf + 1) = len * 32 + num;
        }
        else
        {
            return -1;
        }
        *(buf + 2) = 0;
        return 0x00010001;
    }
#endif
    // 独立拼音
    strcpy(fds, "a   e   m   n   o   ai  an  ao  ei  en  er  hm  ng  ou  ang eng hng");
    ptr = strstr(fds, ims);
    if ((long)ptr > 0 && ((long)(ptr - fds)&3) == 0)
    {
        pos = (ptr - fds) + 282;
    }
    else
    {
        // 声母
        strcpy(fds, "hbchdfgjklmnpqrshtwxyzh");
        if (!(ptr = strchr(fds,  *ims)))
        {// 声母不存在
            return  -1;
        }
        //ch sh zh
        if (*++ims == 'h')
        {
            ims++;
            ptr++;
            len--;
        }/*
        if (len == 1)
        {
            return -1;
        }*/
        pos = (ptr - fds) * 132 + 350;
        // 韵母
        if (len == 2)
        {
            strcpy(fds, "a   e   i   o   u   v");
            //pos = pos + 0;
        }
        else
        if (len == 3)
        {
            strcpy(fds, "ai  an  ao  ei  en  ia  ie  in  iu  ou  ua  ue  ui  un  uo  ve");
            pos = pos + 24;
        }
        else
        if (len >= 4)
        {
            strcpy(fds, "ang eng ian iao ing ong uai uan iangionguang");
            pos = pos + 88;
        }
        if (!(ptr = strstr(fds, ims)))
        {// 韵母不存在
            return  -1;
        }
        pos = pos + (ptr - fds);
    }
    if ((fp_py=IME_fp) == 0)
    {
        if ((fp_py = fopen("/LavaData/py2gb.ime", "rb")) == 0)
        {
            return  -1;
        }
    }
    fseek(fp_py, pos, 0);
    max = getc(fp_py) | getc(fp_py)<<8;
    //fread(&max, 1, 2, fp_py);
    if (max == -1 || max <= id)
    {
        num = -1;
    }
    else
    {
        //fread(&pos, 1, 2, fp_py);
        pos = getc(fp_py) | getc(fp_py)<<8;
        if ((num = max - id) > 9)
        {
            num = 9;
        }
        fseek(fp_py, (id << 1) + pos, 0);
        fread(buf, 1, num << 1, fp_py);
        *(addr)(buf + (num << 1)) = 0;
        //buf[num << 1] = 0;
    }
    if (IME_fp == 0)
    {
        fclose(fp_py);
    }
    return (long)max << 16 | num;
}

//------------------------------------------------------------//
int _convert_pad_key(addr buf, int max_len, addr p_len, addr p_key, addr p_pad_key, char min_char, char max_char)
{
    char len, key, pad_key, cont_key;
    cont_key = 0;
    len = *p_len;
    key = *p_key;
    pad_key = *p_pad_key;
    if (pad_key == 0)
    {
        if (key == KEY_UP || key == KEY_DOWN || key == KEY_RIGHT)
        {
            if (lava_GetWordMode == 2 && len != 0)
            {
                return 0;
            }
            pad_key = min_char;
            if (key == KEY_UP)
            {
                pad_key = max_char;
            }
            key = pad_key;
        }
    }
    else
    {
        if (key == KEY_UP)
        {
            if (--pad_key < min_char) pad_key = max_char;
            if (--len > 0) cont_key = key;
            key = pad_key;
        }
        else if ((key & 0x7f) == KEY_DOWN)
        {
            if (++pad_key > max_char) pad_key = min_char;
            if (--len > 0) cont_key = key;
            key = pad_key;
        }
        else if (key == KEY_LEFT || key == KEY_F2)
        {
            if (len >= 2)
            {
                pad_key = *(addr)(buf + (len - 2));
                if (pad_key & 0x80) pad_key = 0;
            }
            else
                pad_key = 0;
            key = KEY_F2;
        }
        else if (key == KEY_RIGHT)
        {
            if (len < max_len)
            {
                pad_key = min_char;
            #ifndef USE_AUTO_PY
                if (lava_GetWordMode == 2)
                {// 中文
                    key = *(addr)(buf + (len - 1));
                    if (key == 'a' || key == 'e' || key == 'i' || key == 'o')
                    {
                        pad_key = 'n';
                    }
                    else if (key == 'n')
                    {
                        pad_key = 'g';
                    }
                }
            #endif
                if (len > 0) cont_key = KEY_DOWN | 0x80;
                key = pad_key;
            }
            else
            {
                key = 0;
            }
        }
        else if (key == KEY_ESC)
        {
            pad_key = 0;
        }
        else if (key == KEY_ENTER)
        {
            if (lava_GetWordMode == 2)
            {
                key = 0;
            }
            pad_key = 0;
        }
    }
#ifdef  USE_NEG_DOT
    if (key == KEY_PAGEUP || key == KEY_PAGEDOWN)
    {
       if (lava_GetWordMode == 1)
        {// 数字
            if (key == KEY_PAGEUP)
                key = '.';
            else
                key = '-';
            if (pad_key) len--;
        }
    }
#endif
    *p_len = len;
    *p_key = key;
    *p_pad_key = pad_key;
    return cont_key;
}

int GetWord_CHS(addr hz) //节省内存, 这个数组由上一级调用提供, 最小32字节
{
    //char hz[32];
    char i, key, ims[10];
    char pad_key, cont_key;
    long res;
    int x, id, ch, num, max, update;
    
    pad_key = 0;
    ims[0] = 0;
    i = 0;
    ch = 0;
    id = 0;
    num = 0;
    max = 0;
    update = 0;
    Box(0, LCD_H-(pfont_h+3), LCD_W-1, LCD_H-1, 1, 0);
    TextOut(1, LCD_H-(pfont_h+1), "拼", 0x41|pfont_size);
    Box(1, LCD_H-(pfont_h+2), pfont_h+1, LCD_H-2, 1, 2);
    
    IME_fp = fopen("/LavaData/py2gb.ime", "rb");
    cont_key = 0;
    for (;;)
    {
    #ifdef  USE_AUTO_PY
        if (cont_key)
        {
            key = cont_key;
        }
        else
    #endif
        {
            key = _ime_getchar();
        }
    #ifdef USE_QUEWEI
        if (ims[0] == 'v' && i >= 2)
        {
            _convert_pad_key(ims, 6, &i, &key, &pad_key, '0', '9');
            cont_key = 0;
        }
        else
    #endif
        {
        #ifdef  USE_AUTO_PY
            cont_key = 
        #endif
            _convert_pad_key(ims, 6, &i, &key, &pad_key, 'a', 'z');
        }
        //
        if ((key >= 'a' && key <= 'z')
        #ifdef USE_QUEWEI
            || (ims[0]=='v' && key >= '0' && key <= '9')
        #endif
        )
        {
            if (i < 6)
            {
                ims[i] = key;
                ims[++i] = 0;
                update = 1;
            }
        }
        else if (i == 0)
        {
            ch = key;
            break;
        }
        else if (key == KEY_F2 || (key == KEY_LEFT && res == -1))
        {
            ims[--i] = 0;
            update = 1;
        }
        else if (key == KEY_UP || key == KEY_PAGEUP)
        {
            if (id >= 9)
            {
                id = id - 9;
                update = 2;
            }
        }
        else if (key == KEY_DOWN || key == KEY_PAGEDOWN)
        {
            if (id + 9 < max)
            {
                id = id + 9;
                update = 2;
            }
        }
        else if (key == KEY_RIGHT)
        {
            if (max > 0) if (++num >= 9) num = 0;
        }
        else if (key == KEY_LEFT)
        {
            if (max > 0) if (--num < 0) num = 8;
        }
        else if (key == KEY_ENTER || key == KEY_SPACE)
        {
            if (max > 0)
            {
                //ch = hz[num<<1] | hz[num<<1|1]<<8;
                ch = *(addr)(hz + (num << 1)) | *(addr)(hz + (num << 1 | 1)) << 8;
                break;
            }
        }
        else if (key == KEY_ESC)
        {
            ims[i = 0] = 0;
            update = 1;
        }
        else if (key != 0)
        {
            ch = key;
            break;
        }
        if (update)
        {
            if (update == 1)
            {
                id = 0;
                max = 0;
            }
            update = 0;
            res = py2gb(id, ims, hz);
            if (res == -1)
            {
                max = 0;
                num = 0;
            #ifdef  USE_AUTO_PY
                if ((cont_key & 0x80) && key == 'z')
                {
                    cont_key = KEY_F2;
                }
            #endif
            }
            else
            {
                max = res >> 16;
            #ifdef  USE_AUTO_PY
                cont_key = 0;
            #endif
            }
        }
        TextOut(15, LCD_H-(pfont_h+1), ims, 0x41|pfont_size);
        x = 15 + pfont_w * i;
        if (pad_key) Box(x - pfont_w, LCD_H-(pfont_h+1), x - 1, LCD_H-2, 1, 2);
        Box(x, LCD_H-(pfont_h+2), 52+9*pfont_h, LCD_H-1, 1, 0);
        if (max > 0)
        {
            if (num >= max - id)
            {
                num = max - id - 1;
            }
            TextOut(52, LCD_H-(pfont_h+1), hz, 0x41|pfont_size);
            if (!pad_key) Box(52+num*pfont_h, LCD_H-(pfont_h+2), 51+(num+1)*pfont_h, LCD_H-1, 1, 2);
        }
    }
    //
    fclose(IME_fp);
    IME_fp = 0;
    return ch;
}

int _GetWord(char mode)
{
    // mode
    // 0 - ENG
    // 1 - NUM
    // 2 - CHS
    // 3 - LAST
    char str[32];
    addr num_str, p;
    int ch;
    mode = mode & 3;
    if (mode == 3)
    {
        mode = lava_GetWordMode;
    }
    else
    {
        lava_GetWordMode = mode;
    }
    if (mode == 2)
    {
        ch = GetWord_CHS(str);
    }
    else
    {
        ch = _ime_getchar();
        if (mode == 1)
        {// 数字
        #ifndef  USE_TI89
            strcpy(str, "0bnmghjtyu--.");
        #else
            strcpy(str, "vqrslmnghio w");
        #endif
        #ifndef USE_NEG_DOT
            str[10] = 0;
        #endif
        	p = strchr(str, ch);
        	if (p)
        	{
        		ch = p - str;
        		strcpy(str, "0123456789--.");
        		return str[ch];
        	}
        	else if (isprint(ch))
        	{
        	    return 0;
        	}
        }
    }
    return ch;
}

char InputString(char x, char y, addr buf, char max_len, int ime_mode, long _draw_ime_pos)
{
    int ch;
    char _x, len, res, key;
    char pad_key, is_cap, mode;
    char update_ime, str[3];
    pad_key = 0;
    is_cap = 0;
    *(buf+max_len) = 0;
    len = strlen(buf);
    mode = ime_mode & 3;
    if (mode == 3)
    {
        mode = lava_GetWordMode;
    }
    update_ime = 0;
    for (;;)
    {
        if (update_ime && _draw_ime_pos)
        {
            update_ime = 0;
            if (mode == 0)
            {
                if (is_cap) strcpy(str, "EN");
                else strcpy(str, "en");
            }
            else if (mode == 1)
            {
                strcpy(str, "数");
            }
            else
            {
                strcpy(str, "CH");
            }
            TextOut(_draw_ime_pos & 0xffff, _draw_ime_pos >> 16, str, 0x42|pfont_size);
        }
        Box(x, y, x+max_len*pfont_w+1, y+pfont_h-1, 1, 0);
        TextOut(x, y, buf, 0x41|pfont_size);
        _x = len*pfont_w + x;
        if (pad_key) Box(_x - pfont_w, y+1, _x - 1, y+pfont_h-1, 1, 2);
        else Box(_x, y+1, _x+1, y+pfont_h-2, 1, 1);
        ch = _GetWord(mode);
        key = ch;
        if (mode == 0)
        {
            if (is_cap)
            {
                _convert_pad_key(buf, max_len, &len, &key, &pad_key, 'A', 'Z');
            }
            else
            {
                _convert_pad_key(buf, max_len, &len, &key, &pad_key, 'a', 'z');
            }
            ch = key;
        }
        else if (mode == 1)
        {
            _convert_pad_key(buf, max_len, &len, &key, &pad_key, '0', '9');
            ch = key;
        }
        if (ch == KEY_LEFT || ch == KEY_F2)
        {// 左键/F2, 删除字符
            if (len > 0)
            {
                if (--len>0 && (*(buf+len)&0x80))
                {
                    --len;
                }
            }
            *(buf+len) = 0;
            continue;
        }
        if (ch & 0x80)
        {
            if (len < max_len-1)
            {
                *(buf+len++) = ch&255;
                *(buf+len++) = ch>>8;
                *(buf+len) = 0;
            }
            continue;
        }
        if (isprint(ch))
        {
            if (len < max_len)
            {
                *(buf+len++) = ch;
                *(buf+len) = 0;
            }
            continue;
        }
        if (ch == KEY_ENTER)
        {
            res = len;
            break;
        }
        if (ch == KEY_ESC)
        {
            if (len == 0)
            {
                res = 0;
                break;
            }
            len = 0;
            *buf = 0;
        }
        else if (ch == KEY_F1 || ch == 26/*KEY_SHIFT*/)
        {
            if (!(ime_mode & 0x80) && ime_mode != 1)
            {
                is_cap = 0;
                pad_key = 0;
                update_ime = 1;
                if (++mode > 2)
                {
                    mode = 0;
                    Box(0, LCD_H-(pfont_h+3), LCD_W-1, LCD_H-1, 1, 0);
                    if (!_draw_ime_pos) _draw_ime_pos = 1 | (LCD_H-(pfont_h+1)<<16);    //切换过中文输入法, 则可以显示其它输入法状态
                }
            }
            //Box(0, LCD_H-(pfont_h+3), LCD_W-1, LCD_H-1, 1, 0);
            //TextOut(1, LCD_H-(pfont_h+1), "英", 0x41|pfont_size);
            //Box(1, LCD_H-(pfont_h+2), pfont_h+1, LCD_H-2, 1, 2);
        }
        else if ((ch == KEY_PAGEUP || ch == 18/*KEY_CAPS*/) && mode == 0)
        {
            update_ime = 1;
            is_cap = !is_cap;
            if (len > 0)
            {
                ch = *(buf + len - 1);
                if (is_cap) ch = toupper(ch);
                else ch = tolower(ch);
                *(buf + len - 1) = ch;
            }
        }
        if (len == max_len)
        {
            Beep();
        }
    }
    *(buf+len) = 0;
    if (len == 0)
    {
        //strcpy(buf, "NoName");
    }
    while(CheckKey(128)) Delay(4);
    //
    _x = len*pfont_w + x;
    Box(_x, y+1, _x+1, y+pfont_h-2, 1, 0);
    return res;
}

int InputBox(addr title, addr buf, int len, int ime_mode)
{
#ifdef USE_SCREEN_SAVE
	char tmp[LCD_W / 8 * (2 * 12 + 6 + 4)];
#endif
    int x, y, w, h, res;
    int sx, sy, sh;
    w = len * 6 + 6;
    h = 2 * 12 + 6;
    x = LCD_W - w >> 1;
    y = LCD_H - h - 12 >> 1;
#ifdef USE_SCREEN_SAVE
    GetBlock(sx = 0, sy = y - 1, LCD_W, sh = h + 4, 0x40, tmp);
#endif
    Box(x-1, y-1, x+w+2, y+h+2, 1, 0);
    Box(x, y, x+w, y+h, 0, 1);
    x = x + 2;
    y = y + 2;
    w = w - 4;
    h = h - 4 >> 1;
    TextOut(x+1, y+1, title, 0x41);
    Box(x, y, x+w, y+h, 1, 2);
    Line(x+w-2, y+2, x+w-10, y+10, 0);
    Line(x+w-10, y+2, x+w-2, y+10, 0);
    res = InputString(x+1, y+15, buf, len, ime_mode, (x + w - 12) | (y + 2) << 16);
#ifdef USE_SCREEN_SAVE
    WriteBlock(0, sy, LCD_W, sh, 0x40, tmp);
#endif
    return res;
}

#define INPUT_ENG	0,0
#define INPUT_NUM	1,0
#define INPUT_CHS	2,0

/*#define InputNUM(title, buf, len) 	InputBox(title, buf, len, INPUT_NUM)
#define InputENG(title, buf, len) 	InputBox(title, buf, len, INPUT_ENG)
#define InputCHS(title, buf, len) 	InputBox(title, buf, len, INPUT_CHS)*/
