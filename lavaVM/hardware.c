#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <SDL2/SDL.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/time.h>
#endif
#include "base.h"

volatile byte lav_key;
byte cur_keyb[128];
byte old_keyb[128];
const byte default_key_code[]={0,0x14,0x15,0x17,0x16,0xd,0x1b,0x1c,0x1d,0x13,0x0e,0x1f,0x19};
static byte key_code[]={

	0,0x14,0x15,0x17,0x16,0xd,0x1b,0x1c,0x1d,0x13,0x0e,0x1f,0x19,

	0,0,0,0,0,0,28,29,30,31,
	'q','w','e','r','t','y','u','i','o','p',
	'a','s','d','f','g','h','j','k','l',13,
	'z','x','c','v','b','n','m',19,20,14,
	25,26,18,27,'0','.',' ',23,21,22};
const word kb[]={0,64,128,32,16,1,2,4,8,512,256,1024,2048};

static char* key_name[]={
	"","UP","DOWN","LEFT","RIGHT","A","B","SELECT","START","L1","R1","X","Y"
};

struct s_lava_key_code
{
	char *name;
	byte code;
};

static struct s_lava_key_code lava_key_code[]={
	{"F1",0x1c},{"F2",0x1d},{"F3",0x1e},{"F4",0x1f},
	{"HELP",0x19},{"SHIFT",0x1a},{"CAPS",0x12},{"ESC",0x1b},{"ENTER",0x0d},
	{"UP",0x14},{"DOWN",0x15},{"LEFT",0x17},{"RIGHT",0x16},{"PAGEUP",0x13},{"PAGEDOWN",0x0e},
	{"SPACE",0x20},{"POINT",0x2e}
};

int s_year,s_month,s_day,s_hour,s_min,s_sec,s_week;

void GetTouch(struct TOUCH *touch)
{
	touch->pushed=0;
	touch->x=0;
	touch->y=0;
	touch->rawX=touch->x;
	touch->rawY=touch->y;
}

void SaveKeyCode()
{
	memcpy(task[task_lev].key_code,key_code,sizeof(default_key_code));
}

void LoadKeyCode()
{
	memcpy(key_code,task[task_lev].key_code,sizeof(default_key_code));
}

void SetKeyCode(char *cfg)
{
	memcpy(key_code,default_key_code,sizeof(default_key_code));
	ReadConfig(cfg);
}

int ConfigKey(char *name,char *val)
{
	int i,id;
	byte code;

	id=0;
	for (i=0;i<sizeof(key_name)/sizeof(key_name[0]);i++) {
		if (!strcmp(name,key_name[i])) {
			id=i;
			break;
		}
	}
	if (!id) {
		return 0;
	}
	code=0;
	for (i=0;i<sizeof(lava_key_code)/sizeof(lava_key_code[0]);i++) {
		if (!strcmp(val,lava_key_code[i].name)) {
			code=lava_key_code[i].code;
			break;
		}
	}
	if (!code) {
		if (strlen(val)==1) {
			if (val[0]>='A' && val[0]<='Z') {
				code=val[0]+0x20;
			} else if (val[0]>='0' && val[0]<='9') {
				code=val[0];
			}
		} else if (strlen(val)>=2) {
			if (val[0]=='0') {
				code=atoi(val+1);
			} else {
				code=atoi(val);
			}
		}
	}
	if (code && code<128) {
		key_code[id]=code;
		dprintf("SET KEY %s=0x%x\n",name,code);
		return 1;
	}
	return 0;
}

int c_keyid(byte k)
{
	int i;
	for (i=1;i<sizeof(key_code);i++) {
		if (k==key_code[i]) {
			return i;
		}
	}
	return 0;
}

byte c_keyval(byte k)
{
	return key_code[k];
}

static void GetVKeyState(byte *k)
{
	memset(k+sizeof(default_key_code),0,sizeof(key_code)-sizeof(default_key_code));
}

static void getKeyboardState(byte *k,word key)
{
	word i;

	for (i=1;i<sizeof(kb)/sizeof(kb[0]);i++) {
		if (key & kb[i]) k[i]=0;
		else k[i]=1;
	}
	GetVKeyState(k);
}

void SetGamePad(int vk)
{
	int i;
	memcpy(old_keyb, cur_keyb, sizeof(cur_keyb));
	getKeyboardState(cur_keyb, vk);
	if (lav_key < 128) {
		for (i = 1; i < sizeof(key_code); i++) {
			if (cur_keyb[i]) {
				if (!old_keyb[i]) {
					lav_key = key_code[i] | 0x80;
					break;
				}
			}
		}
	}
}

void GetLocalTime_os()
{
	struct tm* ptm;
	time_t now = time(NULL);
	ptm = localtime(&now);
	s_year = ptm->tm_year + 1900;
	s_month = ptm->tm_mon + 1;
	s_day = ptm->tm_mday;
	s_hour = ptm->tm_hour;
	s_min = ptm->tm_min;
	s_sec = ptm->tm_sec;
	s_week = ptm->tm_wday;
}

void SetLocalTime_os()
{
#ifdef _WIN32
	SYSTEMTIME stime;
	stime.wYear = s_year;
	stime.wMonth = s_month;
	stime.wDay = s_day;
	stime.wHour = s_hour;
	stime.wMinute = s_min;
	stime.wSecond = s_sec;
	stime.wDayOfWeek = 0;
	SetLocalTime(&stime);
#else
	struct tm stm;
	struct timespec ts;
	stm.tm_year = s_year - 1900;
	stm.tm_mon = s_month - 1;
	stm.tm_mday = s_day;
	stm.tm_hour = s_hour;
	stm.tm_min = s_min;
	stm.tm_sec = s_sec;
	stm.tm_isdst = 0;
	ts.tv_sec = mktime(&stm);
	ts.tv_nsec = 0;
	clock_settime(CLOCK_REALTIME, &ts);
#endif
}

int GetMillisecond_os()
{
#ifdef _WIN32
	SYSTEMTIME stime;
	int ms;
	GetLocalTime(&stime);
	ms = stime.wMilliseconds * 256 / 1000;
	if (ms >= 256) ms = 255;
	return ms;
#else
	struct timeval stime;
	int ms;
	gettimeofday(&stime, NULL);
	ms = stime.tv_usec * 32 / 125000;
	//if (ms >= 256) ms = 255;
	return ms & 0xff;
#endif
}

long GetTickCount_os()
{
	return (long)(SDL_GetTicks() * 0.256);
}

void Sleep_os(int ms)
{
	SDL_Delay(ms);
}

long GetNanoSeconds_os()
{
#ifdef _WIN32
	__int64 Count = 0;
	QueryPerformanceCounter((LARGE_INTEGER*)&Count);
	return (long)Count;
#else
	struct timespec ts;
	clock_gettime(CLOCK_MONOTONIC,&ts);
	return (long)((long long)ts.tv_sec*10000000+ts.tv_nsec/100);
#endif
}
