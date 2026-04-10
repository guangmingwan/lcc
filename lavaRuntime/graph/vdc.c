/**
 * @file graph_vw.c
 * @brief LavaX 铏氭嫙鏈哄浘褰㈠簱鏍稿績瀹炵幇
 *
 * 鏈枃浠跺疄鐜颁簡 LavaX 铏氭嫙鏈虹殑鏍稿績鍥惧舰缁樺埗鍔熻兘锛屾潵婧愪簬 lvc 鍥惧舰搴撱€?
 * 涓昏鍔熻兘鍖呮嫭锛?
 *   - VDC锛堣櫄鎷熸樉绀轰笂涓嬫枃锛夌鐞?
 *   - 鍩烘湰鍥惧厓缁樺埗锛堢偣銆佺嚎銆佺煩褰€佸渾銆佹き鍦嗭級
 *   - 浣嶅潡浼犻€侊紙BitBlt锛夋搷浣?
 *   - 鏂囨湰杈撳嚭
 *   - 鍓垏鍖哄煙锛圕lipping锛夋敮鎸?
 *
 * 缁樺浘妯″紡璇存槑锛?
 *   - DRAW_COPY: 鐩存帴澶嶅埗锛岀敤鍓嶆櫙鑹茬粯鍒?
 *   - DRAW_XOR: 寮傛垨妯″紡锛岀敤浜庢鐨瓔鏁堟灉
 *   - DRAW_BROKEN: 铏氱嚎妯″紡
 *   - DRAW_SPRITE: 绮剧伒妯″紡锛岄€忔槑鑹插鐞?
 *   - DRAW_NOT: 鍙栧弽鏍囧織锛屽彲涓庝笂杩版ā寮忕粍鍚堜娇鐢?
 *
 * VDC 缁撴瀯浣撳寘鍚細
 *   - mem: 鏄惧瓨鎸囬拡锛?2浣嶅儚绱狅紝BGRA鏍煎紡锛?
 *   - width/height: 瀹藉害鍜岄珮搴?
 *   - clip: 鍓垏鍖哄煙
 *   - fgcolor/bgcolor: 鍓嶆櫙鑹?鑳屾櫙鑹?
 *   - keycolor: 閫忔槑鑹诧紙鐢ㄤ簬绮剧伒缁樺埗锛?
 *   - org_x/org_y: 鍘熺偣鍋忕Щ
 *   - draw_mode: 缁樺浘妯″紡
 *   - font: 瀛椾綋灞炴€?
 *
 * @author LavaX Team
 */

#include "vdc.h"
#include <string.h>
#include <stdlib.h>

/*============================================================================
 * 瀛椾綋鏁版嵁鍐呭瓨甯冨眬锛堜粠 ram.h 绉绘锛?
 *============================================================================*/

/* 瀛椾綋鏁版嵁鍩哄潃 */
#define base        g_font_data

/* ASCII 8x8 鐐归樀瀛椾綋 */
#define ascii       (byte*)(base)

/* ASCII 8x16 鐐归樀瀛椾綋 */
#define ascii8      (byte*)(base+0x600)

/* GB2312 姹夊瓧 16x16 鐐归樀瀛椾綋 */
#define gbfont      (byte*)(base+0xe00)

/* GB2312 鎵╁睍鍖?*/
#define gbfont16    (byte*)(base+0x2d7d0)

/*============================================================================
 * 鍏ㄥ眬瀛椾綋鏁版嵁鎸囬拡
 *============================================================================*/

/** 
 * @brief 瀛椾綋鏁版嵁鎸囬拡锛堥€氳繃 vw_SetFontData 璁剧疆锛?
 */
static const byte *g_font_data = NULL;

/**
 * @brief 璁剧疆瀛椾綋鏁版嵁婧?
 * @param data 瀛椾綋鏁版嵁鎸囬拡
 */
void vw_SetFontData(const byte *data)
{
    g_font_data = data;
}

/*============================================================================
 * 瀹忓畾涔?
 *============================================================================*/

/** 
 * @brief XOR 妯″紡浣跨敤鐨勯鑹插€?
 * 鐢ㄤ簬寮傛垨鎿嶄綔鏃朵骇鐢熷彲瑙佹晥鏋?
 */
#define XOR_COLOR 0xffffff

/**
 * @brief 涓?X 鍧愭爣娣诲姞鍘熺偣鍋忕Щ
 * @param x X 鍧愭爣
 */
#define DC_ADDORGX(x) x+=dc->org_x

/**
 * @brief 涓?Y 鍧愭爣娣诲姞鍘熺偣鍋忕Щ
 * @param y Y 鍧愭爣
 */
#define DC_ADDORGY(y) y+=dc->org_y

/**
 * @brief 涓烘簮 VDC 鐨?X 鍧愭爣娣诲姞鍘熺偣鍋忕Щ
 * @param x X 鍧愭爣
 */
#define DC_ADDORGXS(x) x+=dcs->org_x

/**
 * @brief 涓烘簮 VDC 鐨?Y 鍧愭爣娣诲姞鍘熺偣鍋忕Щ
 * @param y Y 鍧愭爣
 */
#define DC_ADDORGYS(y) y+=dcs->org_y

/**
 * @brief 涓哄潗鏍囨坊鍔犲師鐐瑰亸绉伙紙X 鍜?Y锛?
 * @param x X 鍧愭爣
 * @param y Y 鍧愭爣
 */
#define DC_ADDORG(x,y) DC_ADDORGX(x);DC_ADDORGY(y)

/**
 * @brief 涓烘簮 VDC 鐨勫潗鏍囨坊鍔犲師鐐瑰亸绉伙紙X 鍜?Y锛?
 * @param x X 鍧愭爣
 * @param y Y 鍧愭爣
 */
#define DC_ADDORGS(x,y) DC_ADDORGXS(x);DC_ADDORGYS(y)

/*============================================================================
 * 鍏ㄥ眬鍙橀噺
 *============================================================================*/

/** @brief 瀛椾綋娓叉煋鐨勬渶澶у昂瀵?*/
#define MAX_FONT_SIZE 32

/** 
 * @brief 瀛椾綋娓叉煋涓撶敤 VDC
 * 鐢ㄤ簬鍦ㄥ皢瀛楃缁樺埗鍒扮洰鏍?VDC 涔嬪墠锛屽厛鍦ㄤ复鏃剁紦鍐插尯涓覆鏌撳瓧绗?
 * 鏀寔瀛椾綋鏁堟灉澶勭悊锛堢矖浣撱€佹枩浣撱€佽竟妗嗙瓑锛?
 */
VDC FontDc;

/**
 * @brief 瀛椾綋娓叉煋涓存椂缂撳啿鍖?
 * 瀛樺偍鍗曚釜瀛楃鐨勬覆鏌撶粨鏋滐紝鐢ㄤ簬瀛椾綋鏁堟灉澶勭悊鍚庡啀浼犻€佸埌鐩爣 VDC
 */
static unsigned int FontMem[MAX_FONT_SIZE * MAX_FONT_SIZE];

/*============================================================================
 * 闈欐€佸嚱鏁?- 鍐呴儴杈呭姪鍑芥暟
 *============================================================================*/

/**
 * @brief 鍒濆鍖栧瓧浣撴覆鏌撲笓鐢?VDC
 *
 * 璁剧疆 FontDc 鐨勫熀鏈睘鎬э紝鍖呮嫭鍓垏鍖哄煙鍜屾樉瀛樻寚閽?
 * 鐢ㄤ簬鍚庣画鐨勫瓧绗︽覆鏌撴搷浣?
 */
static void FontDcInit()
{
	memset(&FontDc, 0, sizeof(VDC));
	FontDc.clip.x1 = MAX_FONT_SIZE - 1;  /* 璁剧疆鍓垏鍖哄煙鍙宠竟鐣?*/
	FontDc.clip.y1 = MAX_FONT_SIZE - 1;  /* 璁剧疆鍓垏鍖哄煙涓嬭竟鐣?*/
	FontDc.width = MAX_FONT_SIZE;         /* 璁剧疆瀹藉害 */
	FontDc.mem = FontMem;                 /* 缁戝畾鏄惧瓨缂撳啿鍖?*/
}

/**
 * @brief 鐢ㄦ寚瀹氬€煎～鍏?32 浣嶆暣鏁版暟缁?
 *
 * 绫讳技浜庢爣鍑嗗簱鐨?memset锛屼絾鎿嶄綔鐨勬槸 32 浣嶆暣鏁?
 *
 * @param p    鐩爣鏁扮粍鎸囬拡
 * @param t    濉厖鍊?
 * @param size 濉厖鍏冪礌涓暟
 */
static void wmemset(unsigned int* p, unsigned int t, int size)
{
	while (size-- > 0) {
		*p++ = t;
	}
}

/**
 * @brief 鍐呴儴浣嶅潡浼犻€佸嚱鏁帮紙涓嶅鐞嗗師鐐瑰亸绉伙級
 *
 * 灏嗘簮 VDC 鐨勭煩褰㈠尯鍩熷鍒跺埌鐩爣 VDC 鐨勬寚瀹氫綅缃?
 * 鏀寔澶氱缁樺埗妯″紡锛屽苟鑷姩杩涜鍓垏鍖哄煙妫€娴?
 *
 * @param dc   鐩爣 VDC
 * @param xd   鐩爣 X 鍧愭爣
 * @param yd   鐩爣 Y 鍧愭爣
 * @param w    瀹藉害
 * @param h    楂樺害
 * @param dcs  婧?VDC
 * @param xs   婧?X 鍧愭爣
 * @param ys   婧?Y 鍧愭爣
 * @param mode 缁樺埗妯″紡锛圖RAW_COPY, DRAW_XOR, DRAW_AND, DRAW_OR, DRAW_SPRITE, DRAW_NOT锛?
 *
 * 缁樺埗妯″紡璇存槑锛?
 *   - DRAW_COPY: 鐩存帴澶嶅埗鍍忕礌
 *   - DRAW_XOR: 鐩爣涓庢簮杩涜寮傛垨鎿嶄綔
 *   - DRAW_AND: 鐩爣涓庢簮杩涜涓庢搷浣?
 *   - DRAW_OR:  鐩爣涓庢簮杩涜鎴栨搷浣?
 *   - DRAW_SPRITE: 绮剧伒妯″紡锛岃烦杩囬€忔槑鑹插儚绱?
 *   - DRAW_NOT: 鍙栧弽鏍囧織锛屼笌涓婅堪妯″紡缁勫悎浣跨敤
 */
static void vw_bitblt(VDC* dc, int xd, int yd, int w, int h, VDC* dcs, int xs, int ys, int mode)
{
	int x0, y0, x1, y1, ww, ddd, dds;
	unsigned int* ss, * dd, keycolor;

	/* 璁＄畻鐩爣鐭╁舰杈圭晫 */
	x0 = xd;
	y0 = yd;
	x1 = x0 + w - 1;
	y1 = y0 + h - 1;

	/* 蹇€熷墧闄ゅ畬鍏ㄥ湪鍓垏鍖哄煙澶栫殑鎯呭喌 */
	if (w<1 || x0>dc->clip.x1 || x1 < dc->clip.x0) return;
	if (h<1 || y0>dc->clip.y1 || y1 < dc->clip.y0) return;

	/* 瑁佸壀鍒板壀鍒囧尯鍩熷唴 */
	if (x0 < dc->clip.x0) x0 = dc->clip.x0;
	if (x1 > dc->clip.x1) x1 = dc->clip.x1;
	if (y0 < dc->clip.y0) y0 = dc->clip.y0;
	if (y1 > dc->clip.y1) y1 = dc->clip.y1;

	/* 璋冩暣婧愬潗鏍囦互鍖归厤瑁佸壀鍚庣殑鐩爣鍖哄煙 */
	xs += x0 - xd;
	ys += y0 - yd;
	w = x1 - x0 + 1;

	/* DRAW_COPY 妯″紡鐩存帴璺宠浆鍒颁紭鍖栫殑鍐呭瓨澶嶅埗浠ｇ爜 */
	if (mode == DRAW_COPY)
		goto xxx;

	/* 璁＄畻琛屾壂鎻忓悗鐨勫亸绉婚噺 */
	ddd = dc->width - w;   /* 鐩爣 VDC 鐨勮鍋忕Щ */
	dds = dcs->width - w;  /* 婧?VDC 鐨勮鍋忕Щ */
	dd = &dc->mem[y0 * dc->width + x0];
	ss = &dcs->mem[ys * dcs->width + xs];

	/* 澶勭悊甯?DRAW_NOT 鏍囧織鐨勬ā寮?*/
	if (mode & DRAW_NOT) {
		mode &= ~DRAW_NOT;  /* 娓呴櫎 DRAW_NOT 鏍囧織 */
		switch (mode) {
		case DRAW_XOR:
			/* 寮傛垨妯″紡锛氱洰鏍?^= 婧?^ XOR_COLOR */
			while (y0++ <= y1) {
				ww = w;
				while (ww--)
					*dd++ ^= *ss++ ^ XOR_COLOR;
				dd += ddd;
				ss += dds;
			}
			break;
		case DRAW_AND:
			/* 涓庢ā寮忥細鐩爣 &= 婧?^ XOR_COLOR */
			while (y0++ <= y1) {
				ww = w;
				while (ww--)
					*dd++ &= *ss++ ^ XOR_COLOR;
				dd += ddd;
				ss += dds;
			}
			break;
		case DRAW_OR:
			/* 鎴栨ā寮忥細鐩爣 |= 婧?^ XOR_COLOR */
			while (y0++ <= y1) {
				ww = w;
				while (ww--)
					*dd++ |= *ss++ ^ XOR_COLOR;
				dd += ddd;
				ss += dds;
			}
			break;
		case DRAW_SPRITE:
			/* 绮剧伒妯″紡锛氳烦杩囬€忔槑鑹诧紙keycolor锛夊儚绱?*/
			keycolor = dcs->keycolor;
			while (y0++ <= y1) {
				ww = w;
				while (ww--) {
					if (*ss != keycolor)
						*dd++ = *ss++ ^ XOR_COLOR;
					else {
						dd++;  /* 璺宠繃閫忔槑鍍忕礌 */
						ss++;
					}
				}
				dd += ddd;
				ss += dds;
			}
			break;
		default:
			/* 榛樿锛氱洿鎺ュ鍒跺苟鍙栧弽 */
			while (y0++ <= y1) {
				ww = w;
				while (ww--)
					*dd++ = *ss++ ^ XOR_COLOR;
				dd += ddd;
				ss += dds;
			}
		}
	}
	else {
		/* 澶勭悊涓嶅甫 DRAW_NOT 鏍囧織鐨勬ā寮?*/
		switch (mode) {
		case DRAW_XOR:
			/* 寮傛垨妯″紡锛氱洰鏍?^= 婧?*/
			while (y0++ <= y1) {
				ww = w;
				while (ww--)
					*dd++ ^= *ss++;
				dd += ddd;
				ss += dds;
			}
			break;
		case DRAW_AND:
			/* 涓庢ā寮忥細鐩爣 &= 婧?*/
			while (y0++ <= y1) {
				ww = w;
				while (ww--)
					*dd++ &= *ss++;
				dd += ddd;
				ss += dds;
			}
			break;
		case DRAW_OR:
			/* 鎴栨ā寮忥細鐩爣 |= 婧?*/
			while (y0++ <= y1) {
				ww = w;
				while (ww--)
					*dd++ |= *ss++;
				dd += ddd;
				ss += dds;
			}
			break;
		case DRAW_SPRITE:
			/* 绮剧伒妯″紡锛氳烦杩囬€忔槑鑹插儚绱?*/
			keycolor = dcs->keycolor;
			while (y0++ <= y1) {
				ww = w;
				while (ww--) {
					if (*ss != keycolor)
						*dd++ = *ss++;
					else {
						dd++;  /* 璺宠繃閫忔槑鍍忕礌 */
						ss++;
					}
				}
				dd += ddd;
				ss += dds;
			}
			break;
		default:
xxx:
			/* 榛樿/澶嶅埗妯″紡锛氫娇鐢?memcpy 杩涜楂樻晥澶嶅埗 */
			while (y0 <= y1) {
				memcpy(&dc->mem[y0 * dc->width + x0], &dcs->mem[ys * dcs->width + xs], w << 2);
				y0++;
				ys++;
			}
		}
	}
}

/*============================================================================
 * 鍏叡 API 鍑芥暟
 *============================================================================*/

/**
 * @brief 浣嶅潡浼犻€佸嚱鏁帮紙澶勭悊鍘熺偣鍋忕Щ锛?
 *
 * 灏嗘簮 VDC 鐨勭煩褰㈠尯鍩熷鍒跺埌鐩爣 VDC 鐨勬寚瀹氫綅缃?
 * 姝ゅ嚱鏁版槸 vw_bitblt 鐨勫叕鍏辨帴鍙ｏ紝浼氳嚜鍔ㄥ鐞嗗師鐐瑰亸绉?
 *
 * @param dc   鐩爣 VDC
 * @param xd   鐩爣 X 鍧愭爣
 * @param yd   鐩爣 Y 鍧愭爣
 * @param w    瀹藉害
 * @param h    楂樺害
 * @param dcs  婧?VDC
 * @param xs   婧?X 鍧愭爣
 * @param ys   婧?Y 鍧愭爣
 * @param mode 缁樺埗妯″紡
 *
 * @see vw_bitblt
 */
void vw_BitBlt(VDC* dc, int xd, int yd, int w, int h, VDC* dcs, int xs, int ys, int mode)
{
	DC_ADDORG(xd, yd);    /* 娣诲姞鐩爣鍘熺偣鍋忕Щ */
	DC_ADDORGS(xs, ys);  /* 娣诲姞婧愬師鐐瑰亸绉?*/
	vw_bitblt(dc, xd, yd, w, h, dcs, xs, ys, mode);
}

/**
 * @brief 鍐呴儴缁樺埗鍍忕礌鐐瑰嚱鏁帮紙涓嶅鐞嗗師鐐瑰亸绉伙級
 *
 * 鍦ㄦ寚瀹氫綅缃粯鍒朵竴涓儚绱犵偣锛屾牴鎹粯鍥炬ā寮忚繘琛岀浉搴斿鐞?
 *
 * @param dc 鐩爣 VDC
 * @param x  X 鍧愭爣
 * @param y  Y 鍧愭爣
 *
 * 缁樺浘妯″紡澶勭悊锛?
 *   - DRAW_XOR: 寮傛垨鎿嶄綔锛岀敤浜庢鐨瓔鏁堟灉
 *   - DRAW_BROKEN: 铏氱嚎鏁堟灉锛屼氦鏇跨粯鍒?
 *   - 榛樿: 浣跨敤鍓嶆櫙鑹茬粯鍒?
 */
static void vw_point_xy(VDC* dc, int x, int y)
{
	/* 妫€鏌ユ槸鍚﹀湪鍓垏鍖哄煙鍐?*/
	if (x<dc->clip.x0 || x>dc->clip.x1 ||
		y<dc->clip.y0 || y>dc->clip.y1)
		return;

	/* 鏍规嵁缁樺浘妯″紡澶勭悊 */
	switch (dc->draw_mode) {
	case DRAW_XOR:
		/* 寮傛垨妯″紡锛氫笌 XOR_COLOR 寮傛垨锛屼骇鐢熷彲瑙佹晥鏋?*/
		dc->mem[y * dc->width + x] ^= XOR_COLOR;
		break;
	case DRAW_BROKEN:
		/* 铏氱嚎妯″紡锛?x+y) 涓哄鏁版椂璺宠繃 */
		if ((x + y) & 1)
			break;
		/* 鍚戜笅鎵ц榛樿缁樺埗 */
	default:
		/* 榛樿妯″紡锛氫娇鐢ㄥ墠鏅壊缁樺埗 */
		dc->mem[y * dc->width + x] = dc->fgcolor;
	}
}

/**
 * @brief 鑾峰彇鎸囧畾浣嶇疆鐨勫儚绱犻鑹?
 *
 * @param dc 鐩爣 VDC
 * @param x  X 鍧愭爣
 * @param y  Y 鍧愭爣
 * @return 鍍忕礌棰滆壊鍊硷紝濡傛灉鍧愭爣瓒呭嚭鍓垏鍖哄煙鍒欒繑鍥?0
 */
unsigned int vw_GetPixel(VDC* dc, int x, int y)
{
	DC_ADDORG(x, y);  /* 娣诲姞鍘熺偣鍋忕Щ */

	/* 妫€鏌ユ槸鍚﹀湪鍓垏鍖哄煙鍐?*/
	if (x<dc->clip.x0 || x>dc->clip.x1 ||
		y<dc->clip.y0 || y>dc->clip.y1)
		return 0;

	return dc->mem[y * dc->width + x];
}

/**
 * @brief 缁樺埗鍍忕礌鐐?
 *
 * 鍦ㄦ寚瀹氫綅缃粯鍒朵竴涓儚绱犵偣
 *
 * @param dc 鐩爣 VDC
 * @param x  X 鍧愭爣
 * @param y  Y 鍧愭爣
 */
void vw_DrawPixel(VDC* dc, int x, int y)
{
	DC_ADDORG(x, y);  /* 娣诲姞鍘熺偣鍋忕Щ */
	vw_point_xy(dc, x, y);
}

/**
 * @brief 缁樺埗鍨傜洿绾?
 *
 * 缁樺埗涓€鏉″瀭鐩寸嚎锛圶 鍧愭爣鐩稿悓锛?
 *
 * @param dc 鐩爣 VDC
 * @param x  X 鍧愭爣
 * @param y0 璧风偣 Y 鍧愭爣
 * @param y1 缁堢偣 Y 鍧愭爣
 */
static void vw_vline(VDC* dc, int x, int y0, int y1)
{
	/* 鏍规嵁鏂瑰悜閫愮偣缁樺埗 */
	if (y0 < y1)
		while (y0 <= y1) {
			vw_point_xy(dc, x, y0++);
		}
	else
		while (y1 <= y0) {
			vw_point_xy(dc, x, y1++);
		}
}

/**
 * @brief 缁樺埗姘村钩绾匡紙鍐呴儴鍑芥暟锛?
 *
 * 缁樺埗涓€鏉℃按骞崇嚎锛圷 鍧愭爣鐩稿悓锛?
 * 璋冪敤鍓嶅繀椤荤‘淇?x0 <= x1 涓?y 鍦ㄥ壀鍒囧尯鍩熷唴
 *
 * @param dc 鐩爣 VDC
 * @param x0 璧风偣 X 鍧愭爣
 * @param x1 缁堢偣 X 鍧愭爣
 * @param y  Y 鍧愭爣
 */
static void vw_hline(VDC* dc, int x0, int x1, int y)
{
	int width, broken_line;
	unsigned int* p;

	width = x1 - x0 + 1;
	p = &dc->mem[y * dc->width + x0];

	/* 鏍规嵁缁樺浘妯″紡澶勭悊鏁磋 */
	switch (dc->draw_mode) {
	case DRAW_XOR:
		/* 寮傛垨妯″紡锛氶€愬儚绱犲紓鎴?*/
		while (width--) {
			*p ^= XOR_COLOR;
			p++;
		}
		break;
	case DRAW_BROKEN:
		/* 铏氱嚎妯″紡锛氫氦鏇跨粯鍒?*/
		broken_line = (x0 + y) & 1;
		while (width--) {
			if (!broken_line)
				*p = dc->fgcolor;
			p++;
			broken_line ^= 1;
		}
		break;
	default:
		/* 榛樿妯″紡锛氫娇鐢?wmemset 蹇€熷～鍏?*/
		wmemset(p, dc->fgcolor, width);
	}
}

/**
 * @brief 鐢ㄨ儗鏅壊娓呴櫎姘村钩绾?
 *
 * 鐢ㄨ儗鏅壊濉厖涓€鏉℃按骞崇嚎
 * 璋冪敤鍓嶅繀椤荤‘淇?x0 <= x1 涓?y 鍦ㄥ壀鍒囧尯鍩熷唴
 *
 * @param dc 鐩爣 VDC
 * @param x0 璧风偣 X 鍧愭爣
 * @param x1 缁堢偣 X 鍧愭爣
 * @param y  Y 鍧愭爣
 */
static void vw_clearline(VDC* dc, int x0, int x1, int y)
{
	wmemset(&dc->mem[y * dc->width + x0], dc->bgcolor, x1 - x0 + 1);
}

/**
 * @brief 缁樺埗姘村钩绾匡紙甯﹀壀鍒囨鏌ワ級
 *
 * 缁樺埗涓€鏉℃按骞崇嚎锛岃嚜鍔ㄨ繘琛屽壀鍒囧尯鍩熸娴?
 *
 * @param dc 鐩爣 VDC
 * @param x0 璧风偣 X 鍧愭爣
 * @param x1 缁堢偣 X 鍧愭爣
 * @param y  Y 鍧愭爣
 */
static void vw_hline_check(VDC* dc, int x0, int x1, int y)
{
	int t;

	/* 妫€鏌?Y 鏄惁鍦ㄥ壀鍒囧尯鍩熷唴 */
	if (y<dc->clip.y0 || y>dc->clip.y1) return;

	/* 纭繚 x0 <= x1 */
	if (x0 > x1) {
		t = x0;
		x0 = x1;
		x1 = t;
	}

	/* 妫€鏌?X 鏄惁鍦ㄥ壀鍒囧尯鍩熷唴 */
	if (x0 > dc->clip.x1 || x1 < dc->clip.x0) return;

	/* 瑁佸壀鍒板壀鍒囧尯鍩?*/
	if (x0 < dc->clip.x0) x0 = dc->clip.x0;
	if (x1 > dc->clip.x1) x1 = dc->clip.x1;

	vw_hline(dc, x0, x1, y);
}

/**
 * @brief 鍐呴儴缁樺埗鐩寸嚎鍑芥暟锛堜笉澶勭悊鍘熺偣鍋忕Щ锛?
 *
 * 浣跨敤 Bresenham 绠楁硶缁樺埗鐩寸嚎
 * 鏀寔浠绘剰瑙掑害鐨勭洿绾匡紝鑷姩杩涜鍓垏妫€娴?
 *
 * @param dc 鐩爣 VDC
 * @param x0 璧风偣 X 鍧愭爣
 * @param y0 璧风偣 Y 鍧愭爣
 * @param x1 缁堢偣 X 鍧愭爣
 * @param y1 缁堢偣 Y 鍧愭爣
 */
static void vw_line(VDC* dc, int x0, int y0, int x1, int y1)
{
	unsigned short delta_x, delta_y, distance, tt, xerr, yerr;
	int t;
	int incy;

	/* 鐗规畩鎯呭喌锛氬瀭鐩寸嚎 */
	if (x0 == x1) {
		vw_vline(dc, x0, y0, y1);
		return;
	}
	/* 鐗规畩鎯呭喌锛氭按骞崇嚎 */
	if (y0 == y1) {
		vw_hline_check(dc, x0, x1, y0);
		return;
	}

	/* 纭繚浠庡乏鍒板彸缁樺埗 */
	if (x1 < x0) {
		t = x0;
		x0 = x1;
		x1 = t;
		t = y0;
		y0 = y1;
		y1 = t;
	}

	/* Bresenham 绠楁硶鍙傛暟璁＄畻 */
	delta_x = x1 - x0;
	delta_y = abs(y1 - y0);
	if (y1 > y0) incy = 1;
	else incy = -1;
	distance = (delta_x > delta_y) ? delta_x : delta_y;
	tt = 0;
	xerr = 0;
	yerr = 0;

	/* Bresenham 鐩寸嚎缁樺埗涓诲惊鐜?*/
	for (;;) {
		vw_point_xy(dc, x0, y0);
		xerr += delta_x;
		yerr += delta_y;
		if (xerr >= distance) {
			xerr -= distance;
			x0++;
		}
		if (yerr >= distance) {
			yerr -= distance;
			y0 += incy;
		}
		tt++;
		if (distance < tt) break;
	}
}

/**
 * @brief 缁樺埗鐩寸嚎
 *
 * 鍦ㄤ袱鐐逛箣闂寸粯鍒朵竴鏉＄洿绾?
 *
 * @param dc 鐩爣 VDC
 * @param x0 璧风偣 X 鍧愭爣
 * @param y0 璧风偣 Y 鍧愭爣
 * @param x1 缁堢偣 X 鍧愭爣
 * @param y1 缁堢偣 Y 鍧愭爣
 */
void vw_DrawLine(VDC* dc, int x0, int y0, int x1, int y1)
{
	DC_ADDORG(x0, y0);  /* 娣诲姞璧风偣鍘熺偣鍋忕Щ */
	DC_ADDORG(x1, y1);  /* 娣诲姞缁堢偣鍘熺偣鍋忕Щ */
	vw_line(dc, x0, y0, x1, y1);
}

/**
 * @brief 濉厖鐭╁舰
 *
 * 鐢ㄥ墠鏅壊濉厖涓€涓煩褰㈠尯鍩?
 *
 * @param dc 鐩爣 VDC
 * @param x0 鐭╁舰宸︿笂瑙?X 鍧愭爣
 * @param y0 鐭╁舰宸︿笂瑙?Y 鍧愭爣
 * @param x1 鐭╁舰鍙充笅瑙?X 鍧愭爣
 * @param y1 鐭╁舰鍙充笅瑙?Y 鍧愭爣
 */
void vw_FillRect(VDC* dc, int x0, int y0, int x1, int y1)
{
	int t;

	DC_ADDORG(x0, y0);  /* 娣诲姞璧风偣鍘熺偣鍋忕Щ */
	DC_ADDORG(x1, y1);  /* 娣诲姞缁堢偣鍘熺偣鍋忕Щ */

	/* 瑙勮寖鍖栧潗鏍囷細纭繚 x0 <= x1, y0 <= y1 */
	if (y0 > y1) {
		t = y0;
		y0 = y1;
		y1 = t;
	}
	if (x0 > x1) {
		t = x0;
		x0 = x1;
		x1 = t;
	}

	/* 蹇€熷墧闄ゅ畬鍏ㄥ湪鍓垏鍖哄煙澶栫殑鎯呭喌 */
	if (x0 > dc->clip.x1 || x1 < dc->clip.x0) return;
	if (y0 > dc->clip.y1 || y1 < dc->clip.y0) return;

	/* 瑁佸壀鍒板壀鍒囧尯鍩?*/
	if (x0 < dc->clip.x0) x0 = dc->clip.x0;
	if (x1 > dc->clip.x1) x1 = dc->clip.x1;
	if (y0 < dc->clip.y0) y0 = dc->clip.y0;
	if (y1 > dc->clip.y1) y1 = dc->clip.y1;

	/* 閫愯濉厖 */
	while (y0 <= y1) {
		vw_hline(dc, x0, x1, y0);
		y0++;
	}
}

/**
 * @brief 缁樺埗鐭╁舰杈规
 *
 * 缁樺埗鐭╁舰鐨勫洓鏉¤竟锛堜笉濉厖锛?
 *
 * @param dc 鐩爣 VDC
 * @param x0 鐭╁舰宸︿笂瑙?X 鍧愭爣
 * @param y0 鐭╁舰宸︿笂瑙?Y 鍧愭爣
 * @param x1 鐭╁舰鍙充笅瑙?X 鍧愭爣
 * @param y1 鐭╁舰鍙充笅瑙?Y 鍧愭爣
 */
void vw_DrawRect(VDC* dc, int x0, int y0, int x1, int y1)
{
	DC_ADDORG(x0, y0);  /* 娣诲姞璧风偣鍘熺偣鍋忕Щ */
	DC_ADDORG(x1, y1);  /* 娣诲姞缁堢偣鍘熺偣鍋忕Щ */

	/* 缁樺埗鍥涙潯杈?*/
	vw_hline_check(dc, x0, x1, y0);  /* 涓婅竟 */
	vw_hline_check(dc, x0, x1, y1);  /* 涓嬭竟 */
	vw_vline(dc, x0, y0, y1);         /* 宸﹁竟 */
	vw_vline(dc, x1, y0, y1);         /* 鍙宠竟 */
}

/**
 * @brief 濉厖鍦嗗舰
 *
 * 鐢ㄥ墠鏅壊濉厖涓€涓渾褰㈠尯鍩?
 * 浣跨敤浼樺寲鐨勬壂鎻忕嚎濉厖绠楁硶
 *
 * @param dc 鐩爣 VDC
 * @param x0 鍦嗗績 X 鍧愭爣
 * @param y0 鍦嗗績 Y 鍧愭爣
 * @param r  鍗婂緞
 */
void vw_FillCircle(VDC* dc, int x0, int y0, int r)
{
	int i;
	int imax = r * 707 / 1000 + 1;    /* 鏈€澶ц凯浠ｆ鏁帮紝绾?r * sqrt(2)/2 */
	int sqmax = r * r + r / 2;         /* 鍗婂緞骞虫柟鐨勯槇鍊?*/
	int x = r;

	DC_ADDORG(x0, y0);

	/* 鍏堢粯鍒朵腑闂寸殑姘村钩绾?*/
	vw_hline_check(dc, x0 - r, x0 + r, y0);

	/* 浠庡唴鍚戝閫愬眰鎵弿 */
	for (i = 1;i <= imax;i++) {
		if ((i * i + x * x) > sqmax) {
			/* 缁樺埗澶栧眰姘村钩绾?*/
			if (x > imax) {
				vw_hline_check(dc, x0 - i + 1, x0 + i - 1, y0 + x);
				vw_hline_check(dc, x0 - i + 1, x0 + i - 1, y0 - x);
			}
			x--;
		}
		/* 缁樺埗鍐呭眰姘村钩绾匡紙浠庝腑蹇冨悜澶栵級 */
		vw_hline_check(dc, x0 - x, x0 + x, y0 + i);
		vw_hline_check(dc, x0 - x, x0 + x, y0 - i);
	}
}

/**
 * @brief 缁樺埗鍦嗙殑 8 涓绉扮偣
 *
 * 鍒╃敤鍦嗙殑鍏绉版€э紝浠庝竴鐐圭敓鎴愬叓涓偣
 * 杩欐槸 Bresenham 鍦嗙畻娉曠殑鏍稿績
 *
 * @param dc   鐩爣 VDC
 * @param x0   鍦嗗績 X 鍧愭爣
 * @param y0   鍦嗗績 Y 鍧愭爣
 * @param xoff X 鍋忕Щ閲?
 * @param yoff Y 鍋忕Щ閲?
 */
static void Draw8Point(VDC* dc, int x0, int y0, int xoff, int yoff)
{
	/* 绗竴璞￠檺 */
	vw_point_xy(dc, x0 + xoff, y0 + yoff);
	vw_point_xy(dc, x0 - xoff, y0 + yoff);
	/* 鍒╃敤瀵圭О鎬х粯鍒跺叾浠栫偣 */
	vw_point_xy(dc, x0 + yoff, y0 + xoff);
	vw_point_xy(dc, x0 + yoff, y0 - xoff);
	/* 褰?yoff 涓嶄负 0 鏃讹紝缁樺埗鍓╀綑鍥涗釜鐐?*/
	if (yoff) {
		vw_point_xy(dc, x0 + xoff, y0 - yoff);
		vw_point_xy(dc, x0 - xoff, y0 - yoff);
		vw_point_xy(dc, x0 - yoff, y0 + xoff);
		vw_point_xy(dc, x0 - yoff, y0 - xoff);
	}
}

/**
 * @brief 缁樺埗鍦嗗舰杈规
 *
 * 浣跨敤 Bresenham 绠楁硶缁樺埗鍦嗗舰杈规
 *
 * @param dc 鐩爣 VDC
 * @param x0 鍦嗗績 X 鍧愭爣
 * @param y0 鍦嗗績 Y 鍧愭爣
 * @param r  鍗婂緞
 */
void vw_DrawCircle(VDC* dc, int x0, int y0, int r)
{
	int i;
	int imax = r * 707 / 1000 + 1;    /* 鏈€澶ц凯浠ｆ鏁?*/
	int sqmax = r * r + r / 2;         /* 鍗婂緞骞虫柟鐨勯槇鍊?*/
	int y = r;

	DC_ADDORG(x0, y0);

	/* 缁樺埗璧峰鐐癸紙鍙崇鐐癸級 */
	Draw8Point(dc, x0, y0, r, 0);

	/* 浠庝笂鍒颁笅閫愮偣缁樺埗 */
	for (i = 1;i <= imax;i++) {
		if ((i * i + y * y) > sqmax) {
			Draw8Point(dc, x0, y0, i, y);
			y--;
		}
		Draw8Point(dc, x0, y0, i, y);
	}
}

/**
 * @brief 濉厖妞渾
 *
 * 鐢ㄥ墠鏅壊濉厖涓€涓き鍦嗗尯鍩?
 *
 * @param dc 鐩爣 VDC
 * @param x0 妞渾涓績 X 鍧愭爣
 * @param y0 妞渾涓績 Y 鍧愭爣
 * @param rx X 鏂瑰悜鍗婅酱闀垮害
 * @param ry Y 鏂瑰悜鍗婅酱闀垮害
 */
void vw_FillEllipse(VDC* dc, int x0, int y0, int rx, int ry)
{
	int OutConst, Sum, SumY;
	int x, y;
	unsigned int _rx = rx;
	unsigned int _ry = ry;

	DC_ADDORG(x0, y0);

	/* 璁＄畻妞渾鏂圭▼鐨勫父鏁伴」 */
	OutConst = _rx * _rx * _ry * _ry       /* 甯告暟椤?*/
		+ (_rx * _rx * _ry >> 1);           /* 琛ュ伩鍥涜垗浜斿叆 */
	x = rx;

	/* 浠庝笂鍒颁笅閫愯鎵弿 */
	for (y = 0;y <= ry;y++) {
		SumY = ((rx * rx)) * ((y * y));     /* Y 鐩稿叧椤癸紝寰幆鍐呬笉鍙?*/
		/* 鎵惧埌褰撳墠 y 鍊煎搴旂殑 x 杈圭晫 */
		while (Sum = SumY + ((ry * ry)) * ((x * x)),
			(x > 0) && (Sum > OutConst)) {
			x--;
		}
		/* 缁樺埗姘村钩绾?*/
		vw_hline_check(dc, x0 - x, x0 + x, y0 + y);
		if (y)
			vw_hline_check(dc, x0 - x, x0 + x, y0 - y);
	}
}

/**
 * @brief 缁樺埗妞渾鐨?4 涓绉扮偣
 *
 * 鍒╃敤妞渾鐨勫洓瀵圭О鎬э紝浠庝竴鐐圭敓鎴愬洓涓偣
 *
 * @param dc 鐩爣 VDC
 * @param x0 妞渾涓績 X 鍧愭爣
 * @param y0 妞渾涓績 Y 鍧愭爣
 * @param x  X 鍋忕Щ閲?
 * @param y  Y 鍋忕Щ閲?
 */
static void vw_put_dot4(VDC* dc, int x0, int y0, int x, int y)
{
	if (x == 0) {
		/* X 涓?0 鏃讹紝鍙湁涓婁笅涓ょ偣 */
		vw_point_xy(dc, x0, y0 + y);
		vw_point_xy(dc, x0, y0 - y);
	}
	else if (y == 0) {
		/* Y 涓?0 鏃讹紝鍙湁宸﹀彸涓ょ偣 */
		vw_point_xy(dc, x0 + x, y0);
		vw_point_xy(dc, x0 - x, y0);
	}
	else {
		/* 涓€鑸儏鍐碉細鍥涗釜瀵圭О鐐?*/
		vw_point_xy(dc, x0 + x, y0 + y);
		vw_point_xy(dc, x0 - x, y0 + y);
		vw_point_xy(dc, x0 + x, y0 - y);
		vw_point_xy(dc, x0 - x, y0 - y);
	}
}

/**
 * @brief 缁樺埗妞渾杈规
 *
 * 浣跨敤涓偣妞渾绠楁硶缁樺埗妞渾杈规
 *
 * @param dc 鐩爣 VDC
 * @param x0 妞渾涓績 X 鍧愭爣
 * @param y0 妞渾涓績 Y 鍧愭爣
 * @param r1 X 鏂瑰悜鍗婅酱闀垮害
 * @param r2 Y 鏂瑰悜鍗婅酱闀垮害
 */
void vw_DrawEllipse(VDC* dc, int x0, int y0, int r1, int r2)
{
	int fxy, fx, fy, incx, incy, temp_x, temp_y;
	unsigned short delta_x, delta_y, distant_a, distant_b, circle_r, dot_start;

	DC_ADDORG(x0, y0);

	distant_a = r1;  /* 闀胯酱 */
	distant_b = r2;  /* 鐭酱 */
	dot_start = 0;

	/* 鐗规畩鎯呭喌锛氱偣 */
	if (distant_a == 0 && distant_a == 0) {
		vw_point_xy(dc, x0, y0);
		return;
	}

	/* 鍒濆鍖栦腑鐐规き鍦嗙畻娉曞弬鏁?*/
	circle_r = (distant_a > distant_b) ? distant_a : distant_b;
	incx = -1;
	incy = 1;
	fy = 1;
	fx = 1 - 2 * circle_r;
	fxy = 0;
	delta_x = 0;
	delta_y = 0;
	temp_x = distant_a;
	temp_y = 0;

	/* 缁樺埗璧峰鐐?*/
	vw_put_dot4(dc, x0, y0, temp_x, temp_y);

	/* 涓偣妞渾绠楁硶涓诲惊鐜?*/
	do {
		if (fxy >= 0) {
			delta_x += distant_a;
			if (delta_x >= circle_r) {
				temp_x += incx;
				delta_x -= circle_r;
				if (temp_x + 1 != distant_a)
					vw_put_dot4(dc, x0, y0, temp_x, temp_y);
			}
			fxy -= abs(fx);
			fx += 2;
			if (fx < 0 || fx >= 3) continue;
			incy = -incy;
			fy = -fy + 2;
			fxy = -fxy;
		}
		else {
			delta_y += distant_b;
			if (delta_y >= circle_r) {
				delta_y -= circle_r;
				temp_y += incy;
				if ((temp_y == 1 || temp_y == 2) && dot_start == 0) {
					vw_put_dot4(dc, x0, y0, distant_a, temp_y);
				}
				else {
					dot_start = 1;
					vw_put_dot4(dc, x0, y0, temp_x, temp_y);
				}
			}
			fxy = fxy + abs(fy);
			fy += 2;
			if (fy < 0 || fy>2) continue;
			incx = -incx;
			fx = -fx + 2;
			fxy = -fxy;
		}
	} while (temp_x);
}

/**
 * @brief 鏄剧ず瀛楃浣嶅浘鍒板瓧浣撶紦鍐插尯
 *
 * 灏嗗瓧绗︾殑浣嶅浘鏁版嵁娓叉煋鍒?FontMem 缂撳啿鍖?
 *
 * @param x         缂撳啿鍖轰腑鐨勮捣濮?X 鍧愭爣
 * @param y         缂撳啿鍖轰腑鐨勮捣濮?Y 鍧愭爣
 * @param color     瀛楃棰滆壊
 * @param font_data 瀛椾綋浣嶅浘鏁版嵁鎸囬拡
 * @param size      浣嶅浘鏁版嵁瀛楄妭鏁?
 * @param w         瀛楃瀹藉害
 * @param h         瀛楃楂樺害
 */
static void showchar(int x, int y, unsigned int color, unsigned char* font_data, int size, int w, int h)
{
	int x1, y1, x2, i;
	unsigned char pattern;

	x1 = x;
	y1 = y;
	x2 = 0;

	/* 閫愬瓧鑺傚鐞嗕綅鍥炬暟鎹?*/
	while (size--) {
		pattern = *font_data++;
		if (pattern) {
			/* 闈為浂瀛楄妭锛氶€愪綅澶勭悊 */
			i = 8;
			while (i--) {
				if (pattern & 0x80)
					FontMem[y1 * MAX_FONT_SIZE + x1] = color;
				x2++;
				/* 鎹㈣澶勭悊 */
				if (x2 == w) {
					x1 = x;
					h--;
					if (h == 0)
						return;
					y1++;
					x2 = 0;
				}
				else {
					x1++;
				}
				pattern <<= 1;
			}
		}
		else {
			/* 闆跺瓧鑺傦細璺宠繃 8 涓儚绱?*/
			x2 += 8;
			while (x2 >= w) {
				h--;
				if (!h) return;
				y1++;
				x2 -= w;
			}
			x1 = x + x2;
		}
	}
}

/**
 * @brief 涓哄瓧绗︽坊鍔犺竟妗嗘晥鏋?
 *
 * 鍦ㄥ凡娓叉煋鐨勫瓧绗﹀懆鍥存坊鍔犺竟妗?
 * 鐢ㄤ簬 FONT_BORDER 瀛椾綋鏁堟灉
 *
 * @param w        瀛楃瀹藉害
 * @param h        瀛楃楂樺害
 * @param fgcolor  鍓嶆櫙鑹诧紙瀛楃棰滆壊锛?
 * @param border   杈规棰滆壊
 */
static void drawborderchar(int w, int h, unsigned int fgcolor, unsigned int border)
{
	int x, y;
	unsigned int* p;

	/* 鎵弿姣忎釜瀛楃鍍忕礌 */
	for (y = 1;y <= h;y++) {
		for (x = 1;x <= w;x++) {
			if (FontMem[y * MAX_FONT_SIZE + x] == fgcolor) {
				/* 鍦ㄥ瓧绗﹀儚绱犲懆鍥存坊鍔犺竟妗嗗儚绱?*/
				/* 涓婅竟涓変釜鍍忕礌 */
				p = &FontMem[(y - 1) * MAX_FONT_SIZE + (x - 1)];
				if (*p != fgcolor) *p = border;
				if (*++p != fgcolor) *p = border;
				if (*++p != fgcolor) *p = border;
				/* 宸﹀彸涓や釜鍍忕礌 */
				p = &FontMem[(y)*MAX_FONT_SIZE + (x - 1)];
				if (*p != fgcolor) *p = border;
				p += 2;
				if (*p != fgcolor) *p = border;
				/* 涓嬭竟涓変釜鍍忕礌 */
				p = &FontMem[(y + 1) * MAX_FONT_SIZE + (x - 1)];
				if (*p != fgcolor) *p = border;
				if (*++p != fgcolor) *p = border;
				if (*++p != fgcolor) *p = border;
			}
		}
	}
}

/**
 * @brief 鏂滀綋瀛楃殑鍊炬枩鍋忕Щ琛?
 *
 * 鐢ㄤ簬瀹炵幇鏂滀綋鏁堟灉锛屾牴鎹鍙风‘瀹氭按骞冲亸绉婚噺
 * 琛ㄤ腑鐨勫€间娇寰楀瓧绗﹀憟鐜板悜鍙冲€炬枩鐨勬晥鏋?
 */
static const unsigned char tilt_table[32] = {
	0,0,0,0,0,1,1,1,1,2,2,2,2,2,3,3,
	3,3,4,4,4,4,5,5,5,5,5,6,6,6,6,7
};

/**
 * @brief 鑾峰彇瀛椾綋楂樺害
 *
 * @param font 瀛椾綋绫诲瀷锛堢洰鍓嶅浐瀹氳繑鍥?16锛?
 * @return 瀛椾綋楂樺害
 */
static int GetFontHeight_os(int font)
{
	return 16;
}

/**
 * @brief 鑾峰彇瀛楃鐨勫瓧浣撴暟鎹?
 *
 * 鏍规嵁 GB2312 缂栫爜鑾峰彇瀛楃鐨勪綅鍥炬暟鎹?
 *
 * @param c          瀛楃缂栫爜锛圓SCII 鎴?GB2312锛?
 * @param font       瀛椾綋绫诲瀷
 * @param ppCharData 杈撳嚭锛氬瓧浣撴暟鎹寚閽?
 * @param width      杈撳嚭锛氬瓧绗﹀搴?
 * @param height     杈撳嚭锛氬瓧绗﹂珮搴?
 * @return 瀛椾綋鏁版嵁鐨勫瓧鑺傛暟
 */
static int GetFontData_os(unsigned short c, int font, unsigned char** ppCharData, int* width, int* height)
{
	unsigned char* p;

	(void)font;
	*height = 16;

	if (c < 0x80) {
		p = ascii8 + c * 16;
		*width = 8;
		*ppCharData = p;
		return 16;
	}
	else {
		unsigned char c1 = c >> 8;
		unsigned char c2 = (unsigned char)c;
		int index;

		if (c1 < 0xb0)
			index = (c1 - 0xa1) * 94 + (c2 - 0xa1);
		else
			index = (c1 - 0xa7) * 94 + (c2 - 0xa1);

		p = gbfont16 + index * 32;
		*width = 16;
		*ppCharData = p;
		return 32;
	}
}

/**
 * @brief 娓叉煋鍗曚釜瀛楃鍒扮洰鏍?VDC
 *
 * 灏嗗瓧绗︽覆鏌撳埌鐩爣 VDC 鐨勬寚瀹氫綅缃?
 * 鏀寔澶氱瀛椾綋鏁堟灉锛堢矖浣撱€佹枩浣撱€佷笅鍒掔嚎銆佽竟妗嗭級
 *
 * @param dc    鐩爣 VDC
 * @param c     瀛楃缂栫爜锛圓SCII 鎴?GB2312锛?
 * @param x     鐩爣 X 鍧愭爣
 * @param y     鐩爣 Y 鍧愭爣
 * @param mode  缁樺埗妯″紡
 * @param pw    杈撳嚭锛氬瓧绗﹀搴?
 */
static void DispFont(VDC* dc, unsigned short c, int x, int y, int mode, int* pw)
{
	unsigned int fgcolor, bgcolor;
	int i, w, h, num, font, hx;
	unsigned char* addr;

	fgcolor = dc->fgcolor;
	bgcolor = dc->bgcolor;
	font = dc->font;

	/* 绮剧伒妯″紡鎴栬竟妗嗗瓧浣擄細閫夋嫨涓€涓笉涓庡墠鏅壊/杈规鑹插啿绐佺殑鑳屾櫙鑹?*/
	if (mode == DRAW_SPRITE || (font & FONT_BORDER)) {
		for (i = 0;i < 0x100;i++) {
			if (i != fgcolor && i != dc->bordercolor) {
				bgcolor = i;
				break;
			}
		}
		FontDc.keycolor = bgcolor;
	}

	/* 鑾峰彇瀛椾綋淇℃伅 */
	hx = GetFontHeight_os(font);
	num = GetFontData_os(c, font, &addr, &w, &h);

	/* 娓呯┖瀛椾綋缂撳啿鍖哄苟娓叉煋瀛楃 */
	wmemset(&FontMem[MAX_FONT_SIZE], bgcolor, hx * MAX_FONT_SIZE);
	showchar(1, hx - h + 1, fgcolor, addr, num, w, h);

	/* 澶勭悊绮椾綋鏁堟灉锛氬啀娆℃覆鏌撲竴涓儚绱犲亸绉?*/
	if (font & FONT_BOLD) {
		showchar(2, hx - h + 1, fgcolor, addr, num, w, h);
		w++;
	}
	*pw = w;

	/* 澶勭悊杈规鏁堟灉 */
	if (font & FONT_BORDER) {
		FontDc.keycolor = bgcolor;
		/* 娓呯┖杈规鍖哄煙 */
		wmemset(FontMem, bgcolor, MAX_FONT_SIZE);
		wmemset(&FontMem[(hx + 1) * MAX_FONT_SIZE], bgcolor, MAX_FONT_SIZE);
		/* 缁樺埗杈规 */
		drawborderchar(w, hx, fgcolor, dc->bordercolor);
		/* 杈撳嚭鍒扮洰鏍?VDC */
		if (font & FONT_ITALIC) {
			/* 鏂滀綋+杈规锛氶€愯鍊炬枩杈撳嚭 */
			for (i = 0;i < hx + 2;i++)
				vw_bitblt(dc, x + tilt_table[hx + 1 - i] - 1, y + i - 1, w + 2, 1, &FontDc, 0, i, DRAW_SPRITE);
		}
		else
			vw_bitblt(dc, x - 1, y - 1, w + 2, hx + 2, &FontDc, 0, 0, DRAW_SPRITE);
	}
	else {
		/* 鏃犺竟妗嗘ā寮?*/
		/* 澶勭悊涓嬪垝绾挎晥鏋?*/
		if (font & FONT_UNDERLINE)
			wmemset(&FontMem[(hx - 1) * MAX_FONT_SIZE + 1], fgcolor, w);

		/* 杈撳嚭鍒扮洰鏍?VDC */
		if (font & FONT_ITALIC) {
			/* 鏂滀綋锛氶€愯鍊炬枩杈撳嚭 */
			for (i = 0;i < hx;i++)
				vw_bitblt(dc, x + tilt_table[hx - i], y + i, w, 1, &FontDc, 1, i + 1, mode);
		}
		else
			vw_bitblt(dc, x, y, w, hx, &FontDc, 1, 1, mode);
	}
}

/**
 * @brief 浠?GB2312 缂栫爜瀛楃涓蹭腑鑾峰彇涓€涓瓧绗?
 *
 * 鏀寔娣峰悎 ASCII 鍜?GB2312 缂栫爜鐨勫瓧绗︿覆
 *
 * @param ps 鎸囧悜瀛楃涓叉寚閽堢殑鎸囬拡锛堜細琚洿鏂帮級
 * @return 瀛楃缂栫爜锛圓SCII 鎴?GB2312锛?
 */
static unsigned short i_GetUniFromGbx(const char** ps)
{
	unsigned char* p, c, c2;

	p = (unsigned char*)*ps;
	c = *p++;
	if (c == 0)
		return 0;

	/* ASCII 瀛楃 */
	if (c < 0x80) {
		(*ps)++;
		return c;
	}

	/* GB2312 姹夊瓧 */
	c2 = *p++;
	if (c >= 0xa1 && c <= 0xfe && c2 >= 0xa1 && c2 <= 0xfe) {
		(*ps) += 2;
		return (c << 8) | c2;
	}

	/* 鏃犳晥缂栫爜锛氳繑鍥為棶鍙?*/
	(*ps)++;
	return '?';
}

/**
 * @brief 杈撳嚭鏂囨湰瀛楃涓?
 *
 * 鍦ㄦ寚瀹氫綅缃緭鍑烘枃鏈瓧绗︿覆
 * 鏀寔娣峰悎 ASCII 鍜?GB2312 缂栫爜
 *
 * @param dc     鐩爣 VDC
 * @param font_x 璧峰 X 鍧愭爣
 * @param font_y 璧峰 Y 鍧愭爣
 * @param p      鏂囨湰瀛楃涓叉寚閽?
 * @param num    瀛楃鏁伴檺鍒讹紙-1 琛ㄧず涓嶉檺鍒讹級
 * @param mode   缁樺埗妯″紡
 */
void vw_TextOut(VDC* dc, int font_x, int font_y, const char* p, int num, int mode)
{
	const char* pe;
	int w;

	DC_ADDORG(font_x, font_y);

	/* 纭畾瀛楃涓茬粨鏉熶綅缃?*/
	if (num >= 0)
		pe = p + num;
	else
		pe = (char*)-1;

	/* 閫愬瓧绗﹁緭鍑?*/
	while (*p && p < pe) {
		if (font_x > dc->clip.x1) break;  /* 瓒呭嚭鍓垏鍖哄煙鍙宠竟鐣?*/
		DispFont(dc, i_GetUniFromGbx(&p), font_x, font_y, mode, &w);
		font_x += w;
	}
}

/**
 * @brief 鍐呴儴娓呴櫎鐭╁舰鍖哄煙鍑芥暟
 *
 * 鐢ㄨ儗鏅壊濉厖鐭╁舰鍖哄煙
 *
 * @param dc 鐩爣 VDC
 * @param x0 鐭╁舰宸︿笂瑙?X 鍧愭爣
 * @param y0 鐭╁舰宸︿笂瑙?Y 鍧愭爣
 * @param x1 鐭╁舰鍙充笅瑙?X 鍧愭爣
 * @param y1 鐭╁舰鍙充笅瑙?Y 鍧愭爣
 */
static void vw_clearrect(VDC* dc, int x0, int y0, int x1, int y1)
{
	int t;

	/* 瑙勮寖鍖栧潗鏍?*/
	if (y0 > y1) {
		t = y0;
		y0 = y1;
		y1 = t;
	}
	if (x0 > x1) {
		t = x0;
		x0 = x1;
		x1 = t;
	}

	/* 鍓垏鍖哄煙妫€娴?*/
	if (x0 > dc->clip.x1 || x1 < dc->clip.x0) return;
	if (y0 > dc->clip.y1 || y1 < dc->clip.y0) return;

	/* 瑁佸壀鍒板壀鍒囧尯鍩?*/
	if (x0 < dc->clip.x0) x0 = dc->clip.x0;
	if (x1 > dc->clip.x1) x1 = dc->clip.x1;
	if (y0 < dc->clip.y0) y0 = dc->clip.y0;
	if (y1 > dc->clip.y1) y1 = dc->clip.y1;

	/* 閫愯娓呴櫎 */
	while (y0 <= y1) {
		vw_clearline(dc, x0, x1, y0);
		y0++;
	}
}

/**
 * @brief 娓呴櫎鐭╁舰鍖哄煙
 *
 * 鐢ㄨ儗鏅壊濉厖鎸囧畾鐨勭煩褰㈠尯鍩?
 *
 * @param dc 鐩爣 VDC
 * @param x0 鐭╁舰宸︿笂瑙?X 鍧愭爣
 * @param y0 鐭╁舰宸︿笂瑙?Y 鍧愭爣
 * @param x1 鐭╁舰鍙充笅瑙?X 鍧愭爣
 * @param y1 鐭╁舰鍙充笅瑙?Y 鍧愭爣
 */
void vw_ClearRect(VDC* dc, int x0, int y0, int x1, int y1)
{
	DC_ADDORG(x0, y0);
	DC_ADDORG(x1, y1);
	vw_clearrect(dc, x0, y0, x1, y1);
}

/**
 * @brief 娓呴櫎鍓垏鍖哄煙
 *
 * 鐢ㄨ儗鏅壊濉厖鏁翠釜鍓垏鍖哄煙
 *
 * @param dc 鐩爣 VDC
 */
void vw_ClearArea(VDC* dc)
{
	int x0, y0, x1, y1;

	x0 = dc->clip.x0;
	y0 = dc->clip.y0;
	x1 = dc->clip.x1;
	y1 = dc->clip.y1;

	while (y0 <= y1) {
		vw_clearline(dc, x0, x1, y0);
		y0++;
	}
}

/**
 * @brief 璁剧疆鍘熺偣鍋忕Щ
 *
 * 璁剧疆 VDC 鐨勫師鐐瑰潗鏍囷紝鍚庣画鎵€鏈夌粯鍥炬搷浣滅殑鍧愭爣閮戒細鍔犱笂姝ゅ亸绉?
 * 鐢ㄤ簬瀹炵幇绐楀彛婊氬姩绛夋晥鏋?
 *
 * @param dc 鐩爣 VDC
 * @param x  鍘熺偣 X 鍋忕Щ
 * @param y  鍘熺偣 Y 鍋忕Щ
 */
void vw_SetOrg(VDC* dc, int x, int y)
{
	dc->org_x = x;
	dc->org_y = y;
}

/**
 * @brief 璁剧疆缁樺浘鍖哄煙
 *
 * 璁剧疆 VDC 鐨勫師鐐瑰拰鍓垏鍖哄煙
 * 鍘熺偣璁句负 (x0, y0)锛屽壀鍒囧尯鍩熶负 (x0, y0) 鍒?(x1, y1)
 *
 * @param dc 鐩爣 VDC
 * @param x0 鍖哄煙宸︿笂瑙?X 鍧愭爣
 * @param y0 鍖哄煙宸︿笂瑙?Y 鍧愭爣
 * @param x1 鍖哄煙鍙充笅瑙?X 鍧愭爣
 * @param y1 鍖哄煙鍙充笅瑙?Y 鍧愭爣
 */
void vw_SetArea(VDC* dc, int x0, int y0, int x1, int y1)
{
	int t;

	/* 瑙勮寖鍖栧潗鏍?*/
	if (y0 > y1) {
		t = y0;
		y0 = y1;
		y1 = t;
	}
	if (x0 > x1) {
		t = x0;
		x0 = x1;
		x1 = t;
	}

	/* 璁剧疆鍘熺偣 */
	dc->org_x = x0;
	dc->org_y = y0;

	/* 妫€鏌ユ槸鍚﹀畬鍏ㄥ湪 VDC 澶?*/
	if (x1 < 0 || x0 >= dc->width || y1 < 0 || y0 >= dc->height) {
		dc->clip.x0 = dc->clip.x1 = dc->clip.y0 = dc->clip.y1 = 0;
		return;
	}

	/* 瑁佸壀鍒?VDC 杈圭晫 */
	if (x0 < 0) x0 = 0;
	if (x1 >= dc->width) x1 = dc->width - 1;
	if (y0 < 0) y0 = 0;
	if (y1 >= dc->height) y1 = dc->height - 1;

	/* 璁剧疆鍓垏鍖哄煙 */
	dc->clip.x0 = x0;
	dc->clip.x1 = x1;
	dc->clip.y0 = y0;
	dc->clip.y1 = y1;
}

/**
 * @brief 鍒濆鍖栧浘褰㈠簱
 *
 * 鍒濆鍖栧瓧浣撴覆鏌撲笓鐢?VDC
 * 鍦ㄤ娇鐢ㄥ浘褰㈠簱鍓嶅繀椤昏皟鐢?
 */
void vw_Init()
{
	FontDcInit();
}

/**
 * @brief 璁剧疆鍓嶆櫙鑹?
 *
 * @param dc    鐩爣 VDC
 * @param color 鏂扮殑鍓嶆櫙鑹?
 * @return 鏃х殑鍓嶆櫙鑹?
 */
int vw_SetFgColor(VDC* dc, unsigned int color)
{
	unsigned int t = dc->fgcolor;
	dc->fgcolor = color;
	return t;
}

/**
 * @brief 璁剧疆鑳屾櫙鑹?
 *
 * @param dc    鐩爣 VDC
 * @param color 鏂扮殑鑳屾櫙鑹?
 * @return 鏃х殑鑳屾櫙鑹?
 */
int vw_SetBgColor(VDC* dc, unsigned int color)
{
	unsigned int t = dc->bgcolor;
	dc->bgcolor = color;
	return t;
}

/**
 * @brief 璁剧疆閫忔槑鑹?
 *
 * 閫忔槑鑹茬敤浜庣簿鐏垫ā寮忥紙DRAW_SPRITE锛夌粯鍒?
 *
 * @param dc    鐩爣 VDC
 * @param color 鏂扮殑閫忔槑鑹?
 * @return 鏃х殑閫忔槑鑹?
 */
int vw_SetKeyColor(VDC* dc, unsigned int color)
{
	unsigned int t = dc->keycolor;
	dc->keycolor = color;
	return t;
}

/**
 * @brief 璁剧疆缁樺浘妯″紡
 *
 * @param dc   鐩爣 VDC
 * @param mode 缁樺浘妯″紡锛圖RAW_COPY, DRAW_XOR, DRAW_BROKEN 绛夛級
 */
void vw_SetDrawMode(VDC* dc, int mode)
{
	dc->draw_mode = mode;
}

/**
 * @brief 璁剧疆瀛椾綋灞炴€?
 *
 * 瀛椾綋灞炴€у彲浠ユ槸浠ヤ笅鏍囧織鐨勭粍鍚堬細
 *   - FONT_MEDIUM: 涓瓑瀛椾綋
 *   - FONT_SMALL:  灏忓瓧浣?
 *   - FONT_LARGE:  澶у瓧浣?
 *   - FONT_BOLD:   绮椾綋
 *   - FONT_ITALIC: 鏂滀綋
 *   - FONT_UNDERLINE: 涓嬪垝绾?
 *   - FONT_BORDER: 杈规
 *
 * @param dc   鐩爣 VDC
 * @param font 瀛椾綋灞炴€?
 */
void vw_SetFont(VDC* dc, int font)
{
	dc->font = font;
}





