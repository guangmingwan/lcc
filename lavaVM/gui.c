#include <SDL.h>
#include "graph_vw.h"
#include "base.h"

#define MAX_FINGER 10

#define BUUTON_COLOR RGBA(192,192,192,255)
#define INNER_COLOR RGBA(0,0,0,64)

static int button_val[] = {
        NDS_A,NDS_B,NDS_X,NDS_Y,
        NDS_UP,NDS_DOWN,NDS_LEFT,NDS_RIGHT,
        NDS_L1,NDS_R1,NDS_SELECT,NDS_START
};

static SDL_Renderer *gRenderer;
static SDL_Surface* gUISurface = NULL;
static SDL_Texture* sdlTexture = NULL;
static VDC vdc;
typedef struct {
    int x,y,r;
    unsigned int color;
} CircleButton;
typedef struct {
    int x0,y0,x1,y1;
    unsigned int color;
} RectButton;
typedef struct {
    int key;
    int down;
} MyFinger;
static CircleButton circle_buttons[4];
static RectButton rect_buttons[8];
static MyFinger fingers[MAX_FINGER];
static int line_width;
static SDL_Rect srcrect, dstrect;

static void gui_update_texture(SDL_Renderer *sdlRenderer)
{
    if (sdlTexture) {
        SDL_DestroyTexture(sdlTexture);
    }
    sdlTexture = SDL_CreateTextureFromSurface(sdlRenderer, gUISurface);
}

static void init_buttons(void) {
    int r = vdc.height / 18;
    int i;
    line_width = r / 16;
    if (line_width < 2) {
        line_width = 2;
    }
    circle_buttons[0].x = vdc.width - 2 * r;
    circle_buttons[0].y = vdc.height / 2;
    circle_buttons[0].r = r;
    circle_buttons[1].x = vdc.width - 4 * r;
    circle_buttons[1].y = vdc.height / 2 + 2 * r;
    circle_buttons[1].r = r;
    circle_buttons[2].x = vdc.width - 4 * r;
    circle_buttons[2].y = vdc.height / 2 - 2 * r;
    circle_buttons[2].r = r;
    circle_buttons[3].x = vdc.width - 6 * r;
    circle_buttons[3].y = vdc.height / 2;
    circle_buttons[3].r = r;

    rect_buttons[0].x0 = 3 * r;
    rect_buttons[0].y0 = vdc.height / 2 - 3 * r;
    rect_buttons[1].x0 = 3 * r;
    rect_buttons[1].y0 = vdc.height / 2 + r;
    rect_buttons[2].x0 = r;
    rect_buttons[2].y0 = vdc.height / 2 - r;
    rect_buttons[3].x0 = 5 * r;
    rect_buttons[3].y0 = vdc.height / 2 - r;
    for (i = 0; i < 4; i++) {
        rect_buttons[i].x1 = rect_buttons[i].x0 + 2 * r;
        rect_buttons[i].y1 = rect_buttons[i].y0 + 2 * r;
    }
    rect_buttons[4].x0 = 2 * r;
    rect_buttons[4].y0 = r;
    rect_buttons[4].x1 = 6 * r;
    rect_buttons[4].y1 = 5 * r / 2;
    rect_buttons[5].x0 = vdc.width - 6 * r;
    rect_buttons[5].y0 = r;
    rect_buttons[5].x1 = vdc.width - 2 * r;
    rect_buttons[5].y1 = 5 * r / 2;
    rect_buttons[6].x0 = 2 * r;
    rect_buttons[6].y0 = vdc.height - 5 * r / 2;
    rect_buttons[6].x1 = 6 * r;
    rect_buttons[6].y1 = vdc.height - r;
    rect_buttons[7].x0 = vdc.width - 6 * r;
    rect_buttons[7].y0 = rect_buttons[6].y0;
    rect_buttons[7].x1 = vdc.width - 2 * r;
    rect_buttons[7].y1 = rect_buttons[6].y1;
}

static void draw_buttons(void) {
    int i;
    for (i = 0; i < 4; i++) {
        vw_SetFgColor(&vdc, BUUTON_COLOR);
        vw_FillCircle(&vdc, circle_buttons[i].x, circle_buttons[i].y, circle_buttons[i].r);
        //vw_SetFgColor(&vdc, RGBA(0, 0, 0, 255));
        //vw_DrawCircle(&vdc, circle_buttons[i].x, circle_buttons[i].y, circle_buttons[i].r);
        vw_SetFgColor(&vdc, INNER_COLOR);
        vw_FillCircle(&vdc, circle_buttons[i].x, circle_buttons[i].y,
                      circle_buttons[i].r - line_width);
    }

    for (i = 0; i < 8; i++) {
        vw_SetFgColor(&vdc, BUUTON_COLOR);
        vw_FillRect(&vdc, rect_buttons[i].x0, rect_buttons[i].y0, rect_buttons[i].x1,
                    rect_buttons[i].y1);
        vw_SetFgColor(&vdc, INNER_COLOR);
        vw_FillRect(&vdc, rect_buttons[i].x0 + line_width, rect_buttons[i].y0 + line_width,
                    rect_buttons[i].x1 - line_width, rect_buttons[i].y1 - line_width);
    }
}

void gui_init(SDL_Renderer *sdlRenderer, int width, int height)
{
    if (gUISurface) {
        return;
    }
    memset(fingers,0,sizeof(fingers));
    gRenderer = sdlRenderer;
    gUISurface = SDL_CreateRGBSurface(0, width, height, 32, 0xff0000, 0xff00, 0xff, 0xff000000);
    memset(&vdc, 0, sizeof(vdc));
    vdc.width = width;
    vdc.height = height;
    vdc.mem = gUISurface->pixels;
    vdc.clip.x0 = vdc.clip.y0 = 0;
    vdc.clip.x1 = width - 1;
    vdc.clip.y1 = height - 1;
    srcrect.x=srcrect.y=0;
    srcrect.w=width;
    srcrect.h=height;
    dstrect=srcrect;
    vw_SetBgColor(&vdc, RGBA(0, 0, 0, 0));
    vw_SetFgColor(&vdc, RGBA(255, 255, 255, 128));
    vw_ClearArea(&vdc);
    init_buttons();
    draw_buttons();

    gui_update_texture(sdlRenderer);
}

void gui_render(SDL_Renderer *sdlRenderer)
{
    SDL_RenderCopy(sdlRenderer, sdlTexture, &srcrect, &dstrect);
}

void LavaNeedRefresh(void);

static int get_button_key(int x, int y) {
    int i;
    for (i = 0; i < 4; i++) {
        if (abs(x - circle_buttons[i].x) < circle_buttons[i].r &&
            abs(y - circle_buttons[i].y) < circle_buttons[i].r) {
            return button_val[i];
        }
    }
    for (i = 0; i < 8; i++) {
        if (x > rect_buttons[i].x0 && x < rect_buttons[i].x1 && y > rect_buttons[i].y0 &&
            y < rect_buttons[i].y1) {
            return button_val[i + 4];
        }
    }
    return 0;
}

int gui_finger(SDL_Event* e) {
    long fid = e->tfinger.fingerId;
    if (!gUISurface || fid >= MAX_FINGER) {
        return 0;
    }
    int x = (int) (e->tfinger.x * vdc.width);
    int y = (int) (e->tfinger.y * vdc.height);
    mylog("FINGER: %d %d %d %d", e->tfinger.fingerId, x, y, e->type == SDL_FINGERDOWN);
    if (e->tfinger.type == SDL_FINGERDOWN) {
        int key = get_button_key(x, y);
        if (key) {
            fingers[fid].key = key;
            fingers[fid].down = 1;
            return key;
        }
    } else if (e->tfinger.type == SDL_FINGERUP) {
        int key = 0;
        if (fingers[fid].down) {
            key = fingers[fid].key;
        }
        fingers[fid].down = 0;
        fingers[fid].key = 0;
        return key;
    }
    /*vw_SetFgColor(&vdc,RGBA(255,0,0,255));
    vw_DrawPixel(&vdc,x,y);
    gui_update_texture(gRenderer);
    LavaNeedRefresh();*/
    return 0;
}
