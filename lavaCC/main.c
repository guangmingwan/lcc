#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include "config.h"
#include "code.h"
#include "debug.h"
#include "native.h"
#include "stmt.h"

/* 从 pre.c 导入的函数 */
extern char *get_filename(const char *path);
extern int convert_lava_directives(const char *infile, const char *outfile, int debug_verbose);
extern int restore_lava_directives(const char *infile, const char *outfile, const char *src_name, int debug_verbose);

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

/* 从 decl.c 导入的函数 */
extern int declvar(int flag);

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
/* ==================== Native 编译辅助函数 ==================== */

/*
 * 替换文件扩展名
 * path: 输入路径
 * ext: 新扩展名（含点号，如 ".s"）
 * out: 输出缓冲区
 */
static void replace_ext(const char *path, const char *ext, char *out)
{
	int i, len;
	strcpy(out, path);
	len = strlen(out);
	for (i = len - 1; i >= 0; i--) {
		if (out[i] == '/') break;
		if (out[i] == '.') {
			out[i] = 0;
			break;
		}
	}
	strcat(out, ext);
}

/*
 * 去掉文件扩展名（用于生成可执行文件名）
 */
static void strip_ext(const char *path, char *out)
{
	int i, len;
	strcpy(out, path);
	len = strlen(out);
	for (i = len - 1; i >= 0; i--) {
		if (out[i] == '/') break;
		if (out[i] == '.') {
			out[i] = 0;
			break;
		}
	}
}

/*
 * 查找 liblava-rt.a 运行时库路径
 * 查找顺序：
 *   1. lc 编译器同目录（安装场景）
 *   2. 当前工作目录
 *   3. 源文件同目录
 * 返回 1 找到，0 未找到
 */
static int find_runtime_lib(const char *lc_path, const char *src_path, char *out)
{
	const char *candidates[] = {
		NULL,  /* 动态填充：lc 同目录 */
		"liblava-rt.a",
		NULL,  /* 动态填充：源文件同目录 */
		NULL
	};
	char buf[MAX_PATH];
	const char *dir;
	int i;

	/* 1. lc 编译器所在目录 */
	dir = lc_path;
	for (i = strlen(dir) - 1; i >= 0; i--) {
		if (dir[i] == '/' || dir[i] == '\\') break;
	}
	if (i >= 0) {
		strncpy(buf, dir, i);
		buf[i] = 0;
	} else {
		buf[0] = '.';
		buf[1] = 0;
	}
#ifdef _WIN32
	sprintf(out, "%s\\liblava-rt.a", buf);
#else
	sprintf(out, "%s/liblava-rt.a", buf);
#endif
	if (debug_verbose) printf("[DEBUG] Checking runtime: %s\n", out);
	{
		FILE *f = fopen(out, "rb");
		if (f) { fclose(f); return 1; }
	}

	/* 2. 当前工作目录 */
	strcpy(out, "liblava-rt.a");
	if (debug_verbose) printf("[DEBUG] Checking runtime: %s\n", out);
	{
		FILE *f = fopen(out, "rb");
		if (f) { fclose(f); return 1; }
	}

	/* 3. 源文件同目录 */
	dir = src_path;
	for (i = strlen(dir) - 1; i >= 0; i--) {
		if (dir[i] == '/' || dir[i] == '\\') {
			strncpy(buf, dir, i);
			buf[i] = 0;
#ifdef _WIN32
			sprintf(out, "%s\\liblava-rt.a", buf);
#else
			sprintf(out, "%s/liblava-rt.a", buf);
#endif
			if (debug_verbose) printf("[DEBUG] Checking runtime: %s\n", out);
		{
			FILE *f = fopen(out, "rb");
			if (f) { fclose(f); return 1; }
		}
			break;
		}
	}

	return 0;
}

/*
 * 获取 SDL2 链接参数
 */
static void get_sdl2_flags(char *cflags, int cflags_size, char *libs, int libs_size)
{
	FILE *pipe;

	/* 尝试 pkg-config */
	cflags[0] = 0;
	libs[0] = 0;

	#ifdef _WIN32
		/* Windows: pkg-config 可能不存在，跳过 */
		if (debug_verbose) printf("[native] Windows: 跳过 pkg-config，使用默认 SDL2 参数\n");
	#else
		/* Linux/macOS: 尝试 pkg-config */
		pipe = popen("pkg-config --cflags sdl2 2>/dev/null", "r");
		if (pipe) {
			fgets(cflags, cflags_size, pipe);
			pclose(pipe);
			/* 去掉换行 */
			{ int l = strlen(cflags); if (l > 0 && cflags[l-1] == '\n') cflags[l-1] = 0; }
		}

		pipe = popen("pkg-config --libs sdl2 2>/dev/null", "r");
		if (pipe) {
			fgets(libs, libs_size, pipe);
			pclose(pipe);
			{ int l = strlen(libs); if (l > 0 && libs[l-1] == '\n') libs[l-1] = 0; }
		}
	#endif

	/* pkg-config 没有结果，使用默认值 */
	if (cflags[0] == 0 && libs[0] == 0) {
		strcpy(libs, "-lSDL2");
		if (debug_verbose) printf("[native] 使用默认 SDL2 库: %s\n", libs);
	}
}

/*
 * Native 编译完整链路
 * 生成汇编 -> 调用 as 汇编 -> 调用 gcc 链接
 *
 * 返回 0 成功，非 0 失败
 */
static int native_build(byte *opcode_buf, int op_size, int main_bc_offset)
{
	char asm_name[MAX_PATH];
	char obj_name[MAX_PATH];
	char exe_name[MAX_PATH];
	char runtime_lib_path[MAX_PATH];
	char cmd[2048];
	char sdl_cflags[512];
	char sdl_libs[512];
	char lc_path[MAX_PATH];
	int ret;
	FILE *fp;

	/* 获取 lc 编译器路径，用于查找运行时库 */
	lc_path[0] = 0;
	GetModuleFileName(lc_path, sizeof(lc_path));

	/* 生成各阶段文件名 */
	/* ObjName 此时已经被设为 .lav 文件名 */
	replace_ext(ObjName, ".s", asm_name);
	replace_ext(ObjName, ".o", obj_name);
	strip_ext(ObjName, exe_name);

	printf("[native] target=%s\n", target_arch);

	/* === 步骤1：生成汇编文件 === */
	printf("[native] Generating assembly: %s\n", asm_name);
	fp = fopen(asm_name, "w");
	if (!fp) {
		printf("错误：无法创建汇编文件 %s\n", asm_name);
		return 1;
	}
	fprintf(fp, "# LavaX Native Compilation Output\n");
	fprintf(fp, "# Source: %s\n", SrcName);
	fprintf(fp, "# Target: %s\n", target_arch);
	fprintf(fp, "# Bytecode size: %d bytes\n\n", op_size);

	bc_to_asm(opcode_buf, op_size, fp, target_arch, main_bc_offset);
	fclose(fp);

	/* 如果只要汇编，到这里就结束 */
	if (emit_asm) {
		printf("[native] Assembly output: %s\n", asm_name);
		return 0;
	}

	/* === 步骤2：查找运行时库 === */
	if (!find_runtime_lib(lc_path, SrcName, runtime_lib_path)) {
		printf("错误：找不到运行时库 liblava-rt.a\n");
		printf("  请先编译运行时库: make lava-rt\n");
		return 1;
	}
	printf("[native] Runtime library: %s\n", runtime_lib_path);

	/* === 步骤3：汇编 === */
	snprintf(cmd, sizeof(cmd), "gcc --version");
	ret = system(cmd);
	if (ret != 0) {
		printf("错误：获取 gcc 版本失败 (code %d)\n", ret);
		return 1;
	}
	/* 如果启用调试，使用 gcc 而不是 as，以便正确处理 .loc 指令并生成 DWARF 调试信息 */
	if (generate_ldb) {
		/* 使用 gcc 汇编，保留调试信息 */
		snprintf(cmd, sizeof(cmd), "gcc -c -x assembler-with-cpp -o %s %s 2>&1", obj_name, asm_name);
	} else {
		/* 不调试，使用 as 直接汇编 */
		snprintf(cmd, sizeof(cmd), "as -o %s %s 2>&1", obj_name, asm_name);
	}
	if (debug_verbose) printf("[DEBUG] CMD: %s\n", cmd);
	printf("[native] Assembling...\n");
	printf("Executing: %s\n", cmd);
	//print gcc version
	

	ret = system(cmd);
	if (ret != 0) {
		printf("错误：汇编失败 (code %d)\n", ret);
		return 1;
	}
	printf("[native] Object file: %s\n", obj_name);

	/* === 步骤4：链接 === */
	get_sdl2_flags(sdl_cflags, sizeof(sdl_cflags), sdl_libs, sizeof(sdl_libs));

	snprintf(cmd, sizeof(cmd),
		"gcc %s -o \"%s\" \"%s\" \"%s\" -lm -lpthread %s",
		sdl_cflags, exe_name, obj_name, runtime_lib_path, sdl_libs);
	if (debug_verbose) printf("[DEBUG] CMD: %s\n", cmd);
	printf("[native] Linking...\n");
	printf("Executing: %s\n", cmd);
	ret = system(cmd);
	if (ret != 0) {
		printf("错误：链接失败 (code %d)\n", ret);
		remove(obj_name);
		return 1;
	}
	printf("[native] Executable: %s\n", exe_name);

	/* 删除中间产物 */
	if (!debug_verbose) {
		remove(obj_name);
		remove(asm_name);
	}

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
			
			// 输出逻辑：根据模式决定输出什么
			// 1. native: 调用 native_build() 完成汇编/链接
			// 2. 非native: 只输出字节码

			if (native_mode) {
				if (native_build((byte*)opcode, curr_op, main_addr) != 0) {
					have_err = 1;
					printf("PASS FAIL! (native build error)\n");
					cexit();
					return 1;
				}
			} else {
				if ((fp = fopen(ObjName, "wb")) != NULL)
				{
					fwrite(opcode, 1, curr_op, fp);
					fclose(fp);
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
