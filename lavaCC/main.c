#include <stdio.h>
#include <errno.h>
#include "config.h"
#include "code.h"
#include "debug.h"
#include "native.h"

int debug;
int debug_verbose = 0;  // -v 参数控制 DEBUG 输出
int generate_ldb = 0;   // -g 参数，生成 .ldb 调试符号文件
int native_mode = 0;    // -native 原生编译模式
int emit_asm = 0;       // --emit-asm 只输出汇编
char target_arch[32] = "x86_64";  // --target 目标架构
char SrcName[MAX_PATH];
char ObjName[MAX_PATH];
char CppName[MAX_PATH];
char CppNameNoSpec[MAX_PATH];

char *initvar;
char *opcode; // 伪代码的缓冲区首地址
int curr_op;
int clabel[50 * 4][200 * 4];
int blabel[50 * 4][200 * 4];
int cur_label;
int curr_line;
int have_err = 1;
int cur_for;
char all_in_ram;
char have_set_graph;
byte ScreenWidth, ScreenHeight, ColorBit, PenType, RamBits, AutoScreen;

int endcode, have_func, in_func;
int allow_local_anywhere = 0; // 允许在任意位置定义局部变量
extern int last_addr, last_goto;
extern int cur_tok;
extern int is_eval_alone;
extern int is_pfunc;
extern int can_local_var;

void code();

int sysvoid[] = {1, 0, 1, 1, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 0, 1, 0, 1, 1, 1, 1, 1,
				 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 1, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0, 1, 0, 0, 0,
				 0, 1, 0, 1, 0, 0, 1, 1, 0, 1, 1, 1, 0, 0, 1, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 1, 0,
				 0};

int sys_func(char *name)
{
	static char sysf[89][32] = {"putchar", "getchar", "printf", "strcpy",//3
								"strlen", "SetScreen", " " /*UpdateLCD*/, "Delay", "WriteBlock",//8
								"Refresh", "TextOut", "Block", "Rectangle", "exit",//13
								"ClearScreen", "abs", "rand", "srand", "Locate", "Inkey",//19
								"Point", "GetPoint", "Line", "Box", "Circle", "Ellipse", "Beep",//26
								"isalnum", "isalpha", "iscntrl", "isdigit", "isgraph", "islower",//32
								"isprint", "ispunct", "isspace", "isupper", "isxdigit",//37
								"strcat", "strchr", "strcmp", "strstr", "tolower", "toupper",//43
								"memset", "memcpy", "fopen", "fclose", "fread", "fwrite", "fseek",//50
								"ftell", "feof", "rewind", "getc", "putc", "sprintf", "MakeDir",//57
								"DeleteFile", "Getms", "CheckKey", "memmove", "Crc16", "Secret",//63
								"ChDir", "FileList", "GetTime", "SetTime", "GetWord" /*GetWord*/, "XDraw",//69
								"ReleaseKey", "GetBlock", "Sin", "Cos", " ", /*FillArea*/    //74
								"SetGraphMode", "SetBgColor", "SetFgColor", "SetList", "Fade",//79
								"Exec", "FindFile", "GetFileNum", "System", "Math",//84
								"SetPalette", "GetCommandLine", "User",//87
								"0"};
	int i;
	for (i = 0;; i++)
	{
		if (sysf[i][0] == '0')
			break;
		if (strcmp(sysf[i], name) == 0)
			return i + TK_PUTCHAR;
	}
	return 0;
}

void debugline()
{
	if (debug)
	{
		*(opcode + curr_op++) = TK_DEBUG;
		*(opcode + curr_op++) = curr_line;
		*(opcode + curr_op++) = curr_line >> 8;
		*(opcode + curr_op++) = curr_line >> 16;
		/* 更新当前源文件 ID */
		dbg_set_current_file(getIncName());
		/* 记录行号信息到调试符号表 */
		dbg_add_line(curr_op - 3, curr_line);
	}
}

extern int get_const_eval(int *val, int makecode);
extern void eval0();
extern void expr();
extern void exp_make_code();
extern void edit_addr(int *addr, int bytes);
extern int tvar_addr;

#define MAX_CASE_ID 1024
int case_id[10][MAX_CASE_ID];
int case_addr[10][MAX_CASE_ID];
int switch_level = 0;
int switch_check = 0;
void _switch()
{
	int switch_id;
	int switch_var;
	int gotoaddr; //,loopaddr;
	int i, t;

	get_token();
	if (tok.name[0] != '(')
		serror(7, tok.line);
	// loopaddr=curr_op;
	//
	//  定义switch用局部变量
	switch_id = tok.line;
	sprintf(var[cur_var].name, "_switch%d", switch_id);
	var[cur_var].type = LVLONG;
	var[cur_var].bytes = 4;
	edit_addr(&tvar_addr, 4);
	var[cur_var].addr = tvar_addr;
	switch_var = tvar_addr;
	var[cur_var].attrib[0] = 0;
	var[cur_var].type0 = XLONG;
	var[cur_var].func_id = cur_funcid;
	var[cur_var].param[0] = 0;
	tvar_addr += 4;
	if (RamBits == 16 && tvar_addr + var_addr > VAR_END_ADDR)
		serror(15, tok.line);
	cur_var++;
	// 添加局部变量lvar = expr()
	total_sym = 0;
	TEMP[total_sym].type = LVLONG;
	TEMP[total_sym].val = switch_var;
	total_sym++;
	// 解析原本switch(expr())表达式
	expr();
	// 添加=
	TEMP[total_sym].type = TK_LET;
	total_sym++;
	exp_make_code();
	*(opcode + curr_op++) = TK_pop;
	get_token();
	//
	// eval(); //赋值语句(已被替换)
	//
	if (tok.name[0] != ')')
		serror(12, tok.line);
	// switch后先跳转到后面执行
	*(opcode + curr_op++) = TK_JMP;
	gotoaddr = curr_op;
	curr_op += 3;
	//
	if (switch_level >= 10)
	{
		serror(78, tok.line);
	}
	clabel[cur_label][0] = 0;
	blabel[cur_label][0] = 0;
	case_id[switch_level][0] = 0;
	case_addr[switch_level][0] = 0;
	case_addr[switch_level][MAX_CASE_ID - 1] = 0;
	switch_level++;
	cur_label++;
	switch_check = cur_label; // 记录下switch用的层次
	code();
	// 生成一条break;
	*(opcode + curr_op++) = TK_JMP;
	t = ++blabel[cur_label - 1][0];
	blabel[cur_label - 1][t] = curr_op;
	curr_op += 3;
	//
	*(opcode + gotoaddr) = curr_op;
	*(opcode + gotoaddr + 1) = curr_op >> 8;
	*(opcode + gotoaddr + 2) = curr_op >> 16;
	//
	cur_label--;
	if (--switch_level < 0)
		serror(6, tok.line);
	if (switch_level > 0)
	{
		switch_check = cur_label;
	}
	else
	{
		switch_check = 0;
	}
	// 处理case变为if goto
	t = case_addr[switch_level][0];
	for (i = 1; i <= t; i++)
	{
		int _case_addr = case_addr[switch_level][i];
		int _case_id = case_id[switch_level][i];
		//
		*(opcode + curr_op++) = LVLONG;
		*(opcode + curr_op++) = switch_var;
		*(opcode + curr_op++) = switch_var >> 8;
		if (RamBits > 16)
			*(opcode + curr_op++) = switch_var >> 16;
		//
		if (_case_id >= -32768 && _case_id < 32768)
		{
			*(opcode + curr_op++) = TK_QEQU;
			*(opcode + curr_op++) = _case_id;
			*(opcode + curr_op++) = _case_id >> 8;
		}
		else
		{
			*(opcode + curr_op++) = CONLONG;
			*(opcode + curr_op++) = _case_id;
			*(opcode + curr_op++) = _case_id >> 8;
			*(opcode + curr_op++) = _case_id >> 16;
			*(opcode + curr_op++) = _case_id >> 24;
			*(opcode + curr_op++) = TK_EQL;
		}
		//
		*(opcode + curr_op++) = TK_pop;
		*(opcode + curr_op++) = TK_JMPN; // TK_JMPE:pop==0时跳转, TK_JMPN:pop!=0时跳转
		*(opcode + curr_op++) = _case_addr;
		*(opcode + curr_op++) = _case_addr >> 8;
		*(opcode + curr_op++) = _case_addr >> 16;
	}
	// default跳转点
	if (case_addr[switch_level][MAX_CASE_ID - 1])
	{
		int _case_addr = case_addr[switch_level][MAX_CASE_ID - 1];
		*(opcode + curr_op++) = TK_JMP; // TK_JMPE:pop==0时跳转, TK_JMPN:pop!=0时跳转
		*(opcode + curr_op++) = _case_addr;
		*(opcode + curr_op++) = _case_addr >> 8;
		*(opcode + curr_op++) = _case_addr >> 16;
	}
	// break跳转点
	t = blabel[cur_label][0];
	for (i = 1; i <= t; i++)
	{
		*(opcode + blabel[cur_label][i]) = curr_op;
		*(opcode + blabel[cur_label][i] + 1) = curr_op >> 8;
		*(opcode + blabel[cur_label][i] + 2) = curr_op >> 16;
	}
	//
	if (last_addr < curr_op)
	{
		last_addr = curr_op;
	}
}

void _case()
{
	int *p;
	int t, val;
	if (!switch_level)
		serror(76, tok.line);
	//
	if (get_const_eval(&val, 0) != 0)
	{
		serror(77, tok.line);
	}
	get_token();
	//
	if (tok.name[0] != ':')
		serror(7, tok.line);
	// 检查标号重复
	p = &case_id[switch_level - 1][0];
	t = *p++;
	while (t-- > 0)
	{
		if (val == *p++)
		{
			serror(46, tok.line);
		}
	}
	//
	t = ++case_id[switch_level - 1][0];
	if (t >= MAX_CASE_ID - 1)
		serror(79, tok.line);
	case_id[switch_level - 1][t] = val;
	//
	t = ++case_addr[switch_level - 1][0];
	case_addr[switch_level - 1][t] = curr_op;
}

void _default()
{
	if (!switch_level)
		serror(76, tok.line);
	get_token();
	if (tok.name[0] != ':')
		serror(7, tok.line);
	//
	if (case_addr[switch_level - 1][MAX_CASE_ID - 1])
	{ // 已经有过default
		serror(46, tok.line);
	}
	case_addr[switch_level - 1][MAX_CASE_ID - 1] = curr_op;
}

extern int declvar(int flag);
void keyfor()
{
	int have2, have3;
	int s2, s3, blank2, loopaddr, i, t;
	int t_currop, t_len;

	get_token();
	if (tok.name[0] != '(')
		serror(7, tok.line);
	get_token();
	if (tok.name[0] != ';')
	{
		if (tok.type == TYPE)
		{
			declvar(0);
		}
		else
		{
			put_token();
			can_local_var = 1;
			if (allow_local_anywhere)
				can_local_var = 2;
			do
			{
				is_eval_alone = 1; // 最终值不用来判断
				eval();			   // 赋值语句
				is_eval_alone = 0;
			} while (tok.name[0] == ',');
		}
		if (tok.name[0] != ';')
			serror(12, tok.line);
	}
	get_token();
	s2 = curr_op;
	if (tok.name[0] != ';')
	{
		have2 = 1;
		put_token();
		eval(); // 赋值语句
		if (tok.name[0] != ';')
			serror(12, tok.line);
		*(opcode + curr_op++) = TK_JMPE;
		blank2 = curr_op;
		curr_op += 3;
	}
	else
	{
		have2 = 0;
	}
	get_token();
	if (tok.name[0] != ')')
	{
		have3 = 1;
		t_currop = curr_op;
		cur_for++;
		curr_op = MAX_CODE - cur_for * 1024;
		put_token();
		do
		{
			is_eval_alone = 1; // 最终值不用来判断
			eval();			   // 赋值语句
			is_eval_alone = 0;
		} while (tok.name[0] == ',');
		if (tok.name[0] != ')')
			serror(12, tok.line);
		t_len = curr_op - (MAX_CODE - cur_for * 1024);
		curr_op = t_currop;
	}
	else
	{
		have3 = 0;
	}
	clabel[cur_label][0] = 0;
	blabel[cur_label][0] = 0;
	cur_label++;
	s3 = curr_op;
	code();
	if (have3)
	{
		loopaddr = curr_op;
		memcpy(opcode + curr_op, opcode + MAX_CODE - cur_for * 1024, t_len);
		curr_op += t_len;
		cur_for--;
	}
	else
	{
		if (have2)
			loopaddr = s2;
		else
			loopaddr = s3;
	}
	last_goto = curr_op;
	*(opcode + curr_op++) = TK_JMP;
	*(opcode + curr_op++) = s2;
	*(opcode + curr_op++) = s2 >> 8;
	*(opcode + curr_op++) = s2 >> 16;
	if (have2)
	{
		*(opcode + blank2) = curr_op;
		*(opcode + blank2 + 1) = curr_op >> 8;
		*(opcode + blank2 + 2) = curr_op >> 16;
	}
	cur_label--;
	t = clabel[cur_label][0];
	for (i = 1; i <= t; i++)
	{
		*(opcode + clabel[cur_label][i]) = loopaddr;
		*(opcode + clabel[cur_label][i] + 1) = loopaddr >> 8;
		*(opcode + clabel[cur_label][i] + 2) = loopaddr >> 16;
	}
	t = blabel[cur_label][0];
	for (i = 1; i <= t; i++)
	{
		*(opcode + blabel[cur_label][i]) = curr_op;
		*(opcode + blabel[cur_label][i] + 1) = curr_op >> 8;
		*(opcode + blabel[cur_label][i] + 2) = curr_op >> 16;
	}
	if (have2 || t >= 1)
	{ // 有for第2项 或者 有break
		if (last_addr < curr_op)
		{
			last_addr = curr_op;
		}
	}
}

void keywhile()
{
	int ifaddr, loopaddr, i, t;
	int val;
	get_token();
	if (tok.name[0] != '(')
		serror(7, tok.line);
	loopaddr = curr_op;
	if (get_const_eval(&val, 1) == 0)
	{						// 常量且非0
		curr_op = loopaddr; // 取消生成的常量指令
		get_token();
		if (tok.name[0] != ')')
			serror(12, tok.line);
		ifaddr = 0;
		if (val == 0)
		{
			*(opcode + curr_op++) = TK_JMP;
			ifaddr = curr_op;
			curr_op += 3;
		}
	}
	else
	{
		// eval(); //赋值语句
		*(opcode + curr_op++) = TK_pop;
		get_token();
		if (tok.name[0] != ')')
			serror(12, tok.line);
		val = 0;
		*(opcode + curr_op++) = TK_JMPE;
		ifaddr = curr_op;
		curr_op += 3;
	}
	clabel[cur_label][0] = 0;
	blabel[cur_label][0] = 0;
	cur_label++;
	code();
	last_goto = curr_op;
	*(opcode + curr_op++) = TK_JMP;
	*(opcode + curr_op++) = loopaddr;
	*(opcode + curr_op++) = loopaddr >> 8;
	*(opcode + curr_op++) = loopaddr >> 16;
	if (ifaddr)
	{
		*(opcode + ifaddr) = curr_op;
		*(opcode + ifaddr + 1) = curr_op >> 8;
		*(opcode + ifaddr + 2) = curr_op >> 16;
	}
	cur_label--;
	t = clabel[cur_label][0];
	for (i = 1; i <= t; i++)
	{
		*(opcode + clabel[cur_label][i]) = loopaddr;
		*(opcode + clabel[cur_label][i] + 1) = loopaddr >> 8;
		*(opcode + clabel[cur_label][i] + 2) = loopaddr >> 16;
	}
	t = blabel[cur_label][0];
	for (i = 1; i <= t; i++)
	{
		*(opcode + blabel[cur_label][i]) = curr_op;
		*(opcode + blabel[cur_label][i] + 1) = curr_op >> 8;
		*(opcode + blabel[cur_label][i] + 2) = curr_op >> 16;
	}
	if (ifaddr || t >= 1)
	{
		if (last_addr < curr_op)
		{
			last_addr = curr_op;
		}
	}
}

void keydo()
{
	int loopaddr, cmpaddr, i, t;
	int val, rec_addr;

	loopaddr = curr_op;
	clabel[cur_label][0] = 0;
	blabel[cur_label][0] = 0;
	cur_label++;
	code();
	cmpaddr = curr_op;
	get_token();
	if (tok.name[0] != WHILE)
		serror(7, tok.line);
	get_token();
	if (tok.name[0] != '(')
		serror(7, tok.line);
	//
	rec_addr = curr_op;
	if (get_const_eval(&val, 1) == 0)
	{						// 常量
		curr_op = rec_addr; // 取消生成的常量指令
		get_token();
		if (tok.name[0] != ')')
			serror(12, tok.line);
		if (val)
		{
			last_goto = curr_op;
			*(opcode + curr_op++) = TK_JMP;
			*(opcode + curr_op++) = loopaddr;
			*(opcode + curr_op++) = loopaddr >> 8;
			*(opcode + curr_op++) = loopaddr >> 16;
		}
	}
	else
	{
		// eval(); //赋值语句
		*(opcode + curr_op++) = TK_pop;
		get_token();
		if (tok.name[0] != ')')
			serror(12, tok.line);
		val = 0;
		*(opcode + curr_op++) = TK_JMPN;
		*(opcode + curr_op++) = loopaddr;
		*(opcode + curr_op++) = loopaddr >> 8;
		*(opcode + curr_op++) = loopaddr >> 16;
	}
	//
	cur_label--;
	t = clabel[cur_label][0];
	for (i = 1; i <= t; i++)
	{
		*(opcode + clabel[cur_label][i]) = cmpaddr;
		*(opcode + clabel[cur_label][i] + 1) = cmpaddr >> 8;
		*(opcode + clabel[cur_label][i] + 2) = cmpaddr >> 16;
	}
	t = blabel[cur_label][0];
	for (i = 1; i <= t; i++)
	{
		*(opcode + blabel[cur_label][i]) = curr_op;
		*(opcode + blabel[cur_label][i] + 1) = curr_op >> 8;
		*(opcode + blabel[cur_label][i] + 2) = curr_op >> 16;
	}
	if (val == 0 || t >= 1)
	{
		if (last_addr < curr_op)
		{
			last_addr = curr_op;
		}
	}
}

void keyif()
{
	int ifaddr, elseaddr;

	get_token();
	if (tok.name[0] != '(')
		serror(7, tok.line);
	eval(); // 赋值语句
	if (tok.name[0] != ')')
		serror(12, tok.line);
	*(opcode + curr_op++) = TK_JMPE;
	ifaddr = curr_op;
	curr_op += 3;
	code();
	get_token();
	if (tok.name[0] == ELSE)
	{
		*(opcode + curr_op++) = TK_JMP;
		elseaddr = curr_op;
		curr_op += 3;
		*(opcode + ifaddr) = curr_op;
		*(opcode + ifaddr + 1) = curr_op >> 8;
		*(opcode + ifaddr + 2) = curr_op >> 16;
		code();
		*(opcode + elseaddr) = curr_op;
		*(opcode + elseaddr + 1) = curr_op >> 8;
		*(opcode + elseaddr + 2) = curr_op >> 16;
	}
	else
	{
		put_token();
		*(opcode + ifaddr) = curr_op;
		*(opcode + ifaddr + 1) = curr_op >> 8;
		*(opcode + ifaddr + 2) = curr_op >> 16;
	}
	//
	if (last_addr < curr_op)
	{
		last_addr = curr_op;
	}
}

void keygoto()
{
	int t;
	get_token();
	if (tok.type != ID)
		serror(7, tok.line);
	*(opcode + curr_op++) = TK_JMP;
	t = find_xvar((char *)tok.name);
	if (t == -1)
	{ // 向后跳
		strcpy(xlabel[cur_xlabel].name, (char *)tok.name);
		xlabel[cur_xlabel].addr = curr_op;
		xlabel[cur_xlabel].param[0] = tok.line;
		cur_xlabel++;
		curr_op += 3;
	}
	else
	{ // 向前跳
		last_goto = curr_op - 1;
		*(opcode + curr_op++) = xvar[t].addr;
		*(opcode + curr_op++) = xvar[t].addr >> 8;
		*(opcode + curr_op++) = xvar[t].addr >> 16;
		//
		if (last_addr < xvar[t].addr)
		{
			last_addr = xvar[t].addr;
		}
	}
	get_token();
	if (tok.name[0] != ';')
		serror(12, tok.line);
}

void code()
{
	int t;
	get_token();

	if (tok.name[0] == '{')
	{
		while (1)
		{
			get_token();
			if (tok.name[0] == '}')
				break;
			else
				put_token();
			code();
			if (endcode)
				serror(19, tok.line);
		}
	}
	else
	{
		if (tok.type == FEND)
		{
			endcode = 1;
			return; // 源文件结束
		}
		if (tok.name[0] == ';')
			return; // 空语句
		curr_line = tok.line;
		if (tok.type == TYPE || (tok.type == KEYWORD || tok.name[0] == STRUCT))
		{ // 留空
		}
		else
		{
			if (can_local_var != 2)
				can_local_var = 0;
		}
		switch (tok.type)
		{
		case DELIMITER:
		case ICON:
		case ID:
			if (!in_func)
				serror(25, tok.line);
			if (tok.type == ID)
			{
				get_token();
				put_token();
				if (tok.name[0] == ':')
				{
					put_token();
					get_token();
					if (find_xvar((char *)tok.name) != -1)
						serror(46, tok.line);
					strcpy(xvar[cur_xvar].name, (char *)tok.name);
					xvar[cur_xvar].addr = curr_op;
					cur_xvar++;
					get_token();
					break;
				}
				put_token();
				get_token();
				t = find_var((char *)tok.name);
				if (t == -1)
				{
					if (t = sys_func((char *)tok.name))
					{
						if (sysvoid[t - TK_PUTCHAR])
						{
							debugline();
							void_in_func(t); // 内部void函数
							get_token();
							if (tok.name[0] != ';')
								serror(12, tok.line);
							break;
						}
					}
					else
						serror(17, tok.line);
				}
				else if (t < 0x4000)
				{
					if (var[t].param[0] >= 0x100 && var[t].type == 0)
					{
						debugline();
						void_out_func(t); // 外部void函数
						get_token();
						if (tok.name[0] != ';')
							serror(12, tok.line);
						break;
					}
				}
			}
			put_token();
			debugline();
			do
			{
				is_eval_alone = 1; // 最终值不用来判断
				eval();			   // 赋值语句
				is_eval_alone = 0;
			} while (tok.name[0] == ',');
			if (tok.name[0] != ';')
				serror(12, tok.line);
			break;
		case TYPE:
			if (in_func)
			{ // 允许局部变量任意位置定义
				if (!can_local_var)
				{
					serror(39, tok.line);
				}
				declvar(0);
				if (tok.name[0] != ';')
					serror(12, tok.line);
			}
			else
				declare();
			break;
		case KEYWORD:
			debugline();  /* 为关键字语句生成调试信息 */
			switch (tok.name[0])
			{
			case SWITCH:
				if (!in_func)
					serror(25, tok.line);
				_switch();
				break;
			case CASE:
				if (!in_func)
					serror(25, tok.line);
				_case();
				break;
			case DEFAULT:
				if (!in_func)
					serror(25, tok.line);
				_default();
				break;
			case FOR:
				if (!in_func)
					serror(25, tok.line);
				keyfor();
				break;
			case WHILE:
				if (!in_func)
					serror(25, tok.line);
				keywhile();
				break;
			case DO:
				if (!in_func)
					serror(25, tok.line);
				keydo();
				break;
			case RETURN:
				if (!in_func)
					serror(25, tok.line);
				if (var[cur_func].type)
				{
					get_token();
					if (tok.name[0] == ';')
						serror(41, tok.line);
					put_token();
					eval0();
					get_token();
					if (tok.name[0] != ';')
						serror(12, tok.line);
					if (!strcmp(var[cur_func].name, "main"))
						*(opcode + curr_op++) = TK_EXIT;
					else
						*(opcode + curr_op++) = TK_SUBBP;
				}
				else
				{ // void
					get_token();
					if (tok.name[0] != ';')
						serror(40, tok.line);
					if (!strcmp(var[cur_func].name, "main"))
						*(opcode + curr_op++) = TK_EXIT;
					else
						*(opcode + curr_op++) = TK_SUBBP;
				}
				break;
			case CONTINUE:
				if (!in_func)
					serror(25, tok.line);
				if (cur_label < 1)
					serror(31, tok.line);
				if (switch_check > 0 && switch_check == cur_label)
					serror(31, tok.line);
				*(opcode + curr_op++) = TK_JMP;
				t = ++clabel[cur_label - 1][0];
				clabel[cur_label - 1][t] = curr_op;
				curr_op += 3;
				get_token();
				if (tok.name[0] != ';')
					serror(12, tok.line);
				break;
			case BREAK:
				if (!in_func)
					serror(25, tok.line);
				if (cur_label < 1)
					serror(67, tok.line);
				*(opcode + curr_op++) = TK_JMP;
				t = ++blabel[cur_label - 1][0];
				blabel[cur_label - 1][t] = curr_op;
				curr_op += 3;
				get_token();
				if (tok.name[0] != ';')
					serror(12, tok.line);
				break;
			case IF:
				if (!in_func)
					serror(25, tok.line);
				keyif();
				break;
			case GOTO:
				if (!in_func)
					serror(25, tok.line);
				keygoto();
				break;
			case STRUCT:
				if (in_func)
				{
					if (!can_local_var)
					{
						serror(39, tok.line);
					}
					keystruct(1);
				}
				else
				{
					keystruct(0);
				}
				break;
			case PUSH_ARGS:
				get_token();
				if (tok.name[0] != '(')
					serror(7, tok.line);
				do
				{
					eval0(); // 赋值语句
					get_token();
				} while (tok.name[0] == ',');
				if (tok.name[0] != ')')
					serror(6, tok.line);
				get_token();
				if (tok.name[0] != ';')
					serror(12, tok.line);
				break;
			case PFUNC:
				if (in_func)
				{
					serror(45, tok.line);
				}
				else
				{
					get_token();
					is_pfunc = 1;
					declare();
					is_pfunc = 0;
				}
				break;
			case EXTERN:
				break;
			default:
				serror(7, tok.line);
			}
			break;
		default:
			serror(5, tok.line);
		}
	}
}
char *get_filename(const char *path)
{
	const char *p = path + strlen(path);
	while (p > path && *p != '\\' && *p != '/')
		p--;
	return (*p == '\\' || *p == '/') ? (char *)(p + 1) : (char *)path;
}
// 辅助函数：转换 LavaX 特有指令为注释形式
static int convert_lava_directives(const char *infile, const char *outfile,int debug_verbose)
{
	
	FILE *fin = fopen(infile, "r");
	FILE *fout = fopen(outfile, "w");
	if (!fin || !fout) {
		printf("Error: Failed to open files\n");
		if (fin) fclose(fin);
		if (fout) fclose(fout);
		return -1;
	}
	if(debug_verbose) printf("Converting %s to %s ,debug_verbose[%d]\n", get_filename(infile), get_filename(outfile), debug_verbose);
	char line[1024];
	const char *directives[] = {"width", "height", "color", "pen", "autoscreen", 
	                             "watch", "secret", "loadall", "bigram", "encoding", NULL};
	
	while (fgets(line, sizeof(line), fin)) {
		// 检查是否是 LavaX 指令行: #directive ...
		if (line[0] == '#') {
			char *p = line + 1;
			// 跳过空白
			while (*p == ' ' || *p == '\t') p++;
			
			// 检查是否匹配某个指令
			int matched = 0;
			for (int i = 0; directives[i]; i++) {
				int len = strlen(directives[i]);
				if (strncmp(p, directives[i], len) == 0 && 
				    (p[len] == ' ' || p[len] == '\t' || p[len] == '\n' || p[len] == '\r' || p[len] == '\0')) {
					// 转换为注释: //LAVA_DIRECTIVE:directive ...
					fprintf(fout, "#pragma LAVA_DIRECTIVE:%s%s", directives[i], p + len);
					matched = 1;
					break;
				}
			}
			if (!matched) {
				fputs(line, fout);
			}
		} else {
			fputs(line, fout);
		}
	}
	
	fclose(fin);
	fclose(fout);
	if(debug_verbose) printf("Conversion completed\n");
	//exit(0);
	return 0;
}

// 辅助函数：恢复 LavaX 指令并转换行号格式
static int restore_lava_directives(const char *infile, const char *outfile, const char *src_name, int debug_verbose)
{
	FILE *fin = fopen(infile, "r");
	FILE *fout = fopen(outfile, "w");
	if (!fin || !fout) {
		if (fin) fclose(fin);
		if (fout) fclose(fout);
		return -1;
	}
	if(debug_verbose) printf("Reverting %s to %s (src_name=%s), debug_verbose[%d]\n", 
	                         get_filename(infile), get_filename(outfile), 
	                         src_name ? src_name : "(null)", debug_verbose);

	char line[2048];
	
	while (fgets(line, sizeof(line), fin)) {
		// 恢复 LavaX 指令: #pragma LAVA_DIRECTIVE:xxx -> #xxx
		#define LAVA_DIRECTIVE "#pragma LAVA_DIRECTIVE:"
		if (strncmp(line, LAVA_DIRECTIVE, strlen(LAVA_DIRECTIVE)) == 0) {
			fprintf(fout, "#%s", line + strlen(LAVA_DIRECTIVE));
		}
		// 跳过 <built-in> 和 <command line> 行
		else if (strncmp(line, "# ", 2) == 0 && 
		         (strstr(line, "<built-in>") || strstr(line, "<command line>"))) {
			continue;
		}
		// 转换行号格式: # 123 "file" -> #line 123 "file"
		else if (strncmp(line, "# ", 2) == 0) {
			char *num_start = line + 2;
			// 检查是否是数字
			if (*num_start >= '0' && *num_start <= '9') {
				// 找到文件名开始位置
				char *quote = strchr(line, '"');
				if (quote) {
					// 提取文件名
					char *last_quote = strrchr(quote, '"');
					if (last_quote) {
						// 检查文件名是否是中间文件（_nospec.c 后缀）
						char fname[512];
						int fname_len = last_quote - quote - 1;
						if (fname_len > 0 && fname_len < (int)sizeof(fname)) {
							strncpy(fname, quote + 1, fname_len);
							fname[fname_len] = '\0';
							
							// 检查是否是 _nospec.c 后缀的中间文件
							int is_intermediate = 0;
							if (fname_len > 9 && strcmp(fname + fname_len - 9, "_nospec.c") == 0)
								is_intermediate = 1;
							
							if (debug_verbose) {
								printf("[DEBUG] #line: fname='%s', is_intermediate=%d, src_name='%s'\n",
								       fname, is_intermediate, src_name ? src_name : "(null)");
							}
							
							if (is_intermediate && src_name && src_name[0]) {
								// 使用原始源文件名替换中间文件名
								fprintf(fout, "#line %.*s \"%s\"\n", 
								        (int)(quote - num_start), num_start, src_name);
							} else {
								// 保留原始文件名
								*(last_quote + 1) = '\n';
								*(last_quote + 2) = '\0';
								fprintf(fout, "#line %s", num_start);
							}
							continue;
						}
					}
				}
			}
			fputs(line, fout);
		}
		else {
			fputs(line, fout);
		}
	}
	
	fclose(fin);
	fclose(fout);
	return 0;
}
byte *cmd_line(int argc, char *argv[])
{
	FILE *fp;
	int i, file_len, name_len;
	byte *p;

	p = NULL;

	// ===== DEBUG: 参数解析 =====
	// 先快速检测 -v 参数（用于控制 DEBUG 输出）
	for (i = 1; i < argc; i++) {
		if (argv[i] && strcmp(argv[i], "-v") == 0) {
			debug_verbose = 1;
			break;
		}
	}
	if (debug_verbose) {
		printf("[DEBUG] === cmd_line START ===\n");
		printf("[DEBUG] argc = %d\n", argc);
		for (i = 0; i < argc; i++) {
			printf("[DEBUG] argv[%d] = \"%s\"\n", i, argv[i] ? argv[i] : "(null)");
		}
	}
	// ===== END DEBUG =====

	// 检测 -h 或 --help 参数
	for (i = 1; i < argc; i++) {
		if (argv[i] && (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0)) {
			printf("LavaX编译器 %s 版 - 使用说明\n", LC_VERSION);
			printf("用法: lc <源文件> [选项]\n\n");
			printf("选项:\n");
			printf("  -o <输出文件>   指定输出文件名 (默认: 输入文件名.lav)\n");
			printf("  -d              启用调试模式\n");
			printf("  -g              生成调试符号文件 (.ldb)，用于 backtrace\n");
			printf("  -a              兼容选项：允许在任意位置定义局部变量（默认已开启）\n");
			printf("  -v              显示详细调试信息\n");
			printf("  -native         原生编译模式（生成汇编/机器码）\n");
			printf("  --emit-asm      只输出汇编文件（需配合 -native）\n");
			printf("  --target <arch> 目标架构（默认: x86_64）\n");
			printf("  -h, --help      显示此帮助信息\n");
			return NULL;
		}
	}

	// 统一参数解析：找到源文件名（第一个非选项参数）和处理所有选项
	SrcName[0] = 0;
	ObjName[0] = 0;
	debug = 0;
	for (i = 1; i < argc; i++) {
		if (argv[i] == NULL) continue;
		if (argv[i][0] == '-') {
			// 处理选项
			if (strcmp(argv[i], "-o") == 0) {
				// -o 后面紧跟输出文件名
				if (i + 1 < argc && argv[i + 1] && argv[i + 1][0] != '-') {
					strcpy(ObjName, argv[i + 1]);
					i++;  // 跳过下一个参数
				}
			}
			else if (strcmp(argv[i], "-v") == 0) {
				debug_verbose = 1;
			}
			else if (strcmp(argv[i], "-d") == 0) {
				debug = 1;
			}
			else if (strcmp(argv[i], "-g") == 0) {
				generate_ldb = 1;
				debug = 1;  // -g 同时启用调试模式
			}
			else if (strcmp(argv[i], "-a") == 0) {
				allow_local_anywhere = 1;
			}
			else if (strcmp(argv[i], "-native") == 0) {
				native_mode = 1;
			}
			else if (strcmp(argv[i], "--emit-asm") == 0) {
				emit_asm = 1;
			}
			else if (strcmp(argv[i], "--target") == 0) {
				if (i + 1 < argc && argv[i + 1] && argv[i + 1][0] != '-') {
					strcpy(target_arch, argv[i + 1]);
					i++;
				}
			}
			// -h, --help 已在上面处理
		}
		else {
			// 非 '-' 开头的参数，第一个作为源文件名
			if (SrcName[0] == 0) {
				strcpy(SrcName, argv[i]);
			}
		}
	}

	if (SrcName[0] == 0)
	{
		printf("错误：没有指定输入文件\n");
		printf("使用 'lc -h' 或 'lc --help' 查看帮助信息\n");
		return NULL;
	}

	// ===== DEBUG: SrcName 调试 =====
	if (debug_verbose) {
		printf("[DEBUG] SrcName = \"%s\"\n", SrcName);
		printf("[DEBUG] SrcName length = %d\n", (int)strlen(SrcName));
	}
	// ===== END DEBUG =====
	// 加入调用cpp.exe
	{
		char exe_path[512];
		char cmd[2048];
		char *find;
		//
		name_len = strlen(SrcName);
		strcpy(CppName, SrcName);
		strcpy(CppNameNoSpec, SrcName);
		for (i = name_len - 1; i >= 0; i--)
		{
			if (CppName[i] == '.')
			{
				strcpy(CppName + i, ".i");
				strcpy(CppNameNoSpec+i,"_nospec.c");
				break;
			}
			else if (CppName[i] == '\\' || CppName[i] == '/' || CppName[i] == ':' || i == 0)
			{
				strcat(CppName, ".i");
				strcat(CppNameNoSpec, "_nospec.c");
				break;
			}
		}
		//
		exe_path[0] = 0;
		GetModuleFileName(exe_path, sizeof(exe_path));  // 使用 platform.h 中的包装函数
		// Windows 使用 '\'，MSYS/Git Bash 使用 '/'
		find = strrchr(exe_path, '/');
		if (!find) find = strrchr(exe_path, '\\');
		if (exe_path[0] != 0 && find)
		{
			*find = 0;
			// 调用lpp预处理
			char cpp_cmd[512];
			char tmp_file[MAX_PATH + 16];
			char tmp_name[MAX_PATH];
#ifdef _WIN32
			// Windows: 使用 GetTempPath 获取临时目录
			char temp_path[MAX_PATH];
			GetTempPath(sizeof(temp_path), temp_path);
			GetTempFileName(temp_path, "lc", 0, tmp_name);
			snprintf(tmp_file, sizeof(tmp_file), "%s.c", tmp_name);
#else
			// POSIX: 使用 /tmp 目录
			strcpy(tmp_name, "/tmp/lcXXXXXX");
			int tmp_fd = mkstemp(tmp_name);
			if (tmp_fd == -1) {
				printf("Error: Failed to create temp file\n");
				return NULL;
			}
			snprintf(tmp_file, sizeof(tmp_file), "%s.c", tmp_name);
			close(tmp_fd);
#endif

			if (debug_verbose) printf("[DEBUG] exe_path after find: %s\n", exe_path);
			// 检查 lpp 是否存在（跨平台方式）
			FILE *cpp_check = NULL;
			char lpp_path[MAX_PATH];
#ifdef _WIN32
			// Windows: 直接检查文件是否存在
			snprintf(lpp_path, sizeof(lpp_path), "%s\\lpp.exe", exe_path);
			if (GetFileAttributes(lpp_path) != INVALID_FILE_ATTRIBUTES) {
				strncpy(cpp_cmd, lpp_path, sizeof(cpp_cmd) - 1);
				cpp_cmd[sizeof(cpp_cmd) - 1] = '\0';
				cpp_check = (FILE*)1;  // 标记为找到
			}
#else
			// POSIX: 在 lc 所在目录查找 lpp
			snprintf(lpp_path, sizeof(lpp_path), "%s/lpp", exe_path);
			cpp_check = fopen(lpp_path, "r");
			if (cpp_check != NULL) {
				fclose(cpp_check);
				strncpy(cpp_cmd, lpp_path, sizeof(cpp_cmd) - 1);
				cpp_cmd[sizeof(cpp_cmd) - 1] = '\0';
				cpp_check = (FILE*)1;  // 标记为找到
			}
#endif
			if (debug_verbose) printf("[DEBUG] lpp check result: %p, path: %s\n", (void*)cpp_check, lpp_path);
			if (cpp_check != NULL)
			{
				if (cpp_check == (FILE*)1)
				{
					// 移除换行符
					size_t len = strlen(cpp_cmd);
					if (len > 0 && cpp_cmd[len - 1] == '\n')
					{
						cpp_cmd[len - 1] = '\0';
					}
					// 转换 MSYS 路径格式 (/d/...) 为 Windows 格式 (D:/...)
					if (cpp_cmd[0] == '/' && cpp_cmd[1] != '\0' && cpp_cmd[2] == '/')
					{
						// /d/... -> D:/...
						cpp_cmd[0] = cpp_cmd[1];
						cpp_cmd[1] = ':';
						// 移动剩余字符
						memmove(cpp_cmd + 2, cpp_cmd + 2, len - 2);
					}
					
					if (debug_verbose) printf("Remove Spec token  \"%s\" => \"%s\"\n", SrcName, CppNameNoSpec);
					// 步骤1: 把 LavaX 特有指令转成注释形式，让 lpp 忽略
					// LavaX 特有指令: #width, #height, #color, #pen, #autoscreen, #watch, #secret, #loadall, #bigram, #encoding
					int error_no = convert_lava_directives(SrcName, CppNameNoSpec,debug_verbose);
					if (error_no != 0)
					{
						printf("Failed to prepare source for cpp, error code: %d\n", error_no);
						CppName[0] = 0;
					}

					if (CppName[0])
					{
						// 步骤2: 调用 cpp 预处理
						// -C 保留注释，-nostdinc 不搜索系统头文件
						// std=c99 支持 // 注释
						sprintf(cmd,
								//"%s \"%s\" -std=c99 -C -nostdinc -w -D__LAVA__=0x100 -DNULL=0 -DTRUE=-1 -DFALSE=0 -DSEEK_SET=0 -DSEEK_CUR=1 -DSEEK_END=2 -DEOF=-1 -o \"%s\"", //for cpp
								"%s %s -nostdinc -D__LAVA__=0x100 -DNULL=0 -DTRUE=-1 -DFALSE=0 -DSEEK_SET=0 -DSEEK_CUR=1 -DSEEK_END=2 -DEOF=-1 -o \"%s\"", // for lpp: 选项在输入文件之前
								cpp_cmd,
								CppNameNoSpec,
								tmp_file);
						// 转换cpp文件为只含文件名的字符串
						char *cpp_filename = get_filename(cpp_cmd);
						printf("C Preprocessor[%s]: %s ...\n", cpp_filename, SrcName);
						if (debug_verbose) printf("[DEBUG] CMD: %s\n", cmd);
						error_no = system(cmd);
						// 检查是否生成了输出文件（cpp 即使有警告也可能生成有效输出）
						FILE *fcheck = fopen(CppName, "r");
						if (!fcheck && error_no != 0)
						{
							printf("Exec Failed, error code: %d\n", error_no);
							// 保留临时文件便于调试
							printf("Preprocessor output saved: %s\n", CppName);
							CppName[0] = 0;
						}
						if (fcheck)
							fclose(fcheck);

						// 步骤3: 后处理 - 恢复 LavaX 指令，转换 lpp 输出格式
						if (CppName[0])
						{
							error_no = restore_lava_directives(tmp_file, CppName, SrcName, debug_verbose);
							if (error_no != 0)
							{
								printf("Sed processing failed, error code: %d\n", error_no);
								printf("Preprocessor output saved: %s\n", CppName);
								CppName[0] = 0;
							}
							else
							{
								// 成功，删除临时文件
								remove(CppNameNoSpec);
								//remove(CppName);
							}
						}
					}
				}
				else
				{
					printf("Warning: GNU/CPP C Preprocessor not found\n");
					CppName[0] = 0;
				}
			}
			else
			{
				printf("Warning: failed to run 'which cpp' command\n");
				CppName[0] = 0;
			}
		}
	}
	
	//
	// ===== DEBUG: 文件打开调试 =====
	if (debug_verbose) {
		printf("[DEBUG] Attempting to open file...\n");
		printf("[DEBUG] CppName[0] = %d, CppName = \"%s\"\n", CppName[0], CppName);
		printf("[DEBUG] SrcName = \"%s\"\n", SrcName);
		printf("[DEBUG] Will open: \"%s\"\n", CppName[0] ? CppName : SrcName);
	}
	{
		FILE *test_fp = fopen(CppName[0] ? CppName : SrcName, "rb");
		if (test_fp) {
			if (debug_verbose) printf("[DEBUG] File EXISTS, can be opened\n");
			fclose(test_fp);
		} else {
			if (debug_verbose) {
				printf("[DEBUG] File CANNOT be opened! errno = %d\n", errno);
				perror("[DEBUG] fopen error");
			}
		}
	}
	// ===== END DEBUG =====
	
	fp = fopen(CppName[0] ? CppName : SrcName, "rb");
	if (fp == NULL)
	{
		printf("错误：无法打开输入文件 %s\n", SrcName);
		return NULL;
	}
	name_len = strlen(SrcName);
	strcpy(ObjName, SrcName);
	for (i = name_len - 1; i >= 0; i--)
	{
		if (ObjName[i] == '.')
		{
			strcpy(ObjName + i, ".lav");
			break;
		}
		else if (ObjName[i] == '\\' || ObjName[i] == '/' || ObjName[i] == ':' || i == 0)
		{
			strcat(ObjName, ".lav");
			break;
		}
	}

	// 不要重置 debug，保留 -g 设置的值
	// debug = 0;
	for (i = 2; i < argc; i++)
	{
		if (argv[i][0] == '-')
		{ // 非-开始的参数忽略
			switch (argv[i][1])
			{
			case 'o':
				if (i + 1 < argc)
					strcpy(ObjName, argv[i + 1]);
				break;
			case 'd':
				debug = argv[i][1] & 0xf;
				break;
			case 'a':
				allow_local_anywhere = 1;
				break;
			}
		}
	}
	fseek(fp, 0, SEEK_END);
	file_len = ftell(fp);
	rewind(fp);
	p = malloc(file_len + 1024);
	if (p == NULL)
	{
		printf("错误：内存不足\n");
		fclose(fp);
		return NULL;
	}
	*p = 0xa;
	fread(p + 1, 1, file_len, fp);
	fclose(fp);
	*(p + 1 + file_len) = 0;

	return p;
}

int main(int argc, char *argv[])
{
	FILE *fp;
	int i, t;
	long load_addr;
	char *ta;

	printf("LavaX编译器 %s 版\n", LC_VERSION);
	printf("版权所有 (C) 2003-2006 LeeSoft\n");
	
	// 先解析命令行参数
	prog = cmd_line(argc, argv);
	if (prog == NULL)
		return 1;
	
	opcode = 0;
	printf("编译 %s ...\n", SrcName);
	
	// 初始化调试符号模块
	if (generate_ldb) {
		dbg_init();
		dbg_set_current_file(SrcName);
	}
	
	token_init();
	all_in_ram = 0; // 全部程序载入内存 0:否 非0:是
	ScreenWidth = 0;
	ScreenHeight = 0;
	ColorBit = 0;
	PenType = 0;
	AutoScreen = 0;
	RamBits = 16;
	have_set_graph = 0;
	if ((opcode = (char *)malloc(MAX_CODE)) == NULL)
	{
		printf("内存分配错误!\n");
		cexit();
	}
	if ((initvar = (char *)malloc(VAR_END_ADDR - VAR_START_ADDR)) == NULL)
	{
		printf("内存分配错误!\n");
		cexit();
	}
	var_addr = VAR_START_ADDR;
	cur_var = 0;
	cur_struct = 0;
	cur_for = 0;
	// labelnum=0;
	cur_label = 0;
	cur_bblank = 0;
	// InitTemp();
	endcode = 0;
	have_func = 0;
	in_func = 0;
	curr_op = 0;
	*(opcode + curr_op++) = 'L';
	*(opcode + curr_op++) = 'A';
	*(opcode + curr_op++) = 'V';
	*(opcode + curr_op++) = 18;
	for (i = 0; i < 12; i++)
		*(opcode + curr_op++) = 0;
	if (debug)
		curr_op = 0x16;
	while (1)
	{
		code();
		if (endcode)
			break;
	}
	//
	{ // 更新全局变量末尾地址
		extern void golbal_var_update();
		golbal_var_update();
	}
	//
	if (RamBits > 16)
		*(opcode + 8) |= 0x90;
	*(opcode + 9) = ScreenWidth;
	*(opcode + 10) = ScreenHeight;
	for (i = 0; i < cur_bblank; i++)
	{
		ta = bblank[i].blank + opcode;
		t = var[bblank[i].var].addr;
		if (t == 0)
			serrors(65, 0, var[bblank[i].var].name);
		*ta++ = t;
		*ta++ = t >> 8;
		*ta++ = t >> 16;
	}
	if (all_in_ram)
	{
		load_addr = RAM_END_ADDR + 0x800 - (curr_op - load_blank) - 16;
		// printf("警告:(%0x)\n", load_addr);
		if (load_addr < var_addr + 0x400)
			serror(55, tok.line);
		load_addr &= 0xff00;
		*(opcode + 5) = (char)(load_addr >> 8);
		*(opcode + 6) = load_blank & 0xff;
		*(opcode + 7) = load_blank >> 8;
	}
	switch (ColorBit)
	{
	case 0:
		if (have_set_graph)
			*(opcode + 8) |= 0x40;
		break;
	case 1:
		break;
	case 4:
		*(opcode + 8) |= 0x40;
		break;
	case 8:
		*(opcode + 8) |= 0x60;
		break;
	}
	switch (PenType)
	{
	case 1:
		*(opcode + 8) |= 1;
		break;
	}
	if (AutoScreen == 1)
	{
		*(opcode + 8) |= 2;
	}
	if (debug)
	{
		*(opcode + 0x10) = CONLONG;
		curr_op = (curr_op + 15) & 0xfffffff0;
		*(long *)(opcode + 0x11) = curr_op;
		*(opcode + 0x15) = TK_pop;
		*(long *)(opcode + curr_op) = cur_var;
		*(long *)(opcode + curr_op + 4) = cur_struct;
		curr_op += 16;
		if (cur_var)
		{
			memcpy(opcode + curr_op, var, sizeof(VAR) * cur_var);
			curr_op += sizeof(VAR) * cur_var;
		}
		if (cur_struct)
		{
			memcpy(opcode + curr_op, dstruct, sizeof(struct sstruct) * cur_struct);
			curr_op += sizeof(struct sstruct) * cur_struct;
		}
	}
	if ((fp = fopen(ObjName, "wb")) != NULL)
	{
		fwrite(opcode, 1, curr_op, fp);
		fclose(fp);
	}
	
	// Native 模式：将字节码翻译为汇编
	if (native_mode) {
		char asm_name[MAX_PATH];
		int name_len = strlen(ObjName);
		strcpy(asm_name, ObjName);
		// 替换扩展名为 .s
		for (i = name_len - 1; i >= 0; i--) {
			if (asm_name[i] == '.') {
				strcpy(asm_name + i, ".s");
				break;
			}
		}
		
		printf("Native mode: target=%s\n", target_arch);
		printf("Translating bytecode to assembly: %s\n", asm_name);
		
		FILE *asm_fp = fopen(asm_name, "w");
		if (asm_fp) {
			fprintf(asm_fp, "# LavaX Native Compilation Output\n");
			fprintf(asm_fp, "# Source: %s\n", SrcName);
			fprintf(asm_fp, "# Target: %s\n", target_arch);
			fprintf(asm_fp, "# Bytecode size: %d bytes\n\n", curr_op);
			
			bc_to_asm((byte*)opcode, curr_op, asm_fp, target_arch);
			fclose(asm_fp);
			printf("Assembly output: %s\n", asm_name);
		} else {
			printf("Error: Cannot create assembly file %s\n", asm_name);
		}
	}
	//
	// 写入 .ldb 调试符号文件
	if (generate_ldb)
	{
		dbg_write_ldb(ObjName);
	}
	//
	have_err = 0;
	//
	strcat(ObjName, ".var");
	if (cur_watch > 0)
	{
		if ((fp = fopen(ObjName, "wb")) != NULL)
		{
			for (i = 0; i < cur_watch; i++)
			{
				char buf[256];
				if (watch[i].addr)
				{
					sprintf(buf, "0x%0x\t%s\t%s\t%d\r\n", watch[i].addr, watch[i].name, watch[i].format, watch[i].bytes);
					fwrite(buf, 1, strlen(buf), fp);
				}
			}
			fclose(fp);
		}
	}
	else
	{
		remove(ObjName);
	}
	//
	printf("PASS OK!\n");
	cexit();

	return 0;
}
