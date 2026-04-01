#include "../common/platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "code.h"

// ANSI 颜色代码
#define COLOR_RESET "\033[0m"
#define COLOR_RED "\033[31m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_GREEN "\033[32m"

extern char CppName[MAX_PATH];
extern int have_err;

// 是否启用颜色输出
static int use_color = 0;

// 初始化颜色设置（检测终端是否支持颜色）
static void init_color()
{
	static int initialized = 0;
	if (!initialized)
	{
		char *term = getenv("TERM");
		// 当 TERM 不是 dumb 且输出到终端时启用颜色
		use_color = (term && strcmp(term, "dumb") != 0 && isatty(1));
		initialized = 1;
	}
}

static char *e[] = {
	// 0
	"内存分配错误",
	"0x 后无数字",
	"错误的八进制数字",
	"非法字符",
	// 4
	"注释非正常结束",
	"非法语句",
	"括号不配对",
	"语法错误",
	// 8
	"=左边操作数必须是变量",
	"空字符",
	"表达式太复杂",
	"除 0 错",
	// 12
	"语句结尾无;",
	"非法运算符",
	"非法变量名",
	"变量区空间不足",
	// 16
	"变量重复定义",
	"未定义的变量",
	"长字符",
	"复合语句缺少}",
	// 20
	"函数重复定义",
	"局部变量太多",
	"参数太多",
	"全局变量必须定义在所有函数前",
	// 24
	"函数嵌套",
	"该语句只能用在函数体内",
	"非法函数名",
	"未定义的函数",
	// 28
	"自定义函数不能出现在表达式中",
	"参数不足",
	"堆栈空间不足",
	"continue 不在循环体中",
	// 32
	"++后面是非法地址",
	"--后面是非法地址",
	"数组超过 8 维",
	"数组维数不符",
	// 36
	"void 函数不能出现在表达式中",
	"字符串太长",
	"字符串非法运算",
	"局部变量应定义在{}内开始处!",
	// 40
	"void 函数不能返回值",
	"函数必须有返回值",
	"错误的预定义",
	"数组数据超长",
	// 44
	"无效的++或--操作",
	"该语句只能用在函数体外",
	"标号重复定义",
	"标号不存在",
	// 48
	"重定义内部函数",
	"struct 必须指定名称",
	"结构未定义",
	"结构成员重复定义",
	// 52
	"结构重复定义",
	"未定义的结构",
	"不存在的结构成员",
	"程序无法全部载入内存",
	// 56
	"数组不能做形参",
	"结构不能做形参",
	"结构成员数超过 32 个",
	"结构种类过多",
	// 60
	"float 超范围",
	"非法指数",
	"非法操作 float 型",
	"不支持的类型转换",
	// 64
	"#if 不配对",
	"未解决的符号",
	"无法打开包含文件",
	"此处不可用 break",
	// 68
	"请使用指针 [下标] 代替指针 + 下标!",
	"69:预留错误",
	"与 C 不兼容的指针用法!",
	"结构体成员被当成 (char*) 使用!",
	// 72
	"int*,long*或 float*暂不可做+= -= ++ --以外的计算!",
	"暂时禁止 int*,long*或 float*数组!",
	"int*,long*或 float*赋值不匹配!",
	"void 不能做为变量类型!",
	// 76
	"case 和 default 只能出现在 switch 内部!",
	"case 后只能是常量!",
	"switch 最多嵌套 10 层!",
	"case 最多可以 1023 个!",
	// 80
	"#watch 最多 16 个变量!",
	"#watch 格式符只支持%c,%d,%x,%X,%f,%s!",
	"函数参数遮蔽全局变量",
	"局部变量遮蔽全局变量",
	// 84
	"?:表达式缺少':'!",
	"?:表达式最多嵌套 10 层!",
	"?:表达式的':'过多",
	"返回值与函数定义的返回类型不匹配",
	// 88
	"函数返回了局部变量的地址",
	"无效的虚拟码",
	"栈深度超过了5层！",
	"",
};

void cexit()
{
	extern char CppName[];
	extern char *initvar;
	extern int have_err;
	// 编译出错时保留预处理文件 (.i)，便于调试
	// 编译成功时删除预处理文件
	if (have_err && CppName[0])
	{
		// 出错时保留文件
	}
	else if (CppName[0])
	{
		remove(CppName);
	}
	if (prog)
		free(prog);
	if (opcode)
		free(opcode);
	if (initvar)
		free(initvar);
	IncFree();
	exit(have_err ? 1 : 0);
}

#if _USE_ERROR_EX == 1
void ex_serror(int error, int line, char *fname, int fline)
{
	if (fline > 0)
		printf("%s@%d\n", fname, fline);
#else
void serror(int error, int line)
{
#endif
	init_color();
	// VSCode 终端可点击格式: 文件名:行号:列号: error: 消息
	// 同时保留颜色输出便于阅读
	char error_msg[256];
	//char* gbk_error = utf8_to_gb_static("出错1"); // Windows 平台将错误消息转换为 GBK 编码，确保在终端正确显示中文
	if (line > 0) {
		#ifdef _WIN32
		sprintf(error_msg,"%s:%d:1: %serror%s: %s\n", getIncName(), line, COLOR_RED, COLOR_RESET,  utf8_to_gb_static(e[error]));
		#else
		sprintf(error_msg,"%s:%d:1: %serror%s: %s\n", getIncName(), line, COLOR_RED, COLOR_RESET,  e[error]);
		#endif
    	//printf("%s:%d:1: %serror%s: %s\n", getIncName(), line, COLOR_RED, COLOR_RESET, gbk_error);
		
	} else {
		sprintf(error_msg,"[%serror%s: %s\n", COLOR_RED, COLOR_RESET, e[error]);
	}
	printf("%s", error_msg);

	have_err++;
	cexit();
}

void serrors(int error, int line, char *name)
{
	init_color();
	// VSCode 终端可点击格式
	char error_msg[256];
	if (line > 0)
		sprintf(error_msg,"%s:%d:1: %serror%s: %s \"%s\"\n", getIncName(), line, COLOR_RED, COLOR_RESET, e[error], name);
	else
		sprintf(error_msg,"%serror%s: %s \"%s\"\n", COLOR_RED, COLOR_RESET, e[error], name);
	printf("%s", error_msg);
	
	have_err++;
	cexit();
}

void swarning(int error, int line)
{
	init_color();
	// VSCode 终端可点击格式
	char error_msg[256];
	if (line > 0)
		
		#ifdef _WIN32
		sprintf(error_msg,"%s:%d:1: " COLOR_YELLOW "warning" COLOR_RESET ": %s\n", getIncName(), line, utf8_to_gb_static(e[error]));
		#else
		sprintf(error_msg,"%s:%d:1: " COLOR_YELLOW "warning" COLOR_RESET ": %s\n", getIncName(), line, e[error]);
		#endif
	else
		sprintf(error_msg,"%swarning%s: %s\n", COLOR_YELLOW, COLOR_RESET, e[error]);
	printf("%s", error_msg);
}
