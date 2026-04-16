#ifndef _H_LAVA
#define _H_LAVA

#if !defined(LCD_W) || !defined(LCD_H)
#undef  LCD_W
#undef  LCD_H
#define LCD_W   0
#define LCD_H   0
#endif

#ifndef _USE_DELAY_REFRESH
#define _USE_DELAY_REFRESH  0
#endif

#ifdef __LVC__
//#define _USE_LAVA_CHAR
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <graph.h>
#include <system.h>
#include <keydef.h>
#include <time.h>
#include <thread.h>

typedef unsigned char*  addr;
typedef unsigned char   u8;
typedef unsigned short  u16;
typedef unsigned long   u32;
#define char            u8

static int GAME_DISP_W = LCD_W;
static int GAME_DISP_H = LCD_H;
static int scale_mode = 0, scale_bold = 0;
static double scale_w = 1.0, scale_h = 1.0;
static double move_x = LCD_W / 2.0, move_y = LCD_H / 2.0;
int LCD_TYPE;
DCInfo di_hw, di_mem, di_buf, di_tmp;

#ifndef __IAVA__
enum
{
	BMP_RGB565,
	BMP_RGB555,
	BMP_BGR555,
	BMP_RGB24,
	BMP_RGB32,
	BMP_ARGB32,
	BMP_BGR565
};
#endif

#define LCD_W_MAX       320 //240 / 160,    注意色阶
#define LCD_H_MAX       240 //160 / 80

#define WB_COPY         1
#define WB_NOT          2
#define WB_OR           3
#define WB_AND          4
#define WB_XOR          5
#define WB_TRANS        6
#define WB_ALPHA        0x80    //扩展用法
#define COLOR_TRANS     RGB(255,0,255)
#define COLOR_BLACK     RGB(0,0,0)
#define COLOR_WHITE     RGB(255,255,255)

#define unsigned
#define int             short
//#define L               (addr)
#define FILE_P          FILE*

#define strcpy(a,b)     strcpy((void*)(a), (void*)(b))
//#define sprintf(s,c,a)  sprintf((void*)s, c, a)

HDC _HW_GBUF, LCD_MEM, LCD_BUF, LCD_TMP;
int _lcd_w = 240, _lcd_h = 160;       //160x80 / 240x160
u32 FgColor = COLOR_BLACK;
u32 BgColor =  COLOR_WHITE;
u16 _fg_color16 = 0, _bg_color16 = 0xffff;
volatile u8 _EmuRunning = 0xff;
u8 need_update_lcd;

void __Refresh();
#define _RefreshLcd()   {if (need_update_lcd) {need_update_lcd = 2; __Refresh();}}

int TICK_PER_SEC = 256;
int Getms()
{
    _RefreshLcd();
    if (TICK_PER_SEC == 256)
    {
        return (clock() * 256 / 1000) & 255;
    }
    else
    {
        return clock() & 1023;
    }
}

void Delay(int ms)
{
    _RefreshLcd();
    Sleep(ms);
}

void Beep()
{
}

#define KEY_UP      20  //0x14
#define KEY_DOWN    21  //0x15
#define KEY_RIGHT   22  //0x16
#define KEY_LEFT    23  //0x17
#define KEY_ENTER   13  //0x0D
#define KEY_ESC     27  //0x1B
#define KEY_F1      28  //0x1C
#define KEY_F2      29  //0x1D
#define KEY_PU      19  //0x13
#define KEY_PD      14  //0x0E
#define KEY_A       KEY_ENTER
#define KEY_B       KEY_ESC
#define KEY_SEL     KEY_F1
#define KEY_STA     25  //HELP
#define KEY_L       KEY_PU
#define KEY_R       KEY_PD
#define KEY_X       KEY_F2
#define KEY_Y       'y'

#define GAME_KEY_MAX    13
const char _gkey2lkey[GAME_KEY_MAX] =
{
    0, KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_A, KEY_B, KEY_SEL, KEY_STA, KEY_L, KEY_R, KEY_X, KEY_Y
};
char _gkey2vkey[GAME_KEY_MAX];
char _vkey2lkey[256];

void gkey_init(void)
{
    int n;
    char gkey;
    _vkey2lkey[0] = 0;
    for (n = 1; n < 256; n++)
    {
        gkey = GetGameAction(n);
        if (gkey >= GKEY_UP && gkey <= GKEY_Y && _gkey2vkey[gkey] == 0)
        {
            _gkey2vkey[gkey] = n;
            _vkey2lkey[n] = _gkey2lkey[gkey];
        }
        else
        {
            _vkey2lkey[n] = 0;
        }
    }
}

// keydef.h, GKEY_UP的值为1
#define PAD_UP          (1ul << (GKEY_UP - 1))
#define PAD_DOWN        (1ul << (GKEY_DOWN - 1))
#define PAD_LEFT        (1ul << (GKEY_LEFT - 1))
#define PAD_RIGHT       (1ul << (GKEY_RIGHT - 1))
#define PAD_A           (1ul << (GKEY_A - 1))
#define PAD_B           (1ul << (GKEY_B - 1))
#define PAD_SEL         (1ul << (GKEY_SELECT - 1))
#define PAD_STA         (1ul << (GKEY_START - 1))
#define PAD_L           (1ul << (GKEY_L - 1))
#define PAD_R           (1ul << (GKEY_R - 1))
#define PAD_X           (1ul << (GKEY_X - 1))
#define PAD_Y           (1ul << (GKEY_Y - 1))
#define PAD_DIR_MASK    (PAD_UP|PAD_DOWN|PAD_RIGHT|PAD_LEFT)

u16 _pad_held, _pad_down, _pad_up, _pad_rec;
u16 _read_pad(void)
{
    int n;
    u16 mask = 0x0001;
    _pad_held = 0;
    for (n = 1; n < GAME_KEY_MAX; n++)
    {
        _pad_held |= -CheckKey(_gkey2vkey[n]) & mask;
        mask <<= 1;
    }
    //
    _pad_down = (_pad_held ^ _pad_rec) & _pad_held;
    _pad_up = (_pad_held ^ _pad_rec) & _pad_rec;
    //
    _pad_rec = _pad_held;
    return _pad_held;
}

static short _release_key = 0;
#define FIX_LAST_KEY    0   //没有消息按键机制时, 需要修正按键
#if FIX_LAST_KEY == 0
static u8 _lav_key = 0;
#else
static u8 _last_key = 0;
#endif

int SetScaleMode(int new_mode);
static u8 read_all_keys(void)
{// 释放Inkey需要的队列
    /*u8 last_key = 0;
    u8 key = 0;
    while((key = GetKey()) != 0)
    {
        last_key = key;
    }
    return _vkey2lkey[last_key];*/
    u16 pad = _read_pad();
    u16 mask = 0x0001;
    int n;
    u8 ch;
    if (_pad_down)
    {
        for (n = 1; n < GAME_KEY_MAX; n++)
        {
            if (_pad_down & mask)
            {
                ch = _gkey2lkey[n];
                if (_lav_key != ch)
                {
                    _lav_key = ch | 0x80;
                }
            }
            mask <<= 1;
        }
    #if _SCREEN_KEY != 0
        if (_pad_held == (PAD_L|PAD_R) && _pad_down == PAD_R)
        {
            SetScaleMode(scale_mode + 1);
            need_update_lcd = 2;
            __Refresh();
        }
    #endif
    }
    if (_pad_up)
    {
        for (n = 1; n < GAME_KEY_MAX; n++)
        {
            if (_pad_up & mask)
            {
                ch = _gkey2lkey[n];
                if (_lav_key == ch)
                {
                    _lav_key = 0;
                }
            }
            mask <<= 1;
        }
    }
    return 0;
}

long _CheckKey(char key)
{
    int n;
    _RefreshLcd();
    (void)read_all_keys();
    if (key < 128)
    {
        for (n = 1; n < GAME_KEY_MAX; n++)
        {
            if (key == _gkey2lkey[n])
            {
                return (_pad_held & (1ul << (n - 1))) ? -1 : 0;
                //return -CheckKey(_gkey2vkey[n]); //LVC的CheckKey返回0, 1
            }
        }
    }
    else
    {
        for (n = 1; n < GAME_KEY_MAX; n++)
        {
            //if (CheckKey(_gkey2vkey[n]))
            if (_pad_held & (1ul << (n - 1)))
            {
                return _gkey2lkey[n];
            }
        }
    }
    return 0;
}
#define CheckKey        _CheckKey

static u8 check_release_key(void)
{
    u8 k = 0;
    short ch = 0;
    if (_release_key > 0)
    {
    #if FIX_LAST_KEY != 0
        if (_last_key != 0)
        {
            if (CheckKey(_last_key))
            {
                ch = _last_key;
            }
        }
        if (ch <= 0)
    #endif
        {
            ch = CheckKey(128);
        }
        if (_release_key == ch || _release_key == 128)
        {
            k = ch;
        }
        _release_key = 0;
    }
    return k;
}

/*char getchar()
{
    while(GetKey());
    return _vkey2lkey[WaitKey() & 255];
}*/

int Inkey(void)
{
    u8 k = check_release_key(); //0;
    _RefreshLcd();
    if (k == 0)
    {// 按键队列
        k = read_all_keys();
    #if FIX_LAST_KEY == 0
        if (_lav_key & 0x80)
        {
            _lav_key &= 0x7f;
            k = _lav_key;
        }
    #else
        if (k != 0)
        {
            _last_key = k;
        }
    #endif
    }
    return k;
}

int lava_getchar(void)
{
    u8 k, t;
    _RefreshLcd();
    k = check_release_key();
    if (k == 0)
    {
        while ((k = Inkey()) == 0)
        {
            Delay(1);
            if (_EmuRunning == 0)
            {
                break;
            }
        }
    #if FIX_LAST_KEY != 0
        _last_key = k;
    #endif
        (void)read_all_keys();
    }
    return k;
}
#define getchar lava_getchar

void ReleaseKey(char key)
{
    _release_key = (u16)(u8)key;
    (void)read_all_keys();
}

void ClearScreen()
{
    ClearArea(LCD_BUF);
}

void mem_to_tmp_1x5();
void mem_to_tmp_1x5_bold();
void __Refresh()
{
    if (need_update_lcd != 2)
    {
        //BitBlt(LCD_MEM, 0, 0, GAME_DISP_W, GAME_DISP_H, LCD_BUF, 0, 0, DRAW_COPY);
        memcpy(di_mem.mem, di_buf.mem, di_mem.LineWidths * di_mem.height);
    }
    if (scale_mode == 0)
	{
        BitBlt(_HW_GBUF, 0, 0, GAME_DISP_W, GAME_DISP_H, LCD_MEM, 0, 0, DRAW_NOT);
    }
    else if (scale_mode == 15)
    {// w*1.5, h*2
        if (scale_bold)
        {
            mem_to_tmp_1x5_bold();
        }
        else
        {
            mem_to_tmp_1x5();
        }
        BitBlt(_HW_GBUF, 0, 0, 240, 160, LCD_TMP, 0, 0, DRAW_NOT);
    }
    else
    {
        BitBlt(LCD_TMP, 0, 0, GAME_DISP_W, GAME_DISP_H, LCD_MEM, 0, 0, DRAW_NOT);
        Rotate(_HW_GBUF, LCD_TMP, 0, 0, GAME_DISP_W, GAME_DISP_H,
            0,
            scale_w, scale_h,
            move_x, move_y, DRAW_COPY
        );
    }
    UpdateArea(_HW_GBUF);
    need_update_lcd = 0;
}

#if _USE_DELAY_REFRESH == 0
#define Refresh __Refresh
#else
void Refresh()
{
    need_update_lcd = 1;
    memcpy(di_mem.mem, di_buf.mem, di_mem.LineWidths * di_mem.height);
}
#endif

void SetScreen(int mode)
{
    ClearScreen();
    need_update_lcd = 0;
    __Refresh();
}

u16 _pal256[256];
u16 _c32_to_c16(u32 c32);
void _calc_pal256()
{
	int i;
	u8 lv9[]={0,0x20,0x40,0x60,0x80,0xa0,0xc0,0xe0,0xff};
	u8 lv5[]={0,0x40,0x80,0xc0,0xff};
    _pal256[0] = 0x0000;
    _pal256[255] = 0xffff;
	for (i = 0; i < 225; i++)
	{
	    _pal256[i + 16] = _c32_to_c16(RGB(lv5[i%5], lv9[i/25], lv5[(i/5)%5]));
	}
}

#pragma func 3
void mem_to_tmp_1x5()
{
    int w, h;
    u8* src = (u8*)di_mem.mem;
    u8* dst = (u8*)di_tmp.mem;
    for (h = 0; h < 80; h++)
    {
        for (w = 0; w < 160; w += 2)
        {
            u16 A, B;
            A = *(u16*)src; src += 2;
            B = *(u16*)src; src += 2;
            *(u16*)(dst + 480) = *(u16*)dst = A; dst += 2;
            *(u16*)(dst + 480) = *(u16*)dst = A+B >> 1; dst += 2;
            *(u16*)(dst + 480) = *(u16*)dst = B; dst += 2;
        }
        dst += 480;
    }
}
void mem_to_tmp_1x5_bold()
{
    int w, h;
    u8* src = (u8*)di_mem.mem;
    u8* dst = (u8*)di_tmp.mem;
    for (h = 0; h < 80; h++)
    {
        for (w = 0; w < 160; w += 2)
        {
            u16 A, B;
            A = *(u16*)src; src += 2;
            B = *(u16*)src; src += 2;
            *(u16*)(dst + 480) = *(u16*)dst = A; dst += 2;
            *(u16*)(dst + 480) = *(u16*)dst = A|B; dst += 2;
            *(u16*)(dst + 480) = *(u16*)dst = B; dst += 2;
        }
        dst += 480;
    }
}
void loadImg8bit(HDC hdc, char* adr, int w, int h, u16* _pal256)
{
    DCInfo di;
    long size;
    u16* dst;
    GetDCInfo(hdc, &di);
    dst = (u16*)di.mem;
    size = w * h;
    while (--size >= 0)
    {
        *dst++ = ~_pal256[*(u8*)adr++];
    }
}
void loadImg1bit(HDC hdc, char* adr, int w, int h, u16 fg_color, u16 bg_color)
{
    DCInfo di;
    long size;
    u16* dst;
    u8 mask;
    u8 c_src;
    GetDCInfo(hdc, &di);
    dst = (u16*)di.mem;
    if (w & 7)
    {
        while (--h >= 0)
        {
            mask = 0;
            size = w;
            while (--size >= 0)
            {
                if ((mask >>= 1) == 0)
                {
                    mask = 0x80;
                    c_src = *(u8*)adr++;
                }
                *dst++ = c_src & mask ? fg_color : bg_color;
            }
        }
    }
    else
    {
        mask = 0;
        size = w * h;
        while (--size >= 0)
        {
            if ((mask >>= 1) == 0)
            {
                mask = 0x80;
                c_src = *(u8*)adr++;
            }
            *dst++ = c_src & mask ? fg_color : bg_color;
        }
    }
}
void GetBlock(int x, int y, int w, int h, int mode, addr data)
{
    //HDC lcd_dst = _get_draw_dst(type);
    u8* dst;
    dst = (mode & 0x40) ? (u8*)di_mem.mem : (u8*)di_buf.mem;
    x &= ~7;
    w &= ~7;
    dst += y * di_buf.LineWidths + (x << 1);
#if !defined(CMODE) || CMODE <= 1
    w >>= 3;
    while (h-- > 0)
    {
        int n, b;
        for (n = 0; n < w; n++)
        {
            u8 d8;
            for (b = 0; b < 8; b++)
            {
                u16 c = *(u16*)dst; dst += 2;
                d8 <<= 1;
                if (c != _bg_color16)
                {
                    d8 |= 1;
                }
            }
            *data++ = d8;
        }
        dst += di_buf.LineWidths - w * 16;
    }
#endif
}
u32 _c16_to_c32(u32 c)
{
    u32 c32;
    if (LCD_TYPE == BMP_BGR555)
    {
        c32 = (c & 0x7c00) >> 7 | (c & 0x03e0) << 6 | (c & 0x1f) << 19;     //BGR555 -> RGB888
    }
    else if (LCD_TYPE == BMP_BGR565)
    {
        c32 = (c & 0xf800) >> 8 | (c & 0x07e0) << 5 | (c & 0x1f) << 19;     //BGR565 -> RGB888
    }
    /*else if (LCD_TYPE == BMP_RGB555)
    {
        c32 = (c & 0x7c00) << 9 | (c & 0x03e0) << 6 | (c & 0x1f) << 3;      //RGB555 -> RGB888
    }*/
    else //if (LCD_TYPE == BMP_RGB565)
    {
        c32 = (c & 0xf800) << 8 | (c & 0x07e0) << 5 | (c & 0x1f) << 3;      //RGB565 -> RGB888
    }
    return c32;
}
u16 _c32_to_c16(u32 c32)
{
    u16 c16;
    if (LCD_TYPE == BMP_BGR555)
    {
        //24-19=5, 16-6=10, 8+7=15
        c16 = ((c32 >> 19) & 0x1f) | ((c32 >> 6) & 0x03e0) | ((c32 << 7) & 0x7c00);
    }
    else if (LCD_TYPE == BMP_BGR565)
    {
        //
        c16 = ((c32 >> 19) & 0x1f) | ((c32 >> 5) & 0x07e0) | ((c32 << 8) & 0xf800);
    }
    /*else if (LCD_TYPE == BMP_RGB555)
    {
        //24-9=15, 16-6=10, 8+7=15
        c16 = ((c32 >> 9) & 0x7c00) | ((c32 >> 6) & 0x03e0) | ((c32 >> 3) & 0x1f);
    }*/
    else //if (LCD_TYPE == BMP_RGB565)
    {
        //24-8=16, 16-5=11, 8-3=5
        c16 = ((c32 >> 8) & 0xf800) | ((c32 >> 5) & 0x07e0) | ((c32 >> 3) & 0x1f);
    }
    return c16;
}
#pragma func 0

void XDraw(int mode)
{
    u8* dst = (u8*)di_buf.mem;
    int h = di_buf.height;
    if (mode == 0)
    {// 缓冲区左移
        do
        {
            memmove(dst, dst + 2, (di_buf.width - 1) << 1);
            *(dst + (di_buf.width - 1 << 1)) = _bg_color16;
            dst += di_buf.LineWidths;
        } while (--h);
    }
    else if (mode == 1)
    {// 缓冲区右移
        do
        {
            memmove(dst + 2, dst, (di_buf.width - 1) << 1);
            *dst = _bg_color16;
            dst += di_buf.LineWidths;
        } while (--h);
    }
    else if (mode == 2)
    {// 缓冲区上移
        long size = di_buf.LineWidths * (h - 1);
        memmove(dst, dst + di_buf.LineWidths, size);
        memset(dst + size, _bg_color16, di_buf.LineWidths);
    }
    else if (mode == 3)
    {// 缓冲区下移
        long size = di_buf.LineWidths * (h - 1);
        memmove(dst + di_buf.LineWidths, dst, size);
        memset(dst, _bg_color16, di_buf.LineWidths);
    }
}


HDC _get_draw_dst(int mode)
{
    HDC lcd_dst;
    if (mode & 0x40)
    {
        need_update_lcd = 1;
        lcd_dst = LCD_MEM;
    }
    else
    {
        lcd_dst = LCD_BUF;
    }
    return lcd_dst;
}

const static char draw_mode[] = {DRAW_COPY, DRAW_COPY, DRAW_NOT, DRAW_OR, DRAW_AND, DRAW_XOR, DRAW_SPRITE, DRAW_SPRITE};
void WriteBlock(int x, int y, int w, int h, int mode, addr data)
{
    HDC lcd_dst = _get_draw_dst(mode);
    HDC hdc = CreateDC(w, h);
#ifdef  CMODE
    if (CMODE == 8)
    {
        loadImg8bit(hdc, data, w, h, _pal256);
    }
    else
#endif
    {
        loadImg1bit(hdc, data, w, h, _fg_color16, _bg_color16);
    }
    SetKeyColor(hdc, 0xffffff);
    mode = draw_mode[mode & 7];
    /*if (mode != DRAW_AND)
    {
        if (mode == DRAW_OR)
        {
            SetKeyColor(hdc, BgColor);
            BitBlt(lcd_dst, x, y, w, h, hdc, 0, 0, DRAW_SPRITE);
        }
        else
        {
            BitBlt(lcd_dst, x, y, w, h, hdc, 0, 0, mode);
        }
    }*/
    BitBlt(lcd_dst, x, y, w, h, hdc, 0, 0, mode);
    CloseHandle(hdc);
}

void Point(int x0, int y0, int type)
{
    HDC lcd_dst = _get_draw_dst(type ^ 0x40);
    type &= 3;
    if (type == 2)
    {// xor
        SetDrawMode(lcd_dst, DRAW_XOR);
    }
    else
    {
        if (type == 0)
        {// use bg
            SetFgColor(lcd_dst, BgColor);
        }
        SetDrawMode(lcd_dst, DRAW_COPY);
    }
    DrawPixel(lcd_dst, x0, y0);
    SetFgColor(lcd_dst, FgColor);
}

int GetPoint(int x0, int y0)
{
    return GetPixel(LCD_MEM, x0, y0) == BgColor ? 0 : 1;
}

void Line(int x0, int y0, int x1, int y1, int type)
{
    HDC lcd_dst = _get_draw_dst(type ^ 0x40);
    type &= 3;
    if (type == 2)
    {// xor
        SetDrawMode(lcd_dst, DRAW_XOR);
    }
    else
    {
        if (type == 0)
        {// use bg
            SetFgColor(lcd_dst, BgColor);
        }
        SetDrawMode(lcd_dst, DRAW_COPY);
    }
    DrawLine(lcd_dst, x0, y0, x1, y1);
    SetFgColor(lcd_dst, FgColor);
}

void Block(int x0, int y0, int x1, int y1, int type)
{
    HDC lcd_dst = _get_draw_dst(type);
    type &= 3;
    if (type == 2)
    {// xor
        SetDrawMode(lcd_dst, DRAW_XOR);
    }
    else
    {
        if (type == 0)
        {// use bg
            SetFgColor(lcd_dst, BgColor);
        }
        SetDrawMode(lcd_dst, DRAW_COPY);
    }
    FillRect(lcd_dst, x0, y0, x1, y1);
    SetFgColor(lcd_dst, FgColor);
}

void Rectangle(int x0, int y0, int x1, int y1, int type)
{
    HDC lcd_dst = _get_draw_dst(type);
    type &= 3;
    if (type == 2)
    {// xor
        SetDrawMode(lcd_dst, DRAW_XOR);
    }
    else
    {
        if (type == 0)
        {// use bg
            SetFgColor(lcd_dst, BgColor);
        }
        SetDrawMode(lcd_dst, DRAW_COPY);
    }
    DrawRect(lcd_dst, x0, y0, x1, y1);
    SetFgColor(lcd_dst, FgColor);
}

void Box(int x0, int y0, int x1, int y1, int fill, int type)
{
    type ^= 0x40;
    if (fill == 0)
    {
        Rectangle(x0, y0, x1, y1, type);
    }
    else
    {
        Block(x0, y0, x1, y1, type);
    }
}

void Circle(int x, int y, int r, int fill, int type)
{
    HDC lcd_dst = _get_draw_dst(type ^ 0x40);
    type &= 3;
    if (type == 2)
    {// xor
        SetDrawMode(lcd_dst, DRAW_XOR);
    }
    else
    {
        if (type == 0)
        {// use bg
            SetFgColor(lcd_dst, BgColor);
        }
        SetDrawMode(lcd_dst, DRAW_COPY);
    }
    if (fill == 0)
    {
        DrawCircle(lcd_dst, x, y, r);
    }
    else
    {
        FillCircle(lcd_dst, x, y, r);
    }
    SetFgColor(lcd_dst, FgColor);
}

void Ellipse(int x, int y, int a, int b, int fill, int type)
{
    HDC lcd_dst = _get_draw_dst(type ^ 0x40);
    type &= 3;
    if (type == 2)
    {// xor
        SetDrawMode(lcd_dst, DRAW_XOR);
    }
    else
    {
        if (type == 0)
        {// use bg
            SetFgColor(lcd_dst, BgColor);
        }
        SetDrawMode(lcd_dst, DRAW_COPY);
    }
    if (fill == 0)
    {
        DrawEllipse(lcd_dst, x, y, a, b);
    }
    else
    {
        FillEllipse(lcd_dst, x, y, a, b);
    }
    SetFgColor(lcd_dst, FgColor);
}

static const u16 sin90[] =
{
    0,18,36,54,71,89,107,125,               //0~7
    143,160,178,195,213,230,248,265,        //8~15
    282,299,316,333,350,367,384,400,        //16~23
    416,433,449,465,481,496,512,527,        //24~31
    543,558,573,587,602,616,630,644,        //32~39
    658,672,685,698,711,724,737,749,        //40~47
    761,773,784,796,807,818,828,839,        //48~55
    849,859,868,878,887,896,904,912,        //56~63
    920,928,935,943,949,956,962,968,        //64~71
    974,979,984,989,994,998,1002,1005,      //72~79
    1008,1011,1014,1016,1018,1020,1022,1023,//80~87
    1023,1024,1024                          //88~90
};

short Sin(short deg)
{
    deg = (deg &0xffff) % 360;
    if (deg < 90)
    {
        deg = sin90[deg];
    }
    else if (deg < 180)
    {
        deg = sin90[180-deg];
    }
    else if (deg < 270)
    {
        deg = 0-sin90[deg - 180];
    }
    else
    {
        deg = 0-sin90[360-deg];
    }
    return deg;
}

short Cos(short deg)
{
    deg = (deg &0xffff) % 360;
    if (deg >= 270)
    {
        deg -= 270;
    }
    else
    {
        deg += 90;
    }
    if (deg < 90)
    {
        deg = sin90[deg];
    }
    else if (deg < 180)
    {
        deg = sin90[180-deg];
    }
    else if (deg < 270)
    {
        deg = 0-sin90[deg - 180];
    }
    else
    {
        deg = 0-sin90[360-deg];
    }
    return deg;
}

typedef struct
{
    int year;
    char month;
    char day;
    char hour;
    char minute;
    char second;
    char week;
} LAVA_TIME_T;

void _GetTime(void* p_time)
{
    LAVA_TIME_T* p = (LAVA_TIME_T*)p_time;
    TIME t;
    GetTime(&t);
    p->year = t.year;
    p->month = t.month;
    p->day = t.day;
    p->hour = t.hour;
    p->minute = t.minute;
    p->second = t.second;
    p->week = t.week;
    _RefreshLcd();
    
}
#define GetTime _GetTime
#define TIME _LAVA_TIME

void _TextOut(int x, int y, void* str, int mode)
{
    HDC lcd_dst = _get_draw_dst(mode);
    int font;
    font = 0;
    if (mode & 0x100)
    {
        font = FONT_BORDER;
        SetBorderColor(lcd_dst, FgColor);
        SetFgColor(lcd_dst, BgColor);
    }
    if (mode & 0x80)
    {
        SetFont(lcd_dst, FONT_LARGE|font);
    }
    else
    {
        SetFont(lcd_dst, FONT_SMALL|font);
    }
    TextOut(lcd_dst, x, y, str, -1, (mode & 0x08) ? DRAW_NOT : draw_mode[mode & 7]);
    SetFgColor(lcd_dst, FgColor);
}

void _color_init()
{
    FgColor = /*COLOR_BLACK*/~RGB(50,40,74);//~RGB(0,0,0);~RGB(50,40,74);
    BgColor = /*COLOR_WHITE*/~RGB(255,253,232);//~RGB(175,184,191);//~RGB(173,192,173);//~RGB(255,253,232);
    _fg_color16 = _c32_to_c16(FgColor);
    _bg_color16 = _c32_to_c16(BgColor);
    SetFgColor(LCD_MEM, FgColor);
    SetBgColor(LCD_MEM, BgColor);
    SetFgColor(LCD_BUF, FgColor);
    SetBgColor(LCD_BUF, BgColor);
    _calc_pal256();
}

void _SetFgColor(u8 color)
{
    FgColor = _c16_to_c32(_fg_color16 = ~_pal256[color]);
    SetFgColor(LCD_BUF, FgColor);
    SetFgColor(LCD_MEM, FgColor);
    //_fg_color16 = _c32_to_c16(FgColor);
}

void _SetBgColor(u8 color)
{
    BgColor = _c16_to_c32(_bg_color16 = ~_pal256[color]);
    SetBgColor(LCD_BUF, BgColor);
    SetBgColor(LCD_MEM, BgColor);
    //_bg_color16 = _c32_to_c16(BgColor);
}

#define TextOut         _TextOut
#define SetFgColor      _SetFgColor
#define SetBgColor      _SetBgColor

void SetScreenSize(int w, int h)
{
    int x0, y0, w0, h0;
    {
        //DCInfo di;
        //GetDCInfo(_HW_GBUF, &di);
        w0 = di_hw.width;
        h0 = di_hw.height;
    }
    if (w0 < 240 || h0 < 160)
    {
        DeviceCaps dev;
        GetDeviceCaps(&dev);
        w0 = dev.ScreenWidth;
        h0 = dev.ScreenHeight;
    }
    _lcd_w = w0 < w ? w0 : w;
    _lcd_h = h0 < h ? h0 : h;
    {
        x0 = (w0 - _lcd_w) / 2;
        y0 = (h0 - _lcd_h) / 2;
        SetArea(_HW_GBUF, x0, y0, x0 + _lcd_w - 1, y0 + _lcd_h - 1);
    }
}

static u8 _border_loaded = 0;
void LoadBorder()
{
    if (_lcd_w > GAME_DISP_W && _lcd_h > GAME_DISP_H)
    {
        char fn[128];
        int pic_w = _lcd_w != 320 && _lcd_h == 240 ? 320 : _lcd_w;
        sprintf(fn, "border%dx%d.bmp", pic_w, _lcd_h);
        LoadBmp(_HW_GBUF, 0,0,_lcd_w,_lcd_h, fn, 0, 0, 0);
        _border_loaded = 1;
    }
}

void AutoArea(int w, int h)
{
    int x0, y0;
    w = scale_w * (double)w;
    h = scale_h * (double)h;
    x0 = (_lcd_w - w) / 2;
    y0 = (_lcd_h - h) / 2;
    //printf("%d,%d,%d,%d\n", x0, y0, w, h);
    SetArea(_HW_GBUF, 0, 0, _lcd_w - 1, _lcd_h - 1);
    //
    if (_border_loaded/* && (w == GAME_DISP_W * (int)scale_w && h == GAME_DISP_H * (int)scale_h)*/)
    {
        LoadBorder();
    }
    else
    {
        ClearArea(_HW_GBUF);
    }
    UpdateArea(_HW_GBUF);
    SetArea(_HW_GBUF, x0, y0, x0 + w - 1, y0 + h - 1);
}

int SetScaleMode(int new_mode)
{
    int n;
    int w = GAME_DISP_W;
    int h = GAME_DISP_H;
    double old_w = scale_w;
    double old_h = scale_h;
    int sub = new_mode - scale_mode;
    for (n = 0; n < 4; n++)
    {
        scale_mode += sub;
        if (scale_mode < 0) scale_mode = 3;
        if (scale_mode > 3) scale_mode = 0;
        if (di_tmp.width == 240 && di_tmp.height == 160)
        {
            if (scale_w != 1.5)
            {
                scale_mode = 15;
                scale_w = 1.5;
                scale_h = 2;
                scale_bold = !scale_bold;
            }
            else
            {
                scale_mode = 0;
                scale_w = 1.0;
                scale_h = 1.0;
                
            }
            break;
        }
        switch (scale_mode)
        {
            case 0: //原始
                scale_mode = 0;
                scale_w = 1.0;
                scale_h = 1.0;
                break;
            case 1: //等比放大
                scale_mode = 1;
                scale_w = (double)_lcd_w / w;
                scale_h = (double)_lcd_h / h;
                if (scale_w > scale_h)
                {
                    scale_w = scale_h;
                }
                else
                {
                    scale_h = scale_w;
                }
                break;
            case 2: //整数放大(宽高至少有一个等比)
                scale_mode = 2;
                scale_w = (int)(_lcd_w / w);
                scale_h = (int)(_lcd_h / h);
                if (scale_w > scale_h)
                {
                    scale_h = (double)_lcd_h / h;
                }
                else
                {
                    scale_w = (double)_lcd_w / w;
                }
                break;
            case 3: //全屏
                scale_mode = 3;
                scale_w = (double)_lcd_w / w;
                scale_h = (double)_lcd_h / h;
                break;
        }
        if (old_w != scale_w || old_h != scale_h)
        {
            break;
        }
    }
    move_x = GAME_DISP_W * scale_w / 2;
    move_y = GAME_DISP_H * scale_h / 2;
    AutoArea(w, h);
    return 1;
}

extern void lava_main();
int main (int argc,char **argv)
{
    {
        gkey_init();
        _HW_GBUF = GetScreenDC();
        GetDCInfo(_HW_GBUF, &di_hw);
        LCD_TYPE = di_hw.BmpType;
        SetScreenSize(LCD_W_MAX, LCD_H_MAX);
        if (GAME_DISP_W == 0 || GAME_DISP_H == 0)
        {
            GAME_DISP_W = _lcd_w;
            GAME_DISP_H = _lcd_h;
            if (GAME_DISP_W >= 320 && GAME_DISP_H >= 240)
            {
                GAME_DISP_W >>= 1;
                GAME_DISP_H >>= 1;
            }
            else if (GAME_DISP_W >= 240 && GAME_DISP_H >= 160)
            {
                GAME_DISP_W = 240;
                GAME_DISP_H = 160;
            }
        }
        //
        LoadBorder();
        //
        SetFont(_HW_GBUF, FONT_SMALL);
        SetKeyColor(_HW_GBUF, COLOR_TRANS);
        SetBorderColor(_HW_GBUF, 0);
        //
        LCD_BUF = CreateDC(GAME_DISP_W, GAME_DISP_H);
        SetFont(LCD_BUF, FONT_SMALL);
        GetDCInfo(LCD_BUF, &di_buf);
        //
        LCD_MEM = CreateDC(GAME_DISP_W, GAME_DISP_H);
        SetFont(LCD_MEM, FONT_SMALL);
        GetDCInfo(LCD_MEM, &di_mem);
        //
        if (_lcd_w >= 240 && _lcd_w < 320 && _lcd_h >= 160 && _lcd_h <= 240 && GAME_DISP_W == 160 && GAME_DISP_H == 80)
        {
            LCD_TMP = CreateDC(240, 160);
        }
        else
        {
            LCD_TMP = CreateDC(GAME_DISP_W, GAME_DISP_H);;
        }
        SetFont(LCD_TMP, FONT_SMALL);
        GetDCInfo(LCD_TMP, &di_tmp);
        //
        if (GAME_DISP_W == 160 && GAME_DISP_H == 80)
        {
            scale_mode = 1;
        }
        else
        {
            scale_mode = _lcd_w / GAME_DISP_W * GAME_DISP_H == _lcd_h ? 1 : 0;
        }
        SetScaleMode(scale_mode);
        //
        _color_init();
        ClearScreen();
    /*#if _USE_GBA_WALLPAPER != 0
        SetScreenSize(256, 192);
        LoadBmp(_HW_GBUF, 0,0,256,192, "wall.bmp", 0, 0, 0);
        UpdateArea(_HW_GBUF);
        SetScreenSize(240, 160);
    #else
        RefreshBG(0);
        UpdateArea(_HW_GBUF);
        Delay(200);
    #endif*/
    }
    //
    lava_main();
    //
    ClearScreen();
    need_update_lcd = 0;
    __Refresh();
    return 0;
}
#define main        lava_main
#undef  WaitKey
#define WaitKey     usr_WaitKey
#undef  LCD_W
#undef  LCD_H
#define LCD_W       GAME_DISP_W
#define LCD_H       GAME_DISP_H

#define FILES_MAX   3
FILE_P _fp[FILES_MAX];

char lava_fopen(addr fpath, addr fmode)
{
    FILE_P fp;
    int fid;
    for (fid = 0; fid < FILES_MAX; fid++)
    {
        if (_fp[fid] == 0)
        {
            fp = fopen(fpath, fmode);
            if (fp)
            {
                _fp[fid] = fp;
                return fid + 1;
            }
        }
    }
    return 0;
}

void lava_fclose(u8 fid)
{
    FILE_P fp;
    if (--fid >= FILES_MAX || (fp = _fp[fid]) == 0) return;
    //
    fclose(_fp[fid]);
    _fp[fid] = 0;
}

long lava_fseek(u8 fid, long offset, int base)
{
    FILE_P fp;
    if (--fid >= FILES_MAX || (fp = _fp[fid]) == 0) return -1;
    //
    if (fseek(fp, offset, base) >= 0)   //debug: FileSeek的返回值是否是offset未验证
    {// 定位成功
        offset = ftell(fp);
    }
    else
    {// 定位失败
        offset = -1;
    }
    return offset;
}

void lava_rewind(u8 fid)
{
    FILE_P fp;
    if (--fid >= FILES_MAX || (fp = _fp[fid]) == 0) return;
    //
    fseek(fp, 0, SEEK_SET);
}

long lava_fread(void* src, short size, long n, u8 fid)
{
    FILE_P fp;
    size = 1;   //lava的size强制为1
    if (--fid >= FILES_MAX || (fp = _fp[fid]) == 0) return 0;   //fread失败返回0
    //
    n *= size;
    return fread(src, 1, n, fp);
}

long lava_fwrite(void* src, short size, long n, u8 fid)
{
    FILE_P fp;
    size = 1;   //lava的size强制为1
    if (--fid >= FILES_MAX || (fp = _fp[fid]) == 0) return 0;    //fwrite失败返回0
    return fwrite(src, 1, n, fp);
}

short lava_getc(u8 fid)
{
    char src[1];
    return lava_fread(src, 1, 1, fid) == 1 ? src[0] : -1;
}

short lava_putc(u8 ch, u8 fid)
{
    char src[1];
    src[0] = ch;
    return lava_fwrite(src, 1, 1, fid) == 1 ? src[0] : -1;
}


long lava_ftell(u8 fid)
{
    FILE_P fp;
    long n;
    if (--fid >= FILES_MAX || (fp = _fp[fid]) == 0) return -1;
    n = ftell(fp);
    return n;
}

#define fopen   lava_fopen
#define fseek   lava_fseek
#define ftell   lava_ftell
#define rewind  lava_rewind
#define fwrite  lava_fwrite
#define fread   lava_fread
#define feof    lava_feof
#define putc    lava_putc
#define getc    lava_getc
#define fclose  lava_fclose

#define DeleteFile(fname)

int _locate_y, _locate_x;
void Locate(int y, int x)
{
    _locate_y = y;
    _locate_x = x;
}

#else

#ifndef NULL
    #undef  LCD_W
    #undef  LCD_H
    #define USE_C_COMPILER
    #include "lava.h"
#else
  #if LCD_W == 0 || LCD_H == 0
    #undef  LCD_W
    #undef  LCD_H
    #define LCD_W       240
    #define LCD_H       160
  #endif
    #width  LCD_W
    #height LCD_H
  #ifdef CMODE
    #color CMODE
    #if CMODE == 8
    #bigram
    #endif
  #endif
#endif

#define L
#define FILE_P  char

#endif
#endif
