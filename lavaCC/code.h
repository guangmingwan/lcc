#include "comm.h"

extern int debug_verbose;  // -v 参数控制 DEBUG 输出

#define MAX_CODE 0x200000

#define XM_LBUTTONDOWN 1
#define XM_LBUTTONUP 2
#define XM_MOUSEMOVE 3

#define LTRUE -1
#define LFALSE 0

#define DELIMITER 1
#define TYPE 2 // 类型 如:char,int,long
#define KEYWORD 3
#define FEND 4	   // 文件结束
#define ICON 5	   // 整常量或指针常量
#define ID 6	   // 标识符
#define STRING 7   // 字符串
#define LINEHEAD 8 // 行首

#define VAR_START_ADDR 0x2000
#define VAR_END_ADDR 0xf000 // debug:20221226:0x7800 -> 0xf000
#define RAM_END_ADDR 0x6C00 // 供#loadall 使用，维持原版兼容性，TC800:0x7800, NC3000:0x6C00

typedef unsigned char byte;

enum
{
	DE_NOVAR = 1,
	DE_XIABIAO,
	DE_MEMBER,
	DE_ERR
};
enum
{
	XCHAR = 128,
	XINT,
	XLONG,
	XVOID,
	EQL,
	NEQ,
	LEQ,
	GEQ,
	FOR,
	BREAK,
	CONTINUE,
	IF,
	ELSE,
	RETURN,
	WHILE,
	DO,
	AND,
	OR,
	LSHIFT,
	RSHIFT,
	INC,
	DEC,
	GOTO,
	STRUCT,
	SIZEOF,
	XFLOAT,
	// 新增
	STATIC,
	SWITCH,
	CASE,
	DEFAULT,
	PFUNC,
	PUSH_ARGS,
	EXTERN,
	TYPEDEF,
	ENUM,
	// debuf:恢复_TEXT,_GRAPH,_GBUF
	// TEXT, GRAPH, GBUF,
	// debug:加入两个新类型 (154,155,156)
	P_CHAR,
	P_INT,
	P_LONG,
	P_FLOAT,
	P_VOID,
	P_FUNC  // 函数指针类型
};

struct stok
{
	int type;
	int val;
	int line;
	int cur_inc;
	byte name[256];
};

struct symbol
{
	int val;
	int type;
	char name[256];
};

struct svar
{
	int type;
	int bytes;
	int addr;
	int ret_addr;
	int func_id;
	int param[10];
	int attrib[10];
	char name[32];
	int type0;
	// 函数指针数组支持
	int fptr_funcs[64];  // 函数指针数组中的函数var索引
	int fptr_count;      // 函数指针数组中的函数数量
	int fptr_ret_type;   // 函数返回类型
	int fptr_param_count;// 函数参数个数
};

struct sstruct
{
	struct svar member[32];
	int bytes;
	int members;
	char name[32];
};

// typedef 类型别名结构
struct stype
{
	char name[32];		// 别名名称
	int base_type;		// 基础类型 (XCHAR, XINT, XLONG, XFLOAT, XVOID, STRUCT)
	int ptr_level;		// 指针级别 (0=非指针, 1=一级指针, 2=二级指针)
	int struct_idx;		// 如果是 struct 类型，存储 struct 索引，否则为 -1
	int type;			// 完整类型编码 (如 VCHAR, VINT, P_CHAR 等)
	int bytes;			// 类型大小
	// 数组类型支持
	int is_array;		// 是否是数组类型 (0=非数组, 1=数组)
	int array_dims;		// 数组维度数量
	int array_size[8];	// 各维度的数组大小 (最多支持8维)
};

// enum 枚举常量结构
struct senum_const
{
	char name[32];		// 枚举常量名称
	int value;			// 枚举值
};

struct sbackblank
{
	int blank;
	int var;
};

#define MAX_WATCH 16
typedef struct
{
	byte name[32 + 1 + 32 + 1];
	byte format[8];
	int addr;
	int bytes;
} WATCH;
extern WATCH watch[MAX_WATCH];
extern int cur_watch;

typedef struct stok TOKEN;
typedef struct symbol SYMBOL;
typedef struct svar VAR;
typedef struct sbackblank BACKBLANK;

extern int debug;
extern int sysvoid[];
extern int endcode;
extern int main_blank, cur_func, load_blank;
extern TOKEN tok;
extern byte *prog;
extern int cur_label;
extern int var_addr;
extern int cur_var, cur_xvar, cur_xlabel, cur_struct, cur_funcid, cur_bblank;
extern char *opcode;
extern int curr_op;
extern int total_sym;
extern int is_addr_of_local;  // 标记是否在表达式中取了局部变量的地址
extern VAR var[16384];
extern VAR xvar[256 * 8];
extern VAR xlabel[256 * 8];
extern BACKBLANK bblank[1024];
extern SYMBOL TEMP[256];
extern struct sstruct dstruct[50];
extern struct stype dtype[100];
extern int cur_dtype;
extern struct senum_const enum_const[500];
extern int cur_enum_const;
extern int labelnum;
extern int have_func, in_func;
extern char all_in_ram;
extern char have_set_graph;
extern byte ScreenWidth, ScreenHeight, ColorBit, PenType, RamBits, AutoScreen;
extern int source_encoding;

extern void code();
extern void token_init();
extern void con_init();
extern int con_token();
extern void pre_ctrl();
extern void get_token();
extern void get_tokenv();
extern void del_token();
extern void put_token();
extern void include();
extern char *getIncName();
extern void IncFree();
extern void eval();
extern void eval0();
extern int coneval(char *ff);
extern void sys_void_call(int fnum);
extern int user_void_call(int fnum);
extern void cexit();
#define _USE_ERROR_EX 0
#if _USE_ERROR_EX == 1
#define serror(error, line) ex_serror(error, line, __FILE__, __LINE__)
extern void ex_serror(int error, int line, char *fname, int fline);
#else
extern void serror(int error, int line);
#endif
extern void serrors(int error, int line, char *name);
extern void swarning(int error, int line);
extern void declare();
extern int keystruct(int flag);
extern int find_var(char *name);
extern int find_xvar(char *name);
extern int find_member(char *name, int snum);
extern int find_struct(char *name);
extern int find_dtype(char *name);
extern int find_enum_const(char *name);
extern void keyenum();
extern void keytypedef();
extern int sys_func(char *name);
extern void keyfunc();
extern int compile_struct_call(int func_idx);
extern int compile_struct_return_copy(int func_idx);
