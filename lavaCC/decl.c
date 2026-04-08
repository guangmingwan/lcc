#include <stdio.h>
#include "code.h"
#include "debug.h"

int main_addr;
int main_blank, cur_func, load_blank;
int var_addr, pvar_addr, tvar_addr;
int cur_var, cur_xvar, cur_xlabel, cur_struct, cur_funcid, cur_bblank;
int last_addr, last_goto;
int is_pfunc = 0;
VAR var[16384];			// 全局变量及局部变量
VAR xvar[256 * 8];		// 局部标号
VAR xlabel[256 * 8];	// 尚未确定的标号
BACKBLANK bblank[1024]; // 尚未确定的函数地址
struct sstruct dstruct[50];

/* 调试符号相关外部变量 */
extern int generate_ldb;
extern char SrcName[];
extern int curr_op;

/* 函数定义信息（用于调试符号） */
int func_def_line = 0;  /* 函数定义起始行号 */
char func_def_file[260] = {0};  /* 函数定义所在文件 */

int declvar(int flag);

extern float i2f(int i);
extern int f2i(float f);
extern int utf8_to_gb(char *utf8, char *gb);
extern int source_encoding;
extern int preset_length;
extern char preset_string[0x10000];
extern int cur_tok;
extern int first_ptr;
extern void expr();
extern void exp_make_code();

void edit_addr(int *addr, int bytes)
{
	int t;

	if (RamBits <= 16)
		return;
	if (bytes == 2)
	{
		t = *addr;
		if (t & 1)
			*addr = t + 1;
	}
	else if (bytes == 4)
	{
		t = *addr;
		if (t & 3)
			*addr = t + 4 - (t & 3);
	}
}

void debugfunc()
{
	if (debug)
	{
		*(opcode + curr_op++) = TK_FUNCID;
		*(opcode + curr_op++) = cur_funcid;
		*(opcode + curr_op++) = cur_funcid >> 8;
		*(opcode + curr_op++) = cur_funcid >> 16;
	}
	/* 记录函数信息到调试符号表 */
	if (generate_ldb && cur_func >= 0)
	{
		/* 调试输出 */
		if (debug) {
			printf("[DEBUG] debugfunc: func_id=%d, name=%s, file=%s, line=%d\n",
			       cur_funcid, var[cur_func].name, func_def_file, func_def_line);
		}
		/* 使用保存的函数定义行号和文件名 */
		dbg_add_func(cur_funcid, var[cur_func].name, var[cur_func].addr, func_def_file, func_def_line);
	}
}

static int emit_preset_data(char *pcode, int op, int addr, const unsigned char *data, int len)
{
	int i;

	*(pcode + op++) = TK_PRESET;
	*(pcode + op++) = addr;
	*(pcode + op++) = addr >> 8;
	if (RamBits > 16)
		*(pcode + op++) = addr >> 16;
	*(pcode + op++) = len;
	*(pcode + op++) = len >> 8;
	for (i = 0; i < len; i++)
		*(pcode + op++) = data[i];
	return op;
}

static int copy_literal_bytes(unsigned char *buf, int buf_size)
{
	int len;

	if (source_encoding == 1)
	{
		char temp[512];

		memset(temp, 0, sizeof(temp));
		if (preset_length > 0)
			utf8_to_gb(preset_string, temp);
		else
			utf8_to_gb((char *)tok.name + 1, temp);
		len = strlen(temp) + 1;
		if (len > buf_size)
			serror(37, tok.line);
		memcpy(buf, temp, len);
	}
	else if (preset_length > 0)
	{
		len = preset_length;
		if (len > buf_size)
			serror(37, tok.line);
		memcpy(buf, preset_string, len);
	}
	else
	{
		len = tok.val;
		if (len > buf_size)
			serror(37, tok.line);
		memcpy(buf, tok.name + 1, len);
	}
	return len;
}

static int emit_char_array_literal_bytes(char *pcode, int op, int limit, int grow_array)
{
	unsigned char buf[512];
	int len;
	int copy_len;
	int i;

	len = copy_literal_bytes(buf, sizeof(buf));
	if (grow_array)
	{
		copy_len = len;
		for (i = 0; i < copy_len; i++)
			*(pcode + op++) = buf[i];
		return copy_len;
	}
	if (len > limit + 1)
		serror(43, tok.line);
	copy_len = len;
	if (copy_len > limit)
		copy_len = limit;
	for (i = 0; i < copy_len; i++)
		*(pcode + op++) = buf[i];
	for (; i < limit; i++)
		*(pcode + op++) = 0;
	return copy_len;
}

static int emit_global_string_literal(char *pcode, int op, int *str_addr)
{
	unsigned char buf[512];
	int len;

	len = copy_literal_bytes(buf, sizeof(buf));
	*str_addr = var_addr;
	op = emit_preset_data(pcode, op, *str_addr, buf, len);
	var_addr += len;
	if (RamBits == 16 && var_addr > VAR_END_ADDR)
		serror(15, tok.line);
	return op;
}

static int emit_global_ptr_value(char *pcode, int op, int addr, int val)
{
	unsigned char data[4];

	data[0] = val;
	data[1] = val >> 8;
	data[2] = val >> 16;
	data[3] = val >> 24;
	return emit_preset_data(pcode, op, addr, data, 4);
}

static void emit_local_ptr_array_assign(int var_id, int index)
{
	TEMP[total_sym].type = CONLONG;
	TEMP[total_sym].val = index;
	total_sym++;
	TEMP[total_sym].type = CONLONG;
	TEMP[total_sym].val = 2;
	total_sym++;
	TEMP[total_sym].type = TK_LSHIFT;
	total_sym++;
	TEMP[total_sym].type = LOFFSET;
	TEMP[total_sym].val = var[var_id].addr;
	total_sym++;
	if (var[var_id].attrib[0])
	{
		if (RamBits > 16 || (var[var_id].type0 >= P_CHAR && var[var_id].type0 <= P_LONG))
			TEMP[total_sym].type = LVLONG;
		else
			TEMP[total_sym].type = LVINT;
		total_sym++;
		TEMP[total_sym].type = TK_ADD;
		total_sym++;
	}
	TEMP[total_sym].type = TK_LPTR;
	total_sym++;
}

static void emit_string_temp_from_token()
{
	TEMP[total_sym].type = CONSTRING;
	TEMP[total_sym].val = tok.val;
	if (source_encoding == 1)
	{
		char temp[256];
		int gb_len = 0;

		memset(temp, 0, sizeof(temp));
		utf8_to_gb((char *)tok.name, temp);
		gb_len = strlen(temp);
		TEMP[total_sym].val = gb_len;
		strcpy(TEMP[total_sym].name, temp);
	}
	else
	{
		strcpy(TEMP[total_sym].name, (char *)tok.name);
	}
	total_sym++;
	get_token();
}

static void emit_const_long_temp_from_token()
{
	int val = tok.val;

	if (tok.name[0] == '-')
	{
		get_token();
		if (tok.type != ICON)
			serror(7, tok.line);
		val = -tok.val;
	}
	TEMP[total_sym].type = CONLONG;
	TEMP[total_sym].val = val;
	total_sym++;
	get_token();
}

static int count_brace_init_items()
{
	int count = 0;
	int depth = 1;
	int save_cur_tok = cur_tok;

	for (;;)
	{
		get_token();
		if (tok.name[0] == '{')
		{
			depth++;
		}
		else if (tok.name[0] == '}')
		{
			depth--;
			if (depth == 0)
				break;
		}
		else if (depth == 1)
		{
			count++;
			for (;;)
			{
				get_token();
				if (tok.name[0] == '{')
				{
					depth++;
					break;
				}
				if (tok.name[0] == '}')
				{
					depth--;
					goto count_done;
				}
				if (tok.name[0] == ',')
					break;
			}
		}
	}
count_done:
	cur_tok = save_cur_tok;
	return count;
}

static void init_local_ptr_array(int var_id, int unsized_array)
{
	int count = 0;
	int total_count = var[var_id].param[1];

	get_token();
	if (tok.name[0] != '{')
		serror(7, tok.line);
	if (unsized_array)
	{
		total_count = count_brace_init_items();
		var[var_id].param[1] = total_count;
		tvar_addr += (total_count - 1) * 4;
		if (RamBits == 16 && tvar_addr + var_addr > VAR_END_ADDR)
			serror(15, tok.line);
	}
	get_token();
	while (tok.name[0] != '}')
	{
		total_sym = 0;
		emit_local_ptr_array_assign(var_id, count);
		if (tok.type == STRING)
		{
			emit_string_temp_from_token();
		}
		else if (tok.type == ICON || tok.name[0] == '-')
		{
			emit_const_long_temp_from_token();
		}
		else
		{
			expr();
		}
		TEMP[total_sym].type = TK_LET;
		total_sym++;
		exp_make_code();
		first_ptr = 0;
		*(opcode + curr_op++) = TK_pop;
		count++;
		if (total_count > 1 && count > total_count)
			serror(43, tok.line);
		if (tok.name[0] == '}')
			break;
		if (tok.name[0] != ',')
			serror(7, tok.line);
		get_token();
	}
	get_token();
}

int find_struct(char *name)
{
	int i;
	for (i = 0; i < cur_struct; i++)
		if (strcmp(dstruct[i].name, name) == 0)
			return i;
	return -1;
}

int find_member(char *name, int snum)
{
	int i;
	for (i = 0; i < dstruct[snum].members; i++)
		if (strcmp(dstruct[snum].member[i].name, name) == 0)
			return i;
	return -1;
}

int find_var(char *name)
{
	int i;
	for (i = 0; i < cur_var; i++)
	{
		if (strcmp(var[i].name, name) == 0)
		{
			if (var[i].func_id == 0 || var[i].func_id == -cur_funcid)
				return i;
			else if (var[i].func_id == cur_funcid)
				return i | 0x4000;
		}
	}
	return -1;
}

void del_local()
{
	int i;
	for (i = cur_var - 1; i >= 0; i--)
	{
		int id = var[i].func_id;
		if (id < 0)
			id = -id;
		if (id != cur_funcid)
			break;
	}
	cur_var = i + 1;
}

int find_xvar(char *name)
{
	int i;
	for (i = 0; i < cur_xvar; i++)
		if (strcmp(xvar[i].name, name) == 0)
			break;
	if (i == cur_xvar)
		i = -1;
	return i;
}

extern char *initvar;
int initvar_op = 0;
int golbal_var_op = 0;
void golbal_var_update()
{
	if (golbal_var_op > 0)
	{
		// 修改全局变量尾部位置
		int n = golbal_var_op;
		*(opcode + n++) = TK_SETSP;
		edit_addr(&var_addr, 4);
		*(opcode + n++) = var_addr;
		*(opcode + n++) = var_addr >> 8;
		if (RamBits > 16)
			*(opcode + n++) = var_addr >> 16;
		if (initvar_op != 0)
		{
			// 修改跳转位置为补充初始化位置(即当前位置)
			*(opcode + main_blank) = curr_op;
			*(opcode + main_blank + 1) = curr_op >> 8;
			*(opcode + main_blank + 2) = curr_op >> 16;
			// 追加补充初始化变量代码
			memcpy(opcode + curr_op, initvar, initvar_op);
			curr_op += initvar_op;
			// 跳转到main
			*(opcode + curr_op++) = TK_JMP;
			*(opcode + curr_op++) = main_addr;
			*(opcode + curr_op++) = main_addr >> 8;
			*(opcode + curr_op++) = main_addr >> 16;
		}
		// golbal_var_op = 0;
	}
}

int can_local_var = 0;
int local_var_op = 0;
void local_var_update()
{
	if (local_var_op > 0)
	{
		int n = local_var_op;
		*(opcode + n++) = TK_ADDBP;
		edit_addr(&tvar_addr, 4);
		*(opcode + n++) = tvar_addr;
		*(opcode + n++) = tvar_addr >> 8;
		if (RamBits > 16)
			*(opcode + n++) = tvar_addr >> 16;
		local_var_op = 0;
	}
}

char func_name[32] = {0};

void keyfunc()
{
	int many, ismain, i, t, addr;
	int cur_tvar;
	int have_declare;
	int last_code;
	int param0;
	int is_va_list = 0;

	last_addr = 0;

	get_token();
	if (tok.name[0] == '*')
	{
		get_token();
	}
	if (tok.type != ID)
		serror(7, tok.line);
	memcpy(func_name, tok.name, 31);
	func_name[31] = 0;
	/* 保存函数定义的起始行号和文件名 */
	func_def_line = tok.line;
	strncpy(func_def_file, getIncName(), sizeof(func_def_file) - 1);
	func_def_file[sizeof(func_def_file) - 1] = '\0';
	if ((cur_tvar = find_var((char *)tok.name)) != -1)
	{
		if (var[cur_tvar].addr)
			serror(20, tok.line);
		have_declare = 1;
	}
	else
	{
		cur_tvar = cur_var++;
		have_declare = 0;
	}
	strcpy(var[cur_tvar].name, (char *)tok.name);
	// var[cur_tvar].addr=curr_op;
	many = 1;
	cur_xvar = 0;
	cur_xlabel = 0;
	// cur_tvar=cur_var++;
	if (RamBits > 16)
		tvar_addr = 8;
	else
		tvar_addr = 5;
	get_token();
	if (tok.name[0] != '(')
		serror(7, tok.line);
	get_token();
	if (tok.type == TYPE && tok.name[0] == XVOID)
	{
		get_token();
		if (tok.name[0] == '*')
		{
			put_token();
			put_token();
			get_token();
		}
	}
	if (tok.name[0] != ')')
	{
		for (;;)
		{
			if (many >= 10)
				serror(22, tok.line);
			if (tok.type == TYPE)
			{
				t = declvar(0x80);
				if (have_declare)
				{
					if (var[cur_tvar].param[many] != (t & 0xff) || var[cur_tvar].attrib[many] != (t >> 8))
						serror(20, tok.line);
				}
				else
				{
					var[cur_tvar].param[many] = t & 0xff;
					var[cur_tvar].attrib[many] = t >> 8;
				}
			}
			else if (tok.name[0] == STRUCT)
			{ // 结构引用做形参
				if (have_declare)
				{
					if (var[cur_tvar].param[many] != keystruct(2) || var[cur_tvar].attrib[many] != 1)
						serror(20, tok.line);
				}
				else
				{
					var[cur_tvar].param[many] = keystruct(2);
					var[cur_tvar].attrib[many] = 1;
				}
			}
			else
			{
				// serror(7,tok.line);
				if (tok.name[0] != '.')
					serror(7, tok.line);
				get_token();
				if (tok.name[0] != '.')
					serror(7, tok.line);
				get_token();
				if (tok.name[0] != '.')
					serror(7, tok.line);
				get_token();
				if (tok.name[0] != ')')
					serror(22, tok.line);
				is_va_list = 1;
				break;
			}
			many++;
			if (tok.name[0] == ')')
				break;
			if (tok.name[0] != ',')
				serror(7, tok.line);
			get_token();
		}
	}
	param0 = (many - 1) | 0x100;
	if (is_va_list)
	{
		param0 |= 0x200;
	}
	if (have_declare)
	{
		if (var[cur_tvar].param[0] != param0)
			serror(20, tok.line);
	}
	else
		var[cur_tvar].param[0] = param0; // 函数的参数个数
	var[cur_tvar].func_id = 0;
	cur_func = cur_tvar;
	get_token();
	if (tok.name[0] == ';')
	{ // 函数声明
		var[cur_tvar].addr = 0;
		del_local();
		cur_funcid--;
		return;
	}
	if (is_pfunc)
	{
		*(opcode + curr_op++) = (char)TK_MEMCPY;
	}
	if (tok.name[0] != '{')
		serror(7, tok.line);
	if (!have_func)
	{
		if (all_in_ram)
		{
			*(opcode + curr_op++) = TK_LOADALL;
			load_blank = curr_op;
		}
		golbal_var_op = curr_op;
		*(opcode + curr_op++) = TK_SETSP;
		edit_addr(&var_addr, 4);
		*(opcode + curr_op++) = var_addr;
		*(opcode + curr_op++) = var_addr >> 8;
		if (RamBits > 16)
			*(opcode + curr_op++) = var_addr >> 16;
		*(opcode + curr_op++) = TK_JMP;
		main_blank = curr_op;
		curr_op += 3;
	}
	have_func = 1;
	var[cur_tvar].addr = curr_op;
	if (!strcmp(var[cur_tvar].name, "main"))
	{
		ismain = 1;
		main_addr = curr_op;
		*(opcode + main_blank) = curr_op;
		*(opcode + main_blank + 1) = curr_op >> 8;
		*(opcode + main_blank + 2) = curr_op >> 16;
	}
	else
		ismain = 0;
	// 记录局部变量设置位置
	local_var_op = curr_op;
	*(opcode + curr_op++) = TK_ADDBP;
	edit_addr(&tvar_addr, 4);
	*(opcode + curr_op++) = tvar_addr;
	*(opcode + curr_op++) = tvar_addr >> 8;
	if (RamBits > 16)
		*(opcode + curr_op++) = tvar_addr >> 16;
	*(opcode + curr_op++) = many - 1;
	debugfunc();
	//
	for (;;)
	{
		int is_static_struct = 0;
		get_token();
		//
		if (tok.name[0] == STATIC)
		{
			get_token();
			if (tok.name[0] == STRUCT)
			{
				is_static_struct = 1;
			}
			put_token();
			put_token();
			get_token();
		}
		//
		if (tok.type == TYPE && !is_static_struct)
		{
			declvar(0);
			if (tok.name[0] != ';')
				serror(12, tok.line);
		}
		else if (tok.name[0] == STRUCT || is_static_struct)
		{
			keystruct(1);
		}
		else if (tok.name[0] == ';')
		{
			;
		}
		else if (tok.type == FEND)
			serror(19, tok.line);
		else
			break;
	}
	put_token();
	// 记录局部变量设置位置
	// 改到前面了
	for (;;)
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
	/*if (var[cur_func].type) {
		*(opcode+curr_op++)=CONCHAR;
		*(opcode+curr_op++)=0;
	}
	if (ismain) *(opcode+curr_op++)=TK_EXIT;
	else *(opcode+curr_op++)=TK_SUBBP;*/
	for (i = 0; i < cur_xlabel; i++)
	{
		t = find_xvar(xlabel[i].name);
		if (t == -1)
			serror(47, xlabel[i].param[0]);
		addr = xvar[t].addr;
		*(opcode + xlabel[i].addr) = addr;
		*(opcode + xlabel[i].addr + 1) = addr >> 8;
		*(opcode + xlabel[i].addr + 2) = addr >> 16;
		//
		if (last_addr < addr)
		{
			last_addr = addr;
		}
	}
	if (debug == 0)
	{ // debug状态要求保留符号
		for (i = cur_var - 1; i >= 0; i--)
		{ // 离开函数，清除其局部变量
			int id = var[i].func_id;
			if (id < 0)
				id = -id;
			if (id == cur_funcid)
				cur_var = i;
			else
				break;
		}
	}
	// debug:不生成多余的return和exit
	last_code = *(opcode + curr_op - 1);
	if (ismain)
	{
		if (last_addr >= curr_op || last_code != TK_EXIT)
		{
			if (var[cur_func].type)
			{
				*(opcode + curr_op++) = CONCHAR;
				*(opcode + curr_op++) = 0;
			}
			*(opcode + curr_op++) = TK_EXIT;
		}
	}
	else if (last_addr >= curr_op || (last_code != TK_SUBBP && last_goto != curr_op - 4))
	{
		// printf("警告:(%d) 0x%x>=0x%x, 0x%x=0x%x", tok.line, last_addr, curr_op, last_goto, curr_op - 4);
		if (var[cur_func].type)
		{
			swarning(41, tok.line);
			//
			*(opcode + curr_op++) = CONCHAR;
			*(opcode + curr_op++) = 0;
		}
		*(opcode + curr_op++) = TK_SUBBP;
	}
	/* 更新函数结束地址 */
	if (generate_ldb && cur_func >= 0)
	{
		dbg_update_func_end(cur_funcid, curr_op);
	}
}

extern int _ff;
extern int get_const_eval(int *val, int makecode);
extern int preset_length;
extern char preset_string[0x10000];
void decvar()
{
	int bytes, num, t, t2, type, group_blank, i, num0;
	int val;
	char ff;
	int tt;
	int tt0;
	int tt2 = 0;
	int tt3 = 0;
	int type0, bytes0;
	char *pcode, *rec_opcode;
	int op, rec_op;
	int var_base_addr;
	preset_length = -1;
	if (golbal_var_op == 0)
	{
		pcode = opcode;
		op = curr_op;
	}
	else
	{
		pcode = initvar;
		op = initvar_op;
	}

	if (tok.name[0] == STATIC)
	{
		get_token();
		if (tok.type != TYPE)
			serror(7, tok.line);
	}

	switch (tt = tok.name[0])
	{
	case XCHAR:
		bytes = 1;
		type = VCHAR;
		break;
	case XINT:
		bytes = 2;
		type = VINT;
		break;
	case XLONG:
		bytes = 4;
		type = VLONG;
		break;
	case XFLOAT:
		bytes = 4;
		type = VFLOAT;
		break;
	case P_CHAR:
		tt2 = VCHAR; // debug:
		bytes = 4;
		type = VLONG;
		break;
	case P_INT:
		tt2 = VINT; // debug:
		bytes = 4;
		type = VLONG;
		break;
	case P_LONG:
		tt2 = VLONG; // debug:
		bytes = 4;
		type = VLONG;
		break;
	case XVOID:
		bytes = 4;
		type = VLONG;
		break;
	}
	type0 = type;
	bytes0 = bytes;
	do
	{
		num = 1;
		num0 = 0;
		get_token();
		//
		tt0 = tt;
		tt3 = 0;
		if (tok.name[0] == '*')
		{
			if (tt >= XCHAR && tt <= XLONG)
			{
				tt0 = tt - XCHAR + P_CHAR;
				tt3 = tt - XCHAR + VCHAR;
			}
			else if (tt == XVOID)
			{
				tt0 = P_VOID;
			}
			else if (tt == XFLOAT)
			{
				tt0 = P_FLOAT;
				tt3 = VFLOAT;
			}
			get_token();
		}
		if (tt3)
		{
			type = tt3;
			bytes = 4;
		}
		else if (tt2)
		{
			type = tt2;
			bytes = 4;
		}
		else
		{
			type = type0;
			bytes = bytes0;
		}
		//
		if (tok.type != ID)
			serror(14, tok.line);
		if (find_var((char *)tok.name) != -1)
			serror(16, tok.line);
		strcpy(var[cur_var].name, (char *)tok.name);
		var[cur_var].type = type;
		var[cur_var].bytes = bytes;
		edit_addr(&var_addr, bytes);
		var[cur_var].addr = var_addr;
		var[cur_var].attrib[0] = 0;
		var[cur_var].type0 = tt0;
		t = 0;
		get_token();
		while (tok.name[0] == '[')
		{
			get_token();
			if (tok.name[0] == ']')
			{
				if (t)
					serror(7, tok.line);
				else
				{
					put_token();
					tok.val = 1;
				}
			}
			else
			{
				put_token();
				tok.val = coneval(&ff);
				if (ff)
					serror(62, tok.line);
				if (tok.val < 0)
					serror(7, tok.line); // debug: 2 -> 1 -> 0
				if (tok.val == 1)
					num0 = 1; // 下标真的是1
			}
			num *= tok.val;
			t++;
			if (t > 8)
				serror(34, tok.line);
			var[cur_var].param[t] = tok.val;
			if (num < 0)
				serror(7, tok.line); // debug: 1 -> 0
			get_token();
			if (tok.name[0] != ']')
				serror(7, tok.line);
			get_token();
		} // end while
		if ((tt2 == VINT || tt2 == VLONG || tt3 == VINT || tt3 == VLONG) && t != 0)
		{
			serror(73, tok.line);
		}
		if ((tt2 || tt3) && t == 0)
		{ // 无数组的指针可以当成引用来使用
			t++;
			var[cur_var].param[0] = t;
			var[cur_var].param[t] = 1;
			var[cur_var].attrib[0] = 1;
		}
		else
		{
		var[cur_var].param[0] = t;
		}
		var_base_addr = var[cur_var].addr;
		var_addr += bytes * num;
		if (RamBits == 16 && var_addr > VAR_END_ADDR)
			serror(15, tok.line);
		if (tok.name[0] == '=')
		{
			get_token();
			if (tok.name[0] != '{')
			{
				if (tok.type != ICON)
				{
					if (tok.name[0] == '-')
						goto xxx;
					if (tok.name[0] != '"')
						goto xxx; // serror(7,tok.line);
					if (tt0 == P_CHAR && bytes == 4)
					{
						int str_addr;

						if (t != 1)
							serror(7, tok.line);
						op = emit_global_string_literal(pcode, op, &str_addr);
						op = emit_global_ptr_value(pcode, op, var_base_addr, str_addr);
						preset_length = -1;
						get_token();
						goto decvar_init_done;
					}
					if (t != 1)
						serror(7, tok.line);
					if (bytes != 1)
						serror(7, tok.line);
					*(pcode + op++) = TK_PRESET;
					*(pcode + op++) = var_addr - bytes * num;
					*(pcode + op++) = (var_addr - bytes * num) >> 8;
					if (RamBits > 16)
						*(pcode + op++) = (var_addr - bytes * num) >> 16;
					group_blank = op;
					op += 2;
						if (num == 1 && num0 == 0)
						{
							i = emit_char_array_literal_bytes(pcode, op, 0, 1);
							op += i;
							preset_length = -1;
							t2 = i;
							*(pcode + group_blank) = t2;
							*(pcode + group_blank + 1) = t2 >> 8;
							var_addr += t2 - 1;
							var[cur_var].param[1] = t2;
						}
						else
						{
							i = emit_char_array_literal_bytes(pcode, op, num, 0);
							op += num;
							preset_length = -1;
							t2 = num;
							*(pcode + group_blank) = t2;
							*(pcode + group_blank + 1) = t2 >> 8;
						}
				}
				else
				{
				xxx:
					put_token();
					// val=/*tok.val=*/coneval(&ff);
					rec_opcode = opcode;
					rec_op = curr_op;
					opcode = pcode;
					curr_op = op;
					if (get_const_eval(&val, 0) != 0)
					{
						serror(7, tok.line);
					}
					curr_op = rec_op;
					opcode = rec_opcode;
					ff = _ff;
					//
					*(pcode + op++) = TK_PRESET;
					*(pcode + op++) = var_addr - bytes * num;
					*(pcode + op++) = (var_addr - bytes * num) >> 8;
					if (RamBits > 16)
						*(pcode + op++) = (var_addr - bytes * num) >> 16;
					*(pcode + op++) = bytes;
					*(pcode + op++) = 0;
					if (bytes == 1)
						*(pcode + op++) = val;
					else if (bytes == 2)
					{
						*(pcode + op++) = val;
						*(pcode + op++) = val >> 8;
					}
					else
					{
						if (type == VFLOAT)
						{
							if (!ff)
								val = f2i((float)val);
						}
						else if (type == VLONG)
						{
							if (ff)
								val = (int)i2f(val);
						}
						*(pcode + op++) = val;
						*(pcode + op++) = val >> 8;
						*(pcode + op++) = val >> 16;
						*(pcode + op++) = val >> 24;
					}
				}
				get_token();
			}
			else
			{
				if (t == 0)
					serror(7, tok.line);
				if (tt0 == P_CHAR && bytes == 4)
				{
					int save_cur_tok;
					int count = 0;

					if (t != 1)
						serror(7, tok.line);
					if (var[cur_var].param[1] == 1)
					{
						save_cur_tok = cur_tok;
						for (;;)
						{
							get_token();
							if (tok.name[0] == '}')
								break;
							count++;
							for (;;)
							{
								get_token();
								if (tok.name[0] == '}')
									goto ptr_array_count_done;
								if (tok.name[0] == ',')
									break;
							}
						}
					ptr_array_count_done:
						cur_tok = save_cur_tok;
						var[cur_var].param[1] = count;
						var_addr = var_base_addr + count * 4;
						if (RamBits == 16 && var_addr > VAR_END_ADDR)
							serror(15, tok.line);
					}
					count = 0;
					for (;;)
					{
						get_token();
						if (tok.name[0] == '}')
							break;
						if (tok.type != ICON)
						{
							int str_addr;

							if (tok.name[0] == '-')
								goto xxx2_ptr;
							if (tok.name[0] != '"')
								goto xxx2_ptr;
							op = emit_global_string_literal(pcode, op, &str_addr);
							op = emit_global_ptr_value(pcode, op, var_base_addr + count * 4, str_addr);
							preset_length = -1;
						}
						else
						{
						xxx2_ptr:
							put_token();
							rec_opcode = opcode;
							rec_op = curr_op;
							opcode = pcode;
							curr_op = op;
							if (get_const_eval(&val, 0) != 0)
							{
								serror(7, tok.line);
							}
							curr_op = rec_op;
							opcode = rec_opcode;
							op = emit_global_ptr_value(pcode, op, var_base_addr + count * 4, val);
						}
						count++;
						if (var[cur_var].param[1] > 1 && count > var[cur_var].param[1])
							serror(43, tok.line);
						get_token();
						if (tok.name[0] == '}')
							break;
						if (tok.name[0] != ',')
							serror(7, tok.line);
					}
					get_token();
				}
				else
				{
					*(pcode + op++) = TK_PRESET;
					*(pcode + op++) = var_addr - bytes * num;
					*(pcode + op++) = (var_addr - bytes * num) >> 8;
					if (RamBits > 16)
						*(pcode + op++) = (var_addr - bytes * num) >> 16;
					group_blank = op;
					op += 2;
					for (;;)
					{
						get_token();
						if (tok.name[0] == '}')
							break;
						if (tok.type != ICON)
						{
							if (tok.name[0] == '-')
								goto xxx2;
							if (tok.name[0] != '"')
								goto xxx2; // serror(7,tok.line);
							if (bytes != 1)
								serror(7, tok.line);
							t2 = var[cur_var].param[t];
							emit_char_array_literal_bytes(pcode, op, t2, 0);
							op += t2;
							preset_length = -1;
						}
						else
						{
						xxx2:
							put_token();
							// val/*=tok.val*/=coneval(&ff);
							rec_opcode = opcode;
							rec_op = curr_op;
							opcode = pcode;
							curr_op = op;
							if (get_const_eval(&val, 0) != 0)
							{
								serror(7, tok.line);
							}
							curr_op = rec_op;
							opcode = rec_opcode;
							ff = _ff;
							//
							if (bytes == 1)
								*(pcode + op++) = val;
							else if (bytes == 2)
							{
								*(pcode + op++) = val;
								*(pcode + op++) = val >> 8;
							}
							else
							{
								if (type == VFLOAT)
								{
									if (!ff)
										val = f2i((float)val);
								}
								else if (type == VLONG)
								{
									if (ff)
										val = (int)i2f(val);
								}
								*(pcode + op++) = val;
								*(pcode + op++) = val >> 8;
								*(pcode + op++) = val >> 16;
								*(pcode + op++) = val >> 24;
							}
						}
						if (op - 2 - group_blank > bytes * num && var[cur_var].param[1] > 1)
							serror(43, tok.line);
						get_token();
						if (tok.name[0] == '}')
							break;
						if (tok.name[0] != ',')
							serror(7, tok.line);
					} // end for
					t2 = op - 2 - group_blank;
					*(pcode + group_blank) = t2;
					*(pcode + group_blank + 1) = t2 >> 8;
					if (var[cur_var].param[1] == 1)
					{
						if (t2 > bytes * num)
						{
							t2 = (t2 + bytes * num - 1) / (bytes * num);
							var[cur_var].param[1] = t2;
							var_addr += (t2 - 1) * bytes * num;
							if (RamBits == 16 && var_addr > VAR_END_ADDR)
								serror(15, tok.line);
						}
					}
					get_token();
				}
			}
		}
	decvar_init_done:
		// 添加#watch对象
		{
			char chk_name[32 + 1 + 32 + 1];
			chk_name[0] = 0;
			if (in_func)
			{
				strcpy(chk_name, func_name);
				strcat(chk_name, ".");
			}
			strcat(chk_name, var[cur_var].name);
			for (i = 0; i < cur_watch; i++)
			{
				char *p = watch[i].name;
				int read_len = var[cur_var].bytes;
				if (*p == '*')
				{
					p++;
					if (var[cur_var].type0 == P_CHAR)
					{
						read_len = 1;
					}
					else if (var[cur_var].type0 == P_INT)
					{
						read_len = 2;
					}
				}
				if (strcmp(chk_name, p) == 0)
				{
					watch[i].addr = var[cur_var].addr;
					watch[i].bytes = read_len;
					if (watch[i].format[0] == 0)
					{
						switch (watch[i].bytes)
						{
						case 1:
							strcpy(watch[i].format, "%d");
							break;
						case 2:
							strcpy(watch[i].format, "%d");
							break;
						case 4:
							strcpy(watch[i].format, "%x");
							break;
						}
					}
					// printf("警告:(%d),%s,%s:%d,%d\n",tok.line, watch[i].name, watch[i].format, watch[i].addr, watch[i].bytes);
				}
			}
		}
		// var[cur_var].func_id=0;
		var[cur_var].func_id = in_func ? -cur_funcid : 0;
		cur_var++;
	} while (tok.name[0] == ','); // end do
	//
	if (golbal_var_op == 0)
	{
		curr_op = op;
	}
	else
	{
		initvar_op = op;
	}
	preset_length = 0;
}

int declvar(int flag)
{
	int bytes, num, t, type, yinyong_flag;
	char ff;
	int tt;
	int tt0;
	int tt2 = 0;
	int tt3;
	int type0, bytes0;
	int is_array;
	int unsized_array;

	if (flag == 0 && tok.name[0] == STATIC)
	{
		get_token();
		if (tok.type != TYPE)
			serror(7, tok.line);
		decvar();
		return 0;
	}

	switch (tt = tok.name[0])
	{
	case XCHAR:
		bytes = 1;
		type = LVCHAR;
		break;
	case XINT:
		bytes = 2;
		type = LVINT;
		break;
	case XLONG:
		bytes = 4;
		type = LVLONG;
		break;
	case XFLOAT:
		bytes = 4;
		type = LVFLOAT;
		break;
	case P_CHAR:	  // addr相当于P_CHAR
		tt2 = LVCHAR; // debug:
		bytes = 4;
		type = LVLONG;
		break;
	case P_INT:		 // 暂不存在, 未来typedef后才有
		tt2 = LVINT; // debug:
		bytes = 4;
		type = LVLONG;
		break;
	case P_LONG:	  // 暂不存在, 未来typedef后才有
		tt2 = LVLONG; // debug:
		bytes = 4;
		type = LVLONG;
		break;
	case XVOID:
		bytes = 4;
		type = LVLONG;
		break;
	default:
		serror(7, tok.line);
	}
	type0 = type;
	bytes0 = bytes;
	do
	{
		is_array = 0;
		unsized_array = 0;
		num = 1;
		yinyong_flag = 0;
		get_token();
		//
		tt0 = tt;
		tt3 = 0;
		if (tok.name[0] == '*')
		{
			if (tt >= XCHAR && tt <= XLONG)
			{
				tt0 = tt - XCHAR + P_CHAR;
				tt3 = tt - XCHAR + LVCHAR;
			}
			else if (tt == XVOID)
			{
				tt0 = P_VOID;
			}
			else if (tt == XFLOAT)
			{
				tt0 = P_FLOAT;
				tt3 = LVFLOAT;
			}
			get_token();
		}
		else if (tt == XVOID)
		{
			serror(75, tok.line);
		}
		if (tt3)
		{
			type = tt3;
			bytes = 4;
		}
		else if (tt2)
		{
			type = tt2;
			bytes = 4;
		}
		else
		{
			type = type0;
			bytes = bytes0;
		}
		//
		if (tok.type != ID)
		{
			if (tok.name[0] == '&')
			{ // 形参为引用
				get_token();
				if (tok.type != ID)
					serror(14, tok.line);
				yinyong_flag = 1;
			}
			else
				serror(14, tok.line);
		}
		if (find_var((char *)tok.name) != -1)
			serror(16, tok.line);
		strcpy(var[cur_var].name, (char *)tok.name);
		//
		var[cur_var].type = type;
		var[cur_var].bytes = bytes;
		edit_addr(&tvar_addr, bytes);
		var[cur_var].addr = tvar_addr;
		var[cur_var].attrib[0] = yinyong_flag;
		var[cur_var].type0 = tt0;
		t = 0;
		get_token();
		while (tok.name[0] == '[')
		{
			is_array = 1;
			if ((flag & 0x80) && (!yinyong_flag))
			{
				yinyong_flag = 1;
				var[cur_var].attrib[0] = yinyong_flag;
				// serror(56,tok.line);
			}
			if (t == 0)
			{
				get_token();
				if (tok.name[0] == ']' && yinyong_flag)
				{
					tok.val = 2;
					put_token();
				}
				else if (tok.name[0] == ']' && flag == 0 && tt0 == P_CHAR)
				{
					tok.val = 1;
					put_token();
					unsized_array = 1;
				}
				else
				{
					put_token();
					tok.val = coneval(&ff);
					if (ff)
						serror(62, tok.line);
				}
			}
			else
			{
				tok.val = coneval(&ff);
				if (ff)
					serror(62, tok.line);
			}
			if (tok.val < 0)
				serror(7, tok.line); // debug: 2 -> 1 -> 0
			num *= tok.val;
			t++;
			if (t > 8)
				serror(34, tok.line);
			var[cur_var].param[t] = tok.val;
			if (num < 0)
				serror(7, tok.line); // debug: 1 -> 0
			get_token();
			if (tok.name[0] != ']')
				serror(7, tok.line);
			get_token();
		}
		if ((tt2 == LVINT || tt2 == LVLONG || tt3 == LVINT || tt3 == LVLONG) && t != 0)
		{
			serror(73, tok.line);
		}
		if ((tt2 || tt3) && t == 0)
		{ // 无数组的指针可以当成引用来使用
			t++;
			var[cur_var].param[0] = t;
			var[cur_var].param[t] = 1;
			var[cur_var].attrib[0] = 1;
		}
		else
		{
			var[cur_var].param[0] = t;
		}
		tt3 = 0;
		if (flag & 0x80 || yinyong_flag)
			tvar_addr += 4; // 形参固定占4字节
		else
			tvar_addr += bytes * num;
		if (RamBits == 16 && tvar_addr + var_addr > VAR_END_ADDR)
			serror(15, tok.line);
		var[cur_var].func_id = cur_funcid;
		cur_var++;
		if (flag & 0x80)
			break; // 单变量定义，用于形参
		//
		if (tok.name[0] == '=' && is_array == 0)
		{
			put_token();
			put_token();
			eval();
		}
		else if (tok.name[0] == '=' && is_array && tt0 == P_CHAR && bytes == 4)
		{
			init_local_ptr_array(cur_var - 1, unsized_array);
		}
		else if (unsized_array)
		{
			serror(7, tok.line);
		}
	} while (tok.name[0] == ',');
	return type | (yinyong_flag ? 0x100 : 0);
}

void declare()
{
	int type, t;
	int is_star = 0;
	int tt, tt0, tt2 = 0, tt3, type0;

	switch (tt = tok.name[0])
	{
	case XCHAR:
		type = VCHAR;
		break;
	case XINT:
		type = VINT;
		break;
	case XLONG:
		type = VLONG;
		break;
	case XFLOAT:
		type = VFLOAT;
		break;
	case XVOID:
		type = 0;
		break;
	case P_CHAR:
		tt2 = VCHAR;
		type = VLONG;
		break;
	case P_INT:
		tt2 = VINT;
		type = VLONG;
		break;
	case P_LONG:
		tt2 = VLONG;
		type = VLONG;
		break;
	}
	type0 = type;
	// bytes0 = bytes;
	//
	get_token();
	//
	tt0 = tt;
	tt3 = 0;
	if (tok.name[0] == '*')
	{
		is_star = 1;
		if (tt >= XCHAR && tt <= XLONG)
		{
			tt0 = tt - XCHAR + P_CHAR;
			tt3 = tt - XCHAR + VCHAR;
		}
		else if (tt == XVOID)
		{
			tt0 = P_VOID;
			type0 = VLONG;
		}
		else if (tt == XFLOAT)
		{
			tt0 = P_FLOAT;
			tt3 = VFLOAT;
		}
		get_token();
	}
	/*else if (tt == XVOID)//后面还会有判断, 不能在这里判断出错
	{
		serror(75, tok.line);
	}*/
	if (tt3)
	{
		type = tt3; /*bytes = 4;*/
	}
	else if (tt2)
	{
		type = tt2; /*bytes = 4;*/
	}
	else
	{
		type = type0; /*bytes = bytes0;*/
	}
	//
	if (tok.type != ID)
		serror(14, tok.line);
	if (sys_func((char *)tok.name))
	{
		swarning(48, tok.line);
	}
	if ((t = find_var((char *)tok.name)) != -1)
	{
		if (t >= 0x4000)
			serror(16, tok.line); // 局部变量
		if (type != var[t].type)
			serror(16, tok.line);
		get_token();
		if (tok.name[0] == '(')
			goto xxx;
		else
			serror(16, tok.line);
	}
	get_token();
	if (tok.name[0] == '(')
	{
	xxx:
		if (is_star)
			put_token();
		put_token();
		put_token();
		var[cur_var].type = type;
		var[cur_var].type0 = tt0;
		cur_funcid++;
		in_func = 1;
		keyfunc();
		local_var_update();
		in_func = 0;
	}
	else
	{
		// if (have_func) serror(23,tok.line);
		if (type == 0)
			serror(7, tok.line); // 只有void函数,没有void变量
		if (is_star)
			put_token();
		put_token();
		put_token();
		put_token();
		get_token();
		decvar();
		if (tok.name[0] != ';')
			serror(12, tok.line);
	}
}

void sdefine()
{
	int s_offset, bytes, cur_member, type, num, t;
	char ff;
	int tt;

	if (in_func)
		serror(50, tok.line);
	if (cur_struct >= 50)
		serror(59, tok.line);
	strcpy(dstruct[cur_struct].name, (char *)tok.name);
	dstruct[cur_struct].members = 0;
	s_offset = 0;
	cur_member = 0;
	get_token();
	if (tok.name[0] != '{')
		serror(7, tok.line);
	get_token();
	do
	{
		int tt2 = 0;
		if (tok.type == TYPE || tok.name[0] == STRUCT)
		{
			switch (tt = tok.name[0])
			{
			case XCHAR:
				type = VCHAR;
				bytes = 1;
				break;
			case XINT:
				type = VINT;
				bytes = 2;
				break;
			case XLONG:
				type = VLONG;
				bytes = 4;
				break;
			case XFLOAT:
				type = VFLOAT;
				bytes = 4;
				break;
			case P_CHAR:
				tt2 = VCHAR;
				type = VLONG;
				bytes = 4;
				break;
			case P_INT:
				tt2 = VINT;
				type = VLONG; // VLONG;
				bytes = 4;
				break;
			case P_LONG:
				tt2 = VLONG;
				type = VLONG;
				bytes = 4;
				break;
			case STRUCT:
				get_token();
				t = find_struct((char *)tok.name);
				if (t == -1)
					serror(53, tok.line);
				type = t | 0x100;
				bytes = dstruct[t].bytes;
				break;
			}
			do
			{
				num = 1;
				get_token();
				if (tok.type != ID)
					serror(7, tok.line);
				if (find_member((char *)tok.name, cur_struct) != -1)
					serror(51, tok.line);
				if (cur_member >= 32)
					serror(58, tok.line);
				strcpy(dstruct[cur_struct].member[cur_member].name, (char *)tok.name);
				dstruct[cur_struct].member[cur_member].type = type;
				dstruct[cur_struct].member[cur_member].bytes = bytes;
				if (type & 0x100)
					edit_addr(&s_offset, 4);
				else
					edit_addr(&s_offset, bytes);
				dstruct[cur_struct].member[cur_member].addr = s_offset;
				t = 0;
				get_token();
				while (tok.name[0] == '[')
				{
					tok.val = coneval(&ff);
					if (tok.val < 0)
						serror(7, tok.line); // debug: 2 -> 1 -> 0
					num *= tok.val;
					t++;
					if (t > 8)
						serror(34, tok.line);
					dstruct[cur_struct].member[cur_member].param[t] = tok.val;
					if (num < 0)
						serror(7, tok.line); // debug: 1 -> 0
					get_token();
					if (tok.name[0] != ']')
						serror(7, tok.line);
					get_token();
				}
				dstruct[cur_struct].member[cur_member].attrib[0] = 0;
				/*if (tt2 && t == 0)
				{// 无数组的指针可以当成引用来使用
					t++;
					dstruct[cur_struct].member[cur_member].param[0]=t;
					dstruct[cur_struct].member[cur_member].param[t]=1;
					dstruct[cur_struct].member[cur_member].attrib[0]=1;
				}
				else*/
				{
					dstruct[cur_struct].member[cur_member].param[0] = t;
				}
				dstruct[cur_struct].member[cur_member].param[0] = t;
				dstruct[cur_struct].member[cur_member].type0 = tt;
				s_offset += bytes * num;
				if (RamBits == 16 && s_offset + var_addr > VAR_END_ADDR)
					serror(15, tok.line);
				dstruct[cur_struct].members = ++cur_member;
			} while (tok.name[0] == ',');
			if (tok.name[0] != ';')
				serror(7, tok.line);
			get_token();
		}
		else
		{
			serror(7, tok.line);
		}
	} while (tok.name[0] != '}');
	get_token();
	if (tok.name[0] != ';')
		serror(12, tok.line);
	edit_addr(&s_offset, 4);
	dstruct[cur_struct].bytes = s_offset;
	cur_struct++;
}

int keystruct(int flag)
{
	int t, type, bytes, num, yinyong_flag;
	char ff;
	int is_static_struct = 0;
	int is_array;
	if (tok.name[0] == STATIC)
	{
		get_token(); // 已经验证过是STRUCT再进来的
		is_static_struct = 1;
	}
	//
	get_token();
	if (tok.type != ID)
		serror(49, tok.line);
	t = find_struct((char *)tok.name);
	if (t == -1)
	{
		if (flag)
			serror(50, tok.line);
		sdefine();
		return 0;
	}
	/*if (flag==0 && have_func) {
		get_token();
		if (tok.name[0]=='{') serror(52,tok.line);
		serror(23,tok.line);
	}*/
	type = t | 0x100;
	bytes = dstruct[t].bytes;
	do
	{
		is_array = 0;
		yinyong_flag = 0;
		num = 1;
		get_token();
		if (flag == 2)
		{
			if (tok.name[0] != '&' && tok.name[0] != '*')
				serror(57, tok.line);
			get_token();
			yinyong_flag = 1;
		}
		else if (flag == 1)
		{
			if (tok.name[0] == '&' || tok.name[0] == '*')
			{
				get_token();
				yinyong_flag = 1;
			}
		}
		if (tok.type != ID)
		{
			if (tok.name[0] == '{')
				serror(52, tok.line);
			serror(14, tok.line);
		}
		if (find_var((char *)tok.name) != -1)
			serror(16, tok.line);
		strcpy(var[cur_var].name, (char *)tok.name);
		var[cur_var].type = type;
		var[cur_var].bytes = bytes;
		if (yinyong_flag)
			var[cur_var].attrib[0] = 1;
		else
			var[cur_var].attrib[0] = 0;
		var[cur_var].type0 = 0; // debug:
		if (in_func && !is_static_struct)
		{
			edit_addr(&tvar_addr, 4);
			var[cur_var].addr = tvar_addr;
		}
		else
		{
			edit_addr(&var_addr, 4);
			var[cur_var].addr = var_addr;
		}
		t = 0;
		get_token();
		while (tok.name[0] == '[')
		{
			is_array = 1;
			if (t == 0)
			{
				get_token();
				if (tok.name[0] == ']' && (yinyong_flag))
				{
					tok.val = 2;
					put_token();
				}
				else
				{
					put_token();
					tok.val = coneval(&ff);
				}
			}
			else
				tok.val = coneval(&ff);
			if (tok.val < 1)
				serror(7, tok.line); // debug: 2 -> 1
			num *= tok.val;
			t++;
			if (t > 8)
				serror(34, tok.line);
			var[cur_var].param[t] = tok.val;
			if (num < 0)
				serror(7, tok.line); // debug: 1 -> 0
			get_token();
			if (tok.name[0] != ']')
				serror(7, tok.line);
			get_token();
		}
		var[cur_var].param[0] = t;
		if (in_func && !is_static_struct)
		{
			if (yinyong_flag)
				tvar_addr += 4; // 形参固定占4字节
			else
				tvar_addr += bytes * num;
			if (RamBits == 16 && tvar_addr + var_addr > VAR_END_ADDR)
				serror(15, tok.line);
		}
		else
		{
			var_addr += bytes * num;
			if (RamBits == 16 && var_addr > VAR_END_ADDR)
				serror(15, tok.line);
		}
		if (in_func)
		{ // 在函数中
			if (is_static_struct)
			{ // 是静态
				var[cur_var].func_id = -cur_funcid;
			}
			else
			{
				var[cur_var].func_id = cur_funcid;
			}
		}
		else
		{ // 在函数外(全局)
			var[cur_var].func_id = 0;
		}
		cur_var++;
		if (flag == 2)
			return type; // 单变量定义，用于形参
		if (tok.name[0] == '=' && is_array == 0 && flag == 1)
		{
			put_token();
			put_token();
			eval();
		}
	} while (tok.name[0] == ',');
	if (tok.name[0] != ';')
		serror(12, tok.line);
	return type;
}
