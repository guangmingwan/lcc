#include <stdio.h>
#include "code.h"

#define USE_YH  1

extern int utf8_to_gb(char* utf8, char* gb);
extern int source_encoding;

SYMBOL TEMP[256];
int total_sym;
struct sdvar dispvar;
int local_bp;
int is_lava1 = 1;
int qsub_qadd_op = 0;
int is_eval_alone = 0;
int _ff = 0;
int in_fptr_call = 0;  // 防止函数指针调用递归的标志
int is_addr_of_local = 0;  // 标记是否在表达式中取了局部变量的地址
static int force_ptr_member_access = 0;

void expr();
void parse_identifier_expr(int flag);
void exp_make_code();
int check_local_fptr_call(int var_idx, int flag);
int handle_var_fptr_call(int var_idx);
void emit_symbol(int id,int sym);
static void convert_last_struct_arg_to_address(void);

extern float i2f(int i);
extern int f2i(float f);

int get_bytes(int val)
{
	if (val>=0 && val<256) return 1;
	if (val>=-32768 && val<32768) return 2;
	return 4;
}

int sysfnum[]={1,0,-1,2,1,1,1,1,6,0,4,5,5,1,0,1,0,1,2,0,3,2,5,6,5,6,
	0,1,1,1,1,1,1,1,1,1,1,1,2,2,2,2,1,1,3,3,2,1,4,4,3,1,1,1,1,2,-1,
	1,1,0,1,3,2,3,1,1,1,1,1,1,1,6,1,1,3,1,1,1,2,1,3,3,1,-1,-1,3,1,-1,
0};

int osfnum[]={
	0,1,0,0,0,0,1,0,1,2,
	2,2,3,0,0,2,2,0,0,0,
	3,3,1,0,0,0,0,0,0,5,
	2,0,2,2,0,0,0,1,1,1,
	5,2,1,1,2,2,1,0,1,2,
	2,1,1,2,
0};

int mathfnum[]={0,0,0,0,0,0,0,1,1,1,1,1,1,1,1,1,0,0,0,1,
0};

int get_system_func(char *name)
{
	static char osf[][32]={
		"GetPID", //0
		"SetBrightness",
		"GetBrightness",
		"ComOpen",
		"ComClose",
		"ComWaitReady",
		"ComSetTimer",
		"ComGetc",
		"ComPutc",
		"ComRead",
		"ComWrite", //10
		"ComXor",
		"RamRead",
		"DiskReclaim",
		"DiskCheck",
		"FlmDecode",
		"SndPlay",
		"SndOpen",
		"SndClose",
		"SndIfEnd",
		"PY2GB", //20
		"SndPlayFile",
		"SndSetVolume",
		"SndGetVolume",
		"SndStop",
		"SndPause",
		"SndResume",
		"SndGetPlay",
		"Idle",
		"FindFileEx",
		"GetFileNumEx", //30
		"GetTickCount",
		"PeekMessage",
		"GetFileAttributes",
		"GetNanoSeconds",
		"GetBatteryPower",
		"GetDeviceCaps",
		"UseTouch",
		"GetAccel",
		"SetVibration",
		"MixWav", //40
		"MixMusic",
		"MixIsPlaying",
		"MixHalt",
		"WiFiScan",
		"WiFiConnect",
		"WiFiDisconnect",
		"WiFiStatus",
		"WiFiLocalIP",
		"FtpSrvBegin",
		"WiFiAP", //50
		"WiFiAPIP",
		"WiFiAPDisconnect",
		"PlayTone",
	"0"};

	int i;
	for (i=0;;i++) {
		if (osf[i][0]=='0') break;
		if (strcmp(osf[i],name)==0) return i;
	}
	return -1;
}

int get_math_func(char *name)
{
	static char mathf[][32]={"GetVersion"," "," "," "," "," "," ",
		"sin","cos","tan","asin","acos","atan","sqrt","exp","log",
		" "," "," ","abs",
	"0"};

	int i;
	for (i=0;;i++) {
		if (mathf[i][0]=='0') break;
		if (strcmp(mathf[i],name)==0) return i;
	}
	return -1;
}

void sys_val_call(int fnum)
{
	int i,num;
	get_token();
	if (tok.name[0]!='(') serror(7,tok.line);
	num=sysfnum[fnum-TK_PUTCHAR];
	for (i=0;i<num;i++) {
		expr();
		if (RamBits>16) {
			TEMP[total_sym].type=TK_PASS;
			TEMP[total_sym].val=i*4+8;
			total_sym++;
		}
		if (i<num-1) {
			get_token();
			if (tok.name[0]!=',') serror(29,tok.line);
		}
	}
	get_token();
	if (tok.name[0]!=')') serror(22,tok.line);
}

void val_system_func(int fnum)
{
	int i,num;
	get_token();
	if (tok.name[0]!='(') serror(7,tok.line);
	num=osfnum[fnum];
	for (i=0;i<num;i++) {
		expr();
		if (RamBits>16) {
			TEMP[total_sym].type=TK_PASS;
			TEMP[total_sym].val=i*4+8;
			total_sym++;
		}
		if (i<num-1) {
			get_token();
			if (tok.name[0]!=',') serror(29,tok.line);
		}
	}
	get_token();
	if (tok.name[0]!=')') serror(22,tok.line);
}

void val_math_func(int fnum)
{
	int i,num;
	get_token();
	if (tok.name[0]!='(') serror(7,tok.line);
	num=mathfnum[fnum];
	for (i=0;i<num;i++) {
		expr();
		if (RamBits>16) {
			TEMP[total_sym].type=TK_PASS;
			TEMP[total_sym].val=i*4+8;
			total_sym++;
		}
		if (i<num-1) {
			get_token();
			if (tok.name[0]!=',') serror(29,tok.line);
		}
	}
	get_token();
	if (tok.name[0]!=')') serror(22,tok.line);
}

int user_val_call(int fnum)
{
	int i,num;
	get_token();
	if (tok.name[0]!='(') {put_token(); return 1;}//serror(7,tok.line);
	num=var[fnum].param[0]&0xff;
	for (i=0;i<num;i++) {
		expr();
		if (var[fnum].param[i + 1] >= 0x100)
			convert_last_struct_arg_to_address();
		if (RamBits>16) {
			TEMP[total_sym].type=TK_PASS;
			TEMP[total_sym].val=i*4+8;
			total_sym++;
		}
		if (i<num-1) {
			get_token();
			if (tok.name[0]!=',') serror(29,tok.line);
		}
	}
	get_token();
	if (tok.name[0]!=')') serror(22,tok.line);
	return 0;
}
// 编译返回结构体的函数调用
int compile_struct_call(int func_idx)
{
	int struct_size;
	int ret_addr;

	if (func_idx < 0) return 0;
	if (var[func_idx].type < 0x100) return 0;
	struct_size = var[func_idx].bytes;
	ret_addr = var[func_idx].ret_addr;
	if (ret_addr == 0) return 0;

	TEMP[total_sym].type = TK_CALL;
	TEMP[total_sym].val = func_idx;
	total_sym++;
	TEMP[total_sym].type = TK_SCALL;
	TEMP[total_sym].val = ret_addr;
	TEMP[total_sym].name[0] = 1;
	memcpy(TEMP[total_sym].name + 1, &struct_size, sizeof(int));
	total_sym++;
	return 1;
}

// 编译结构体返回值复制（用于 return 语句）
int compile_struct_return_copy(int func_idx)
{
	int struct_size;
	int ret_addr;

	if (func_idx < 0) return 0;
	if (var[func_idx].type < 0x100) return 0;
	struct_size = var[func_idx].bytes;
	ret_addr = var[func_idx].ret_addr;
	if (ret_addr == 0) return 0;

	TEMP[total_sym].type = CONLONG;
	TEMP[total_sym].val = ret_addr;
	total_sym++;
	TEMP[total_sym].type = TK_CALL;
	TEMP[total_sym].val = func_idx;
	total_sym++;
	TEMP[total_sym].type = CONLONG;
	TEMP[total_sym].val = struct_size;
	total_sym++;
	TEMP[total_sym].type = TK_MEMCPY;
	total_sym++;
	TEMP[total_sym].type = TK_LGSVAR;
	TEMP[total_sym].val = ret_addr;
	TEMP[total_sym].name[0] = 1;
	memcpy(TEMP[total_sym].name + 1, &struct_size, sizeof(int));
	total_sym++;
	return 1;
}

static void convert_last_struct_arg_to_address(void)
{
	int last;
	int struct_addr;
	int is_local;

	if (total_sym <= 0) return;

	last = total_sym - 1;
	struct_addr = 0;
	is_local = 0;

	if (TEMP[last].type == TK_SCALL) {
		struct_addr = TEMP[last].val;
		is_local = 1;
	} else if (TEMP[last].type == TK_SVAR || TEMP[last].type == TK_LGSVAR) {
		if ((unsigned char)TEMP[last].name[0] != 1) return;
		struct_addr = TEMP[last].val;
		is_local = (TEMP[last].type == TK_SVAR) || (struct_addr < VAR_START_ADDR);
	} else {
		return;
	}

	TEMP[last].type = is_local ? LLONG : CONLONG;
	TEMP[last].val = struct_addr;
}

void build_struct_offset(int count,int var_id,int flag,int is_global)
{
	int i;

	put_token();
	for (i=0;i<count-1;i++) {
		TEMP[total_sym].type=TK_ADD;
		total_sym++;
	}
	// 结构体指针(type0 & 0x200)且count>0时，不再加载变量值（已由->操作符加载）
	if ((var[var_id].type0 & 0x200) && count > 0) {
		// 只需要加法
		TEMP[total_sym].type=TK_ADD;
		total_sym++;
	}
	else if (var[var_id].attrib[0]) {
		// 引用：使用局部访问方式，因为存储的是地址
		if (RamBits>16||(var[var_id].type0>=P_CHAR&&var[var_id].type0<=P_LONG)) TEMP[total_sym].type=LVLONG;
		else TEMP[total_sym].type=LVINT;
		TEMP[total_sym].val=var[var_id].addr;
		total_sym++;
		if (count) {
			TEMP[total_sym].type=TK_ADD;
			total_sym++;
		}
	} else if (flag) {
		// flag=1 表示取地址：全局用绝对地址，局部用相对 bp 地址
		if (is_global)
			TEMP[total_sym].type=CONLONG;
		else {
			TEMP[total_sym].type=LLONG;
			is_addr_of_local = 1;  // 标记取了局部变量地址
		}
		TEMP[total_sym].val=var[var_id].addr;
		total_sym++;
		if (count) {
			TEMP[total_sym].type=TK_ADD;
			total_sym++;
		}
	} else {
		// flag=0 表示可能用于赋值，使用普通的局部变量类型
		// 注意：这里 count>0 表示有成员偏移，不是结构体整体
		// 使用 LVINT/LVLONG 而不是 TK_SVAR，避免被误认为是结构体整体赋值
		if (is_global) {
			// 全局变量
			if (RamBits>16) {
				TEMP[total_sym].type=VLONG;
			} else {
				TEMP[total_sym].type=VINT;
			}
		} else {
			// 局部变量
			if (RamBits>16) {
				TEMP[total_sym].type=LVLONG;
			} else {
				TEMP[total_sym].type=LVINT;
			}
		}
		TEMP[total_sym].val=var[var_id].addr;
		total_sym++;
		if (count) {
			TEMP[total_sym].type=TK_ADD;
			total_sym++;
		}
	}
}

int is_n2(int x) //优化对2的n次方的乘法为<<,用于数组索引
{
	int i,t;

	t=2;
	for (i=1;i<30;i++) {
		if (x<t) return 0;
		else if (x==t) return i;
		t*=2;
	}
	return 0;
}

int get_ptr(int t)
{
    if (is_lava1)
    {
        if (t==LVINT || t==VINT) return GINT;
    	else if (t==LVLONG || t==VLONG) return GLONG;
    	else if (t==LVFLOAT || t==VFLOAT) return TK_FPTR;
    	return TK_PTR;
    }
	if (t==LVINT || t==VINT) return TK_IPTR;
	else if (t==LVLONG || t==VLONG) return TK_LPTR;
	else if (t==LVFLOAT || t==VFLOAT) return TK_FPTR;
	return TK_PTR;
}

void parse_global_struct_access(int t,int flag)
{
	int i,t2,tt,dim,cs,count,type,len;
	int sym_start,const_offset,has_dynamic_offset;
	long const_index;
	int all_const_index;

	count=0;
	tt=t;
	type=var[t].type;  // 初始化为变量的类型（对于结构体变量，这是结构体索引）
	dim=var[t].param[0];
	sym_start=total_sym;
	const_offset=0;
	has_dynamic_offset=0;
	const_index=0;
	all_const_index=1;
	for (i=0;i<dim;i++) {
		get_token();
		if (tok.name[0]!='[') {
			if (i==0) {
				TEMP[total_sym].type=CONLONG; //数组的地址
				TEMP[total_sym].val=var[t].addr;
				total_sym++;		
			} else {
				len=1;
				for (;i<dim;i++) len*=var[t].param[i+1];
				len*=var[t].bytes;
				if (len==1) {
					;
				} else if (is_n2(len)) {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=is_n2(len);
					total_sym++;
					TEMP[total_sym].type=TK_LSHIFT;
					total_sym++;
				} else {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=len;
					total_sym++;
					TEMP[total_sym].type=TK_MUL;
					total_sym++;
				}
				TEMP[total_sym].type=OFFSET;
				TEMP[total_sym].val=var[t].addr;
				total_sym++;
			}
			put_token();
			return;
		}
		if (i) {
			int expr_start;
			int idx_const = 0;
			int idx_is_const = 0;
			if (var[t].param[i+1]==1) {
				;
			} else if (is_n2(var[t].param[i+1])) {
				TEMP[total_sym].type=CONLONG;
				TEMP[total_sym].val=is_n2(var[t].param[i+1]);
				total_sym++;
				TEMP[total_sym].type=TK_LSHIFT;
				total_sym++;
			} else {
				TEMP[total_sym].type=CONLONG;
				TEMP[total_sym].val=var[t].param[i+1];
				total_sym++;
				TEMP[total_sym].type=TK_MUL;
				total_sym++;
			}
			expr_start=total_sym;
			expr();
			if (total_sym == expr_start + 1 && TEMP[expr_start].type == CONLONG) {
				idx_const = TEMP[expr_start].val;
				idx_is_const = 1;
			}
			if (!idx_is_const) has_dynamic_offset=1;
			if (all_const_index && idx_is_const)
				const_index = const_index * var[t].param[i+1] + idx_const;
			else
				all_const_index = 0;
			TEMP[total_sym].type=TK_ADD;
			total_sym++;
		} else {
			int expr_start;
			int idx_const = 0;
			int idx_is_const = 0;
			expr_start=total_sym;
			expr();
			if (total_sym == expr_start + 1 && TEMP[expr_start].type == CONLONG) {
				idx_const = TEMP[expr_start].val;
				idx_is_const = 1;
			}
			if (!idx_is_const) has_dynamic_offset=1;
			if (all_const_index && idx_is_const)
				const_index = idx_const;
			else
				all_const_index = 0;
		}
		get_token();
		if (tok.name[0]!=']') serror(35,tok.line);
	}
	if (dim) {
		if (var[t].bytes==1) {
			;
		} else if (is_n2(var[t].bytes)) {
			TEMP[total_sym].type=CONLONG;
			TEMP[total_sym].val=is_n2(var[t].bytes);
			total_sym++;	
			TEMP[total_sym].type=TK_LSHIFT;
			total_sym++;
		} else {
			TEMP[total_sym].type=CONLONG;
			TEMP[total_sym].val=var[t].bytes;
			total_sym++;	
			TEMP[total_sym].type=TK_MUL;
			total_sym++;
		}
		count++;
		if (all_const_index)
			const_offset += const_index * var[t].bytes;
	}
	if (var[t].type0 & 0x200) cs = var[t].type0 & 0xff; else cs = var[t].type & 0xff;
	for (;;) {
		if (force_ptr_member_access) {
			force_ptr_member_access = 0;
			if (var[tt].type0 & 0x200)
			{
			    if (RamBits>16) {
			        TEMP[total_sym].type=VLONG;
			    } else {
			        TEMP[total_sym].type=LVINT;
			    }
			    TEMP[total_sym].val=var[tt].addr;
			    total_sym++;
			    count++;
			}
			goto LABEL_IS_MEMBER_READY;
		}
		get_token();
		//
		if (tok.name[0]=='-')
		{
		    get_token();
		    if (tok.name[0]=='>')
		    {
		        // -> 操作符：结构体指针成员访问
		        // 如果变量是结构体指针(type0 & 0x200)，需要先加载指针值
		        if (var[tt].type0 & 0x200)
		        {
		            // 从局部变量加载指针值
		            if (RamBits>16) {
		                TEMP[total_sym].type=VLONG;
		            } else {
		                TEMP[total_sym].type=LVINT;
		            }
		            TEMP[total_sym].val=var[tt].addr;
		            total_sym++;
		            count++;
		        }
		        goto LABEL_IS_MEMBER;
		    }
		    put_token();
		}
		//
		if (tok.name[0]!='.') {
			if (!flag && type>=0x100 && !has_dynamic_offset && !var[tt].attrib[0]) {
				put_token();
				total_sym=sym_start;
				TEMP[total_sym].type=TK_LGSVAR;
				TEMP[total_sym].val=var[tt].addr+const_offset;
				TEMP[total_sym].name[0]=1;
				memcpy(TEMP[total_sym].name+1,&dstruct[type&0xff].bytes,sizeof(int));
				total_sym++;
				return;
			}
			build_struct_offset(count,tt,flag,1);  // is_global=1 表示全局变量
			return;
		}
    LABEL_IS_MEMBER:
		get_token();
    LABEL_IS_MEMBER_READY:
		if (tok.type!=ID) serror(7,tok.line);
		t=find_member((char *)tok.name,cs);
		if (t==-1) serror(54,tok.line);
		t2=dstruct[cs].member[t].param[0];
		for (i=0;i<t2;i++) {
			get_token();
			if (tok.name[0]!='[') {
				if (i==0) {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=dstruct[cs].member[t].addr;
					/*if (dstruct[cs].member[t].attrib[0]&&(dstruct[cs].member[t].type0<P_CHAR||!flag)) { //
    					if (RamBits>16||(dstruct[cs].member[t].type0>=P_CHAR&&dstruct[cs].member[t].type0<=P_LONG)) TEMP[total_sym].type=VLONG;
    					else TEMP[total_sym].type=VINT;
    				}*/
					total_sym++;
				} else {
					len=1;
					for (;i<t2;i++) len*=dstruct[cs].member[t].param[i+1];
					len*=dstruct[cs].member[t].bytes;
					if (len==1) {
						;
					} else if (is_n2(len)) {
						TEMP[total_sym].type=CONLONG;
						TEMP[total_sym].val=is_n2(len);
						total_sym++;
						TEMP[total_sym].type=TK_LSHIFT;
						total_sym++;
					} else {
						TEMP[total_sym].type=CONLONG;
						TEMP[total_sym].val=len;
						total_sym++;
						TEMP[total_sym].type=TK_MUL;
						total_sym++;
					}
					TEMP[total_sym].type=OFFSET;
					TEMP[total_sym].val=dstruct[cs].member[t].addr;
					/*if (dstruct[cs].member[t].attrib[0]) { //是引用
    					if (RamBits>16||(dstruct[cs].member[t].type0>=P_CHAR&&dstruct[cs].member[t].type0<=P_LONG)) TEMP[total_sym].type=VLONG;
    					else TEMP[total_sym].type=VINT;
    					total_sym++;
    					TEMP[total_sym].type=TK_ADD;
    				}*/
					total_sym++;
				}
				count++;
				build_struct_offset(count,tt,flag,1);  // is_global=1 
				return;
			}
			if (i) {
				if (dstruct[cs].member[t].param[i+1]==1) {
					;
				} else if (is_n2(dstruct[cs].member[t].param[i+1])) {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=is_n2(dstruct[cs].member[t].param[i+1]);
					total_sym++;
					TEMP[total_sym].type=TK_LSHIFT;
					total_sym++;
				} else {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=dstruct[cs].member[t].param[i+1];
					total_sym++;
					TEMP[total_sym].type=TK_MUL;
					total_sym++;
				}
				expr();
				TEMP[total_sym].type=TK_ADD;
				total_sym++;
			} else expr();
			get_token();
			if (tok.name[0]!=']') serror(35,tok.line);
		}
		if (t2) {
			if (dstruct[cs].member[t].bytes==1) {
				;
			} else if (is_n2(dstruct[cs].member[t].bytes)) {
				TEMP[total_sym].type=CONLONG;
				TEMP[total_sym].val=is_n2(dstruct[cs].member[t].bytes);
				total_sym++;	
				TEMP[total_sym].type=TK_LSHIFT;
				total_sym++;
			} else {
				TEMP[total_sym].type=CONLONG;
				TEMP[total_sym].val=dstruct[cs].member[t].bytes;
				total_sym++;	
				TEMP[total_sym].type=TK_MUL;
				total_sym++;
			}
		}
		TEMP[total_sym].type=CONLONG;
		TEMP[total_sym].val=dstruct[cs].member[t].addr;
		const_offset+=dstruct[cs].member[t].addr;
		total_sym++;
		if (t2) {
			TEMP[total_sym].type=TK_ADD;
			total_sym++;
		}
		count++;
		type=dstruct[cs].member[t].type;
		if (type<0x100) break;
		cs=type&0xff;
	}
	for (i=0;i<count-1;i++) {
		TEMP[total_sym].type=TK_ADD;
		total_sym++;
	}
	if (flag) {
			if (!has_dynamic_offset) {
				total_sym=sym_start;
				TEMP[total_sym].type=CONLONG;
				TEMP[total_sym].val=var[tt].addr+const_offset;
				total_sym++;
				return;
			}
			TEMP[total_sym].type=OFFSET;
			TEMP[total_sym].val=var[tt].addr;
		/*if (dstruct[cs].member[t].attrib[0]) { //是引用
			if (RamBits>16||(dstruct[cs].member[t].type0>=P_CHAR&&dstruct[cs].member[t].type0<=P_LONG)) TEMP[total_sym].type=VLONG;
			else TEMP[total_sym].type=VINT;
			total_sym++;
			TEMP[total_sym].type=TK_ADD;
		}*/
	} else {
		if (type >= 0x100 && !has_dynamic_offset) {
			total_sym=sym_start;
			TEMP[total_sym].type=TK_LGSVAR;
			TEMP[total_sym].val=var[tt].addr+const_offset;
			TEMP[total_sym].name[0]=1;
			memcpy(TEMP[total_sym].name+1,&dstruct[type&0xff].bytes,sizeof(int));
			total_sym++;
			return;
		}
		// 检查成员是否是结构体类型
		if (type >= 0x100) {
			// 结构体成员，使用 TK_LGSVAR 标记全局结构体成员
			TEMP[total_sym].type=TK_LGSVAR;
			// 存储成员的结构体索引（type & 0xff）和父变量索引
			// val 的高16位存储成员结构体索引，低16位存储变量索引
			TEMP[total_sym].val=((type & 0xff) << 16) | tt;
		} else if (var[tt].type0 & 0x200) {
			TEMP[total_sym].type=get_ptr(type);
			if (TEMP[total_sym].type == GINT || TEMP[total_sym].type == GLONG)
			{
			    TEMP[total_sym].val = 0;
			}
		} else if (type==VFLOAT)
			TEMP[total_sym].type=GFLOAT;
		else
			TEMP[total_sym].type=type+GCHAR-VCHAR;
		TEMP[total_sym].val=var[tt].addr;
		/*if (dstruct[cs].member[t].attrib[0]) {  //是引用
			if (RamBits>16||(dstruct[cs].member[t].type0>=P_CHAR&&dstruct[cs].member[t].type0<=P_LONG)) TEMP[total_sym].type=VLONG;
			else TEMP[total_sym].type=VINT;
			total_sym++;
			TEMP[total_sym].type=TK_ADD;
			total_sym++;
			TEMP[total_sym].type=get_ptr(dstruct[cs].member[t].type);//debug:已测试, 和原始类型修改时互斥, 无碍
			if (TEMP[total_sym].type == GINT || TEMP[total_sym].type == GLONG)
			{
			    TEMP[total_sym].val = 0;
			}
		}*/
	}
	total_sym++;
}

void parse_local_struct_access(int t,int flag)
{
	int i,t2,tt,dim,cs,count,type,len;
	int sym_start,const_offset,has_dynamic_offset;
	long const_index;
	int all_const_index;

	count=0;
	tt=t;
	type=var[t].type;  // 初始化为变量的类型
	dim=var[t].param[0];
	sym_start=total_sym;
	const_offset=0;
	has_dynamic_offset=0;
	const_index=0;
	all_const_index=1;
	for (i=0;i<dim;i++) {
		get_token();
		if (tok.name[0]!='[') {
			if (i==0) {
				TEMP[total_sym].type=LLONG; //数组的地址
				TEMP[total_sym].val=var[t].addr;
				total_sym++;		
			} else {
				len=1;
				for (;i<dim;i++) len*=var[t].param[i+1];
				len*=var[t].bytes;
				if (len==1) {
					;
				} else if (is_n2(len)) {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=is_n2(len);
					total_sym++;
					TEMP[total_sym].type=TK_LSHIFT;
					total_sym++;
				} else {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=len;
					total_sym++;
					TEMP[total_sym].type=TK_MUL;
					total_sym++;
				}
				TEMP[total_sym].type=LOFFSET;
				TEMP[total_sym].val=var[t].addr;
				total_sym++;
			}
			put_token();
			return;
		}
		if (i) {
			int expr_start;
			int idx_const = 0;
			int idx_is_const = 0;
			if (var[t].param[i+1]==1) {
				;
			} else if (is_n2(var[t].param[i+1])) {
				TEMP[total_sym].type=CONLONG;
				TEMP[total_sym].val=is_n2(var[t].param[i+1]);
				total_sym++;
				TEMP[total_sym].type=TK_LSHIFT;
				total_sym++;
			} else {
				TEMP[total_sym].type=CONLONG;
				TEMP[total_sym].val=var[t].param[i+1];
				total_sym++;
				TEMP[total_sym].type=TK_MUL;
				total_sym++;
			}
			expr_start=total_sym;
			expr();
			if (total_sym == expr_start + 1 && TEMP[expr_start].type == CONLONG) {
				idx_const = TEMP[expr_start].val;
				idx_is_const = 1;
			}
			if (!idx_is_const) has_dynamic_offset=1;
			if (all_const_index && idx_is_const)
				const_index = const_index * var[t].param[i+1] + idx_const;
			else
				all_const_index = 0;
			TEMP[total_sym].type=TK_ADD;
			total_sym++;
		} else {
			int expr_start;
			int idx_const = 0;
			int idx_is_const = 0;
			expr_start=total_sym;
			expr();
			if (total_sym == expr_start + 1 && TEMP[expr_start].type == CONLONG) {
				idx_const = TEMP[expr_start].val;
				idx_is_const = 1;
			}
			if (!idx_is_const) has_dynamic_offset=1;
			if (all_const_index && idx_is_const)
				const_index = idx_const;
			else
				all_const_index = 0;
		}
		get_token();
		if (tok.name[0]!=']') serror(35,tok.line);
	}
	if (dim) {
		if (var[t].bytes==1) {
			;
		} else if (is_n2(var[t].bytes)) {
			TEMP[total_sym].type=CONLONG;
			TEMP[total_sym].val=is_n2(var[t].bytes);
			total_sym++;	
			TEMP[total_sym].type=TK_LSHIFT;
			total_sym++;
		} else {
			TEMP[total_sym].type=CONLONG;
			TEMP[total_sym].val=var[t].bytes;
			total_sym++;	
			TEMP[total_sym].type=TK_MUL;
			total_sym++;
		}
		count++;
		if (all_const_index)
			const_offset += const_index * var[t].bytes;
	}
	if (var[t].type0 & 0x200) cs = var[t].type0 & 0xff; else cs = var[t].type & 0xff;
	for (;;) {
		if (force_ptr_member_access) {
			force_ptr_member_access = 0;
			if (var[tt].type0 & 0x200)
			{
			    if (RamBits>16) {
			        TEMP[total_sym].type=LVLONG;
			    } else {
			        TEMP[total_sym].type=LVINT;
			    }
			    TEMP[total_sym].val=var[tt].addr;
			    total_sym++;
			    count++;
			}
			goto LABEL_IS_MEMBER_READY;
		}
		get_token();
		//
		if (tok.name[0]=='-')
		{
		    get_token();
		    if (tok.name[0]=='>')
		    {
		        // -> 操作符：结构体指针成员访问
		        // 如果变量是结构体指针(type0 & 0x200)，需要先加载指针值
		        if (var[tt].type0 & 0x200)
		        {
		            // 从局部变量加载指针值
		            if (RamBits>16) {
		                TEMP[total_sym].type=LVLONG;
		            } else {
		                TEMP[total_sym].type=LVINT;
		            }
		            TEMP[total_sym].val=var[tt].addr;
		            total_sym++;
		            count++;
		        }
		        goto LABEL_IS_MEMBER;
		    }
		    put_token();
		}
		//
		if (tok.name[0]!='.') {
			if (!flag && type>=0x100 && !has_dynamic_offset && !var[tt].attrib[0]) {
				put_token();
				total_sym=sym_start;
				TEMP[total_sym].type=TK_SVAR;
				TEMP[total_sym].val=var[tt].addr+const_offset;
				TEMP[total_sym].name[0]=1;
				memcpy(TEMP[total_sym].name+1,&dstruct[type&0xff].bytes,sizeof(int));
				total_sym++;
				return;
			}
			build_struct_offset(count,tt,flag,0);  // is_global=0 表示局部变量
			return;
		}
    LABEL_IS_MEMBER:
		get_token();
    LABEL_IS_MEMBER_READY:
		if (tok.type!=ID) serror(7,tok.line);
		t=find_member((char *)tok.name,cs);
		if (t==-1) serror(54,tok.line);
		t2=dstruct[cs].member[t].param[0];
		for (i=0;i<t2;i++) {
			get_token();
			if (tok.name[0]!='[') {
				if (i==0) {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=dstruct[cs].member[t].addr;
					total_sym++;
				} else {
					len=1;
					for (;i<t2;i++) len*=dstruct[cs].member[t].param[i+1];
					len*=dstruct[cs].member[t].bytes;
					if (len==1) {
						;
					} else if (is_n2(len)) {
						TEMP[total_sym].type=CONLONG;
						TEMP[total_sym].val=is_n2(len);
						total_sym++;
						TEMP[total_sym].type=TK_LSHIFT;
						total_sym++;
					} else {
						TEMP[total_sym].type=CONLONG;
						TEMP[total_sym].val=len;
						total_sym++;
						TEMP[total_sym].type=TK_MUL;
						total_sym++;
					}
					TEMP[total_sym].type=OFFSET;
					TEMP[total_sym].val=dstruct[cs].member[t].addr;
					total_sym++;
				}
				count++;
				build_struct_offset(count,tt,flag,0);  // is_global=0 表示局部
				return;
			}
			if (i) {
				if (dstruct[cs].member[t].param[i+1]==1) {
					;
				} else if (is_n2(dstruct[cs].member[t].param[i+1])) {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=is_n2(dstruct[cs].member[t].param[i+1]);
					total_sym++;
					TEMP[total_sym].type=TK_LSHIFT;
					total_sym++;
				} else {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=dstruct[cs].member[t].param[i+1];
					total_sym++;
					TEMP[total_sym].type=TK_MUL;
					total_sym++;
				}
				expr();
				TEMP[total_sym].type=TK_ADD;
				total_sym++;
			} else expr();
			get_token();
			if (tok.name[0]!=']') serror(35,tok.line);
		}
		if (t2) {
			if (dstruct[cs].member[t].bytes==1) {
				;
			} else if (is_n2(dstruct[cs].member[t].bytes)) {
				TEMP[total_sym].type=CONLONG;
				TEMP[total_sym].val=is_n2(dstruct[cs].member[t].bytes);
				total_sym++;	
				TEMP[total_sym].type=TK_LSHIFT;
				total_sym++;
			} else {
				TEMP[total_sym].type=CONLONG;
				TEMP[total_sym].val=dstruct[cs].member[t].bytes;
				total_sym++;	
				TEMP[total_sym].type=TK_MUL;
				total_sym++;
			}
		}
		TEMP[total_sym].type=CONLONG;
		TEMP[total_sym].val=dstruct[cs].member[t].addr;
		const_offset+=dstruct[cs].member[t].addr;
		total_sym++;
		if (t2) {
			TEMP[total_sym].type=TK_ADD;
			total_sym++;
		}
		count++;
		type=dstruct[cs].member[t].type;
		if (type<0x100) break;
		cs=type&0xff;
	}
	for (i=0;i<count-1;i++) {
		TEMP[total_sym].type=TK_ADD;
		total_sym++;
	}
	if (flag) {
		TEMP[total_sym].type=LOFFSET;
		TEMP[total_sym].val=var[tt].addr;
		if (var[tt].attrib[0]) { //是引用
			if (RamBits>16||(var[tt].type0>=P_CHAR&&var[tt].type0<=P_LONG)) TEMP[total_sym].type=LVLONG;
			else TEMP[total_sym].type=LVINT;
			total_sym++;
			TEMP[total_sym].type=TK_ADD;
		}
	} else {
		if (type >= 0x100 && !has_dynamic_offset && !var[tt].attrib[0]) {
			total_sym=sym_start;
			TEMP[total_sym].type=TK_SVAR;
			TEMP[total_sym].val=var[tt].addr+const_offset;
			TEMP[total_sym].name[0]=1;
			memcpy(TEMP[total_sym].name+1,&dstruct[type&0xff].bytes,sizeof(int));
			total_sym++;
			return;
		}
		// 检查成员是否是结构体类型
		if (type >= 0x100) {
			// 结构体成员，使用 TK_SVAR 标记局部结构体成员
			TEMP[total_sym].type=TK_SVAR;
			// 存储成员的结构体索引（type & 0xff）和父变量索引
			// val 的高16位存储成员结构体索引，低16位存储变量索引
			TEMP[total_sym].val=((type & 0xff) << 16) | tt;
		} else if (var[tt].type0 & 0x200) {
			TEMP[total_sym].type=get_ptr(type);
			if (TEMP[total_sym].type == GINT || TEMP[total_sym].type == GLONG)
			{
			    TEMP[total_sym].val = 0;
			}
		} else {
			if (type==LVFLOAT)
				TEMP[total_sym].type=LGFLOAT;
			else
				TEMP[total_sym].type=type+LGCHAR-VCHAR;
			TEMP[total_sym].val=var[tt].addr;
		}
		if (var[tt].attrib[0]) { //是引用
			if (RamBits>16||(var[tt].type0>=P_CHAR&&var[tt].type0<=P_LONG)) TEMP[total_sym].type=LVLONG;
			else TEMP[total_sym].type=LVINT;
			total_sym++;
			TEMP[total_sym].type=TK_ADD;
			total_sym++;
			TEMP[total_sym].type=get_ptr(type);
			if (TEMP[total_sym].type == GINT || TEMP[total_sym].type == GLONG)
			{
			    TEMP[total_sym].val = 0;
			}
		}
	}
	total_sym++;
}

void parse_global_array_access(int t,int flag)
{
	int i,dim,len;
	int tt;
	int sym_start;
	long const_index;
	int all_const_index;

	dim=var[t].param[0];
	sym_start=total_sym;
	const_index=0;
	all_const_index=1;
	for (i=0;i<dim;i++) {
		get_token();
		if (tok.name[0]!='[') {
			if (i==0) {
				TEMP[total_sym].type=CONLONG; //数组的地址
				TEMP[total_sym].val=var[t].addr;
				if (var[t].attrib[0]&&(var[t].type0<P_CHAR||!flag)) { //是引用
					if (RamBits>16||(var[t].type0>=P_CHAR&&var[t].type0<=P_LONG)) TEMP[total_sym].type=VLONG;
					else TEMP[total_sym].type=VINT;
				}
				total_sym++;		
			} else {
				len=1;
				for (;i<dim;i++) len*=var[t].param[i+1];
				if (var[t].type==VINT) len*=2;
				else if (var[t].type==VLONG || var[t].type==VFLOAT) len*=4;
				if (len==1) {
					;
				} else if (is_n2(len)) {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=is_n2(len);
					total_sym++;
					TEMP[total_sym].type=TK_LSHIFT;
					total_sym++;
				} else {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=len;
					total_sym++;
					TEMP[total_sym].type=TK_MUL;
					total_sym++;
				}
				TEMP[total_sym].type=OFFSET;
				TEMP[total_sym].val=var[t].addr;
				if (var[t].attrib[0]/*&&(var[t].type0<P_CHAR||!flag)*/) { //是引用
					if (RamBits>16||(var[t].type0>=P_CHAR&&var[t].type0<=P_LONG)) TEMP[total_sym].type=VLONG;
					else TEMP[total_sym].type=VINT;
					total_sym++;
					TEMP[total_sym].type=TK_ADD;
				}
				total_sym++;
			}
			put_token();
			return;
		} else {
			int expr_start;
			int idx_const = 0;
			int idx_is_const = 0;
			if (i) {
				if (var[t].param[i+1]==1) {
					;
				} else if (is_n2(var[t].param[i+1])) {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=is_n2(var[t].param[i+1]);
					total_sym++;
					TEMP[total_sym].type=TK_LSHIFT;
					total_sym++;
				} else {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=var[t].param[i+1];
					total_sym++;
					TEMP[total_sym].type=TK_MUL;
					total_sym++;
				}
				expr_start=total_sym;
				expr();
				if (total_sym == expr_start + 1 && TEMP[expr_start].type == CONLONG) {
					idx_const = TEMP[expr_start].val;
					idx_is_const = 1;
				}
				TEMP[total_sym].type=TK_ADD;
				total_sym++;
			} else {
			    expr_start=total_sym;
			    expr();
			    if (total_sym == expr_start + 1 && TEMP[expr_start].type == CONLONG) {
			    	idx_const = TEMP[expr_start].val;
			    	idx_is_const = 1;
			    }
			}
			if (all_const_index && idx_is_const) {
				if (i) const_index = const_index * var[t].param[i+1] + idx_const;
				else const_index = idx_const;
			} else {
				all_const_index = 0;
			}
			get_token();
			if (tok.name[0]!=']') serror(35,tok.line);
		}
	}
	//debug:修改P_CHAR和P_INT产生的字长不足问题
	tt = var[t].type;
	if (var[t].attrib[0]==0 && var[t].type0>=P_CHAR && var[t].type0<=P_INT)
	{
	    if (tt>=VCHAR && tt<=VINT)
	    {
	        tt=VLONG;
	    }
	}
	if (tt==VINT) {
		TEMP[total_sym].type=CONLONG;
		TEMP[total_sym].val=1;
		total_sym++;
		TEMP[total_sym].type=TK_LSHIFT;
		total_sym++;
	} else if (tt==VLONG || tt==VFLOAT) {
		TEMP[total_sym].type=CONLONG;
		TEMP[total_sym].val=2;
		total_sym++;
		TEMP[total_sym].type=TK_LSHIFT;
		total_sym++;
	}
	if (flag) { //数组元素的地址
		if (all_const_index && !var[t].attrib[0]) {
			total_sym=sym_start;
			TEMP[total_sym].type=CONLONG;
			TEMP[total_sym].val=var[t].addr + const_index * ((tt==VINT) ? 2 : ((tt==VLONG || tt==VFLOAT) ? 4 : 1));
			total_sym++;
			return;
		}
		TEMP[total_sym].type=OFFSET;
		TEMP[total_sym].val=var[t].addr;
		if (var[t].attrib[0]/*&&(var[t].type0<P_CHAR||!flag)*/) { //是引用
			if (RamBits>16||(var[t].type0>=P_CHAR&&var[t].type0<=P_LONG)) TEMP[total_sym].type=VLONG;
			else TEMP[total_sym].type=VINT;
			total_sym++;
			TEMP[total_sym].type=TK_ADD;
		}
	} else {
		if (tt>=0x100 && all_const_index && !var[t].attrib[0]) {
			total_sym=sym_start;
			TEMP[total_sym].type=TK_LGSVAR;
			TEMP[total_sym].val=var[t].addr + const_index * dstruct[tt & 0xff].bytes;
			TEMP[total_sym].name[0]=1;
			memcpy(TEMP[total_sym].name+1,&dstruct[tt & 0xff].bytes,sizeof(int));
			total_sym++;
			return;
		}
		if (tt==VFLOAT)
			TEMP[total_sym].type=GFLOAT;
		else
		{
			TEMP[total_sym].type=tt+GCHAR-VCHAR;
		}
		TEMP[total_sym].val=var[t].addr;
		if (var[t].attrib[0]/*&&(var[t].type0<P_CHAR||!flag)*/) { //是引用
			if (RamBits>16||(var[t].type0>=P_CHAR&&var[t].type0<=P_LONG)) TEMP[total_sym].type=VLONG;
			else TEMP[total_sym].type=VINT;
			total_sym++;
			TEMP[total_sym].type=TK_ADD;
			total_sym++;
			TEMP[total_sym].type=get_ptr(tt);//debug:已测试, 和原始类型修改时互斥, 无碍
			if (TEMP[total_sym].type == GINT || TEMP[total_sym].type == GLONG)
			{
			    TEMP[total_sym].val = 0;
			}
		}
	}
	total_sym++;
	
	// 检测函数指针调用: array[index](args)
	// 如果下一个token是'('，可能是函数指针调用
	if (flag == 0 && (var[t].type0 == P_VOID || var[t].type0 == P_FUNC)) {
		get_token();
		if (tok.name[0] == '(') {
			// 这是一个函数指针调用
			// 回退并让调用者处理
			put_token();
			// 设置一个标记，表示需要处理函数指针调用
			// 实际处理在 parse_identifier_expr 函数中
		} else {
			put_token();
		}
	}
}

// 函数指针调用：生成跳转表代码
// 当遇到 func_array[index](args) 模式时调用
// 参数：
//   var_idx - 函数指针数组的变量索引
//   index_val - 如果索引是常量，则为索引值；否则为 -1
// 返回：
//   1 表示成功处理，0 表示不是函数指针调用
int handle_fptr_call(int var_idx, int index_val)
{
	int i, num_params, fptr_count;
	int func_addr;
	int saved_in_fptr_call = in_fptr_call;
	
	if(debug_verbose) fprintf(stderr, "[DEBUG] handle_fptr_call: var=%s type0=%d fptr_count=%d index=%d\n",
		var[var_idx].name, var[var_idx].type0, var[var_idx].fptr_count, index_val);
	
	// 检查是否是函数指针数组
	if (var[var_idx].type0 != P_VOID && var[var_idx].type0 != P_FUNC) {
		if(debug_verbose) fprintf(stderr, "[DEBUG] 不是函数指针数组: type0=%d\n", var[var_idx].type0);
		return 0;
	}
	
	// 获取追踪的函数数量
	fptr_count = var[var_idx].fptr_count;
	if (fptr_count == 0) {
		// 没有追踪信息，无法处理
		if(debug_verbose) fprintf(stderr, "[DEBUG] fptr_count=0, 无法处理\n");
		return 0;
	}
	
	// 如果索引是常量，直接调用对应函数
	if (index_val >= 0 && index_val < fptr_count) {
		func_addr = var[var_idx].fptr_funcs[index_val];
		if(debug_verbose) fprintf(stderr, "[DEBUG] func_addr=0x%x\n", func_addr);
		if (func_addr == 0) {
			// 该位置没有函数
			return 0;
		}
		
		// 
		get_token();
		if(debug_verbose) fprintf(stderr, "[DEBUG] after get_token: tok='%c'\n", tok.name[0]);
		if (tok.name[0] != '(') {
			put_token();
			return 0;
		}
		
		// 设置递归保护标志
		saved_in_fptr_call = in_fptr_call;
		in_fptr_call = 1;
		if(debug_verbose) fprintf(stderr, "[DEBUG] 开始解析参数\n");
		
		// 解析参数列表（模仿 val_out_func，不重置符号表）
		num_params = 0;
		get_token();
		if(debug_verbose) fprintf(stderr, "[DEBUG] 参数检查: tok='%c' type=%d\n", tok.name[0], tok.type);
		if (tok.name[0] != ')') {
			put_token();
			if(debug_verbose) fprintf(stderr, "[DEBUG] 开始解析参数表达式\n");
			do {
				expr();
				if(debug_verbose) fprintf(stderr, "[DEBUG] 参数 %d 解析完成\n", num_params);
				if (RamBits > 16) {
					TEMP[total_sym].type = TK_PASS;
					TEMP[total_sym].val = num_params * 4 + 8;
					total_sym++;
				}
				num_params++;
				get_token();
			} while (tok.name[0] == ',');
			if (tok.name[0] != ')') serror(22, tok.line);
		}
		if(debug_verbose) fprintf(stderr, "[DEBUG] 参数解析完成，共 %d 个参数\n", num_params);
		
		// 查找函数对应的变量索引
		// fptr_funcs 存储的是函数地址，需要找到对应的变量索引
		int func_var_idx = -1;
		for (i = 0; i < cur_var; i++) {
			if (var[i].addr == func_addr && var[i].param[0] >= 0x100) {
				func_var_idx = i;
				break;
			}
		}
		
		if (func_var_idx == -1) {
			if(debug_verbose) fprintf(stderr, "[DEBUG] 找不到函数变量索引, func_addr=0x%x\n", func_addr);
			// 使用备用方案：直接生成调用代码
			*(opcode + curr_op++) = TK_CALL;
			*(opcode + curr_op++) = func_addr;
			*(opcode + curr_op++) = func_addr >> 8;
			*(opcode + curr_op++) = func_addr >> 16;
		} else {
			if(debug_verbose) fprintf(stderr, "[DEBUG] 生成 TK_CALL 符号, func_var_idx=%d, addr=0x%x\n", func_var_idx, func_addr);
			// 生成函数调用符号（模仿正常函数调用的方式）
			TEMP[total_sym].type = TK_CALL;
			TEMP[total_sym].val = func_var_idx; // 存储变量索引
			total_sym++;
		}
		if(debug_verbose) fprintf(stderr, "[DEBUG] TK_CALL 符号生成完成\n");
		
		// 恢复标志
		in_fptr_call = saved_in_fptr_call;
		
		if(debug_verbose) fprintf(stderr, "[DEBUG] handle_fptr_call 返回 1\n");
		return 1;
	}
	
	// 变量索引：暂时不支持
	// 用户可以使用 __PFUNC 函数和 _call() 辅助函数来实现变量索引调用
	// 参考 test/func_ptr_array.c
	if(debug_verbose) fprintf(stderr, "[DEBUG] 变量索引调用暂不支持，请使用 __PFUNC 方案\n");
	if(debug_verbose) fprintf(stderr, "[DEBUG] 参考 test/func_ptr_array.c 中的 func_call 宏\n");
	
	// 恢复标志
	in_fptr_call = saved_in_fptr_call;
	
	return 0;
}

// 处理变量索引的函数指针调用
// var_idx: 函数指针数组的变量索引
// 注意：调用时 token 位置已在 '[' 后面
// 返回: 1 成功, 0 失败
int handle_var_fptr_call(int var_idx)
{
	int i, j, k, fptr_count;
	int saved_in_fptr_call = in_fptr_call;
	int num_params;
	int func_addr;
	
	if(debug_verbose) fprintf(stderr, "[DEBUG] handle_var_fptr_call: var=%s type0=%d fptr_count=%d\n",
		var[var_idx].name, var[var_idx].type0, var[var_idx].fptr_count);
	
	// 记录开始位置用于调试输出
	int start_op = curr_op;
	
	// 检查是否是函数指针数组
	if (var[var_idx].type0 != P_VOID && var[var_idx].type0 != P_FUNC) {
		return 0;
	}
	
	fptr_count = var[var_idx].fptr_count;
	if (fptr_count == 0) {
		return 0;
	}
	
	// 设置递归保护
	saved_in_fptr_call = in_fptr_call;
	in_fptr_call = 1;
	
	// 注意：token 位置已在 '[' 后面，直接解析索引表达式
	int idx_sym_start = total_sym;
	expr();
	int idx_sym_end = total_sym;
	
	get_token();  // 应该是 ']'
	if (tok.name[0] != ']') {
		if(debug_verbose) fprintf(stderr, "[DEBUG] 期望 ']' 但得到 '%c'\n", tok.name[0]);
		in_fptr_call = saved_in_fptr_call;
		return 0;
	}
	
	// 解析参数
	get_token();
	if (tok.name[0] != '(') {
		put_token();
		in_fptr_call = saved_in_fptr_call;
		return 0;
	}
	
	// 解析参数列表
	int param_start = total_sym;
	num_params = 0;
	get_token();
	if (tok.name[0] != ')') {
		put_token();
		do {
			expr();
			if (RamBits > 16) {
				TEMP[total_sym].type = TK_PASS;
				TEMP[total_sym].val = num_params * 4 + 8;
				total_sym++;
			}
			num_params++;
			get_token();
		} while (tok.name[0] == ',');
		if (tok.name[0] != ')') serror(22, tok.line);
	}
	int param_end = total_sym;
	if(debug_verbose) fprintf(stderr, "[DEBUG] 参数解析完成，共 %d 个参数\n", num_params);
	
	// 保存符号表状态，用于后续恢复
	int saved_total_sym = total_sym;
	
	// 分配数组存储跳转地址位置，初始化为 -1
	int *jmpe_positions = (int*)malloc(fptr_count * sizeof(int));
	int *call_positions = (int*)malloc(fptr_count * sizeof(int));
	int *jmp_to_end_positions = (int*)malloc(fptr_count * sizeof(int));
	for (i = 0; i < fptr_count; i++) {
		jmpe_positions[i] = -1;
		call_positions[i] = -1;
		jmp_to_end_positions[i] = -1;
	}
	
	// 生成比较跳转序列，直接写入字节码
	// 结构：if (idx==0) goto call_0; if (idx==1) goto call_1; ... goto end;
	for (i = 0; i < fptr_count; i++) {
		func_addr = var[var_idx].fptr_funcs[i];
		if (func_addr == 0) continue;
		
		// 查找函数变量索引
		int func_var_idx = -1;
		for (j = 0; j < cur_var; j++) {
			if (var[j].addr == func_addr && var[j].param[0] >= 0x100) {
				func_var_idx = j;
				break;
			}
		}
		if (func_var_idx == -1) continue;
		
		if(debug_verbose) fprintf(stderr, "[DEBUG] 生成函数 %d (var_idx=%d, addr=0x%x) 的比较跳转\n", i, func_var_idx, func_addr);
		
		// 1. 生成索引表达式代码
		for (k = idx_sym_start; k < idx_sym_end; k++) {
			TEMP[total_sym] = TEMP[k];
			total_sym++;
		}
		exp_make_code();
		total_sym = saved_total_sym;
		
		// 2. 压入常量 i
		*(opcode + curr_op++) = CONLONG;
		*(opcode + curr_op++) = i;
		*(opcode + curr_op++) = i >> 8;
		*(opcode + curr_op++) = i >> 16;
		*(opcode + curr_op++) = i >> 24;
		
		// 3. 比较相等
		*(opcode + curr_op++) = TK_EQL;
		
		// 4. 条件跳转（如果相等即非0，跳转到调用代码）
		// TK_JMPN: 如果值非0则跳转
		*(opcode + curr_op++) = TK_pop;
		*(opcode + curr_op++) = TK_JMPN;  // 如果 idx==i 为真(非0)，跳转到调用代码
		jmpe_positions[i] = curr_op;
		if(debug_verbose) fprintf(stderr, "[DEBUG] 函数 %d 的 JMPE 位置 = %d\n", i, curr_op);
		curr_op += 3;  // 预留3字节给跳转地址
		
		// 不匹配时，继续下一个比较（什么都不做，继续循环）
	}
	
	// 所有比较都不匹配，跳转到结束
	int default_jmp_pos = curr_op;
	if(debug_verbose) fprintf(stderr, "[DEBUG] 生成默认跳转: TK_JMP=%d (0x%02X), curr_op=%d\n", TK_JMP, TK_JMP, curr_op);
	*(opcode + curr_op++) = TK_JMP;
	curr_op += 3;  // 预留3字节给跳转地址
	
	// 验证写入
	if(debug_verbose) fprintf(stderr, "[DEBUG] 验证: opcode[%d]=0x%02X (应该是 0x%02X)\n", 
		default_jmp_pos, opcode[default_jmp_pos] & 0xFF, TK_JMP);
	
	if(debug_verbose) fprintf(stderr, "[DEBUG] 比较序列结束位置=%d, 默认跳转位置=%d\n", curr_op, default_jmp_pos);
	
	// 生成各个函数的调用代码
	for (i = 0; i < fptr_count; i++) {
		// 只处理有效的跳转位置
		if (jmpe_positions[i] == -1) continue;
		
		func_addr = var[var_idx].fptr_funcs[i];
		
		if(debug_verbose) fprintf(stderr, "[DEBUG] 生成函数 %d 的调用代码: curr_op=%d, jmpe_pos=%d\n", 
			i, curr_op, jmpe_positions[i]);
		
		// 回填 JMPE 跳转地址
		call_positions[i] = curr_op;
		*(opcode + jmpe_positions[i]) = curr_op;
		*(opcode + jmpe_positions[i] + 1) = curr_op >> 8;
		*(opcode + jmpe_positions[i] + 2) = curr_op >> 16;
		
		// 生成参数代码
		for (k = param_start; k < param_end; k++) {
			TEMP[total_sym] = TEMP[k];
			total_sym++;
		}
		exp_make_code();
		total_sym = saved_total_sym;
		
		// 生成函数调用
		*(opcode + curr_op++) = TK_CALL;
		*(opcode + curr_op++) = func_addr;
		*(opcode + curr_op++) = func_addr >> 8;
		*(opcode + curr_op++) = func_addr >> 16;
		
		// 跳转到结束
		jmp_to_end_positions[i] = curr_op;
		*(opcode + curr_op++) = TK_JMP;
		curr_op += 3;  // 预留3字节给跳转地址
	}
	
	// 结束位置 - 回填所有跳转到结束的地址
	int end_pos = curr_op;
	
	// 回填默认跳转 (注意：default_jmp_pos 是 TK_JMP 指令的位置，地址从 +1 开始)
	*(opcode + default_jmp_pos + 1) = end_pos;
	*(opcode + default_jmp_pos + 2) = end_pos >> 8;
	*(opcode + default_jmp_pos + 3) = end_pos >> 16;
	
	if(debug_verbose) fprintf(stderr, "[DEBUG] 回填默认跳转: pos=%d, end=%d, 验证 opcode[%d]=0x%02X\n",
		default_jmp_pos, end_pos, default_jmp_pos, opcode[default_jmp_pos] & 0xFF);
	
	// 回填各个函数的跳转到结束
	for (i = 0; i < fptr_count; i++) {
		// 只处理有效的跳转位置
		if (jmp_to_end_positions[i] == -1) continue;
		
		if(debug_verbose) fprintf(stderr, "[DEBUG] 回填函数 %d 的跳转到结束，jmp_pos=%d, end_pos=%d\n",
			i, jmp_to_end_positions[i], end_pos);
		
		// 注意：jmp_to_end_positions[i] 是 TK_JMP 指令的位置，地址从 +1 开始
		*(opcode + jmp_to_end_positions[i] + 1) = end_pos;
		*(opcode + jmp_to_end_positions[i] + 2) = end_pos >> 8;
		*(opcode + jmp_to_end_positions[i] + 3) = end_pos >> 16;
	}
	
	if(debug_verbose) fprintf(stderr, "[DEBUG] 跳转表生成完成，结束位置=%d\n", end_pos);
	
	// 打印生成的字节码片段用于调试
	if(debug_verbose) fprintf(stderr, "[DEBUG] ===== 生成的字节码 (从 %d 到 %d) =====\n", start_op, end_pos);
	for (i = start_op; i < end_pos; i++) {
		if ((i - start_op) % 16 == 0) {if(debug_verbose) fprintf(stderr, "\n[DEBUG] %04d: ", i);}
		if(debug_verbose) fprintf(stderr, "%02X ", opcode[i] & 0xFF);
	}
	if(debug_verbose) fprintf(stderr, "\n[DEBUG] ===== 字节码结束 =====\n");
	
	free(jmpe_positions);
	free(call_positions);
	free(jmp_to_end_positions);
	
	// 恢复符号表
	total_sym = saved_total_sym;
	
	// 恢复标志
	in_fptr_call = saved_in_fptr_call;
	
	return 1;
}

void parse_local_array_access(int t,int flag)
{
	int i,dim,len;
    int tt;
    int sym_start;
    long const_index;
    int all_const_index;
    
	dim=var[t].param[0];
	sym_start=total_sym;
	const_index=0;
	all_const_index=1;
	for (i=0;i<dim;i++) {
		get_token();
		if (tok.name[0]!='[') {
			if (i==0) {
				TEMP[total_sym].type=LLONG; //数组的地址
				TEMP[total_sym].val=var[t].addr;
				if (var[t].attrib[0]&&(var[t].type0<P_CHAR||!flag)) { //是引用
					if (RamBits>16||(var[t].type0>=P_CHAR&&var[t].type0<=P_LONG)) TEMP[total_sym].type=LVLONG;
					else TEMP[total_sym].type=LVINT;
				}
				total_sym++;		
			} else {
				len=1;
				for (;i<dim;i++) len*=var[t].param[i+1];
				if (var[t].type==LVINT) len*=2;
				else if (var[t].type==LVLONG || var[t].type==LVFLOAT) len*=4;
				if (len==1) {
					;
				} else if (is_n2(len)) {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=is_n2(len);
					total_sym++;
					TEMP[total_sym].type=TK_LSHIFT;
					total_sym++;
				} else {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=len;
					total_sym++;
					TEMP[total_sym].type=TK_MUL;
					total_sym++;
				}
				TEMP[total_sym].type=LOFFSET;
				TEMP[total_sym].val=var[t].addr;
				if (var[t].attrib[0]/*&&(var[t].type0<P_CHAR||!flag)*/) { //是引用
					if (RamBits>16||(var[t].type0>=P_CHAR&&var[t].type0<=P_LONG)) TEMP[total_sym].type=LVLONG;
					else TEMP[total_sym].type=LVINT;
					total_sym++;
					TEMP[total_sym].type=TK_ADD;
				}
				total_sym++;
			}
			put_token();
			return;
		} else {
			int expr_start;
			int idx_const = 0;
			int idx_is_const = 0;
			if (i) {
				if (var[t].param[i+1]==1) {
					;
				} else if (is_n2(var[t].param[i+1])) {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=is_n2(var[t].param[i+1]);
					total_sym++;
					TEMP[total_sym].type=TK_LSHIFT;
					total_sym++;
				} else {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=var[t].param[i+1];
					total_sym++;
					TEMP[total_sym].type=TK_MUL;
					total_sym++;
				}
				expr_start=total_sym;
				expr();
				if (total_sym == expr_start + 1 && TEMP[expr_start].type == CONLONG) {
					idx_const = TEMP[expr_start].val;
					idx_is_const = 1;
				}
				TEMP[total_sym].type=TK_ADD;
				total_sym++;
			}
			else
			{
			    expr_start=total_sym;
			    expr();
			    if (total_sym == expr_start + 1 && TEMP[expr_start].type == CONLONG) {
			    	idx_const = TEMP[expr_start].val;
			    	idx_is_const = 1;
			    }
			}
			if (all_const_index && idx_is_const) {
				if (i) const_index = const_index * var[t].param[i+1] + idx_const;
				else const_index = idx_const;
			} else {
				all_const_index = 0;
			}
			get_token();
			if (tok.name[0]!=']') serror(35,tok.line);
		}
	}
	//debug:修改P_CHAR和P_INT产生的字长不足问题
	tt = var[t].type;
	if (var[t].attrib[0]==0 && var[t].type0>=P_CHAR && var[t].type0<=P_INT)
	{
	    if (tt>=LVCHAR && tt<=LVINT)
	    {
	        tt=LVLONG;
	    }
	}
	if (tt==LVINT) {
		TEMP[total_sym].type=CONLONG;
		TEMP[total_sym].val=1;
		total_sym++;
		TEMP[total_sym].type=TK_LSHIFT;
		total_sym++;
	} else if (tt==LVLONG || tt==LVFLOAT) {
		TEMP[total_sym].type=CONLONG;
		TEMP[total_sym].val=2;
		total_sym++;
		TEMP[total_sym].type=TK_LSHIFT;
		total_sym++;
	}
	if (flag) { //数组元素的地址
		TEMP[total_sym].type=LOFFSET;
		TEMP[total_sym].val=var[t].addr;
		if (var[t].attrib[0]/*&&(var[t].type0<P_CHAR||!flag)*/) { //是引用
			if (RamBits>16||(var[t].type0>=P_CHAR&&var[t].type0<=P_LONG)) TEMP[total_sym].type=LVLONG;
			else TEMP[total_sym].type=LVINT;
			total_sym++;
			TEMP[total_sym].type=TK_ADD;
		}
	} else {
		if (tt>=0x100 && all_const_index && !var[t].attrib[0]) {
			total_sym=sym_start;
			TEMP[total_sym].type=TK_SVAR;
			TEMP[total_sym].val=var[t].addr + const_index * dstruct[tt & 0xff].bytes;
			TEMP[total_sym].name[0]=1;
			memcpy(TEMP[total_sym].name+1,&dstruct[tt & 0xff].bytes,sizeof(int));
			total_sym++;
			return;
		}
		if (tt==LVFLOAT)
			TEMP[total_sym].type=LGFLOAT;
		else
		{
			TEMP[total_sym].type=tt+LGCHAR-LVCHAR;
		}
		TEMP[total_sym].val=var[t].addr;
		if (var[t].attrib[0]/*&&(var[t].type0<P_CHAR||!flag)*/) { //是引用
			if (RamBits>16||(var[t].type0>=P_CHAR&&var[t].type0<=P_LONG)) TEMP[total_sym].type=LVLONG;
			else TEMP[total_sym].type=LVINT;
			total_sym++;
			TEMP[total_sym].type=TK_ADD;
			total_sym++;
			TEMP[total_sym].type=get_ptr(tt);//debug:已测试, 和原始类型修改时互斥, 无碍
			if (TEMP[total_sym].type == GINT || TEMP[total_sym].type == GLONG)
			{
			    TEMP[total_sym].val = 0;
			}
		}
	}
	total_sym++;
}

static int find_var_type = 0;
int near_var_index = 0;
int near_var_type1[32], near_star1[32];//++v用
int near_var_type2 = 0, near_star2 = 0;//v++用, near_star2实际没用上
int first_ptr = 0, is_star = 0;
int _arg_ptr[256] = {0};
#define arg_ptr _arg_ptr[expr_lev & 255]
int expr_lev = 0;
void parse_identifier_expr(int flag)
{
	extern int cur_tok;
	int vid,ext_id;
	if ((vid=find_var((char *)tok.name))==-1) {
		if (flag) serror(7,tok.line); //不能对函数&操作
		if ((vid=sys_func((char *)tok.name))) {
			if (vid==TK_SETGRAPH) 
				have_set_graph=1;
			if (vid==TK_SYSTEM) {
				get_token();
				if (tok.name[0]!='.') serror(27,tok.line);
				get_token();
				if (tok.type!=ID) serror(27,tok.line);
				ext_id=get_system_func((char *)tok.name);
				if (ext_id==-1) serror(27,tok.line);
				val_system_func(ext_id); //os函数
				TEMP[total_sym].type=CONCHAR;
				TEMP[total_sym].val=ext_id;
				total_sym++;
				TEMP[total_sym].type=vid;
				total_sym++;
			} else if (vid==TK_MATH) {
				get_token();
				if (tok.name[0]!='.') serror(27,tok.line);
				get_token();
				if (tok.type!=ID) serror(27,tok.line);
				ext_id=get_math_func((char *)tok.name);
				if (ext_id==-1) serror(27,tok.line);
				val_math_func(ext_id); //math函数
				TEMP[total_sym].type=CONCHAR;
				TEMP[total_sym].val=ext_id;
				total_sym++;
				TEMP[total_sym].type=vid;
				total_sym++;
			} else if (sysvoid[vid-TK_PUTCHAR])
				serror(36,tok.line);
			else {
				sys_val_call(vid); //内部函数
				TEMP[total_sym].type=vid;
				total_sym++;
			}
		} else
			serror(17,tok.line);
	}
	else
	{
	    int is_star2 = 0;
	    int type0= var[vid&0x3fff].type0;
	    get_token();
    	if (tok.name[0]=='[') is_star2 = 1;
    	put_token();
    	//
    	if (flag || (var[vid&0x3fff].param[0]!=0 && var[vid&0x3fff].param[0]<0x100 && is_star2==0))
    	{
    	    if (type0 >= XCHAR && type0 <= XLONG)
    	    {
    	        type0 = type0 - XCHAR + P_CHAR;
    	    }
    	    else if (type0 == XFLOAT)
    	    {
    	        type0 = P_FLOAT;
    	    }
    	}
    	if (type0)
    	{
    	    if (near_var_type1[near_var_index]==0) near_var_type1[near_var_index]=type0; //++v --v用
    	    if (near_var_type2==0) near_var_type2=type0; //v++ v--用
    	    if (first_ptr==0 && is_star==0 && (flag||is_star2==0) && type0>=P_CHAR && type0<=P_FLOAT) first_ptr=type0;
    	    if (arg_ptr==0 && is_star==0 && (flag||is_star2==0) && type0>=P_CHAR && type0<=P_FLOAT) arg_ptr=type0;
    	    if (find_var_type == -1) find_var_type = type0; //*(指针+offset)用
    	}
    	//
	    if (vid<0x4000) {
	    	int is_struct_ptr_scalar = 0;
	    	if (var[vid].type0 & 0x200) {
	    		get_token();
	    		if (tok.name[0]!='[' && tok.name[0]!='.' && tok.name[0]!='-')
	    			is_struct_ptr_scalar = 1;
	    		put_token();
	    	}
	    	// 先检查是否是函数（param[0] >= 0x100）
	    	if (var[vid].param[0]>=0x100) { //外部函数
    			if (flag) serror(7,tok.line); //不能对函数&操作
    			//if (var[vid].type==0) serror(36,tok.line);
    			if (var[vid].type==0)
    			{// void函数
    			    if (user_void_call(vid) == 0)
        			{
            			serror(36,tok.line);
            		}
            		else
            		{
            		    TEMP[total_sym].type=CONLONG;
            			TEMP[total_sym].val=var[vid].addr;
            			total_sym++;
            		}
    			}
    			else
    			{//有值函数
        			if (user_val_call(vid) == 0)
        			{
        			    // 检查是否返回结构体
        			    if (compile_struct_call(vid)) {
        			        // compile_struct_call 已经处理了
        			    } else {
        			        if (first_ptr == 0) first_ptr = var[vid].type;
            			    TEMP[total_sym].type=TK_CALL;
            			    TEMP[total_sym].val=vid;
            			    total_sym++;
            		    }
            		}
            		else
            		{//只有函数名, 当成函数指针值
            		    TEMP[total_sym].type=CONLONG;
            			TEMP[total_sym].val=var[vid].addr;
            			total_sym++;
            		}
            	}
			} else if (is_struct_ptr_scalar) {
				if (flag) {
					TEMP[total_sym].type=CONLONG;
					TEMP[total_sym].val=var[vid].addr;
				} else {
					TEMP[total_sym].type=VLONG;
					TEMP[total_sym].val=var[vid].addr;
				}
				total_sym++;
			} else if (!is_struct_ptr_scalar && (var[vid].type>=0x100 || (var[vid].type0 & 0x200) || (var[vid].type0 & 0x100))) { //结构体
    			parse_global_struct_access(vid,flag);
    		} else if (var[vid].param[0]==0) { //变量
    			if (flag) {
    				TEMP[total_sym].type=CONLONG;
    				TEMP[total_sym].val=var[vid].addr; //变量的地址
    			} else {
    				TEMP[total_sym].type=var[vid].type;
    				TEMP[total_sym].val=var[vid].addr;
    			}
    			total_sym++;
    		} else { //数组
		    			int arr_idx = vid;
		    			int is_fptr_call = 0;  // 0=否, 1=变量索引, 2=常量索引
		    			int const_index = -1;
    		    			
		    			// 检查是否可能是函数指针调用（防止递归）
		    			if (in_fptr_call == 0 && flag == 0 && (var[vid].type0 == P_VOID || var[vid].type0 == P_FUNC)) {
		    				// 预读取来检测模式
		    				get_token();
		    				if (tok.name[0] == '[') {
		    					int bracket_tok_pos = cur_tok - 1;
		    					// 是数组访问
		    					get_token();
    		    					// 检查索引是否是常量
    		    					if (tok.type == ICON) {
    		    						const_index = tok.val;
    		    						get_token();
    		    						if (tok.name[0] == ']') {
    		    							get_token();
    		    							if (tok.name[0] == '(') {
    		    								// 常量索引的函数指针调用
    		    								put_token();  // 回退 '('
    		    								put_token();  // 回退 ']'
    		    								put_token();  // 回退 常量
    		    								put_token();  // 回退 '['
    		    								is_fptr_call = 2;  // 常量索引函数指针调用
    		    							} else {
    		    								put_token();  // 回退非'('的token
    		    								put_token();  // 回退 ']'
    		    								put_token();  // 回退常量
    		    								put_token();  // 回退 '['
    		    							}
    		    						} else {
    		    							put_token();
    		    							put_token();
    		    							put_token();
    		    						}
    		    					} else {
    		    						// 索引不是常量，可能是变量索引
    		    						// 继续检测是否是 `变量](...` 模式
    		    						put_token();  // 回退非ICON的token
    		    						// 现在需要检测是否有 `]` 后跟 `(`
    		    						// 使用 expr() 解析索引表达式，然后检测
						int saved_tok_pos = cur_tok;  // 恢复到 '[' 后的索引表达式起点，供变量索引函数指针调用解析
    		    						// 解析索引表达式直到 `]`
    		    						
    		    						// 简单方法：一直get_token直到找到 `]`，然后看下一个是否是 `(`
    		    						int bracket_depth = 1;
    		    						while (bracket_depth > 0) {
    		    							get_token();
    		    							if (tok.name[0] == '[') bracket_depth++;
    		    							else if (tok.name[0] == ']') bracket_depth--;
    		    						}
    		    						// 现在 tok 是 `]`
    		    						get_token();
    		    						if (tok.name[0] == '(') {
    		    							// 变量索引的函数指针调用！
    		    							put_token();  // 回退 '('
    		    							put_token();  // 回退 ']'
    		    							// 回退到 `[` 后面，需要恢复到开始位置
    		    							// 由于我们没有精确的位置记录，使用 saved_tok_pos
		    							cur_tok = saved_tok_pos;
		    							is_fptr_call = 1;  // 变量索引函数指针调用
		    						} else {
		    							// 不是函数指针调用，恢复
		    							put_token();
		    							put_token();  //  ']'
		    							cur_tok = bracket_tok_pos;
		    						}
    		    					}
    		    				} else {
    		    					put_token();
    		    				}
    		    			}
    		    			
    		    						if (is_fptr_call == 2 && const_index >= 0 && var[arr_idx].fptr_count > 0) {
    		    							// 常量索引函数指针调用
    		    							// 跳过数组访问部分 '[' index ']'
    		    							get_token();  // '['
    		    							get_token();  // index (常量)
    		    							get_token();  // ']'
    		    							
    		    							if(debug_verbose) fprintf(stderr, "[DEBUG]  handle_fptr_call ǰ\n");
    		    							// 直接调用对应函数
    		    							if (handle_fptr_call(arr_idx, const_index)) {
    		    								// 成功处理
    		    								if(debug_verbose) fprintf(stderr, "[DEBUG] handle_fptr_call 返回成功\n");
    		    							} else {
    		    								// 处理失败，报错
    		    								if(debug_verbose) fprintf(stderr, "[DEBUG] handle_fptr_call 返回失败\n");
    		    								serror(76, tok.line);  // 函数指针调用错误
    		    							}
    		    						    						} else if (is_fptr_call == 1 && var[arr_idx].fptr_count > 0) {
    		    						    							// 变量索引函数指针调用
    		    						    							if(debug_verbose) fprintf(stderr, "[DEBUG] 变量索引函数指针调用\n");
    		    						    							if (handle_var_fptr_call(arr_idx)) {
    		    						    								if(debug_verbose) fprintf(stderr, "[DEBUG] handle_var_fptr_call 返回成功\n");
    		    						    							} else {
    		    						    								if(debug_verbose) fprintf(stderr, "[DEBUG] handle_var_fptr_call 返回失败\n");
    		    						    								serror(76, tok.line);  // 函数指针调用错误
    		    						    							}
    		    						    						} else {
    		    						    							// ͨ
    		    						    							parse_global_array_access(vid, flag);
    				}    					}
    				} else {
    					vid&=0x3fff;
    					{
    						int is_struct_ptr_scalar = 0;
    						if (var[vid].type0 & 0x200) {
    							get_token();
    							if (tok.name[0]!='[' && tok.name[0]!='.' && tok.name[0]!='-')
    								is_struct_ptr_scalar = 1;
    							put_token();
    						}
    					if (is_struct_ptr_scalar) {
    						if (flag) {
    							TEMP[total_sym].type=LLONG;
    							TEMP[total_sym].val=var[vid].addr;
    							is_addr_of_local = 1;  // 标记取了局部变量地址
    						} else {
    							TEMP[total_sym].type=LVLONG;
    							TEMP[total_sym].val=var[vid].addr;
    						}
    						total_sym++;
    					} else if (!is_struct_ptr_scalar && (var[vid].type>=0x100 || (var[vid].type0 & 0x200) || (var[vid].type0 & 0x100))) { //结构
    			parse_local_struct_access(vid,flag);
    		} else if (var[vid].param[0]==0) {
    			if (flag) {
    				TEMP[total_sym].type=LLONG;
    				TEMP[total_sym].val=var[vid].addr; //变量的地址
    				is_addr_of_local = 1;  // 标记取了局部变量地址
    				if (var[vid].attrib[0]/*&&(var[vid].type0<P_CHAR||!flag)*/) { //
    					if (RamBits>16||(var[vid].type0>=P_CHAR&&var[vid].type0<=P_LONG)) TEMP[total_sym].type=LVLONG;
    					else TEMP[total_sym].type=LVINT;
    				}
    			} else {
    				TEMP[total_sym].type=var[vid].type;
    				TEMP[total_sym].val=var[vid].addr;
    				if (var[vid].attrib[0]/*&&(var[vid].type0<P_CHAR||!flag)*/) { //
    					if (RamBits>16||(var[vid].type0>=P_CHAR&&var[vid].type0<=P_LONG)) TEMP[total_sym].type=LVLONG;
    					else TEMP[total_sym].type=LVINT;
    					total_sym++;
    					TEMP[total_sym].type=get_ptr(var[vid].type);
    					if (TEMP[total_sym].type == GINT || TEMP[total_sym].type == GLONG)
            			{
            			    TEMP[total_sym].val = 0;
            			}
    				}
    			}
    			total_sym++;
    		} else {
    			// 局部数组，排除函数指针
    			if (check_local_fptr_call(vid, flag)) {
    				// 函数指针已处理
    			} else {
    				parse_local_array_access(vid,flag);
    			}
    					}
    		}
    	}
    }
    if(debug_verbose) fprintf(stderr, "[DEBUG] parse_identifier_expr ˳\n");
}

// 检查局部变量是否是函数指针
int check_local_fptr_call(int var_idx, int flag)
{
	int const_index = -1;
	int is_fptr_call = 0;
	
	if (in_fptr_call != 0) return 0;  // 防止递归
	if (flag != 0) return 0;
	if (var[var_idx].type0 != P_VOID && var[var_idx].type0 != P_FUNC) return 0;
	if (var[var_idx].fptr_count == 0) return 0;
	
	// 预读取来检测模式
	get_token();
	if (tok.name[0] == '[') {
		get_token();
		if (tok.type == ICON) {
			const_index = tok.val;
			get_token();
			if (tok.name[0] == ']') {
				get_token();
				if (tok.name[0] == '(') {
					put_token();
					put_token();
					put_token();
					put_token();
					is_fptr_call = 2;
				} else {
					put_token();
					put_token();
					put_token();
					put_token();
				}
			} else {
				put_token();
				put_token();
				put_token();
			}
		} else {
			put_token();
			put_token();
		}
	} else {
		put_token();
	}
	
	if (is_fptr_call == 2 && const_index >= 0) {
		// 跳过数组访问部分
		get_token();  // '['
		get_token();  // index
		get_token();  // ']'
		
		if (handle_fptr_call(var_idx, const_index)) {
			return 1;
		}
	}
	
	return 0;
}

int r_inc_index = 0, r_inc_pos = 0, r_inc_count = 0;
typedef struct
{
    int type;
    int sym;
    int len;
    int val;
} RINC_T;
RINC_T r_inc[16];



void check_ptr(int arg1, int arg2)
{
    if ((arg1>=P_INT && arg1<=P_FLOAT) || (arg2>=P_INT && arg2<=P_FLOAT))
	{
	    serror(72, tok.line);
	}
}

void parse_unary_primary_expr()
{
	extern int cur_tok;
	int i,paren_count,dim_count,vid,sz;
	int is_read_ptr;
	int last_sym;
	last_sym = total_sym;
	near_var_type2 = 0;
	near_star2 = 0;
lv0x:
	get_token();
	if (tok.type==ICON) { //
		if (tok.name[1])
		{
			TEMP[total_sym].type=CONFLOAT;
			_ff = 1;
		}
		else
			TEMP[total_sym].type=CONLONG;
		TEMP[total_sym].val=tok.val;
		total_sym++;
	} else if (tok.type==STRING) { //字符串常量
		TEMP[total_sym].type=CONSTRING;
		TEMP[total_sym].val=tok.val;
		if (source_encoding == 1) {
			// UTF-8 ת GBK
			char tempStr[256];
			int gbLen = 0;
			memset(tempStr, 0, sizeof(tempStr));
			utf8_to_gb((char *)tok.name, tempStr);
			gbLen = strlen(tempStr);
			TEMP[total_sym].val = gbLen;  // 使用转换后的实际长度
			strcpy(TEMP[total_sym].name, tempStr);
		} else {
			strcpy(TEMP[total_sym].name,(char *)tok.name);
		}
		total_sym++;
	} else if (tok.type==ID) {
		parse_identifier_expr(0);
	} else if (tok.name[0]=='&') {
		get_token();
		if (tok.type==ID) parse_identifier_expr(1);
		else if (tok.name[0]=='*') goto lv0x;
		else serror(5,tok.line);
	} else if (tok.name[0]=='+') {
		goto lv0x;
	} else if (tok.name[0]=='-') {
		parse_unary_primary_expr();
		TEMP[total_sym].type=TK_sub;
		total_sym++;
	} else if (tok.name[0]==INC) {//++vid;
	    int rec_sym = total_sym;
	    near_var_index++;
	    near_star1[near_var_index] = 0;
	    near_var_type1[near_var_index] = 0;
		parse_unary_primary_expr();
		if ((near_var_type1[near_var_index] >= P_INT && near_var_type1[near_var_index] <= P_FLOAT) && near_star1[near_var_index] == 0)
		{
		    memmove(&TEMP[total_sym], &TEMP[rec_sym], sizeof(TEMP[0]) * (total_sym - rec_sym));
		    total_sym += total_sym - rec_sym;
		    TEMP[total_sym].type=CONLONG;
		    TEMP[total_sym].val = near_var_type1[near_var_index] == P_INT ? 2 : 4;
		    total_sym++;
		    TEMP[total_sym].type=TK_ADD;
		    total_sym++;
		    TEMP[total_sym].type=TK_LET;
		    total_sym++;
		}
		else
		{
		    TEMP[total_sym].type=TK_inc;
		    total_sym++;
		}
		near_var_index--;
	} else if (tok.name[0]==DEC) {//--vid;
	    int rec_sym = total_sym;
	    near_var_index++;
	    near_star1[near_var_index] = 0;
	    near_var_type1[near_var_index] = 0;
		parse_unary_primary_expr();
		if ((near_var_type1[near_var_index] >= P_INT && near_var_type1[near_var_index] <= P_FLOAT) && near_star1[near_var_index] == 0)
		{
		    memmove(&TEMP[total_sym], &TEMP[rec_sym], sizeof(TEMP[0]) * (total_sym - rec_sym));
		    total_sym += total_sym - rec_sym;
		    TEMP[total_sym].type=CONLONG;
		    TEMP[total_sym].val = near_var_type1[near_var_index] == P_INT ? 2 : 4;
		    total_sym++;
		    TEMP[total_sym].type=TK_SUB;
		    total_sym++;
		    TEMP[total_sym].type=TK_LET;
		    total_sym++;
		}
		else
		{
		    TEMP[total_sym].type=TK_dec;
		    total_sym++;
		}
		near_var_index--;
	} else if (tok.name[0]=='~') {
		parse_unary_primary_expr();
		TEMP[total_sym].type=TK_not;
		total_sym++;
	} else if (tok.name[0]=='!') {
		parse_unary_primary_expr();
		TEMP[total_sym].type=TK_NOT;
		total_sym++;
	} else if (tok.name[0]=='*') {
	    int tmp;
	    int is_inc = 0;
		//debug:P_INTP_LONG
		is_read_ptr = 1;
		is_star = 1;
		//
		near_star1[near_var_index] = 1;
		near_star2 = 1;
	    get_token();
	    if (tok.name[0]=='(')
	    {
	        is_star = 2;
			goto LABEL_PTR;
	    }
		if (tok.name[0]==INC || tok.name[0]==DEC)
		{
		    is_inc = 1;
		    get_token();
		}
		if ((tmp=find_var((char *)tok.name))!=-1) {
		    tmp &= ~0x4000;
		    tmp = var[tmp].type0;
		}
		put_token();
		if (is_inc) put_token();
		parse_unary_primary_expr();
		if (tmp == P_INT)
		{
		    if (is_lava1)
			{//debug:
			    TEMP[total_sym].type=GINT;
			    TEMP[total_sym].val=0;
			}
			else
			{
			    TEMP[total_sym].type=TK_IPTR;
			}
			total_sym++;
		}
		else if (tmp == P_LONG)
		{
		    if (is_lava1)
			{//debug:
			    TEMP[total_sym].type=GLONG;
			    TEMP[total_sym].val=0;
			}
			else
			{
			    TEMP[total_sym].type=TK_LPTR;
			}
			total_sym++;
		}
		else if (tmp == P_FLOAT)
		{
			TEMP[total_sym].type=TK_FPTR;
			total_sym++;
		}
		else
		{
		    if (tmp != P_CHAR)
		    {
		        if (tmp == 0)
		            swarning(71,tok.line); /* 结构体成员被当成 (char*) 使用! */
		        else
		            swarning(70,tok.line); /* 与 C 不兼容的指针用法! */
		    }
		    TEMP[total_sym].type=TK_PTR;
		    total_sym++;
		}
		is_star = 0;
		/*//ԭ
		parse_unary_primary_expr();
		TEMP[total_sym].type=TK_PTR;
		total_sym++;*/
	} else if (tok.name[0]=='(') {
	    is_read_ptr = 0;
	LABEL_PTR:
		get_token();
		if (tok.type==TYPE) {
			paren_count=tok.name[0];
			if (is_read_ptr)
			{
			    if (paren_count >= P_CHAR && paren_count <= P_FLOAT)
    			{
    			    goto LABEL_PTR_TYPE;
    			}
    		}
    		if (paren_count == P_CHAR) //(addr)
    		{
			    goto LABEL_PTR_TYPE;
			}
			get_token();
			if (tok.name[0]=='*') {//debug:用is_read_ptr屏蔽原本的(int*)等用法读取指针
			LABEL_PTR_TYPE:
			    if (find_var_type == -1)
    			{
    			    find_var_type = paren_count;
    			}
				get_token();
				if (tok.name[0]!=')') serror(6,tok.line);
				if (is_read_ptr == 0)
				{
				    if (paren_count >= XCHAR && paren_count <= XLONG)
				    {// (xxx*)强制类型转换, 变为指针类型
				        paren_count = paren_count - XCHAR + P_CHAR;
				    }
				    else if (paren_count == XFLOAT)
				    {
				        paren_count = P_FLOAT;
				    }
				    if (paren_count >= P_CHAR && paren_count <= P_FLOAT)
				    {
				        if (first_ptr==0) first_ptr=paren_count;
				        if (arg_ptr==0) arg_ptr=paren_count;
				    }
				    goto LABEL_CONVERT_TYPE;
				}
				parse_unary_primary_expr();
				is_read_ptr = 0;
				switch (paren_count) {
				case P_CHAR:
				case XCHAR:
					TEMP[total_sym].type=TK_PTR;
					total_sym++;
					break;
				case P_INT:
				case XINT:
				    if (is_lava1)
				    {//debug:
				        TEMP[total_sym].type=GINT;
					    TEMP[total_sym].val=0;
					}
					else
					{
					    TEMP[total_sym].type=TK_IPTR;
					}
					total_sym++;
					break;
			    case P_LONG:
				case XLONG:
				    if (is_lava1)
				    {//debug:
				        TEMP[total_sym].type=GLONG;
					    TEMP[total_sym].val=0;
				    }
				    else
				    {
					    TEMP[total_sym].type=TK_LPTR;
					}
					total_sym++;
					break;
				case XFLOAT:
					TEMP[total_sym].type=TK_FPTR;
					total_sym++;
					break;
				default:
					serror(63,tok.line);
				}
				is_star = 0;
				return;
			}
			else
			{// != '*'
    			if (find_var_type == -1)
    			{
    			    find_var_type = paren_count;
    			}
    		}
        LABEL_CONVERT_TYPE://只能从is_read_ptr==0的位置跳转过来
			if (tok.name[0]!=')') serror(6,tok.line);
			parse_unary_primary_expr();
			//debug:
			if (is_read_ptr)
			{// #lang C模式下不会被执行到
			    is_read_ptr = 0;
			    if (paren_count != P_CHAR)
		        {
		            swarning(70,tok.line); /* 与 C 不兼容的指针用法! */
		        }
			    TEMP[total_sym].type=TK_PTR;
		        total_sym++;
			}
			else
			switch (paren_count) {
			case XFLOAT:
				TEMP[total_sym].type=T_FLOAT;
				total_sym++;
				break;
			case XLONG:
				TEMP[total_sym].type=T_LONG;
				total_sym++;
				break;
			case XCHAR:
				TEMP[total_sym].type=T_CHAR;
				total_sym++;
				break;
			case XINT:
				TEMP[total_sym].type=T_INT;
				total_sym++;
				break;
			//debug:P_INTP_LONG
			case P_CHAR:
			    TEMP[total_sym].type=T_LONG;
				total_sym++;
				break;
			case P_INT:
			    TEMP[total_sym].type=T_LONG;
				total_sym++;
				break;
			case P_LONG:
			    TEMP[total_sym].type=T_LONG;
				total_sym++;
				break;
			case P_FLOAT:
			    TEMP[total_sym].type=T_LONG;
				total_sym++;
				break;
			default:
				serror(63,tok.line);
			}
			is_star = 0;
			return;
		} else {
		    int saved_tok_pos = cur_tok;
		    TOKEN saved_tok = tok;
		    find_var_type = -1;
			if (tok.name[0]=='*') {
				int deref_vid = -1;
				get_token();
				if (tok.type==ID) {
					deref_vid = find_var((char *)tok.name);
				}
				if (deref_vid != -1) {
					get_token();
					if (tok.name[0]==')') {
						get_token();
						if (tok.name[0]=='.') {
							get_token();
							force_ptr_member_access = 1;
							if (deref_vid < 0x4000)
								parse_global_struct_access(deref_vid,0);
							else
								parse_local_struct_access(deref_vid & 0x3fff,0);
							return;
						}
					}
				}
			}
			cur_tok = saved_tok_pos;
			memcpy(&tok, &saved_tok, sizeof(TOKEN));
			put_token();
			expr();
			get_token();
			//逗号表达式
			while (tok.name[0]==',')
			{
			    first_ptr = 0;
			    TEMP[total_sym++].type=TK_pop;
			    expr();
			    get_token();
			}
			//
			if (tok.name[0]!=')') serror(6,tok.line);
			//debug:
			if (is_read_ptr)
			{
			    is_read_ptr = 0;
			    switch (find_var_type)
			    {
			    case P_INT:
    			    {
    			        /*TEMP[total_sym].type=CONLONG;
    					TEMP[total_sym].val=1;
    					total_sym++;
    					TEMP[total_sym].type=TK_LSHIFT;
    					total_sym++;
    					TEMP[total_sym].type=CONLONG;
    					TEMP[total_sym].val=find_ptr_addr;
    					total_sym++;
    					TEMP[total_sym].type=TK_SUB;
    					total_sym++;
    					//
    			        TEMP[total_sym].type=GINT;
    				    TEMP[total_sym].val=0;
    				    total_sym++;*/
    				}
    				serror(68,tok.line);
			        break;
			    case P_LONG:
    			    {//debug:
    			        /*TEMP[total_sym].type=CONLONG;
    					TEMP[total_sym].val=2;
    					total_sym++;
    					TEMP[total_sym].type=TK_LSHIFT;
    					total_sym++;
    					TEMP[total_sym].type=CONLONG;
    					TEMP[total_sym].val=find_ptr_addr * 2;
    					total_sym++;
    					TEMP[total_sym].type=TK_SUB;
    					total_sym++;
    					//
    			        TEMP[total_sym].type=GLONG;
    				    TEMP[total_sym].val=0;
    				    total_sym++;*/
    			    }
    				serror(68,tok.line);
			        break;
			    case P_FLOAT:
			        serror(68,tok.line);
			        break;
			    default:
			        if (find_var_type != P_CHAR)
    		        {
    		            swarning(70,tok.line); /* 与 C 不兼容的指针用法! */
    		        }
			        TEMP[total_sym].type=TK_PTR;
		            total_sym++;
		        }
			}
			is_star = 0;
			find_var_type = 0;
		}
	} else if (tok.name[0]==SIZEOF) {
		paren_count=0;
		get_token();
		if (tok.name[0]=='(') {
			get_token();
			paren_count++;
		}
		//
    	if (tok.name[0]==STRUCT) {
    		get_token();
    		if (tok.type!=ID) serror(7,tok.line);
    		dim_count=find_struct((char *)tok.name);
    		if (dim_count==-1) serror(53,tok.line);
    		TEMP[total_sym].type=CONLONG;
    		TEMP[total_sym].val=dstruct[dim_count].bytes;
    		total_sym++;
    	} else if (tok.name[0]==XCHAR) {
    		TEMP[total_sym].type=CONLONG;
    		TEMP[total_sym].val=1;
    		total_sym++;
    	} else if (tok.name[0]==XINT) {
    		TEMP[total_sym].type=CONLONG;
    		TEMP[total_sym].val=2;
    		total_sym++;
    	} else if (tok.name[0]==XLONG) {
    		TEMP[total_sym].type=CONLONG;
    		TEMP[total_sym].val=4;
    		total_sym++;
    	} else if (tok.name[0]==XFLOAT) {
    		TEMP[total_sym].type=CONLONG;
    		TEMP[total_sym].val=4;
    		total_sym++;
    	} else if (tok.name[0]>=P_CHAR&&tok.name[0]<=P_VOID) {
    		TEMP[total_sym].type=CONLONG;
    		TEMP[total_sym].val=4;
    		total_sym++;
    	} else if (tok.type==ID) {
    	    int member = 0;
    		vid=find_var((char *)tok.name);
    		if (vid==-1) serror(7,tok.line);
        	vid&=0x3fff;
        	//
        	if (var[vid].type>=0x100)
        	{
        	    get_token();
        	    if (tok.name[0] == '.')
        	    {
        	        member = 1;
        	    }
        	    else if (tok.name[0] == '-')
        	    {
        	        get_token();
        	        if (tok.name[0]=='>')
        		    {
        		        member = 1;
        		    }
        		    else
        		    {
        		        serror(53,tok.line);
        		    }
        	    }
        	    else
        	    {
        	        put_token();
        	    }
        	}
        	//
        	if (member == 0)
        	{
        	    sz=var[vid].bytes;
        	    dim_count=var[vid].param[0];
        	    i = 0;
        	    for (; i < dim_count; i++)
        	    {
        	        get_token();
        	        if (tok.name[0] == '[')
                	{
                	    get_token();
                	    get_token();
                	    if (tok.name[0] != ']') serror(6, tok.line);
                	}
                	else
                	{
                	    put_token();
                	    break;
                	}
        	    }
        	    //printf("warning:%d:%d,%d\n",var[vid].param[0],i, dim_count);//debug:
        	    if (i > 0 && i == dim_count && var[vid].attrib[0] == 1)
        	    {
        	        if (var[vid].type0 == P_CHAR) sz=1; else
        	        if (var[vid].type0 == P_INT) sz=2; else
        	        if (var[vid].type0 == P_LONG) sz=4; else
        	        if (var[vid].type0 == P_FLOAT) sz=4;
        	    }
            	for (; i < dim_count; i++)
                {
            	    sz *= var[vid].param[i+1];
            	}
        	}
        	else
        	{
        	    int cs = var[vid].type&0xff;
        	    get_token();
        	    if (tok.type!=ID) serror(54,tok.line);
        	    member = find_member((char *)tok.name,cs);
        	    if (member == -1)
        	    {// 不存在的结构体成员
        	        serror(54, tok.line);
        	        return;
        	    }
        	    sz=dstruct[cs].member[member].bytes;
        	    dim_count=dstruct[cs].member[member].param[0];
        	    i = 0;
        	    for (; i < dim_count; i++)
        	    {
        	        get_token();
        	        if (tok.name[0] == '[')
                	{
                	    get_token();
                	    get_token();
                	    if (tok.name[0] != ']') serror(6, tok.line);
                	}
                	else
                	{
                	    put_token();
                	    break;
                	}
        	    }
        	    /*if (i > 0 && i == dim_count)
        	    {// 结构体暂时不支持指针数组
        	        if (dstruct[cs].member[member].type0 == P_CHAR) sz=1; else
        	        if (dstruct[cs].member[member].type0 == P_INT) sz=2; else
        	        if (dstruct[cs].member[member].type0 == P_LONG) sz=4; else
        	        if (dstruct[cs].member[member].type0 == P_FLOAT) sz=4;
        	    }*/
            	for (; i < dim_count; i++)
            	{
            	    sz *= dstruct[cs].member[member].param[i+1];
            	}
        	}
        	TEMP[total_sym].type=CONLONG;
        	TEMP[total_sym].val=sz;
        	total_sym++;
    	} else
    		serror(7,tok.line);
        //
    	get_token();
    	if (tok.name[0]=='*')
		{
		    TEMP[total_sym - 1].type=CONLONG;
			TEMP[total_sym - 1].val=4;
		}
		else
		{
		    put_token();
		}
		if (paren_count) {
			get_token();
			if (tok.name[0]!=')') serror(6,tok.line);
		}
	} else {
		serror(7,tok.line);
	}
	get_token();
	if (tok.name[0]==INC) {//vid++
	    int last_type = TEMP[total_sym - 1].type;
	    int need_hack = near_var_type2 >= P_INT && near_var_type2 <= P_FLOAT;
	    if (last_type == GINT || last_type == GLONG || last_type == TK_IPTR || last_type == TK_LPTR || last_type == TK_FPTR)
	    {
	        need_hack = 0;
	    }
		if (need_hack)
		{
		    r_inc[r_inc_index].sym = total_sym;
		    r_inc[r_inc_index].len = total_sym - last_sym;
		    r_inc[r_inc_index].val = near_var_type2 == P_INT ? 2 : 4;
		    r_inc[r_inc_index].type = TK_ADD;
		    r_inc_index++;
		    //
    	    memmove(&TEMP[total_sym], &TEMP[last_sym], sizeof(TEMP[0]) * (total_sym - last_sym));
    	    total_sym += total_sym - last_sym;
    	    TEMP[total_sym].type=CONLONG;
    	    TEMP[total_sym].val = near_var_type2 == P_INT ? 2 : 4;
    	    total_sym++;
    	    TEMP[total_sym].type=TK_ADD;
    	    total_sym++;
    	    TEMP[total_sym].type=TK_LET;
    	    total_sym++;
    	    TEMP[total_sym].type=CONLONG;
    	    TEMP[total_sym].val = near_var_type2 == P_INT ? 2 : 4;
    	    total_sym++;
    	    TEMP[total_sym].type=TK_SUB;
    	    total_sym++;
		}
		else
		{
		    r_inc[r_inc_index].sym = total_sym;
		    r_inc[r_inc_index].len = total_sym - last_sym;
		    r_inc[r_inc_index].val = 1;
		    r_inc[r_inc_index].type = TK_INC;
		    r_inc_index++;
		    //
		    TEMP[total_sym].type=TK_INC;
		    total_sym++;
		}
	} else if (tok.name[0]==DEC) {//vid--
	    int last_type = TEMP[total_sym - 1].type;
	    int need_hack = near_var_type2 >= P_INT && near_var_type2 <= P_FLOAT;
	    if (last_type == GINT || last_type == GLONG || last_type == TK_IPTR || last_type == TK_LPTR || last_type == TK_FPTR)
	    {
	        need_hack = 0;
	    }
		if (need_hack)
		{
		    r_inc[r_inc_index].sym = total_sym;
		    r_inc[r_inc_index].len = total_sym - last_sym;
		    r_inc[r_inc_index].val = near_var_type2 == P_INT ? 2 : 4;
		    r_inc[r_inc_index].type = TK_SUB;
		    r_inc_index++;
		    //
    	    memmove(&TEMP[total_sym], &TEMP[last_sym], sizeof(TEMP[0]) * (total_sym - last_sym));
    	    total_sym += total_sym - last_sym;
    	    TEMP[total_sym].type=CONLONG;
    	    TEMP[total_sym].val = near_var_type2 == P_INT ? 2 : 4;
    	    total_sym++;
    	    TEMP[total_sym].type=TK_SUB;
    	    total_sym++;
    	    TEMP[total_sym].type=TK_LET;
    	    total_sym++;
    	    TEMP[total_sym].type=CONLONG;
    	    TEMP[total_sym].val = near_var_type2 == P_INT ? 2 : 4;
    	    total_sym++;
    	    TEMP[total_sym].type=TK_ADD;
    	    total_sym++;
		}
		else
		{
		    r_inc[r_inc_index].sym = total_sym;
		    r_inc[r_inc_index].len = total_sym - last_sym;
		    r_inc[r_inc_index].val = 1;
		    r_inc[r_inc_index].type = TK_DEC;
		    r_inc_index++;
		    //
		    TEMP[total_sym].type=TK_DEC;
		    total_sym++;
		}
	} else 
		put_token();
}

void parse_multiplicative_expr()
{
    int ptr1;
	char type;
	arg_ptr = 0;
	parse_unary_primary_expr();
	ptr1 = arg_ptr;
lv1x:
	get_token();
	switch (tok.name[0]) {
	case '*':
		type=TK_MUL;
		break;
	case '/':
		type=TK_DIV;
		break;
	case '%':
		type=TK_MOD;
		break;
	default:
		put_token();
		return;
	}
	arg_ptr = 0;
	parse_unary_primary_expr();
	TEMP[total_sym].type=type;
	total_sym++;
	check_ptr(ptr1, arg_ptr);
	goto lv1x;
}

void parse_additive_expr()
{
    int ptr1;
	char type;
	arg_ptr = 0;
	parse_multiplicative_expr();
	ptr1 = arg_ptr;
lv2x:
	get_token();
	switch (tok.name[0]) {
	case '+':
		type=TK_ADD;
		break;
	case '-':
		type=TK_SUB;
		break;
	default:
		put_token();
		return;
	}
	arg_ptr = 0;
	parse_multiplicative_expr();
	TEMP[total_sym].type=type;
	total_sym++;
	check_ptr(ptr1, arg_ptr);
	goto lv2x;
}

void parse_shift_expr()
{
    int ptr1;
	char type;
	arg_ptr = 0;
	parse_additive_expr();
	ptr1 = arg_ptr;
lv3x:
	get_token();
	switch (tok.name[0]) {
	case LSHIFT:
		type=TK_LSHIFT;
		break;
	case RSHIFT:
		type=TK_RSHIFT;
		break;
	default:
		put_token();
		return;
	}
	arg_ptr = 0;
	parse_additive_expr();
	TEMP[total_sym].type=type;
	total_sym++;
	check_ptr(ptr1, arg_ptr);
	goto lv3x;
}

void parse_comparison_expr()
{
	char type;
	parse_shift_expr();
lv4x:
	get_token();
	switch (tok.name[0]) {
	case EQL:
		type=TK_EQL;
		break;
	case NEQ:
		type=TK_NEQ;
		break;
	case LEQ:
		type=TK_LEQ;
		break;
	case GEQ:
		type=TK_GEQ;
		break;
	case '>':
		type=TK_GT;
		break;
	case '<':
		type=TK_LS;
		break;
	default:
		put_token();
		return;
	}
	//
    first_ptr = 0;
	near_star2 = 0;
	near_var_type2 = 0;
    //
	parse_shift_expr();
	TEMP[total_sym].type=type;
	total_sym++;
	goto lv4x;
}

void parse_bitwise_expr()
{
	char type;
	parse_comparison_expr();
lv5x:
	get_token();
	switch (tok.name[0]) {
	case '&':
		type=TK_and;
		break;
	case '|':
		type=TK_or;
		break;
	case '^':
		type=TK_xor;
		break;
	default:
		put_token();
		return;
	}
	parse_comparison_expr();
	TEMP[total_sym].type=type;
	total_sym++;
	goto lv5x;
}

void parse_logical_expr()
{
	char type;
	parse_bitwise_expr();
lv6x:
	get_token();
	switch (tok.name[0]) {
	case AND:
		type=TK_AND;
		break;
	case OR:
		type=TK_OR;
		break;
	default:
		put_token();
		return;
	}
	//
    first_ptr = 0;
	near_star2 = 0;
	near_var_type2 = 0;
    //
	parse_bitwise_expr();
	TEMP[total_sym].type=type;
	total_sym++;
	goto lv6x;
}

void parse_conditional_expr();
void parse_assignment_expr()
{
	char type;
	char flag[256];
	int pos[256];
	int ptr[256];
	int i,j,num;
	int last_type;
	j = 0;
	num=0;
	ptr[0] = 0;
	pos[0] = total_sym;
	flag[0] = 0;
	//
	parse_conditional_expr();
lv7x:
    near_star2 = 0;
    near_var_type2 = 0;
	get_token();
	switch (tok.name[0]) {
	case '=':
		r_inc_count = r_inc_index;
		for (i = r_inc_pos; i < r_inc_count; i++)
    	{
    	    if (r_inc[i].type == TK_INC || r_inc[i].type == TK_DEC)
    	    {// TK_INC或TK_DEC: 类型字长为1的A++或A--
    	        if (tok.name[1])// 只有+=等需要后移hack, 但是原版的++ --有bug, 改为统一后移
    	        {// A++ ?= (B)   A ?= (B)
    	            // 保留A, 删除后面的++
            	    memmove(&TEMP[r_inc[i].sym], &TEMP[r_inc[i].sym + 1], sizeof(TEMP[0]) * (total_sym - r_inc[i].sym - 1));
            	    total_sym -= 1;
            	}
            	else
            	{// A++ = (B)   
            	    r_inc[i].len = 0;
            	}
    	    }
    	    else
    	    {// TK_ADD或TK_SUB: 类型字长为2/4的(A+=2)-2)或(A-=2)+2)
            	// 保留A, 删除后面的A 2 + = 2 -
            	memmove(&TEMP[r_inc[i].sym], &TEMP[r_inc[i].sym + r_inc[i].len + 5], sizeof(TEMP[0]) * (total_sym - r_inc[i].sym - r_inc[i].len - 5));
            	total_sym -= r_inc[i].len + 5;
            }
        }
        r_inc_pos = r_inc_count;
        //
	    //printf(":(LINE=%d):ltype=%02x\n", tok.line, TEMP[total_sym - 1].type);
	    // 如果只是普通赋值, 则指针状态无效
	    last_type = TEMP[total_sym - 1].type;
	    if (last_type == GINT || last_type == GLONG || last_type == TK_IPTR || last_type == TK_LPTR || last_type == TK_FPTR)
	    {
	        first_ptr = 0;
	    }
	    if (tok.name[1])
	    {// A ?(= B) A A (B) ? (=)
	        flag[num] = tok.name[1];
	        memmove(&TEMP[total_sym], &TEMP[pos[j]], sizeof(TEMP[0]) * (total_sym - pos[j]));
	        total_sym += total_sym - pos[j];
	        pos[++j] = total_sym;
	    }
	    else
	    {
	        flag[num] = 0;
	    }
	    ptr[num] = first_ptr;
	    first_ptr = 0;
	    near_star2 = 0;
	    near_var_type2 = 0;
		type=TK_LET;
		break;
	default:
		put_token();
		if (num > 0)
		{
    		for (i=num-1;i>=0;i--)
    		{ //妙 把a=b=c翻译成了后缀表达式a b c = =
    		    int ttype = ptr[i];
    		    //printf(":(line=%d):flag=%02x,type=%d,ptr=%d,ltype=%02x\n", tok.line, flag[i], ttype, first_ptr, TEMP[total_sym - 1].type);
    		    if (flag[i])
    		    {// +=, -=
    		        if (ttype >= P_INT && ttype <= P_FLOAT)
    		        {
    		            if (flag[i] == TK_ADD || flag[i] == TK_SUB)
    		            {
    		                if (first_ptr != 0)
    		                {
    		                    serror(74, tok.line);
    		                }
            		        TEMP[total_sym].type=CONLONG;
            		        TEMP[total_sym].val=ttype == P_INT ? 1 : 2;
            			    total_sym++;
            			    TEMP[total_sym].type=TK_LSHIFT;
            			    total_sym++;
            			}
            			else
            			{
            			    serror(72, tok.line);
            			}
        			}
    		        //
    		        TEMP[total_sym].type=flag[i];
    			    total_sym++;
    		    }
    		    else if (ttype >= P_INT && ttype <= P_FLOAT) 
    		    {// 等号左边是int* long* float*
    		        if (TEMP[total_sym- 1].type == CONLONG && TEMP[total_sym - 1].val == 0)
    		        {// 0NULL
    		        }
    		        else if (ttype != first_ptr)
    		        {
    		            serror(74, tok.line);
    		        }
    		    }
                //
    			TEMP[total_sym].type=type;
    			total_sym++;
    		}
    	}
    	if (tok.name[0]==';'  || tok.name[0]==':' /*|| tok.name[0]==','*/ || tok.name[0]== '{' || tok.name[0]== '}' || (expr_lev == 1 && tok.name[0]== ')'))
    	{
    	    first_ptr = 0;
    	}
    	//
    	if (tok.name[0]==';'  || tok.name[0]==':' || tok.name[0]==',' || tok.name[0]== '{' || tok.name[0]== '}' || (expr_lev == 1 && tok.name[0]== ')'))
    	{
        	for (i = 0; i < r_inc_count; i++)
    		{
    		    if (r_inc[i].type == TK_INC || r_inc[i].type == TK_DEC)
    		    {
    		        if (r_inc[i].len > 0)
    		        {
        		        // 复制A, 到当前位置
            		    memmove(&TEMP[total_sym], &TEMP[r_inc[i].sym - r_inc[i].len], sizeof(TEMP[0]) * r_inc[i].len);
                		total_sym += r_inc[i].len;
                		//
                		TEMP[total_sym].type=r_inc[i].type;
    		            total_sym++;
    		            //
    		            TEMP[total_sym].type=TK_pop;
            	        total_sym++;
    		        }
    		    }
    		    else
    		    {
        		    // 复制A, 到当前位置
        		    memmove(&TEMP[total_sym], &TEMP[r_inc[i].sym - r_inc[i].len], sizeof(TEMP[0]) * r_inc[i].len);
            		total_sym += r_inc[i].len;
            		// 复制A, 到当前位置
        		    memmove(&TEMP[total_sym], &TEMP[r_inc[i].sym - r_inc[i].len], sizeof(TEMP[0]) * r_inc[i].len);
            		total_sym += r_inc[i].len;
            		//
            		TEMP[total_sym].type=CONLONG;
            		TEMP[total_sym].val = r_inc[i].val;
            		total_sym++;
            		TEMP[total_sym].type=r_inc[i].type;
            		total_sym++;
            		TEMP[total_sym].type=TK_LET;
            		total_sym++;
            		//
            		TEMP[total_sym].type=TK_pop;
            	    total_sym++;
            	}
    		}
    		r_inc_pos = 0;
    		r_inc_count = 0;
    		r_inc_index = 0;//debug:, ޸*p++ = *q++
    	}
    	//r_inc_index = 0; //debug:ƶ
    	//
		pos[j] = total_sym;
		return;
	}
	parse_conditional_expr();
	num++;
	goto lv7x;
}

int que_jmp[10] = {0};
int que_jmpe[10] = {0};
int que_level = 0;
void parse_conditional_expr()
{
    parse_logical_expr();
	get_token();
	while (tok.name[0] == '?')
	{
	    first_ptr = 0;
    	near_star2 = 0;
    	near_var_type2 = 0;
	    TEMP[total_sym++].type=TK_JMPE;
	    expr();
	    get_token();
	    if (tok.name[0] != ':')
	    {
	        serror(84,tok.line);
	    }
	    TEMP[total_sym++].type=TK_JMP;
	    expr();
	    TEMP[total_sym++].type=TK_JMPN;
	    get_token();
	}
	put_token();
	return;
}

void expr()
{
    is_addr_of_local = 0;  // 重置局部变量地址标记
    expr_lev++;
	parse_assignment_expr();
	expr_lev--;
	//check_question();   //检测是为为?:三元表达式
}

void delete_sym(int x)
{
	int i;
	for (i=x+1;i<total_sym;i++) {
		memcpy(&TEMP[i-1],&TEMP[i],sizeof(SYMBOL));
	}
	total_sym--;
}

void simplify_expr()
{
	int i,t;
	for (;;) {
		for (i=0;i<total_sym;i++) {
			t=0;
			switch (TEMP[i].type) {
			case TK_NOP:
				delete_sym(i);
				t=1;
				break;
			case GCHAR:
			case GINT:
			case GLONG:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i].val+=TEMP[i-1].val;
					TEMP[i].type-=GCHAR-VCHAR;
					delete_sym(i-1);
					t=1;
				}
				//debug:Ż
				//debug:ŻLVLONG
				else if (USE_YH && TEMP[i-1].type==TK_ADD && (TEMP[i-2].type==LVLONG || TEMP[i-2].type==VLONG) && TEMP[i-3].type<=CONLONG) {
				    int tmp = TEMP[i].val + TEMP[i-3].val;
				    if ((tmp >= -32768 && tmp <=32767) || RamBits > 16)
				    {
        			    TEMP[i].val = tmp;
        				delete_sym(i-3);
        				delete_sym(i-2);
        				t=1;
        			}
				}
				//debug:添加优化结构体指针
				else if (USE_YH && TEMP[i-1].type==TK_ADD && (TEMP[i-2].type==LVINT || TEMP[i-2].type==VINT) && TEMP[i-3].type<=CONLONG) {
				    int tmp = TEMP[i].val + TEMP[i-3].val;
				    if ((tmp >= -32768 && tmp <=32767) || RamBits > 16)
				    {
    					TEMP[i].val = tmp;
    					delete_sym(i-3);
    					delete_sym(i-2);
    					t=1;
    				}
				}
				//debug:添加优化结构体数组
				else if (USE_YH && TEMP[i-1].type==TK_QADD) {
				    int tmp = TEMP[i].val + TEMP[i-1].val;
				    if ((tmp >= -32768 && tmp <=32767) || RamBits > 16)
				    {
    					TEMP[i].val = tmp;
    					delete_sym(i-1);
    					t=1;
    				}
				}
				break;
			case TK_AX:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i].val+=TEMP[i-1].val;
					TEMP[i].type=CONLONG;
					delete_sym(i-1);
					t=1;
				}
				break;
			case ACHAR:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i].val+=TEMP[i-1].val;
					if (RamBits>16)
						TEMP[i].val=(TEMP[i].val&0xffffff)|0x1000000;
					else
						TEMP[i].val=(TEMP[i].val&0xffff)|0x10000;
					TEMP[i].type=CONLONG;
					delete_sym(i-1);
					t=1;
				}
				break;
			case AINT:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i].val+=TEMP[i-1].val;
					if (RamBits>16)
						TEMP[i].val=(TEMP[i].val&0xffffff)|0x2000000;
					else
						TEMP[i].val=(TEMP[i].val&0xffff)|0x20000;
					TEMP[i].type=CONLONG;
					delete_sym(i-1);
					t=1;
				}
				//debug:添加优化结构体指针
				else if (USE_YH && TEMP[i-1].type==TK_ADD && (TEMP[i-2].type==LVINT || TEMP[i-2].type==VINT) && TEMP[i-3].type<=CONLONG) {
				    int tmp = TEMP[i].val + TEMP[i-3].val;
				    if ((tmp >= -32768 && tmp <=32767) || RamBits > 16)
				    {
    					TEMP[i].val = tmp;
    					delete_sym(i-3);
    					delete_sym(i-2);
    					t=1;
    				}
				}
				//debug:添加优化结构体数组
				else if (USE_YH && TEMP[i-1].type==TK_QADD) {
				    int tmp = TEMP[i].val + TEMP[i-1].val;
				    if ((tmp >= -32768 && tmp <=32767) || RamBits > 16)
				    {
    					TEMP[i].val = tmp;
    					delete_sym(i-1);
    					t=1;
    				}
				}
				break;
			case ALONG:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i].val+=TEMP[i-1].val;
					if (RamBits>16)
						TEMP[i].val=(TEMP[i].val&0xffffff)|0x4000000;
					else
						TEMP[i].val=(TEMP[i].val&0xffff)|0x40000;
					TEMP[i].type=CONLONG;
					delete_sym(i-1);
					t=1;
				}
				//debug:添加优化结构体指针
				else if (USE_YH && TEMP[i-1].type==TK_ADD && (TEMP[i-2].type==LVINT || TEMP[i-2].type==VINT) && TEMP[i-3].type<=CONLONG) {
				    int tmp = TEMP[i].val + TEMP[i-3].val;
				    if ((tmp >= -32768 && tmp <=32767) || RamBits > 16)
				    {
    					TEMP[i].val = tmp;
    					delete_sym(i-3);
    					delete_sym(i-2);
    					t=1;
    				}
				}
				//debug:添加优化结构体数组
				else if (USE_YH && TEMP[i-1].type==TK_QADD) {
				    int tmp = TEMP[i].val + TEMP[i-1].val;
				    if ((tmp >= -32768 && tmp <=32767) || RamBits > 16)
				    {
    					TEMP[i].val = tmp;
    					delete_sym(i-1);
    					t=1;
    				}
				}
				break;
			case LGCHAR:
			case LGINT:
			case LGLONG:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i].val+=TEMP[i-1].val;
					TEMP[i].type-=LGCHAR-LVCHAR;
					delete_sym(i-1);
					t=1;
				}
				break;
			case LACHAR:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i].val+=TEMP[i-1].val;
					if (RamBits>16)
						TEMP[i].val=(TEMP[i].val&0xffffff)|0x81000000;
					else
						TEMP[i].val=(TEMP[i].val&0xffff)|0x810000;
					TEMP[i].type=CONLONG;
					delete_sym(i-1);
					t=1;
				}
				break;
			case LAINT:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i].val+=TEMP[i-1].val;
					if (RamBits>16)
						TEMP[i].val=(TEMP[i].val&0xffffff)|0x82000000;
					else
						TEMP[i].val=(TEMP[i].val&0xffff)|0x820000;
					TEMP[i].type=CONLONG;
					delete_sym(i-1);
					t=1;
				}
				//debug:添加优化结构体指针
				else if (USE_YH && TEMP[i-1].type==TK_ADD && (TEMP[i-2].type==LVINT || TEMP[i-2].type==VINT) && TEMP[i-3].type<=CONLONG) {
				    int tmp = TEMP[i].val + TEMP[i-3].val;
				    if ((tmp >= -32768 && tmp <=32767) || RamBits > 16)
				    {
    					TEMP[i].val = tmp;
    					delete_sym(i-3);
    					delete_sym(i-2);
    					t=1;
    				}
				}
				//debug:添加优化结构体数组
				else if (USE_YH && TEMP[i-1].type==TK_QADD) {
				    int tmp = TEMP[i].val + TEMP[i-1].val;
				    if ((tmp >= -32768 && tmp <=32767) || RamBits > 16)
				    {
    					TEMP[i].val = tmp;
    					delete_sym(i-1);
    					t=1;
    				}
				}
				break;
			case LALONG:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i].val+=TEMP[i-1].val;
					if (RamBits>16)
						TEMP[i].val=(TEMP[i].val&0xffffff)|0x84000000;
					else
						TEMP[i].val=(TEMP[i].val&0xffff)|0x840000;
					TEMP[i].type=CONLONG;
					delete_sym(i-1);
					t=1;
				}
				//debug:添加优化结构体指针
				else if (USE_YH && TEMP[i-1].type==TK_ADD && (TEMP[i-2].type==LVINT || TEMP[i-2].type==VINT) && TEMP[i-3].type<=CONLONG) {
				    int tmp = TEMP[i].val + TEMP[i-3].val;
				    if ((tmp >= -32768 && tmp <=32767) || RamBits > 16)
				    {
    					TEMP[i].val = tmp;
    					delete_sym(i-3);
    					delete_sym(i-2);
    					t=1;
    				}
				}
				//debug:添加优化结构体数组
				else if (USE_YH && TEMP[i-1].type==TK_QADD) {
				    int tmp = TEMP[i].val + TEMP[i-1].val;
				    if ((tmp >= -32768 && tmp <=32767) || RamBits > 16)
				    {
    					TEMP[i].val = tmp;
    					delete_sym(i-1);
    					t=1;
    				}
				}
				break;
			case TK_LSHIFT:
				if (TEMP[i-1].type<=CONLONG && TEMP[i-2].type<=CONLONG) {
					TEMP[i-2].val<<=TEMP[i-1].val;
					delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				break;
			case OFFSET:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i-1].val+=TEMP[i].val;
					delete_sym(i);
					t=1;
				}
				break;
			case LOFFSET:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i-1].val+=TEMP[i].val;
					TEMP[i-1].type=LLONG;
					delete_sym(i);
					t=1;
				}
				break;
			case TK_sub:
				if (TEMP[i-1].type<=CONLONG) {
					TEMP[i-1].val=0-TEMP[i-1].val;
					delete_sym(i);
					t=1;
				}
				break;
			case TK_ADD:
				if (TEMP[i-1].type<=CONLONG && TEMP[i-2].type<=CONLONG) {
					TEMP[i-2].val+=TEMP[i-1].val;
					delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				//debug:ŻLLONG
				else if (USE_YH && TEMP[i-1].type<=CONLONG && TEMP[i-2].type==LLONG) {
					TEMP[i-2].val+=TEMP[i-1].val;
					delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				break;
			case TK_SUB:
				if (TEMP[i-1].type<=CONLONG && TEMP[i-2].type<=CONLONG) {
					TEMP[i-2].val-=TEMP[i-1].val;
					delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				//debug:ŻLLONG
				else if (USE_YH && TEMP[i-1].type<=CONLONG && TEMP[i-2].type==LLONG) {
					TEMP[i-2].val-=TEMP[i-1].val;
					delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				break;
		    //debug:ŻQADD
			case TK_QADD:
			    if (USE_YH && TEMP[i-1].type==TK_QADD) {
			        int tmp = TEMP[i].val + TEMP[i-1].val;
			        if (tmp >= -32768 && tmp <= 32767)
			        {
					    TEMP[i].val+=TEMP[i-1].val;
					    delete_sym(i-1);
					    t=1;
					}
				}
				else if (USE_YH && TEMP[i-1].type==TK_QSUB) {
				    int tmp = TEMP[i].val - TEMP[i-1].val;
				    if (tmp >= -32768 && tmp <= 32767)
			        {
					    TEMP[i].val-=TEMP[i-1].val;
					    delete_sym(i-1);
					    t=1;
					}
				}
				else if (USE_YH && TEMP[i].val == 0)
				{
				    delete_sym(i);
					t=1;
				}
			    break;
			//debug:ŻQSUB
			case TK_QSUB:
			    if (USE_YH && TEMP[i-1].type==TK_QADD) {
			        int tmp = TEMP[i-1].val - TEMP[i].val;
			        if (tmp >= -32768 && tmp <= 32767)
			        {
					    TEMP[i-1].val-=TEMP[i].val;
					    delete_sym(i);
					    t=1;
					}
				}
				else if (USE_YH && TEMP[i-1].type==TK_QSUB) {
				    int tmp = TEMP[i-1].val + TEMP[i].val;
			        if (tmp >= -32768 && tmp <= 32767)
			        {
					    TEMP[i-1].val+=TEMP[i].val;
					    delete_sym(i);
					    t=1;
					}
				}
				else if (USE_YH && TEMP[i].val == 0)
				{
				    delete_sym(i);
					t=1;
				}
			    break;
			//debug:ŻQMUL
			case TK_QMUL:
			    if (USE_YH && TEMP[i-1].type==TK_QMUL) {
			        int tmp = TEMP[i-1].val * TEMP[i].val;
			        if (tmp >= -32768 && tmp <= 32767)
			        {
					    TEMP[i-1].val*=TEMP[i].val;
					    delete_sym(i);
					    t=1;
					}
				}
				else if (USE_YH && TEMP[i].val == 1)
				{
					 delete_sym(i);
					 t=1;
				}
			    break;
			//debug:ŻQDIV
			case TK_QDIV:
			    if (USE_YH && TEMP[i].val == 0)
			    {
			        serror(11, tok.line);
			    }
			    else if (USE_YH && TEMP[i].val == 1)
				{
					 delete_sym(i);
					 t=1;
				}
				else if (USE_YH && TEMP[i-1].type==TK_QMUL)
				{// *a /b
				    int tmp;
				    if (TEMP[i-1].val >= TEMP[i].val)
				    {// a >= b
				        tmp = TEMP[i-1].val / TEMP[i].val;
				        if (TEMP[i-1].val == TEMP[i].val * tmp && tmp >= -32768 && tmp <= 32767)
				        {
				            TEMP[i-1].val = tmp;
				            delete_sym(i);
    					    t=1;
				        }
				    }
			        else
			        {// a < b
			            tmp = TEMP[i].val / TEMP[i-1].val;
    			        if (TEMP[i].val == TEMP[i-1].val * tmp && tmp >= -32768 && tmp <= 32767)
    			        {
    					    TEMP[i].val = tmp;
    					    delete_sym(i-1);
    					    t=1;
    					}
    				}
				}
				else if (USE_YH && TEMP[i-1].type==TK_QDIV)
				{// /a /b
				    int tmp = TEMP[i-1].val * TEMP[i].val;
				    if (tmp >= -32768 && tmp <= 32767)
				    {
				        TEMP[i-1].val = tmp;
				        delete_sym(i);
    				    t=1;
				    }
				}
			    break;
			case TK_MUL:
				if (TEMP[i-1].type<=CONLONG && TEMP[i-2].type<=CONLONG) {
					TEMP[i-2].val*=TEMP[i-1].val;
					delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				//debug:Ż*0
				else if (USE_YH && (TEMP[i-1].type<=VLONG || (TEMP[i-1].type>=LVCHAR && TEMP[i-1].type<=LVLONG))
				    && TEMP[i-2].type<=CONLONG && TEMP[i-2].val==0)
				{
				    delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				else if (USE_YH && (TEMP[i-2].type<=VLONG || (TEMP[i-2].type>=LVCHAR && TEMP[i-2].type<=LVLONG))
				    && TEMP[i-1].type<=CONLONG && TEMP[i-1].val==0)
				{
				    TEMP[i-2].type = CONLONG;
				    TEMP[i-2].val = 0;
				    delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				break;
			case TK_DIV:
				if (TEMP[i-1].type<=CONLONG && TEMP[i-2].type<=CONLONG) {
				    if (TEMP[i-1].val==0) serror(11, tok.line);
					TEMP[i-2].val/=TEMP[i-1].val;
					delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				//debug:Ż0/
				else if (USE_YH && (TEMP[i-1].type<=VLONG || (TEMP[i-1].type>=LVCHAR && TEMP[i-1].type<=LVLONG))
				    && TEMP[i-2].type<=CONLONG && TEMP[i-2].val==0)
				{
				    delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				break;
			case TK_MOD:
				if (TEMP[i-1].type<=CONLONG && TEMP[i-2].type<=CONLONG) {
				    if (TEMP[i-1].val==0) serror(11, tok.line);
					TEMP[i-2].val%=TEMP[i-1].val;
					delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				//debug:Ż0%
				else if (USE_YH && (TEMP[i-1].type<=VLONG || (TEMP[i-1].type>=LVCHAR && TEMP[i-1].type<=LVLONG))
				    && TEMP[i-2].type<=CONLONG && TEMP[i-2].val==0)
				{
				    delete_sym(i-1);
					delete_sym(i-1);
					t=1;
				}
				break;
			}
			if (t) {
				i=0;
				break;
			}
		}
		if (i) break;
	}
}

void optimize_add()
{
	int i,t;
	for (;;) {
		for (i=0;i<total_sym;i++) {
			t=0;
			switch (TEMP[i].type) {
			case TK_ADD:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
						TEMP[i-1].type=TK_QADD;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_SUB:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
						TEMP[i-1].type=TK_QSUB;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_MUL:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
						TEMP[i-1].type=TK_QMUL;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_DIV:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
					    if (TEMP[i-1].val==0) serror(11, tok.line);
						TEMP[i-1].type=TK_QDIV;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_MOD:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
					    if (TEMP[i-1].val==0) serror(11, tok.line);
						TEMP[i-1].type=TK_QMOD;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_LSHIFT:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
						TEMP[i-1].type=TK_QLSHIFT;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_RSHIFT:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
						TEMP[i-1].type=TK_QRSHIFT;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_EQL:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
						TEMP[i-1].type=TK_QEQU;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_NEQ:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
						TEMP[i-1].type=TK_QNEQ;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_GT:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
						TEMP[i-1].type=TK_QGREAT;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_LS:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
						TEMP[i-1].type=TK_QLESS;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_GEQ:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
						TEMP[i-1].type=TK_QGE;
						delete_sym(i);
						t=1;
					}
				}
				break;
			case TK_LEQ:
				if (TEMP[i-1].type<=CONLONG) {
					if (TEMP[i-1].val<32768 && TEMP[i-1].val>=-32768) {
						TEMP[i-1].type=TK_QLE;
						delete_sym(i);
						t=1;
					}
				}
				break;
			}
			if (t) {
				i=0;
				break;
			}
		}
		if (i) break;
	}
}

void generate_let()
{
	int id[64];
	int i,stack_top,tmp_val;
	int op_type;
	int rhs;

	stack_top=0;
	for (i=0;i<64;i++) id[i]=-1;
	for (i=0;i<total_sym;i++) {
		switch (op_type = TEMP[i].type) {
		case TK_PASS:
			stack_top--;
			break;
		case TK_IcF:
		case TK_FcI:
		case TK_LcC:
		case TK_LcI:
		case TK_f0:
			break;
		case CONCHAR:
		case CONINT:
		case CONLONG:
		case LLONG:
			id[stack_top++]=-1;
			if (stack_top>=64) serror(10,tok.line);
			break;
		case VCHAR:
		case VINT:
		case VLONG:
		case LVCHAR:
		case LVINT:
		case LVLONG:
		case TK_SVAR:		// 局部结构体变量
		case TK_LGSVAR:		// 全局结构体变量
		case TK_SCALL:		// 返回结构体的函数调用
			id[stack_top++]=i;
			if (stack_top>=64) serror(10,tok.line);
			break;
		case GCHAR:
		case GINT:
		case GLONG:
		case LGCHAR:
		case LGINT:
		case LGLONG:
			id[stack_top-1]=i+1000;
			break;
		case CONSTRING:
			id[stack_top++]=i+3000;
			if (stack_top>=64) serror(10,tok.line);
			break;
		case TK_sub:
		case TK_subf:
		case TK_not:
		case TK_NOT:
		case OFFSET:
		case LOFFSET:
			if (id[stack_top-1]>=3000) serror(38,tok.line);
			id[stack_top-1]=-1;
			break;
		case TK_CALL:
			tmp_val=TEMP[i].val;
			if (RamBits==16)
				stack_top-=var[tmp_val].param[0]&0xff;
			id[stack_top++]=-1;
			if (stack_top>=64) serror(10,tok.line);
			break;
		case TK_PTR:
			if (id[stack_top-1]>=3000) serror(38,tok.line);
			id[stack_top-1]=i+2000;
			break;
		case TK_IPTR:
			if (id[stack_top-1]>=3000) serror(38,tok.line);
			id[stack_top-1]=i+2300;
			break;
		case TK_LPTR:
			if (id[stack_top-1]>=3000) serror(38,tok.line);
			id[stack_top-1]=i+2600;
			break;
		case TK_inc:
		case TK_dec:
		case TK_INC:
		case TK_DEC:
			tmp_val=id[stack_top-1];
			if (tmp_val<0) serror(44,tok.line);
			if (tmp_val<1000) {
				if (RamBits>16) {
					switch (TEMP[tmp_val].type) {
					case VCHAR:
						TEMP[i].val=1;
						break;
					case VINT:
						TEMP[i].val=2;
						break;
					case VLONG:
						TEMP[i].val=0;
						break;
					case LVCHAR:
						TEMP[i].val=0x81;
						break;
					case LVINT:
						TEMP[i].val=0x82;
						break;
					case LVLONG:
						TEMP[i].val=0x80;
						break;
					default:
						serror(44,tok.line);
					}
					switch (TEMP[i].type) {
					case TK_inc:
						TEMP[i].val|=0;
						break;
					case TK_dec:
						TEMP[i].val|=0x20;
						break;
					case TK_INC:
						TEMP[i].val|=0x40;
						break;
					case TK_DEC:
						TEMP[i].val|=0x60;
						break;
					}
					TEMP[i].type=TK_IDX;
				} else {
					switch (TEMP[tmp_val].type) {
					case VCHAR:
						TEMP[tmp_val].val|=0x10000;
						break;
					case VINT:
						TEMP[tmp_val].val|=0x20000;
						break;
					case VLONG:
						TEMP[tmp_val].val|=0x40000;
						break;
					case LVCHAR:
						TEMP[tmp_val].val|=0x810000;
						break;
					case LVINT:
						TEMP[tmp_val].val|=0x820000;
						break;
					case LVLONG:
						TEMP[tmp_val].val|=0x840000;
						break;
					default:
						serror(44,tok.line);
					}
				}
				TEMP[tmp_val].type=CONLONG;
			} else if (tmp_val<2000) {
				tmp_val-=1000;
				if (RamBits>16) {
					switch (TEMP[tmp_val].type) {
					case GCHAR:
						TEMP[i].val=1;
						break;
					case GINT:
						TEMP[i].val=2;
						break;
					case GLONG:
						TEMP[i].val=0;
						break;
					case LGCHAR:
						TEMP[i].val=0x81;
						break;
					case LGINT:
						TEMP[i].val=0x82;
						break;
					case LGLONG:
						TEMP[i].val=0x80;
						break;
					}
					switch (TEMP[i].type) {
					case TK_inc:
						TEMP[i].val|=0;
						break;
					case TK_dec:
						TEMP[i].val|=0x20;
						break;
					case TK_INC:
						TEMP[i].val|=0x40;
						break;
					case TK_DEC:
						TEMP[i].val|=0x60;
						break;
					}
					TEMP[i].type=TK_IDX;
					TEMP[tmp_val].type=TK_AX;
				} else {
					switch (TEMP[tmp_val].type) {
					case GCHAR:
						TEMP[tmp_val].type=ACHAR;
						break;
					case GINT:
						TEMP[tmp_val].type=AINT;
						break;
					case GLONG:
						TEMP[tmp_val].type=ALONG;
						break;
					case LGCHAR:
						TEMP[tmp_val].type=LACHAR;
						break;
					case LGINT:
						TEMP[tmp_val].type=LAINT;
						break;
					case LGLONG:
						TEMP[tmp_val].type=LALONG;
						break;
					}
				}
			} else if (tmp_val<3000) {
				if (RamBits>16) {
					if (tmp_val<2300) {
						tmp_val-=2000;
						TEMP[i].val=1; //强制为字符地址
					} else if (tmp_val<2600) {
						tmp_val-=2300;
						TEMP[i].val=2; //强制为int地址
					} else {
						tmp_val-=2600;
						TEMP[i].val=0; //强制为long地址
					}
					switch (TEMP[i].type) {
					case TK_inc:
						TEMP[i].val|=0;
						break;
					case TK_dec:
						TEMP[i].val|=0x20;
						break;
					case TK_INC:
						TEMP[i].val|=0x40;
						break;
					case TK_DEC:
						TEMP[i].val|=0x60;
						break;
					}
					TEMP[i].type=TK_IDX;
					TEMP[tmp_val].type=TK_NOP;
				} else {
					if (tmp_val<2300) {
						tmp_val-=2000;
						TEMP[tmp_val].type=TK_CPTR; //强制为字符地址
					} else if (tmp_val<2600) {
						tmp_val-=2300;
						TEMP[tmp_val].type=TK_CIPTR; //强制为int地址
					} else {
						tmp_val-=2600;
						TEMP[tmp_val].type=TK_CLPTR; //强制为long地址
					}
				}
			} else
				serror(8,tok.line);
			break;
	    case TK_pop:
	        stack_top--;
	        break;
		case TK_LET:
			stack_top--;
			rhs=id[stack_top];
			tmp_val=id[stack_top-1];
			id[stack_top-1]=-1;
			if (debug_verbose) printf("[DEBUG] TK_LET: tmp_val=%d, rhs=%d\n", tmp_val, rhs);
			if (tmp_val<0)
				serror(8,tok.line);
			if (tmp_val>=0 && tmp_val<1000 && debug_verbose) {
				printf("[DEBUG] TEMP[tmp_val].type=%d (TK_SVAR=%d, TK_LGSVAR=%d, TK_SCALL=%d)\n",
					TEMP[tmp_val].type, TK_SVAR, TK_LGSVAR, TK_SCALL);
			}
			// 检查是否是结构体变量赋值
			if (tmp_val<1000 && (TEMP[tmp_val].type == TK_SVAR || TEMP[tmp_val].type == TK_LGSVAR)) {
				// 结构体整体赋值：改写为 memcpy(dst, src, size)
				// MEMCPY 参数顺序：pop size -> pop src -> pop dst
				// 栈（从底到顶）：dst, src, size
				int struct_size, struct_addr, src_addr;
				int lhs_is_local = 0;
				int rhs_is_local = 0;
				int lhs_var_idx, rhs_var_idx;
				
				// 获取 lhs（目标）信息
				if ((unsigned char)TEMP[tmp_val].name[0] == 1) {
					// name[0]==1 表示直接存储了地址和大小
					memcpy(&struct_size, TEMP[tmp_val].name + 1, sizeof(int));
					struct_addr = TEMP[tmp_val].val;
					lhs_var_idx = -1;
					// 检查地址范围判断是否是局部变量
					// 局部变量地址通常在 0-0x4000 范围内（相对于 local_bp）
					// 全局变量地址在 VAR_START_ADDR 以上
					if (struct_addr < VAR_START_ADDR) {
						lhs_is_local = 1;
					}
				} else {
					// 否则 val 存储的是变量索引 var_id
					lhs_var_idx = TEMP[tmp_val].val;
					struct_size = var[lhs_var_idx].bytes;
					struct_addr = var[lhs_var_idx].addr;
					// 检查是否是局部变量（func_id != 0 表示局部变量）
					if (lhs_var_idx < 0x4000 && var[lhs_var_idx].func_id != 0) lhs_is_local = 1;
				}
				
				// 获取 rhs（源）信息
				if (rhs < 0 || rhs >= 1000 || (TEMP[rhs].type != TK_SVAR && TEMP[rhs].type != TK_LGSVAR && TEMP[rhs].type != TK_SCALL))
					serror(8,tok.line);
				if (TEMP[rhs].type == TK_SCALL) {
					// 函数返回结构体
					src_addr = TEMP[rhs].val;
					rhs_is_local = 1;
					rhs_var_idx = -1;
				} else if ((unsigned char)TEMP[rhs].name[0] == 1) {
					// name[0]==1 表示直接存储了地址和大小
					src_addr = TEMP[rhs].val;
					rhs_var_idx = -1;
					// 检查地址范围判断是否是局部变量
					if (src_addr < VAR_START_ADDR) {
						rhs_is_local = 1;
					}
				} else {
					// 否则 val 存储的是变量索引 var_id
					rhs_var_idx = TEMP[rhs].val;
					src_addr = var[rhs_var_idx].addr;
					// 检查是否是局部变量
					if (rhs_var_idx < 0x4000 && var[rhs_var_idx].func_id != 0) rhs_is_local = 1;
				}
				
				// 生成 dst 地址（局部用 LLONG，全局用 CONLONG）
				if (lhs_is_local) {
					TEMP[tmp_val].type = LLONG;
				} else {
					TEMP[tmp_val].type = CONLONG;
				}
				TEMP[tmp_val].val = struct_addr;
				
				// 生成 src 地址
				if (rhs_is_local) {
					TEMP[rhs].type = LLONG;
				} else {
					TEMP[rhs].type = CONLONG;
				}
				TEMP[rhs].val = src_addr;
				
				//  size
				emit_symbol(i, CONLONG);
				TEMP[i].val = struct_size;
				
				//  MEMCPY
				TEMP[i+1].type = TK_MEMCPY;
			}
			else if (tmp_val<1000) {
				if (RamBits>16) {
					switch (TEMP[tmp_val].type) {
					case VCHAR:
						TEMP[i].val=1;
						break;
					case VINT:
						TEMP[i].val=2;
						break;
					case VLONG:
						TEMP[i].val=0;
						break;
					case LVCHAR:
						TEMP[i].val=0x81;
						break;
					case LVINT:
						TEMP[i].val=0x82;
						break;
					case LVLONG:
						TEMP[i].val=0x80;
						break;
					}
					TEMP[i].type=TK_LETX;
				} else {
					switch (TEMP[tmp_val].type) {
					case VCHAR:
						TEMP[tmp_val].val|=0x10000;
						break;
					case VINT:
						TEMP[tmp_val].val|=0x20000;
						break;
					case VLONG:
						TEMP[tmp_val].val|=0x40000;
						break;
					case LVCHAR:
						TEMP[tmp_val].val|=0x810000;
						break;
					case LVINT:
						TEMP[tmp_val].val|=0x820000;
						break;
					case LVLONG:
						TEMP[tmp_val].val|=0x840000;
						break;
					}
				}
				TEMP[tmp_val].type=CONLONG;
			} else if (tmp_val<2000) {
				tmp_val-=1000;
				if (RamBits>16) {
					switch (TEMP[tmp_val].type) {
					case GCHAR:
						TEMP[i].val=1;
						break;
					case GINT:
						TEMP[i].val=2;
						break;
					case GLONG:
						TEMP[i].val=0;
						break;
					case LGCHAR:
						TEMP[i].val=0x81;
						break;
					case LGINT:
						TEMP[i].val=0x82;
						break;
					case LGLONG:
						TEMP[i].val=0x80;
						break;
					}
					TEMP[i].type=TK_LETX;
					TEMP[tmp_val].type=TK_AX;
				} else {
					switch (TEMP[tmp_val].type) {
					case GCHAR:
						TEMP[tmp_val].type=ACHAR;
						break;
					case GINT:
						TEMP[tmp_val].type=AINT;
						break;
					case GLONG:
						TEMP[tmp_val].type=ALONG;
						break;
					case LGCHAR:
						TEMP[tmp_val].type=LACHAR;
						break;
					case LGINT:
						TEMP[tmp_val].type=LAINT;
						break;
					case LGLONG:
						TEMP[tmp_val].type=LALONG;
						break;
					}
				}
			} else if (tmp_val<3000) {
				if (RamBits>16) {
					if (tmp_val<2300) {
						tmp_val-=2000;
						TEMP[i].val=1; //强制为字符地址
					} else if (tmp_val<2600) {
						tmp_val-=2300;
						TEMP[i].val=2; //强制为int地址
					} else {
						tmp_val-=2600;
						TEMP[i].val=0; //强制为long地址
					}
					TEMP[i].type=TK_LETX;
					TEMP[tmp_val].type=TK_NOP;
				} else {
					if (tmp_val<2300) {
						tmp_val-=2000;
						TEMP[tmp_val].type=TK_CPTR; //强制为字符地址
					} else if (tmp_val<2600) {
						tmp_val-=2300;
						TEMP[tmp_val].type=TK_CIPTR; //强制为int地址
					} else {
						tmp_val-=2600;
						TEMP[tmp_val].type=TK_CLPTR; //强制为long地址
					}
				}
			} else
				serror(8,tok.line);
			break;
		case TK_JMPE:
		    stack_top--;
		    break;
		case TK_JMP:
		    stack_top--;
		    break;
		case TK_JMPN:
		    break;
		default:
			tmp_val=TEMP[i].type;
			if (tmp_val<TK_PUTCHAR) {
				if (id[stack_top-1]>=3000) serror(38,tok.line);
				if (id[stack_top-2]>=3000) serror(38,tok.line);
				stack_top--;
				id[stack_top-1]=-1;
			} else {
				if (RamBits>16) {
					if (tmp_val==TK_SYSTEM) tmp_val=1;
					else if (tmp_val==TK_MATH) tmp_val=1;
					else tmp_val=0;
					stack_top-=(tmp_val-1);
				} else {
					if (tmp_val==TK_SYSTEM) tmp_val=osfnum[TEMP[i-1].val]+1;
					else if (tmp_val==TK_MATH) tmp_val=mathfnum[TEMP[i-1].val]+1;
					else tmp_val=sysfnum[tmp_val-TK_PUTCHAR];
					stack_top-=(tmp_val-1);
				}
				if (stack_top>=64) serror(10,tok.line);
				id[stack_top-1]=-1;
			}
		}
	}
}

void emit_symbol(int id,int sym)
{
	int i;
	for (i=total_sym-1;i>=id;i--)
		memcpy(&TEMP[i+1],&TEMP[i],sizeof(TEMP[i]));
	TEMP[id].type=sym;
	total_sym++;
}

void const_fold_3op(int a,int b,int c)
{
	float x,y;
	long xx=0,yy=0;
	int f;

	if (b!=a+1 || c!=b+1) return;
	f=1;
	if (TEMP[a].type==CONFLOAT) {
		x=i2f(TEMP[a].val);
		if (TEMP[b].type==CONFLOAT)
			y=i2f(TEMP[b].val);
		else
			y=(float)TEMP[b].val;
	} else {
		if (TEMP[b].type==CONFLOAT) {
			x=(float)TEMP[a].val;
			y=i2f(TEMP[b].val);
		} else {
			f=0;
			xx=TEMP[a].val;
			yy=TEMP[b].val;
		}
	}
	switch (TEMP[c].type) {
	case TK_ADD:
		if (f) TEMP[a].val=f2i(x+y);
		else TEMP[a].val=xx+yy;
		break;
	case TK_SUB:
		if (f) TEMP[a].val=f2i(x-y);
		else TEMP[a].val=xx-yy;
		break;
	case TK_MUL:
		if (f) TEMP[a].val=f2i(x*y);
		else TEMP[a].val=xx*yy;
		break;
	case TK_DIV:
		if (f) {
			if (y==0) serror(11,tok.line);
			TEMP[a].val=f2i(x/y);
		} else {
			if (yy==0) serror(11,tok.line);
			TEMP[a].val=xx/yy;
		}
		break;
	case TK_MOD:
		if (yy==0) serror(11,tok.line);
		TEMP[a].val=xx%yy;
		break;
	case TK_LSHIFT:
		if (yy<0) TEMP[a].val=0;
		else if (yy==0) ;
		else TEMP[a].val=xx<<yy;
		break;
	case TK_RSHIFT:
		if (yy<0) TEMP[a].val=0;
		else if (yy==0) ;
		else TEMP[a].val=(unsigned long)xx>>yy;
		break;
	case TK_and:
		TEMP[a].val=xx&yy;
		break;
	case TK_or:
		TEMP[a].val=xx|yy;
		break;
	case TK_xor:
		TEMP[a].val=xx^yy;
		break;
	case TK_LS:
		if (f) {
			if (x<y) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		} else {
			if (xx<yy) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		}
		TEMP[a].type=CONLONG;
		f=0;
		break;
	case TK_GT:
		if (f) {
			if (x>y) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		} else {
			if (xx>yy) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		}
		TEMP[a].type=CONLONG;
		f=0;
		break;
	case TK_EQL:
		if (f) {
			if (x==y) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		} else {
			if (xx==yy) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		}
		TEMP[a].type=CONLONG;
		f=0;
		break;
	case TK_NEQ:
		if (f) {
			if (x!=y) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		} else {
			if (xx!=yy) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		}
		TEMP[a].type=CONLONG;
		f=0;
		break;
	case TK_LEQ:
		if (f) {
			if (x<=y) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		} else {
			if (xx<=yy) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		}
		TEMP[a].type=CONLONG;
		f=0;
		break;
	case TK_GEQ:
		if (f) {
			if (x>=y) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		} else {
			if (xx>=yy) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		}
		TEMP[a].type=CONLONG;
		f=0;
		break;
	case TK_AND:
		if (f) {
			if (x && y) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		} else {
			if (xx && yy) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		}
		TEMP[a].type=CONLONG;
		f=0;
		break;
	case TK_OR:
		if (f) {
			if (x || y) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		} else {
			if (xx || yy) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		}
		TEMP[a].type=CONLONG;
		f=0;
		break;
	}
	_ff = f;
	if (f) {
		if (((((unsigned long)TEMP[a].val)>>23)&0xff)==0xff) serror(60,tok.line);
		TEMP[a].type=CONFLOAT;
	}
	delete_sym(c);
	delete_sym(b);
}

void const_fold_2op(int a,int c)
{
	float x;
	long xx=0;
	int f;

	if (c!=a+1) return;
	f=1;
	if (TEMP[a].type==CONFLOAT) {
		x=i2f(TEMP[a].val);
	} else {	
		f=0;
		xx=TEMP[a].val;
	}
	switch (TEMP[c].type) {
	case TK_sub:
		if (f) TEMP[a].val=f2i(0-x);
		else TEMP[a].val=0-xx;
		break;
	case TK_not:
		TEMP[a].val=~xx;
		break;
	case TK_NOT:
		if (f) {
			if (x==0) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		} else {
			if (xx==0) TEMP[a].val=LTRUE;
			else TEMP[a].val=LFALSE;
		}
		TEMP[a].type=CONLONG;
		f=0;
		break;
	}
	_ff = f;
	if (f) {
		if (((((unsigned long)TEMP[a].val)>>23)&0xff)==0xff) serror(60,tok.line);
		TEMP[a].type=CONFLOAT;
	}
	delete_sym(c);
}

void apply_type_cast()
{
	int id[64],f[64],c[64];
	int i,stack_top,t;

sss:
	stack_top=0;
	for (i=0;i<64;i++) {id[i]=0;f[i]=0;c[i]=0;}
	for (i=0;i<total_sym;i++) {
		switch (TEMP[i].type) {
		case CONCHAR:
		case CONINT:
		case CONLONG:
			c[stack_top]=1;
			f[stack_top]=0;
			id[stack_top++]=i;
			break;
		case CONFLOAT:
			c[stack_top]=1;
			f[stack_top]=1;
			id[stack_top++]=i;
			break;
		case VCHAR:
		case VINT:
		case VLONG:
		case LVCHAR:
		case LVINT:
		case LVLONG:
		case LLONG:
		case CONSTRING:
			c[stack_top]=0;
			f[stack_top]=0;
			id[stack_top++]=i;
			break;
		case VFLOAT:
		case LVFLOAT:
			c[stack_top]=0;
			f[stack_top]=1;
			id[stack_top++]=i;
			break;
		case GCHAR:
		case GINT:
		case GLONG:
		case LGCHAR:
		case LGINT:
		case LGLONG:
		case OFFSET:
		case LOFFSET:
			c[stack_top-1]=0;
			f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case GFLOAT:
		case LGFLOAT:
			c[stack_top-1]=0;
			f[stack_top-1]=1;
			id[stack_top-1]=i;
			break;
		case TK_ADD:
			stack_top--;
			if (c[stack_top-1] && c[stack_top]) { //+
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
				if (f[stack_top-1]) {
					if (f[stack_top]) TEMP[i].type=TK_ADDff;
					else TEMP[i].type=TK_ADDf;
				} else if (f[stack_top]) {
					TEMP[i].type=TK_ADD0f;
					f[stack_top-1]=1;
				}
			}
			id[stack_top-1]=i;
			break;
		case TK_SUB:
			stack_top--;
			if (c[stack_top-1] && c[stack_top]) { //-
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
				if (f[stack_top-1]) {
					if (f[stack_top]) TEMP[i].type=TK_SUBff;
					else TEMP[i].type=TK_SUBf;
				} else if (f[stack_top]) {
					TEMP[i].type=TK_SUB0f;
					f[stack_top-1]=1;
				}
			}
			id[stack_top-1]=i;
			break;
		case TK_MUL:
			stack_top--;
			if (c[stack_top-1] && c[stack_top]) { //*
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
				if (f[stack_top-1]) {
					if (f[stack_top]) TEMP[i].type=TK_MULff;
					else TEMP[i].type=TK_MULf;
				} else if (f[stack_top]) {
					TEMP[i].type=TK_MUL0f;
					f[stack_top-1]=1;
				}
			}
			id[stack_top-1]=i;
			break;
		case TK_DIV:
			stack_top--;
			if (c[stack_top-1] && c[stack_top]) { ///
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
				if (f[stack_top-1]) {
					if (f[stack_top]) TEMP[i].type=TK_DIVff;
					else TEMP[i].type=TK_DIVf;
				} else if (f[stack_top]) {
					TEMP[i].type=TK_DIV0f;
					f[stack_top-1]=1;
				}
			}
			id[stack_top-1]=i;
			break;
		case TK_MOD:
			stack_top--;
			if (f[stack_top-1] || f[stack_top]) serror(62,tok.line);
			if (c[stack_top-1] && c[stack_top]) { //%
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
			}
			id[stack_top-1]=i;
			break;
		case TK_LS:
			stack_top--;
			if (c[stack_top-1] && c[stack_top]) { //<
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
				if (f[stack_top-1]) {
					TEMP[i].type=TK_LSf;
					if (!f[stack_top]) {
						emit_symbol(id[stack_top]+1,TK_IcF);
						goto sss;
					}
				} else if (f[stack_top]) {
					TEMP[i].type=TK_LSf;
					emit_symbol(id[stack_top-1]+1,TK_IcF);
					goto sss;
				}
			}
			f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_GT:
			stack_top--;
			if (c[stack_top-1] && c[stack_top]) { //<
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
				if (f[stack_top-1]) {
					TEMP[i].type=TK_GTf;
					if (!f[stack_top]) {
						emit_symbol(id[stack_top]+1,TK_IcF);
						goto sss;
					}
				} else if (f[stack_top]) {
					TEMP[i].type=TK_GTf;
					emit_symbol(id[stack_top-1]+1,TK_IcF);
					goto sss;
				}
			}
			f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_EQL:
			stack_top--;
			if (c[stack_top-1] && c[stack_top]) { //<
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
				if (f[stack_top-1]) {
					TEMP[i].type=TK_EQLf;
					if (!f[stack_top]) {
						emit_symbol(id[stack_top]+1,TK_IcF);
						goto sss;
					}
				} else if (f[stack_top]) {
					TEMP[i].type=TK_EQLf;
					emit_symbol(id[stack_top-1]+1,TK_IcF);
					goto sss;
				}
			}
			f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_NEQ:
			stack_top--;
			if (c[stack_top-1] && c[stack_top]) { //<
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
				if (f[stack_top-1]) {
					TEMP[i].type=TK_NEQf;
					if (!f[stack_top]) {
						emit_symbol(id[stack_top]+1,TK_IcF);
						goto sss;
					}
				} else if (f[stack_top]) {
					TEMP[i].type=TK_NEQf;
					emit_symbol(id[stack_top-1]+1,TK_IcF);
					goto sss;
				}
			}
			f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_LEQ:
			stack_top--;
			if (c[stack_top-1] && c[stack_top]) { //<
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
				if (f[stack_top-1]) {
					TEMP[i].type=TK_LEQf;
					if (!f[stack_top]) {
						emit_symbol(id[stack_top]+1,TK_IcF);
						goto sss;
					}
				} else if (f[stack_top]) {
					TEMP[i].type=TK_LEQf;
					emit_symbol(id[stack_top-1]+1,TK_IcF);
					goto sss;
				}
			}
			f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_GEQ:
			stack_top--;
			if (c[stack_top-1] && c[stack_top]) { //<
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
				if (f[stack_top-1]) {
					TEMP[i].type=TK_GEQf;
					if (!f[stack_top]) {
						emit_symbol(id[stack_top]+1,TK_IcF);
						goto sss;
					}
				} else if (f[stack_top]) {
					TEMP[i].type=TK_GEQf;
					emit_symbol(id[stack_top-1]+1,TK_IcF);
					goto sss;
				}
			}
			f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_AND:
		case TK_OR:
			stack_top--;
			if (c[stack_top-1] && c[stack_top]) { //&&,||
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				if (f[stack_top-1]) {
					if (c[stack_top-1]) {
						TEMP[id[stack_top-1]].type=CONLONG;
						if (TEMP[id[stack_top-1]].val==0x80000000)
							TEMP[id[stack_top-1]].val=0;
					} else {
						emit_symbol(id[stack_top-1]+1,TK_f0);
						goto sss;
					}
				}
				if (f[stack_top]) {
					if (c[stack_top]) {
						TEMP[id[stack_top]].type=CONLONG;
						if (TEMP[id[stack_top]].val==0x80000000)
							TEMP[id[stack_top]].val=0;
					} else {
						emit_symbol(id[stack_top]+1,TK_f0);
						goto sss;
					}
				}
				c[stack_top-1]=0;
			}
			f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_NOT:
			if (c[stack_top-1]) { //!
				const_fold_2op(id[stack_top-1],i);
				goto sss;
			} else {
				if (f[stack_top-1]) {
					emit_symbol(id[stack_top-1]+1,TK_f0);
					goto sss;
				}
			}
			f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_LSHIFT:
		case TK_RSHIFT:
		case TK_and:
		case TK_or:
		case TK_xor:
			stack_top--;
			if (f[stack_top-1] || f[stack_top]) serror(62,tok.line);
			if (c[stack_top-1] && c[stack_top]) { //&
				const_fold_3op(id[stack_top-1],id[stack_top],i);
				goto sss;
			} else {
				c[stack_top-1]=0;
			}
			id[stack_top-1]=i;
			break;
		case TK_not:
			if (f[stack_top-1]) serror(62,tok.line);
			if (c[stack_top-1]) { //~
				const_fold_2op(id[stack_top-1],i);
				goto sss;
			}
			id[stack_top-1]=i;
			break;
		case TK_INC:
		case TK_inc:
		case TK_DEC:
		case TK_dec:
			if (f[stack_top-1]) serror(62,tok.line);
			if (c[stack_top-1]) serror(44,tok.line);
			id[stack_top-1]=i;
			break;
		case TK_PTR: //*
		case TK_IPTR:
		case TK_LPTR:
			if (f[stack_top-1]) serror(62,tok.line);
			c[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_FPTR:
			if (f[stack_top-1]) serror(62,tok.line);
			c[stack_top-1]=0;
			f[stack_top-1]=1;
			id[stack_top-1]=i;
			break;
		case TK_sub:
			if (c[stack_top-1]) { //-
				const_fold_2op(id[stack_top-1],i);
				goto sss;
			} else {
				if (f[stack_top-1]) {
					TEMP[i].type=TK_subf;
				}
			}
			id[stack_top-1]=i;
			break;
		case TK_ADDff:
		case TK_ADDf:
		case TK_ADD0f:
		case TK_SUBff:
		case TK_SUBf:
		case TK_SUB0f:
		case TK_MULff:
		case TK_MULf:
		case TK_MUL0f:
		case TK_DIVff:
		case TK_DIVf:
		case TK_DIV0f:
			stack_top--;
		case TK_subf:
			c[stack_top-1]=0;
			f[stack_top-1]=1;
			id[stack_top-1]=i;
			break;
		case TK_LSf:
		case TK_GTf:
		case TK_EQLf:
		case TK_NEQf:
		case TK_LEQf:
		case TK_GEQf:
			stack_top--;
		case TK_f0:
			c[stack_top-1]=0;
			f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_LET:
			stack_top--;
			if (c[stack_top]) { //=
				if (f[stack_top-1]) {
					if (!f[stack_top]) {
						TEMP[id[stack_top]].val=f2i((float)TEMP[id[stack_top]].val);
					}
				} else if (f[stack_top]) {
					TEMP[id[stack_top]].val=(long)i2f(TEMP[id[stack_top]].val);
				}
			} else {
				if (f[stack_top-1]) {
					if (!f[stack_top]) {
						emit_symbol(id[stack_top]+1,TK_IcF);
						goto sss;
					}
				} else if (f[stack_top]) {
					emit_symbol(id[stack_top]+1,TK_FcI);
					goto sss;
				}
			}
			c[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_IcF:
			c[stack_top-1]=0;
			f[stack_top-1]=1;
			id[stack_top-1]=i;
			break;
		case TK_FcI:
		case TK_LcC:
		case TK_LcI:
			c[stack_top-1]=0;
			f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case TK_CALL:
			t=TEMP[i].val;
			stack_top-=(var[t].param[0]&0xff)-1;
			c[stack_top-1]=0;
			if (var[t].type==VFLOAT) f[stack_top-1]=1;
			else f[stack_top-1]=0;
			id[stack_top-1]=i;
			break;
		case T_FLOAT:
			if (f[stack_top-1]) {
				delete_sym(i);
				goto sss;
			} else if (c[stack_top-1]) {
				TEMP[id[stack_top-1]].val=f2i((float)TEMP[id[stack_top-1]].val);
				delete_sym(i);
				goto sss;
			} else {
				TEMP[i].type=TK_IcF;
				f[stack_top-1]=1;
			}
			id[stack_top-1]=i;
			break;
		case T_LONG:
			if (!f[stack_top-1]) {
				delete_sym(i);
				goto sss;
			} else if (c[stack_top-1]) {
				TEMP[id[stack_top-1]].val=(long)i2f(TEMP[id[stack_top-1]].val);
				delete_sym(i);
				goto sss;
			} else {
				TEMP[i].type=TK_FcI;
				f[stack_top-1]=0;
			}
			id[stack_top-1]=i;
			break;
		case T_CHAR:
			if (!f[stack_top-1]) {
			    //printf("\ni:%d,t[i-1].t:%d,t[i-1].v:%d", i,TEMP[i-1].type,TEMP[i-1].val);
			    if (USE_YH && i > 0)
			    {
    			    if (TEMP[i-1].type == CONCHAR
    			    || ((TEMP[i-1].type == CONINT || TEMP[i-1].type == CONLONG) && (TEMP[i-1].val >= 0 && TEMP[i-1].val <= 255)))
    				{
    				    delete_sym(i);
    				    goto sss;
    				}
    			}
				TEMP[i].type=TK_LcC;
			} else if (c[stack_top-1]) {
				TEMP[id[stack_top-1]].val=((long)i2f(TEMP[id[stack_top-1]].val))&0xff;
				delete_sym(i);
				goto sss;
			} else {
				TEMP[i].type=TK_FcI;
				f[stack_top-1]=0;
				emit_symbol(i+1,TK_LcC);
				goto sss;
			}
			id[stack_top-1]=i;
			break;
		case T_INT:
			if (!f[stack_top-1]) {
				TEMP[i].type=TK_LcI;
			} else if (c[stack_top-1]) {
				TEMP[id[stack_top-1]].val=((long)i2f(TEMP[id[stack_top-1]].val))&0xffff;
				if (TEMP[id[stack_top-1]].val&0x8000) TEMP[id[stack_top-1]].val|=0xffff0000;
				delete_sym(i);
				goto sss;
			} else {
				TEMP[i].type=TK_FcI;
				f[stack_top-1]=0;
				emit_symbol(i+1,TK_LcI);
				goto sss;
			}
			id[stack_top-1]=i;
			break;
		default:
			t=TEMP[i].type;
			if (t>=TK_PUTCHAR) {
				if (t==TK_SYSTEM) t=osfnum[TEMP[i-1].val]+1;
				else if (t==TK_MATH) t=mathfnum[TEMP[i-1].val]+1;
				else t=sysfnum[t-TK_PUTCHAR];
				stack_top-=(t-1);
				c[stack_top-1]=0;
				if (TEMP[i].type==TK_MATH) f[stack_top-1]=1;
				else f[stack_top-1]=0;
				id[stack_top-1]=i;
			}
		}
	}

	for (i=0;i<total_sym;i++) {
		switch (TEMP[i].type) {
		case CONFLOAT:
			TEMP[i].type=CONLONG;
			break;
		case VFLOAT:
			TEMP[i].type=VLONG;
			break;
		case LVFLOAT:
			TEMP[i].type=LVLONG;
			break;
		case GFLOAT:
			TEMP[i].type=GLONG;
			break;
		case LGFLOAT:
			TEMP[i].type=LGLONG;
			break;
		case TK_FPTR:
			TEMP[i].type=TK_LPTR;
			break;
		}
	}
}

/**
 * analyze_expr_stack_depth - 表达式栈深度分析器
 *
 * 功能：分析当前表达式的中间代码，计算求值过程中所需的最大栈深度。
 *
 * 原理：遍历 TEMP 数组中的中间代码符号，模拟栈式求值过程：
 *   - 操作数（常量、变量、字符串）会压栈，栈深度 +1
 *   - 单目运算符（取负、取反、类型转换等）不改变栈深度
 *   - 双目运算符（加减乘除、比较等）弹出两个操作数，压入一个结果，栈深度 -1
 *   - 函数调用需要特殊处理
 *
 * 用途：
 *   - 用于内存受限平台的栈空间规划
 *   - 检测过于复杂的表达式（栈深度超过阈值时警告）
 *   - 仅在 RamBits>16（24位或32位地址空间）时启用
 *
 * 输出：当最大栈深度超过 5 时打印警告信息
 */
void analyze_expr_stack_depth()
{
	int i,t,max,cur_lev;

	max=0;       // 记录历史最大栈深度
	cur_lev=0;   // 当前栈深度
	for (i=0;i<total_sym;i++) {
		t=TEMP[i].type;
		if (t<TK_PUTCHAR) {
			switch (t) {
			/* ===== 压栈操作：操作数使栈深度增加 ===== */
			case CONCHAR:    // char 常量
			case CONINT:     // int 常量
			case CONLONG:    // long 常量
			case LLONG:      // long long 常量
			case VCHAR:      // char 变量
			case VINT:       // int 变量
			case VLONG:      // long 变量
			case LVCHAR:     // 局部 char 变量
			case LVINT:      // 局部 int 变量
			case LVLONG:     // 局部 long 变量
			case CONSTRING:  // 字符串常量
			case ACHAR:      // 数组 char 元素
			case AINT:       // 数组 int 元素
			case ALONG:      // 数组 long 元素
			case LACHAR:     // 局部数组 char 元素
			case LAINT:      // 局部数组 int 元素
			case LALONG:     // 局部数组 long 元素
				cur_lev++;
				break;
			/* ===== 不改变栈深度：单目运算和类型转换 ===== */
			case GCHAR:      // 全局 char 变量
			case GINT:       // 全局 int 变量
			case GLONG:      // 全局 long 变量
			case LGCHAR:     // 局部全局 char 变量
			case LGINT:      // 局部全局 int 变量
			case LGLONG:     // 局部全局 long 变量
			case OFFSET:     // 偏移量
			case LOFFSET:    // 局部偏移量
			case TK_sub:     // 取负（单目减）
			case TK_not:     // 按位取反
			case TK_NOT:     // 逻辑非
			case TK_PTR:     // 指针解引用
			case TK_QADD:    // 快速加法
			case TK_QSUB:    // 快速减法
			case TK_QMUL:    // 快速乘法
			case TK_QDIV:    // 快速除法
			case TK_QMOD:    // 快速取模
			case TK_QLSHIFT: // 快速左移
			case TK_QRSHIFT: // 快速右移
			case TK_QEQU:    // 快速相等比较
			case TK_QNEQ:    // 快速不等比较
			case TK_QGREAT:  // 快速大于比较
			case TK_QLESS:   // 快速小于比较
			case TK_QGE:     // 快速大于等于
			case TK_QLE:     // 快速小于等于
			case TK_IPTR:    // 整数指针
			case TK_LPTR:    // 长整数指针
			case TK_IcF:     // int 转 float
			case TK_FcI:     // float 转 int
			case TK_subf:    // 浮点取负
			case TK_f0:      // 浮点零
			case TK_LcC:     // long 转 char
			case TK_LcI:     // long 转 int
			case TK_AX:      // AX 寄存器
			case TK_IDX:     // 索引
			case TK_inc:     // 前缀自增
			case TK_dec:     // 前缀自减
			case TK_INC:     // 后缀自增
			case TK_DEC:     // 后缀自减
			case TK_CPTR:    // 常量指针解引用
			case TK_CIPTR:   // char 整数指针
			case TK_CLPTR:   // char 长整数指针
			case TK_ADDBP:   // 增加基址指针
			case TK_SUBBP:   // 减少基址指针
			case TK_VOID:    // void 类型标记
			case TK_DEBUG:   // 调试标记
			case TK_FUNCID:  // 函数 ID 标记
			case TK_NOP:     // 空操作
				break;
			/* ===== 出栈操作：双目运算符，弹出两个，压入一个，净减 1 ===== */
			case TK_ADD:     // 加法
			case TK_SUB:     // 减法
			case TK_and:     // 按位与
			case TK_or:      // 按位或
			case TK_xor:     // 按位异或
			case TK_AND:     // 逻辑与
			case TK_OR:      // 逻辑或
			case TK_MUL:     // 乘法
			case TK_DIV:     // 除法
			case TK_MOD:     // 取模
			case TK_LSHIFT:   // 左移
			case TK_RSHIFT:   // 右移
			case TK_EQL:      // 相等比较
			case TK_NEQ:      // 不等比较
			case TK_LEQ:      // 小于等于
			case TK_GEQ:      // 大于等于
			case TK_GT:       // 大于
			case TK_LS:       // 小于
			case TK_ADDff:    // float+float
			case TK_ADDf:     // float+int
			case TK_ADD0f:    // 0+float
			case TK_SUBff:    // float-float
			case TK_SUBf:     // float-int
			case TK_SUB0f:    // 0-float
			case TK_MULff:    // float*float
			case TK_MULf:     // float*int
			case TK_MUL0f:    // 0*float
			case TK_DIVff:    // float/float
			case TK_DIVf:     // float/int
			case TK_DIV0f:    // 0/float
			case TK_LSf:      // float 小于
			case TK_GTf:      // float 大于
			case TK_EQLf:     // float 相等
			case TK_NEQf:     // float 不等
			case TK_LEQf:     // float 小于等于
			case TK_GEQf:     // float 大于等于
			case TK_LETX:     // 赋值传递
			case TK_PASS:     // 参数传递
			case TK_LET:      // 赋值操作
			case TK_pop:      // 弹栈操作
				cur_lev--;
				break;
			/* ===== 控制流指令 ===== */
			case TK_JMP:      // 无条件跳转，不影响栈深度
			case TK_EXIT:     // 退出函数，不影响栈深度
			case TK_PRESET:   // 预设置，不影响栈深度
			case TK_SECRET:   // 保密设置，不影响栈深度
			case TK_LOADALL:  // 加载全部，不影响栈深度
				break;
			case TK_JMPE:     // 相等跳转，弹出条件值
			case TK_JMPN:     // 条件跳转（非零跳转），弹出条件值
				cur_lev--;
				break;
			case TK_SETSP:    // 设置栈指针，不影响表达式栈深度
				break;
			/* ===== 函数调用：特殊处理，栈深度 +1 ===== */
			case TK_CALL:
			case TK_FCALL:    // 间接函数调用
				cur_lev++;
				break;
			/* ===== 结构体相关 ===== */
			case TK_SVAR:     // 局部结构体变量
			case TK_LGSVAR:   // 全局结构体变量
			case TK_SCALL:    // 返回结构体的函数调用
				break;
			default:
				printf("Invalid virtual code: %d\n", t);
				swarning(89,tok.line); /*无效的虚拟码*/
			}
		} else {
			/* ===== 系统函数和数学函数 ===== */
			if (t==TK_SYSTEM) ;      // 系统调用，不影响栈深度计数
			else if (t==TK_MATH) ;   // 数学函数，不影响栈深度计数
			else cur_lev++;          // 其他函数调用，栈深度 +1
		}
		/* 更新历史最大栈深度 */
		if (cur_lev>max) max=cur_lev;
	}
	/* 如果栈深度超过 5，打印警告信息 */
	if (max>5) {
		printf("\n(line %d) LEV:%d\n",tok.line,max);
		swarning(90,tok.line);
	}
}

void exp_make_code()
{
	int i,j,t;
	char *p;

	apply_type_cast();
	simplify_expr();
	generate_let();
	simplify_expr();
	optimize_add();
	simplify_expr();
	if (RamBits>16) analyze_expr_stack_depth();
	p=opcode+curr_op;
	for (i=0;i<total_sym;i++) {
		if (TEMP[i].type==0) {
			*p++=0;
		} else if (TEMP[i].type<=CONLONG) {
			t=get_bytes(TEMP[i].val);
			if (t==1) {
				*p++=CONCHAR;
				*p++=TEMP[i].val;
			} else if (t==2) {
				*p++=CONINT;
				*p++=TEMP[i].val;
				*p++=TEMP[i].val>>8;
			} else {
				*p++=CONLONG;
				*p++=TEMP[i].val;
				*p++=TEMP[i].val>>8;
				*p++=TEMP[i].val>>16;
				*p++=TEMP[i].val>>24;
			}
		} else if (TEMP[i].type==CONSTRING) {
			*p++=TEMP[i].type;
			for (j=0;j<TEMP[i].val;j++)
				*p++=TEMP[i].name[j+1];
		} else if (TEMP[i].type<=LLONG || TEMP[i].type==TK_AX) {
			*p++=TEMP[i].type;
			*p++=TEMP[i].val;
			*p++=TEMP[i].val>>8;
			if (RamBits>16) *p++=TEMP[i].val>>16;
		} else if (TEMP[i].type>=TK_QADD && TEMP[i].type<=TK_QLE) {
		    if (TEMP[i].type==TK_QSUB || TEMP[i].type==TK_QADD)
		    {
		        qsub_qadd_op = p-opcode;
		    }
			*p++=TEMP[i].type;
			*p++=TEMP[i].val;
			*p++=TEMP[i].val>>8;
		} else if (TEMP[i].type==TK_CALL) {
			*p++=TEMP[i].type;
			t=var[TEMP[i].val].addr;
			if (t==0) {
				bblank[cur_bblank].blank=p-opcode;
				bblank[cur_bblank++].var=TEMP[i].val;
			}
			*p++=t;
			*p++=t>>8;
			*p++=t>>16;
		} else if (TEMP[i].type==TK_LETX || TEMP[i].type==TK_IDX || TEMP[i].type==TK_PASS) {
			*p++=TEMP[i].type;
			*p++=TEMP[i].val;
		/*} else if (TEMP[i].type==TK_ADDBP) {
		    *p++=TEMP[i].type;
			*p++=TEMP[i].val;
			*p++=TEMP[i].val>>8;
			*p++=TEMP[i].val>>16;*/
		} else if (TEMP[i].type==TK_JMPE) {// ?:;的?才产生, A ?(pop jmpe_C) B(jmp_END): C(END)
		    *p++=TK_pop;
    	    *p++=TK_JMPE;
    	    que_jmpe[que_level] = p-opcode;
    	    p+=3;
    	    //
    	    if (++que_level >= 10)
    	    {
    	        serror(85,tok.line);
    	    }
		} else if (TEMP[i].type==TK_JMP) {// ?:;的:才产生
		    if (--que_level < 0)
		    {
		        serror(86,tok.line);
		    }
		    //
		    *p++=TK_JMP;
		    que_jmp[que_level] = p-opcode;
		    p+=3;
		    //
		    {
		        int jmpe_addr = que_jmpe[que_level];
		        que_jmpe[que_level] = 0;
		        *(opcode+jmpe_addr)=(p-opcode);
		        *(opcode+jmpe_addr+1)=(p-opcode)>>8;
		        *(opcode+jmpe_addr+2)=(p-opcode)>>16;
		    }
		    que_level++;
		} else if (TEMP[i].type==TK_JMPN) {// ?:;的;才产生
		    if (--que_level < 0)
		    {
		        serror(86,tok.line);
		    }
		    if (que_jmp[que_level])
		    {
		        int jmp_addr = que_jmp[que_level];
		        que_jmp[que_level] = 0;
		        *(opcode+jmp_addr)=(p-opcode);
		        *(opcode+jmp_addr+1)=(p-opcode)>>8;
		        *(opcode+jmp_addr+2)=(p-opcode)>>16;
		    }
		} else {
			*p++=TEMP[i].type;
		}
	}
	curr_op=p-opcode;	
}

void eval0()
{
	total_sym=0;
	expr();
	exp_make_code();
	first_ptr = 0;
}

void eval()
{
	eval0();
	if (is_eval_alone)
	{
	    if (curr_op - 3 == qsub_qadd_op && (*(opcode+curr_op-3) == TK_QADD || *(opcode+curr_op-3) == TK_QSUB))
	    {// 指针q = p++为了方便实现成了 q = (p+=1) - 1, 而p++独立存在时末尾的 - 1是多余的可以删减掉
	        //printf("警告:(%d) 删减qadd, qsub指令! %d=%d\n", tok.line, curr_op - 3, qsub_qadd_op);
	        curr_op = qsub_qadd_op;
	    }
	}
	*(opcode+curr_op++)=TK_pop;
	get_token();
}

int get_const_eval(int* val, int makecode)
{
    int t;
    unsigned char* op;
    //
    op = (unsigned char*)opcode + curr_op;
    //
    _ff = 0;
    total_sym=0;
	expr();
	exp_make_code();
	first_ptr = 0;
    //
    t = 0;
    switch (*op)
    {
        case CONCHAR: t = (unsigned char*)opcode + curr_op - op - 2; *val = op[1]; break;
        case CONINT:  t = (unsigned char*)opcode + curr_op - op - 3; *val = op[1] | op[2]<<8; *val = (long)(short)*val; break;//int
        case CONLONG: t = (unsigned char*)opcode + curr_op - op - 5; *val = op[1] | op[2]<<8 | op[3]<<16 | op[4]<<24; break;
        default: t = -1;
    }
    if (t != 0 )
    {// error
    }
    if (makecode == 0)
    {
        curr_op = (int)((op - (unsigned char*)opcode));
    }
    return t;
}

int preset_length = 0;
char preset_string[0x10000];
extern int cur_tok;
void sys_void_call(int fnum)
{
    int rec_op = curr_op;
    int address = 0, length = 0, is_const = 0;
	int i,num;

    curr_op = rec_op;
	get_token();
	if (tok.name[0]!='(') serror(7,tok.line);
	num=sysfnum[fnum-TK_PUTCHAR];
	total_sym=0;
	if (num>=0) {
		for (i=0;i<num;i++) {
		    int need_expr = 1;
		    if (fnum==TK_MEMCPY && RamBits<=16)
		    {
		        if (i==0)
		        {// 检测第1个参数为常量地址(全局变量)
		            is_const = get_const_eval(&address, 1)==0 ? 1 : 0;
		            total_sym=0;
		            need_expr = 0;
		        }
		        else if (is_const && i == 1)
		        {// 检测第2个参数为常量字符串
		            preset_length = -1;
		            eval0();
		            total_sym=0;
		            need_expr = 0;
		            if (preset_length <= 0)
		            {
		                preset_length = 0;
		                is_const = 0;
		            }
		        }
		        else if (is_const && i == 2)
		        {// 检测第3个参数为常量长度
		            is_const = get_const_eval(&length, 1)==0 ? 1 : 0;
		            total_sym=0;
		            need_expr = 0;
		            //
		            if (is_const)
		            {
		                get_token();
	                    if (tok.name[0]!=')') serror(22,tok.line);
	                    curr_op = rec_op;//取消掉memcpy开始生成的指令, 改为全局变量初始化指令
	                    //
	                    *(opcode+curr_op++)=TK_PRESET;
					    *(opcode+curr_op++)=address;
					    *(opcode+curr_op++)=address>>8;
					    if (RamBits>16) *(opcode+curr_op++)=address>>16;
					    *(opcode+curr_op++)=length;
					    *(opcode+curr_op++)=length>>8;
					    //
					    for (i = 0; i < length; i++)
					    {
					        *(opcode+curr_op++)=preset_string[i];
					    }
	                    //
	                    preset_length = 0;
	                    return;
		            }
		            else if (preset_length > 251)
		            {
		                serror(37,tok.line);
		            }
		            preset_length = 0;
		        }
		    }
		    if (need_expr)
		    {
    			expr();
    			if (RamBits>16) {
    				TEMP[total_sym].type=TK_PASS;
    				TEMP[total_sym].val=i*4+8;
    				total_sym++;
    			}
    		}
			if (i<num-1) {
				get_token();
				if (tok.name[0]!=',') serror(29,tok.line);
			}
		}
	} else {
		for (i=0;;i++) {
			expr();
			if (RamBits>16) {
				TEMP[total_sym].type=TK_PASS;
				TEMP[total_sym].val=i*4+12;
				total_sym++;
			}
			get_token();
			if (tok.name[0]!=',') break;
		}
		TEMP[total_sym].type=CONCHAR;
		TEMP[total_sym].val=i+1;
		total_sym++;
		if (RamBits>16) {
			TEMP[total_sym].type=TK_PASS;
			TEMP[total_sym].val=8;
			total_sym++;
		}
		put_token();
	}
	get_token();
	if (tok.name[0]!=')') serror(22,tok.line);
	TEMP[total_sym].type=fnum;
	total_sym++;
	exp_make_code();
	if (RamBits>16)
		*(opcode+curr_op++)=TK_VOID;
}

int user_void_call(int fnum)
{
	int i, num, is_va_list;
	int val, jmp_op, call_addr;
	get_token();
	if (tok.name[0]!='(') {put_token(); return 1;}//serror(7,tok.line);
	num=var[fnum].param[0]&0xff;
	total_sym=0;
	is_va_list = var[fnum].param[0]&0x200;
    for (i=0;i<num;i++) {
    	expr();
		if (var[fnum].param[i + 1] >= 0x100)
			convert_last_struct_arg_to_address();
    	if (RamBits>16) {
    		TEMP[total_sym].type=TK_PASS;
    		TEMP[total_sym].val=i*4+8;
    		total_sym++;
    	}
    	if (i<num-1 || is_va_list) {
    		get_token();
    		if (tok.name[0]==')')
    		{
    		    put_token();
    		    is_va_list = 0;
    		    break;
    		}
    		if (tok.name[0]!=',') serror(29,tok.line);
    	}
    }
	if (is_va_list) {
	    SYMBOL temp[256];
	    int rec[256];
		for (i=0;;i++) {
		    rec[i] = total_sym;
			expr();
			if (RamBits>16) {
				TEMP[total_sym].type=TK_PASS;
				TEMP[total_sym].val=i*4+12;
				total_sym++;
			}
			get_token();
			if (tok.name[0]!=',') break;
		}
		//˳
		num=i+1;
		rec[num] = total_sym;
		memcpy(&temp[rec[0]], &TEMP[rec[0]], sizeof(TEMP[0]) * (rec[num]-rec[0]));
		total_sym = rec[0];
		for (i=num-1;i>=0;i--) {
		    memcpy(&TEMP[total_sym], &temp[rec[i]], sizeof(TEMP[0]) * (rec[i+1]-rec[i]));
		    total_sym += rec[i+1]-rec[i];
		}
		i=num;
		//
		/*TEMP[total_sym].type=CONCHAR;
		TEMP[total_sym].val=num;
		total_sym++;
		if (RamBits>16) {
			TEMP[total_sym].type=TK_PASS;
			TEMP[total_sym].val=8;
			total_sym++;
		}*/
		exp_make_code();
		total_sym=0;
		//
		*(opcode+curr_op++)=TK_JMP;
		jmp_op = curr_op;
		curr_op += 3;
		//
		val = (num * 4 + 5) | num << 16;
		call_addr = curr_op;
		*(opcode+curr_op++)=TK_ADDBP;
    	*(opcode+curr_op++)=(byte)val;
    	*(opcode+curr_op++)=(byte)(val >> 8);
    	*(opcode+curr_op++)=(byte)(val >> 16);
        //
		put_token();
	}
	get_token();
	if (tok.name[0]!=')') serror(22,tok.line);
    //
	TEMP[total_sym].type=TK_CALL;
	TEMP[total_sym].val=fnum;
	total_sym++;
	exp_make_code();
	//
	if (is_va_list)
	{
	    *(opcode+curr_op++)=TK_SUBBP;
	    val = curr_op;
	    *(opcode+jmp_op++)=(byte)val;
    	*(opcode+jmp_op++)=(byte)(val >> 8);
    	*(opcode+jmp_op++)=(byte)(val >> 16);
    	//
	    val = call_addr;
	    *(opcode+curr_op++)=TK_CALL;
	    *(opcode+curr_op++)=(byte)val;
    	*(opcode+curr_op++)=(byte)(val >> 8);
    	*(opcode+curr_op++)=(byte)(val >> 16);
	}
	//
	if (RamBits>16)
		*(opcode+curr_op++)=TK_VOID;
	return 0;
}
