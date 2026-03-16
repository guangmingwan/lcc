typedef unsigned short u16;
#include "utf16togb.h"
#include "mb_gbk2uni.h"

static int utf16_to_gb(u16 utf16, char* d)
{
	if (utf16 < 256) {
		d[0] = (char)utf16;
		return 1;
	}
	d[0] = (char)utf16togb[utf16 * 2];
	char c = (char)utf16togb[utf16 * 2 + 1];
	if (c != 0) {
		d[1] = c;
		return 2;
	}
	return 1;
}

static int utf16_to_utf8(u16 utf16, char* utf8)
{
	if (utf16 < 0x80) {
		*utf8++ = (char)utf16;
		return 1;
	}
	else if (utf16 < 0x800) {
		*utf8++ = (utf16 >> 6) | 0xc0;
		*utf8++ = (utf16 & 0x3f) | 0x80;
		return 2;
	}
	else {
		*utf8++ = (utf16 >> 12) | 0xe0;
		*utf8++ = ((utf16 >> 6) & 0x3F) | 0x80;
		*utf8++ = (utf16 & 0x3f) | 0x80;
		return 3;
	}
}

int utf8_to_gb(char* utf8, char* gb)
{
	unsigned char c, c2, c3;
	unsigned short utf16;
	int len;

	for (;;) {
		c = *utf8++;
		if (c < 0x80) {
			*gb++ = c;
			if (c == 0) {
				return 1;
			}
		}
		else if (c < 0xc0) {
			break;
		}
		else if (c < 0xe0) {
			c2 = *utf8++;
			if (c2 < 0x80 || c2 >= 0xc0) {
				break;
			}
			utf16 = ((c & 0x1f) << 6) | (c2 & 0x3f);
			len = utf16_to_gb(utf16, gb);
			gb += len;
		}
		else if (c < 0xf0) {
			c2 = *utf8++;
			if (c2 < 0x80 || c2 >= 0xc0) {
				break;
			}
			c3 = *utf8++;
			if (c3 < 0x80 || c3 >= 0xc0) {
				break;
			}
			utf16 = ((c & 0xf) << 12) | ((c2 & 0x3f) << 6) | (c3 & 0x3f);
			len = utf16_to_gb(utf16, gb);
			gb += len;
		}
		else {
			break;
		}
	}
	*gb = 0;
	return 0;
}

int gb_to_utf8(char* gb, char* utf8)
{
	unsigned char c, c2;
	unsigned short utf16;
	int len;

	for (;;) {
		c = *gb++;
		if (c < 0x81) {
			*utf8++ = c;
			if (c == 0) {
				return 1;
			}
		}
		else {
			c2 = *gb++;
			if (c2 >= 0x40) {
				c -= 0x81;
				c2 -= 0x40;
				if (c <= 0x7d && c2 <= 0xbe) {
					utf16 = mb_gb2uni_table[c * 0xbf + c2];
					len = utf16_to_utf8(utf16, utf8);
					utf8 += len;
				}
				else {
					break;
				}
			}
			else {
				break;
			}
		}
	}
	*utf8++ = 0;
	return 0;
}

/* 静态缓冲区版本，用于 printf 宏 */
char* utf8_to_gb_static(const char* utf8_str)
{
	static char gb_buf[4096];
	utf8_to_gb((char*)utf8_str, gb_buf);
	return gb_buf;
}
