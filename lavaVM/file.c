/**
 * @file file.c
 * @brief LavaX 虚拟机文件系统模块
 *
 * 本模块实现了 LavaX 虚拟机的文件操作功能，包括：
 * - 文件的打开、关闭、读写操作
 * - 目录的创建、切换、遍历
 * - 路径格式化和转换
 * - 配置文件读取
 *
 * 文件系统采用虚拟路径机制，将 LavaX 程序的相对路径映射到
 * 主机系统的实际路径，实现跨平台文件访问。
 *
 * @note 文件句柄使用 0x80 + index 的编码方式，便于与普通数值区分
 * @note 支持最多 MAX_OPEN_FILE (16) 个同时打开的文件
 */

#include <stdint.h>
#include <stdio.h>
#include <sys/stat.h>
#include <string.h>
#include "define.h"

#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#else
#include <dirent.h>
#endif

/*============================================================================
 * 常量定义
 *============================================================================*/

/** @brief 最大同时打开文件数量 */
#define MAX_OPEN_FILE 16

/** @brief 目录操作失败返回值 */
#define DIR_FAIL 0

/** @brief 目录操作成功返回值 */
#define DIR_SUC 1

/** @brief LavaX 真值 (32位全1) */
#define LTRUE 0xffffffff

/** @brief LavaX 假值 (0) */
#define LFALSE 0

/*============================================================================
 * 全局变量
 *============================================================================*/

/** @brief LavaX 程序默认根目录路径 */
const char ProgramRoot[]="LavaXOS/PROGRAM/";

/** @brief 文件句柄数组，存储已打开文件的 FILE 指针 */
FILE *fhandle[MAX_OPEN_FILE];

/** @brief 文件任务级别数组，记录每个文件所属的任务 */
byte ftask[MAX_OPEN_FILE];

/** @brief 当前操作文件名（完整路径） */
char FileName[I_MAX_PATH];

/** @brief 当前工作目录（相对路径，无尾部斜杠） */
char CD[I_MAX_PATH];

/** @brief LavaX 程序根目录（带尾部斜杠） */
char RootPath[I_MAX_PATH];

/** @brief 用户主目录路径 */
char HomePath[I_MAX_PATH];

/** @brief 共享目录路径 */
char SharePath[I_MAX_PATH];

/** @brief 当前可执行文件路径 */
char MePath[I_MAX_PATH];

/*============================================================================
 * 外部变量声明
 *============================================================================*/

/** @brief RAM 位宽 (16位或32位) */
extern int RamBits;

/** @brief 求值栈顶指针 */
extern byte eval_top;

/** @brief 求值栈基址 */
extern a32 eval_stack;

/** @brief 基址指针 */
extern a32 *bp;

/** @brief 通用寄存器/返回值 */
extern int32_t a1;

/** @brief 详细模式标志：启用后输出调试信息到控制台 */
extern int verbose_mode;

/*============================================================================
 * 外部函数声明
 *============================================================================*/

#ifdef _WIN32
/** @brief 设置系统显示宽度 (Windows专用) */
void SetSysWidth(int w);

/** @brief 设置系统显示高度 (Windows专用) */
void SetSysHeight(int h);
#endif

/** @brief 从求值栈获取值 */
extern void get_val();

/** @brief 将值存入求值栈 */
extern void put_val();

/** @brief UTF-8 转 GBK 编码 */
extern int utf8_to_gb(char* utf8, char* gb);

/** @brief GBK 转 UTF-8 编码 */
extern int gb_to_utf8(char* gb, char* utf8);

/*============================================================================
 * 编码转换辅助函数
 *============================================================================*/

/**
 * @brief 以 GBK 编码打开文件
 *
 * 在 Linux 系统上，文件名通常使用 UTF-8 编码，而 LavaX 程序使用 GBK 编码。
 * 此函数自动处理编码转换，确保文件能正确打开。
 *
 * @param filename GBK 编码的文件名
 * @param mode 打开模式字符串
 * @return FILE* 文件指针，失败返回 NULL
 */
FILE* fopen_gb(char* filename, char* mode)
{
#ifdef _WIN32
	return fopen(filename, mode);
#else
	char utf8_name[1024];
	gb_to_utf8(filename, utf8_name);
	return fopen(utf8_name, mode);
#endif
}

/*============================================================================
 * 字符串安全操作函数
 *============================================================================*/

#ifdef _WIN32
/**
 * @brief 安全字符串拷贝 (Windows 版本)
 * @param dest 目标缓冲区
 * @param src 源字符串
 * @param n 目标缓冲区大小
 * @return 拷贝结果状态码
 */
static int my_strlcpy(char* dest, char* src, int n)
{
	return strcpy_s(dest, n, src);
}

/**
 * @brief 安全字符串连接 (Windows 版本)
 * @param dest 目标缓冲区
 * @param src 源字符串
 * @param n 目标缓冲区大小
 * @return 连接结果状态码
 */
static int my_strlcat(char* dest, char* src, int n)
{
	return strcat_s(dest, n, src);
}
#else
/**
 * @brief 安全字符串拷贝 (POSIX 版本)
 *
 * 将源字符串拷贝到目标缓冲区，确保不会发生缓冲区溢出。
 * 如果源字符串长度超过缓冲区大小，则截断并添加空终止符。
 *
 * @param dest 目标缓冲区
 * @param src 源字符串
 * @param n 目标缓冲区大小
 * @return 实际拷贝的字符数或源字符串长度
 */
static int my_strlcpy(char* dest, char* src, int n)
{
	int len=strlen(src);
	if (len<n) {
		strcpy(dest,src);
		return len;
	}
	memcpy(dest,src,n-1);
	dest[n-1]=0;
	return n;
}

/**
 * @brief 安全字符串连接 (POSIX 版本)
 *
 * 将源字符串连接到目标字符串末尾，确保不会发生缓冲区溢出。
 *
 * @param dest 目标缓冲区（已包含字符串）
 * @param src 源字符串
 * @param n 目标缓冲区大小
 * @return 连接后的字符串长度
 */
static int my_strlcat(char* dest, char* src, int n)
{
	int len1=strlen(dest);
	int len2=strlen(src);
	if (len1+len2<n) {
		strcpy(dest+len1,src);
		return len1+len2;
	}
	if (len1<n) {
		memcpy(dest+len1,src,n-1-len1);
		dest[n-1]=0;
	}
	return len1+len2;
}
#endif

/*============================================================================
 * 根路径管理
 *============================================================================*/

/**
 * @brief 设置 LavaX 程序根目录
 *
 * 设置虚拟机的工作根目录，所有相对路径都将基于此目录解析。
 * 如果传入的目录路径不以斜杠结尾，会自动添加。
 *
 * @param dir 根目录路径
 * @return int 成功返回 1，失败返回 0
 */
int SetRoot(char *dir)
{
	char tempcd[I_MAX_PATH];
	int len;

	if (dir==NULL || dir[0]==0)
		return 0;
	if (my_strlcpy(tempcd,dir,I_MAX_PATH)>=I_MAX_PATH)
		return 0;

	len=strlen(tempcd);
	if (tempcd[len-1]!='/' &&  tempcd[len-1]!='\\') {
		if (len+1>=I_MAX_PATH)
			return 0;
		tempcd[len]='/';
		tempcd[len+1]=0;
	}
	CD[0]=0;
	strcpy(RootPath,tempcd);
	return 1;
}

/**
 * @brief 根据 .lav 文件路径设置根目录
 *
 * 如果 .lav 文件位于 LavaXOS/PROGRAM/ 目录下，
 * 则自动将该目录的父目录设为根目录。
 *
 * @param lav .lav 文件的完整路径
 */
void SetLavRoot(char *lav)
{
	char *p;
	if (strstr(lav,ProgramRoot)==lav) {

		p=strrchr(lav,'/');
		if (p) {
			*p=0;
			SetRoot(lav);
			*p='/';
		}
	}
}

/*============================================================================
 * 虚拟文件系统初始化
 *============================================================================*/

/**
 * @brief 初始化虚拟文件系统
 *
 * 清空文件句柄数组，重置当前工作目录。
 */
static void InitVFS()
{
	memset(fhandle,0,sizeof(fhandle));
	CD[0]=0;
}

/**
 * @brief 文件系统初始化入口
 *
 * 初始化虚拟文件系统，设置默认根目录为 "LavaXOS"。
 */
void filesys_init()
{
	InitVFS();
	SetRoot("LavaXOS");
}

/*============================================================================
 * 路径处理辅助函数
 *============================================================================*/

/**
 * @brief 目录向上跳转（cd ..）
 *
 * 将目录路径向上提升一级，即移除最后一个路径分量。
 * 例如："/home/user/docs" -> "/home/user"
 *
 * @param dirname 目录路径（会被修改）
 */
static void my_cdup(char *dirname)
{
	int i;
	
	i=strlen(dirname)-1;
	// 从末尾向前查找最后一个 '/'
	while (i>=0) {
		if (dirname[i]=='/') {
			dirname[i+1]=0;
			return;
		}
		i--;
	}
	dirname[0]=0;
}

/**
 * @brief 将相对路径转换为绝对路径（使用指定根目录）
 *
 * 将相对路径与根目录拼接，生成完整的绝对路径。
 * 同时将所有反斜杠转换为正斜杠，保证路径格式统一。
 *
 * @param src 相对路径
 * @param obj 输出缓冲区，存储转换后的绝对路径
 * @param root 根目录路径
 */
static void true_name_0(char *src,char *obj,char *root)
{
	char c;

	strcpy(obj,root);
	if (my_strlcat(obj,src,I_MAX_PATH)>=I_MAX_PATH) { // 防止缓冲区溢出
		obj[0]=0;
		return;
	}
	for (;;) {
		c=*obj;
		if (c==0) break;
		if (c=='\\') *obj='/';  // 统一使用正斜杠
		obj++;
	}
}

/**
 * @brief 将相对路径转换为绝对路径（使用默认根目录）
 *
 * 使用全局 RootPath 作为根目录，将相对路径转换为绝对路径。
 *
 * @param src 相对路径
 * @param obj 输出缓冲区，存储转换后的绝对路径
 */
static void true_name(char *src,char *obj)
{
	true_name_0(src,obj,RootPath);
}

/**
 * @brief 路径格式化
 *
 * 将相对路径转换为规范的路径格式，处理以下情况：
 * - "." 当前目录
 * - ".." 上级目录
 * - 连续的斜杠
 * - 非法字符（冒号、反斜杠）
 *
 * @param dirname 输入的相对路径
 * @param tempcd 输出缓冲区，存储格式化后的路径
 * @return int 0 表示成功，1 表示路径非法
 */
static int my_pathformat(char *dirname,char *tempcd)
{
	char c,flag;
	int i,j;
	
	if (dirname[0]=='/') {
		j=0;
		i=1;
	} else {
		strcpy(tempcd,CD);
		j=strlen(tempcd);
		if (j) tempcd[j++]='/';
		i=0;
	}
	flag=1;
	for (;j<I_MAX_PATH;) {
		c=dirname[i++];
		if (c==0) break;
		if (c=='.' && flag) {
			c=dirname[i++];
			if (c==0) break;
			else if (c=='/') {
				;  // "./" 表示当前目录，跳过
			} else if (c=='.') {
				c=dirname[i++];
				if (c==0 || c=='/') {
					// ".." 表示上级目录
					tempcd[j]=0;
					my_cdup(tempcd);
					j=strlen(tempcd);
					if (c==0) break;
				} else return 1;  // "..." 或更多点，非法路径
			} else return 1;  // ".x" 非法路径
		} else if (c=='/') {
			if (flag==0) tempcd[j++]=c; // 添加斜杠（跳过连续斜杠）
			flag=1;
		} else if (c==':' || c=='\\') {
			return 1;  // 冒号和反斜杠视为非法字符
		} else {
			tempcd[j++]=c;
			flag=0;
		}
	}
	if (j>=I_MAX_PATH) // 防止缓冲区溢出
		return 1;
	if (j>0 && tempcd[j-1]=='/') j--;  // 移除尾部斜杠
	tempcd[j]=0;
	return 0;
}

/*============================================================================
 * 目录操作函数
 *============================================================================*/

/**
 * @brief 切换当前工作目录
 *
 * 将虚拟机的当前工作目录切换到指定目录。
 * 首先验证路径合法性，然后检查目录是否存在。
 *
 * @param dirname 目标目录路径（相对路径）
 * @return int 成功返回 0，失败返回 1
 */
int my_chdir(char *dirname)
{
	char tempcd[I_MAX_PATH],truecd[I_MAX_PATH];
	struct stat st;

	if (my_pathformat(dirname,tempcd)) return 1;
	true_name(tempcd,truecd);
#ifdef _WIN32
	if (stat(truecd,&st)) return 1;
#else
	char utf8_name[1024];
	gb_to_utf8(truecd, utf8_name);
	if (stat(utf8_name,&st)) return 1;
#endif
	if (st.st_mode&S_IFDIR) {
		strcpy(CD,tempcd);
	} else return 1;	
	return 0;
}

/**
 * @brief 创建目录
 *
 * 在当前工作目录下创建新目录。
 *
 * @param dirname 目录名称（相对路径）
 * @return int 成功返回 0，失败返回 1
 */
int my_mkdir(char *dirname)
{
	char tempcd[I_MAX_PATH],truecd[I_MAX_PATH];

	if (my_pathformat(dirname,tempcd)) return 1;
	true_name(tempcd,truecd);

#ifdef _WIN32
	if (_mkdir(truecd)) return 1;
#else
	char utf8_name[1024];
	gb_to_utf8(truecd, utf8_name);
	if (mkdir(utf8_name,0)) return 1;
#endif
	return 0;
}

/*============================================================================
 * 文件模式处理
 *============================================================================*/

/**
 * @brief 检查并转换文件打开模式
 *
 * LavaX 的 "r" 模式等同于标准 C 的 "rb" 模式（二进制读取）。
 * 此函数将文本模式转换为二进制模式。
 *
 * @param mode 原始模式字符串
 * @return char* 转换后的模式字符串
 */
static char* check_mode(char *mode)
{
	// LAVA 的 r 模式等同于 rb（二进制读取）
	static char* smode[] = { "r","rb","r+","rb+","w","wb","w+","wb+","a","ab","a+","ab+" };
	int i;
	for (i = 0; i < 12; i+=2) {
		if (!strcmp(mode, smode[i])) {
			return smode[i + 1];
		}
	}
	return mode;
}

/*============================================================================
 * 字节码执行辅助函数
 *============================================================================*/

/**
 * @brief 从求值栈获取文件打开模式
 *
 * 从字节码求值栈中弹出文件打开模式字符串，
 * 并通过 check_mode 进行模式转换。
 *
 * @return char* 转换后的模式字符串
 */
static char *get_open_mode()
{
	a32 str;

	get_val();
	if (RamBits>16) str=a1&0xffffff;
	else str=(word)a1;
	return check_mode((char*)lRam+str);
}

/**
 * @brief 从求值栈获取文件名
 *
 * 从字节码求值栈中弹出文件名字符串，
 * 进行路径格式化和转换，结果存入 FileName。
 */
static void get_name()
{
	a32 str;
	char tempcd[I_MAX_PATH];

	get_val();
	if (RamBits>16) str=a1&0xffffff;
	else str=(word)a1;
	if (my_pathformat((char*)lRam+str,tempcd))
		FileName[0]=0;
	else
		true_name(tempcd,FileName);
}

/**
 * @brief 获取可执行文件名
 *
 * 获取当前正在执行的 .lav 文件名。
 * 实际上就是调用 get_name() 从求值栈获取文件名。
 */
void get_exe_name()
{
	get_name();
}

/*============================================================================
 * 文件操作字节码实现
 *============================================================================*/

/**
 * @brief 字节码：打开文件 (fopen)
 *
 * 从求值栈获取文件名和打开模式，打开文件并返回文件句柄。
 * 文件句柄使用 0x80 + index 编码，范围 0x80-0x8F。
 *
 * @note 最多支持 16 个同时打开的文件
 */
void c_fopen()
{
	FILE *fp;
	char *mode;
	int i;
	byte this_file;

	mode=get_open_mode();
	get_name();
	// 查找空闲的文件句柄槽位
	for (i=0;i<MAX_OPEN_FILE;i++) if (fhandle[i]==0) break;
	if (i==MAX_OPEN_FILE) {
		if (verbose_mode) mylog("[IO] fopen FAILED: no more file handles (max %d)\n", MAX_OPEN_FILE);
		a1=0;
		put_val();
		return;
	}
	this_file=i;
	if (!FileName[0]) fp=NULL; // 空文件名
	else {
		struct stat st;
#ifdef _WIN32
		// 检查是否为目录（不能打开目录作为文件）
		if (!stat(FileName, &st) && (st.st_mode & S_IFDIR)) {
			fp = NULL;
		}
		else {
			fp = fopen(FileName, mode);
		}
#else
		char utf8_name[1024];
		gb_to_utf8(FileName, utf8_name);
		if (!stat(utf8_name, &st) && (st.st_mode & S_IFDIR)) {
			fp = NULL;
		}
		else {
			fp = fopen(utf8_name, mode);
		}
#endif
	}
	if (fp==NULL) {
		if (verbose_mode) mylog("[IO] fopen FAILED: %s (mode: %s)\n", FileName, mode);
		a1=0;
		put_val();
		return;
	}
	fhandle[this_file]=fp;
	ftask[this_file]=task_lev;  // 记录任务级别
	a1=this_file|0x80;  // 句柄编码：0x80 + index
	put_val();
}

/**
 * @brief 检查文件句柄有效性
 *
 * 从求值栈弹出文件句柄，验证其有效性。
 * 有效句柄范围：0x80-0x8F，且对应的文件已打开。
 *
 * @return int 文件句柄索引，无效返回 -1
 */
static int check_handle()
{
	byte t;
	get_val();
	t=(byte)a1;
	if (t>=0x80 && t<0x80+MAX_OPEN_FILE) {
		t&=0x7f;
		if (fhandle[t]) {
			return t;
		}
	}
	return -1;
}

/**
 * @brief 获取文件指针
 *
 * 从求值栈弹出文件句柄，返回对应的 FILE 指针。
 *
 * @return FILE* 文件指针，无效返回 NULL
 */
static FILE *get_handle()
{
	int t;
	t=check_handle();
	if (t>=0) {
		return fhandle[t];
	}
	return NULL;
}

/**
 * @brief 字节码：关闭文件 (fclose)
 *
 * 从求值栈弹出文件句柄，关闭对应的文件。
 */
void c_fclose()
{
	int t;

	t=check_handle();
	if (t>=0) {
		fclose(fhandle[t]);
		fhandle[t]=NULL;
	}
}

/**
 * @brief 字节码：关闭所有文件
 *
 * 关闭当前任务打开的所有文件。
 * 只关闭 ftask 与当前任务级别匹配的文件。
 */
void c_closeall()
{
	int i;

	for (i=0;i<MAX_OPEN_FILE;i++) {
		if (fhandle[i]) {
			if (ftask[i]==task_lev) { // 只关闭当前任务打开的文件
				fclose(fhandle[i]);
				fhandle[i]=NULL;
			}
		}
	}
}

/**
 * @brief 字节码：读取文件 (fread)
 *
 * 从文件中读取指定字节数的数据到内存缓冲区。
 * 求值栈参数（从顶到底）：文件句柄、缓冲区地址、未知参数、读取长度
 *
 * @note 返回实际读取的字节数
 */
void c_fread()
{
	FILE *fp;
	a32 len,str;

	fp=get_handle();
	if (!fp) {
		eval_top-=12;  // 弹出多余的栈元素
		a1=0;
		put_val();
		return;
	}
	get_val();
	if (RamBits>16) len=a1&0xffffff;
	else len=(word)a1;
	get_val();  // 跳过一个参数（可能是 count）
	get_val();
	if (RamBits>16) str=a1&0xffffff;
	else str=(word)a1;
	a1=fread(lRam+str,1,len,fp);
	put_val();
}

/**
 * @brief 字节码：写入文件 (fwrite)
 *
 * 将内存缓冲区的数据写入文件。
 * 求值栈参数（从顶到底）：文件句柄、缓冲区地址、未知参数、写入长度
 *
 * @note 返回实际写入的字节数
 */
void c_fwrite()
{
	FILE *fp;
	a32 len,str;

	fp=get_handle();
	if (!fp) {
		eval_top-=12;  // 弹出多余的栈元素
		a1=0;
		put_val();
		return;
	}
	get_val();
	if (RamBits>16) len=a1&0xffffff;
	else len=(word)a1;
	get_val();  // 跳过一个参数
	get_val();
	if (RamBits>16) str=a1&0xffffff;
	else str=(word)a1;
	a1=fwrite(lRam+str,1,len,fp);
	put_val();
}

/**
 * @brief 字节码：文件定位 (fseek)
 *
 * 设置文件指针的位置。
 * 求值栈参数（从顶到底）：文件句柄、偏移量、起始位置模式
 *
 * 模式值：
 * - 0: SEEK_SET（文件开头）
 * - 1: SEEK_CUR（当前位置）
 * - 2: SEEK_END（文件末尾）
 */
void c_fseek()
{
	FILE *fp;
	byte mode;
	long p;

	get_val();
	mode=(byte)a1;
	get_val();
	p=a1;
	fp=get_handle();
	if (!fp || mode>2) {
		a1=-1;
		put_val();
		return;
	}
	a1=fseek(fp,p,mode);
	put_val();
}

/**
 * @brief 字节码：获取文件指针位置 (ftell)
 *
 * 返回当前文件指针相对于文件开头的偏移量。
 */
void c_ftell()
{
	FILE *fp;
	fp=get_handle();
	if (!fp) {
		a1=-1;
		put_val();
		return;
	}
	a1=ftell(fp);
	put_val();
}

/**
 * @brief 字节码：检测文件结束 (feof)
 *
 * 检测文件指针是否已到达文件末尾。
 *
 * @return 非零值表示到达文件末尾，0 表示未到达
 */
void c_feof()
{
	FILE *fp;
	fp=get_handle();
	if (!fp) {
		a1=-1;
		put_val();
		return;
	}
	a1=feof(fp);
	put_val();
}

/**
 * @brief 字节码：重置文件指针 (rewind)
 *
 * 将文件指针重置到文件开头。
 */
void c_rewind()
{
	FILE *fp;
	fp=get_handle();
	if (fp) {
		rewind(fp);
	}
}

/**
 * @brief 字节码：读取单个字符 (getc)
 *
 * 从文件中读取一个字符。
 *
 * @return 读取的字符，文件结束或错误返回 -1
 */
void c_getc()
{
	FILE *fp;
	fp=get_handle();
	if (!fp) {
		a1=-1;
		put_val();
		return;
	}
	a1=getc(fp);
	put_val();
}

/**
 * @brief 字节码：写入单个字符 (putc)
 *
 * 向文件写入一个字符。
 *
 * @return 写入的字符，错误返回 -1
 */
void c_putc()
{
	FILE *fp;
	byte c;
	fp=get_handle();
	if (!fp) {
		get_val();
		a1=-1;
		put_val();
		return;
	}
	get_val();
	c=(byte)a1;
	a1=putc(c,fp);
	put_val();
}

/*============================================================================
 * 文件系统操作字节码实现
 *============================================================================*/

/**
 * @brief 字节码：创建目录 (makedir)
 *
 * 在当前工作目录下创建新目录。
 *
 * @return 成功返回 LTRUE，失败返回 LFALSE
 */
void c_makedir()
{
	a32 str;

	get_val();
	if (RamBits>16) str=a1&0xffffff;
	else str=(word)a1;
	if (my_mkdir((char*)lRam+str)) {
		a1=LFALSE;
	} else {
		a1=LTRUE;
	}
	put_val();
}

/**
 * @brief 字节码：删除文件 (deletefile)
 *
 * 删除指定文件。
 *
 * @return 成功返回 LTRUE，失败返回 LFALSE
 */
void c_deletefile()
{
	get_name();

#ifdef _WIN32
	if (remove(FileName)==0) {
#else
	char utf8_name[1024];
	gb_to_utf8(FileName, utf8_name);
	if (remove(utf8_name)==0) {
#endif
		a1=LTRUE;
	} else {
		a1=LFALSE;
	}
	put_val();
}

/**
 * @brief 字节码：切换目录 (chdir)
 *
 * 切换当前工作目录到指定目录。
 *
 * @return 成功返回 LTRUE，失败返回 LFALSE
 */
void c_chdir()
{
	a32 str;

	get_val();
	if (RamBits>16) str=a1&0xffffff;
	else str=(word)a1;
	if (my_chdir((char*)lRam+str)) {
		a1=LFALSE;
	} else {
		a1=LTRUE;
	}
	put_val();
}

/**
 * @brief 字节码：文件列表（未实现）
 */
void c_filelist()
{
	;
}

/*============================================================================
 * 目录遍历函数
 *============================================================================*/

/**
 * @brief 查找目录中的文件
 *
 * 遍历指定目录，获取文件列表。
 * 支持分页获取，从指定索引开始返回指定数量的文件名。
 *
 * @param dir 目录的绝对路径
 * @param from 起始索引（从0开始，跳过前 from 个文件）
 * @param num 要获取的文件数量
 * @param buf 输出缓冲区，每个文件名占 16 字节
 * @return int 实际获取的文件数量，失败返回 -1
 *
 * @note 文件名长度限制为 14 字符
 * @note 总是跳过 "." 和 ".."
 * @note from=0 时，第一个条目固定为 ".."
 */
static int findfile(char *dir,int from,int num,char *buf)
{
#ifdef _WIN32
	WIN32_FIND_DATA file_info;
	HANDLE find_handle;
	char full_name[MAX_PATH];
	int id, end;

	if (verbose_mode)
		mylog("[SCAN] Scanning directory: %s, from=%d, num=%d\n", dir, from, num);

	strcpy(full_name, dir);
	strcat(full_name, "/*.*");
	find_handle = FindFirstFile(full_name, &file_info);
	if (find_handle == INVALID_HANDLE_VALUE) {
		if (verbose_mode)
			mylog("[SCAN] FAILED: cannot open dir %s\n", full_name);
		return -1;
	}
	id = 1;
	// from=0 时，首先返回 ".."
	if (from == 0) {
		strcpy(buf, "..");
		buf += 16;
	}
	end = from + num;
	while (id < end) {
		if (strcmp(file_info.cFileName, ".") == 0);
		else if (strcmp(file_info.cFileName, "..") == 0);
		else if (strlen(file_info.cFileName) > 14) {
			if (verbose_mode)
				mylog("[SCAN] Skipping long filename: %s (%d chars > 14)\n", 
					file_info.cFileName, (int)strlen(file_info.cFileName));
		}
		else {
			if (id >= from) {
				if (verbose_mode)
					mylog("[SCAN] Adding file: %s (id=%d)\n", file_info.cFileName, id);
				strcpy(buf, file_info.cFileName);
				buf += 16;
			}
			id++;
		}
		if (FindNextFile(find_handle, &file_info) == 0) {
			break;
		}
	}
	FindClose(find_handle);
	if (verbose_mode)
		mylog("[SCAN] Done, found %d files\n", id - from);
	return id - from;
#else
	DIR *dp;
	struct dirent *pent;
	int i,end;
	char gb_name[1024];

	if (verbose_mode)
		mylog("[SCAN] Scanning directory: %s, from=%d, num=%d\n", dir, from, num);

	gb_to_utf8(dir, gb_name);
	dp=opendir(gb_name);
	if (!dp) {
		if (verbose_mode) mylog("[IO] findfile FAILED: cannot open dir %s\n", dir);
		return -1;
	}
	i=1;
	// from=0 时，首先返回 ".."
	if (from==0) {
		strcpy(buf,"..");
		buf+=16;
	}
	end=from+num;
	while (i<end) {
		if ((pent=readdir(dp))==NULL) {
			break;
		}
		// 将 UTF-8 文件名转换为 GBK
		if (!utf8_to_gb(pent->d_name, gb_name)) {
			if (verbose_mode)
				mylog("[SCAN] UTF8->GBK conversion failed for: %s, skipping\n", pent->d_name);
			continue;
		}
		if (strcmp(gb_name,".")==0) ;
		else if (strcmp(gb_name,"..")==0) ;
		else if (strlen(gb_name)>14) {
			if (verbose_mode)
				mylog("[SCAN] Skipping long filename: %s (%d chars > 14)\n",
					gb_name, (int)strlen(gb_name));
		}
		else {
			if (i>=from) {
				if (verbose_mode)
					mylog("[SCAN] Adding file: %s (id=%d)\n", gb_name, i);
				strcpy(buf, gb_name);
				buf+=16;
			}
			i++;
		}
	}
	closedir(dp);
	if (verbose_mode)
		mylog("[SCAN] Done, found %d files\n", i - from);
	return i-from;
#endif
}

/**
 * @brief 字节码：查找文件 (findfile)
 *
 * 从求值栈获取参数，调用 findfile 函数获取文件列表。
 * 求值栈参数（从顶到底）：缓冲区地址、数量、起始索引
 */
void c_findfile()
{
	word index,num;
	a32 namebuf;

	get_val();
	if (RamBits==16) namebuf=(word)a1;
	else namebuf=a1&0xffffff;
	get_val();
	num=(word)a1;
	get_val();
	index=(word)a1;
	true_name(CD,FileName);
	a1=findfile(FileName,index,num,(char*)lRam+namebuf);
	put_val();
}

/**
 * @brief 获取目录中的文件数量
 *
 * 统计目录中的文件数量（不包含 "." 和 ".."）。
 *
 * @param dir 目录的绝对路径
 * @return int 文件数量，失败返回 -1
 */
static int getfilenum(char *dir)
{
#ifdef _WIN32
	WIN32_FIND_DATA file_info;
	HANDLE find_handle;
	char full_name[MAX_PATH];
	int total;

	total = 0;
	strcpy(full_name, dir);
	strcat(full_name, "/*.*");
	find_handle = FindFirstFile(full_name, &file_info);
	while (find_handle != INVALID_HANDLE_VALUE) {
		if (strcmp(file_info.cFileName, ".") == 0);
		else if (strcmp(file_info.cFileName, "..") == 0);
		else if (strlen(file_info.cFileName) > 14); // 文件名超过14字符，不计入
		else total++;
		if (FindNextFile(find_handle, &file_info) == 0) {
			FindClose(find_handle);
			break;
		}
	}
	return total;
#else
	DIR *dp;
	struct dirent *pent;
	int total;
	char gb_name[1024];

	gb_to_utf8(dir, gb_name);
	dp=opendir(gb_name);
	if (!dp) {
		if (verbose_mode) mylog("[IO] getfilenum FAILED: cannot open dir %s\n", dir);
		return -1;
	}
	total=0;
	for (;;) {
		if ((pent=readdir(dp))==NULL) {
			break;
		}
		if (!utf8_to_gb(pent->d_name, gb_name)) {
			continue;
		}
		if (strcmp(gb_name,".")==0) ;
		else if (strcmp(gb_name,"..")==0) ;
		else if (strlen(gb_name)>14) ;
		else {
			total++;
		}
	}
	closedir(dp);
	return total;
#endif
}

/**
 * @brief 字节码：获取文件数量 (getfilenum)
 *
 * 获取指定目录中的文件数量。
 */
void c_getfilenum()
{
	get_name();
	if (FileName[0]==0) a1=-1;
	else {
		a1=getfilenum(FileName);
	}
	put_val();
}

/**
 * @brief 字节码：设置列表（未实现）
 */
void c_setlist()
{
	;
}

/**
 * @brief 扩展系统调用：查找文件（未实现）
 */
void sys_findfile_ex()
{
	;
}

/**
 * @brief 扩展系统调用：获取文件数量（未实现）
 */
void sys_getfilenum_ex()
{
	;
}

/**
 * @brief 扩展系统调用：获取文件属性（未实现）
 */
void sys_GetFileAttributes()
{
	;
}

/**
 * @brief 工作目录初始化（空实现）
 */
void workdir_init()
{
}

/*============================================================================
 * 配置文件读取
 *============================================================================*/

/** @brief 配置文件最大大小 */
#define MAX_CONFIG_SIZE 4096

/**
 * @brief 判断字符是否为空白字符
 * @param c 要判断的字符
 * @return 非零表示是空白字符
 */
static int is_space(char c)
{
	return c==' ' || c=='\t' || c=='\r';
}

/**
 * @brief 判断字符是否为字符串有效字符
 *
 * 有效字符包括：字母、数字、下划线、单引号
 *
 * @param c 要判断的字符
 * @return 非零表示是有效字符
 */
static int is_stringchar(char c)
{
	return (c>='A' && c<='Z') || (c>='a' && c<='z') || (c>='0' && c<='9') || c=='_' || c=='\'';
}

/**
 * @brief 跳过空白字符
 * @param p 字符串指针
 * @return char* 跳过空白后的指针
 */
static char *skip_space(char *p)
{
	while (is_space(*p)) {
		p++;
	}
	return p;
}

/**
 * @brief 提取字符串
 *
 * 从当前位置提取一个由有效字符组成的字符串。
 *
 * @param p 源字符串指针
 * @param buf 输出缓冲区
 * @param blen 缓冲区大小
 * @return char* 提取后的指针位置
 */
static char *get_string(char *p,char *buf,int blen)
{
	int i=0;
	while (is_stringchar(*p)) {
		if (i<blen-1) {
			buf[i++]=*p;
		}
		p++;
	}
	buf[i]=0;
	return p;
}

/**
 * @brief 跳到下一行
 * @param p 当前位置指针
 * @return char* 下一行起始位置的指针
 */
static char *to_next_line(char *p)
{
	while (*p && *p!='\n') {
		p++;
	}
	while (*p=='\n') {
		p++;
	}
	return p;
}

/**
 * @brief 处理配置项
 *
 * 根据配置名称设置相应的系统参数。
 * 支持的配置项：
 * - ZOOM_SCREEN: 设置屏幕缩放模式
 * - SYSTEM_WIDTH: 设置系统宽度（Windows专用）
 * - SYSTEM_HEIGHT: 设置系统高度（Windows专用）
 *
 * @param name 配置项名称
 * @param val 配置项值
 */
static void set_config(char *name,char *val)
{
	if (strcmp(name,"ZOOM_SCREEN")==0) {
		SetZoom(strcmp(val,"1")==0 ? 1 : 0);
		return;
	}
#ifdef _WIN32
	if (strcmp(name, "SYSTEM_WIDTH") == 0) {
		SetSysWidth(atoi(val));
		return;
	}
	if (strcmp(name, "SYSTEM_HEIGHT") == 0) {
		SetSysHeight(atoi(val));
		return;
	}
#endif
	// 其他配置项通过 ConfigKey 处理
	ConfigKey(name,val);
}

/**
 * @brief 读取配置文件
 *
 * 解析配置文件，提取键值对并设置系统参数。
 * 配置文件格式：NAME = VALUE
 * 支持 # 注释（以 # 开头的行被忽略）
 *
 * @param fname 配置文件路径（GBK编码）
 */
void ReadConfig(char *fname)
{
	FILE *fp;
	int len;
	char buf[MAX_CONFIG_SIZE];
	char name[64];
	char val[260];
	char *p;

	fp=fopen_gb(fname,"rb");
	if (!fp) {
		return;
	}
	len=fread(buf,1,MAX_CONFIG_SIZE-1,fp);
	fclose(fp);
	buf[len]=0;

	p=buf;
	for (;;) {
		if (!p[0]) {
			break;
		}
		p=skip_space(p);
		p=get_string(p,name,sizeof(name));
		if (name[0]) {
			p=skip_space(p);
			if (*p=='=') {
				p=skip_space(p+1);
				p=get_string(p,val,sizeof(val));
				if (val[0]) {
					set_config(name,val);
				}
			}
		}
		p=to_next_line(p);
	}
}