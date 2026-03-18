#include <stdio.h>
#include "code.h"

#define MAX_INCLUDE 16 // include文件最大嵌套深度
#define MAX_TOK 1024   // token窗大小

extern char SrcName[MAX_PATH];

byte *prog;
TOKEN tok;
static TOKEN toks[MAX_TOK];
int cur_tok, tok_num;
byte *rcp;

static char IncName[MAX_INCLUDE][MAX_PATH];
static int IncLine[MAX_INCLUDE];
static byte *rcps[MAX_INCLUDE], *progs[MAX_INCLUDE];
static int cur_inc;
static int line;

enum
{
	BLANK = 1,
	NEWLINE = 2,
	LETTER = 4,
	DIGIT = 8,
	HEX = 0x10
};
static unsigned char map[256] = {
	/* 000 nul */ 0,
	/* 001 soh */ 0,
	/* 002 stx */ 0,
	/* 003 etx */ 0,
	/* 004 eot */ 0,
	/* 005 enq */ 0,
	/* 006 ack */ 0,
	/* 007 bel */ 0,
	/* 010 bs  */ 0,
	/* 011 ht  */ BLANK,
	/* 012 nl  */ NEWLINE,
	/* 013 vt  */ 0,
	/* 014 ff  */ 0,
	/* 015 cr  */ 0,
	/* 016 so  */ 0,
	/* 017 si  */ 0,
	/* 020 dle */ 0,
	/* 021 dc1 */ 0,
	/* 022 dc2 */ 0,
	/* 023 dc3 */ 0,
	/* 024 dc4 */ 0,
	/* 025 nak */ 0,
	/* 026 syn */ 0,
	/* 027 etb */ 0,
	/* 030 can */ 0,
	/* 031 em  */ 0,
	/* 032 sub */ 0,
	/* 033 esc */ 0,
	/* 034 fs  */ 0,
	/* 035 gs  */ 0,
	/* 036 rs  */ 0,
	/* 037 us  */ 0,
	/* 040 sp  */ BLANK,
	/* 041 !   */ 0,
	/* 042 "   */ 0,
	/* 043 #   */ 0,
	/* 044 $   */ 0,
	/* 045 %   */ 0,
	/* 046 &   */ 0,
	/* 047 '   */ 0,
	/* 050 (   */ 0,
	/* 051 )   */ 0,
	/* 052 *   */ 0,
	/* 053 +   */ 0,
	/* 054 ,   */ 0,
	/* 055 -   */ 0,
	/* 056 .   */ 0,
	/* 057 /   */ 0,
	/* 060 0   */ DIGIT,
	/* 061 1   */ DIGIT,
	/* 062 2   */ DIGIT,
	/* 063 3   */ DIGIT,
	/* 064 4   */ DIGIT,
	/* 065 5   */ DIGIT,
	/* 066 6   */ DIGIT,
	/* 067 7   */ DIGIT,
	/* 070 8   */ DIGIT,
	/* 071 9   */ DIGIT,
	/* 072 :   */ 0,
	/* 073 ;   */ 0,
	/* 074 <   */ 0,
	/* 075 =   */ 0,
	/* 076 >   */ 0,
	/* 077 ?   */ 0,
	/* 100 @   */ 0,
	/* 101 A   */ LETTER | HEX,
	/* 102 B   */ LETTER | HEX,
	/* 103 C   */ LETTER | HEX,
	/* 104 D   */ LETTER | HEX,
	/* 105 E   */ LETTER | HEX,
	/* 106 F   */ LETTER | HEX,
	/* 107 G   */ LETTER,
	/* 110 H   */ LETTER,
	/* 111 I   */ LETTER,
	/* 112 J   */ LETTER,
	/* 113 K   */ LETTER,
	/* 114 L   */ LETTER,
	/* 115 M   */ LETTER,
	/* 116 N   */ LETTER,
	/* 117 O   */ LETTER,
	/* 120 P   */ LETTER,
	/* 121 Q   */ LETTER,
	/* 122 R   */ LETTER,
	/* 123 S   */ LETTER,
	/* 124 T   */ LETTER,
	/* 125 U   */ LETTER,
	/* 126 V   */ LETTER,
	/* 127 W   */ LETTER,
	/* 130 X   */ LETTER,
	/* 131 Y   */ LETTER,
	/* 132 Z   */ LETTER,
	/* 133 [   */ 0,
	/* 134 \   */ 0,
	/* 135 ]   */ 0,
	/* 136 ^   */ 0,
	/* 137 _   */ LETTER,
	/* 140 `   */ 0,
	/* 141 a   */ LETTER | HEX,
	/* 142 b   */ LETTER | HEX,
	/* 143 c   */ LETTER | HEX,
	/* 144 d   */ LETTER | HEX,
	/* 145 e   */ LETTER | HEX,
	/* 146 f   */ LETTER | HEX,
	/* 147 g   */ LETTER,
	/* 150 h   */ LETTER,
	/* 151 i   */ LETTER,
	/* 152 j   */ LETTER,
	/* 153 k   */ LETTER,
	/* 154 l   */ LETTER,
	/* 155 m   */ LETTER,
	/* 156 n   */ LETTER,
	/* 157 o   */ LETTER,
	/* 160 p   */ LETTER,
	/* 161 q   */ LETTER,
	/* 162 r   */ LETTER,
	/* 163 s   */ LETTER,
	/* 164 t   */ LETTER,
	/* 165 u   */ LETTER,
	/* 166 v   */ LETTER,
	/* 167 w   */ LETTER,
	/* 170 x   */ LETTER,
	/* 171 y   */ LETTER,
	/* 172 z   */ LETTER,
	/* 173 {   */ 0,
	/* 174 |   */ 0,
	/* 175 }   */ 0,
	/* 176 ~   */ 0,
	/* 177 del */ 0};

static int is_char(byte c)
{
	if (c >= ' ')
		return 1;
	return 0;
}

static int is_hex(byte c)
{
	if (c >= '0' && c <= '9')
		return c - '0';
	if (c >= 'A' && c <= 'F')
		return c - 'A' + 10;
	if (c >= 'a' && c <= 'f')
		return c - 'a' + 10;
	return -1;
}

static int is_oct(byte c)
{
	if (c >= '0' && c <= '7')
		return c - '0';
	return -1;
}

extern int is_include;
extern int preset_length;
extern char preset_string[0x10000];
extern int utf8_to_gb(char *utf8, char *gb);
extern int source_encoding;
// 从rcp开始读一个token，到toks[i]
// 忽略最开始遇到的BLANK（空格或跳格）
// 遇到注释会自动忽略
// 遇到换行会返回（注释中的换行例外）
static int read_token(int i)
{
	int j, esc, str_len;
	byte *temp;
	double f, dd;
	float ff;
	byte *sss;
	int fu;

	toks[i].cur_inc = cur_inc;
	toks[i].name[0] = 0;
	toks[i].name[1] = 0;
	toks[i].val = 0;
	for (;;)
	{
		for (;;)
		{
			if (*rcp == 0)
			{
				toks[i].type = FEND;
				toks[i].line = line;
				return FEND;
			}
			if (map[*rcp] & BLANK)
				rcp++; // 仅空格和TAB是BLANK
			else
				break;
		}
		switch (*rcp++)
		{
		case '/':
			if (*rcp == '*')
			{
				int c = 0;
				for (rcp++; *rcp != '/' || c != '*';)
				{
					if (*rcp == 0)
						serror(4, line);
					if (map[*rcp] & NEWLINE)
						line++;
					c = *rcp++;
				}
				rcp++;
				continue;
			}
			else if (*rcp == '/')
			{
				for (rcp++;; rcp++)
				{
					if (*rcp == 0)
						break;
					if (map[*rcp] & NEWLINE)
						break;
				}
				continue;
			}
			else
				goto delim;
		case '0':
		case '1':
		case '2':
		case '3':
		case '4':
		case '5':
		case '6':
		case '7':
		case '8':
		case '9':
		{
			unsigned int n = 0;
			temp = rcp - 1;
			if (*temp == '0' && (*rcp == 'x' || *rcp == 'X'))
			{
				int d;
				while (*++rcp)
				{
					if (map[*rcp] & DIGIT)
						d = *rcp - '0';
					else if (*rcp >= 'a' && *rcp <= 'f')
						d = *rcp - 'a' + 10;
					else if (*rcp >= 'A' && *rcp <= 'F')
						d = *rcp - 'A' + 10;
					else
						break;
					n = (n << 4) + d;
				}
				if (rcp - temp <= 2)
					serror(1, line);
			}
			else if (*temp == '0')
			{
				int err = 0;
				if (*rcp == '.')
					goto xxx;
				for (; map[*rcp] & DIGIT; rcp++)
				{
					if (*rcp == '8' || *rcp == '9')
						err = 1;
					n = (n << 3) + (*rcp - '0');
				}
				if (err)
					serror(2, line);
			}
			else
			{
			xxx:
				sss = rcp;
				f = *temp - '0';
				for (n = *temp - '0'; map[*rcp] & DIGIT;)
				{
					int d = *rcp++ - '0';
					n = 10 * n + d;
					f = 10 * f + d;
				}
				if (*rcp == 'e' || *rcp == 'E')
				{
					goto xxx2;
				}
				else if (*rcp == '.')
				{
					rcp = sss;
					for (f = *(rcp - 1) - '0'; map[*rcp] & DIGIT;)
					{
						int d = *rcp++ - '0';
						f = 10 * f + d;
					}
					rcp++;
					for (dd = 0.1; map[*rcp] & DIGIT;)
					{
						int d = *rcp++ - '0';
						f = f + d * dd;
						dd /= 10.0;
					}
					if (*rcp == 'e' || *rcp == 'E')
					{
					xxx2:
						fu = 0;
						rcp++;
						if (*rcp == '+')
							rcp++;
						else if (*rcp == '-')
						{
							rcp++;
							fu = 1;
						}
						if (!(map[*rcp] & DIGIT))
							serror(61, line);
						for (n = 0; map[*rcp] & DIGIT;)
						{
							int d = *rcp++ - '0';
							n = 10 * n + d;
						}
						if (fu)
						{
							while (n)
							{
								f /= 10;
								n--;
							}
						}
						else
						{
							while (n)
							{
								f *= 10;
								n--;
							}
						}
					}
					ff = (float)f;
					n = *(int *)(&ff);
					if (((((unsigned int)n) >> 23) & 0xff) == 0xff)
						serror(60, line);
					toks[i].name[1] = 1;
				}
			}
			toks[i].type = ICON;
			toks[i].val = n;
			toks[i].line = line;
		}
		break;
		case 'a':
			if (rcp[0] == 'd' &&
				rcp[1] == 'd' &&
				rcp[2] == 'r' &&
				!(map[rcp[3]] & (DIGIT | LETTER)))
			{
				rcp += 3;
				toks[i].type = TYPE;
				toks[i].name[0] = P_CHAR; // debug:XLONG -> P_CHAR
				toks[i].line = line;
				break;
			}
			goto id;
		case 'b':
			if (rcp[0] == 'r' && rcp[1] == 'e' && rcp[2] == 'a' && rcp[3] == 'k' && !(map[rcp[4]] & (DIGIT | LETTER)))
			{
				rcp += 4;
				toks[i].type = KEYWORD;
				toks[i].name[0] = BREAK;
				toks[i].line = line;
				break;
			}
			goto id;
		case 'c':
			// deubg:加入char*和char *
			/*if (rcp[0] == 'h' && rcp[1] == 'a' && rcp[2] == 'r' && rcp[3] == '*' &&
						!(map[rcp[4]] & (DIGIT | LETTER))) {
				rcp+=4;
				toks[i].type=TYPE;
				toks[i].name[0]=P_CHAR;//XLONG -> P_CHAR
				toks[i].line=line;
				break;
			}
			if (rcp[0] == 'h' && rcp[1] == 'a' && rcp[2] == 'r' && (rcp[3] == ' ' || rcp[3] == '\t') && rcp[4] == '*' &&
						!(map[rcp[5]] & (DIGIT | LETTER))) {
				rcp+=5;
				toks[i].type=TYPE;
				toks[i].name[0]=P_CHAR;//XLONG -> P_CHAR
				toks[i].line=line;
				break;
			}*/
			if (rcp[0] == 'h' &&
				rcp[1] == 'a' &&
				rcp[2] == 'r' &&
				!(map[rcp[3]] & (DIGIT | LETTER)))
			{
				rcp += 3;
				toks[i].type = TYPE;
				toks[i].name[0] = XCHAR;
				toks[i].line = line;
				break;
			}
			if (rcp[0] == 'a' &&
				rcp[1] == 's' &&
				rcp[2] == 'e' &&
				!(map[rcp[3]] & (DIGIT | LETTER)))
			{
				rcp += 3;
				toks[i].type = KEYWORD;
				toks[i].name[0] = CASE;
				toks[i].line = line;
				break;
			}
			if (rcp[0] == 'o' && rcp[1] == 'n' && rcp[2] == 't' && rcp[3] == 'i' && rcp[4] == 'n' && rcp[5] == 'u' && rcp[6] == 'e' && !(map[rcp[7]] & (DIGIT | LETTER)))
			{
				rcp += 7;
				toks[i].type = KEYWORD;
				toks[i].name[0] = CONTINUE;
				toks[i].line = line;
				break;
			}
			goto id;
		case 'd':
			if (rcp[0] == 'o' && !(map[rcp[1]] & (DIGIT | LETTER)))
			{
				rcp++;
				toks[i].type = KEYWORD;
				toks[i].name[0] = DO;
				toks[i].line = line;
				break;
			}
			if (rcp[0] == 'e' && rcp[1] == 'f' && rcp[2] == 'a' && rcp[3] == 'u' && rcp[4] == 'l' && rcp[5] == 't' && !(map[rcp[6]] & (DIGIT | LETTER)))
			{
				rcp += 6;
				toks[i].type = KEYWORD;
				toks[i].name[0] = DEFAULT;
				toks[i].line = line;
				break;
			}
			goto id;
		case 'e':
			if (rcp[0] == 'l' && rcp[1] == 's' && rcp[2] == 'e' && !(map[rcp[3]] & (DIGIT | LETTER)))
			{
				rcp += 3;
				toks[i].type = KEYWORD;
				toks[i].name[0] = ELSE;
				toks[i].line = line;
				break;
			}
			if (rcp[0] == 'x' && rcp[1] == 't' && rcp[2] == 'e' && rcp[3] == 'r' && rcp[4] == 'n' && !(map[rcp[5]] & (DIGIT | LETTER)))
			{
				rcp += 5;
				toks[i].type = KEYWORD;
				toks[i].name[0] = EXTERN;
				toks[i].line = line;
				break;
			}
			if (rcp[0] == 'n' && rcp[1] == 'u' && rcp[2] == 'm' && !(map[rcp[3]] & (DIGIT | LETTER)))
			{
				rcp += 3;
				toks[i].type = KEYWORD;
				toks[i].name[0] = ENUM;
				toks[i].line = line;
				break;
			}
			goto id;
		case 'f':
			if (rcp[0] == 'o' &&
				rcp[1] == 'r' &&
				!(map[rcp[2]] & (DIGIT | LETTER)))
			{
				rcp += 2;
				toks[i].type = KEYWORD;
				toks[i].name[0] = FOR;
				toks[i].line = line;
				break;
			}
			if (rcp[0] == 'l' && rcp[1] == 'o' && rcp[2] == 'a' && rcp[3] == 't' && !(map[rcp[4]] & (DIGIT | LETTER)))
			{
				rcp += 4;
				toks[i].type = TYPE;
				toks[i].name[0] = XFLOAT;
				toks[i].line = line;
				break;
			}
			goto id;
		case 'g':
			if (rcp[0] == 'o' &&
				rcp[1] == 't' &&
				rcp[2] == 'o' &&
				!(map[rcp[3]] & (DIGIT | LETTER)))
			{
				rcp += 3;
				toks[i].type = KEYWORD;
				toks[i].name[0] = GOTO;
				toks[i].line = line;
				break;
			}
			goto id;
		case 'i':
			if (rcp[0] == 'f' && !(map[rcp[1]] & (DIGIT | LETTER)))
			{
				rcp += 1;
				toks[i].type = KEYWORD;
				toks[i].name[0] = IF;
				toks[i].line = line;
				break;
			}
			if (rcp[0] == 'n' &&
				rcp[1] == 't' &&
				!(map[rcp[2]] & (DIGIT | LETTER)))
			{
				rcp += 2;
				toks[i].type = TYPE;
				toks[i].name[0] = XINT;
				toks[i].line = line;
				break;
			}
			goto id;
		case 'l':
			if (rcp[0] == 'o' &&
				rcp[1] == 'n' &&
				rcp[2] == 'g' &&
				!(map[rcp[3]] & (DIGIT | LETTER)))
			{
				rcp += 3;
				toks[i].type = TYPE;
				toks[i].name[0] = XLONG;
				toks[i].line = line;
				break;
			}
			goto id;
		case 'r':
			if (rcp[0] == 'e' && rcp[1] == 't' && rcp[2] == 'u' && rcp[3] == 'r' && rcp[4] == 'n' && !(map[rcp[5]] & (DIGIT | LETTER)))
			{
				rcp += 5;
				toks[i].type = KEYWORD;
				toks[i].name[0] = RETURN;
				toks[i].line = line;
				break;
			}
			goto id;
		case 's':
			if (rcp[0] == 't' && rcp[1] == 'r' && rcp[2] == 'u' && rcp[3] == 'c' && rcp[4] == 't' && !(map[rcp[5]] & (DIGIT | LETTER)))
			{
				rcp += 5;
				toks[i].type = KEYWORD;
				toks[i].name[0] = STRUCT;
				toks[i].line = line;
				break;
			}
			if (rcp[0] == 'i' && rcp[1] == 'z' && rcp[2] == 'e' && rcp[3] == 'o' && rcp[4] == 'f' && !(map[rcp[5]] & (DIGIT | LETTER)))
			{
				rcp += 5;
				toks[i].type = DELIMITER;
				toks[i].name[0] = SIZEOF;
				toks[i].line = line;
				break;
			}
			if (rcp[0] == 't' && rcp[1] == 'a' && rcp[2] == 't' && rcp[3] == 'i' && rcp[4] == 'c' && !(map[rcp[5]] & (DIGIT | LETTER)))
			{
				rcp += 5;
				toks[i].type = TYPE;
				toks[i].name[0] = STATIC;
				toks[i].line = line;
				break;
			}
			if (rcp[0] == 'w' && rcp[1] == 'i' && rcp[2] == 't' && rcp[3] == 'c' && rcp[4] == 'h' && !(map[rcp[5]] & (DIGIT | LETTER)))
			{
				rcp += 5;
				toks[i].type = KEYWORD;
				toks[i].name[0] = SWITCH;
				toks[i].line = line;
				break;
			}
			goto id;
		case 't':
			if (rcp[0] == 'y' && rcp[1] == 'p' && rcp[2] == 'e' && rcp[3] == 'd' && rcp[4] == 'e' && rcp[5] == 'f' && !(map[rcp[6]] & (DIGIT | LETTER)))
			{
				rcp += 6;
				toks[i].type = KEYWORD;
				toks[i].name[0] = TYPEDEF;
				toks[i].line = line;
				break;
			}
			goto id;
		case 'v':
			if (rcp[0] == 'o' &&
				rcp[1] == 'i' &&
				rcp[2] == 'd' &&
				!(map[rcp[3]] & (DIGIT | LETTER)))
			{
				rcp += 3;
				toks[i].type = TYPE;
				toks[i].name[0] = XVOID;
				toks[i].line = line;
				break;
			}
			goto id;
		case 'w':
			if (rcp[0] == 'h' && rcp[1] == 'i' && rcp[2] == 'l' && rcp[3] == 'e' && !(map[rcp[4]] & (DIGIT | LETTER)))
			{
				rcp += 4;
				toks[i].type = KEYWORD;
				toks[i].name[0] = WHILE;
				toks[i].line = line;
				break;
			}
			goto id;
		case '_': //__PFUNC
			if (rcp[0] == '_' && rcp[1] == 'P' && rcp[2] == 'F' && rcp[3] == 'U' && rcp[4] == 'N' && rcp[5] == 'C' && !(map[rcp[6]] & (DIGIT | LETTER)))
			{
				rcp += 6;
				toks[i].type = KEYWORD;
				toks[i].name[0] = PFUNC;
				toks[i].line = line;
				break;
			}
			if (rcp[0] == 'P' && rcp[1] == 'U' && rcp[2] == 'S' && rcp[3] == 'H' && !(map[rcp[4]] & (DIGIT | LETTER)))
			{
				rcp += 4;
				toks[i].type = KEYWORD;
				toks[i].name[0] = PUSH_ARGS;
				toks[i].line = line;
				break;
			}
			/*if (rcp[0] == 'T'
					&& rcp[1] == 'E'
					&& rcp[2] == 'X'
					&& rcp[3] == 'T'
					&& !(map[rcp[4]] & (DIGIT | LETTER))) {
				rcp+=4;
				toks[i].type=ID;
				toks[i].name[0]=TEXT;
				toks[i].line=line;
				break;
			}
			if (rcp[0] == 'G'
					&& rcp[1] == 'B'
					&& rcp[2] == 'U'
					&& rcp[3] == 'F'
					&& !(map[rcp[4]] & (DIGIT | LETTER))) {
				rcp+=4;
				toks[i].type=ID;
				toks[i].name[0]=GBUF;
				toks[i].line=line;
				break;
			}
			if (rcp[0] == 'G'
					&& rcp[1] == 'R'
					&& rcp[2] == 'A'
					&& rcp[3] == 'P'
					&& rcp[4] == 'H'
					&& !(map[rcp[5]] & (DIGIT | LETTER))) {
				rcp+=5;
				toks[i].type=ID;
				toks[i].name[0]=GRAPH;
				toks[i].line=line;
				break;
			}*/
			/*case 'p':
				if (rcp[0] == 'l' && rcp[1] == 'o' && rcp[2] == 'n' && rcp[3] == 'g' &&
							!(map[rcp[4]] & (DIGIT | LETTER))) {
					rcp+=4;
					toks[i].type=TYPE;
					toks[i].name[0]=P_LONG;
					toks[i].line=line;
					break;
				}
				if (rcp[0] == 'i' && rcp[1] == 'n' && rcp[2] == 't' &&
							!(map[rcp[3]] & (DIGIT | LETTER))) {
					rcp+=3;
					toks[i].type=TYPE;
					toks[i].name[0]=P_INT;
					toks[i].line=line;
					break;
				}*/
			goto id;
		case 'h':
		case 'j':
		case 'k':
		case 'm':
		case 'n':
		case 'o':
		case 'p': // debug:已加入P_INT和P_LONG
		case 'q':
		case 'u':
		case 'x':
		case 'y':
		case 'z':
		case 'A':
		case 'B':
		case 'C':
		case 'D':
		case 'E':
		case 'F':
		case 'G':
		case 'H':
		case 'I':
		case 'J':
		case 'K':
		case 'L':
		case 'M':
		case 'N':
		case 'O':
		case 'P':
		case 'Q':
		case 'R':
		case 'S':
		case 'T':
		case 'U':
		case 'V':
		case 'W':
		case 'X':
		case 'Y':
		case 'Z':
		id:
			toks[i].name[0] = *(rcp - 1);
			j = 1;
			while (map[*rcp] & (DIGIT | LETTER))
			{
				if (j < 31)
					toks[i].name[j++] = *rcp;
				rcp++;
			}
			toks[i].name[j] = 0;
			toks[i].type = ID;
			toks[i].line = line;
			break;
		case '<':
			if (*rcp == '=')
			{
				rcp++;
				toks[i].name[0] = LEQ;
				goto delim2;
			}
			if (*rcp == '<')
			{
				rcp++;
				if (*rcp == '=')
				{
					rcp++;
					toks[i].name[0] = '=';
					toks[i].name[1] = TK_LSHIFT;
					goto delim2;
				}
				toks[i].name[0] = LSHIFT;
				goto delim2;
			}
			goto delim;
		case '>':
			if (*rcp == '=')
			{
				rcp++;
				toks[i].name[0] = GEQ;
				goto delim2;
			}
			if (*rcp == '>')
			{
				rcp++;
				if (*rcp == '=')
				{
					rcp++;
					toks[i].name[0] = '=';
					toks[i].name[1] = TK_RSHIFT;
					goto delim2;
				}
				toks[i].name[0] = RSHIFT;
				goto delim2;
			}
			goto delim;
		case '=':
			if (*rcp == '=')
			{
				rcp++;
				toks[i].name[0] = EQL;
				goto delim2;
			}
			goto delim;
		case '!':
			if (*rcp == '=')
			{
				rcp++;
				toks[i].name[0] = NEQ;
				goto delim2;
			}
			goto delim;
		case '&':
			if (*rcp == '&')
			{
				rcp++;
				toks[i].name[0] = AND;
				goto delim2;
			}
			if (*rcp == '=')
			{
				rcp++;
				toks[i].name[0] = '=';
				toks[i].name[1] = TK_and;
				goto delim2;
			}
			goto delim;
		case '|':
			if (*rcp == '|')
			{
				rcp++;
				toks[i].name[0] = OR;
				goto delim2;
			}
			if (*rcp == '=')
			{
				rcp++;
				toks[i].name[0] = '=';
				toks[i].name[1] = TK_or;
				goto delim2;
			}
			goto delim;
		case '+':
			if (*rcp == '+')
			{
				rcp++;
				toks[i].name[0] = INC;
				goto delim2;
			}
			if (*rcp == '=')
			{
				rcp++;
				toks[i].name[0] = '=';
				toks[i].name[1] = TK_ADD;
				goto delim2;
			}
			goto delim;
		case '-':
			if (*rcp == '-')
			{
				rcp++;
				toks[i].name[0] = DEC;
				goto delim2;
			}
			if (*rcp == '=')
			{
				rcp++;
				toks[i].name[0] = '=';
				toks[i].name[1] = TK_SUB;
				goto delim2;
			}
			goto delim;
		case '\'':
			if (*rcp == '\'')
				serror(9, line);
			esc = 0;
			if (*rcp == '\\')
			{
				rcp++;
				switch (*rcp)
				{
				case 'n':
					esc = '\n';
					break;
				case 't':
					esc = '\t';
					break;
				case 'r':
					esc = '\r';
					break;
				case '\\':
				case '\'':
				case '\"':
					esc = *rcp;
					break;
				/*case '0'://实际应该是8进制
					esc = 0x100;
					break;*/
				case 'x':
				{
					int c;
					if ((c = is_hex(*(rcp + 1))) >= 0)
					{
						esc = c;
						rcp++;
						if ((c = is_hex(*(rcp + 1))) >= 0)
						{
							esc = esc << 4 | c;
							rcp++;
						}
						if (esc == 0)
							esc = 0x100;
					}
					break;
				}
				default:
				{
					int c;
					if ((c = is_oct(*rcp)) >= 0)
					{
						esc = c;
						if ((c = is_oct(*(rcp + 1))) >= 0)
						{
							esc = esc << 3 | c;
							rcp++;
							if ((c = is_oct(*(rcp + 1))) >= 0)
							{
								esc = esc << 3 | c;
								rcp++;
							}
						}
						if (esc == 0)
							esc = 0x100;
					}
					break;
				}
					if (!is_char(*rcp))
						serror(3, line);
				}
			}
			if (esc)
				toks[i].val = esc & 0xff;
			else
			{
				if (!is_char(*rcp))
					serror(3, line);
				toks[i].val = *rcp;
			}
			rcp++;
			toks[i].type = ICON;
			toks[i].line = line;
			if (*rcp++ != '\'')
				serror(18, line);
			break;
		case '"':
			if (!is_include && preset_length == -1)
			{
				preset_string[0] = 0;
			}
			toks[i].name[0] = '"';
			str_len = 0;
			j = 1;
			for (;;)
			{
				if (*rcp == '"')
				{
					if (!is_include)
					{
						int rcp_add = 0;
						int line_add = 0;
						while (rcp[1] == ' ' || rcp[1] == '\t' || rcp[1] == '\\' || rcp[1] == '\r' || rcp[1] == '\n')
						{
							if (rcp[1] == '\n')
							{
								line++;
								line_add++;
							}
							rcp++;
							rcp_add++;
						}
						if (rcp[1] == '"')
						{
							rcp += 2;
							continue;
						}
						rcp -= rcp_add;
						line -= line_add;
					}
					break;
				}
				esc = 0;
				if (*rcp == '\\')
				{
					rcp++;
					switch (*rcp)
					{
					case 'n':
						esc = '\n';
						break;
					case 't':
						esc = '\t';
						break;
					case 'r':
						esc = '\r';
						break;
					case '\\':
					case '\'':
					case '\"':
						esc = *rcp;
						break;
					/*case '0'://实际应该是8进制
						esc = 0x100;
						break;*/
					case 'x':
					{
						int c;
						if ((c = is_hex(*(rcp + 1))) >= 0)
						{
							esc = c;
							rcp++;
							if ((c = is_hex(*(rcp + 1))) >= 0)
							{
								esc = esc << 4 | c;
								rcp++;
							}
							if (esc == 0)
								esc = 0x100;
						}
						break;
					}
					default:
					{
						int c;
						if ((c = is_oct(*rcp)) >= 0)
						{
							esc = c;
							if ((c = is_oct(*(rcp + 1))) >= 0)
							{
								esc = esc << 3 | c;
								rcp++;
								if ((c = is_oct(*(rcp + 1))) >= 0)
								{
									esc = esc << 3 | c;
									rcp++;
								}
							}
							if (esc == 0)
								esc = 0x100;
						}
						break;
					}
						if (!is_char(*rcp))
							serror(3, line);
					}
				}
				if ((*rcp == 0 || esc == 0x100) && str_len == 0)
				{
					str_len = j;
				}
				if (j <= 251)
				{ // 只允许250长度字串+结尾0
					if (esc)
						toks[i].name[j] = esc & 0xff;
					else
					{
						if (!is_char(*rcp))
							serror(3, line);
						toks[i].name[j] = *rcp;
					}
				}
				if (!is_include && preset_length == -1)
				{
					preset_string[(j - 1) & 0xffff] = esc ? (esc & 0xff) : *rcp;
				}
				else if (j >= 251)
					serror(37, line); // 原本是j++后if (j > 251)
				j++;
				rcp++;
			}
			rcp++;
			if (!is_include && preset_length == -1)
			{
				preset_length = j & 0xffff;
				preset_string[preset_length - 1] = 0;
			}
			if (str_len)
				j = str_len;
			if (j <= 252)
			{
				toks[i].name[j] = 0;
			}
			else
			{
				toks[i].name[252] = 0;
			}
			toks[i].type = STRING;
			toks[i].line = line;
			toks[i].val = j;
			is_include = 0;
			break;
		case '*':
		case '%':
		case '(':
		case ')':
		case ';':
		case ',':
		case '[':
		case ']':
		case '{':
		case '}':
		case '^':
		case '#':
		case ':':
		case '.':
		case '~':
		case '?':
		delim:
		{
			char ch = *(rcp - 1);
			if (ch == '/')
			{
				if (*rcp == '=')
				{
					rcp++;
					toks[i].name[0] = '=';
					toks[i].name[1] = TK_DIV;
					goto delim2;
				}
			}
			else if (ch == '*')
			{
				if (*rcp == '=')
				{
					rcp++;
					toks[i].name[0] = '=';
					toks[i].name[1] = TK_MUL;
					goto delim2;
				}
			}
			else if (ch == '%')
			{
				if (*rcp == '=')
				{
					rcp++;
					toks[i].name[0] = '=';
					toks[i].name[1] = TK_MOD;
					goto delim2;
				}
			}
			else if (ch == '^')
			{
				if (*rcp == '=')
				{
					rcp++;
					toks[i].name[0] = '=';
					toks[i].name[1] = TK_xor;
					goto delim2;
				}
			}
			else if (ch == '{')
			{
				extern int can_local_var;
				extern int allow_local_anywhere;
				can_local_var = 1;
				if (allow_local_anywhere)
					can_local_var = 2; // 标记为允许任意位置定义
			}
		}
			toks[i].name[0] = *(rcp - 1);
		delim2:
			toks[i].type = DELIMITER;
			toks[i].line = line;
			break;
		case '\r':
			continue;
		case '\n':
			toks[i].type = LINEHEAD;
			toks[i].line = line;
			break;
		default:
			serror(3, line);
		}
		break;
	}
	return toks[i].type;
}

void token_init()
{
	rcp = prog;
	cur_inc = 0;
	cur_tok = 0;
	tok_num = 0;
	line = 0;
	con_init();
	strcpy(IncName[cur_inc], SrcName);
}

void put_token()
{
	cur_tok--;
}

void del_token()
{
	if (cur_tok)
	{
		if (cur_tok == tok_num)
		{
			cur_tok--;
			tok_num--;
		}
	}
}

void get_tokenx()
{
	int ret;

xxx:
	if (cur_tok >= tok_num)
	{
		ret = read_token(cur_tok);
		if (ret == FEND && cur_inc)
		{ // include文件结束
			free(progs[cur_inc]);
			cur_inc--;
			line = IncLine[cur_inc];
			rcp = rcps[cur_inc];
			goto xxx;
		}
		if (ret == LINEHEAD)
			line++;
		tok_num++;
	}
	memcpy(&tok, &toks[cur_tok], sizeof(TOKEN));
	if (tok.type == ID)
	{
		if (con_token())
		{ // 处理预定义的常量
			memcpy(&toks[cur_tok], &tok, sizeof(TOKEN));
		}
		else
		{
			// 检查是否是 typedef 定义的类型名
			extern int find_dtype(char *name);
			int dtype_idx = find_dtype((char *)tok.name);
			if (dtype_idx != -1)
			{
				extern struct stype dtype[];
				tok.type = TYPE;
				// 将 typedef 类型信息编码到 name 中
				// name[0] 存储一个特殊标记表示这是 typedef 类型
				// name[1] 存储 dtype 索引
				tok.name[0] = 0xFF; // 特殊标记
				tok.name[1] = dtype_idx;
				memcpy(&toks[cur_tok], &tok, sizeof(TOKEN));
			}
			else
			{
				// 检查是否是 enum 常量
				extern int find_enum_const(char *name);
				extern struct senum_const enum_const[];
				int enum_idx = find_enum_const((char *)tok.name);
				if (enum_idx != -1)
				{
					tok.type = ICON;
					tok.val = enum_const[enum_idx].value;
					tok.name[1] = 0;  // 清除，避免被误认为浮点数
					memcpy(&toks[cur_tok], &tok, sizeof(TOKEN));
				}
			}
		}
	}
	cur_tok++;
	if (cur_tok >= MAX_TOK)
	{
		memcpy(&toks[0], &toks[MAX_TOK / 2], sizeof(TOKEN) * MAX_TOK / 2);
		cur_tok = MAX_TOK / 2;
		tok_num = MAX_TOK / 2;
	}
}

void get_token()
{
	get_tokenx();
xxx:
	if (tok.type == LINEHEAD)
	{
		do
		{
			del_token();
			get_tokenx();
		} while (tok.type == LINEHEAD);
		if (tok.name[0] == '#')
		{ // 编译预处理
			del_token();
			pre_ctrl();
			get_tokenx();
			if (tok.type == LINEHEAD)
				goto xxx;
			else if (tok.type == FEND)
				return;
			else
				serror(7, line);
		}
	}
}

void get_tokenv()
{
	extern int in_pre;

	if (in_pre)
		get_tokenx();
	else
		get_token();
}

char *getIncName()
{
	return IncName[tok.cur_inc];
}

void IncFree()
{
	int i;

	for (i = 1; i <= cur_inc; i++)
	{
		free(progs[i]);
	}
}

void include()
{
	char fname[MAX_PATH];
	FILE *fp;
	int file_len;
	byte *p;

	get_tokenv();
	if (tok.type == STRING)
	{
		strcpy(fname, &tok.name[1]);
	}
	else
		serror(7, tok.line);
	del_token();
	fp = fopen(fname, "rb");
	if (fp == NULL)
		serrors(66, tok.line, fname);
	IncLine[cur_inc] = line;
	rcps[cur_inc] = rcp;
	cur_inc++;
	strcpy(IncName[cur_inc], fname);

	fseek(fp, 0, SEEK_END);
	file_len = ftell(fp);
	rewind(fp);
	p = malloc(file_len + 1024);
	if (p == NULL)
	{
		printf("错误：内存不足\n");
		fclose(fp);
		cexit();
	}
	*p = 0xa;
	fread(p + 1, 1, file_len, fp);
	fclose(fp);
	*(p + 1 + file_len) = 0;
	rcp = p;
	progs[cur_inc] = p;
	line = 0;
}

void set_line(long new_line)
{
	line = new_line;
}
