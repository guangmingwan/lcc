#ifndef NULL
    #define USE_C_COMPILER
    #include "Lava.h"
#else
    #define LCD_W       160 //160x80, 128x128, 160x128
    #define LCD_H       80
    #width  LCD_W
    #height LCD_H
#endif

#if LCD_W >= 160 && LCD_H > 80
// 160x128
#define Y0      (LCD_H - 80 >> 1)
#define Y1      (Y0 + 80)
#else
// 160*80, 128*128
#define Y0      0
#define Y1      (Y0 + LCD_H)
#endif

#define MENU_DELAY      40
#define DTIME           50*256/1000
#define MAP_WW          144         //虚拟屏宽度
#if LCD_W < 144
#define MAP_W           128
#define MAP_H           ((LCD_H - 16)&~7)  //屏幕的高度
#else
#define MAP_W           144         //屏幕的宽度
#define MAP_H           (LCD_H&~7)  //屏幕的高度
#endif

#ifdef USE_C_COMPILER   //TI89等
#define KEY_SHOOT       13  //'A'
#define KEY_SHOOT2      28  //'z'
#define KEY_PAUSE       29  //'p'
#define KEY_SAVE        30  //'s'
#define KEY_READ        31  //'r'
#else
#define KEY_SHOOT       13  //'A'
#define KEY_SHOOT2      28  //'SEL' F1
#define KEY_PAUSE       29  //'STA'
#define KEY_SAVE        14  //'Record'
#define KEY_READ        19  //'Load'
#endif
#define KEY_ESC         27  //跳出键
#define KEY_UP          20  //定义方向键
#define KEY_DOWN        21  //定义方向键
#define KEY_RIGHT       22  //定义方向键
#define KEY_LEFT        23  //定义方向键
#define BASE_TIME       180
#define PAUSE_TIME      180
#define SUPER_TIME      220
#define ENEMY_SHOOT     2   //敌人最大开枪数
#define ENEMY_MAX       3   //敌人最大数量
#define BOMB_MAX        4   //爆炸最大数量
#define SHOW_TIME       50
#define ITEM_TIME       160
#define SHOW_PASS_TIME  40
#define SHOW_DEAD_TIME  40

char MoveSpeed; //游戏者的移动速度
char arrowsleep;

char optionid;
char enemyshowx[ENEMY_MAX];
char enemyshowid;
char key; //定义其它键盘的操作
char level;


//时间的变量
struct Game
{
    char curRound;
    char maxRound;
    char mapMode;
    //
    char px;        //我方 x坐标
    char py;        //我方 y坐标
    char pState;    //我方当前状态, 表明小人的当前移动形式是上下左右的那种状态
    char pMove;     //自动移动，以适应8倍数的地图
    char pLife;
    char pGun;
    //
    char maxEnemy;  // 同屏敌人数
    char lastEnemy; // 剩余敌人数
    //
    char pauseTime;
    char superTime;
    char baseTime;
    char passDelay;
    char deadDelay;
};
struct Game game;


//宝物的变量
struct Item
{
    char x;
    char y;
    char time;
    char style;
    char state;
};
struct Item item;

struct Enemy  //Enemy的结构数据
{
    char x; //敌人的X坐标
    char y; //敌人的Y坐标
    char xspeed; //定义敌人的速度
    char yspeed;
    char state; //定义敌人的状态
    char arrow; //
    //
    char style; //定义敌人的样式
    char earrrnd; //敌人的活泼程度
    char life;
    char showtime;
    char sleep;
};

struct PlayerGun
{
    char x;
    char y;
    char xspeed;
    char yspeed;
    char state;
    char arrow;
};

struct EnemyGun
{
    char x;
    char y;
    char xspeed;
    char yspeed;
    char state;
    char arrow;
    char sleep;
};

struct Bomb
{
    char x;
    char y;
    char state;
    char id;
    char bs;
};

struct Bomb bomb[BOMB_MAX];
struct PlayerGun pg;
struct EnemyGun eg[ENEMY_SHOOT];
struct Enemy en[ENEMY_MAX]; //定义Enemy所需要的变量

char base_x, base_y;
char i; //程序需要的循环变量
char j;
char speed_level;
char delaylevel; // 0~7
char delaytime;
char eblock;
char Tx, Ty;
char sys_roundmax;
char ext_roundmax;
char select, sel_w = 2;
char dxy[6] = { 0, 0, -4, 4, 0, 0};// dx:0~3,  dy: 2~5
int text_x0, text_y0;

//程序的图形数据
//定义地图[y][x]
//char sence_reserve[2];
//char sence[MAP_H/8][MAP_WW/8];  //至少180字节
char bmp_cache[160*80/8];

char ms0;
#ifdef USE_C_COMPILER
char lava_ver = 3
#else
char lava_ver = 0;
#endif
char fp_play = 0;
char play_bgm;

/*int _SetGraphMode(int gmode)
{
    addr string_stack;
    char chk_color;
    if (lava_ver == 0)
    {
        Point(1, 0, 1);
        chk_color = GetPoint(1, 0);
        Point(1, 0, 0);
        lava_ver = 1;   //NC3000等Lava1.0机器
        if (chk_color == 15 || chk_color == 255) //1, 15, 255
        {
            lava_ver = 3;   //LVM Lava3.0扩展支持SndPlay混音
            string_stack = "a";
            if (string_stack == 0x100FE2)
            {
                lava_ver = 2;   //TC800 Lava2.0机器
            }
        }
        else if (chk_color == 0x40)
        {//文曲星黑白单色真机
        }
        else if (chk_color == 0)
        {//NC3000 LVM3.0, 有BUG吧, 居然是0
            lava_ver = 2;
        }
    }
    if (lava_ver >= 2)
    {
        return SetGraphMode(gmode);
    }
    return 1;
}*/

int CheckLVM()
{    
    char chk_color;
    addr string_stack;
    string_stack = "%f";
    {/*
        char chk_buf[2];
        sprintf(chk_buf, string_stack, 0);
        if (chk_buf[0] != 'f')
        {
            can_float = 1;
        }*/
    }
    if (lava_ver == 0)
    {
        Point(1, 0, 1);
        chk_color = GetPoint(1, 0);
        Point(1, 0, 0);
        lava_ver = 1;   //NC3000等Lava1.0机器
        if (chk_color & 1)  //1, 3, 15, 255(彩色模式下优先判断)
        {
            lava_ver = 3;   //LVM Lava3.0扩展支持SndPlay混音
            if (string_stack == 0x100FE2)
            {
                lava_ver = 2;   //TC800 Lava2.0机器
            }
        }
        else if (chk_color == 0x40)
        {//文曲星黑白单色真机
        }
        else if (chk_color == 0)
        {//NC3000 LVM3.0, 有BUG吧, 居然是0
            lava_ver = 2;
        }
    }
    return lava_ver;
}


#define bmp_menu_title  (bmp_cache)
#define bmp_menu_x0y0   (bmp_menu_title+90)
#define bmp_menu_x0y1   (bmp_menu_x0y0+20)
#define bmp_menu_x1y0   (bmp_menu_x0y1+12)
#define bmp_menu_x1y1   (bmp_menu_x1y0+13)
#define bmp_menu_top    (bmp_menu_x1y1+8)
#define bmp_menu_right  (bmp_menu_top+32*13/8)
//
#define bmp_loading     (bmp_menu_right+8*32/8)
#define bmp_item(n)     (bmp_loading+56*10/8 + ((n) << 3))
#define bmp_tile(n)     (bmp_item(6) + ((n) << 3))
#define bmp_enemy(t,d)  (bmp_tile(5) + ((t) << 5) + ((d) << 3))
#define bmp_player(d)   (bmp_enemy(3,0) + ((d) << 3))
#define bmp_gun(d)      (bmp_player(4) + ((d) << 3))
#define gif_bomb(i)     (bmp_gun(2) + ((i) << 3))
#define gif_show(i)     (gif_bomb(5) + ((i) << 3))
#define sence_one       gif_show(2) //617
//char sence_reserve[2];
//char sence[MAP_H/8][MAP_WW/8];  //至少180字节
#define sizeof_sence    (MAP_H/8 * MAP_WW/8)    //128*128:288
#define sence(y,x)      *(addr)(sence_one+180 + 2 + (y) * MAP_WW/8 + (x))  //617+180+2+288=1087

void load_bmp_main()
{
    memcpy(bmp_cache,
    // 菜单边缘
    //char bmp_menu_title[90] = 
    "\x80\x00\x00\x00\x00\x02\xBF\xFF\xFF\xFF\xFF\xFA\xAF\xFF\xFF\xFF"
    "\xFF\xEA\xBF\xE0\xEF\x7B\x77\xFA\xBF\xFB\xD7\x7B\x6F\xFA\xBF\xFB"
    "\xD7\x3B\x5F\xFA\xBF\xFB\xD7\x5B\x3F\xFA\xBF\xFB\xBB\x6B\x3F\xFA"
    "\xBF\xFB\x83\x73\x5F\xFA\xBF\xFB\xBB\x7B\x6F\xFA\xBF\xFB\x7D\x7B"
    "\x77\xFA\xAF\xFF\xFF\xFF\xFF\xEA\xBF\xFF\xFF\xFF\xFF\xFA\x80\x00"
    "\x00\x00\x00\x02\xFF\xFF\xFF\xFF\xFF\xFE"
    //char bmp_menu_x0y0[20] = 
    "\xFF\xC0\xFF\xC0\xF0\x00\xEF\xC0\xF9\xC0\xD7\xC0\xDF\xC0\xFE\x00"
    "\xDE\x00\xDE\x00"
    //char bmp_menu_x0y1[12] =
    "\xDF\x00\xDF\xE0\xD7\xE0\xD9\xE0\xEF\xE0\xF0\x00"
    //char bmp_menu_x1y0[13] =
    "\xFF\xFF\x8F\xF7\x9B\xEB\xFB\xFF\x7B\x7B\x7B\x7B\x7B"
    //char bmp_menu_x1y1[8] =
    "\x7B\x7B\x7F\xFB\xEB\x9B\xF7\x0F"
    // 菜单图片
    //char bmp_menu_top[32*13/8] =
    "\x30\x00\x00\x0C\x30\x00\x00\x0C\x30\x00\x00\x0C\x78\x00\x00\x0C\x58\x00\x7F\xFC\x58\x00\x7F\xFC\x78\x00\x60\x00\x78\x00\xF0\x00\xFC\x00\xF0\x00\x9C\x01\xF8\x00\xBC\x01\xB8\x00\xBC\x01\xB8\x00\xFC\x01\xF8\x00"
    //char bmp_menu_right[8*32/8] =
    "\xF0\x3F\xFF\xF0\x00\x00\x00\x00\x00\x00\xF0\x3F\xFF\xF0\x00\x00\x00\x00\x00\xF0\x3F\xFF\xF0\x00\x00\x00\x00\x00\xF0\x3F\xFF\xF0"
    //char bmp_loading[56*10/8] =
    "\xC0\x00\x0D\x80\x00\x00\x00\xC3\x8E\x7C"
    "\x3E\xF8\x00\x00\xC6\xDB\x6D\xB6\xD8\x00"
    "\x00\xC6\xDB\x6D\xB6\xD8\x00\x00\xC6\xC7"
    "\x6D\xB6\xD8\x00\x00\xC6\xDB\x6D\xB6\xD8"
    "\x00\x00\xC6\xDB\x6D\xB6\xF8\x00\x00\xC6"
    "\xDB\x6D\xB6\x18\xCC\xC0\xF3\x9F\x7D\xB6"
    "\xD8\xCC\xC0\x00\x00\x00\x00\x70\x00\x00"
    //char bmp_item[6][8]=
    "\x18\x28\x18\xFF\x5A\x24\x18\x7E"//base
    "\x3C\x7E\xBD\x99\xFF\x7E\x24\x18"//bomb
    "\x18\x2C\x3C\x3C\x3C\x3C\x00\x3C"//gun
    "\x66\x7E\x7E\x5A\x66\x7E\x3C\x18"//super
    "\x00\x18\xE4\x3E\x41\xAB\x7E\x00"//tank
    "\x18\x3C\x42\x91\x9D\x81\x42\x3C"//time
    //char bmp_tile[5][8]=
    "\x00\x00\x00\x00\x00\x00\x00\x00"//空白
    "\x7E\x83\xBB\xA3\xA3\x87\xFF\x7E"//土块(变空白)
    "\x7F\x7F\x7F\x00\xF7\xF7\xF7\x00"//砖头(变空白)
    "\x7E\x83\x9F\x9F\x9F\xFF\xFF\x7E"//石头(变土块)
    "\x3C\x7E\xCB\x95\xEF\xD5\x7E\x00"//钢板
    //敌方坦克[type][dir][]
    //char bmp_enemy[3][4][8]=
    //enemy type a
    "\x18\x18\xFF\x42\xDB\x5A\xC3\x7E"
    "\x7E\xC3\x5A\xDB\x42\xFF\x18\x18"
    "\x2A\x3F\x21\xED\xED\x21\x3F\x2A"
    "\x54\xFC\x84\xB7\xB7\x84\xFC\x54"
    //enemy type b
    "\x18\x18\x18\xFF\x66\x66\xE7\xBD"
    "\xBD\xE7\x66\x66\xFF\x18\x18\x18"
    "\x13\x1E\x1F\xF1\xF1\x1F\x1E\x13"
    "\xC8\x78\xF8\x8F\x8F\xF8\x78\xC8"
    //enemy type c
    "\x18\x5A\x5A\xA5\xE7\xA5\xDB\x7E"
    "\x7E\xDB\xA5\xE7\xA5\x5A\x5A\x18"
    "\x1E\x6B\x1D\xE3\xE3\x1D\x6B\x1E"
    "\x78\xD6\xB8\xC7\xC7\xB8\xD6\x78"
    //我方坦克[dir][]
    //char bmp_player[4][8]=
    "\x24\x24\xA5\x7E\xC3\x5A\xC3\xBD"
    "\xBD\xC3\x5A\xC3\x7E\xA5\x24\x24"
    "\x2B\x1E\xF1\x15\x15\xF1\x1E\x2B"
    "\xD4\x78\x8F\xA8\xA8\x8F\x78\xD4"
    //子弹[dir/2][]
    //char bmp_gun[2][8]=
    "\x10\x08\x10\x08\x10\x08\x10\x08"
    "\x00\x00\x00\x55\xAA\x00\x00\x00"
    //char gif_bomb[5][8]=
    "\x00\x00\x28\x10\x28\x14\x00\x00"
    "\x00\x40\x1A\x24\x2C\x18\x42\x00"
    "\x01\x5A\x34\x66\x6A\x72\x34\x82"
    "\xB9\x64\xEA\xDE\xE4\x6C\xB2\x11"
    "\x81\x5A\x3C\x6E\x7E\x3C\x5A\x81"
    //char gif_show[2][8]=
    "\x10\x18\x3C\x6F\xFE\x3C\x18\x08"
    "\x81\x5A\x3C\x6E\x7E\x3C\x5A\x81"
    , 90 + 20 + 12 + 13 + 8 + 32*13/8 + 8*32/8
    + 56*10/8 + 6*8 + 5*8 + 3*4*8 + 4*8 + 2*8 + 5*8 + 2*8);
}

#define MAP_W0      (18/2)
#define MAP_H0      (10)
#define MAP_SIZE0   (MAP_H0 * MAP_W0)   //617+90
#define MAP_MAX     18  //内置18关
// 1~18关场景(半字节压缩)
addr load_map(int round)
{
    switch (round)
    {
    case  0: memcpy(sence_one, "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x02\x20\x22\x00\x22\x02\x20\x20\x02\x02\x20\x22\x22\x22\x02\x20\x20\x02\x02\x20\x22\x00\x22\x02\x20\x20\x00\x02\x20\x22\x00\x22\x02\x20\x00\x33\x00\x00\x00\x00\x00\x00\x00\x33\x33\x30\x00\x44\x44\x44\x00\x03\x33\x44\x40\x22\x00\x00\x00\x22\x04\x44\x00\x00\x22\x03\x33\x00\x22\x00\x00\x00\x00\x33\x03\xa3\x00\x33\x00\x00", MAP_SIZE0); break;
    case  1: memcpy(sence_one, "\x00\x00\x44\x00\x02\x20\x00\x00\x00\x02\x20\x44\x00\x02\x20\x22\x03\x30\x02\x20\x22\x00\x02\x20\x22\x03\x30\x02\x20\x22\x00\x00\x00\x22\x03\x30\x00\x00\x22\x00\x44\x44\x22\x03\x30\x33\x30\x00\x00\x02\x22\x00\x00\x00\x33\x30\x00\x44\x42\x22\x00\x33\x33\x44\x40\x00\x00\x00\x00\x00\x33\x33\x00\x00\x33\x03\x33\x03\x30\x00\x00\x00\x00\x33\x03\xa3\x03\x30\x00\x00", MAP_SIZE0); break;
    case  2: memcpy(sence_one, "\x00\x22\x03\x30\x00\x00\x04\x40\x00\x00\x22\x03\x30\x22\x22\x24\x40\x00\x00\x00\x03\x30\x22\x22\x24\x40\x00\x00\x33\x00\x00\x00\x00\x00\x00\x33\x00\x33\x02\x22\x22\x22\x22\x20\x33\x44\x33\x00\x00\x00\x00\x22\x20\x33\x44\x33\x00\x44\x44\x40\x22\x20\x33\x00\x33\x00\x00\x00\x00\x22\x20\x00\x00\x00\x22\x03\x33\x00\x00\x44\x00\x00\x00\x22\x03\xa3\x00\x00\x44\x00", MAP_SIZE0); break;
    case  3: memcpy(sence_one, "\x00\x02\x22\x00\x22\x20\x00\x00\x00\x00\x02\x22\x00\x22\x20\x44\x00\x00\x00\x02\x22\x00\x22\x20\x44\x01\x00\x33\x00\x00\x00\x22\x20\x44\x01\x00\x33\x00\x22\x22\x22\x20\x00\x01\x00\x00\x00\x22\x24\x42\x20\x00\x00\x00\x33\x33\x30\x00\x00\x00\x33\x33\x34\x44\x44\x40\x00\x00\x00\x33\x33\x34\x00\x00\x00\x03\x33\x00\x00\x00\x00\x00\x00\x00\x03\xa3\x00\x00\x00\x00", MAP_SIZE0); break;
    case  4: memcpy(sence_one, "\x00\x03\x30\x00\x00\x00\x33\x00\x00\x00\x03\x30\x00\x00\x00\x33\x00\x00\x11\x10\x02\x22\x22\x22\x00\x01\x11\x11\x10\x02\x22\x22\x22\x00\x01\x11\x11\x10\x03\x33\x33\x33\x00\x01\x11\x11\x10\x03\x33\x33\x33\x00\x01\x11\x11\x12\x20\x03\x33\x00\x22\x01\x11\x44\x42\x20\x00\x00\x00\x22\x04\x44\x00\x02\x20\x03\x33\x00\x22\x00\x00\x00\x02\x20\x03\xa3\x00\x22\x00\x00", MAP_SIZE0); break;
    case  5: memcpy(sence_one, "\x00\x02\x40\x00\x00\x44\x40\x00\x00\x00\x42\x40\x00\x00\x00\x00\x22\x00\x00\x42\x40\x44\x44\x04\x24\x22\x00\x22\x40\x00\x22\x22\x04\x24\x22\x00\x22\x40\x00\x44\x44\x04\x24\x22\x44\x00\x00\x22\x22\x22\x24\x00\x00\x00\x44\x44\x24\x44\x42\x24\x44\x44\x00\x22\x00\x20\x00\x00\x00\x00\x00\x00\x22\x00\x40\x03\x33\x00\x04\x04\x44\x22\x00\x40\x03\xa3\x00\x04\x00\x00", MAP_SIZE0); break;
    case  6: memcpy(sence_one, "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x03\x00\x00\x00\x30\x20\x00\x03\x32\x03\x00\x00\x00\x30\x23\x30\x02\x22\x00\x02\x22\x20\x00\x22\x20\x00\x00\x00\x03\x33\x30\x00\x00\x00\x33\x00\x00\x42\x22\x24\x00\x00\x33\x33\x30\x00\x00\x44\x00\x00\x03\x33\x00\x33\x02\x00\x00\x00\x20\x33\x00\x00\x33\x02\x03\x33\x00\x20\x33\x00\x00\x33\x02\x03\xa3\x00\x20\x33\x00", MAP_SIZE0); break;
    case  7: memcpy(sence_one, "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x30\x00\x30\x00\x30\x00\x30\x00\x03\x43\x03\x43\x03\x43\x03\x43\x00\x00\x30\x00\x30\x00\x30\x00\x30\x00\x30\x00\x30\x00\x30\x00\x30\x00\x33\x44\x03\x43\x03\x43\x03\x43\x00\x44\x00\x00\x30\x00\x30\x00\x30\x00\x00\x03\x30\x00\x00\x00\x00\x00\x33\x00\x03\x30\x22\x03\x33\x02\x20\x33\x00\x00\x00\x22\x03\xa3\x02\x20\x00\x00", MAP_SIZE0); break;
    case  8: memcpy(sence_one, "\x00\x02\x00\x00\x00\x00\x00\x20\x00\x00\x02\x00\x01\x11\x10\x00\x20\x00\x20\x02\x00\x11\x44\x11\x00\x20\x02\x22\x00\x01\x10\x11\x01\x10\x00\x22\x22\x20\x01\x10\x11\x01\x10\x02\x22\x22\x20\x01\x11\x11\x11\x10\x02\x22\x22\x00\x00\x33\x00\x33\x00\x00\x22\x20\x44\x03\x30\x00\x03\x30\x44\x02\x00\x00\x00\x03\x33\x00\x00\x00\x00\x00\x00\x00\x03\xa3\x00\x00\x00\x00", MAP_SIZE0); break;
    case  9: memcpy(sence_one, "\x00\x00\x33\x00\x00\x00\x33\x00\x00\x22\x20\x33\x00\x00\x00\x33\x02\x22\x22\x20\x33\x02\x22\x20\x33\x02\x22\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x33\x04\x04\x44\x40\x40\x33\x30\x00\x03\x04\x00\x00\x00\x40\x30\x00\x33\x03\x04\x40\x00\x04\x40\x30\x33\x00\x03\x00\x00\x00\x00\x00\x30\x00\x03\x33\x00\x03\x33\x00\x00\x33\x30\x00\x00\x00\x03\xa3\x00\x00\x00\x00", MAP_SIZE0); break;
    case 10: memcpy(sence_one, "\x00\x00\x03\x00\x00\x03\x00\x00\x00\x00\x00\x03\x00\x00\x03\x00\x00\x00\x00\x00\x03\x00\x00\x03\x00\x00\x33\x30\x30\x01\x40\x00\x40\x00\x00\x33\x33\x30\x20\x00\x00\x00\x20\x20\x00\x33\x30\x22\x24\x44\x22\x20\x22\x00\x00\x00\x02\x23\x33\x22\x00\x22\x00\x02\x30\x00\x00\x00\x00\x03\x03\x00\x02\x30\x03\x03\x33\x03\x03\x03\x00\x02\x30\x03\x03\xa3\x03\x03\x03\x00", MAP_SIZE0); break;
    case 11: memcpy(sence_one, "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x03\x00\x02\x22\x20\x00\x30\x00\x00\x03\x00\x02\x22\x20\x00\x30\x00\x20\x03\x00\x00\x00\x00\x00\x30\x02\x22\x00\x02\x24\x44\x42\x20\x00\x22\x00\x03\x30\x00\x00\x00\x03\x30\x00\x41\x13\x31\x11\x11\x11\x13\x31\x14\x00\x00\x00\x00\x00\x00\x00\x00\x00\x10\x00\x11\x03\x33\x00\x11\x00\x01\x10\x00\x11\x03\xa3\x00\x11\x00\x01", MAP_SIZE0); break;
    case 12: memcpy(sence_one, "\x00\x11\x00\x00\x00\x00\x00\x00\x00\x00\x11\x00\x00\x00\x00\x33\x30\x02\x00\x00\x00\x03\x33\x33\x00\x03\x02\x44\x11\x10\x00\x00\x03\x33\x33\x02\x00\x11\x10\x04\x40\x30\x00\x00\x30\x00\x11\x11\x10\x03\x03\x03\x03\x03\x00\x00\x01\x10\x00\x33\x33\x33\x30\x03\x33\x33\x30\x00\x00\x00\x00\x00\x00\x00\x00\x03\x33\x00\x00\x44\x44\x00\x00\x00\x03\xa3\x00\x00\x00\x00", MAP_SIZE0); break;
    case 13: memcpy(sence_one, "\x02\x00\x22\x00\x00\x02\x20\x02\x00\x00\x00\x22\x02\x22\x02\x20\x00\x00\x00\x00\x22\x00\x00\x02\x20\x00\x00\x22\x02\x20\x02\x22\x00\x22\x00\x22\x22\x02\x20\x02\x22\x00\x22\x00\x22\x22\x02\x20\x00\x40\x00\x22\x00\x22\x22\x33\x30\x00\x00\x00\x33\x30\x22\x22\x20\x00\x00\x00\x00\x00\x02\x22\x00\x00\x03\x03\x33\x03\x00\x00\x00\x00\x00\x03\x03\xa3\x03\x00\x00\x00", MAP_SIZE0); break;
    case 14: memcpy(sence_one, "\x00\x02\x00\x00\x00\x00\x00\x02\x00\x00\x02\x00\x00\x00\x00\x22\x02\x00\x11\x00\x00\x22\x22\x20\x22\x00\x00\x11\x00\x00\x22\x22\x20\x22\x03\x33\x11\x02\x20\x00\x00\x00\x22\x00\x00\x00\x02\x20\x04\x43\x30\x00\x00\x00\x00\x02\x20\x04\x43\x30\x00\x22\x22\x00\x00\x00\x00\x00\x00\x00\x22\x22\x00\x11\x00\x03\x33\x00\x00\x00\x00\x00\x11\x00\x03\xa3\x00\x00\x00\x00", MAP_SIZE0); break;
    case 15: memcpy(sence_one, "\x00\x00\x03\x00\x00\x00\x01\x10\x00\x00\x00\x03\x00\x04\x00\x01\x10\x00\x33\x33\x03\x30\x04\x00\x01\x10\x00\x00\x33\x03\x30\x04\x00\x00\x00\x11\x00\x33\x00\x00\x04\x03\x34\x00\x00\x00\x33\x00\x44\x44\x01\x14\x00\x00\x00\x00\x00\x00\x00\x00\x04\x04\x44\x11\x10\x30\x00\x00\x00\x00\x00\x00\x11\x10\x30\x03\x33\x00\x32\x20\x00\x00\x00\x30\x03\xa3\x00\x32\x20\x00", MAP_SIZE0); break;
    case 16: memcpy(sence_one, "\x04\x30\x02\x20\x00\x22\x00\x43\x00\x04\x30\x02\x20\x00\x22\x00\x43\x00\x00\x30\x02\x20\x00\x22\x00\x03\x00\x00\x30\x00\x00\x20\x00\x00\x03\x00\x00\x00\x00\x00\x20\x00\x00\x00\x00\x22\x22\x20\x04\x44\x00\x02\x22\x22\x22\x22\x23\x30\x00\x03\x32\x22\x22\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x02\x20\x03\x33\x00\x02\x20\x00\x00\x02\x20\x03\xa3\x00\x02\x20\x00", MAP_SIZE0); break;
    case 17: memcpy(sence_one, "\x00\x03\x30\x00\x00\x00\x03\x30\x00\x00\x03\x30\x30\x00\x30\x03\x30\x00\x02\x00\x00\x30\x00\x30\x00\x00\x20\x22\x00\x00\x33\x33\x30\x00\x00\x22\x22\x00\x30\x03\x33\x00\x03\x00\x22\x00\x03\x30\x00\x30\x00\x03\x33\x00\x33\x33\x30\x00\x40\x00\x03\x33\x33\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x01\x00\x03\x33\x00\x00\x10\x00\x00\x01\x10\x03\xa3\x00\x01\x10\x00", MAP_SIZE0); break;
    }
    return sence_one;
}

addr load_bmp_wawa()
{// WAWA图片 32 * 32: 128bytes
    memcpy(bmp_cache,
    "\x00\x01\xE0\x00\x08\xE2\x10\x00\x49\x14\x08\x00\x22\x6B\x04\x00"
    "\x12\x6B\x04\x00\xC2\x08\x04\x00\x21\x18\x04\x00\x02\xE4\x08\x00"
    "\x04\x02\x10\x00\x09\xF1\xE8\x00\x0F\xFC\x04\x00\x0C\x07\x22\x00"
    "\x10\x01\xF1\x00\x10\x00\x11\x00\x10\x00\x20\x80\x10\x00\x00\x80"
    "\x10\x00\x00\x40\x10\x00\x00\x40\x10\x00\x00\x20\x10\x00\x00\x20"
    "\x08\x00\x03\x10\x08\x00\x04\x90\x04\x00\x04\x10\x02\x00\x06\xF0"
    "\x01\x00\x1E\x60\x03\xFF\xFC\x20\x3B\xFF\xEF\xF0\xFF\xDF\xFF\xFC"
    "\x1F\x3F\xFF\xE2\xE0\xDF\xFC\x1C\x1F\x20\x03\xE0\x00\x3F\xFC\x00"
    , 32 * 32 / 8);
    return bmp_cache;
}

addr load_bmp_bomman()
{// 图片 160*80
    memcpy(bmp_cache,
    "\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7E"
    "\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7E"
    "\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7F\x7E"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF6"
    "\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF6"
    "\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF6"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x7E\x30\x00\x00\x00\x00\x00\x00\xFC\x00\x00\x00\x00\xFD\x02\x00\xFC\x00\xFD\x7E"
    "\x7E\x78\x00\x00\x00\x00\x00\x01\x06\x00\x00\x00\x01\x06\xB4\x01\x06\x01\x07\x7E"
    "\x7E\x30\x00\x00\x00\x00\x00\x01\x3E\x00\x00\x00\x01\x76\xFC\x01\x76\x01\x77\x7E"
    "\x00\xFC\x00\x00\x00\x00\x00\x01\x3E\x00\x00\x00\x01\x47\xFE\x01\x46\x01\x46\x00"
    "\xF7\x32\x00\x00\x00\x00\x00\x01\x3E\x00\x00\x00\x01\x47\x32\x01\x46\x01\x47\xF6"
    "\xF6\x48\x00\x00\x00\x00\x00\x01\xFE\x00\x00\x00\x01\x0F\xFE\x01\x0E\x01\x0F\xF6"
    "\xF6\x48\x00\x00\x00\x00\x00\x01\xFE\x00\x00\x00\x01\xFF\x7A\x01\xFE\x01\xFF\xF6"
    "\x00\x48\x00\x00\x00\x00\x00\x00\xFC\x00\x00\x00\x00\xFC\x84\x00\xFC\x00\xFC\x00"
    "\x7E\x00\xFC\x78\x78\x78\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\x78\xFC\xFC\x00\xFD\x7E"
    "\x7E\x01\x06\xFC\xFC\xFD\x07\x07\x07\x07\x07\x07\x07\x06\xFD\x07\x06\x01\x07\x7E"
    "\x7E\x01\x77\xC7\xC7\xC7\x77\x77\x3F\x77\x77\x77\x77\x77\xC7\x77\x76\x01\x77\x7E"
    "\x00\x01\x47\xAF\xAF\xAF\x47\x47\x3F\x47\x47\x47\x47\x47\xAF\x47\x46\x01\x46\x00"
    "\xF6\x01\x47\xD7\xD7\xD7\x47\x47\x3F\x47\x47\x47\x47\x47\xD7\x47\x46\x01\x47\xF6"
    "\xF6\x01\x0F\xFF\xFF\xFF\x0F\x0F\xFF\x0F\x0F\x0F\x0F\x0F\xFF\x0F\x0E\x01\x0F\xF6"
    "\xF6\x01\xFE\xFC\xFC\xFD\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFE\xFD\xFF\xFE\x01\xFF\xF6"
    "\x00\x00\xFC\x00\x00\x00\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\x00\xFC\xFC\x00\xFC\x00"
    "\x7E\xFC\x00\x00\x00\x00\xFC\xFC\xFC\xFC\xFC\x00\x00\x00\x78\x00\xFC\x00\xFD\x7E"
    "\x7F\x06\x00\x00\x00\x01\x07\x07\x07\x07\x06\x00\x00\x00\xFC\x01\x06\x01\x07\x7E"
    "\x7F\x76\x00\x00\x00\x01\x3F\x3F\x3F\x3F\x3E\x00\x00\x01\xC6\x01\x76\x01\x77\x7E"
    "\x01\x46\x00\x00\x00\x01\x3F\x3F\x3F\x3F\x3E\x00\x00\x01\xAE\x01\x46\x01\x46\x00"
    "\xF7\x46\x00\x00\x00\x01\x3F\x3F\x3F\x3F\x3E\x00\x00\x01\xD6\x01\x46\x01\x47\xF6"
    "\xF7\x0E\x00\x00\x00\x01\xFF\xFF\xFF\xFF\xFE\x00\x00\x01\xFE\x01\x0E\x01\x0F\xF6"
    "\xF7\xFE\x00\x00\x00\x01\xFF\xFF\xFF\xFF\xFE\x00\x00\x00\xFC\x01\xFE\x01\xFF\xF6"
    "\x00\xFC\x00\x00\x00\x00\xFC\xFC\xFC\xFC\xFC\x00\x00\x00\x00\x00\xFC\x00\xFC\x00"
    "\x7E\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\x78\x00\xFC\x00\xFD\x7E"
    "\x7F\x07\x07\x07\x07\x07\x07\x07\x07\x07\x07\x07\x07\x06\xFC\x01\x06\x01\x07\x7E"
    "\x7F\x77\x77\x77\x77\x77\x77\x77\x77\x77\x77\x77\x77\x77\xC6\x01\x76\x01\x77\x7E"
    "\x01\x47\x47\x47\x47\x47\x47\x47\x47\x47\x47\x47\x47\x47\xAE\x01\x46\x01\x46\x00"
    "\xF7\x47\x47\x47\x47\x47\x47\x47\x47\x47\x47\x47\x47\x47\xD6\x01\x46\x01\x47\xF6"
    "\xF7\x0F\x0F\x0F\x0F\x0F\x0F\x0F\x0F\x0F\x0F\x0F\x0F\x0F\xFE\x01\x0E\x01\x0F\xF6"
    "\xF7\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFE\xFC\x01\xFF\x03\xFF\xF6"
    "\x00\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\xFC\x00\x00\xFC\xB4\xFC\x00"
    "\x7E\xFC\xFC\xFC\x00\x00\x00\x00\xFC\x00\x00\x20\x40\xFC\x78\x00\xFC\xFC\xFD\x7E"
    "\x7F\x07\x07\x06\x00\x00\x00\x01\x06\x00\x00\x16\x81\x06\xFC\x01\x07\xFF\x07\x7E"
    "\x7F\x77\x77\x76\x01\x02\x00\x01\x76\x00\x00\x1F\x81\x77\xC6\x01\x77\x33\x77\x7E"
    "\x01\x47\x47\x46\x00\xB4\x00\x01\x46\x00\x00\x3F\xC1\x47\xAE\x01\x47\xFF\x46\x00"
    "\xF7\x47\x47\x46\x00\xFC\x00\x01\x46\x00\x00\x26\x41\x47\xD6\x01\x47\x7B\x47\xF6"
    "\xF7\x0F\x0F\x0E\x01\xFE\x00\x01\x0E\x00\x00\x3F\xC1\x0F\xFE\x01\x0E\x85\x0F\xF6"
    "\xF7\xFF\xFF\xFE\x01\x32\x00\x01\xFE\x00\x00\x2F\x41\xFE\xFC\x01\xFE\x01\xFF\xF6"
    "\x00\xFC\xFC\xFC\x01\xFE\x00\x00\xFC\x00\x00\x10\x80\xFC\x00\x00\xFC\x00\xFC\x00"
    "\x7E\x00\xFC\x00\xFD\x7A\x78\xFC\x00\x78\x78\x00\xFC\xFC\x78\x00\xFC\x00\xFD\x7E"
    "\x7E\x01\x06\x01\x06\x84\xFD\x06\x00\xFC\xFC\x01\x07\x06\xFC\x01\x06\x01\x07\x7E"
    "\x7E\x01\x76\x01\x76\x01\xC7\x76\x01\xC7\xC6\x01\x77\x77\xC6\x01\x76\x01\x77\x7E"
    "\x00\x01\x46\x01\x46\x01\xAF\x46\x01\xAF\xAE\x01\x47\x47\xAE\x01\x46\x01\x46\x00"
    "\xF6\x01\x46\x01\x46\x01\xD7\x46\x01\xD7\xD6\x01\x47\x47\xD6\x01\x46\x01\x47\xF6"
    "\xF6\x01\x0E\x01\x0E\x01\xFF\x0E\x01\xFF\xFE\x01\x0F\x0F\xFE\x01\x0E\x01\x0F\xF6"
    "\xF6\x79\xFE\x01\xFE\x00\xFD\xFE\x00\xFC\xFC\x01\xFF\xFE\xFC\x01\xFE\x01\xFF\xF6"
    "\x00\xFC\xFC\x00\xFC\x00\x00\xFC\x00\x00\x00\x00\xFC\xFC\x00\x00\xFC\x00\xFC\x00"
    "\x7F\xB6\xFC\x00\xFC\x00\x78\xFC\x00\x78\x78\x00\xFC\xFC\x78\xFC\xFC\x00\xFD\x7E"
    "\x7F\xB7\x06\x01\x06\x00\xFD\x06\x00\xFC\xFC\x01\x07\x06\xFD\x07\x06\x01\x07\x7E"
    "\x7F\xFF\x76\x01\x76\x01\xC7\x76\x01\xC7\xC6\x01\x77\x77\xC7\x77\x76\x01\x77\x7E"
    "\x00\x01\x46\x01\x46\x01\xAF\x46\x01\xAF\xAE\x01\x47\x47\xAF\x47\x46\x01\x46\x00"
    "\xF6\xC5\x46\x01\x46\x01\xD7\x46\x01\xD7\xD6\x01\x47\x47\xD7\x47\x46\x01\x47\xF6"
    "\xF6\x6D\x0E\x01\x0E\x01\xFF\x0E\x01\xFF\xFE\x01\x0F\x0F\xFF\x0F\x0E\x01\x0F\xF6"
    "\xF6\x01\xFE\x01\xFE\x00\xFD\xFE\x00\xFC\xFC\x01\xFF\xFE\xFD\xFF\xFE\x01\xFF\xF6"
    "\x00\x00\xFC\x00\xFC\x00\x00\xFC\x00\x00\x00\x00\xFC\xFC\x00\xFC\xFC\x00\xFC\x00"
    "\x7E\x00\xFC\x00\x00\x00\x78\xFC\x00\x78\x78\x00\x00\x00\x00\xFC\xFC\x00\xFD\x7E"
    "\x7E\x01\x06\x00\x00\x00\xFD\x06\x00\xFC\xFC\x00\x00\x00\x01\x07\x06\x01\x07\x7E"
    "\x7E\x01\x76\x00\x00\x01\xC7\x76\x01\xC7\xC6\x00\x00\x00\x01\x77\x76\x01\x77\x7E"
    "\x00\x01\x46\x00\x00\x01\xAF\x46\x01\xAF\xAE\x00\x00\x00\x01\x47\x46\x01\x46\x00"
    "\xF6\x01\x46\x00\x00\x01\xD7\x46\x01\xD7\xD6\x00\x00\x00\x01\x47\x46\x01\x47\xF6"
    "\xF6\x01\x0E\x00\x00\x01\xFF\x0E\x01\xFF\xFE\x00\x00\x00\x01\x0F\x0E\x01\x0F\xF6"
    "\xF6\x01\xFE\x00\x00\x00\xFD\xFE\x00\xFC\xFC\x00\x00\x00\x01\xFF\xFE\x01\xFF\xF6"
    "\x00\x00\xFC\x00\x00\x00\x00\xFC\x00\x00\x00\x00\x00\x00\x00\xFC\xFC\x00\xFC\x00"
    "\x7E\x00\xFC\xFC\xFC\xFC\xFC\xFC\x00\x78\x78\xFC\xFC\xFC\xFC\xFC\xFC\x00\xFD\x7E"
    "\x7E\x01\x07\x07\x07\x07\x07\x06\x00\xFC\xFD\x07\x07\x07\x07\x07\x06\x01\x07\x7E"
    "\x7E\x01\x77\x77\x77\x77\x77\x76\x01\xC7\xC7\x77\x77\x77\x77\x77\x76\x01\x77\x7E"
    "\x00\x01\x47\x47\x47\x47\x47\x46\x01\xAF\xAF\x47\x47\x47\x47\x47\x46\x01\x46\x00"
    "\xF6\x01\x47\x47\x47\x47\x47\x46\x01\xD7\xD7\x47\x47\x47\x47\x47\x46\x01\x47\xF6"
    "\xF6\x01\x0F\x0F\x0F\x0F\x0F\x0E\x01\xFF\xFF\x0F\x0F\x0F\x0F\x0F\x0E\x01\x0F\xF6"
    "\xF6\x01\xFF\xFF\xFF\xFF\xFF\xFE\x00\xFC\xFD\xFF\xFF\xFF\xFF\xFF\xFE\x01\xFF\xF6"
    "\x00\x00\xFC\xFC\xFC\xFC\xFC\xFC\x00\x00\x00\xFC\xFC\xFC\xFC\xFC\xFC\x00\xFC\x00"
    , sizeof(bmp_cache));
    return bmp_cache;
}

void load_bmp_splash()
{// 图片 160*80
    memcpy(bmp_cache,
    "\x00\x00\x00\x08\x00\x00\x00\x00\x00\x3E\x07\x87\x80\x00\x00\x18\x00\x00\x00\x00"
    "\x00\x00\x00\x03\x38\x00\x00\x00\x01\xC1\xDC\x68\x40\x00\x1F\xE7\xC3\xC0\x00\x00"
    "\x40\x00\x00\x00\x06\x00\x00\x00\x02\x00\x00\x00\x20\x00\x60\x00\x3C\x30\x00\x00"
    "\x80\x01\x00\x00\x01\x00\x00\x00\x04\x00\x00\x00\x20\x00\x80\x00\x00\x10\x00\x00"
    "\x80\x01\x00\x04\x01\x00\x00\x00\x04\x00\x00\x40\x40\x00\x80\x00\x00\x08\x00\x00"
    "\x80\x03\x00\x04\x06\x00\x00\x00\x02\x01\x00\x41\x80\x00\x60\x00\x40\x08\x00\x00"
    "\x60\x06\x00\x0F\x38\x00\x00\x00\x01\xC3\xC0\xC4\x00\x00\x1F\xC0\xC0\x10\x00\x00"
    "\x1E\x0F\x00\xF8\x00\x00\x00\x00\x00\x3E\x63\xF8\x00\x00\x00\x61\x80\x70\x00\x00"
    "\x01\xF3\x87\x00\x00\x00\x00\x00\x00\x00\x1C\x00\x00\x00\x00\x1F\xCD\x80\x00\x00"
    "\x00\x00\x78\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x30\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x07\xC0\x07\x01\x1F\x01\x0C\x0C"
    "\x01\xF0\x01\xC0\x47\xC0\x43\x03\x27\xC0\x67\xC0\x1C\x30\x1C\x07\xFC\x07\x7F\x7C"
    "\x07\x0C\x07\x01\xFF\x01\xDF\xDF\xFF\x01\xFF\x00\x30\x0C\x30\x0F\xF0\x0F\xFF\xFC"
    "\x0C\x03\x0C\x03\xFC\x03\xFF\xFF\xFC\x03\xFC\x02\x60\x02\x60\x01\xE0\x01\xAA\xA8"
    "\x18\x00\x98\x00\x78\x00\x6A\xAA\xB8\x00\x78\x00\xC6\x72\x46\x71\xC6\x71\x55\x54"
    "\x31\x9C\x91\x9C\x71\x9C\x55\x55\x71\x9C\x71\x9C\xC6\x03\xC6\x01\xC6\x01\x2A\x28"
    "\x31\x80\xF1\x80\x71\x80\x4A\x8A\xB1\x80\x71\x80\x86\x01\x86\x01\x86\x01\x00\x00"
    "\x21\x80\x61\x80\x61\x80\x40\x00\x21\x80\x61\x80\x86\x01\x86\x01\x86\x01\x00\x00"
    "\x21\x80\x61\x80\x61\x80\x40\x00\x21\x80\x61\x80\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x7F\xF0\x70\x38\x71\xC1\xC0\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x7F\xF0\x70\x3C\x71\xC3\x80\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x07\x00\xF8\x3C\x71\xC7\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x07\x00\xF8\x3E\x71\xCE\x00\x00"
    "\x00\x00\x00\x01\xFF\xFF\xC0\x00\x00\x00\x00\x00\x07\x01\xDC\x3F\x71\xDC\x00\x00"
    "\x00\x00\x00\x07\xFF\xFF\xE0\x00\x00\x00\x00\x00\x07\x01\xDC\x3F\x71\xFE\x00\x00"
    "\x00\x00\x00\x08\x00\x00\x10\x00\x00\x00\x0F\xF0\x07\x03\xDE\x3B\xF1\xFE\x00\x00"
    "\x00\x00\x00\x17\xFF\x7F\xEF\xFF\xFF\xFF\xFF\xB0\x07\x03\x8E\x3B\xF1\xC7\x00\x00"
    "\x00\x00\x00\x17\xFF\x7F\xE8\x00\x00\x00\x1C\x30\x07\x03\xFE\x39\xF1\xC3\x80\x00"
    "\x00\x00\x00\x17\xFF\x7F\xFF\xFF\xFF\xFF\xFC\x30\x07\x07\xFF\x38\xF1\xC3\x80\x00"
    "\x00\x00\x00\x17\xFF\x70\x07\xFF\xFF\xFF\xFF\xB0\x07\x07\x07\x38\xF1\xC1\xC0\x00"
    "\x00\x00\x02\x17\xFF\x7F\xE4\x00\x00\x00\x0F\xF0\x07\x0E\x03\xB8\x71\xC1\xE0\x00"
    "\x00\x00\x02\x37\xFF\xFF\xFA\x00\x7F\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x02\x37\xFE\x00\x01\x00\x01\x80\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x0F\x80\x00\xFF\xBF\xFF\xAE\xC0\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x1F\xBF\x7E\xAA\xBF\xFF\xAF\x60\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x1F\xBF\x7E\xFF\xBF\xFF\xAF\xB0\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x0A\xBF\x7E\xBE\xBF\xFF\xFF\xD8\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x05\x3F\x7C\xFF\xBF\xFF\xAF\xEC\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x3F\xFF\xFF\xFF\xFB\x00\x3F\xFF\xF6\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xFF\x80\x00\x00\x00\x00\x3E\x1C\x1C\x0E\x00"
    "\x01\x80\x00\x00\x00\x00\x00\x00\x00\x00\x40\x00\x00\x00\x00\x7F\x3E\x3E\x1E\x00"
    "\x03\x3F\xFF\xFF\xFF\xFF\xFF\xFF\xFF\xF8\x00\x00\x00\x00\x00\x77\x77\x77\x3E\x00"
    "\x06\x40\x00\x00\x00\x00\x00\x00\x00\x0C\x00\x00\x00\x00\x00\x07\x77\x77\x6E\x00"
    "\x04\xD5\x4C\xAA\xA6\x55\x53\x2A\x99\x06\x00\x00\x00\x00\x00\x0E\x77\x77\xEE\x00"
    "\x01\x84\xAD\x55\x56\xAA\xAB\x55\x5A\x42\x00\x00\x00\x00\x00\x1C\x77\x77\xFF\x00"
    "\x01\x43\x00\x00\x00\x00\x00\x00\x04\xE2\x00\x00\x00\x00\x00\x38\x77\x77\xFF\x00"
    "\x01\x00\x5F\xFF\xFF\xFF\xFF\xFF\xFA\xD2\x00\x00\x00\x00\x00\x7F\x3E\x3E\x0E\x00"
    "\x01\x43\x28\x00\x00\x00\x00\x00\x00\xFA\x00\x00\x00\x00\x00\x7F\x1C\x1C\x0E\x00"
    "\x01\x80\x52\x94\xA5\x29\x4A\x52\x84\x72\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\xD5\x29\x4A\x52\x94\xA5\x29\x4A\x46\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x63\x9C\xE7\x39\xCE\x73\x9C\xE7\x0C\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x33\xDE\xF7\xBD\xEF\x7B\xDE\xF7\x98\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x19\x8C\x63\x18\xC6\x31\x8C\x63\x30\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x0C\xE7\x39\xCE\x73\x9C\xE7\x39\x80\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x54\x7F\xFF\xFF\xFF\xFF\xFF\xFF\xF0\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x2A\xA0\x00\x00\x00\x00\x00\x00\x00\x00\xAA\x80\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x7D\xFD\xFD\xFD\xFD\xFD\xFD\xFD\xFD\xFD\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xF7\xE0"
    "\x2A\xAA\xAA\xAA\xAA\xAA\xAA\xAA\xAA\xA8\xAA\xAA\xAA\xAA\xAA\xAA\xAA\xAA\xAA\xA0"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00"
    , sizeof(bmp_cache));
}

void _switch(long _case)
{
	long switch_add;
	switch_add = 0;
	memcpy(&switch_add, (addr)&_case - 5, 3);
	switch_add = switch_add + (_case << 2);
	memcpy((addr)&_case - 5, &switch_add, 3);
}

int System_SndGetVolume()
{
    _switch(lava_ver - 1);
    goto LAVA1;
    goto LAVA2;
LAVA2:
    return System.SndGetVolume();
    /*
    if (lava_ver >= 2)
    {
        return System.SndGetVolume();
    }*/
LAVA1:
    return 0;
}

void System_SndSetVolume(int volume)
{
    _switch(lava_ver - 1);
    goto LAVA1;
    goto LAVA2;
LAVA2:
    System.SndSetVolume(volume);
    /*
    if (lava_ver >= 2)
    {
        System.SndSetVolume(volume);
    }*/
LAVA1:
}

// 用户调用需要加if (lava_ver >= 2)
void PlayStop()
{
    if (fp_play)
    {
        System.SndStop();
        System.SndClose();
        fclose(fp_play);
        fp_play = 0;
        ms0 = Getms();
    }
}

// 用户调用需要加if (lava_ver >= 2)
long PlayCheckStop()
{
    if (fp_play)
    {
        if (!System.SndIfEnd())
        {
            return FALSE;
        }
        PlayStop();
    }
    return TRUE;
}

long PlayFile(addr fn, int wait)
{
    long length;
    //if (lava_ver <= 1) return FALSE;
    _switch(lava_ver - 1);
    goto LAVA1;
    goto LAVA2;
LAVA2:
    PlayStop();
    //
    fp_play = fopen(fn, "rb");
    if (fp_play)
    {
        System.SndOpen();
        length = fseek(fp_play, 0, SEEK_END) - 2;
        fseek(fp_play, 2, SEEK_SET);
        System.SndPlayFile(fp_play, length, 0x18007);
        if (wait)
        {
            while (PlayCheckStop() == 0);
        }
        return TRUE;
    }
LAVA1:
    return FALSE;
}

void play_pause()
{
    _switch(lava_ver - 1);
    goto LAVA1;
    goto LAVA2;
LAVA2:
    PlayStop();
    if (lava_ver >= 3)
    {
        System.SndPlay(0, "/Sound/tank/7_pause.wav");
    }
LAVA1:
}

int System_SndPlay(int chn, addr fname)
{
    _switch(lava_ver - 1);
    goto LAVA1;
    goto LAVA1;
LAVA3:
    return System.SndPlay(chn, fname);
LAVA1:
    return 0;
}

void SyncDelay(char ms)
{
    ms = ms * 256 / 1000;
    while((Getms()-ms0&0xff)<ms) Delay(4); //debug:20231114:增加Delay(4)
}

void Wait_ReleaseKey()
{
    Inkey();
    while(CheckKey(128)) Delay(4);  //debug:20231114:增加Delay(4)
}

void Wait_ContinueKey()
{
    Wait_ReleaseKey();
    //for (;;)
    {
        key = getchar();/*
        if (key == 13 || key == 27)
        {
            break;
        }*/
    }
    Wait_ReleaseKey();
}

void DrawBlank(char x, char y)
{
    Block(x, y, x+7, y+7, 0);
}

void DrawBgBorder(char type)
{
    if (type == 0)
        ClearScreen();
    Block(10,Y0+0, LCD_W-9,Y0+6, 0x01);
    Block(11,Y1-5, LCD_W-9,Y1-1, 0x01);
    WriteBlock(0,Y1-6, 11,6, 0x01, bmp_menu_x0y1);
    WriteBlock(LCD_W-49>>1/*55*/,Y0+2, 47,15, 0x01, bmp_menu_title);    //[TANK]
    if (Y1 < LCD_H)
    {
        Line(0, Y1, LCD_W-1, Y1, 0x41);
    }
    if (type != 0)
        return;
    Block(LCD_W-7,Y0+13, LCD_W-1,Y1-9, 0x01);
    Block(0,Y0+10, 6,Y1-7, 0x01);
    WriteBlock(0,Y0+0, 10,10, 0x01, bmp_menu_x0y0);
    WriteBlock(LCD_W-8,Y0+0, 8,13, 0x01, bmp_menu_x1y0);
    WriteBlock(LCD_W-8,Y1-8, 8,8, 0x01, bmp_menu_x1y1);
}

#define line(x,y,w,h,mode)   Line(x, y, x-1+w, y-1+h, mode)
#define fill(x,y,w,h,mode)   Block(x, y, x-1+w, y-1+h, mode)
#define rect(x,y,w,h,mode)   Rectangle(x, y, x-1+w, y-1+h, mode)

#define h   55
#if LCD_W == 128
#define sx  6
#define dx  3   //sx/2
#if LCD_H == 128
#undef  h
#define h   (50 + LCD_H - 80)
#endif
#else   //LCD_W != 128
#define sx  0
#define dx  0
#endif
void DrawMenuForm(int x, int y)
{
    y = y + 15;
    // menu_main_top
    fill(x+ 7, y,  32-sx, 2, 0x01);
    line(x-sx+37, y+2, 2, 1, 0x41);
    line(x-sx+36, y+3, 4, 1, 0x41);
    line(x-sx+35, y+4, 2, 1, 0x41);
    line(x-sx+38, y+4, 3, 1, 0x41);
    // menu_main_left1
    fill(x+7,  y+12,17-sx, 2, 0x01);
    fill(x-sx+24, y+11, 7, 5, 0x01);
    line(x-sx+26, y+13, 2, 1, 0x40);
    // menu_main_left2-1
    fill(x+7,  y+23, 9-dx, 2, 0x01);
    fill(x-dx+14, y+25, 2,13, 0x01);
    fill(x-dx+16, y+25,10-dx, 2, 0x01);
    fill(x-sx+26, y+24, 5, 4, 0x01);
    line(x-sx+27, y+25, 3, 1, 0x40);
    // menu_main_left2-2
    fill(x-dx+16, y+36, 6, 2, 0x01);
    fill(x-sx+22, y+33, 4, 6, 0x01);
    line(x-sx+23, y+34, 2, 1, 0x40);
    fill(x-sx+25, y+32, 6, 8, 0x01);
    line(x-sx+26, y+33, 4, 1, 0x40);
    line(x-sx+26, y+36, 4, 1, 0x40);
    // menu_main_left3
    fill(x+7,  y+49,17-sx, 2, 0x01);
    fill(x-sx+24, y+48, 4, 4, 0x01);
    line(x-sx+25, y+49, 2, 1, 0x40);
    fill(x-sx+28, y+46, 3, 8, 0x01);
    line(x-sx+29, y+48, 2, 1, 0x40);
    line(x-sx+27, y+47, 1, 6, 0x41);
    // menu_main_border
    x = x + 31 - sx;
    rect(x, y+5, LCD_W-46+sx, h-3, 2);
    rect(x, y+5, LCD_W-48+sx, h-5, 1);
    rect(x+1, y+6, LCD_W-50+sx, h-7, 2);
    rect(x+2, y+7, LCD_W-52+sx, h-9, 2);
    Point(x+LCD_W-48+sx, y+h, 0x41);
}
#undef  h
#undef  dx
#undef  sx
#define sx  (160-LCD_W>>1)

#if LCD_W >= 160
#define sx1     0
#define sx2     0
#else
#define sx1     (sx+4)
#define sx2     (sx+3)
#endif

#if LCD_W == 128 && LCD_H == 128
#define mask_y  -1
#define ay      ((LCD_H-80>>2) - 4)
#else
#define mask_y  0
#define ay      0
#endif


void DrawText(int x, int y, addr str)
{
    if (y < LCD_H-12)
    {
        TextOut(x, y, str, 0x01);
    }
}

void DrawMenuTextClear()
{
#if LCD_W == 128 && LCD_H == 128
    Block(31, 15+8+Y0, 31+108 - (160-LCD_W), 15+51+Y0+14*3, 0);
#else
    Block(31+3, 15+8+Y0, 31+108 - (160-LCD_W), 15+51+Y0, 0);
#endif
}

void DrawMenuText(int x, int y, char type)
{
    char str[16];
    if (type == 0)
    {
        int x2;
        if (LCD_W == 128 && LCD_H == 128)
        {
            sel_w = 1;
            x += 36 + 8;
            x2 = x;
            y += 26;
        }
        else
        {
            sel_w = 2;
            x += 36;
            x2 = x + 9 * 6;
            y += 24;
        }
        text_x0 = x;
        text_y0 = y;
        DrawText(x, y, "开始战斗"); y += 14 & mask_y; DrawText(x2, y, "游戏设定"); y += 14;
        DrawText(x, y, "读取进度"); y += 14 & mask_y; DrawText(x2, y, "新片预告"); y += 14;
        DrawText(x, y, "战地手册"); y += 14 & mask_y; DrawText(x2, y, "退出战役");
    }
    else if (type == 1)
    {
        DrawText(x+50-sx1, y+30+ay, "坦克全部牺牲!");
        DrawText(x+52-sx2, y+46+ay, "很遗憾,将军!");
    }
    else if (type == 2)
    {
    #if LCD_W >= 160
        x += 7 + (LCD_W-6*10>>1);
    #else
        x += 4 + (LCD_W-6*10>>1);
    #endif
        DrawText(x, y+31+ay, game.mapMode == 0 ? "[标准地图]" : "[扩展地图]");
        str[2] = 0;
        str[1] = '0' + (game.curRound + 1) % 10;
        str[0] = '0' + (game.curRound + 1) / 10;
    #if LCD_W >= 160
        DrawText(x-12, y+46, "准备进入第  关");
        DrawText(x+6*8, y+46, str);
    #else
        DrawText(x-6, y+46+ay, "准备进入  关");
        DrawText(x+6*7, y+46+ay, str);
    #endif
    }
    else if (type == 3)
    {
        DrawText(x+50-sx1, y+30+ay, "胜利完成任务!");
        DrawText(x+52-sx2, y+46+ay, "将军,祝贺你!");
    }
}

#if LCD_W == 128
#define TOP_RX  89
#else
#define TOP_RX  111
#endif
void ShowMenu(char text_type)
{
    /*if (lava_ver >= 2)
    {
        PlayStop();
        if (lava_ver >= 3)
        {
            System.SndPlay(2, NULL);    //释放RAM中加载的wav音频文件
            System.SndPlay(1, NULL);
            System.SndPlay(0, NULL);
        }
    }*/
    _switch(lava_ver - 1);
    goto LAVA1;
    goto LAVA2;
LAVA2:
    PlayStop();
    if (lava_ver >= 3)
    {
        System.SndPlay(2, NULL);    //释放RAM中加载的wav音频文件
        System.SndPlay(1, NULL);
        System.SndPlay(0, NULL);
    }
LAVA1:
    //
    DrawBgBorder(0);
    // 菜单上移
    for (i = 0; i <= (Y1-Y0-16); i = i + 8)
    {
        ms0 = Getms();
        Block(7, Y1-1-i, LCD_W-16, Y1-6, 0);
        DrawMenuForm(0, Y1-16-i);
        DrawMenuText(0, Y1-16-i, text_type);
        DrawBgBorder(1);
        if (Y1 + 1 < LCD_H)
        {
            Block(0, Y1 + 1, LCD_W-1, LCD_H-1, 0);
        }
        Refresh();
        SyncDelay(MENU_DELAY*2);
    }
    // 右上伸出
    for (i = 0; i <= 14; i = i + 2)
    {
        ms0 = Getms();
        Block(TOP_RX, Y0+7, TOP_RX+31, Y0+19, 0);
        WriteBlock(TOP_RX, i-7+Y0, 32, 13, 0x3, bmp_menu_top);
        if (Y0 > 0)
        {
            Block(TOP_RX, 0, TOP_RX+31, Y0-1, 0);
        }
        Refresh();
        SyncDelay(MENU_DELAY);
    }
    // 右侧伸出
    for (i = LCD_W-6; i >= LCD_W-15; i = i - 3)
    {
        ms0 = Getms();
        Block(LCD_W-15, Y0+32, LCD_W-8, Y0+63, 0);
        WriteBlock(i, Y0+32, 8, 32, 0x03, bmp_menu_right);
        Refresh();
        SyncDelay(MENU_DELAY);
    }
}

void HideMenu(char text_type)
{
    int n;
    // 右侧收回
    for (i = LCD_W-15; i <= LCD_W-6; i = i + 3)
    {
        ms0 = Getms();
        Block(LCD_W-15, Y0+32, LCD_W-8, Y0+63, 0);
        WriteBlock(i, Y0+32, 8, 32, 0x03, bmp_menu_right);
        Refresh();
        SyncDelay(MENU_DELAY*2);
    }
    // 右上收回
    for (i = 0; i <= 14; i = i + 2)
    {
        ms0 = Getms();
        Block(TOP_RX, Y0+7, TOP_RX+31, Y0+19, 0);
        WriteBlock(TOP_RX, Y0+7-i, 32, 13, 0x3, bmp_menu_top);
        if (Y0 > 0)
        {
            Block(TOP_RX, 0, TOP_RX+31, Y0-1, 0);
        }
        Refresh();
        SyncDelay(MENU_DELAY);
    }
    // 菜单下移
    for (i = 0; i <= (Y1-Y0-16); i = i + 8)
    {
        ms0 = Getms();
        Block(7, Y0+7+i, LCD_W-16, Y1-6, 0);
        DrawMenuForm(0, i+Y0);
        DrawMenuText(0, i+Y0, text_type);
        DrawBgBorder(1);
        if (Y1 + 1 < LCD_H)
        {
            Block(0, Y1 + 1, LCD_W-1, LCD_H-1, 0);
        }
        Refresh();
        SyncDelay(MENU_DELAY*2);
    }
}

void DrawInfo()
{
    char str_life[2];
#if LCD_W < 160 && LCD_H == 128
    fill(0, LCD_H - 16, LCD_W, 16, 0);
    rect(0, LCD_H - 16, LCD_W, 16, 1);
    //
    rect(14, LCD_H - 11, LCD_W - 45, 8, 1);
    WriteBlock(3, LCD_H - 12, 8, 8, 1, bmp_enemy(0,0));
    for (j = 0; j < game.lastEnemy; j++)
    {
        fill(j*4+16, LCD_H - 9, 3, 4, 1);
    }
    line(LCD_W - 28, LCD_H - 15, 1, 15, 0x41);
    //
    WriteBlock(LCD_W-22, LCD_H-12, 8, 8, 1, bmp_player(0));
    str_life[1] = 0;
    str_life[0] = '0' + game.pLife;
    TextOut(LCD_W-11, LCD_H-14, str_life, 1);
#else
    Rectangle(145, 0, LCD_W, LCD_H, 1);
    Block(146, 1, LCD_W-1, LCD_H-1, 0);
    //
    Rectangle(149, 12, 156, 54, 1);
    WriteBlock(149, 3, 8, 8, 1, bmp_enemy(0,0));
    for (j = 0; j < game.lastEnemy; j++)
    {
        Line(151, j*2+14, 154, j*2+14, 0x41);
    }

    Line(145, Y0+56, 159, Y0+56, 0x41);
    WriteBlock(149, LCD_H-22, 8, 8, 1, bmp_player(0));
    str_life[1] = 0;
    str_life[0] = '0' + game.pLife;
    TextOut(150, LCD_H-13, str_life, 1);
#endif
}

void DrawDialog()
{
    Box(20-sx, Y0+24+ay, 139-sx, Y0+55+ay, 0, 0x00);
    Box(21-sx, Y0+25+ay, 138-sx, Y0+54+ay, 1, 0x01);
    Box(25-sx, Y0+29+ay, 134-sx, Y0+50+ay, 1, 0x00);
    Line(21-sx,Y0+25+ay, 25-sx,Y0+29+ay, 0x00);
    Line(138-sx,Y0+25+ay,134-sx,Y0+29+ay, 0x00);
    Line(21-sx, Y0+54+ay, 25-sx,Y0+50+ay, 0x00);
    Line(138-sx,Y0+54+ay,134-sx,Y0+50+ay, 0x00);
}

//////绘制场景////////////////////
void DrawSence(int play)
{
    char x, y;
    ClearScreen();
    Refresh();
    DrawDialog();
    WriteBlock(58-sx, Y0+32+ay, 50, 10, 0x41, bmp_loading);
    Rectangle(28-sx, Y0+43+ay, 131-sx, Y0+49+ay, 0x41);
    //
    play_bgm = 0;
    if (play)
    {
        PlayFile("/Sound/tank/1_start.vnt", 0);
    }
    //绘制游戏需要的场景
    for (y = 0; y < MAP_H/8; y++)
    {
        ms0 = Getms();
        for (x = 0; x < MAP_W/8; x++)
        {
            WriteBlock(x*8, y*8, 8, 8, 1, bmp_tile(sence(y,x)));
        }
        if (y < 10)
        {
            Block(30-sx+y*10, Y0+45+ay, 39-sx+y*10, Y0+47+ay, 0x41);
            SyncDelay(20);
        }
    }
    WriteBlock(base_x*8, base_y*8, 8, 8, 1, bmp_item(0));
    //绘制游戏需要的场景
    DrawInfo();
}

// 保存配置文件
void SaveConfig()
{
    char fp;
    char buf[3];
    buf[0] = level;
    buf[1] = delaylevel;
    buf[2] = game.mapMode;
    if ((fp = fopen("/LavaData/TankRec.dat", "w+")) != 0)
    {
        rewind(fp);
        fwrite(buf, 1, sizeof(buf), fp);
        fclose(fp);
    }
}

// 读取配置文件
void ReadConfig()
{
    char fp;
    char buf[3];
    // 读取配置文件
    if ((fp = fopen("/LavaData/TankRec.dat", "r")) != 0)
    {
        rewind(fp);
        fread(buf, 1, 3, fp);
        level = buf[0];
        delaylevel = buf[1];
        game.mapMode = buf[2];
        fclose(fp);
    }
    // 无存档初值
    else
    {
        level = 1;
        delaylevel = 3; // 0~7
        game.mapMode = 0;
    }
    // 读取外围地图
    if ((fp = fopen("/LavaData/TankMap.dat", "r")) != 0)
    {
        rewind(fp);
        fread(buf, 1, 1, fp);
        ext_roundmax = buf[0];
        fclose(fp);
    }
    else
    {
        game.mapMode = 0;
        ext_roundmax = 255;
    }
}

int GameLoad(char mode)
{
    char fp;
    char ch;
    play_bgm = 0;
    if (mode == 1)
    {
        play_pause();
        //
        DrawDialog();
        TextOut(28-sx, Y0+34+ay, "读盘吗? Y-是 N-否", 0x41);
        Wait_ReleaseKey();
        for (;;)
        {
            ch = getchar();
            if (ch == 'y' || ch == KEY_SHOOT || ch == KEY_SHOOT2)
            {
                break;
            }
            if (ch == 'n' || ch == 27 || ch == KEY_PAUSE)
            {
                return -1;
            }
        }
    }

    if ((fp = fopen("/LavaData/TankSave.dat", "r")) != 0)
    {
        rewind(fp);
        fread(&sence(0,0), 1, sizeof_sence, fp);
        fread(&en, 1, sizeof(en), fp);      //敌人
        fread(&eg, 1, sizeof(eg), fp);      //敌人子弹
        fread(&pg, 1, sizeof(pg), fp);      //己方子弹
        fread(&game, 1, sizeof(game), fp);  //游戏
        fread(&bomb, 1, sizeof(bomb), fp);  //爆炸
        fread(&item, 1, sizeof(item), fp);  //物品
        fclose(fp);
        return 0;
    }
    // 出错
    return -1;
}

int GameSave()
{
    char fp;
    char ch;
    play_bgm = 0;
    //
    play_pause();
    //
    DrawDialog();
    TextOut(28-sx, Y0+34+ay, "存盘吗? Y-是 N-否", 0x41);
    Wait_ReleaseKey();
    for (;;)
    {
        ch = getchar();
        if (ch == 'y' || ch == KEY_SHOOT || ch == KEY_SHOOT2)
        {
            break;
        }
        if (ch == 'n' || ch == 27 || ch == KEY_PAUSE)
        {
            return -1;
        }
    }

    DrawDialog();
    TextOut(28-sx, Y0+34+ay, "正在存盘,请等待..", 0x41);

    if ((fp = fopen("/LavaData/TankSave.dat", "w+")) != 0)
    {
        rewind(fp);
        //保存场景
        fwrite(&sence(0,0), 1, sizeof_sence, fp);
        fwrite(&en, 1, sizeof(en), fp);     //敌人
        fwrite(&eg, 1, sizeof(eg), fp);     //敌人子弹
        fwrite(&pg, 1, sizeof(pg), fp);     //己方子弹
        fwrite(&game, 1, sizeof(game), fp); //游戏
        fwrite(&bomb, 1, sizeof(bomb), fp); //爆炸
        fwrite(&item, 1, sizeof(item), fp); //物品
        fclose(fp);
        return 0;
    }
    //出错
    return -1;
}

void GamePause()
{
    play_bgm = 0;
    //
    play_pause();
    //
    DrawDialog();
    TextOut(28-sx, Y0+32+ay, "PAUSE", 0xC1);
    TextOut(70-sx, Y0+34+ay, "任意键继续", 0x41);
    Wait_ContinueKey();
}

int GameEsc()
{
    play_bgm = 0;
    play_pause();
    //
    DrawDialog();
    TextOut(28-sx, Y0+34+ay, "退出吗? Y-是 N-否", 0x41);
    Wait_ReleaseKey();
    for (;;)
    {
        char ch = getchar();
        if (ch == 'y' || ch == KEY_SHOOT || ch == KEY_SHOOT2)
        {
            break;
        }
        if (ch == 'n' || ch == 27 || ch == KEY_PAUSE)
        {
            Wait_ReleaseKey();
            return -1;
        }
    }
    return 0;
}

void GameOver()
{ 
    ShowMenu(1);
    PlayFile("/Sound/tank/9_over.vnt", 1);
    //WriteBlock(0, 0, 160, 80, 1, bmp_menu);
    //TextOut(50, 30, "坦克全部牺牲!", 1);
    //TextOut(52, 46, "很遗憾,将军!", 1);
    Refresh();
    Wait_ContinueKey();
    HideMenu(1);
}

int RoundPass()
{
    if (++game.curRound <= game.maxRound)
    {
        if (game.mapMode != 0 && ext_roundmax == 255)
        {
            game.mapMode = 0;
            game.maxRound = sys_roundmax;
            game.curRound = 0;
        }
        ShowMenu(2);
        //WriteBlock(0, 0, 160, 80, 1, bmp_menu);
        //sprintf(r, "准备进入第%d关", game.curRound + 1);
        //TextOut(45, 40, r, 1);
        Refresh();
        Wait_ContinueKey();        
        //
        HideMenu(2);
        return 0;
    }
    ShowMenu(3);
    //WriteBlock(0, 0, 160, 80, 1, bmp_menu);
    //TextOut(50, 30, "胜利完成任务!", 1);
    //TextOut(52, 46, "将军,祝贺你!", 1);
    Refresh();
    Wait_ContinueKey();
    HideMenu(3);
    return 1;
}

int RoundFirst()
{
    char ch;
    if (game.mapMode == 0 || ext_roundmax==255)
    {
        game.mapMode = 0;
        game.maxRound = sys_roundmax;
    }
    else
    {
        game.maxRound = ext_roundmax;
    }
    for (;;)
    {
        if (game.curRound > game.maxRound)
        {
            game.curRound = 0;
        }
        //WriteBlock(0, 0, 160, 80, 1, bmp_menu);
        DrawMenuTextClear();
        DrawMenuText(0, Y0+0, 2);
        Refresh();
        ch = getchar();
        if (ch == KEY_UP || ch == KEY_LEFT)
        {
            if (game.curRound > 0)
            {
                game.curRound--;
            }
            else
            {
                game.curRound = game.maxRound;
            }
        }
        if (ch == KEY_DOWN || ch == KEY_RIGHT)
        {
            game.curRound++;
        }
        if (ch == 27 || ch == KEY_PAUSE)
        {
            return -1;
        }
        if (ch == KEY_SHOOT || ch == KEY_SHOOT2)
        {
            return 0;
        }
    }
}

void LoadSence()
{
    addr dst, src;
    int p0, px;
    char fp;
    char buf[2];
    base_x = 8;
    base_y = MAP_H/8 - 1;
    if (game.mapMode != 0)
    {
        if ((fp = fopen("/LavaData/TankMap.dat", "r")) != 0)
        {
            rewind(fp);
            fread(buf, 1, 1, fp);
            game.maxRound = ext_roundmax = buf[0];
            fseek(fp, 1 + game.curRound * 180, 0);
            fread(sence_one, 1, 180, fp);
            fclose(fp);
            src = sence_one;
        }
        else
        {
            game.mapMode = 0;
            game.maxRound = sys_roundmax;
        }
    }
    //
    if (game.curRound > game.maxRound)
    {
        game.curRound = game.maxRound;
    }
    if (game.mapMode == 0)
    {
        src = load_map(game.curRound);//map[game.curRound];
    }
    dst = &sence(0,0);
    if (LCD_W < 144)
    {
        dst--;
        base_x--;
    }
    p0 = px = 0;
    for (j = 0; j < MAP_H0; j++)
    {
        if (game.mapMode == 0)
        {
            for (i = 0; i < MAP_W0; i++)
            {
                *dst++ = *src>>4;
                *dst++ = *src&15;
                src++;
            }
        }
        else
        {
            memcpy(dst, src, MAP_W0 * 2);
            dst += MAP_W0 * 2;
            src += MAP_W0 * 2;
        }
    #if MAP_H > 80
        if (j < MAP_H0 - 2)
        {
            p0 += 80 - 2 * 8;
            px += MAP_H - 2 * 8;
            while (p0 < px)
            {
                p0 += 80 - 2 * 8;
                memcpy(dst, dst - MAP_W0 * 2, MAP_W0 * 2);
                dst += MAP_W0 * 2;
            }
        }
    #endif
    }
}

//设定宝物////////////////////
void SetItem(char x, char y)
{
    if (rand() % 5 == 0)
    {
        if (item.state == 1)
        {
            DrawBlank(item.x, item.y);
        }
        item.x = x;
        item.y = y;
        item.state = 1;
        item.time = ITEM_TIME;
        item.style = rand() % 6;
    }
}

///////设定爆炸的图形
void SetBomb(char x, char y)
{
    for (j = 0; j < BOMB_MAX; j++)
    {
        if (bomb[j].state == 0)
        {
            bomb[j].state = 1;
            bomb[j].id = 0;
            bomb[j].x = x;
            bomb[j].y = y;
            break;
        }
    }
}

//////检测碰撞

char GunHitBlock(char x, char y, char gid, char is_player, char arrow)
{
    char tempvalue;
    tempvalue = 0;
    if (x < 0 || y < 0 || x > MAP_W-8 || y > MAP_H-8)
    {
        tempvalue = 255;
        if (is_player && lava_ver >= 3)
        {
            System_SndPlay(2, "/Sound/tank/8_gun4.wav"); //子弹叮声
        }
    }
    else
    {
        if (arrow == 1)//下
        {
            y = y + 4;
        }
        if (arrow == 3)//右
        {
            x = x + 4;
        }
        Tx = x >> 3;
        Ty = y >> 3;
        if (Tx >= 0 && Tx < MAP_W/8 && Ty >= 0 && Ty < MAP_H/8)
        {
            tempvalue = sence(Ty,Tx);
        }
    }

    if (tempvalue != 0)
    {
        if (tempvalue == 1 || tempvalue == 2)
        {//1:土 2:砖
            sence(Ty,Tx) =  0;
            SetBomb(Tx *8, Ty *8);
        }
        if (tempvalue == 3)
        {//3:石
            if (is_player == 1 && game.pGun >= 2)
            {
                sence(Ty,Tx) = 0;
                SetBomb(Tx *8, Ty *8);
            }
            else
            {
                sence(Ty,Tx) = 1;
                WriteBlock(Tx *8, Ty *8, 8, 8, 1, bmp_tile(1));
            }
        }
        if (tempvalue == 4)
        {//4:钢
            if (is_player == 0)
            {
                sence(Ty,Tx) = 4;
            }
            if (is_player == 1 && game.pGun >= 3)
            {
                sence(Ty,Tx) = 0;
                SetBomb(Tx *8, Ty *8);
                if (lava_ver >= 3) System_SndPlay(2, "/Sound/tank/5_gun2.wav"); //子弹消失声
            }
            else
            {
                WriteBlock(Tx *8, Ty *8, 8, 8, 1, bmp_tile(4));
                if (is_player)
                {
                    if (lava_ver >= 3) System_SndPlay(2, "/Sound/tank/8_gun4.wav"); //子弹叮声
                }
            }
        }
        if (tempvalue <= 3)
        {// 1, 2, 3, 4
            if (is_player)
            { 
                if (lava_ver >= 3) System_SndPlay(2, "/Sound/tank/5_gun2.wav"); //子弹消失声
            }
        }
        if (tempvalue == 10)
        {// 基地
            if (is_player == 0)
            {// 敌人射中基地
                game.superTime = 0;
                sence(base_y,base_x) = 0;
                SetBomb(base_x*8, base_y*8);
                game.deadDelay = SHOW_DEAD_TIME;
                SetBomb(game.px, game.py);
                if (lava_ver >= 3) System_SndPlay(2, "/Sound/tank/6_gun3.wav"); //爆炸声
            }
            else
            {// 玩家射中基地无效
                WriteBlock(base_x*8, base_y*8, 8, 8, 1, bmp_item(0));
            }
        }
        tempvalue = 255;
    }
    if (tempvalue == 255)
    {
        if (is_player == 0)
        {
            eg[gid].state = 0;
        }
        else
        {
            pg.state = 0;
        }
    }
    return tempvalue;
}

char CheckBlock(char X, char Y, char Xd, char Yd, char IsMan, char eid)
{
    char XOffset, YOffset;
    char over, flag;

    if (IsMan == 0 && game.pauseTime > 0)
    {
        return 0;
    }

    if (Xd > 0 && Xd < MAP_W)
    {
        XOffset = 1;
    }
    else
    {
        XOffset = 0;
    }
    //
    if (Yd > 0 && Yd < MAP_H)
    {
        YOffset = 1;
    }
    else
    {
        YOffset = 0;
    }
    Tx = X + Xd;
    Ty = Y + Yd;
    over = 0;
    if (Tx > MAP_W) // <0
    {
        Tx = 0;
        over = 20;
    }
    else
    if (Tx > MAP_W - 8)
    {
        Tx = MAP_W - 8;
        over = 20;
    }
    if (Ty > MAP_H) // <0
    {
        Ty = 0;
        over = 20;
    }
    else
    if (Ty > MAP_H - 8)
    {
        Ty = MAP_H - 8;
        over = 20;
    }

    flag = 0;
    if (Xd > MAP_W || Yd > MAP_H) //Xd<0 || Yd<0
    {
        flag = 1;
    }
    if (YOffset==1 && (Ty & 7) != 0)
    {
        flag = 1;
    }
    if (XOffset==1 && (Tx & 7) != 0)
    {
        flag = 1;
    }
    eblock = sence((Ty >> 3) + YOffset, (Tx >> 3) + XOffset);
    if (eblock != 0 && eblock <= 50 && flag == 1)
    {
        Tx = X;
        Ty = Y;
    }

    //如果是游戏者那么调整游戏者的姿态
    if (IsMan == 1)
    {
        game.px = Tx;
        game.py = Ty;
    }
    //如果是敌人那么调整敌人的状态
    if (IsMan == 0)
    {
        en[eid].x = Tx;
        en[eid].y = Ty;
    }
    if (over == 20)
    {
        eblock = over;
    }
    return eblock;
}

//  敌人调整方向
void SetEnemyArrow(char eid)
{
    char a;
    if (game.pauseTime > 0)
    {
        return;
    }
    a = rand() & 3;//%4
    en[eid].arrow = a;
    en[eid].xspeed = 0;
    en[eid].yspeed = 0;
    if (en[eid].style == 1)
    {
        if (a == 0)
        {
            en[eid].yspeed = -2;
        }
        if (a == 1)
        {
            en[eid].yspeed = 2;
        }
        if (a == 2)
        {
            en[eid].xspeed = -2;
        }
        if (a == 3)
        {
            en[eid].xspeed = 2;
        }
    }
    else
    {
        if (a == 0)
        {
            en[eid].yspeed = -1;
        }
        if (a == 1)
        {
            en[eid].yspeed = 1;
        }
        if (a == 2)
        {
            en[eid].xspeed = -1;
        }
        if (a == 3)
        {
            en[eid].xspeed = 1;
        }
    }
}

//设定敌人的出现
void SetEnemy(char one)
{
    char num;
    num = 10 - game.curRound * 8 / game.maxRound;
    for (i = 0; i < game.maxEnemy; i++)
    {
        if (game.lastEnemy > 0 && en[i].state == 0 && en[i].showtime == 0)
        {
            game.lastEnemy--;
            en[i].y = 0;
            en[i].x = enemyshowx[enemyshowid];
            if (++enemyshowid >= ENEMY_MAX)
            {
                enemyshowid = 0;
            }
            j = rand() % num;
            if (j == 0)
            {// 慢速
                en[i].style = 2;
                en[i].life = 3;
                en[i].earrrnd = 22;               
            }
            else
            if (j == 1)
            {// 快速
                en[i].style = 1;
                en[i].life = 1;
                en[i].earrrnd = 18;
            }
            else
            {// 普通
                en[i].style = 0;
                en[i].life = 1;
                en[i].earrrnd = 14;
            }
            en[i].sleep = 0xff;
            en[i].showtime = SHOW_TIME;
            SetEnemyArrow(i);
            if (one)
            {
                break;
            }
        }
    }
}

//设定敌人的出现
void SetPlayer()
{
    game.superTime = 140;
    game.px = (base_x-2)*8;
    game.py = base_y*8;
    game.pMove = 0; //小人当前状态为人工控制状态
    game.pState = 0; //小人当前的状态为停止状态
}

void NextRound()
{
    game.superTime = 0;
    game.pauseTime = 0;
    game.baseTime = 0;
    pg.state = 0;

    for (i = 0; i < ENEMY_SHOOT; i++)
    {
        eg[i].state = 0;

    }
    for (i = 0; i < BOMB_MAX; i++)
    {
        bomb[i].state = 0;
    }

    for (i = 0; i < ENEMY_MAX; i++)
    {
        en[i].state = 0;
        en[i].x = 0;
        en[i].y = 0;
        en[i].life = 0;
        en[i].xspeed = 0;
        en[i].yspeed = 0;
        en[i].showtime = 0;
    }

    game.lastEnemy = 20;
    enemyshowid = 0;
    item.state = 0;
    //
    LoadSence();
    DrawSence(1);
    SetPlayer();
    SetEnemy(0);
}

void CheckEnemy()
{
    if (game.passDelay > 0)
    {
        return;
    }
    /*if (game.lastEnemy > 0)
    {
        game.lastEnemy--;
    }*/
    DrawInfo();
    if (game.lastEnemy == 0)
    {
        if (en[0].state == 0 && en[1].state == 0 && en[2].state == 0 && en[0].showtime == 0 && en[1].showtime == 0 && en[2].showtime == 0)
        {
            game.passDelay = SHOW_PASS_TIME;
        }
    }
    else
    {
        SetEnemy(1);
    }
}

//已方发射子弹
void PlayerShoot()
{
    char x, y;
    if (pg.state == 0)
    {
        x = game.px + (dxy[0+game.pState]);
        y = game.py + (dxy[2+game.pState]);
        if (x < MAP_W-4 && y < MAP_H-4)
        {
            pg.arrow = game.pState;
            pg.state = 1;
            pg.x = x;
            pg.y = y;
            pg.xspeed = dxy[0+game.pState];
            pg.yspeed = dxy[2+game.pState];
            if (lava_ver >= 3) System_SndPlay(1, "/Sound/tank/4_gun1.wav");
        }
    }
}

//敌人发射子弹
void EnemyShoot(char x, char y, char arrow)
{
    if (game.pauseTime > 0)
    {
        return ;
    }
    if (rand() % 3 == 1)
    {
        for (j = 0; j < ENEMY_SHOOT; j++)
        {
            if (eg[j].state == 0)
            {
                x = x + (dxy[0+arrow] << 1);
                y = y + (dxy[2+arrow] << 1);
                if (x < MAP_W-4 && y < MAP_H-4)
                {
                    eg[j].state = 1;
                    eg[j].arrow = arrow;
                    eg[j].x = x;
                    eg[j].y = y;
                    eg[j].xspeed = dxy[0+arrow];
                    eg[j].yspeed = dxy[2+arrow];
                    eg[j].sleep = 0;
                    break;
                }
            }
        }
    }
}

void SetSpeed()
{
    char move_speed;
    char delay_max;
    if (speed_level == 0)
    {
        move_speed = 2;
        delay_max = 30;     //NC1020
    }
    else
    if (speed_level == 1)
    {
        move_speed = 2;
        delay_max = 50;     //NC2000
    }
    else
    if (speed_level == 2)
    {
        move_speed = 2;
        delay_max = 60;     //NC3000
    }
    else
    if (speed_level == 3)
    {
        move_speed = 2;
        delay_max = 70;     // TI-CALC
    }
    else
    {
        move_speed = 2;
        delay_max = 80;     // PC
    }
    //
    if (delaylevel <= 3 || speed_level >= 3)
    {
        delaytime = delay_max - (delaylevel-0) * 10; // delaylevel: 0 ~ 7;
        MoveSpeed = move_speed;
    }
    else
    {
        delaytime = delay_max - (delaylevel-4) * 10;
        MoveSpeed = move_speed * 2;
    }
    //dxy[2] = MoveSpeed * -2;
    //dxy[3] = MoveSpeed * 2;
}

void TestSpeed()
{
    long n;
    char ms;
    n = 0;
    ms = Getms();
    while(Getms()==ms);
    ms = Getms();
    while(Getms()==ms)
    {
        n++;
    }
    ms = Getms() - ms;
    n = n / ms;
    if (n < 15)
    {
        speed_level = 0;    //NC1020
    }
    else
    if (n < 30)
    {
        speed_level = 1;    //NC2000
    }
    else
    if (n < 50)
    {
        speed_level = 2;    //NC3000, TC800
    }
    else
    if (n < 100)
    {
        speed_level = 3;    //TI-CALC
    }
    else
    {
        speed_level = 10;   //PC
    }
    //printf("%d, %d\n", n, speed_level);
    SetSpeed();
}

void main()
{
    char last_key, volume;
    int y;
    //_SetGraphMode(1);
    CheckLVM();
    volume = System_SndGetVolume();
    Inkey();
    //
    enemyshowx[0] = 0;
    enemyshowx[1] = (MAP_W - 8) / 2 & ~7;
    enemyshowx[2] = MAP_W - 8;
    sys_roundmax = MAP_MAX - 1;

    ClearScreen();
    Rectangle(5, Y0+20, 44, Y0+59, 1);
    WriteBlock(9, Y0+24, 32, 32, 1, load_bmp_wawa());
    y = Y0;
    TextOut(LCD_W - 7 * 12 >> 1, y, " 电脑蛙蛙作品 ", 2);
    TextOut(54, y+=24, "重制:诗诺比", 1);
    TextOut(54, y+=20, "原作:郝新利", 1);
    if (LCD_W < 160)
    {
        y += 20; 
        if (LCD_H >= 128) {y += 10; TextOut(4, y, "Email:", 1); y += 12;}
        TextOut(4, y, "haoxinli1234@163.com", 1); y += 16;
        if (LCD_H > 80)
        {
            if (LCD_H >= 128) {TextOut(4, y, "Email:", 1); y += 12;}
            TextOut(4, y, "snoopyzzz@sina.com", 1);
        }
    }
    else
    {
        TextOut(4, y+=20, "Mail:haoxinli1234@163.com", 1);
        if (LCD_H > 80)
        {
            TextOut(4, y+=13, "Mail:snoopyzzz@sina.com", 1);
        }
    }
    Refresh();
    //
    MakeDir("/LavaData");
    ReadConfig();
    TestSpeed();
    //
    getchar();
    //
    ClearScreen();
    load_bmp_splash();
    if (LCD_W == 128 && LCD_H == 128)
    {
        WriteBlock(0, 0, 160, 30, 1, bmp_cache);
        WriteBlock(0, LCD_H-50, 160, 44, 1, bmp_cache + 160/8 * 30 - 16 / 8);
        WriteBlock(0, LCD_H-6, 160, 6, 1, bmp_cache + 160/8 * 74);
        WriteBlock(0, 45, 160, 38, 1, bmp_cache + 160/8 * 36 + 24 / 8);
        Block(0, LCD_H-45, 20, LCD_H-12, 0);
        Block(LCD_W-20, LCD_H-45, LCD_W-1, LCD_H-12, 0);
    }
    else
    {
        WriteBlock(0, Y0, 160, 80, 1, bmp_cache);
    }
    Refresh();
    getchar();
    load_bmp_main();
newgame:
    game.curRound = 0;
    game.pLife = 3;
    game.pGun = 1;
    optionid = 0;
    //游戏的主菜单
MAIN_MENU:
    select = 0;
    ShowMenu(0);
    Wait_ReleaseKey();
    for (;;)
    {
        i = text_x0 + (select % sel_w) * 54 - 1;
        j = text_y0 + (select / sel_w) * 14;
        Block(i, j, i+49, j+12, 2);
        Refresh();
        Block(i, j, i+49, j+12, 2);

        key = getchar();
        if (key == KEY_LEFT)
        {
            if (--select & 0x80) select += 6;
        }
        if (key == KEY_RIGHT)
        {
            if (++select >= 6) select -= 6;
        }
        if (key == KEY_UP)
        {
            if ((select -= sel_w) & 0x80) select += 6;
        }
        if (key == KEY_DOWN)
        {
            if ((select += sel_w) >= 6) select -= 6;
        }
        if (key == 27 || key == KEY_PAUSE)
        {
            select = 6 - 1;
            break;
        }
        if (key == KEY_SHOOT || key == KEY_SHOOT2)
        {
            break;
        }
    }
    ///////游戏的主菜单

    if (select == 5)
    {
        //ClearScreen();
        DrawBgBorder(0);
    #if LCD_W < 160
        TextOut(42-sx, Y0+20+ay, "感谢你的赏玩!", 1);
        TextOut(42-sx, Y0+35+ay, "请期待蛙蛙的", 1);
        TextOut(42-sx+6, Y0+50+ay, "更精彩作品!", 1);
        TextOut(38-sx, Y0+65+ay, "请按任意键退出!", 1);
    #else
        TextOut(38, Y0+22, "感谢你的赏玩!", 1);
        TextOut(12, Y0+37, "请期待蛙蛙的更精彩作品!", 1);
        TextOut(34, Y0+55, "请按任意键退出!", 1);
    #endif
        Refresh();
        getchar();
        //exit(0);//debug
        return;
    }
    if (select == 1)
    {
        for (;;)
        {
            //WriteBlock(0, 0, 160, 80, 1, bmp_menu);
            DrawMenuTextClear();
        #if LCD_W == 128 && LCD_H == 128
            TextOut(48-sx, Y0+25, "[难度]", 1);
            TextOut(48-sx, Y0+53, "[速度]", 1);
            TextOut(48-sx, Y0+81, "[场景]", 1);
            
            TextOut(10+48-sx, Y0+38, "简单", 2-level);
            TextOut(10+78-sx, Y0+38, "正常", 1+level);
            
            TextOut(10+48-sx, Y0+94, "标准", 2-game.mapMode);
            TextOut(10+78-sx, Y0+94, "扩展", 1+game.mapMode);

            Rectangle(10+48-sx, Y0+66, 10+101-sx, Y0+76, 1);
            Block(10+50-sx, Y0+68, 10+50-sx+delaylevel*7, Y0+74, 1);
            WriteBlock(48-sx, Y0+40+optionid * 28, 8, 8, 1, gif_show(1));
        #else
            TextOut(48, Y0+25, "难度", 1);
            TextOut(48, Y0+40, "速度", 1);
            TextOut(48, Y0+54, "场景", 1);
            
            TextOut(80, Y0+25, "简单", 2-level);
            TextOut(110,Y0+25, "正常", 1+level);
            
            TextOut(80, Y0+54, "标准", 2-game.mapMode);
            TextOut(110,Y0+54, "扩展", 1+game.mapMode);

            Rectangle(80, Y0+40, 133, Y0+50, 1);
            Block(82, Y0+42, delaylevel*7+82, Y0+48, 1);
            WriteBlock(38, Y0+27+optionid * 15, 8, 8, 1, gif_show(1));
        #endif
            Refresh();

            key = getchar();

            if (key == KEY_LEFT)
            {
                if (optionid == 0)
                {
                    level = 0;
                    game.maxEnemy = 2;
                }
                if (optionid == 1)
                {
                    if (delaylevel > 0)
                    {
                        delaylevel--;
                        SetSpeed();
                    }
                }
                if (optionid == 2)
                {
                    game.mapMode = 0;
                }
            }
            if (key == KEY_RIGHT)
            {
                if (optionid == 0)
                {
                    level = 1;
                    game.maxEnemy = 3;
                }
                if (optionid == 1)
                {
                    if (delaylevel < 7)
                    {
                        delaylevel++;
                        SetSpeed();
                    }
                }
                if (optionid == 2)
                {
                    if (ext_roundmax != 255)
                    {
                        game.mapMode = 1;
                    }
                }
            }
            if (key == KEY_UP)
            {
                if (optionid > 0)
                {
                    optionid--;
                }
            }
            if (key == KEY_DOWN)
            {
                if (optionid < 2)
                {
                    optionid++;
                }
            }
            if (key == 27 || key == KEY_SHOOT || key == KEY_SHOOT2)
            {
                HideMenu(-1);
                SaveConfig();
                goto MAIN_MENU;
            }
        }
    }
    ///////游戏的设定
    if (select == 3)
    {
        HideMenu(0);
        DrawBgBorder(0);
    #if LCD_W==128 && LCD_H==128
        TextOut(10, Y0+20, "     炸弹超人", 1);
        TextOut(10, Y0+34, "  电脑蛙蛙的又一", 1);
        TextOut(10, Y0+48, "力作! 移植于FC的", 1);
        TextOut(10, Y0+62, "同名作品,敬请期待!", 1);
        TextOut(10, Y0+76, "挑战Lava速度极限,", 1);
        TextOut(10, Y0+90, "敬请期待!", 1);
    #else
        TextOut(8, Y0+20, "        炸弹超人", 1);
        TextOut(8, Y0+34, "  电脑蛙蛙的又一力作!", 1);
        TextOut(8, Y0+48, "移植于FC的同名作品,挑战", 1);
        TextOut(8, Y0+62, "Lava的速度极限,敬请期待!", 1);
    #endif
        Refresh();
        getchar();
    #if LCD_W==128 && LCD_H==128
        ClearScreen();
        WriteBlock(0, LCD_H-80>>1, 160, 80, 1, load_bmp_bomman());
    #else
        WriteBlock(0, Y0+0, 160, 80, 1, load_bmp_bomman());
    #endif
        Refresh();
        getchar();
        load_bmp_main();
        goto MAIN_MENU;
    }
    if (select == 4)
    {
        HideMenu(0);
        DrawBgBorder(0);
        y = Y0+20;
    #if LCD_W==128 && LCD_H==128
        TextOut(10, Y0+20, "将军, 欢迎指挥这场", 1);
        TextOut(10, Y0+34, "战斗! 您将指挥我们", 1);
        TextOut(10, Y0+48, "最强的坦克[天启]号", 1);
        TextOut(10, Y0+62, "捍卫我们的领土.", 1);
        TextOut(10, Y0+76, "下面是特工所得到的", 1);
        TextOut(10, Y0+90, "情报!", 1);
    #else
        TextOut(8, Y0+20, "将军，欢迎您指挥这场战斗", 1);
        TextOut(8, Y0+34, "您将指挥我们最强的坦克", 1);
        TextOut(8, Y0+48, "[天启]号捍卫我们的领土", 1);
        TextOut(8, Y0+62, "下面是特工所得到的情报!", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        DrawBgBorder(0);
        WriteBlock(22, Y0+22, 8, 8, 1, bmp_player(0));
        TextOut(32, Y0+20, " 如何控制坦克", 1);
    #if LCD_W==128 && LCD_H==128
        TextOut(10, Y0+34, "通过键盘上的方向键", 1);
        TextOut(10, Y0+48, "可以控制坦克向四周", 1);
        TextOut(10, Y0+62, "行走,", 1);
        TextOut(10, Y0+76, "[Z]键控制坦克开火!", 1);
    #else
        TextOut(8, Y0+34, "通过键盘上的方向键可以", 1);
        TextOut(8, Y0+48, "控制坦克向四周行走,[Z]", 1);
        TextOut(8, Y0+62, "键控制坦克开火!", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        DrawBgBorder(0);
        WriteBlock(22, Y0+22, 8, 8, 1, bmp_item(0));
        TextOut(32, Y0+20, " 基地能量护盾", 1);
    #if LCD_W==128 && LCD_H==128
        TextOut(10, Y0+34, "该援助可以让我方的", 1);
        TextOut(10, Y0+48, "基地在一定的时间范", 1);
        TextOut(10, Y0+62, "围内受到最强的无敌", 1);
        TextOut(10, Y0+76, "保护!", 1);
    #else
        TextOut(8, Y0+34, "该援助可以让我方的基地", 1);
        TextOut(8, Y0+48, "在一定的时间范围内受到", 1);
        TextOut(8, Y0+62, "最强的无敌保护!", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        DrawBgBorder(0);
        WriteBlock(22, Y0+22, 8, 8, 1, bmp_item(1));
    #if LCD_W==128 && LCD_H==128
        TextOut(34, Y0+20, " 核弹攻击", 1);
        TextOut(10, Y0+34, "我方的核武器攻击可", 1);
        TextOut(10, Y0+48, "以让敌方投入到战场", 1);
        TextOut(10, Y0+62, "的所有作战单位受到", 1);
        TextOut(10, Y0+76, "毁灭性的打击!", 1);
    #else
        TextOut(32, Y0+20, "    核弹攻击", 1);
        TextOut(8, Y0+34, "我方的核武器攻击可以让敌", 1);
        TextOut(8, Y0+48, "方投入到战场的所有作战单", 1);
        TextOut(8, Y0+62, "位受到毁灭性的打击!", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        DrawBgBorder(0);
        WriteBlock(22, Y0+22, 8, 8, 1, bmp_item(2));
    #if LCD_W==128 && LCD_H==128
        TextOut(34, Y0+20, " 新型装备", 1);
        TextOut(10, Y0+34, "我方的坦克可以通过", 1);
        TextOut(10, Y0+48, "装备新型的武器, 最", 1);
        TextOut(10, Y0+62, "大限度的提高子弹的", 1);
        TextOut(10, Y0+76, "穿透和攻击能力!", 1);
    #else
        TextOut(32, Y0+20, "    新型装备", 1);
        TextOut(8, Y0+34, "我方坦克可以通过装备新型", 1);
        TextOut(8, Y0+48, "的武器最大限度的提高子弹", 1);
        TextOut(8, Y0+62, "的穿透和攻击能力!", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        DrawBgBorder(0);
        WriteBlock(22, Y0+22, 8, 8, 1, bmp_item(3));
    #if LCD_W==128 && LCD_H==128
        TextOut(34, Y0+20, " 无敌护盾", 1);
        TextOut(10, Y0+34, "无敌护盾可以让我方", 1);
        TextOut(10, Y0+48, "坦克在一定的时间内", 1);
        TextOut(10, Y0+62, "具有超强装甲, 可以", 1);
        TextOut(10, Y0+76, "完全抵御敌人的任何", 1);
        TextOut(10, Y0+90, "攻击", 1);
    #else
        TextOut(32, Y0+20, "    无敌护盾", 1);
        TextOut(8, Y0+34, "无敌护盾可以让我方坦克在", 1);
        TextOut(8, Y0+48, "一定的时间内具有超强装甲", 1);
        TextOut(8, Y0+62, "可完全抵御敌人的任何攻击", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        DrawBgBorder(0);
        WriteBlock(22, Y0+22, 8, 8, 1, bmp_item(4));
    #if LCD_W==128 && LCD_H==128
        TextOut(34, Y0+20, " 后方支援", 1);
        TextOut(10, Y0+34, "基地再增派一辆优秀", 1);
        TextOut(10, Y0+48, "的天启投入到整场战", 1);
        TextOut(10, Y0+62, "斗当中. 给予敌人最", 1);
        TextOut(10, Y0+76, "强大的攻击!", 1);
    #else
        TextOut(32, Y0+20, "    后方支援", 1);
        TextOut(8, Y0+34, "基地再增派一辆优秀的天启", 1);
        TextOut(8, Y0+48, "投入到整场战斗当中.", 1);
        TextOut(8, Y0+62, "给予敌人最强大的攻击!", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        DrawBgBorder(0);
        WriteBlock(22, Y0+22, 8, 8, 1, bmp_item(5));
    #if LCD_W==128 && LCD_H==128
        TextOut(34, Y0+20, " 时空静止器", 1);
        TextOut(10, Y0+34, "让时间短时间内静止", 1);
        TextOut(10, Y0+48, "在此期间我方的坦克", 1);
        TextOut(10, Y0+62, "可以对敌方的坦克进", 1);
        TextOut(10, Y0+76, "行有效的打击!", 1);
    #else
        TextOut(32, Y0+20, "    时空静止器", 1);
        TextOut(8, Y0+34, "让时间有短时间的静止,在", 1);
        TextOut(8, Y0+48, "此期间我方的坦克可以对敌", 1);
        TextOut(8, Y0+62, "方的坦克进行有效的打击!", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        DrawBgBorder(0);
        WriteBlock(22, Y0+22, 8, 8, 1, bmp_enemy(0,0));
    #if LCD_W==128 && LCD_H==128
        TextOut(34, Y0+20, " 天鹰坦克", 1);
        TextOut(10, Y0+34, "此敌方坦克速度一般", 1);
        TextOut(10, Y0+48, "但是它炮火射击频率", 1);
        TextOut(10, Y0+62, "相当惊人, 对建筑物", 1);
        TextOut(10, Y0+76, "有很强的破坏性!", 1);
    #else
        TextOut(32, Y0+20, "    天鹰坦克", 1);
        TextOut(8, Y0+34, "此敌方坦克速度一般,但是", 1);
        TextOut(8, Y0+48, "他的炮火射击频率相当惊人", 1);
        TextOut(8, Y0+62, "对建筑物有很强的破坏性!", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        DrawBgBorder(0);
        WriteBlock(22, Y0+22, 8, 8, 1, bmp_enemy(1,0));
    #if LCD_W==128 && LCD_H==128
        TextOut(34, Y0+20, " 沙漠银狐", 1);
        TextOut(10, Y0+34, "此敌方坦克是以移动", 1);
        TextOut(10, Y0+48, "速度快著称, 他惊人", 1);
        TextOut(10, Y0+62, "的移动速度会对我方", 1);
        TextOut(10, Y0+76, "造成较大的威胁!", 1);
    #else
        TextOut(32, Y0+20, "    沙漠银狐", 1);
        TextOut(8, Y0+34, "此敌方坦克是以移动速度快", 1);
        TextOut(8, Y0+48, "著称,他惊人的移动速度会", 1);
        TextOut(8, Y0+62, "对我方造成较大的威胁!", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        DrawBgBorder(0);
        WriteBlock(22, Y0+22, 8, 8, 1, bmp_enemy(2,0));
    #if LCD_W==128 && LCD_H==128
        TextOut(34, Y0+20, " 精英卫队", 1);
        TextOut(10, Y0+34, "此敌方坦克无论速度", 1);
        TextOut(10, Y0+48, "还是射击能力都相当", 1);
        TextOut(10, Y0+62, "均衡. 是敌方得意的", 1);
        TextOut(10, Y0+76, "进攻单位!", 1);
    #else
        TextOut(32, Y0+20, "    精英卫队", 1);
        TextOut(8, Y0+34, "此敌方坦克无论是速度还", 1);
        TextOut(8, Y0+48, "是射击能力上都相当均衡", 1);
        TextOut(8, Y0+62, "是敌方得意的进攻单位!", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        DrawBgBorder(0);
    #if LCD_W==128 && LCD_H==128
        TextOut(10, Y0+20, "将军你可以在游戏里", 1);
        TextOut(10, Y0+34, "[P]键进行暂停,", 1);
        TextOut(10, Y0+48, "[S]键进行保存,", 1);
        TextOut(10, Y0+62, "[R]键读取保存状态.", 1);
        TextOut(10, Y0+76, "     祝你好运!", 1);
    #else
        TextOut(8, Y0+20, "将军你可以在游戏里面通过", 1);
        TextOut(8, Y0+34, "P键进行暂停,通过S键保存", 1);
        TextOut(8, Y0+48, "R键可读取保存的战役场景", 1);
        TextOut(8, Y0+62, "        祝你好运!", 1);
    #endif
        Refresh();
        if (getchar() == 27)
        {
            goto MAIN_MENU;
        }

        goto MAIN_MENU;
    }
    // 新开游戏
    if (select == 0)
    {
        game.maxEnemy = level + 2;// 2 or 3
        if (RoundFirst() == -1)
        {
            goto newgame;
        }
        HideMenu(2);
        NextRound();
    }
    // 读档游戏
    if (select == 2)
    {
        HideMenu(0);
        if (GameLoad(0) == -1)
        {
            goto newgame;
        }
        Wait_ReleaseKey();
        //
        DrawSence(0);
    }
    //
    // gamestart 游戏主循环
    //
    for (;;)
    {
        ms0 = Getms();
        if (game.passDelay > 0)
        {
            if (--game.passDelay == 0)
            {
                if (RoundPass() == 0)
                {
                    NextRound();
                }
                else
                {
                    goto newgame;
                }
            }
        }

        if (game.pauseTime > 0)
        {
            game.pauseTime--;
        }
        if (game.baseTime > 0)
        {
            if (--game.baseTime == 0)
            {
                sence(base_y  , base_x-1) = 3;
                sence(base_y-1, base_x-1) = 3;
                sence(base_y-1, base_x  ) = 3;
                sence(base_y-1, base_x+1) = 3;
                sence(base_y  , base_x+1) = 3;
                WriteBlock((base_x-1)*8, (base_y  )*8, 8, 8, 1, bmp_tile(3));
                WriteBlock((base_x-1)*8, (base_y-1)*8, 8, 8, 1, bmp_tile(3));
                WriteBlock((base_x  )*8, (base_y-1)*8, 8, 8, 1, bmp_tile(3));
                WriteBlock((base_x+1)*8, (base_y-1)*8, 8, 8, 1, bmp_tile(3));
                WriteBlock((base_x+1)*8, (base_y  )*8, 8, 8, 1, bmp_tile(3));
            }
        }

        //敌人子弹射击
        for (i = 0; i < ENEMY_SHOOT; i++)
        {
            if (eg[i].state != 0)
            {
                eg[i].sleep = eg[i].sleep + 1;
                if (eg[i].sleep == 2)
                {
                    eg[i].sleep = 0;
                    if (GunHitBlock(eg[i].x, eg[i].y, i, 0, eg[i].arrow) == 0)
                    {
                        DrawBlank(eg[i].x, eg[i].y);
                        eg[i].x = eg[i].x + eg[i].xspeed;
                        eg[i].y = eg[i].y + eg[i].yspeed;
                        if (GunHitBlock(eg[i].x, eg[i].y, i, 0, eg[i].arrow) == 0)
                        {
                            WriteBlock(eg[i].x, eg[i].y, 8, 8, 0x03, bmp_gun(eg[i].arrow>>1));
                        }
                    }
                }
                //if (eg[i].x >= pg.x - 8 && eg[i].x <= pg.x + 8 && eg[i].y >= pg.y - 8 && eg[i].y <= pg.y + 8 && pg.state != 0)
                if (pg.state != 0)
                {
                    if (pg.x >= eg[i].x - 4 && pg.x <= eg[i].x + 4)
                    if (pg.y >= eg[i].y - 4 && pg.y <= eg[i].y + 4)
                    {// 敌我子弹抵消
                        pg.state = 0;
                        eg[i].state = 0;
                        DrawBlank(pg.x, pg.y);
                        SetBomb(eg[i].x, eg[i].y);
                        if (lava_ver >= 3) System_SndPlay(2, "/Sound/tank/5_gun2.wav"); //子弹消失声
                    }
                }

                if (game.superTime == 0 && game.deadDelay == 0)
                {
                    if (eg[i].x > game.px - 6 && eg[i].x < game.px + 6 && eg[i].y > game.py - 6 && eg[i].y < game.py + 6)
                    {
                        SetBomb(game.px, game.py);
                        game.pGun = 1;
                        
                        if (game.pLife >  0)
                        {
                            game.pLife--;
                            SetPlayer();
                            DrawInfo();
                        }
                        else
                        {
                            game.deadDelay = SHOW_DEAD_TIME;
                        }
                        if (lava_ver >= 3) System_SndPlay(2, "/Sound/tank/6_gun3.wav"); //爆炸声
                    }
                }
            }
        }

        //敌人子弹射击

        //PlayerWeapon

        if (pg.state != 0)
        {
            DrawBlank(pg.x, pg.y);
            pg.x = pg.x + pg.xspeed;
            pg.y = pg.y + pg.yspeed;

            if (GunHitBlock(pg.x, pg.y, i, 1, pg.arrow) == 0)
            {
                WriteBlock(pg.x, pg.y, 8, 8, 0x03, bmp_gun(pg.arrow>>1));
            }
        }

        ////////////////////
        if (item.state == 1)
        {
            if (item.time % 6 < 3)
            {
                WriteBlock(item.x, item.y, 8, 8, 1, bmp_item(item.style));
            }
            else
            {
                DrawBlank(item.x, item.y);
            }
            if (--item.time == 0)
            {
                item.state = 0;
                DrawBlank(item.x, item.y);
            }
        }

        ////////////爆炸的部分
        for (i = 0; i < BOMB_MAX; i++)
        {
            if (bomb[i].state != 0)
            {
                if (bomb[i].id < 5)
                {
                    WriteBlock(bomb[i].x, bomb[i].y, 8, 8, 1, gif_bomb(bomb[i].id));
                    bomb[i].id = bomb[i].id + 1;
                }
                else
                {
                    DrawBlank(bomb[i].x, bomb[i].y);
                    bomb[i].state = 0;
                }
            }
        }

        ///////////爆炸的部分
        //游戏者的控制部分/////////////////////////////////////////////
        last_key = key;
        key = CheckKey(128);

        if (game.deadDelay > 0)
        {
            key = 0;
            if (--game.deadDelay == 0)
            {
                GameOver();
                goto newgame;
            }
        }
        if (game.deadDelay == 0)
        {
            DrawBlank(game.px, game.py);
        }
        if (((game.px | game.py) & 7) == 0)
        {
            if (CheckKey(KEY_SHOOT) || CheckKey(KEY_SHOOT2) || CheckKey('z'))
            {
                PlayerShoot();
            }
        }
        if (key == KEY_SAVE || key == 's')
        {
            GameSave();
            Wait_ReleaseKey();
        }
        if (key == KEY_READ || key == 'r')
        {
            if (GameLoad(1) == 0)
            {
                DrawSence(0);
            }
            Wait_ReleaseKey();
        }
        if (!last_key)
        {
            if (key == 'k')
            {
                if (volume > 0)
                {
                    volume--;
                    System_SndSetVolume(volume);
                }
            }
            if (key == 'l')
            {
                if (volume < 15)
                {
                    volume++;
                    System_SndSetVolume(volume);
                }
            }
            if (key == 'n')
            {
                if (++game.curRound > game.maxRound)
                {
                    game.curRound = 0;
                }
                NextRound();
            }
        }
        //
        //if (lava_ver >= 2) PlayCheckStop();
        _switch(lava_ver - 1);
        goto LAVA1;
        goto LAVA2;
        LAVA2:
        PlayCheckStop();
        LAVA1:
        if (key != KEY_UP && key != KEY_DOWN && key != KEY_RIGHT && key != KEY_LEFT)
        {
            arrowsleep = 0;
            if (play_bgm != 1 && lava_ver >= 3)
            {
                if (System_SndPlay(0|0x80, "/Sound/tank/2_bgm1.wav"))   //0x80:循环播放参数
                {
                    play_bgm = 1;
                }
            }
        }
        else
        {
            if (play_bgm != 2 && lava_ver >= 3)
            {
                if (System_SndPlay(0|0x80, "/Sound/tank/3_bgm2.wav"))   //0x80:循环播放参数
                {
                    play_bgm = 2;
                }
            }
        }
        if (game.pMove == 0)
        {
            if (key == KEY_UP)
            {
                if (game.pState == 0)
                {
                    if (arrowsleep > 0)
                    {
                        arrowsleep--;
                    }
                    else if (CheckBlock(game.px, game.py, 0, -MoveSpeed, 1, 0) == 0)
                    {
                        game.pMove = 1;
                    }
                }
                else
                {
                    arrowsleep = 1;
                    game.pState = 0;
                }
            }
            if (key == KEY_DOWN)
            {
                if (game.pState == 1)
                {
                    if (arrowsleep > 0)
                    {
                        arrowsleep--;
                    }
                    else if (CheckBlock(game.px, game.py, 0, MoveSpeed, 1, 0) == 0)
                    {
                        game.pMove = 1;
                    }
                }
                else
                {
                    arrowsleep = 1;
                    game.pState = 1;
                }
            }
            if (key == KEY_LEFT)
            {
                if (game.pState == 2)
                {
                    if (arrowsleep > 0)
                    {
                        arrowsleep--;
                    }
                    else if (CheckBlock(game.px, game.py, -MoveSpeed, 0, 1, 0) == 0)
                    {
                        game.pMove = 1;
                    }
                }
                else
                {
                    arrowsleep = 1;
                    game.pState = 2;
                }
            }
            if (key == KEY_RIGHT)
            {
                if (game.pState == 3)
                {
                    if (arrowsleep > 0)
                    {
                        arrowsleep--;
                    }
                    else if (CheckBlock(game.px, game.py, MoveSpeed, 0, 1, 0) == 0)
                    {
                        game.pMove = 1;
                    }
                }
                else
                {
                    arrowsleep = 1;
                    game.pState = 3;
                }
            }
            if (key == KEY_ESC)
            {
                if (GameEsc() == 0)
                {
                    goto newgame;
                }
            }
            if (key == KEY_PAUSE || key == 'p')
            {
                GamePause();
            }
        }
        else
        {
            if (game.pState == 0)
            {
                game.py = game.py - MoveSpeed;
            }
            if (game.pState == 1)
            {
                game.py = game.py + MoveSpeed;
            }
            if (game.pState == 2)
            {
                game.px = game.px - MoveSpeed;
            }
            if (game.pState == 3)
            {
                game.px = game.px + MoveSpeed;
            }
            if (((game.px | game.py) & 7) == 0)
            {
                game.pMove = 0;
            }
        }

        if (game.px > item.x - 8 && game.px < item.x + 8 && game.py > item.y - 8 && game.py < item.y + 8 && item.state == 1)
        {
            DrawBlank(item.x, item.y);
            item.state = 0;
            // 基地加固
            if (item.style == 0)
            {
                game.baseTime = BASE_TIME;
                sence(base_y  , base_x-1) = 4;
                sence(base_y-1, base_x-1) = 4;
                sence(base_y-1, base_x  ) = 4;
                sence(base_y-1, base_x+1) = 4;
                sence(base_y  , base_x+1) = 4;
                WriteBlock((base_x-1)*8, (base_y  )*8, 8, 8, 1, bmp_tile(4));
                WriteBlock((base_x-1)*8, (base_y-1)*8, 8, 8, 1, bmp_tile(4));
                WriteBlock((base_x  )*8, (base_y-1)*8, 8, 8, 1, bmp_tile(4));
                WriteBlock((base_x+1)*8, (base_y-1)*8, 8, 8, 1, bmp_tile(4));
                WriteBlock((base_x+1)*8, (base_y  )*8, 8, 8, 1, bmp_tile(4));
            }

            // 敌人全爆
            if (item.style == 1)
            {
                for (i = 0; i < game.maxEnemy; i++)
                {
                    if (en[i].state != 0)
                    {
                        en[i].state = 0;
                        SetBomb(en[i].x, en[i].y);
                        CheckEnemy();
                    }
                }
                if (lava_ver >= 3) System_SndPlay(2, "/Sound/tank/6_gun3.wav"); //爆炸声
            }
            // 枪升级
            if (item.style == 2)
            {
                if (game.pGun < 3)
                {
                    game.pGun++;
                }
            }
            // 短时无敌
            if (item.style == 3)
            {
                game.superTime = SUPER_TIME;
            }
            // 已方加命
            if (item.style == 4)
            {
                if (game.pLife < 9)
                {
                    game.pLife++;
                    DrawInfo();
                }
            }
            // 敌人冻结
            if (item.style == 5)
            {
                game.pauseTime = PAUSE_TIME;
            }
        }

        if (game.deadDelay == 0)
        {
            WriteBlock(game.px, game.py, 8, 8, 0x03, bmp_player(game.pState));
        }
        if (game.superTime > 0)
        {
            if ((--game.superTime & 3) < 2)
            {
                Rectangle(game.px, game.py, game.px + 7, game.py + 7, 1);
            }
        }
        //游戏者的控制部分/////////////////////////////////////////////

        //敌人部分/////////////////////////////////////////////////////
        for (i = 0; i < game.maxEnemy; i++)
        {
            //敌人全部循环
            if (en[i].state == 0 && en[i].showtime > 0)
            {
                if (--en[i].showtime == 0)
                {
                    DrawInfo();
                }
                if (en[i].showtime < SHOW_TIME*3/5)
                {
                    WriteBlock(en[i].x, en[i].y, 8, 8, 1, gif_show(en[i].showtime & 1));
                }
                if (en[i].showtime == 0)
                {
                    en[i].state = en[i].life;
                }
            }
            //敌人是活动状态
            if (en[i].state != 0)
            {
                DrawBlank(en[i].x, en[i].y);
                if (en[i].style == 2)
                {
                    en[i].sleep = en[i].sleep ^ 0xff;
                }
                eblock = CheckBlock(en[i].x, en[i].y, en[i].xspeed & en[i].sleep, en[i].yspeed & en[i].sleep, 0, i);

                if (((en[i].x | en[i].y) & 7) == 0)
                {
                    if (eblock == 20 || rand() % en[i].earrrnd == 0)
                    {
                        SetEnemyArrow(i);
                    }
                    EnemyShoot(en[i].x, en[i].y, en[i].arrow);
                }
                if (eblock > 0)
                {
                    SetEnemyArrow(i);
                }

                //绘制敌人/////////////////////////////////////////////////
                WriteBlock(en[i].x, en[i].y, 8, 8, 0x03, bmp_enemy(en[i].style,en[i].arrow));

                if (pg.state != 0)
                {
                    if (en[i].x > pg.x - 7 && en[i].x < pg.x + 7 && en[i].y > pg.y - 7 && en[i].y < pg.y + 7)
                    {
                        pg.state = 0;
                        DrawBlank(pg.x, pg.y);
                        if (en[i].state > game.pGun)
                        {
                            en[i].state = en[i].state - game.pGun;
                            if (lava_ver >= 3) System_SndPlay(2, "/Sound/tank/8_gun4.wav"); //子弹叮声
                        }
                        else
                        {
                            en[i].state = 0;
                            SetBomb(en[i].x, en[i].y);
                            SetItem(en[i].x, en[i].y);
                            CheckEnemy();
                            if (lava_ver >= 3) System_SndPlay(2, "/Sound/tank/6_gun3.wav"); //爆炸声
                        }
                    }
                }
                //绘制敌人///////////////////////////////////////////
            } //敌人是活动状态
        } //敌人全部循环
        //敌人部分/////////////////////////////////////////////////////

        Refresh();
        //  Line(144,0,144,79,2);
        if (delaytime >= 4)
        {
        #ifdef USE_C_COMPILER
            Delay(delaytime);
        #else
            SyncDelay(delaytime);
        #endif
        }
    }
}
