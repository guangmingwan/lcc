#include <stdio.h>
#include "code.h"

int main_addr;
int main_blank, cur_func, load_blank;
int var_addr, pvar_addr, tvar_addr;
int cur_var, cur_xvar, cur_xlabel, cur_struct, cur_funcid, cur_bblank;
int last_addr, last_goto;
int is_pfunc = 0;
int cur_fptr_array_idx = 0;  // 当前函数指针数组初始化索引
VAR var[16384];			// 全局变量及局部变量
VAR xvar[256 * 8];		// 局部标号
VAR xlabel[256 * 8];	// 尚未确定的标号
BACKBLANK bblank[1024]; // 尚未确定的函数地址
struct sstruct dstruct[50];
struct stype dtype[100];
int cur_dtype = 0;
struct senum_const enum_const[500];
int cur_enum_const = 0;

int declvar(int flag);

extern float i2f(int i);
extern int f2i(float f);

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
}

int find_struct(char *name)
{
	int i;
	for (i = 0; i < cur_struct; i++)
		if (strcmp(dstruct[i].name, name) == 0)
			return i;
	return -1;
}

int find_dtype(char *name)
{
	int i;
	for (i = 0; i < cur_dtype; i++)
		if (strcmp(dtype[i].name, name) == 0)
			return i;
	return -1;
}

int find_enum_const(char *name)
{
	int i;
	for (i = 0; i < cur_enum_const; i++)
		if (strcmp(enum_const[i].name, name) == 0)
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
	int global_idx = -1;
	/* 优先查找当前函数的局部变量和参数 */
	for (i = cur_var - 1; i >= 0; i--)
	{
		if (strcmp(var[i].name, name) == 0)
		{
			/* 全局变量，记录下来最后返回 */
			if (var[i].func_id == 0)
			{
				global_idx = i;
				continue;
			}
			/* 当前函数的参数 */
			if (var[i].func_id == -cur_funcid)
				return i;
			/* 当前函数的局部变量 */
			if (var[i].func_id == cur_funcid)
				return i | 0x4000;
		}
	}
	/* 没找到局部变量，返回全局变量（如果有的话） */
	return global_idx;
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
	var[cur_tvar].ret_addr = 0;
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
				if (cur_var > 0 && var[cur_var - 1].type >= 0x100)
				{
					t = var[cur_var - 1].type;
					if (have_declare)
					{
						if (var[cur_tvar].param[many] != t || var[cur_tvar].attrib[many] != 1)
							serror(20, tok.line);
					}
					else
					{
						var[cur_tvar].param[many] = t;
						var[cur_tvar].attrib[many] = 1;
					}
					goto NEXT_PARAM;
				}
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
			{ // 结构体作为形参（指针、引用或传值）
				int struct_type;
				if (have_declare)
				{
					struct_type = keystruct(2);
					// 检查参数类型是否匹配
					if ((var[cur_tvar].param[many] & ~0x200) != (struct_type & ~0x200))
						serror(20, tok.line);
					// 检查参数属性是否匹配
					int expected_attr = (struct_type & 0x200) ? 2 : 1;  // 指针=2, 引用=1
					if (var[cur_tvar].attrib[many] != expected_attr)
						serror(20, tok.line);
				}
				else
				{
					struct_type = keystruct(2);
					var[cur_tvar].param[many] = struct_type;
					// attrib: 1=引用, 2=指针
					var[cur_tvar].attrib[many] = (struct_type & 0x200) ? 2 : 1;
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
NEXT_PARAM:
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
	if (var[cur_tvar].type >= 0x100)
	{
		edit_addr(&tvar_addr, var[cur_tvar].bytes);
		var[cur_tvar].ret_addr = tvar_addr;
		tvar_addr += var[cur_tvar].bytes;
		if (debug_verbose) printf("[DEBUG] keyfunc: func=%s, type=0x%X, ret_addr=%d, bytes=%d\n",
			var[cur_tvar].name, var[cur_tvar].type, var[cur_tvar].ret_addr, var[cur_tvar].bytes);
	}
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
			swarning(41, tok.line); /* 函数必须有返回值 */
			//
			*(opcode + curr_op++) = CONCHAR;
			*(opcode + curr_op++) = 0;
		}
		*(opcode + curr_op++) = TK_SUBBP;
	}
}

extern int _ff;
extern int get_const_eval(int *val, int makecode);
extern int preset_length;
extern char preset_string[0x10000];
extern int source_encoding;
extern int utf8_to_gb(char *utf8, char *gb);
void decvar()
{
	int bytes = 0, num, t, t2, type = 0, group_blank, i, num0;
	int val;
	char ff;
	int tt;
	int tt0;
	int tt2 = 0;
	int tt3 = 0;
	int type0, bytes0;
	char *pcode, *rec_opcode;
	int op, rec_op;
	int dtype_idx = -1; // typedef 类型索引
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

	// 检查是否是 typedef 定义的类型
	if ((unsigned char)tok.name[0] == 0xFF && tok.type == TYPE)
	{
		dtype_idx = (unsigned char)tok.name[1];
		tt = dtype[dtype_idx].base_type;
		type = dtype[dtype_idx].type;
		bytes = dtype[dtype_idx].bytes;
		tt2 = 0;
		tt3 = 0;

		// 如果有指针级别
		if (dtype[dtype_idx].ptr_level > 0)
		{
			tt3 = type; // 保存基础类型
			type = VLONG;
			bytes = 4;
		}
	}
	else
	{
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
		/* 全局变量定义：不允许重复定义 */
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
		
		// 处理 typedef 定义的数组类型：预设数组维度
		if (dtype_idx >= 0 && dtype[dtype_idx].is_array)
		{
			int ad;
			for (ad = 0; ad < dtype[dtype_idx].array_dims && ad < 8; ad++)
			{
				var[cur_var].param[ad + 1] = dtype[dtype_idx].array_size[ad];
				num *= dtype[dtype_idx].array_size[ad];
			}
			t = dtype[dtype_idx].array_dims;
		}
		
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
		if ((tt2 || tt3) && t == 0 && !(tt0 & 0x200))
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
					/* 支持 char *str = "string" 指针初始化 */
					/* tt0 >= P_CHAR && tt0 <= P_LONG 表示指针类型 */
					int is_ptr_init = (tt0 >= P_CHAR && tt0 <= P_VOID) && (t == 0 || (t == 1 && var[cur_var].param[1] == 1));
					if (is_ptr_init)
					{
						/* 指针初始化为字符串地址: 存储字符串，然后设置指针指向它 */
						int str_addr = var_addr;
						/* UTF-8 到 GBK 编码转换 */
						if (source_encoding == 1) {
							char tempStr[256];
							memset(tempStr, 0, sizeof(tempStr));
							utf8_to_gb((char *)tok.name, tempStr);
							strcpy((char *)tok.name, tempStr);
							if (preset_length > 0) {
								memset(tempStr, 0, sizeof(tempStr));
								utf8_to_gb(preset_string, tempStr);
								strcpy(preset_string, tempStr);
								preset_length = strlen(preset_string) + 1;
							}
						}
						/* 计算字符串长度 */
						int str_len = 0;
						if (preset_length <= 0) {
							for (i = 1; tok.name[i]; i++) str_len++;
							str_len++; /* 包含结尾 \0 */
						} else {
							str_len = preset_length;
						}
						/* 存储字符串内容 */
						*(pcode + op++) = TK_PRESET;
						*(pcode + op++) = str_addr;
						*(pcode + op++) = str_addr >> 8;
						if (RamBits > 16)
							*(pcode + op++) = str_addr >> 16;
						group_blank = op;
						op += 2;
						if (preset_length <= 0) {
							for (i = 1;; i++) {
								*(pcode + op++) = tok.name[i];
								if (tok.name[i] == 0) break;
							}
						} else {
							for (i = 1; i <= preset_length; i++) {
								*(pcode + op++) = preset_string[i - 1];
							}
						}
						preset_length = -1;
						t2 = op - group_blank - 2;
						*(pcode + group_blank) = t2;
						*(pcode + group_blank + 1) = t2 >> 8;
						var_addr += t2;
						/* 设置指针变量的值为字符串地址 */
						{
							int ptr_size = (RamBits > 16) ? 4 : 2;
							*(pcode + op++) = TK_PRESET;
							*(pcode + op++) = var[cur_var].addr;
							*(pcode + op++) = var[cur_var].addr >> 8;
							if (RamBits > 16)
								*(pcode + op++) = var[cur_var].addr >> 16;
							*(pcode + op++) = ptr_size;
							*(pcode + op++) = ptr_size >> 8;
							*(pcode + op++) = str_addr;
							*(pcode + op++) = str_addr >> 8;
							if (RamBits > 16) {
								*(pcode + op++) = str_addr >> 16;
								*(pcode + op++) = str_addr >> 24;
							}
						}
						get_token();
						goto init_done;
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
					// UTF-8 到 GBK 编码转换
					if (source_encoding == 1) {
						char tempStr[256];
						memset(tempStr, 0, sizeof(tempStr));
						utf8_to_gb((char *)tok.name, tempStr);
						strcpy((char *)tok.name, tempStr);
						// 同时转换 preset_string
						if (preset_length > 0) {
							memset(tempStr, 0, sizeof(tempStr));
							utf8_to_gb(preset_string, tempStr);
							strcpy(preset_string, tempStr);
							preset_length = strlen(preset_string) + 1;
						}
					}
					if (num == 1 && num0 == 0)
					{
						if (preset_length <= 0)
						{
							for (i = 1;; i++)
							{
								*(pcode + op++) = tok.name[i];
								if (tok.name[i] == 0)
									break;
							}
						}
						else
						{
							for (i = 1; i <= preset_length; i++)
							{
								*(pcode + op++) = preset_string[i - 1];
							}
						}
						preset_length = -1;
						t2 = op - group_blank - 2;
						*(pcode + group_blank) = t2;
						*(pcode + group_blank + 1) = t2 >> 8;
						var_addr += t2 - 1;
						var[cur_var].param[1] = t2;
					}
					else
					{
						if (preset_length <= 0)
						{
							for (i = 1; i <= num; i++)
							{
								*(pcode + op++) = tok.name[i];
								if (tok.name[i] == 0)
									break;
							}
							if (i == num + 1 && tok.name[num])
								serror(43, tok.line);
						}
						else
						{
							for (i = 1; i <= num; i++)
							{
								*(pcode + op++) = preset_string[i - 1];
							}
							if (preset_length > num + 1)
								serror(43, tok.line);
						}
						preset_length = -1;
						t2 = op - group_blank - 2;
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
				*(pcode + op++) = TK_PRESET;
				*(pcode + op++) = var_addr - bytes * num;
				*(pcode + op++) = (var_addr - bytes * num) >> 8;
				if (RamBits > 16)
					*(pcode + op++) = (var_addr - bytes * num) >> 16;
				group_blank = op;
				op += 2;
				// 初始化函数指针数组追踪
				cur_fptr_array_idx = 0;
				var[cur_var].fptr_count = 0;
				// 扁平化处理嵌套的花括号
				int brace_depth = 1;  // 外层 { 已经读取
				int elem_count = 0;   // 统计元素个数，用于推导数组长度
				int is_ptr_array = (tt0 >= P_CHAR && tt0 <= P_VOID);  // 是否是指针数组
				/* 对于指针数组初始化，使用两遍处理 */
				#define MAX_PTR_ARRAY_ELEMS 64
				static char ptr_array_strings[MAX_PTR_ARRAY_ELEMS][256];  // 存储字符串内容
				static int ptr_array_str_len[MAX_PTR_ARRAY_ELEMS];  // 每个字符串的长度
				int ptr_array_elem_count = 0;
				int ptr_array_total_str_len = 0;
				for (;;)
				{
					get_token();
					// 处理嵌套的 {}
					if (tok.name[0] == '{')
					{
						brace_depth++;
						continue;  // 跳过内层 {
					}
					if (tok.name[0] == '}')
					{
						brace_depth--;
						if (brace_depth == 0)
							break;  // 外层 } 退出循环
						else
							continue;  // 跳过内层 }
					}
					// 跳过逗号（包括外层逗号）
					if (tok.name[0] == ',')
						continue;
					elem_count++;  // 统计元素个数
					if (tok.type != ICON)
					{
						if (tok.name[0] == '-')
							goto xxx2;
						if (tok.name[0] != '"')
							goto xxx2; // serror(7,tok.line);
						/* 支持 char *strs[] = {"hello", "world"} 指针数组初始化 */
						if (is_ptr_array && bytes == 4)
						{
							/* 第一遍：收集字符串信息 */
							if (ptr_array_elem_count < MAX_PTR_ARRAY_ELEMS)
							{
								/* UTF-8 到 GBK 编码转换 */
								if (source_encoding == 1) {
									char tempStr[256];
									memset(tempStr, 0, sizeof(tempStr));
									utf8_to_gb((char *)tok.name, tempStr);
									strcpy((char *)tok.name, tempStr);
									if (preset_length > 0) {
										memset(tempStr, 0, sizeof(tempStr));
										utf8_to_gb(preset_string, tempStr);
										strcpy(preset_string, tempStr);
										preset_length = strlen(preset_string) + 1;
									}
								}
								/* 复制字符串内容 */
								int str_idx = 0;
								if (preset_length <= 0) {
									for (i = 1; tok.name[i]; i++) {
										if (str_idx < 255)
											ptr_array_strings[ptr_array_elem_count][str_idx++] = tok.name[i];
									}
									ptr_array_strings[ptr_array_elem_count][str_idx] = 0;
								} else {
									for (i = 0; i < preset_length && i < 256; i++) {
										ptr_array_strings[ptr_array_elem_count][i] = preset_string[i];
									}
									str_idx = preset_length;
								}
								ptr_array_str_len[ptr_array_elem_count] = str_idx + 1;  // 包含 \0
								ptr_array_total_str_len += str_idx + 1;
								preset_length = -1;
								ptr_array_elem_count++;
							}
							continue;
						}
						if (bytes != 1)
							serror(7, tok.line);
						t2 = var[cur_var].param[t];
						// UTF-8 到 GBK 编码转换
						if (source_encoding == 1) {
							char tempStr[256];
							memset(tempStr, 0, sizeof(tempStr));
							utf8_to_gb((char *)tok.name, tempStr);
							strcpy((char *)tok.name, tempStr);
							// 同时转换 preset_string
							if (preset_length > 0) {
								memset(tempStr, 0, sizeof(tempStr));
								utf8_to_gb(preset_string, tempStr);
								strcpy(preset_string, tempStr);
								preset_length = strlen(preset_string) + 1;
							}
						}
						if (preset_length <= 0)
						{
							for (i = 1; i <= t2; i++)
							{
								*(pcode + op++) = tok.name[i];
								if (tok.name[i] == 0)
									break;
							}
							if (i == t2 + 1 && tok.name[t2])
								serror(43, tok.line);
						}
						else
						{
							for (i = 1; i <= t2; i++)
							{
								*(pcode + op++) = preset_string[i - 1];
							}
							if (preset_length > t2 + 1)
								serror(43, tok.line);
						}
						preset_length = -1;
						for (; i < t2; i++)
							*(pcode + op++) = 0;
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
						// 函数指针数组追踪：如果是函数指针数组且元素是函数地址
						if(debug_verbose) fprintf(stderr, "[DEBUG] decvar: var=%s type0=%d fptr_count=%d val=0x%x\n", 
							var[cur_var].name, var[cur_var].type0, var[cur_var].fptr_count, val);
						if (var[cur_var].type0 == P_VOID && var[cur_var].fptr_count < 64)
						{
							var[cur_var].fptr_funcs[var[cur_var].fptr_count] = val;
							var[cur_var].fptr_count++;
							if(debug_verbose) fprintf(stderr, "[DEBUG] 追踪函数指针: fptr_count=%d\n", var[cur_var].fptr_count);
						}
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
					// 处理嵌套的 {}
					if (tok.name[0] == '{')
					{
						brace_depth++;
						continue;  // 跳过内层 {
					}
					if (tok.name[0] == '}')
					{
						brace_depth--;
						if (brace_depth == 0)
							break;  // 外层 } 退出循环
						else
							continue;  // 跳过内层 }
					}
					if (tok.name[0] != ',')
						serror(7, tok.line);
				} // end for
				/* 第二遍：对于指针数组，填充指针值和字符串内容 */
				if (is_ptr_array && ptr_array_elem_count > 0)
				{
					int ptr_size = (RamBits > 16) ? 4 : 2;
					/* 字符串存储起始地址 = 数组起始地址 + 指针数组大小(元素数*ptr_size) */
					int str_area_start = var[cur_var].addr + ptr_array_elem_count * ptr_size;
					int str_offset = 0;
					/* 先存储所有指针值 */
					for (i = 0; i < ptr_array_elem_count; i++)
					{
						int str_addr = str_area_start + str_offset;
						*(pcode + op++) = str_addr;
						*(pcode + op++) = str_addr >> 8;
						if (RamBits > 16) {
							*(pcode + op++) = str_addr >> 16;
							*(pcode + op++) = str_addr >> 24;
						}
						str_offset += ptr_array_str_len[i];
					}
					/* 再存储所有字符串内容 */
					for (i = 0; i < ptr_array_elem_count; i++)
					{
						for (int j = 0; ptr_array_strings[i][j]; j++)
						{
							*(pcode + op++) = ptr_array_strings[i][j];
						}
						*(pcode + op++) = 0;  /* 字符串结尾 \0 */
					}
				}
				t2 = op - 2 - group_blank;
				*(pcode + group_blank) = t2;
				*(pcode + group_blank + 1) = t2 >> 8;
				/* 使用 elem_count 推导数组长度 */
				if (var[cur_var].param[1] == 1 || var[cur_var].param[t] == 1)
				{
					/* 对于指针数组，使用元素个数 */
					if (is_ptr_array && elem_count > 0)
					{
						var[cur_var].param[t] = elem_count;
						var_addr += (elem_count - 1) * bytes;
						if (RamBits == 16 && var_addr > VAR_END_ADDR)
							serror(15, tok.line);
					}
					else if (t2 > bytes * num)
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
init_done:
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
				const char *p = (const char *)watch[i].name;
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
							strcpy((char *)watch[i].format, "%d");
							break;
						case 2:
							strcpy((char *)watch[i].format, "%d");
							break;
						case 4:
							strcpy((char *)watch[i].format, "%x");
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
	int bytes = 0, num, t, type = 0, yinyong_flag;
	char ff;
	int tt;
	int tt0;
	int tt2 = 0;
	int tt3;
	int type0, bytes0;
	int is_array;
	int dtype_idx = -1; // typedef 类型索引

	if (flag == 0 && tok.name[0] == STATIC)
	{
		get_token();
		if (tok.type != TYPE)
			serror(7, tok.line);
		decvar();
		return 0;
	}

	// 检查是否是 typedef 定义的类型
	if ((unsigned char)tok.name[0] == 0xFF && tok.type == TYPE)
	{
		dtype_idx = (unsigned char)tok.name[1];
		tt = dtype[dtype_idx].base_type;
		type = dtype[dtype_idx].type;
		bytes = dtype[dtype_idx].bytes;
		tt2 = 0;
		tt3 = 0;

		// 转换为局部变量类型
		if (type == VCHAR) type = LVCHAR;
		else if (type == VINT) type = LVINT;
		else if (type == VLONG) type = LVLONG;
		else if (type == VFLOAT) type = LVFLOAT;
		else if (type & 0x100) {
			// struct 类型，保持不变
		}

		// 如果有指针级别
		if (dtype[dtype_idx].ptr_level > 0)
		{
			tt3 = type; // 保存基础类型
			type = LVLONG;
			bytes = 4;
		}
	}
	else
	{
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
	}
	type0 = type;
	bytes0 = bytes;
	do
	{
		is_array = 0;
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
			else if ((dtype_idx >= 0 && dtype[dtype_idx].type >= 0x100) || type0 >= 0x100)
			{
				int struct_type = (dtype_idx >= 0 && dtype[dtype_idx].type >= 0x100) ? dtype[dtype_idx].type : type0;
				tt0 = (struct_type & 0xff) | 0x200;
				tt3 = LVLONG;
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
		{
			t = find_var((char *)tok.name);
			if (t >= 0x4000 || (var[t].func_id != 0 && var[t].func_id != -cur_funcid))
				serror(16, tok.line); /* 局部变量重复定义 */
			else if (var[t].func_id == 0)
			{
				/* 区分函数参数遮蔽和局部变量遮蔽 */
				if (flag & 0x80)
					swarning(82, tok.line); /* 函数参数遮蔽全局变量 */
				else
					swarning(83, tok.line); /* 局部变量遮蔽全局变量 */
			}
		}
		strcpy(var[cur_var].name, (char *)tok.name);

		if ((flag & 0x80) && type >= 0x100)
			bytes = 4;
		//
		var[cur_var].type = type;
		var[cur_var].bytes = bytes;
		edit_addr(&tvar_addr, bytes);
		var[cur_var].addr = tvar_addr;
		var[cur_var].attrib[0] = yinyong_flag;
		var[cur_var].type0 = tt0;
		if ((flag & 0x80) && type >= 0x100)
		{
			var[cur_var].attrib[0] = 1;
			var[cur_var].type0 = (type & 0xff) | 0x100;
		}
		t = 0;
		get_token();
		
		// 处理 typedef 定义的数组类型：预设数组维度
		if (dtype_idx >= 0 && dtype[dtype_idx].is_array)
		{
			int ad;
			is_array = 1;
			for (ad = 0; ad < dtype[dtype_idx].array_dims && ad < 8; ad++)
			{
				var[cur_var].param[ad + 1] = dtype[dtype_idx].array_size[ad];
				num *= dtype[dtype_idx].array_size[ad];
			}
			t = dtype[dtype_idx].array_dims;
			// 数组作为函数参数时，自动设置为引用传递
			if ((flag & 0x80) && (!yinyong_flag))
			{
				yinyong_flag = 1;
				var[cur_var].attrib[0] = yinyong_flag;
			}
		}
		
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
		if ((tt2 || tt3) && t == 0 && !(tt0 & 0x200))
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
	} while (tok.name[0] == ',');
	return type | (yinyong_flag ? 0x100 : 0);
}

void declare()
{
	int type = 0, t;
	int is_star = 0;
	int tt, tt0, tt2 = 0, tt3, type0;
	int dtype_idx = -1; // typedef 类型索引

	// 检查是否是 typedef 定义的类型
	if ((unsigned char)tok.name[0] == 0xFF && tok.type == TYPE)
	{
		dtype_idx = (unsigned char)tok.name[1];
		tt = dtype[dtype_idx].base_type;
		type = dtype[dtype_idx].type;
		tt2 = 0;
		tt3 = 0;

		// 如果有指针级别
		if (dtype[dtype_idx].ptr_level > 0)
		{
			tt3 = type;
			type = VLONG;
		}
	}
	else
	{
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
		else if ((dtype_idx >= 0 && dtype[dtype_idx].type >= 0x100) || type0 >= 0x100)
		{
			int struct_type = (dtype_idx >= 0 && dtype[dtype_idx].type >= 0x100) ? dtype[dtype_idx].type : type0;
			tt0 = (struct_type & 0xff) | 0x200;
			tt3 = VLONG;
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
		swarning(48, tok.line); /*重定义内部函数*/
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
		if (type >= 0x100)
		{
			var[cur_var].bytes = dstruct[type & 0xff].bytes;
		}
		else if (type == VCHAR)
		{
			var[cur_var].bytes = 1;
		}
		else if (type == VINT)
		{
			var[cur_var].bytes = 2;
		}
		else
		{
			var[cur_var].bytes = 4;
		}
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
	int s_offset, bytes = 0, cur_member, type = 0, num, t;
	char ff;
	int tt;
	int dtype_idx;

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
		dtype_idx = -1;  // 每次循环重置
		if (tok.type == TYPE || tok.name[0] == STRUCT)
		{
			// 检查是否是 typedef 定义的类型
			if ((unsigned char)tok.name[0] == 0xFF && tok.type == TYPE)
			{
				dtype_idx = (unsigned char)tok.name[1];
				tt = dtype[dtype_idx].base_type;
				type = dtype[dtype_idx].type;
				bytes = dtype[dtype_idx].bytes;

				// 如果有指针级别
				if (dtype[dtype_idx].ptr_level > 0)
				{
					tt2 = type;
					type = VLONG;
					bytes = 4;
				}
			}
			else
			{
				dtype_idx = -1;  // 不是 typedef 类型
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
				
				// 处理 typedef 定义的数组类型：预设数组维度
				if (dtype_idx >= 0 && dtype[dtype_idx].is_array)
				{
					int ad;
					for (ad = 0; ad < dtype[dtype_idx].array_dims && ad < 8; ad++)
					{
						dstruct[cur_struct].member[cur_member].param[ad + 1] = dtype[dtype_idx].array_size[ad];
						num *= dtype[dtype_idx].array_size[ad];
					}
					t = dtype[dtype_idx].array_dims;
				}
				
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
				(void)tt2;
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
	int struct_ptr_flag = 0;  // 结构体指针标记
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
		struct_ptr_flag = 0;  // 重置结构体指针标记
		num = 1;
		get_token();
		if (flag == 2)
		{
			// 形参定义：支持 * (指针)、& (引用)、无符号 (传值)
			if (tok.name[0] == '*')
			{
				get_token();
				struct_ptr_flag = 1;  // 标记为结构体指针
			}
			else if (tok.name[0] == '&')
			{
				get_token();
				yinyong_flag = 1;  // 标记为引用
			}
			// 不带任何符号时，表示传值
		}
		else if (flag == 1)
		{
			if (tok.name[0] == '*' || tok.name[0] == '&')
			{
				if (tok.name[0] == '*')
					struct_ptr_flag = 1;
				else
					yinyong_flag = 1;
				get_token();
			}
		}
		if (tok.type != ID)
		{
			if (tok.name[0] == '{')
				serror(52, tok.line);
			serror(14, tok.line);
		}
		/* 检测变量遮蔽：全局变量遮蔽用警告，局部变量重复定义用错误 */
		t = find_var((char *)tok.name);
		if (t != -1)
		{
			if (t >= 0x4000 || (var[t].func_id != 0 && var[t].func_id != -cur_funcid))
				serror(16, tok.line); /* 局部变量重复定义 */
			else if (var[t].func_id == 0)
				swarning(82, tok.line); /* 遮蔽全局变量，仅警告 */
		}
		strcpy(var[cur_var].name, (char *)tok.name);
		// 结构体指针：type=VLONG，type0存储结构体索引|0x200
		// 结构体参数（传值/引用）：type=结构体类型|0x100，但按地址传递
		if (struct_ptr_flag)
			var[cur_var].type = VLONG;
		else
			var[cur_var].type = type;
		// 结构体参数总是占4字节（存储地址）
		var[cur_var].bytes = 4;
		// 结构体参数总是按地址传递（attrib[0]=1），类似数组的行为
		var[cur_var].attrib[0] = 1;
		// 使用 type0 标记结构体指针类型: 结构体索引 | 0x200
		// 指针用 0x200 标记，普通结构体参数用 0x100 标记
		if (struct_ptr_flag)
			var[cur_var].type0 = (type & 0xff) | 0x200;
		else
			var[cur_var].type0 = (type & 0xff) | 0x100;  // 标记为结构体参数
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
			// 结构体形参总是占4字节（存储地址），类似数组
			tvar_addr += 4;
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
		{
			// 返回类型，带结构体指针标记
			if (struct_ptr_flag)
				return type | 0x200;  // 结构体指针
			else
				return type;
		}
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
	
	// 处理 enum 定义
	void keyenum()
	{
		int enum_value = 0;
		char enum_name[32] = {0};
	
		get_token();
	
		// 检查是否有 enum 名称
		if (tok.type == ID)
		{
			strcpy(enum_name, (char *)tok.name);
			get_token();
		}
	
		// 必须有 { 开始枚举列表
		if (tok.name[0] != '{')
		{
			serror(7, tok.line);
		}
	
		get_token();
	
		// 解析枚举成员
		while (tok.name[0] != '}')
		{
			if (tok.type != ID)
				serror(7, tok.line);
	
			// 检查是否重复定义
			if (find_enum_const((char *)tok.name) != -1)
				serror(16, tok.line);
	
			// 存储枚举常量名称
			strcpy(enum_const[cur_enum_const].name, (char *)tok.name);
	
			get_token();
	
			// 检查是否有显式赋值
			if (tok.name[0] == '=')
			{
				char ff;
				extern int in_pre;
				int saved_in_pre = in_pre;
				in_pre = 1;  // 使用 get_tokenx 而不是 get_token
				// coneval 会读取表达式
				enum_value = coneval(&ff);
				in_pre = saved_in_pre;
				if (ff)
					serror(62, tok.line);
				// coneval 后需要重新读取当前 token
				get_token();
			}
	
			// 存储枚举值
			enum_const[cur_enum_const].value = enum_value;
			cur_enum_const++;
	
			// 递增下一个枚举值
			enum_value++;
	
			// 检查逗号或结束
			if (tok.name[0] == ',')
			{
				get_token();
			}
			else if (tok.name[0] != '}')
			{
				serror(7, tok.line);
			}
		}
	
		get_token();
	
		// 检查分号
		if (tok.name[0] != ';')
			serror(12, tok.line);
	}
	
	// 处理 typedef 定义
	void keytypedef()
	{
		int base_type = 0;
		int ptr_level = 0;
		int struct_idx = -1;
		int type = 0;
		int bytes = 0;
		int tt = 0;
		int parsed_enum_def = 0;  // 标记是否解析了 enum 定义
	
		get_token();
	
		// 解析基础类型
		if (tok.type == TYPE)
		{
			// 检查是否是 typedef 定义的类型（特殊标记 0xFF）
			if ((unsigned char)tok.name[0] == 0xFF)
			{
				int idx = (unsigned char)tok.name[1];
				base_type = dtype[idx].base_type;
				ptr_level = dtype[idx].ptr_level;
				struct_idx = dtype[idx].struct_idx;
				type = dtype[idx].type;
				bytes = dtype[idx].bytes;
			}
			else
			{
				tt = tok.name[0];
				switch (tt)
				{
				case XCHAR:
					base_type = XCHAR;
					type = VCHAR;
					bytes = 1;
					break;
				case XINT:
					base_type = XINT;
					type = VINT;
					bytes = 2;
					break;
				case XLONG:
					base_type = XLONG;
					type = VLONG;
					bytes = 4;
					break;
				case XFLOAT:
					base_type = XFLOAT;
					type = VFLOAT;
					bytes = 4;
					break;
				case XVOID:
					base_type = XVOID;
					type = VLONG; // void* 作为 long
					bytes = 4;
					break;
				case P_CHAR:
					base_type = XCHAR;
					ptr_level = 1;
					type = VLONG;
					bytes = 4;
					break;
				case P_INT:
					base_type = XINT;
					ptr_level = 1;
					type = VLONG;
					bytes = 4;
					break;
				case P_LONG:
					base_type = XLONG;
					ptr_level = 1;
					type = VLONG;
					bytes = 4;
					break;
				}
			}
		}
		else if (tok.name[0] == STRUCT)
		{
			get_token();
			if (tok.type != ID)
			{
				// 匿名 struct 定义: typedef struct { ... } Name;
				// 需要解析 struct 定义
				if (tok.name[0] == '{')
				{
					int s_offset = 0;
					int cur_member = 0;
					
					parsed_enum_def = 1;  // 标记解析了定义，后面不需要再 get_token
					
					// 创建匿名 struct
					sprintf(dstruct[cur_struct].name, "__anon_struct_%d", cur_struct);
					dstruct[cur_struct].members = 0;
					
					get_token();
					
					do
					{
						int member_type = 0, member_bytes = 0, member_tt = 0;
						int tt2 = 0;
						int is_dtype = -1;  // 标记是否是 typedef 类型，-1 表示不是
						
						if (tok.type == TYPE || tok.name[0] == STRUCT)
						{
							// 首先检查是否是 typedef 类型（特殊标记 0xFF）
							if ((unsigned char)tok.name[0] == 0xFF && tok.type == TYPE)
							{
								int idx = (unsigned char)tok.name[1];
								member_type = dtype[idx].type;
								member_bytes = dtype[idx].bytes;
								member_tt = dtype[idx].base_type;
								is_dtype = idx;  // 存储 typedef 索引
								if (dtype[idx].ptr_level > 0)
								{
									tt2 = member_type;
									member_type = VLONG;
									member_bytes = 4;
								}
							}
							else
							{
								switch (member_tt = tok.name[0])
								{
								case XCHAR:
									member_type = VCHAR;
									member_bytes = 1;
									break;
								case XINT:
									member_type = VINT;
									member_bytes = 2;
									break;
								case XLONG:
									member_type = VLONG;
									member_bytes = 4;
									break;
								case XFLOAT:
									member_type = VFLOAT;
									member_bytes = 4;
									break;
								case P_CHAR:
									tt2 = VCHAR;
									member_type = VLONG;
									member_bytes = 4;
									break;
								case P_INT:
									tt2 = VINT;
									member_type = VLONG;
									member_bytes = 4;
									break;
								case P_LONG:
									tt2 = VLONG;
									member_type = VLONG;
									member_bytes = 4;
									break;
								case STRUCT:
									get_token();
									{
										int t = find_struct((char *)tok.name);
										if (t == -1)
											serror(53, tok.line);
										member_type = t | 0x100;
										member_bytes = dstruct[t].bytes;
									}
									break;
								default:
									serror(7, tok.line);
								}
							}
							
							do
							{
								int num = 1;
								char ff;
								
								get_token();
								if (tok.type != ID)
									serror(7, tok.line);
									
								if (cur_member >= 32)
									serror(58, tok.line);
									
								strcpy(dstruct[cur_struct].member[cur_member].name, (char *)tok.name);
								dstruct[cur_struct].member[cur_member].type = member_type;
								dstruct[cur_struct].member[cur_member].bytes = member_bytes;
								
								edit_addr(&s_offset, member_bytes);
								dstruct[cur_struct].member[cur_member].addr = s_offset;
								
								{
									int t = 0;
									get_token();
									
									// 处理 typedef 定义的数组类型：预设数组维度
									if (is_dtype >= 0 && dtype[is_dtype].is_array)
									{
										int ad;
										for (ad = 0; ad < dtype[is_dtype].array_dims && ad < 8; ad++)
										{
											dstruct[cur_struct].member[cur_member].param[ad + 1] = dtype[is_dtype].array_size[ad];
											num *= dtype[is_dtype].array_size[ad];
										}
										t = dtype[is_dtype].array_dims;
									}
									
									while (tok.name[0] == '[')
									{
										tok.val = coneval(&ff);
										if (tok.val < 0)
											serror(7, tok.line);
										num *= tok.val;
										t++;
										if (t > 8)
											serror(34, tok.line);
										dstruct[cur_struct].member[cur_member].param[t] = tok.val;
										get_token();
										if (tok.name[0] != ']')
											serror(7, tok.line);
										get_token();
									}
									dstruct[cur_struct].member[cur_member].param[0] = t;
								}
								
								s_offset += member_bytes * num;
								dstruct[cur_struct].members = ++cur_member;
								(void)tt2;
							} while (tok.name[0] == ',');
							
							if (tok.name[0] != ';')
								serror(7, tok.line);
							get_token();
						}
						else
							serror(7, tok.line);
					} while (tok.name[0] != '}');
					
					edit_addr(&s_offset, 4);
					dstruct[cur_struct].bytes = s_offset;
					
					struct_idx = cur_struct;
					base_type = STRUCT;
					type = struct_idx | 0x100;
					bytes = s_offset;
					cur_struct++;
					
					get_token();  // 读取 } 后面的 token（应该是别名）
				}
				else
					serror(7, tok.line);
			}
			else
			{
				// 查找或定义 struct
				struct_idx = find_struct((char *)tok.name);
				if (struct_idx == -1)
				{
					// 如果 struct 未定义，报错
					serror(53, tok.line);
				}
	
				base_type = STRUCT;
				type = struct_idx | 0x100;
				bytes = dstruct[struct_idx].bytes;
			}
		}
		else if (tok.name[0] == ENUM)
		{
			// typedef enum { ... } Name; 或 typedef enum Name alias;
			get_token();
	
			// 检查是否有 enum 名称或定义
			if (tok.type == ID)
			{
				get_token();
			}
	
			// 如果有 {，解析 enum 定义
			if (tok.name[0] == '{')
			{
				int enum_value = 0;
				extern int in_pre;
				int saved_in_pre = in_pre;
				
				parsed_enum_def = 1;  // 标记解析了 enum 定义
				get_token();
	
				while (tok.name[0] != '}')
				{
					if (tok.type != ID)
						serror(7, tok.line);
	
					if (find_enum_const((char *)tok.name) != -1)
						serror(16, tok.line);
	
					strcpy(enum_const[cur_enum_const].name, (char *)tok.name);
	
					get_token();
	
					if (tok.name[0] == '=')
					{
						char ff;
						in_pre = 1;
						enum_value = coneval(&ff);
						in_pre = saved_in_pre;
						if (ff)
							serror(62, tok.line);
						get_token();
					}
	
					enum_const[cur_enum_const].value = enum_value;
					cur_enum_const++;
					enum_value++;
	
					if (tok.name[0] == ',')
						get_token();
					else if (tok.name[0] != '}')
						serror(7, tok.line);
				}
				get_token();  // 读取 } 后面的 token（应该是别名）
			}
	
			// enum 类型本质上等同于 int
			base_type = XINT;
			type = VINT;
			bytes = 2;
			
			// 如果解析了 enum 定义，当前 tok 已经指向别名，不需要再 get_token
			// 否则需要继续处理
			if (!parsed_enum_def)
			{
				// typedef enum Name alias; 的情况
				// 当前 tok 指向 enum 名称，需要继续
			}
		}
		else
		{
			serror(7, tok.line);
		}
	
		// 处理指针级别
		// 对于 enum 定义（有 {}），当前 tok 已经指向别名
		// 对于其他类型，需要先 get_token
		if (!parsed_enum_def)
		{
			get_token();
		}
		while (tok.name[0] == '*')
		{
			ptr_level++;
			get_token();
		}
	
		// 更新类型信息
		if (ptr_level > 0)
		{
			type = VLONG; // 指针类型作为 long 处理
			bytes = 4;
		}
	
		// 现在应该是别名
		if (tok.type != ID)
			serror(7, tok.line);
	
		// 检查是否重复定义
		if (find_dtype((char *)tok.name) != -1)
			serror(16, tok.line);
	
		// 存储 typedef 别名
		strcpy(dtype[cur_dtype].name, (char *)tok.name);
		dtype[cur_dtype].base_type = base_type;
		dtype[cur_dtype].ptr_level = ptr_level;
		dtype[cur_dtype].struct_idx = struct_idx;
		dtype[cur_dtype].type = type;
		dtype[cur_dtype].bytes = bytes;
		dtype[cur_dtype].is_array = 0;
		dtype[cur_dtype].array_dims = 0;
		
		// 检查是否有数组维度: typedef Type Name[size1][size2]...;
		get_token();
		while (tok.name[0] == '[')
		{
			char ff;
			int array_len = 0;
			
			get_token();
			if (tok.name[0] == ']')
			{
				// 空数组维度，报错
				serror(7, tok.line);
			}
			else
			{
				// 解析数组大小
				put_token();
				array_len = coneval(&ff);
				if (ff)
					serror(62, tok.line);
				if (array_len <= 0)
					serror(7, tok.line);
			}
			
			get_token();
			if (tok.name[0] != ']')
				serror(7, tok.line);
			
			// 存储数组维度
			if (dtype[cur_dtype].array_dims < 8)
			{
				dtype[cur_dtype].array_size[dtype[cur_dtype].array_dims] = array_len;
				dtype[cur_dtype].array_dims++;
			}
			
			get_token();
		}
		
		// 如果有数组维度，标记为数组类型
		if (dtype[cur_dtype].array_dims > 0)
		{
			dtype[cur_dtype].is_array = 1;
		}
		
		cur_dtype++;
	
		// 检查分号
		if (tok.name[0] != ';')
			serror(12, tok.line);
	}
	
	
