/**
 * @file stmt.c
 * @brief LavaX 语句处理函数
 * 
 * 包含控制流语句的处理：switch/case/default、for、while、do、if、goto
 */

#include "code.h"

/* 外部变量 */
extern int switch_level;
extern int switch_check;
extern int case_id[][1024];
extern int case_addr[][1024];
extern int cur_var;
extern int tvar_addr;
extern int var_addr;
extern int cur_funcid;
extern int total_sym;
extern SYMBOL TEMP[];
extern int curr_op;
extern char *opcode;
extern int cur_label;
extern int clabel[][800];
extern int blabel[][800];
extern int last_addr;
extern int last_goto;
extern int cur_for;
extern int allow_local_anywhere;
extern int can_local_var;
extern int is_eval_alone;

/* 外部函数 */
extern void get_token();
extern void put_token();
extern void expr();
extern void eval();
extern void code();
extern void serror(int error, int line);
extern int get_const_eval(int *val, int makecode);
extern int find_xvar(char *name);
extern void edit_addr(int *addr, int bytes);
extern int declvar(int flag);
extern int sys_func(char *name);
extern void debugline();
extern void void_in_func(int t);
extern void exp_make_code();

#define MAX_CASE_ID 1024

/**
 * @brief 处理 switch 语句
 */
void _switch()
{
	int switch_id;
	int switch_var;
	int gotoaddr;
	int i, t;

	get_token();
	if (tok.name[0] != '(')
		serror(7, tok.line);
	
	// 定义switch用局部变量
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
	
	if (tok.name[0] != ')')
		serror(12, tok.line);
	
	// switch后先跳转到后面执行
	*(opcode + curr_op++) = TK_JMP;
	gotoaddr = curr_op;
	curr_op += 3;
	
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
	switch_check = cur_label;
	code();
	
	// 生成一条break;
	*(opcode + curr_op++) = TK_JMP;
	t = ++blabel[cur_label - 1][0];
	blabel[cur_label - 1][t] = curr_op;
	curr_op += 3;
	
	*(opcode + gotoaddr) = curr_op;
	*(opcode + gotoaddr + 1) = curr_op >> 8;
	*(opcode + gotoaddr + 2) = curr_op >> 16;
	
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
		
		*(opcode + curr_op++) = LVLONG;
		*(opcode + curr_op++) = switch_var;
		*(opcode + curr_op++) = switch_var >> 8;
		if (RamBits > 16)
			*(opcode + curr_op++) = switch_var >> 16;
		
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
		
		*(opcode + curr_op++) = TK_pop;
		*(opcode + curr_op++) = TK_JMPN;
		*(opcode + curr_op++) = _case_addr;
		*(opcode + curr_op++) = _case_addr >> 8;
		*(opcode + curr_op++) = _case_addr >> 16;
	}
	
	// default跳转点
	if (case_addr[switch_level][MAX_CASE_ID - 1])
	{
		int _case_addr = case_addr[switch_level][MAX_CASE_ID - 1];
		*(opcode + curr_op++) = TK_JMP;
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
	
	if (last_addr < curr_op)
	{
		last_addr = curr_op;
	}
}

/**
 * @brief 处理 case 语句
 */
void _case()
{
	int *p;
	int t, val;
	if (!switch_level)
		serror(76, tok.line);
	
	if (get_const_eval(&val, 0) != 0)
	{
		serror(77, tok.line);
	}
	get_token();
	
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
	
	t = ++case_id[switch_level - 1][0];
	if (t >= MAX_CASE_ID - 1)
		serror(79, tok.line);
	case_id[switch_level - 1][t] = val;
	
	t = ++case_addr[switch_level - 1][0];
	case_addr[switch_level - 1][t] = curr_op;
}

/**
 * @brief 处理 default 语句
 */
void _default()
{
	if (!switch_level)
		serror(76, tok.line);
	get_token();
	if (tok.name[0] != ':')
		serror(7, tok.line);
	
	if (case_addr[switch_level - 1][MAX_CASE_ID - 1])
	{
		serror(46, tok.line);
	}
	case_addr[switch_level - 1][MAX_CASE_ID - 1] = curr_op;
}

/**
 * @brief 处理 for 语句
 */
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
				is_eval_alone = 1;
				eval();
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
		eval();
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
			is_eval_alone = 1;
			eval();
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
	{
		if (last_addr < curr_op)
		{
			last_addr = curr_op;
		}
	}
}

/**
 * @brief 处理 while 语句
 */
void keywhile()
{
	int ifaddr, loopaddr, i, t;
	int val;
	get_token();
	if (tok.name[0] != '(')
		serror(7, tok.line);
	loopaddr = curr_op;
	if (get_const_eval(&val, 1) == 0)
	{
		curr_op = loopaddr;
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

/**
 * @brief 处理 do 语句
 */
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
	
	rec_addr = curr_op;
	if (get_const_eval(&val, 1) == 0)
	{
		curr_op = rec_addr;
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

/**
 * @brief 处理 if 语句
 */
void keyif()
{
	int ifaddr, elseaddr;

	get_token();
	if (tok.name[0] != '(')
		serror(7, tok.line);
	eval();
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
	
	if (last_addr < curr_op)
	{
		last_addr = curr_op;
	}
}

/**
 * @brief 处理 goto 语句
 */
void keygoto()
{
	int t;
	get_token();
	if (tok.type != ID)
		serror(7, tok.line);
	*(opcode + curr_op++) = TK_JMP;
	t = find_xvar((char *)tok.name);
	if (t == -1)
	{
		strcpy(xlabel[cur_xlabel].name, (char *)tok.name);
		xlabel[cur_xlabel].addr = curr_op;
		xlabel[cur_xlabel].param[0] = tok.line;
		cur_xlabel++;
		curr_op += 3;
	}
	else
	{
		last_goto = curr_op - 1;
		*(opcode + curr_op++) = xvar[t].addr;
		*(opcode + curr_op++) = xvar[t].addr >> 8;
		*(opcode + curr_op++) = xvar[t].addr >> 16;
		
		if (last_addr < xvar[t].addr)
		{
			last_addr = xvar[t].addr;
		}
	}
	get_token();
	if (tok.name[0] != ';')
		serror(12, tok.line);
}
