/**
 * @file ex_ipc.h
 * @brief LavaX 虚拟机 IPC 通信结构定义
 * 
 * 本文件定义了用于进程间通信（IPC）的数据结构。
 * 这些结构体主要用于模拟 Nintendo DS 平台的多处理器通信机制，
 * 在 PC 版虚拟机中保留以保持接口兼容性。
 * 
 * 主要内容包括：
 * - 音频数据传输结构
 * - IPC 通信区域结构
 * - IPC 获取函数
 * 
 * 注意：这些定义源自 Nintendo DS 开发工具链（libnds），
 * 在 LavaX 虚拟机中主要用于支持跨平台移植和调试。
 */

//---------------------------------------------------------------------------------
/**
 * @struct sTransferSoundData
 * @brief 音频数据传输结构
 * 
 * 描述一个待播放的音频数据块，包含音频数据指针、
 * 播放参数等信息。
 */
typedef struct sTransferSoundData {
//---------------------------------------------------------------------------------
  const void *data;   /* 指向音频数据的指针 */
  u32 len;            /* 音频数据长度（字节） */
  u32 rate;           /* 采样率（Hz） */
  u8 vol;             /* 音量（0-127） */
  u8 pan;             /* 声道平衡（0=左，127=右，64=中） */
  u8 format;          /* 音频格式（0=8位PCM，1=16位PCM，2=IMA ADPCM） */
  u8 PADDING;         /* 填充字节，确保结构体对齐 */
} TransferSoundData, * pTransferSoundData;


//---------------------------------------------------------------------------------
/**
 * @struct sTransferSound
 * @brief 音频传输控制结构
 * 
 * 管理多个音频数据的传输队列，支持同时播放多个音效。
 */
typedef struct sTransferSound {
//---------------------------------------------------------------------------------
  TransferSoundData data[16];  /* 音频数据数组，最多支持 16 个同时播放 */
  u8 count;                    /* 当前队列中的音频数量 */
  u8 PADDING[3];               /* 填充字节，确保 4 字节对齐 */
} TransferSound, * pTransferSound;

//---------------------------------------------------------------------------------
/**
 * @struct sTransferRegion
 * @brief IPC 传输区域结构
 * 
 * 定义了主处理器（ARM9）与协处理器（ARM7）之间的共享内存区域。
 * 包含触摸屏数据、时间数据、电池状态、音频数据等信息。
 */
typedef struct sTransferRegion {
//---------------------------------------------------------------------------------
	vint16 touchX,   touchY;		/* 触摸屏原始 X, Y 坐标 */
	vint16 touchXpx, touchYpx;	/* 触摸屏像素 X, Y 坐标（校准后） */
	vint16 touchZ1,  touchZ2;	/* 触摸屏压力测量值 Z1, Z2 */
	vuint16 tdiode1,  tdiode2; 	/* 温度传感器二极管读数 */
	vuint32 temperature;			/* 计算得到的温度值 */

	uint16 buttons;				/* 按键状态位掩码 */

	/**
	 * @brief RTC 时间数据联合体
	 * 
	 * 可以通过 curtime 数组或 rtc 结构体访问时间信息
	 */
	union {
		vuint8 curtime[8];		/* 当前时间字节数组（来自 RTC） */

		/**
		 * @brief RTC 时间结构
		 */
		struct {
			vu8 command;		/* RTC 命令字节 */
			vu8 year;		    /* 年份（加 2000 得到完整年份） */
			vu8 month;		    /* 月份（1-12） */
			vu8 day;			/* 日期（1-31，根据月份） */

			vu8 weekday;		/* 星期几（0-6） */
			vu8 hours;		    /* 小时（0-11 为 AM，52-63 为 PM） */
			vu8 minutes;		/* 分钟（0-59） */
			vu8 seconds;		/* 秒（0-59） */
		} rtc;
	} time;

	uint16 battery;			/* 电池电量指示 */
	uint16 aux;				/* 辅助输入状态 */

	/* 以下字段为内部使用，未来版本可能会更改或移除 */
	pTransferSound soundData;  /* 音频数据指针 */

	vuint32 mailAddr;          /* 邮件地址 */
	vuint32 mailData;          /* 邮件数据 */
	vuint8 mailRead;           /* 邮件已读标志 */
	vuint8 mailBusy;           /* 邮件忙标志 */
	vuint32 mailSize;          /* 邮件大小 */
} TransferRegion, * pTransferRegion;

/**
 * @brief 获取 IPC 共享区域指针
 * 
 * 返回指向 IPC 共享内存区域的指针。
 * 在 Nintendo DS 上，此区域位于固定地址 0x027FF000。
 * 
 * @return 指向 TransferRegion 结构的 volatile 指针
 */
static inline
TransferRegion volatile * getIPC() {
	return (TransferRegion volatile *)(0x027FF000);
}

/**
 * @brief IPC 共享区域快捷访问宏
 * 
 * 使用此宏可以方便地访问 IPC 共享区域。
 * 例如：IPC->buttons 获取按键状态
 */
#define IPC getIPC()