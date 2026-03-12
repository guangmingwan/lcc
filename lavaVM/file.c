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

#define MAX_OPEN_FILE 16
#define DIR_FAIL 0
#define DIR_SUC 1
#define LTRUE 0xffffffff
#define LFALSE 0

const char ProgramRoot[]="LavaXOS/PROGRAM/";

FILE *fhandle[MAX_OPEN_FILE];
byte ftask[MAX_OPEN_FILE];

char FileName[I_MAX_PATH];
char CD[I_MAX_PATH]; // Current directory (no trailing '/'), concatenated with RootPath for actual path
char RootPath[I_MAX_PATH]; // Lvc program root directory (with trailing '/')
char HomePath[I_MAX_PATH];
char SharePath[I_MAX_PATH];
char MePath[I_MAX_PATH];

extern int RamBits;
extern byte eval_top;
extern a32 eval_stack;
extern a32 *bp;
extern int32_t a1;

#ifdef _WIN32
void SetSysWidth(int w);
void SetSysHeight(int h);
#endif

extern void get_val();
extern void put_val();

extern int utf8_to_gb(char* utf8, char* gb);
extern int gb_to_utf8(char* gb, char* utf8);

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

#ifdef _WIN32
static int my_strlcpy(char* dest, char* src, int n)
{
	return strcpy_s(dest, n, src);
}

static int my_strlcat(char* dest, char* src, int n)
{
	return strcat_s(dest, n, src);
}
#else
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

int SetRoot(char *dir)
{
	char tempcd[I_MAX_PATH];
	int len;

	if (dir==NULL || dir[0]==0)
		return 0;
	//if (!(flag&2))
	//	return 0;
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

static void InitVFS()
{
	memset(fhandle,0,sizeof(fhandle));
	CD[0]=0;
}

void filesys_init()
{
	InitVFS();
	SetRoot("LavaXOS");
}

static void my_cdup(char *dirname)
{
	int i;
	
	i=strlen(dirname)-1;
				// Remove trailing '/'
	while (i>=0) {
		if (dirname[i]=='/') {
			dirname[i+1]=0;
			return;
		}
		i--;
	}
	dirname[0]=0;
}

static void true_name_0(char *src,char *obj,char *root)
{
	char c;

	strcpy(obj,root);
		if (strlcat(obj,src,I_MAX_PATH)>=I_MAX_PATH) { // Prevent buffer overflow
		obj[0]=0;
		return;
	}
	for (;;) {
		c=*obj;
		if (c==0) break;
		if (c=='\\') *obj='/';
		obj++;
	}
}

static void true_name(char *src,char *obj)
{
	true_name_0(src,obj,RootPath);
}

/***********************************************
路径格式化
将相对路径转换为规范的绝对路径，处理.和..
是否非法路径返回1
***********************************************/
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
				;
			} else if (c=='.') {
				c=dirname[i++];
				if (c==0 || c=='/') {
					tempcd[j]=0;
					my_cdup(tempcd);
					j=strlen(tempcd);
					if (c==0) break;
				} else return 1;		
			} else return 1;
		} else if (c=='/') {
				if (flag==0) tempcd[j++]=c; // Auto add '/'
			flag=1;
		} else if (c==':' || c=='\\') {
			return 1;
		} else {
			tempcd[j++]=c;
			flag=0;
		}
	}
	if (j>=I_MAX_PATH) // Prevent buffer overflow
		return 1;
	if (j>0 && tempcd[j-1]=='/') j--;
	tempcd[j]=0;
	return 0;
}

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

static char* check_mode(char *mode)
{
	// LAVA r mode is same as rb
	static char* smode[] = { "r","rb","r+","rb+","w","wb","w+","wb+","a","ab","a+","ab+" };
	int i;
	for (i = 0; i < 12; i+=2) {
		if (!strcmp(mode, smode[i])) {
			return smode[i + 1];
		}
	}
	return mode;
}

static char *get_open_mode()
{
	a32 str;

	get_val();
	if (RamBits>16) str=a1&0xffffff;
	else str=(word)a1;
	return check_mode((char*)lRam+str);
}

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

void get_exe_name()
{
	get_name();
}

void c_fopen()
{
	FILE *fp;
	char *mode;
	int i;
	byte this_file;

	mode=get_open_mode();
	get_name();
	for (i=0;i<MAX_OPEN_FILE;i++) if (fhandle[i]==0) break;
	if (i==MAX_OPEN_FILE) {
		if (io_debug) mylog("[IO] fopen FAILED: no more file handles (max %d)\n", MAX_OPEN_FILE);
		a1=0;
		put_val();
		return;
	}
	this_file=i;
	if (!FileName[0]) fp=NULL; // Empty filename
	else {
		struct stat st;
#ifdef _WIN32
		if (!stat(FileName, &st) && (st.st_mode & S_IFDIR)) {
			fp = NULL;
		}
		else {
			fp = fopen(FileName, mode);
		}
#else
		char utf8_name[1024];
		gb_to_utf8(FileName, utf8_name);
		if (io_debug) mylog("[IO] fopen: %s -> %s (mode: %s)\n", FileName, utf8_name, mode);
		if (!stat(utf8_name, &st) && (st.st_mode & S_IFDIR)) {
			fp = NULL;
		}
		else {
			fp = fopen(utf8_name, mode);
		}
#endif
	}
	if (fp==NULL) {
		if (io_debug) mylog("[IO] fopen FAILED: %s (mode: %s)\n", FileName, mode);
		a1=0;
		put_val();
		return;
	}
	if (io_debug) mylog("[IO] fopen OK: %s (mode: %s, handle: %d)\n", FileName, mode, this_file);
	fhandle[this_file]=fp;
	ftask[this_file]=task_lev;
	a1=this_file|0x80;
	put_val();
}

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

static FILE *get_handle()
{
	int t;
	t=check_handle();
	if (t>=0) {
		return fhandle[t];
	}
	return NULL;
}

void c_fclose()
{
	int t;

	t=check_handle();
	if (t>=0) {
		fclose(fhandle[t]);
		fhandle[t]=NULL;
	}
}

void c_closeall()
{
	int i;

	for (i=0;i<MAX_OPEN_FILE;i++) {
		if (fhandle[i]) {
			if (ftask[i]==task_lev) { // Only close files opened by current task
				fclose(fhandle[i]);
				fhandle[i]=NULL;
			}
		}
	}
}

void c_fread()
{
	FILE *fp;
	a32 len,str;

	fp=get_handle();
	if (!fp) {
		eval_top-=12;
		a1=0;
		put_val();
		return;
	}
	get_val();
	if (RamBits>16) len=a1&0xffffff;
	else len=(word)a1;
	get_val();
	get_val();
	if (RamBits>16) str=a1&0xffffff;
	else str=(word)a1;
	a1=fread(lRam+str,1,len,fp);
	put_val();
}

void c_fwrite()
{
	FILE *fp;
	a32 len,str;

	fp=get_handle();
	if (!fp) {
		eval_top-=12;
		a1=0;
		put_val();
		return;
	}
	get_val();
	if (RamBits>16) len=a1&0xffffff;
	else len=(word)a1;
	get_val();
	get_val();
	if (RamBits>16) str=a1&0xffffff;
	else str=(word)a1;
	a1=fwrite(lRam+str,1,len,fp);
	put_val();
}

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

void c_rewind()
{
	FILE *fp;
	fp=get_handle();
	if (fp) {
		rewind(fp);
	}
}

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

void c_filelist()
{
	;
}

static int findfile(char *dir,int from,int num,char *buf)
{
#ifdef _WIN32
	WIN32_FIND_DATA file_info;
	HANDLE find_handle;
	char full_name[MAX_PATH];
	int id, end;

	strcpy(full_name, dir);
	strcat(full_name, "/*.*");
	find_handle = FindFirstFile(full_name, &file_info);
	if (find_handle == INVALID_HANDLE_VALUE) {
		return -1;
	}
	id = 1;
	if (from == 0) {
		strcpy(buf, "..");
		buf += 16;
	}
	end = from + num;
	while (id < end) {
		if (strcmp(file_info.cFileName, ".") == 0);
		else if (strcmp(file_info.cFileName, "..") == 0);
		else if (strlen(file_info.cFileName) > 14); // Filename exceeds 14 chars
		else {
			if (id >= from) {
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
	return id - from;
#else
	DIR *dp;
	struct dirent *pent;
	int i,end;
	char gb_name[1024];

	gb_to_utf8(dir, gb_name);
	dp=opendir(gb_name);
	if (!dp) {
		if (io_debug) mylog("[IO] findfile FAILED: cannot open dir %s\n", dir);
		return -1;
	}
	i=1;
	if (from==0) {
		strcpy(buf,"..");
		buf+=16;
	}
	end=from+num;
	while (i<end) {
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
			if (i>=from) {
				strcpy(buf, gb_name);
				buf+=16;
			}
			i++;
		}
	}
	closedir(dp);
	return i-from;
#endif
}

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
		else if (strlen(file_info.cFileName) > 14); // Filename exceeds 14 chars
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
		if (io_debug) mylog("[IO] getfilenum FAILED: cannot open dir %s\n", dir);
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

void c_getfilenum()
{
	get_name();
	if (FileName[0]==0) a1=-1;
	else {
		a1=getfilenum(FileName);
	}
	put_val();
}

void c_setlist()
{
	;
}

void sys_findfile_ex()
{
	;
}

void sys_getfilenum_ex()
{
	;
}

void sys_GetFileAttributes()
{
	;
}

void workdir_init()
{
}

#define MAX_CONFIG_SIZE 4096

static int is_space(char c)
{
	return c==' ' || c=='\t' || c=='\r';
}

static int is_stringchar(char c)
{
	return (c>='A' && c<='Z') || (c>='a' && c<='z') || (c>='0' && c<='9') || c=='_' || c=='\'';
}

static char *skip_space(char *p)
{
	while (is_space(*p)) {
		p++;
	}
	return p;
}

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
	ConfigKey(name,val);
}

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
