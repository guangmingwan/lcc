#include <SDL2/SDL.h>
#include <string.h>
#include "base.h"
#include "type.h"
extern int gb_to_utf8(char* gb, char* utf8);

extern word graph_mode,bgcolor,fgcolor;

int ScreenWidth=256,ScreenHeight=16; //可变的屏幕宽高
int voff,vcnt;

u32 ScreenBuffer[LCD_WIDTH*LCD_HEIGHT*2/4];
byte *BmpData=(byte*)ScreenBuffer;

byte GRAY=0;
byte use_grid=1;
static byte ZOOM=1;
static byte need_clean=0;
static int bg_x, bg_y, bg_scale;

#if PIXEL_SIZE != 1
static PIXEL_TYPE pal[256];
#endif
static byte palette[256*3];
static byte palette_change;

const static byte syspalette[]={
    0x00,0x00,0x00,0xbf,0xbf,0xbf, //KEY调色
    0x00,0x00,0x00,0x00,0xff,0x00, //MESS调色
    173,193,173,0x00,0x00,0x00, //黑绿2色
    0xff,0xff,0xff,0x00,0x00,0x00  //黑白2色
};

const byte lv9[]={0,0x20,0x40,0x60,0x80,0xa0,0xc0,0xe0,0xff};
const byte lv5[]={0,0x40,0x80,0xc0,0xff};

void SetZoom(byte v)
{
	ZOOM=v;
}

void calcPalette()
{
	palette_change = 1;
}

void SetSDLPalette()
{
	if (palette_change) {
		int i;
		int k = 0;
		palette_change = 0;
        for (i = 0; i < 256; i++) {
        #if PIXEL_SIZE == 2
            pal[i] = (palette[k] >> 3) | (palette[k+1] >> 2) << 5 | (palette[k+2] >> 3) << 11;
        #else
            pal[i] = palette[k] | palette[k+1] << 8 | palette[k+2] << 16;
        #endif
            k += 3;
        }
	}
}

void Palette2()
{
    palette[254*3]=palette[254*3+1]=palette[254*3+2]=0;
    palette[255*3]=palette[255*3+1]=palette[255*3+2]=0;
    if (GRAY) //黑白变换
        memcpy(palette,syspalette+18,6);
    else
        memcpy(palette,syspalette+12,6);
    palette[2*3]=syspalette[12]*1/2;
    palette[2*3+1]=syspalette[13]*1/2;
    palette[2*3+2]=syspalette[14]*1/2;

    calcPalette();
}

void Palette16()
{
	int i;

	palette[254*3]=palette[254*3+1]=palette[254*3+2]=0;
	palette[255*3]=palette[255*3+1]=palette[255*3+2]=0;
	for (i=0;i<16;i++) {
		palette[i*3]=palette[i*3+1]=palette[i*3+2]=(15-i)*0x11;
	}
	calcPalette();
}

void Palette256()
{
	int i;

	palette[0]=palette[1]=palette[2]=0;
	palette[254*3]=palette[254*3+1]=palette[254*3+2]=0;
	palette[255*3]=palette[255*3+1]=palette[255*3+2]=255;
	for (i=0;i<225;i++) {
		palette[i*3+48]=lv5[(i/5)%5];
		palette[i*3+49]=lv9[i/25];
		palette[i*3+50]=lv5[i%5];
	}
	calcPalette();
}

void SetPalette()
{
	palette[255*3]=palette[255*3+1]=palette[255*3+2]=0;
	if (graph_mode==4) Palette16();
	else if (graph_mode==8) Palette256();
	else Palette2();
}

void lav_setpalette(byte from,int num,byte *addr)
{
	int i;
	byte R,G,B;

	for (i=from;i<from+num;i++) {
		R=*addr++;
		G=*addr++;
		B=*addr++;
		addr++;
		palette[i*3]=B;
		palette[i*3+1]=G;
		palette[i*3+2]=R;
	}
	calcPalette();
}

void ClearNdsScreen()
{
	if (graph_mode==8) {
		memset(BmpData,0,LCD_WIDTH*LCD_HEIGHT*2);
	} else {
		memset(BmpData,255,LCD_WIDTH*LCD_HEIGHT*2);
	}
	need_clean = 1;
}

#define WMEMSET(c,n) \
    t = n; \
    do { \
        *p++ = c; \
    } while (--t)

#define WMEMSET2(c,n) \
    t = n; \
    do { \
        *p2++ = c; \
    } while (--t)

void ScaleX(SDL_Surface* gScreenSurface, int multiple)
{
    int disp_w = ScreenWidth;
    int disp_h = ScreenHeight;
    int w = gScreenSurface->w;
    int h = gScreenSurface->h;
    int pitch = gScreenSurface->pitch;
    int pitch_points = gScreenSurface->pitch / PIXEL_SIZE;
    byte* g = BmpData;
    PIXEL_TYPE* p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * bg_y) + bg_x;
    PIXEL_TYPE* p;
    PIXEL_TYPE* p1;
    int y, x, t;

    if (bg_scale) {
        p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * bg_y) + bg_x;
    }
    else {
        p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * ((h - disp_h * multiple) / 2)) + (w - disp_w * multiple) / 2;
    }
    for (y = 0; y < disp_h; y++) {
        x = disp_w;
        p = p0;
        do {
            PIXEL_TYPE  c = PAL(*g++);
            WMEMSET(c, multiple);
        } while (--x);
        p1 = p0 + pitch_points;
        for (t = 1; t < multiple; t++) {
            memcpy(p1, p0, disp_w * multiple * PIXEL_SIZE);
            p1 += pitch_points;
        }
        p0 = p1;
        g += LCD_WIDTH - disp_w;
    }
}

static void calc_grid(PIXEL_TYPE* grid, int multiple)
{
    u32 c0, c1, c2;
    if (multiple > 6) multiple = 6;
    c0 = (PAL(0) & 0xf81f) | ((PAL(0) & 0x7e0) << 16);
    c1 = (PAL(1) & 0xf81f) | ((PAL(1) & 0x7e0) << 16);
    c2 = (c1 * (8 - multiple) + c0 * (multiple)) >> 3;
    grid[0] = PAL(0);
    grid[1] = (c2 & 0xf81f) | ((c2 >> 16) & 0x7e0);
}

void ScaleX_grid(SDL_Surface* gScreenSurface, int multiple)
{
    int disp_w = ScreenWidth;
    int disp_h = ScreenHeight;
    int w = gScreenSurface->w;
    int h = gScreenSurface->h;
    int pitch = gScreenSurface->pitch;
    int pitch_points = gScreenSurface->pitch / PIXEL_SIZE;
    byte* g = BmpData;
    PIXEL_TYPE* p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * bg_y) + bg_x;
    PIXEL_TYPE* p;
    PIXEL_TYPE* p1;
    PIXEL_TYPE* p2;
    PIXEL_TYPE grid[2];
    int y, x, t;
    int pad;
    byte color_id;

    calc_grid(grid, multiple);
    pad = pitch_points * (multiple - 1) - multiple;
    if (bg_scale) {
        p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * bg_y) + bg_x;
    }
    else {
        p0 = (PIXEL_TYPE*)((byte*)gScreenSurface->pixels + pitch * ((h - disp_h * multiple) / 2)) + (w - disp_w * multiple) / 2;
    }
    for (y = 0; y < disp_h; y++) {
        x = disp_w;
        p = p0;
        do {
            PIXEL_TYPE  c,cg;
            color_id = *g++;
            c = PAL(color_id);
            WMEMSET(c, multiple - 1);
            cg = grid[color_id];
            *p++ = cg;
            p2 = p + pad;
            WMEMSET2(cg, multiple);
        } while (--x);
        p1 = p0 + pitch_points;
        for (t = 1; t < multiple - 1; t++) {
            memcpy(p1, p0, disp_w * multiple * PIXEL_SIZE);
            p1 += pitch_points;
        }
        //my_wmemset(p1, grid[0], disp_w * multiple);
        p1 += pitch_points;
        p0 = p1;
        g += LCD_WIDTH - disp_w;
    }
}

void Scale4X(SDL_Surface* gScreenSurface)
{
    int disp_w = ScreenWidth;
    int disp_h = ScreenHeight;
    int w = gScreenSurface->w;
    int h = gScreenSurface->h;
	int pitch = gScreenSurface->pitch;
	int pitch3 = pitch * 3;
	register byte* p = (byte*)gScreenSurface->pixels + pitch * ((h - disp_h * 4) / 2) + (w - disp_w * 4) / 2 * PIXEL_SIZE;
	byte* g = BmpData;
	int y, x;

	if (graph_mode == 1 && use_grid) {
		for (y = 0; y < disp_h; y++) {
			x = disp_w;
            do {
				register u32 c1 = *g++ & 1;  // 0 or 1
                register u32 c0 = PAL(c1 << 1);
            #if PIXEL_SIZE != 1
                c1 = PAL(c1);
            #endif
            
            #if PIXEL_SIZE == 1
				c1 = c1 | c1 << 8 | c1 <<16 | c0 << 24;
                c0 |= c0 << 8;
                c0 |= c0 << 16;
                *(u32*)p = c1;
				*(u32*)(p + pitch) = c1;
				*(u32*)(p + (pitch << 1)) = c1;
				*(u32*)(p + pitch3) = c0;
				p += 4;
            #elif  PIXEL_SIZE == 2
                c0 |= c0 << 16; //c0, c0
                c1 |= c1 << 16; //c1, c1
                *(u32*)p = c1;
				*(u32*)(p + pitch) = c1;
				*(u32*)(p + (pitch << 1)) = c1;
				*(u32*)(p + pitch3) = c0;
				p += 4;
                c1 = c1 >> 16 | c0 << 16;
                *(u32*)p = c1;
				*(u32*)(p + pitch) = c1;
				*(u32*)(p + (pitch << 1)) = c1;
				*(u32*)(p + pitch3) = c0;
				p += 4;
            #else
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c0; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c0; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c0; p += 4;
                *(u32*)p = c0; *(u32*)(p + pitch) = c0; *(u32*)(p + (pitch << 1)) = c0; *(u32*)(p + pitch3) = c0; p += 4;
            #endif               
			} while (--x);
            p = p - disp_w * (PIXEL_SIZE << 2) + (pitch << 2);
            g += LCD_WIDTH - disp_w;
		}
	} else {
		for (y = 0; y < disp_h; y++) {
            x = disp_w;
            do {
                register u32 c1 = PAL(*g++);
            #if PIXEL_SIZE == 1
                c1 |= c1 << 8;
                c1 |= c1 << 16;
                *(u32*)p = c1;
				*(u32*)(p + pitch) = c1;
				*(u32*)(p + (pitch << 1)) = c1;
				*(u32*)(p + pitch3) = c1;
				p += 4;
            #elif PIXEL_SIZE == 2
                c1 |= c1 << 16;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
            #elif PIXEL_SIZE == 4
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
                *(u32*)p = c1; *(u32*)(p + pitch) = c1; *(u32*)(p + (pitch << 1)) = c1; *(u32*)(p + pitch3) = c1; p += 4;
            #endif
			} while (--x);
            p = p - disp_w * (PIXEL_SIZE << 2) + (pitch << 2);
            //
            g += LCD_WIDTH - disp_w;
		}
	}
}

/*void Scale160x80()
{
	byte* p = (byte*)gScreenSurface->pixels + gScreenSurface->pitch * 40;
	byte* g;
	int i, j;
	for (i = 0; i < 80; i++) {
		g = BmpData + i * LCD_WIDTH;
		j = 161;
		while (--j) {
			p[0] = p[1] = *g++;
			p += 2;
		}
		memcpy(p, p - 320, 320);
		p += gScreenSurface->pitch;
	}
}*/

void Scale2X(SDL_Surface* gScreenSurface)
{
    int disp_w = ScreenWidth;
    int disp_h = ScreenHeight;
    int w = gScreenSurface->w;
    int h = gScreenSurface->h;
    int pitch = gScreenSurface->pitch;
    byte* g = BmpData;
    byte* p = (byte*)gScreenSurface->pixels + pitch * ((h - disp_h * 2) / 2) + (w - disp_w * 2) / 2 * PIXEL_SIZE;
	int y, x;
#if PIXEL_SIZE == 1
	disp_w >>= 1;
#endif
	for (y = 0; y < disp_h; y++) {
		x = disp_w;
		do {
			u32 c1 = PAL(*g++);
		#if PIXEL_SIZE == 1
			c1 |= PAL(*g++) << 16;
			c1 |= c1 << 8;
		#elif PIXEL_SIZE == 2
			c1 |= c1 << 16;
		#endif
			*(u32*)p = c1;
			*(u32*)(p + pitch) = c1;
			p += 4;
		} while (--x);
		p = p - (disp_w << 2) + (pitch << 1);
		//
#if PIXEL_SIZE == 1
		g += LCD_WIDTH - (disp_w<<1);
#else
		g += LCD_WIDTH - disp_w;
#endif
	}
}
extern char RootPath[I_MAX_PATH];

#define KEY_COLOR ((31<<11)|31)

void DmaRefresh(SDL_Surface* gScreenSurface)
{
    //dmaCopyWordsAsynch(0,BmpData,BG_GFX+voff,vcnt);
    //无论是dmaCopyWordsAsynch还是dmaCopyWords，若dma时读BmpData，读出数据可能为0，造成绘图不正确
    //下列情况会读BmpData:直接写屏的绘图函数(如:WriteBlock,TextOut)，且操作是and,or,xor之一
    //为避免这种情况,使用效率更低的memcpy(最好判断BmpData确实有变化才做memcpy)
	//memcpy(BG_GFX+voff,BmpData,vcnt);
    int scale_w;
    int scale_h;
    int scale;


	// 检查表面是否有效
	if (!gScreenSurface || !gScreenSurface->pixels) {
		return;
	}
	if (need_clean) {
		--need_clean;
#if PIXEL_SIZE == 1
		memset(gScreenSurface->pixels, 254, gScreenSurface->pitch * gScreenSurface->h);
#else
		memset(gScreenSurface->pixels, 0, gScreenSurface->pitch * gScreenSurface->h);
#endif
	}
    if (ScreenHeight < 32) {
		return;
	}

    if (gScreenSurface->w != LCD_WIDTH || gScreenSurface->h != LCD_HEIGHT) {
        scale_w = gScreenSurface->w / ScreenWidth;
        scale_h = gScreenSurface->h / ScreenHeight;
        scale = scale_w < scale_h ? scale_w : scale_h;
        if (graph_mode == 1 && use_grid && scale > 2) {
            ScaleX_grid(gScreenSurface, scale);
            return;
        }
        if (scale >= 5 || scale == 3) {
            ScaleX(gScreenSurface, scale);
            return;
        }
        if (scale >= 4) {
            Scale4X(gScreenSurface);
            return;
        }
        if (scale >= 2) {
            Scale2X(gScreenSurface);
            return;
        }
    }
	int pitch = gScreenSurface->pitch;
    int disp_w = ScreenWidth;
    int w = gScreenSurface->w;
    int h = gScreenSurface->h;
    byte* g = BmpData;
    if (disp_w > w) {
        g += (disp_w - w) / 2;
        disp_w = w;
    }
    int off = (w - disp_w)  / 2 * PIXEL_SIZE;
    byte* p = (byte*)gScreenSurface->pixels + ((h - ScreenHeight) / 2) * pitch + off;
    
    int y, x;
    for (y = 0; y < ScreenHeight; y++) {
        for (x = 0; x < disp_w; x++) {
            *(PIXEL_TYPE*)p = PAL(*g++);
            p += PIXEL_SIZE;
        }
        p = p - disp_w  * PIXEL_SIZE + pitch;
        g = g - disp_w  + LCD_WIDTH;
	}
}

void SetWindow()
{
#ifndef _WIN32
	//lavaSetVideoMode(ScreenWidth,ScreenHeight,ZOOM);
#endif
}

void Color256Init()
{
	graph_mode=8;
	bgcolor=0;
	fgcolor=255;
	SetPalette();
}

void Save_Palette()
{
	memcpy(task[task_lev].palette,palette,256*3);
}

void Load_Palette()
{
	memcpy(palette,task[task_lev].palette,256*3);
	calcPalette();
}
