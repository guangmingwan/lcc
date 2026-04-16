#ifdef USE_TI89
    #include "Lava.h"
    #define Y0          10
#else
    #define Y0          0
    #define LCD_W       160
    #define LCD_H       80
#width LCD_W
#height LCD_H
#endif

#if LCD_W == 160 && LCD_H == 80
#define USE_LAVA1
#endif

//赤色要塞
#define MOVE_PIXEL  1
#define LCD_WB      ((LCD_W+7)/8)
#define TILE_W      10
#define TILE_H      10
#define TILE_WB     ((TILE_W+7)/8)
#define WIN_W       ((LCD_W+7) / TILE_W)
#define WIN_H       ((LCD_H+7) / TILE_H)
#define KEY_UP      20
#define KEY_DOWN    21
#define KEY_RIGHT   22
#define KEY_LEFT    23
#ifdef USE_TI89
#define KEY_SHOOT   28
#define KEY_BOMB    29
#define KEY_ESC     27
#else
#define KEY_SHOOT   13
#define KEY_BOMB    27
#define KEY_ESC     28
#endif

#define WALK_UP     0x01
#define WALK_RIGHT  0x02
#define WALK_DOWN   0x04
#define WALK_LEFT   0x08
#define WALK_UL     (WALK_UP|WALK_LEFT)
#define WALK_UR     (WALK_UP|WALK_RIGHT)
#define WALK_DL     (WALK_DOWN|WALK_LEFT)
#define WALK_DR     (WALK_DOWN|WALK_RIGHT)
#define WALK_MASK   0x0f

#define DIR_UP      0
#define DIR_UL      1
#define DIR_LF      2
#define DIR_DL      3
#define DIR_DW      4
#define DIR_DR      5
#define DIR_RT      6
#define DIR_UR      7

char fp;
char jeeppic1[8][60]; //480
char jeeppic2[8][60]; //480
char fortpic1[8][60]; //480
char fortpic2[8][60]; //480
char tankpic1[8][60]; //480
char tankpic2[8][60]; //480
char grenadepic1[8][20]; //160
char grenadepic2[8][20]; //160
char grenadepic3[4][20]; //80
char grenadepic4[4][20]; //80
char explodepic1[3][60]; //180
char explodepic2[3][60]; //180
char enemypic1[4][2][20]; //160
char enemypic2[4][2][20]; //160
char powpic1[6][20];
char powpic2[6][20];
//char zoompic1[2][32 *29];
//char zoompic2[2][32 *29];
#ifdef  USE_LAVA1
char gbuf1[LCD_H];
char gbuf2[(LCD_W-8) * LCD_H / 8]; //gbuf1+gbuf2 = 1600
#else
char gbuf[LCD_W * LCD_H / 8]; //1600
#endif

#define MAP_H   180
#define MAP_W   32
char map[MAP_H][MAP_W]; //5760
char tile[156][20]; //3160
char bulletpic[4] =
{
    0x60, 0x90, 0x90, 0x60
};
int firedir[24][24] =
{
    //Block相对坐标的对应角度
    225, 227, 230, 233, 236, 239, 243, 247, 251, 255, 260, 265, 270, 274, 279, 284, 288, 292, 296, 300, 303, 306, 309, 312,
    222, 225, 227, 230, 233, 237, 241, 245, 250, 254, 259, 264, 270, 275, 280, 285, 289, 294, 298, 302, 306, 309, 312, 315,
    219, 222, 225, 228, 231, 235, 239, 243, 248, 253, 258, 264, 270, 275, 281, 286, 291, 296, 300, 304, 308, 311, 315, 317,
    216, 219, 221, 225, 228, 232, 236, 240, 246, 251, 257, 263, 270, 276, 282, 288, 293, 299, 303, 307, 311, 315, 318, 320,
    213, 216, 218, 221, 225, 228, 233, 237, 243, 249, 255, 262, 270, 277, 284, 290, 296, 302, 306, 311, 315, 318, 321, 323,
    210, 212, 214, 217, 221, 225, 229, 234, 240, 246, 254, 261, 270, 278, 285, 293, 299, 305, 310, 315, 318, 322, 325, 327,
    206, 208, 210, 213, 216, 220, 225, 230, 236, 243, 251, 260, 270, 279, 288, 296, 303, 309, 315, 319, 323, 326, 329, 331,
    202, 204, 206, 209, 212, 215, 219, 225, 231, 239, 248, 258, 270, 281, 291, 300, 308, 315, 320, 324, 327, 330, 333, 335,
    198, 199, 201, 203, 206, 209, 213, 218, 225, 233, 243, 255, 270, 284, 296, 306, 315, 321, 326, 330, 333, 336, 338, 340,
    194, 195, 196, 198, 200, 203, 206, 210, 216, 225, 236, 251, 270, 288, 303, 315, 323, 329, 333, 336, 339, 341, 343, 344,
    189, 190, 191, 192, 194, 195, 198, 201, 206, 213, 225, 243, 270, 296, 315, 326, 333, 338, 341, 344, 345, 347, 348, 349,
    184, 185, 185, 186, 187, 188, 189, 191, 194, 198, 206, 225, 270, 315, 333, 341, 345, 348, 350, 351, 352, 353, 354, 354,
    180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180, 180,  90,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
    175, 174, 174, 173, 172, 171, 170, 168, 165, 161, 153, 135,  90,  45,  26,  18,  14,  11,   9,   8,   7,   6,   5,   5,
    170, 169, 168, 167, 165, 164, 161, 158, 153, 146, 135, 116,  90,  63,  45,  33,  26,  21,  18,  15,  14,  12,  11,  10,
    165, 164, 163, 161, 159, 156, 153, 149, 143, 135, 123, 108,  90,  71,  56,  45,  36,  30,  26,  23,  20,  18,  16,  15,
    161, 160, 158, 156, 153, 150, 146, 141, 135, 126, 116, 104,  90,  75,  63,  53,  45,  38,  33,  29,  26,  23,  21,  19,
    157, 155, 153, 150, 147, 144, 140, 135, 128, 120, 111, 101,  90,  78,  68,  59,  51,  45,  39,  35,  32,  29,  26,  24,
    153, 151, 149, 146, 143, 139, 135, 129, 123, 116, 108,  99,  90,  80,  71,  63,  56,  50,  45,  40,  36,  33,  30,  28,
    149, 147, 145, 142, 138, 135, 130, 125, 119, 113, 105,  98,  90,  81,  74,  66,  60,  54,  49,  45,  41,  37,  34,  32,
    146, 143, 141, 138, 135, 131, 126, 122, 116, 110, 104,  97,  90,  82,  75,  69,  63,  57,  53,  48,  45,  41,  38,  36,
    143, 140, 138, 135, 131, 127, 123, 119, 113, 108, 102,  96,  90,  83,  77,  71,  66,  60,  56,  52,  48,  45,  41,  39,
    140, 137, 135, 131, 128, 124, 120, 116, 111, 106, 101,  95,  90,  84,  78,  73,  68,  63,  59,  55,  51,  48,  45,  42,
    137, 135, 132, 129, 126, 122, 118, 114, 109, 105, 100,  95,  90,  84,  79,  74,  70,  65,  61,  57,  53,  50,  47,  45
};
char fortdir[13][21] =
{
    //Block相对坐标的对应方向
    3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5,
    3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5,
    3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5, 5,
    2, 3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 5, 5, 5, 5, 5, 5, 5, 5, 6,
    2, 2, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 6,
    2, 2, 2, 2, 2, 2, 3, 2, 3, 3, 4, 5, 5, 6, 6, 6, 6, 6, 6, 6, 6,
    2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6,
    2, 2, 2, 2, 2, 2, 2, 2, 1, 1, 0, 7, 7, 6, 6, 6, 6, 6, 6, 6, 6,
    2, 2, 2, 2, 2, 1, 1, 1, 1, 0, 0, 0, 7, 7, 7, 7, 6, 6, 6, 6, 6,
    2, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 7, 7, 7, 7, 7, 7, 7, 7, 6,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 7, 7, 7, 7, 7, 7, 7, 7, 7,
    1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 7, 7, 7,
    1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 7, 7, 7, 7, 7, 7, 7
};
int fdbx[8] =
{
    0, 1, 1, 1, 0,  - 1,  - 1,  - 1
};
int fdby[8] =
{
     - 1,  - 1, 0, 1, 1, 1, 0,  - 1
};
//char unknow[20];
//char efireblk[40][20];//debug
char ifireblk[40][20];
//##########################
struct EBULLET
{
    char x;
    char y;
    char bl;
    int bs;
    int bc;
    int ox;
    int oy;
};
struct EBULLET ebullet[10];
char ebulnum;
//##########################
struct IBULLET
{
    char x;
    char y;
    char bl;
    int ox;
};
struct IBULLET ibullet[4];
char ibulnum;
//##########################
struct FORT
{
    char x;
    char y;
    char direction;
    char firetime;
    char befiring;
    int hp;
};
struct FORT fort[5];
char fortnum;
//##########################
struct GRENADE
{
    char x;
    char y;
    char gs;
    char gc;
    char gl;
    char gd;
    char on;
    int ox;
    int oy;
};
struct GRENADE grenade;
//##########################
struct EXPLODE
{
    char x;
    char y;
    int ox;
    int oy;
    char el;
};
struct EXPLODE explode[5];
char explnum;
//##########################
struct ROHOUSE
{
    char x;
    char y;
};
struct ROHOUSE rohouse[4];
char rohnum;
//##########################
struct HOUSE
{
    char x;
    char y;
    char pows;
    char t;
    char l;
};
struct HOUSE house[8];
char hnum;
//##########################
struct DOOR
{
    char x;
    char y;
};
struct DOOR door[2];
char doornum;
//##########################
struct ENEMY
{
    char x;
    char y;
    char t;
    int xl;
    int yl;
    char d;
    char l;
};
struct ENEMY enemy[10];
char enemynum;
//##########################
struct POW
{
    char x;
    char y;
    char num;
    char t;
    char l;
};
struct POW pow[4];
char pownum;
//##########################
struct ROMAN
{
    char x;
    char y;
    char l;
};
struct ROMAN roman[2];
char romannum;
//##########################
struct TANK
{
    char x;
    char y;
    int dx;
    int dy;
    char d;
    char l;
    char hp;
};
struct TANK tank[2];
char tanknum;
//##########################
//##########################
//##########################
//##########################
char jeepx, jeepy, jeepf, jeeprest, jeepscore, jeepr;
char jeepd;
/*
char j2gd[8] =
{
    6, 7, 0, 1, 2, 3, 4, 5
};*/
char mapx, mapy;
char rmapy, ry;
char mx, my, jeep_dx; // >=0, <TILE_W
char linecmd, linenow; //map min
char YMIN, YMAX;
char walk;
//########################
//#########脚本指令#######
#define REGEXPLODE		1		//x,y,ox,oy
#define REGFORT			2		//x,y
#define REGENEMY		3		//x,y,t
#define REGROHOUSE		4		//x,y
#define REGHOUSE		5		//x,y,t,pows(0:left,1:right)
#define REGZOOM			6		//
#define REGZOOMPLACE	7		//
#define REGDOOR			8		//x,y
#define REGTANK			9		//x,y,d

#define SETMAP			253		//mapx,mapy
#define SETYMIN			254		//YMIN
#define SETYMAX			255		//YMAX
//########################
char script[400] =
{
    //脚本
    SETMAP, 0, 164 - (LCD_H - 80) / TILE_H,
    SETYMAX, 168,
    REGFORT, 7, 154, 152,
    REGENEMY, 13, 164, 1,
    REGENEMY, 22, 164, 1,
    REGTANK, 13, 166, 4,
    0,  //164
    0, 0, 0, 0,  //160
    0, 0,
    SETYMAX, 162,
    REGROHOUSE, 20, 152,
    0,
    REGENEMY, 24, 156, 1,
    REGENEMY, 12, 155, 1,
    REGENEMY, 21, 155, 0, 0, 0, 0, 0,
    REGENEMY, 6, 151, 1, 0, 0, 0,  //150
    0,
    REGFORT, 12, 145, 0, 0, 0, 0, 0,
    REGENEMY, 17, 148, 1, 0, 0,
    REGENEMY, 8, 139, 1, 0, 0,  //140
    REGFORT, 6, 135,
    REGFORT, 16, 135,
    REGFORT, 22, 135,
    0, 0, 0, 0,
    REGENEMY, 7, 135, 1,
    REGENEMY, 20, 132, 0,
    REGENEMY, 23, 132, 0,
    0, 0, 0,
    REGDOOR, 21, 130,
    0, 0,
    REGENEMY, 22, 128, 1,
    0,  //130
    REGHOUSE, 12, 127, 1, 2,
    REGHOUSE, 26, 127, 0, 4,
    SETYMAX, 145,
    0,
    REGENEMY, 23, 127, 1,
    REGENEMY, 25, 126, 0,
    0,
    REGHOUSE, 18, 124, 1, 4,
    REGROHOUSE, 24, 123,
    0, 0, 0, 0,
    REGENEMY, 14, 121, 0,
    SETYMAX, 130,
    0, 0, 0, 0,  //120
    0,
    REGENEMY, 25, 117, 1,
    REGENEMY, 19, 115, 1,
    REGENEMY, 18, 111, 1,
    0,  //暂停在院子外
    0, 0, 0, 0, 0, 0, 0, 0,  //110
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  //100
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  //90
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  //80
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  //70
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  //60
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  //50
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  //40
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  //30
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  //20
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0,  //10
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0  //0
};
addr scriptp; //脚本指针
char move_pixel;
char draw_refresh;

//////
void draw_map(char type);
//////
//////
//////
void regtank(char x, char y, char d)
{
    if (tanknum < sizeof(tank)/sizeof(struct TANK))
    {
        tank[tanknum].x = x;
        tank[tanknum].y = y;
        tank[tanknum].d = d;
        tank[tanknum].dx =  - fdbx[d];
        tank[tanknum].dy = fdby[d];
        tank[tanknum].hp = 4;
        tank[tanknum++].l = 0;
    }
}

//////
void regroman(char x, char y)
{
    if (romannum < sizeof(roman)/sizeof(struct ROMAN))
    {
        roman[romannum].x = x;
        roman[romannum].y = y;
        roman[romannum++].l = 0;
    }
}

//////
void regpow(char x, char y, char t, char num)
{
    if (pownum < sizeof(pow)/sizeof(struct POW))
    {
        pow[pownum].x = x;
        pow[pownum].y = y;
        pow[pownum].t = t;
        pow[pownum].num = num;
        pow[pownum++].l = 0;
    }
}

//////
void regenemy(char x, char y, char t)
{
    if (enemynum < sizeof(enemy)/sizeof(struct ENEMY))
    {
        enemy[enemynum].x = x;
        enemy[enemynum].y = y;
        enemy[enemynum].d = 1;
        enemy[enemynum].t = t;
        enemy[enemynum].xl = 0;
        enemy[enemynum].yl = 0;
        enemy[enemynum++].l = 0;
    }
}

//////
void regdoor(char x, char y)
{
    if (doornum < sizeof(door)/sizeof(struct DOOR))
    {
        door[doornum].x = x;
        door[doornum++].y = y;
    }
}

//////
void regrohouse(char x, char y)
{
    if (rohnum < sizeof(rohouse)/sizeof(struct ROHOUSE))
    {
        rohouse[rohnum].x = x;
        rohouse[rohnum++].y = y;
    }
}

//////
void reghouse(char x, char y, char type, char pows)
{
    if (hnum < sizeof(house)/sizeof(struct HOUSE))
    {
        house[hnum].x = x;
        house[hnum].y = y;
        house[hnum].pows = pows;
        house[hnum++].t = type;
    }
}

//////
void regexplode(char x, char y, int ox, int oy)
{
    if (explnum < sizeof(explode)/sizeof(struct EXPLODE))
    {
        explode[explnum].x = x;
        explode[explnum].y = y;
        explode[explnum].ox = ox; //修正坐标
        explode[explnum].oy = oy;
        explode[explnum++].el = 0;
    }
}

//////
void regfort(char x, char y)
{
    if (fortnum < sizeof(fort)/sizeof(struct FORT))
    {
        fort[fortnum].x = x;
        fort[fortnum].y = y;
        fort[fortnum++].hp = 4;
    }
}

//////
void regebullet(char x, char y, int ox, int oy)
{
    int ___k;
    if (ebulnum < sizeof(ebullet)/sizeof(struct EBULLET))
    {
        ebullet[ebulnum].x = x;
        ebullet[ebulnum].y = y;
        ___k = firedir[(jeepy - y) + 12][(jeepx - x) + 12];
        ebullet[ebulnum].bs = Sin(___k);
        ebullet[ebulnum].bc = Cos(___k);
        ebullet[ebulnum].ox = ox;
        ebullet[ebulnum].oy = oy;
        ebullet[ebulnum++].bl = 0;
    }
}

//////
void regibullet()
{
    if (ibulnum < sizeof(ibullet)/sizeof(struct IBULLET))
    {
        ibullet[ibulnum].x = jeepx;
        ibullet[ibulnum].y = jeepy;
        ibullet[ibulnum].ox = jeep_dx;
        ibullet[ibulnum++].bl = 0;
    }
}

//////


//////

//////
void load_script()
{
    char p1, p2, p3, p4;
    char cmd;
    cmd =  *scriptp++;
    if (!cmd)
    {
        linecmd--;
        return;
    }
    if (cmd == REGEXPLODE)
    {
        p1 =  *scriptp++;
        p2 =  *scriptp++;
        p3 =  *scriptp++;
        p4 =  *scriptp++;
        regexplode(p1, p2, p3, p4);
    }
    else if (cmd == REGFORT)
    {
        p1 =  *scriptp++;
        p2 =  *scriptp++;
        regfort(p1, p2);
    }
    else if (cmd == REGENEMY)
    {
        p1 =  *scriptp++;
        p2 =  *scriptp++;
        p3 =  *scriptp++;
        regenemy(p1, p2, p3);
    }
    else if (cmd == REGROHOUSE)
    {
        p1 =  *scriptp++;
        p2 =  *scriptp++;
        regrohouse(p1, p2);
    }
    else if (cmd == REGHOUSE)
    {
        p1 =  *scriptp++;
        p2 =  *scriptp++;
        p3 =  *scriptp++;
        p4 =  *scriptp++;
        reghouse(p1, p2, p3, p4);
    }
    else if (cmd == REGZOOM)
    {

    }
    else if (cmd == REGZOOMPLACE)
    {

    }
    else if (cmd == REGDOOR)
    {
        p1 = *scriptp++;
        p2 = *scriptp++;
        regdoor(p1, p2);
    }
    else if (cmd == REGTANK)
    {
        p1 =  *scriptp++;
        p2 =  *scriptp++;
        p3 =  *scriptp++;
        regtank(p1, p2, p3);
    }
    else if (cmd == SETMAP)
    {
        mapx =  *scriptp++;
        mapy =  *scriptp++;
        jeep_dx = 0;
        mx = 0;
        my = 0;
        linenow = mapy;
        linecmd = mapy;
        jeepx = mapx + WIN_W/2;
        jeepy = mapy + WIN_H/2;
        draw_map(255);
    }
    else if (cmd == SETYMIN)
    {
        YMIN =  *scriptp++;
    }
    else if (cmd == SETYMAX)
    {
        YMAX =  *scriptp++;
    }
}

//////


//////
//////
void load_tank()
{
    char lp;
    int aa, bb;
    struct TANK _tank;

    for (lp = 0; lp < tanknum; lp++)
    {
        memcpy(&_tank, &tank[lp], sizeof(_tank));
        if (_tank.x < mapx || _tank.y < mapy || _tank.x > mapx + 15 || _tank.y > mapy + 15)//debug: mapy + 10
        {
            memcpy(&tank[lp], &tank[lp + 1], sizeof(struct TANK)*(--tanknum - lp));
            lp--;
            continue;
        }
        _tank.hp = _tank.hp - ifireblk[_tank.x - mapx][_tank.y - mapy];
        if (_tank.hp <= 0)
        {
            regexplode(_tank.x, _tank.y,  - 5,  - 5);
            memcpy(&tank[lp], &tank[lp + 1], sizeof(struct TANK)*(--tanknum - lp));
            lp--;
            continue;
        }
        aa = (_tank.x - mapx) *10 + _tank.l * _tank.dx - mx - 5;
        bb = (_tank.y - mapy) *10 + _tank.l * _tank.dy - my - 5;
        if (aa>-20 && aa<LCD_W-20 && bb>-20 && bb<LCD_H-20)
        {
            WriteBlock(aa, bb, 20, 20, 4, tankpic2[_tank.d]);
            WriteBlock(aa, bb, 20, 20, 3, tankpic1[_tank.d]);
        }
        if (_tank.l < 10)
        {
            _tank.l++;
        }
        else
        {
            _tank.x = _tank.x + _tank.dx;
            _tank.y = _tank.y + _tank.dy;
            _tank.l = 0;
            if (_tank.dx < 0)
            {
                if (_tank.y < jeepy)
                {
                    if (_tank.x < jeepx)
                    {
                        _tank.d--;
                    }
                    else
                    {
                        _tank.d++;
                    }
                }
                else if (_tank.y > jeepy)
                {
                    if (_tank.x < jeepx)
                    {
                        _tank.d++;
                    }
                    else
                    {
                        _tank.d--;
                    }
                }
                else
                {
                    _tank.d--;
                }
            }
            else if (_tank.dx > 0)
            {
                if (_tank.y > jeepy)
                {
                    _tank.d++;
                }
                else
                {
                    _tank.d--;
                }
            }
            else
            {
                if (_tank.dy < 0)
                {
                    if (_tank.x > jeepx)
                    {
                        _tank.d++;
                    }
                    else
                    {
                        _tank.d--;
                    }
                }
                else if (_tank.dy > 0)
                {
                    if (_tank.x < jeepx)
                    {
                        _tank.d++;
                    }
                    else
                    {
                        _tank.d--;
                    }
                }
            }
            if (_tank.d == 255)
            {
                _tank.d = 7;
            }
            if (_tank.d == 8)
            {
                _tank.d = 0;
            }
            _tank.dx =  - fdbx[_tank.d];
            _tank.dy = fdby[_tank.d];
            if (ebulnum < 20)
            {
                ebullet[ebulnum].x = _tank.x;
                ebullet[ebulnum].y = _tank.y;
                ebullet[ebulnum].bs = Sin(270-_tank.d * 45);
                ebullet[ebulnum].bc = Cos(270-_tank.d * 45);
                ebullet[ebulnum].ox = 5;
                ebullet[ebulnum].oy = 5;
                ebullet[ebulnum++].bl = 0;
            }
        }
        memcpy(&tank[lp], &_tank, sizeof(_tank));
    }
}

//////
void load_roman()
{
    char lp;
    int aa, bb;
    struct ROMAN _roman;

    for (lp = 0; lp < romannum; lp++)
    {
        memcpy(&_roman, &roman[lp], sizeof(_roman));
        if (_roman.y > mapy + 12)
        {
            memcpy(&roman[lp], &roman[lp + 1], sizeof(struct ROMAN)*(--romannum - lp));
            lp--;
            continue;
        }
        aa = (_roman.x - mapx) *10 - mx;
        bb = (_roman.y - mapy) *10 - my;
        if (_roman.l < 20)
        {
            bb = bb + _roman.l;
            if (aa>-10 && aa<LCD_W-10 && bb>-10 && bb<LCD_H-10)
            {
                WriteBlock(aa, bb, 10, 10, 4, powpic2[(_roman.l&1)+4]);
                WriteBlock(aa, bb, 10, 10, 3, powpic1[(_roman.l&1)+4]);
            }
        }
        else
        {
            bb = bb + 20;
            if (aa>-10 && aa<LCD_W-10 && bb>-10 && bb<LCD_H-10)
            {
                WriteBlock(aa, bb, 10, 10, 4, powpic2[_roman.l&1]);
                WriteBlock(aa, bb, 10, 10, 3, powpic1[_roman.l&1]);
            }
            if (_roman.l > 100)
            {
                _roman.l = 20;
            }
            if (((_roman.x == jeepx)) && (_roman.y <= jeepy) && (_roman.y + 3 >= jeepy))
            {
                _roman.l = 0;
                jeepf = 1;
                memcpy(&roman[lp], &roman[lp + 1], sizeof(struct ROMAN)*(--romannum - lp));
                lp--;
                continue; // debug add continue
            }
        }
        _roman.l++;
        memcpy(&roman[lp], &_roman, sizeof(_roman));
    }
}

//////
void load_pow()
{
    char lp;
    int aa, bb, cc;
    struct POW _pow;
    
    for (lp = 0; lp < pownum; lp++)
    {
        memcpy(&_pow, &pow[lp], sizeof(_pow));
        if (_pow.y > mapy + 12)
        {
            memcpy(&pow[lp], &pow[lp + 1], sizeof(struct POW)*(--pownum - lp));
            lp--;
            continue;
        }
        aa = (_pow.x - mapx) *10 - mx;
        bb = (_pow.y - mapy) *10 - my;
        if (_pow.t)
        {
            if (_pow.l < 20)
            {
                cc = aa + _pow.l;
                WriteBlock(cc, bb, 10, 10, 4, powpic2[(_pow.l&1)+2]);
                WriteBlock(cc, bb, 10, 10, 3, powpic1[(_pow.l&1)+2]);
            }
            else
            {
                cc = aa + 20;
                WriteBlock(cc, bb, 10, 10, 4, powpic2[_pow.l&1]);
                WriteBlock(cc, bb, 10, 10, 3, powpic1[_pow.l&1]);
                if (_pow.l > 100)
                {
                    _pow.l = 20;
                }
                if (((_pow.x <= jeepx) && (_pow.x + 3 >= jeepx)) && (_pow.y == jeepy))
                {
                    _pow.l = 0;
                    if (!(--_pow.num))
                    {
                        memcpy(&pow[lp], &pow[lp + 1], sizeof(struct POW)*(--pownum - lp));
                        lp--;
                        continue; //debug add continue;
                    }
                }
            }
            if (_pow.num > 1)
            {
                WriteBlock(aa, bb, 10, 10, 4, powpic2[_pow.l&1]);
                WriteBlock(aa, bb, 10, 10, 3, powpic1[_pow.l&1]);
            }
            _pow.l++;
        }
        else
        {
            if (_pow.l < 20)
            {
                cc = aa+20-_pow.l;
                WriteBlock(cc, bb, 10, 10, 4, powpic2[(_pow.l&1)+2]);
                WriteBlock(cc, bb, 10, 10, 3, powpic1[(_pow.l&1)+2]);
            }
            else
            {
                WriteBlock(aa, bb, 10, 10, 4, powpic2[_pow.l&1]);
                WriteBlock(aa, bb, 10, 10, 3, powpic1[_pow.l&1]);
                if (_pow.l > 100)
                {
                    _pow.l = 20;
                }
                if (((_pow.x - 1 <= jeepx) && (_pow.x + 2 >= jeepx)) && (_pow.y == jeepy))
                {
                    _pow.l = 0;
                    if (!(--_pow.num))
                    {
                        memcpy(&pow[lp], &pow[lp + 1], sizeof(struct POW)*(--pownum - lp));
                        lp--;
                        continue; //debug add continue;
                    }
                }
            }
            if (_pow.num > 1)
            {
                aa = aa+20;
                WriteBlock(aa, bb, 10, 10, 4, powpic2[_pow.l&1]);
                WriteBlock(aa, bb, 10, 10, 3, powpic1[_pow.l&1]);
            }
            _pow.l++;
        }
        memcpy(&pow[lp], &_pow, sizeof(_pow));
    }
}

//////
#define eup 0
#define edown 1
#define eleft 2
#define eright 3

void load_enemy()
{
    char lp;
    int aa, bb;
    struct ENEMY _enemy;

    for (lp = 0; lp < enemynum; lp++)
    {
        memcpy(&_enemy, &enemy[lp], sizeof(_enemy));
        if (_enemy.y < mapy || _enemy.x < mapx || _enemy.x > mapx + 16)
        {
            continue;
        }
        if (_enemy.y > mapy + 7)
        {
            if (_enemy.y > mapy + 13)
            {
                memcpy(&enemy[lp], &enemy[lp + 1], sizeof(struct ENEMY)*(--enemynum - lp));
                lp--;
            }
            continue;
        }
        aa = _enemy.x - mapx;
		bb = _enemy.y - mapy;
        if (ifireblk[aa][bb] || (_enemy.x == jeepx && _enemy.y == jeepy))
        {
            //他挂了
            memcpy(&enemy[lp], &enemy[lp + 1], sizeof(struct ENEMY)*(--enemynum - lp));
            lp--;
            continue; //debug add continue
        }
        aa = aa * 10 + _enemy.xl - mx;
        bb = bb * 10 + _enemy.yl - my;
        if (aa>-10 && aa<LCD_W-10 && bb>-10 && bb<LCD_H-10)
        {
            WriteBlock(aa, bb, 10, 10, 4, enemypic2[_enemy.d][_enemy.l&1]);
            WriteBlock(aa, bb, 10, 10, 3, enemypic1[_enemy.d][_enemy.l&1]);
        }
        if (_enemy.t)
        {
            //移动
            if (_enemy.l < 40)
            {
                if (_enemy.d == 0)
                {
                    if (--_enemy.yl < 0)
                    {
                        _enemy.yl = 9;
                        _enemy.y--;
                    }
                }
                else if (_enemy.d == 1)
                {
                    if (++_enemy.yl > 9)
                    {
                        _enemy.yl = 0;
                        _enemy.y++;
                    }
                }
                else if (_enemy.d == 2)
                {
                    if (--_enemy.xl < 0)
                    {
                        _enemy.xl = 9;
                        _enemy.x--;
                    }
                }
                else
                {
                    if (++_enemy.xl > 9)
                    {
                        _enemy.xl = 0;
                        _enemy.x++;
                    }
                }
                _enemy.l++;
                if (_enemy.l % 20 == 0)
                {
                    _enemy.d = rand() % 4;
                }
            }
            else if (_enemy.l > 39 && _enemy.l < 60)
            {
                if (jeepx > _enemy.x)
                {
                    if (jeepy > _enemy.y)
                    {
                        _enemy.d = 3;
                    }
                    else
                    {
                        _enemy.d = 1;
                    }
                }
                else
                {
                    if (jeepy > _enemy.y)
                    {
                        _enemy.d = 2;
                    }
                    else
                    {
                        _enemy.d = 0;
                    }
                }
                _enemy.l = _enemy.l + 2;
            }
            else
            {
                regebullet(_enemy.x, _enemy.y, 0, 0);
                _enemy.l = 0;
            }
        }
        else
        {
            _enemy.l = _enemy.l + 2;
            if (_enemy.l < 200)
            {
                if (jeepx > _enemy.x)
                {
                    if (jeepy > _enemy.y)
                    {
                        _enemy.d = 3;
                    }
                    else
                    {
                        _enemy.d = 0;
                    }
                }
                else
                {
                    if (jeepy > _enemy.y)
                    {
                        _enemy.d = 1;
                    }
                    else
                    {
                        _enemy.d = 2;
                    }
                }
                _enemy.l = _enemy.l + 2;
            }
            else
            {
                regebullet(_enemy.x, _enemy.y, 0, 0);
                _enemy.l = 0;
            }
        }
        memcpy(&enemy[lp], &_enemy, sizeof(_enemy));
    }
}

//////
void check_door()
{
    char lp, lp1, lp2;
    int aa, bb;
    struct DOOR _door;
    
    YMIN = 0;
    for (lp = 0; lp < doornum; lp++)
    {
        memcpy(&_door, &door[lp], sizeof(_door));
        if (_door.y < mapy || _door.y > mapy + 10 || _door.x < mapx || _door.x > mapx + 16)
        {
            continue;
        }
        aa = _door.x - mapx;
        bb = _door.y - mapy;
        YMIN = _door.y + 1;
        for (lp1 = 0; lp1 < 2; lp1++)
        {
            for (lp2 = 0; lp2 < 2; lp2++)
            {
                if (ifireblk[aa + lp2][bb + lp1] >= 4)
                {
                    regexplode(_door.x, _door.y, 0, 0);
                    //
                    map[_door.y][_door.x] = 101;
                    map[_door.y][_door.x + 1] = 102;
                    map[_door.y + 1][_door.x] = 113;
                    map[_door.y + 1][_door.x + 1] = 114;
                    draw_refresh = 1;
                    //
                    memcpy(&door[lp], &door[lp + 1], sizeof(struct DOOR)*(--doornum - lp));
                    grenade.on = 0;
                    return;
                }
            }
        }
    }
}

//////
void check_roh()
{
    char lp, lp1, lp2;
    int aa, bb;
    struct ROHOUSE _rohouse;

    for (lp = 0; lp < rohnum; lp++)
    {
        memcpy(&_rohouse, &rohouse[lp], sizeof(_rohouse));
        if (_rohouse.y < mapy || _rohouse.y > mapy + 10 || _rohouse.x < mapx || _rohouse.x > mapx + 16)
        {
            continue;
        }
        aa = _rohouse.x - mapx;
        bb = _rohouse.y - mapy;
        for (lp1 = 0; lp1 < 4; lp1++)
        {
            for (lp2 = 0; lp2 < 3; lp2++)
            {
                if (ifireblk[aa + lp2][bb + lp1] >= 4)
                {
                    regexplode(_rohouse.x + 1, _rohouse.y + 1, 0, 0);
                    regexplode(_rohouse.x + 1, _rohouse.y, 0, 0);
                    //
                    map[_rohouse.y][_rohouse.x + 1] = 87;
                    map[_rohouse.y][_rohouse.x + 2] = 88;
                    map[_rohouse.y + 1][_rohouse.x + 1] = 99;
                    map[_rohouse.y + 1][_rohouse.x + 2] = 100;
                    map[_rohouse.y + 2][_rohouse.x + 1] = 111;
                    map[_rohouse.y + 2][_rohouse.x + 2] = 112;
                    draw_refresh = 1;
                    //
                    regroman(_rohouse.x + 1, _rohouse.y + 1);
                    memcpy(&rohouse[lp], &rohouse[lp + 1], sizeof(struct ROHOUSE)*(--rohnum - lp));
                    grenade.on = 0;
                    return;
                }
            }
        }
    }
}

//////
void check_house()
{
    char lp, lp1, lp2;
    int aa, bb;
    struct HOUSE _house;

    for (lp = 0; lp < hnum; lp++)
    {
        memcpy(&_house, &house[lp], sizeof(_house));
        if (_house.y < mapy || _house.y > mapy + 10 || _house.x < mapx || _house.x > mapx + 16)
        {
            continue;
        }
        aa = _house.x - mapx;
        bb = _house.y - mapy;
        if (_house.t > 1)
        {
            aa = aa * 10 - mx;//debug
            if ((_house.l >> 1) & 1)
            {
                TextOut(aa, bb *10-my + 8, "HELP", 1);
            }
            house[lp].l = ++_house.l;
            if (_house.l >= 20)
            {
                if (_house.t & 1)
                {
                    regpow(_house.x + 1, _house.y + 1, _house.t - 2, _house.pows);
                }
                else
                {
                    regpow(_house.x - 1, _house.y + 1, _house.t - 2, _house.pows);
                }
                memcpy(&house[lp], &house[lp + 1], sizeof(struct HOUSE)*(--hnum - lp));
                lp--;
            }
        }
        else
        {
            for (lp1 = 0; lp1 < 3; lp1++)
            {
                for (lp2 = 0; lp2 < 3; lp2++)
                {
                    if (ifireblk[aa + lp2][bb + lp1] >= 4)
                    {
                        if (_house.t)
                        {
                            // 10, 11, 22, 23, 34, 35,
                            regexplode(_house.x + 1, _house.y + 1, 0, 0);
                            regexplode(_house.x + 1, _house.y, 0, 0);
                            map[_house.y][_house.x + 1] = 10;
                            map[_house.y][_house.x + 2] = 11;
                            map[_house.y + 1][_house.x + 1] = 22;
                            map[_house.y + 1][_house.x + 2] = 23;
                            map[_house.y + 2][_house.x + 1] = 34;
                            map[_house.y + 2][_house.x + 2] = 35;
                        }
                        else
                        {
                            // 45, 46, 57, 58, 69, 70,
                            regexplode(_house.x, _house.y + 1, 0, 0);
                            regexplode(_house.x, _house.y, 0, 0);
                            map[_house.y][_house.x] = 45;
                            map[_house.y][_house.x + 1] = 46;
                            map[_house.y + 1][_house.x] = 57;
                            map[_house.y + 1][_house.x + 1] = 58;
                            map[_house.y + 2][_house.x] = 69;
                            map[_house.y + 2][_house.x + 1] = 70;
                        }
                        draw_refresh = 1;
                        house[lp].l = 0;
                        house[lp].t = _house.t + 2;
                        grenade.on = 0;
                        return;
                    }
                }
            }
        }
    }
}

//////
void draw_explode()
{
    int aa, bb;
    char lp;
    struct EXPLODE _explode;

    for (lp = 0; lp < explnum; lp++)
    {
        memcpy(&_explode, &explode[lp], sizeof(_explode));
        aa = (_explode.x - mapx) *10 + _explode.ox - mx;
        bb = (_explode.y - mapy) *10 + _explode.oy - my;
        WriteBlock(aa, bb, 20, 20, 4, explodepic2[_explode.el>>1]);
        WriteBlock(aa, bb, 20, 20, 3, explodepic1[_explode.el>>1]);
        aa = _explode.x - mapx;
        bb = _explode.y - mapy;
        if (aa > 0 && bb > 0)
        {
            ifireblk[aa][bb] = 4;
            ifireblk[aa + 1][bb] = 4;
            ifireblk[aa][bb + 1] = 4;
            ifireblk[aa + 1][bb + 1] = 4;
        }
        if (++explode[lp].el >= 6)
        {
            memcpy(&explode[lp], &explode[lp + 1], sizeof(struct EXPLODE)*(--explnum - lp));
            lp--;
        }
    }
}

//  炮台
void load_fort()
{
    int aa, bb;
    char lp;
    struct FORT _fort;

    for (lp = 0; lp < fortnum; lp++)
    {
        memcpy(&_fort, &fort[lp], sizeof(_fort));
        if (_fort.y < mapy)//debug
        {
            continue;
        }
        if (_fort.x < mapx)
        {
            continue;
        }
        if (_fort.y > mapy + 7)
        {
            if (_fort.y > mapy + 15)
            {
                memcpy(&fort[lp], &fort[lp + 1], sizeof(struct FORT)*(--fortnum - lp));
                lp--;
            }
            continue;
        }
        if (_fort.x > mapx + 15)
        {
            continue;
        }
        if (_fort.y - mapy >= 0)
        {
            _fort.hp = _fort.hp - ifireblk[_fort.x - mapx][_fort.y - mapy];
        }
        if (_fort.hp <= 0)
        {
            regexplode(_fort.x, _fort.y, 0, 0);
            memcpy(&fort[lp], &fort[lp + 1], sizeof(struct FORT)*(--fortnum - lp));
            lp--;
            continue;
        }
        if (_fort.firetime % 10 == 0 && _fort.firetime < 30)
        {
            _fort.direction = fortdir[jeepy - _fort.y + 6][jeepx - _fort.x + 10];
            regebullet(_fort.x, _fort.y, 8, 8);
            _fort.befiring = 1;
        }
        if (_fort.firetime < 50)
        {
            _fort.firetime++;
        }
        else
        {
            _fort.firetime = 0;
        }
        aa = (_fort.x - mapx) *10 - mx;
        bb = (_fort.y - mapy) *10 - my;
        if (_fort.befiring)
        {
            _fort.befiring = 0;
            aa = aa + fdbx[_fort.direction];
            bb = bb + fdby[_fort.direction];
        }
        WriteBlock(aa, bb, 20, 20, 4, fortpic2[_fort.direction]);
        WriteBlock(aa, bb, 20, 20, 3, fortpic1[_fort.direction]);
        memcpy(&fort[lp], &_fort, sizeof(_fort));
    }
}

//  我方子弹
void draw_ibullet()
{
    char lp;
    int aa, bb;
    struct IBULLET _ibullet;

    for (lp = 0; lp < ibulnum; lp++)
    {
        memcpy(&_ibullet, &ibullet[lp], sizeof(_ibullet));
        aa = (_ibullet.x - mapx) *10 + _ibullet.ox - mx + 2;
        bb = (_ibullet.y - mapy) *10 - _ibullet.bl - my - 1;
        if (aa>-4 && aa<LCD_W-4 && bb>-4 && bb<LCD_H-4)
        {
            WriteBlock(aa, bb, 4, 4, 1, bulletpic);
        }
        if ((ibullet[lp].bl = _ibullet.bl + 8) > 40)
        {
            memcpy(&ibullet[lp], &ibullet[lp + 1], sizeof(struct IBULLET)*(--ibulnum - lp));
            lp--;
        }
        aa = _ibullet.x - mapx;
        bb = _ibullet.y - mapy - (_ibullet.bl) / 10;
        if (aa>=0 && bb>=0)
        {
            ifireblk[aa][bb] = 1;
        }
    }
}

//  敌人子弹
void draw_ebullet()
{
    char lp;
    int aa, bb;
    struct EBULLET _ebullet;

    for (lp = 0; lp < ebulnum; lp++)
    {
        memcpy(&_ebullet, &ebullet[lp], sizeof(_ebullet));
        aa = (_ebullet.x - mapx) *10 + _ebullet.bl * _ebullet.bc / 1024+_ebullet.ox - mx;
        bb = (_ebullet.y - mapy) *10 + _ebullet.bl * _ebullet.bs / 1024+_ebullet.oy - my;
        if (aa>-4 && aa<LCD_W-4 && bb>-4 && bb<LCD_H-4)
        {
            WriteBlock(aa, bb, 4, 4, 1, bulletpic);
        }
        if ((ebullet[lp].bl = _ebullet.bl + 2) > 50)
        {
            memcpy(&ebullet[lp], &ebullet[lp + 1], sizeof(struct EBULLET)*(--ebulnum - lp));
            lp--;
        }
        //efireblk[_bullet.x - mapx+2][_bullet.y - mapy] = 1;
    }
}

//  我方手榴弹
void draw_grenade()
{
    int aa, bb, cc;
    if (grenade.on)
    {
        if (jeepf)
        {
            if (grenade.on == 1)
            {
                aa = (grenade.x - mapx) *10-grenade.gl * fdbx[grenade.gd] + grenade.ox - mx + 2;
                bb = (grenade.y - mapy) *10+grenade.gl * fdby[grenade.gd] + grenade.oy - my - 5;
                WriteBlock(aa, bb, 10, 10, 4, grenadepic2[grenade.gd]);
                WriteBlock(aa, bb, 10, 10, 3, grenadepic1[grenade.gd]);
                //
                if (aa < 22 || aa > 152 || bb < 6 || bb > 79)
                {
                    grenade.on = 2;
                    regexplode((aa - 2) / 10+mapx, bb / 10+mapy, grenade.ox, grenade.oy);
                }
                if ((grenade.gd) & 1)
                {
                    if (grenade.gl > 24)
                    {
                        grenade.on = 2;
                        regexplode((aa - 2) / 10+mapx, bb / 10+mapy, grenade.ox, grenade.oy);
                    }
                }
                else
                {
                    if (grenade.gl > 32)
                    {
                        regexplode((aa - 2) / 10+mapx, bb / 10+mapy, grenade.ox, grenade.oy);
                        grenade.on = 2;
                    }
                }
                grenade.gl = grenade.gl + 6;
            }
            else if (grenade.on == 2)
            {
                if (grenade.gl > 60)
                {
                    grenade.on = 0;
                    return;
                }
                grenade.gl = grenade.gl + 6;
            }
        }
        else
        {
            if (grenade.on == 1)
            {
                if ((grenade.gd) & 1)
                {
                    if (grenade.gl > 6 && grenade.gl < 21)
                    {
                        cc = ((grenade.gl / 3) & 1) + 2;//fix
                    }
                    else
                    {
                        cc = ((grenade.gl / 3) & 1);
                    }
                }
                else
                {
                    if (grenade.gl > 9 && grenade.gl < 27)
                    {
                        cc = ((grenade.gl / 3) & 1) + 2;//fix
                    }
                    else
                    {
                        cc = ((grenade.gl / 3) & 1);
                    }
                }
                aa = (grenade.x - mapx) *10-grenade.gl * fdbx[grenade.gd] + grenade.ox - mx + 2;
                bb = (grenade.y - mapy) *10+grenade.gl * fdby[grenade.gd] + grenade.oy - my - 5;
                WriteBlock(aa, bb, 10, 10, 4, grenadepic4[cc]);
                WriteBlock(aa, bb, 10, 10, 3, grenadepic3[cc]);
                //
                if (aa < 24 || aa > 152 || bb < 6 || bb > 79)
                {
                    grenade.on = 2;
                    regexplode((aa - 2) / 10+mapx, bb / 10+mapy, grenade.ox, grenade.oy);
                }
                if ((grenade.gd) & 1)
                {
                    if (grenade.gl > 24)
                    {
                        grenade.on = 2;
                        regexplode((aa - 2) / 10+mapx, bb / 10+mapy, grenade.ox, grenade.oy);
                    }
                }
                else
                {
                    if (grenade.gl > 32)
                    {
                        regexplode((aa - 2) / 10+mapx, bb / 10+mapy, grenade.ox, grenade.oy);
                        grenade.on = 2;
                    }
                }
                grenade.gl = grenade.gl + 3;
            }
            else if (grenade.on == 2)
            {
                if (grenade.gl > 60)
                {
                    grenade.on = 0;
                    return;
                }
                grenade.gl = grenade.gl + 6;
            }
        }
        if (aa >= 0 && bb > 0 && aa < LCD_W && bb < LCD_H)
        {
            ifireblk[aa / 10][bb / 10] = 5;
        }
    }
}

//  我方jeep
void draw_jeep()
{
    char aa, bb;
    aa = (jeepx - mapx) * TILE_W + jeep_dx - mx - 4;
    bb = (jeepr&1) + LCD_H/2 - TILE_H;
    WriteBlock(aa, bb, 20, 20, 0x04, jeeppic2[jeepd]);  //AND
    WriteBlock(aa, bb, 20, 20, 0x03, jeeppic1[jeepd]);  //OR
}

//////
void draw_map(char type)
{
    addr ptr0, ptr;
    int lx, ly;
    int aa;
    char tmp;
    char tbuf[LCD_H];

    // 重绘tile
    if (type == 255 || draw_refresh)
    {
        ptr = ptr0 = &map[mapy][mapx];
        aa = -mx;
        if (draw_refresh)
        {
            draw_refresh = 0;
            ptr = ++ptr0;
            aa = aa + TILE_W;
        }
        for (ly = -my; ly < LCD_H; ly = ly + TILE_H)
        {
            for (lx = aa; lx < LCD_W; lx = lx + TILE_W)
            {
                WriteBlock(lx, ly, TILE_W, TILE_H, 0x01, tile[*ptr++]);
            }
            ptr = ptr0 = ptr0 + 32;
        }
    #ifdef  USE_LAVA1
        GetBlock(0, 0, 8, LCD_H, 0x01, gbuf1);
        GetBlock(8, 0, LCD_W-8, LCD_H, 0x01, gbuf2);
    #else
        GetBlock(0, 0, LCD_W, LCD_H, 0x01, gbuf);
    #endif
        return;
    }
    
    if (type & (WALK_LEFT | WALK_RIGHT))
    {
        if (!(type & (WALK_UP | WALK_DOWN)))
        {
            ry = my;
            rmapy = mapy;
        }
        if (type & WALK_LEFT)
        {// 向左走, 右滚屏
            ptr = ptr0 = &map[rmapy][mapx];
        #ifdef  USE_LAVA1
            aa = 32 - mx;
            for(ly = -ry; ly < LCD_H; ly = ly + TILE_H)
            {
                WriteBlock(aa, ly, TILE_W, TILE_H, 0x01, tile[*ptr]);
                ptr = ptr + 32;
            }
            GetBlock(32, 0, 8, LCD_H, 0x01, tbuf);
            WriteBlock(0, 0, 8, LCD_H, 0x01, tbuf);
            WriteBlock(move_pixel, 0, 8, LCD_H, 0x01, gbuf1);
            WriteBlock(move_pixel+8, 0, LCD_W-move_pixel-8, LCD_H, 0x01, gbuf2);
        #else
            aa = -mx;
            for(ly = -ry; ly < LCD_H; ly = ly + TILE_H)
            {
                WriteBlock(aa, ly, TILE_W, TILE_H, 0x01, tile[*ptr]);
                ptr = ptr + 32;
            }
            WriteBlock(move_pixel, 0, LCD_W-move_pixel, LCD_H, 0x01, gbuf);
        #endif
        }
        else
        {// 向右走, 左滚屏
            lx = WIN_W;
            aa = LCD_W - mx;
            if (mx == 0)
            {
                aa = aa - TILE_W;
                lx--;
            }
            ptr = &map[rmapy][mapx+lx];
            for(ly = -ry; ly < LCD_H; ly = ly + TILE_H)
            {
                WriteBlock(aa, ly, TILE_W, TILE_H, 0x01, tile[*ptr]);
                ptr = ptr + 32;
            }
        #ifdef  USE_LAVA1
            WriteBlock(32-move_pixel, 0, 8, LCD_H, 0x01, gbuf1);
            GetBlock(32, 0, 8, LCD_H, 0x01, gbuf1);
            WriteBlock(0, 0, 8, LCD_H, 0x01, gbuf1);
            WriteBlock(8-move_pixel, 0, LCD_W-8, LCD_H, 0x01, gbuf2);
        #else       
            WriteBlock(-move_pixel, 0, LCD_W, LCD_H, 0x01, gbuf);
        #endif
        }
    #ifdef  USE_LAVA1
        GetBlock(0, 0, 8, LCD_H, 0x01, gbuf1);
        GetBlock(8, 0, LCD_W-8, LCD_H, 0x01, gbuf2);
    #else
        GetBlock(0, 0, LCD_W, LCD_H, 0x01, gbuf);
    #endif
    }

    if (type & (WALK_UP | WALK_DOWN))
    {
        if (type & WALK_UP)
        {// 向上走, 下滚屏
            aa = -mx;
            tmp = TILE_WB * my;
            ptr = &map[mapy][mapx];
            for(lx = aa; lx < LCD_W; lx = lx + TILE_W)
            {
                WriteBlock(lx, 0, TILE_W, move_pixel, 0x01, tile[*ptr++] + tmp);
            }
        #ifdef  USE_LAVA1
            WriteBlock(0, move_pixel, 8, LCD_H-move_pixel, 0x01, gbuf1);
            WriteBlock(8, move_pixel, LCD_W-8, LCD_H-move_pixel, 0x01, gbuf2);
        #else
            WriteBlock(0, move_pixel, LCD_W, LCD_H-move_pixel, 0x01, gbuf);
        #endif
        }
        else
        {// 向下走, 上滚屏
            aa = -mx;
            ly = WIN_H;
            tmp = my - move_pixel;
            if (tmp & 0x80) //tmp < 0
            {
                tmp = tmp + TILE_H;
                ly--;
            }
            tmp = tmp * TILE_WB;
            ptr = &map[mapy+ly][mapx];
            for(lx = aa; lx < LCD_W; lx = lx + TILE_W)
            {
                WriteBlock(lx, LCD_H-move_pixel, TILE_W, move_pixel, 0x01, tile[*ptr++] + tmp);
            }
        #ifdef  USE_LAVA1
            WriteBlock(0, 0, 8, LCD_H-move_pixel, 0x01, gbuf1 + move_pixel);
            WriteBlock(8, 0, LCD_W-8, LCD_H-move_pixel, 0x01, gbuf2 + (LCD_WB-1)*move_pixel);
        #else
            WriteBlock(0, 0, LCD_W, LCD_H-move_pixel, 0x01, gbuf + LCD_WB*move_pixel);
        #endif
        }
    #ifdef  USE_LAVA1
        GetBlock(0, 0, 8, LCD_H, 0x01, gbuf1);
        GetBlock(8, 0, LCD_W-8, LCD_H, 0x01, gbuf2);
    #else
        GetBlock(0, 0, LCD_W, LCD_H, 0x01, gbuf);
    #endif
    }
    // 重绘屏幕
    if (type == 0)
    {
    #ifdef  USE_LAVA1
        WriteBlock(0, 0, 8, LCD_H, 0x01, gbuf1);
        WriteBlock(8, 0, LCD_W-8, LCD_H, 0x01, gbuf2);
    #else
        WriteBlock(0, 0, LCD_W, LCD_H, 0x01, gbuf);
    #endif
        return;
    }
}

//////
void key_check()
{
    char key;
    char dir, move;

    dir = 255;
    move = 0;
    rmapy = mapy;
    ry = my;
    key = 0;
    if (CheckKey(14/*KEY_PD*/))
    {
        key = key | (WALK_UP | WALK_RIGHT);
    }
    else if (CheckKey(19/*KEY_PU*/) || CheckKey('m') )
    {
        key = key | (WALK_UP | WALK_LEFT);
    }
    if (CheckKey(KEY_UP) || (key & WALK_UP))
    {
        dir = DIR_UP;
        if (walk & WALK_UP)
        {
            if (jeepy > YMIN)
            {
                move = WALK_UP;
                my = my - move_pixel;
                if (my & 0x80) // my < 0
                {
                    my = my + TILE_H;
                    mapy--;
                    jeepy--;
                }
            }
        }
    }
    else if (CheckKey(KEY_DOWN))
    {
        dir = DIR_DW;
        if (walk & WALK_DOWN)
        {
            if (jeepy < YMAX)
            {
                move = WALK_DOWN;
                my = my + move_pixel;
                if (my >= TILE_H)
                {
                    my = my - TILE_H;
                    mapy++;
                    jeepy++;
                }
            }
        }
    }
    //
    if (CheckKey(KEY_LEFT) || (key & WALK_LEFT))
    {
        if (dir == DIR_UP)  dir = DIR_UL; else
        if (dir == DIR_DW)  dir = DIR_DL; else dir = DIR_LF;
        if (walk & WALK_LEFT)
        {
            jeep_dx = jeep_dx - move_pixel;
            if (jeep_dx & 0x80) // jeep_dx < 0
            {
                jeep_dx = jeep_dx + TILE_W;
                jeepx--;
            }
            if (jeepx < MAP_W - WIN_W/2)
            {
                if (mx >= move_pixel)
                {
                    mx = mx - move_pixel;
                    move = move | WALK_LEFT;
                }
                else
                if (mapx > 0)
                {
                    mapx--;
                    mx = mx - move_pixel + TILE_W;
                    move = move | WALK_LEFT;
                }
            }
        }
    }
    else if (CheckKey(KEY_RIGHT) || (key & WALK_RIGHT))
    {
        if (dir == DIR_UP)  dir = DIR_UR; else
        if (dir == DIR_DW)  dir = DIR_DR; else dir = DIR_RT;
        if (walk & WALK_RIGHT)
        {
            jeep_dx = jeep_dx + move_pixel;
            if (jeep_dx >= TILE_W)
            {
                jeep_dx = jeep_dx - TILE_W;
                jeepx++;
            }
            if (jeepx >= WIN_W/2)
            {
                if (mx + move_pixel < TILE_W)
                {
                    mx = mx + move_pixel;
                    move = move | WALK_RIGHT;
                }
                else
                if (mapx < MAP_W - WIN_W - 1)
                {
                    mapx++;
                    mx = mx + move_pixel - TILE_W;
                    move = move | WALK_RIGHT;
                }
            }
        }
    }
    //
    if (dir == 255)
    {
        jeepr = 0;
    }
    else
    {
        jeepd = dir;
        jeepr++;
    }

    if (CheckKey(KEY_SHOOT) || CheckKey('z'))
    {
        regibullet();
    }
    if (CheckKey(KEY_BOMB) || CheckKey('x'))
    {
        if (!grenade.on)
        {
            grenade.on = 1;
            grenade.x = jeepx;
            grenade.y = jeepy;
            grenade.gd = jeepd;
            grenade.gl = 0;
            grenade.ox = jeep_dx;
            grenade.oy = my;
        }
    }
    if (CheckKey(KEY_ESC))
    {
        fclose(fp);
        exit(0);
    }
    if (CheckKey('a')) draw_refresh = 1;
    draw_map(move);
}

//////
//void viewram()
//{
//    char sd[40];
//    sprintf(sd, "%d,%d,%d,%d", jeepx, jeepy, mx, my);
//    TextOut(0, 60, sd, 1);
//}

//////
//void checkifireblk()
//{
//    char x, y;
//    for (x = 0; x < 20; x++)
//    {
//        for (y = 0; y < 10; y++)
//        {
//            if (ifireblk[x][y])
//            {
//                if (inboundary == 0)
//                {
//                    if (x *10-jeep_dx >= 0 && y *10-my >= 0)
//                    {
//                        Block(x *10-jeep_dx, y *10-my, x *10+7-jeep_dx, y *10+7-my, 1);
//                    }
//                }
//                else
//                {
//                    if (x *10 >= 0 && y *10-my >= 0)
//                    {
//                        Block(x *10, y *10-my, x *10+7, y *10+7-my, 1);
//                    }
//                }
//            }
//        }
//    }
//}

//////


void main()
{
    int pos;
    char ms0, sub_tick;
    {
        walk = 0;
        move_pixel = MOVE_PIXEL;
        //
        tanknum = 0;
        romannum = 0;
        pownum = 0;
        enemynum = 0;
        doornum = 0;
        rohnum = 0;
        hnum = 0;
        explnum = 0;
        fortnum = 0;
        ebulnum = 0;
        ibulnum = 0;
    }
    {
        //文件读取
        fp = fopen("/LavaData/Jackal.dat", "r");
        if (fp == 0)
        {
            fp = fopen("Jackal.dat", "r");
        }
        fread(map, 1, 2, fp);
        fread(map, 1, 180 *32, fp);
        fseek(fp, 360 *32+2, 0);
        fread(jeeppic1, 1, 480, fp);
        fread(jeeppic2, 1, 480, fp);
        fread(tile, 1, 18 *45, fp);
        Block(0, 0, LCD_W-1, LCD_H-1, 1);
        WriteBlock((LCD_W - 140) / 2, LCD_H / 4 - 45 + 25, 140, 45, 1, tile);
        WriteBlock(LCD_W / 2 - 30, LCD_H / 2 + 5, 20, 20, 4, jeeppic2[6]);
        WriteBlock(LCD_W / 2 - 30, LCD_H / 2 + 5, 20, 20, 3, jeeppic1[6]);
        TextOut(LCD_W / 2 - 6, LCD_H / 2 + 10, "START", 2);
        Rectangle(2, LCD_H-16, 39, LCD_H-1, 0);
        TextOut(9, LCD_H-14, "Demo", 2);
        TextOut(LCD_W - (10 - ((LCD_W < 160) & 1)) * 6, LCD_H-15, "gameghost", 2);
        Refresh();
        fread(fortpic1, 1, 8 *60, fp);
        fread(fortpic2, 1, 8 *60, fp);
        fread(tankpic1, 1, 8 *60, fp);
        fread(tankpic2, 1, 8 *60, fp);
        fread(tile, 1, 156 *20, fp);
        fread(grenadepic1, 1, 160, fp);
        fread(grenadepic2, 1, 160, fp);
        fread(grenadepic3, 1, 80, fp);
        fread(grenadepic4, 1, 80, fp);
        fread(explodepic1, 1, 180, fp);
        fread(explodepic2, 1, 180, fp);
        fread(enemypic1, 1, 20 *8, fp);
        fread(enemypic2, 1, 20 *8, fp);
        fread(powpic1, 1, 20 *6, fp);
        fread(powpic2, 1, 20 *6, fp);
        getchar();
    }
    {
        //初始化部分
        scriptp = script;
        mapy = linenow = linecmd = 0;
    }
    ms0 = Getms();
    for (;;)
    {
        sub_tick = Getms() - ms0;
        if (sub_tick < 256 / 40)
        {
            if (sub_tick > 1)
            {
                Delay(4);
            }
            continue;
        }
        ms0 = ms0 + sub_tick;
        //主程序循环
        if (mapy < linenow)
        {
            linenow = mapy;
        }
        if (linenow <= linecmd)
        {
            load_script();
        }
        //memset(efireblk, 0, 800);//debug
        memset(ifireblk, 0, 800);
        {
            //障碍判断
            pos = jeepy * 32+jeepx + 180 * 32+2;
            if (jeep_dx == 0)
            {
                walk = walk & ~(WALK_LEFT|WALK_RIGHT);
                fseek(fp, pos - 1, 0);
                if (!getc(fp))
                {
                    walk = walk | WALK_LEFT;
                }
                fseek(fp, pos + 1, 0);
                if (!getc(fp))
                {
                    walk = walk | WALK_RIGHT;
                }
            }
            else
            {
                walk = walk | (WALK_LEFT|WALK_RIGHT);
            }
            if (my == 0)
            {
                walk = walk & ~(WALK_UP|WALK_DOWN);
                fseek(fp, pos - 32, 0);
                if (!getc(fp))
                {
                    walk = walk | WALK_UP;
                }
                fseek(fp, pos + 32, 0);
                if (!getc(fp))
                {
                    walk = walk | WALK_DOWN;
                }
            }
            else
            {
                walk = walk | (WALK_UP|WALK_DOWN);
            }
        }
        key_check();
        draw_ibullet();
        draw_grenade();
        draw_explode();
        draw_ebullet();
        load_pow();
        load_roman();
        load_fort();
        load_enemy();
        load_tank();
        check_roh();
        check_door();
        check_house();
        draw_jeep();
        //viewram();
        //checkifireblk();
        //Block(0, 0, 15, 79, 1);
        //Block(152, 0, 159, 79, 1);
        Refresh();
    }
}
