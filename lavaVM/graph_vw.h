typedef struct
{
    short x0, y0, x1, y1;
} VRECT;

typedef struct sGraph {
    //BGRA，为了可以直接用于windows api 显示位图
    unsigned int* mem;
    int width, height;
    int depth;
    unsigned int font, fgcolor, bgcolor, keycolor, bordercolor;
    int org_x, org_y;
    VRECT clip;
    unsigned short draw_mode;
} VDC;

enum
{
	DRAW_COPY,
	DRAW_BROKEN,
	DRAW_XOR,
	DRAW_AND,
	DRAW_OR,
	DRAW_SPRITE,
	DRAW_NOT = 8
};

enum
{
	FONT_MEDIUM = 0,
	FONT_SMALL = 1,
	FONT_LARGE = 2,
	FONT_BOLD = 4,
	FONT_ITALIC = 8,
	FONT_UNDERLINE = 16,
	FONT_BORDER = 32
};

#ifdef RGB
#undef RGB
#endif
#define RGB(r,g,b) ((unsigned char)(b)|((unsigned char)(g)<<8)|((unsigned char)(r)<<16)|0xff000000)
#define RGBA(r,g,b,a) ((unsigned char)(b)|((unsigned char)(g)<<8)|((unsigned char)(r)<<16)|((unsigned char)(a)<<24))
#define COLOR_BLACK RGB(0,0,0)
#define COLOR_WHITE RGB(255,255,255)
#define COLOR_RED RGB(255,0,0)
#define COLOR_GREEN RGB(0,255,0)
#define COLOR_BULE RGB(0,0,255)
#define COLOR_YELLOW RBG(255,255,0)

void vw_BitBlt(VDC* dc, int xd, int yd, int w, int h, VDC* dcs, int xs, int ys, int mode);
void vw_ClearArea(VDC* dc);
void vw_ClearRect(VDC* dc, int x0, int y0, int x1, int y1);
void vw_DrawCircle(VDC* dc, int x0, int y0, int r);
void vw_DrawEllipse(VDC* dc, int x0, int y0, int r1, int r2);
void vw_DrawLine(VDC* dc, int x0, int y0, int x1, int y1);
void vw_DrawPixel(VDC* dc, int x, int y);
void vw_DrawRect(VDC* dc, int x0, int y0, int x1, int y1);
void vw_FillCircle(VDC* dc, int x0, int y0, int r);
void vw_FillEllipse(VDC* dc, int x0, int y0, int rx, int ry);
void vw_FillRect(VDC* dc, int x0, int y0, int x1, int y1);
unsigned int vw_GetPixel(VDC* dc, int x, int y);
void vw_Init();
void vw_SetArea(VDC* dc, int x0, int y0, int x1, int y1);
int vw_SetBgColor(VDC* dc, unsigned int color);
void vw_SetDrawMode(VDC* dc, int mode);
int vw_SetFgColor(VDC* dc, unsigned int color);
void vw_SetFont(VDC* dc, int font);
int vw_SetKeyColor(VDC* dc, unsigned int color);
void vw_SetOrg(VDC* dc, int x, int y);
void vw_TextOut(VDC* dc, int font_x, int font_y, char* p, int num, int mode);
