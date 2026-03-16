#include <stdio.h>
#include "code.h"

#define MAX_CON 1024

typedef struct
{
	char name[32];
	int val;
	int type;
} CON;

static void conexpr();

static CON con[MAX_CON];
static int cur_con, sys_cons;
int in_pre, is_include = 0;
extern int is_lava1;
int source_encoding = 0; // 0=默认不做编码转换，1=UTF-8 转 GBK

WATCH watch[MAX_WATCH];
int cur_watch = 0;

int find_con(char *name)
{
	int i;
	for (i = 0; i < cur_con; i++)
	{
		if (strcmp(con[i].name, name) == 0)
			return i;
	}
	return -1;
}

void del_con(int t)
{
	if (t < sys_cons)
	{
		if (t != sys_cons - 1)
			memcpy(&con[t], &con[sys_cons - 1], sizeof(CON));
		sys_cons--;
		t = sys_cons;
	}
	if (t < cur_con)
	{
		if (t != cur_con - 1)
			memcpy(&con[t], &con[cur_con - 1], sizeof(CON));
		cur_con--;
	}
}

void con_init()
{
	static char sysc[][32] = {"NULL", "SEEK_SET", "SEEK_CUR", "SEEK_END",
							  "EOF", "TRUE", "FALSE", "WM_LBUTTONDOWN", "WM_LBUTTONUP",
							  "WM_MOUSEMOVE",
							  "0"};
	static int syscon[] = {0, 0, 1, 2, -1, -1, 0, XM_LBUTTONDOWN, XM_LBUTTONUP,
						   XM_MOUSEMOVE, 0};
	int i;

	for (i = 0;; i++)
	{
		if (sysc[i][0] == '0')
			break;
		strcpy(con[i].name, sysc[i]);
		con[i].val = syscon[i];
		con[i].type = 0;
	}
	cur_con = i;
	sys_cons = i;
	in_pre = 0;
}

int con_token()
{
	int t;

	if (in_pre == 2)
		return 0;
	if ((t = find_con((char *)tok.name)) != -1)
	{
		tok.type = ICON;
		tok.val = con[t].val;
		tok.name[0] = 0;
		tok.name[1] = con[t].type;
		return 1;
	}
	return 0;
}

float i2f(int i)
{
	return *(float *)(&i);
}

int f2i(float f)
{
	return *(int *)(&f);
}

int con_cal(int a, int b, int fa, int fb, int c, int *fr)
{
	float x, y;
	long xx, yy, ret;
	int f;

	f = 1;
	if (fa)
	{
		x = i2f(a);
		if (fb)
			y = i2f(b);
		else
			y = (float)b;
	}
	else
	{
		if (fb)
		{
			x = (float)a;
			y = i2f(b);
		}
		else
		{
			f = 0;
			xx = a;
			yy = b;
		}
	}
	switch (c)
	{
	case TK_ADD:
		if (f)
			ret = f2i(x + y);
		else
			ret = xx + yy;
		break;
	case TK_SUB:
		if (f)
			ret = f2i(x - y);
		else
			ret = xx - yy;
		break;
	case TK_MUL:
		if (f)
			ret = f2i(x * y);
		else
			ret = xx * yy;
		break;
	case TK_DIV:
		if (f)
		{
			if (y == 0)
				serror(11, tok.line);
			ret = f2i(x / y);
		}
		else
		{
			if (yy == 0)
				serror(11, tok.line);
			ret = xx / yy;
		}
		break;
	case TK_MOD:
		if (yy == 0)
			serror(11, tok.line);
		ret = xx % yy;
		break;
	case TK_LSHIFT:
		if (yy < 0)
			ret = 0;
		else if (yy == 0)
			ret = xx;
		else
			ret = xx << yy;
		break;
	case TK_RSHIFT:
		if (yy < 0)
			ret = 0;
		else if (yy == 0)
			ret = xx;
		else
			ret = (unsigned long)xx >> yy;
		break;
	case TK_and:
		ret = xx & yy;
		break;
	case TK_or:
		ret = xx | yy;
		break;
	case TK_xor:
		ret = xx ^ yy;
		break;
	case TK_LS:
		if (f)
		{
			if (x < y)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		else
		{
			if (xx < yy)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		f = 0;
		break;
	case TK_GT:
		if (f)
		{
			if (x > y)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		else
		{
			if (xx > yy)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		f = 0;
		break;
	case TK_EQL:
		if (f)
		{
			if (x == y)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		else
		{
			if (xx == yy)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		f = 0;
		break;
	case TK_NEQ:
		if (f)
		{
			if (x != y)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		else
		{
			if (xx != yy)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		f = 0;
		break;
	case TK_LEQ:
		if (f)
		{
			if (x <= y)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		else
		{
			if (xx <= yy)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		f = 0;
		break;
	case TK_GEQ:
		if (f)
		{
			if (x >= y)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		else
		{
			if (xx >= yy)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		f = 0;
		break;
	case TK_AND:
		if (f)
		{
			if (x && y)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		else
		{
			if (xx && yy)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		f = 0;
		break;
	case TK_OR:
		if (f)
		{
			if (x || y)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		else
		{
			if (xx || yy)
				ret = LTRUE;
			else
				ret = LFALSE;
		}
		f = 0;
		break;
	}
	if (f)
	{
		if (((((unsigned long)ret) >> 23) & 0xff) == 0xff)
			serror(60, tok.line);
		if (ret == 0x80000000)
			ret = 0; //-0转换为+0
	}
	*fr = f;
	return ret;
}

void conlv0()
{
lv0x:
	get_tokenv();
	del_token();
	if (tok.type == ICON)
	{ // 整常量
		TEMP[total_sym].type = CONLONG;
		TEMP[total_sym].val = tok.val;
		TEMP[total_sym].name[1] = tok.name[1];
		total_sym++;
	}
	else if (tok.type == ID)
	{
		// 检查是否是枚举常量
		int enum_idx = find_enum_const((char *)tok.name);
		if (enum_idx != -1)
		{
			TEMP[total_sym].type = CONLONG;
			TEMP[total_sym].val = enum_const[enum_idx].value;
			TEMP[total_sym].name[1] = 0; // 不是浮点数
			total_sym++;
		}
		else
		{
			serror(42, tok.line);
		}
	}
	else if (tok.name[0] == '+')
	{
		goto lv0x;
	}
	else if (tok.name[0] == '-')
	{
		conlv0();
		TEMP[total_sym].type = TK_sub;
		total_sym++;
	}
	else if (tok.name[0] == '~')
	{
		conlv0();
		TEMP[total_sym].type = TK_not;
		total_sym++;
	}
	else if (tok.name[0] == '!')
	{
		conlv0();
		TEMP[total_sym].type = TK_NOT;
		total_sym++;
	}
	else if (tok.name[0] == '(')
	{
		conexpr();
		get_tokenv();
		del_token();
		if (tok.name[0] != ')')
			serror(6, tok.line);
	}
	else
	{
		serror(7, tok.line);
	}
}

void conlv1()
{
	char type;
	conlv0();
lv1x:
	get_tokenv();
	switch (tok.name[0])
	{
	case '*':
		type = TK_MUL;
		break;
	case '/':
		type = TK_DIV;
		break;
	case '%':
		type = TK_MOD;
		break;
	default:
		put_token();
		return;
	}
	del_token();
	conlv0();
	TEMP[total_sym].type = type;
	total_sym++;
	goto lv1x;
}

void conlv2()
{
	char type;
	conlv1();
lv2x:
	get_tokenv();
	switch (tok.name[0])
	{
	case '+':
		type = TK_ADD;
		break;
	case '-':
		type = TK_SUB;
		break;
	default:
		put_token();
		return;
	}
	del_token();
	conlv1();
	TEMP[total_sym].type = type;
	total_sym++;
	goto lv2x;
}

void conlv3()
{
	char type;
	conlv2();
lv3x:
	get_tokenv();
	switch (tok.name[0])
	{
	case LSHIFT:
		type = TK_LSHIFT;
		break;
	case RSHIFT:
		type = TK_RSHIFT;
		break;
	default:
		put_token();
		return;
	}
	del_token();
	conlv2();
	TEMP[total_sym].type = type;
	total_sym++;
	goto lv3x;
}

void conlv4()
{
	char type;
	conlv3();
lv4x:
	get_tokenv();
	switch (tok.name[0])
	{
	case EQL:
		type = TK_EQL;
		break;
	case NEQ:
		type = TK_NEQ;
		break;
	case LEQ:
		type = TK_LEQ;
		break;
	case GEQ:
		type = TK_GEQ;
		break;
	case '>':
		type = TK_GT;
		break;
	case '<':
		type = TK_LS;
		break;
	default:
		put_token();
		return;
	}
	del_token();
	conlv3();
	TEMP[total_sym].type = type;
	total_sym++;
	goto lv4x;
}

void conlv5()
{
	char type;
	conlv4();
lv5x:
	get_tokenv();
	switch (tok.name[0])
	{
	case '&':
		type = TK_and;
		break;
	case '|':
		type = TK_or;
		break;
	case '^':
		type = TK_xor;
		break;
	default:
		put_token();
		return;
	}
	del_token();
	conlv4();
	TEMP[total_sym].type = type;
	total_sym++;
	goto lv5x;
}

void conlv6()
{
	char type;
	conlv5();
lv6x:
	get_tokenv();
	switch (tok.name[0])
	{
	case AND:
		type = TK_AND;
		break;
	case OR:
		type = TK_OR;
		break;
	default:
		put_token();
		return;
	}
	del_token();
	conlv5();
	TEMP[total_sym].type = type;
	total_sym++;
	goto lv6x;
}

void conexpr()
{
	conlv6();
}

extern int _ff;
int coneval(char *ff)
{
	int id[64], f[64];
	int i, s_top;

	total_sym = 0;
	conexpr();
	s_top = 0;
	for (i = 0; i < 64; i++)
	{
		id[i] = 0;
		f[i] = 0;
	}
	for (i = 0; i < total_sym; i++)
	{
		switch (TEMP[i].type)
		{
		case CONLONG:
			f[s_top] = TEMP[i].name[1];
			id[s_top++] = TEMP[i].val;
			if (s_top >= 64)
				serror(10, tok.line);
			break;
		case TK_sub:
			if (f[s_top - 1])
			{
				id[s_top - 1] = f2i(0 - i2f(id[s_top - 1]));
			}
			else
				id[s_top - 1] = 0 - id[s_top - 1];
			break;
		case TK_not:
			if (f[s_top - 1])
				serror(62, tok.line);
			id[s_top - 1] ^= 0xffffffff;
			break;
		case TK_NOT:
			if (id[s_top - 1])
				id[s_top - 1] = LFALSE;
			else
				id[s_top - 1] = LTRUE;
			f[s_top - 1] = 0;
			break;
		case TK_ADD:
		case TK_SUB:
		case TK_MUL:
		case TK_DIV:
		case TK_EQL:
		case TK_NEQ:
		case TK_LEQ:
		case TK_GEQ:
		case TK_GT:
		case TK_LS:
		case TK_AND:
		case TK_OR:
			s_top--;
			id[s_top - 1] = con_cal(id[s_top - 1], id[s_top], f[s_top - 1], f[s_top], TEMP[i].type, &f[s_top - 1]);
			break;
		case TK_MOD:
		case TK_LSHIFT:
		case TK_RSHIFT:
		case TK_and:
		case TK_or:
		case TK_xor:
			s_top--;
			if (f[s_top] || f[s_top - 1])
				serror(62, tok.line);
			id[s_top - 1] = con_cal(id[s_top - 1], id[s_top], f[s_top - 1], f[s_top], TEMP[i].type, &f[s_top - 1]);
			break;
		default:
			serror(7, tok.line);
		}
	}
	if (s_top != 1)
		serror(7, tok.line);
	_ff = *ff = f[0];
	if (f[0])
	{
		if ((((unsigned int)(id[0]) >> 23) & 0xff) == 0xff)
			serror(60, tok.line);
	}
	return id[0];
}

int find_else()
{
	int t;
	int tif[20];

	t = 0;
	for (;;)
	{
		get_tokenv();
		del_token();
		if (tok.type == FEND)
			serror(64, tok.line);
		if (tok.type != LINEHEAD)
			continue;
	xxx:
		get_tokenv();
		del_token();
		if (tok.type == LINEHEAD)
			goto xxx;
		if (tok.name[0] == '#')
		{
			get_tokenv();
			del_token();
			if (tok.name[0] == IF || strcmp((char *)tok.name, "ifdef") == 0 || strcmp((char *)tok.name, "ifndef") == 0)
			{
				t++;
				tif[t] = 0;
			}
			else if (strcmp((char *)tok.name, "endif") == 0)
			{
				if (t == 0)
					return 0;
				t--;
			}
			else if (tok.name[0] == ELSE)
			{
				if (t == 0)
					return 1;
				if (tif[t])
					serror(64, tok.line);
				else
					tif[t] = 1;
			}
		}
	}
}

void pre_ctrl()
{
	int t, id, cnt, len;
	char ff;
	static int sif[20], cur_sif, flag = 0;

	if (flag == 0)
	{
		cur_sif = 0;
		flag = 1;
	}
	in_pre = 1;
	get_tokenv();
	if (strcmp((char *)tok.name, "define") == 0)
	{
		in_pre = 2;
		get_tokenv();
		in_pre = 1;
		if (tok.type != ID)
			serror(42, tok.line);
		id = find_con((char *)tok.name);
		if (id >= sys_cons)
			serror(16, tok.line);
		if (id >= 0)
			del_con(id);
		strcpy(con[cur_con].name, (char *)tok.name);
		id = cur_con;
		cur_con++;
		con[id].val = 1;
		con[id].type = 0;
		del_token();
		del_token();
		get_tokenv();
		put_token();
		if (tok.type == LINEHEAD)
			;
		else
		{
			t = coneval(&ff);
			con[id].val = t;
			con[id].type = ff;
		}
	}
	else if (strcmp((char *)tok.name, "undef") == 0)
	{
		in_pre = 2;
		get_tokenv();
		in_pre = 1;
		if (tok.type != ID)
			serror(7, tok.line);
		del_token();
		del_token();
		if ((t = find_con((char *)tok.name)) != -1)
		{
			del_con(t);
		}
	}
	else if (strcmp((char *)tok.name, "include") == 0)
	{
		del_token();
		include();
	}
	else if (strcmp((char *)tok.name, "watch") == 0)
	{
		cnt = 1;
	NEXT_WATCH:
		// 取变量名
		in_pre = 2;
		get_tokenv();
		cnt++;
		t = 0;
		if (tok.name[0] == '*')
		{
			t = 1;
			get_tokenv();
			cnt++;
		}
		in_pre = 1;
		if (tok.type != ID)
			serror(14, tok.line);
		if (cur_watch >= MAX_WATCH)
			serror(80, tok.line);
		id = cur_watch;
		cur_watch++;
		len = strlen((char *)tok.name);
		if (len >= 31)
			len = 31;
		if (t == 0)
		{
			memcpy(watch[id].name, (char *)tok.name, len);
		}
		else
		{
			watch[id].name[0] = '*';
			memcpy(watch[id].name + 1, (char *)tok.name, len);
			len++;
		}
		watch[id].name[len] = 0;
		watch[id].format[0] = 0;
		watch[id].addr = 0;
		watch[id].bytes = 0;
		// 取格式样式
	CHECK_LINEHEAD:
		while (cnt > 0)
		{
			cnt--;
			del_token();
		}
		get_tokenv();
		cnt++;
		if (tok.type == LINEHEAD)
		{
			put_token();
		}
		else if (tok.type == DELIMITER)
		{
			extern char *rcp;
			t = tok.name[0];
			if (t == '.')
			{
				in_pre = 2;
				get_tokenv();
				cnt++;
				in_pre = 1;
				if (tok.type != ID)
					serror(14, tok.line);
				//
				watch[id].name[len] = '.';
				memcpy(watch[id].name + len + 1, (char *)tok.name, 31);
				watch[id].name[len + 1 + 31] = 0;
				//
				goto CHECK_LINEHEAD;
			}
			if (t == '%')
			{
				t = *rcp++;
				if (t == 'x' || t == 'X' || t == 'd' || t == 'f' || t == 'c' || t == 's')
				{
					watch[id].format[0] = '%';
					watch[id].format[1] = t;
					watch[id].format[2] = 0;
					t = *rcp++;
				}
				else
				{
					serror(81, tok.line);
				}
			}
			if (t == ',')
			{
				while (cnt > 0)
				{
					cnt--;
					del_token();
				}
				goto NEXT_WATCH;
			}
			if (t == '\r' || t == '\n')
			{
				rcp--;
			}
			else
			{
				serror(81, tok.line);
			}
		}
		else
		{
			serror(81, tok.line);
		}
	}
	else if (strcmp((char *)tok.name, "secret") == 0)
	{
		del_token();
		coneval(&ff);
		if (ff)
			serror(62, tok.line);
	}
	else if (strcmp((char *)tok.name, "loadall") == 0)
	{
		del_token();
		if (RamBits == 16)
		{
			all_in_ram = 1;
		}
	}
	else if (strcmp((char *)tok.name, "bigram") == 0)
	{
		del_token();
		RamBits = 32;
		is_lava1 = 0; // debug:新增
		all_in_ram = 0;
	}
	else if (strcmp((char *)tok.name, "width") == 0)
	{
		del_token();
		ScreenWidth = coneval(&ff) >> 4;
		if (ScreenWidth > 160 / 16)
			is_lava1 = 0; // debug:新增
		if (ff)
			serror(62, tok.line);
	}
	else if (strcmp((char *)tok.name, "height") == 0)
	{
		del_token();
		ScreenHeight = coneval(&ff) >> 4;
		if (ScreenHeight > 80 / 16)
			is_lava1 = 0; // debug:新增
		if (ff)
			serror(62, tok.line);
	}
	else if (strcmp((char *)tok.name, "color") == 0)
	{
		del_token();
		ColorBit = coneval(&ff);
		// if (ColorBit > 1) is_lava1 = 0;//debug:新增
		if (ff)
			serror(62, tok.line);
	}
	else if (strcmp((char *)tok.name, "pen") == 0)
	{
		del_token();
		PenType = coneval(&ff);
		if (ff)
			serror(62, tok.line);
	}
	else if (strcmp((char *)tok.name, "autoscreen") == 0)
	{
		del_token();
		AutoScreen = coneval(&ff);
		if (ff)
			serror(62, tok.line);
	}
	else if (strcmp((char *)tok.name, "ifdef") == 0)
	{
		in_pre = 2;
		get_tokenv();
		in_pre = 1;
		if (tok.type != ID)
			serror(7, tok.line);
		del_token();
		del_token();
		if (find_con((char *)tok.name) != -1)
		{
			sif[++cur_sif] = 0;
		}
		else
		{
			if (find_else())
			{
				sif[++cur_sif] = 1;
			}
		}
	}
	else if (strcmp((char *)tok.name, "ifndef") == 0)
	{
		in_pre = 2;
		get_tokenv();
		in_pre = 1;
		if (tok.type != ID)
			serror(7, tok.line);
		del_token();
		del_token();
		if (find_con((char *)tok.name) == -1)
		{
			sif[++cur_sif] = 0;
		}
		else
		{
			if (find_else())
			{
				sif[++cur_sif] = 1;
			}
		}
	}
	else if (tok.name[0] == IF)
	{
		del_token();
		t = coneval(&ff);
		// if (ff) serror(62,tok.line);
		if (t)
		{
			sif[++cur_sif] = 0;
		}
		else
		{
			if (find_else())
			{
				sif[++cur_sif] = 1;
			}
		}
	}
	else if (tok.name[0] == ELSE)
	{
		del_token();
		if (cur_sif == 0 || sif[cur_sif])
			serror(64, tok.line);
		if (find_else())
			serror(64, tok.line);
		cur_sif--;
	}
	else if (strcmp((char *)tok.name, "endif") == 0)
	{
		del_token();
		if (cur_sif == 0)
			serror(64, tok.line);
		cur_sif--;
	}
	else if (strcmp((char *)tok.name, "line") == 0)
	{
		extern void set_line(long new_line);
		extern int preset_length;
		extern char SrcName[MAX_PATH];
		long new_line;
		char temp_fname[MAX_PATH];
		is_include = 1;
		del_token();
		//
		new_line = coneval(&ff) - 1;
		// fname - 主文件不更新 IncName[0]，但 include 文件需要更新
		get_tokenv();
		if (tok.type == STRING)
		{
			// 保存文件名到临时变量
			strcpy(temp_fname, &tok.name[1]);
			// 如果文件名与原始源文件不同，说明是 include 文件，需要更新 IncName
			// 但对于主文件的中间文件名 (.lava_tmp 或 .tmp)，恢复为原始源文件名
			if (tok.cur_inc > 0)
			{
				// LavaX 自己的 #include，正常更新
				strcpy(getIncName(), temp_fname);
			}
			else if (strcmp(temp_fname, SrcName) != 0)
			{
				// cpp 的 #line 指令指定的文件名
				// 检查是否是主文件的中间文件名（以 SrcName 开头，后面跟.lava_tmp 或.tmp）
				// 如果是主文件的中间文件，恢复为原始源文件名
				if (strstr(temp_fname, SrcName) == temp_fname &&
					(strstr(temp_fname, ".lava_tmp") != NULL || strstr(temp_fname, ".tmp") != NULL))
				{
					// 是主文件的中间文件，恢复为原始源文件名
					strcpy(getIncName(), SrcName);
				}
				else
				{
					// 不是主文件的中间文件，是真正的 include 文件，更新
					strcpy(getIncName(), temp_fname);
				}
			}
		}
		else
			serror(7, tok.line);
		del_token();
		//
		set_line(new_line);
		is_include = 0;
	}
	else if (strcmp((char *)tok.name, "encoding") == 0)
	{
		del_token();
		get_tokenv();
		if (tok.type != ID)
			serror(7, tok.line);
		if (strcmp((char *)tok.name, "utf8") == 0 || strcmp((char *)tok.name, "utf-8") == 0)
		{
			source_encoding = 1;
		}
		else if (strcmp((char *)tok.name, "gbk") == 0 || strcmp((char *)tok.name, "gb2312") == 0)
		{
			source_encoding = 0;
		}
		else
		{
			serror(7, tok.line);
		}
		del_token();
	}
	else
		serror(7, tok.line);
	in_pre = 0;
}
