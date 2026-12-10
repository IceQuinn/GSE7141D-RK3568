/*
 * macro.h
 *
 *  Created on: 2021年11月12日
 *      Author: Administrator
 */

#ifndef INCL_DSP_MACRO_H_
#define INCL_DSP_MACRO_H_

//#include <endian.h>

#define _LITTLE_ENDIAN                  1234
#define _BIG_ENDIAN                     4321

#ifndef _BYTE_ORDER
#define _BYTE_ORDER                     _LITTLE_ENDIAN
#endif

/*  采样相关宏   */
#ifndef CN_SAM_HERTZ
#define CN_SAM_HERTZ                    (50)                                            //系统频率(单位：周波/秒)
#endif

#ifndef CN_SAM_RATE
#define CN_SAM_RATE                     ( 256 )                                         // 每周波计算点数
#endif

#define CN_SAM_PERIOD_NS                (1000*1000*1000/CN_SAM_HERTZ/CN_SAM_RATE)       // 采样间隔ns

#ifndef CN_SAM_COUNT
#define CN_SAM_COUNT                    (CN_SAM_RATE*12)                                // 采样缓冲中采样点数
#endif

#ifndef CN_LEN_SAM_BUFF
#define CN_LEN_SAM_BUFF                 (CN_SAM_COUNT *2)                               // 采样缓冲长度
#endif



/*  理论上板件总数及外特性相关宏  */
#define CN_ANALOG_AC_CHNL 				(12)                                            //单块AC板最大通道数
#define CN_ANALOG_DC_CHNL 				(1)                                             //CPU板上DC通道数
#define CN_ANALOG_DCUI_CHNL             (6)                                             //单块DCUI板最大通道数
#define CN_KI_BOARD_CHNL				(21)                                            // 每块KI板的开入通道数
#define CN_KO_BOARD_CHNL				(11)                                            // 每块KO板的开出通道数
#define CN_KO_PWR_CHNL					(6)                                             // 电源板上的开出通道数

#define CN_FULL_WIDTH
#ifdef CN_FULL_WIDTH
/*  理论上全宽板件总数  */
#define SHM_BOARD_MAX					15

#define CN_ANALOG_AC_BOARD_NUM          (2)                                             //AC板最大数量
#define CN_ANALOG_DCUI_BOARD_NUM        (4)                                             //DCUI板最大数量
#define CN_KI_BOARD_NUM					(6)                                             // 最大开入板数量
#define CN_KO_BOARD_NUM					(6)                                             // 最大开出板数量（不计电源板）

#else
/*  理论上半宽板件总数，半宽仅节省了内存空间，可不考虑  */
#define SHM_BOARD_MAX					7

#define CN_ANALOG_AC_BOARD_NUM          (1)                                             //AC板最大数量
#define CN_ANALOG_DCUI_BOARD_NUM        (0)                                             //DCUI板最大数量
#define CN_KI_BOARD_NUM					(2)                                             // 最大开入板数量
#define CN_KO_BOARD_NUM					(6)                                             // 最大开出板数量（不计电源板）
#endif

#ifndef CN_ANALOG_CHNL_MAX
#define CN_ANALOG_CHL_BAK               (5)                                            //用于备用的遥测，可通过指定ch_id来交互
#define CN_ANALOG_CHNL_MAX 				(CN_ANALOG_AC_CHNL*CN_ANALOG_AC_BOARD_NUM+CN_ANALOG_DCUI_CHNL*CN_ANALOG_DCUI_BOARD_NUM+CN_ANALOG_DC_CHNL+CN_ANALOG_CHL_BAK)
#endif

#ifndef CN_KI_CHNL_MAX
#define CN_KI_CHNL_MAX					(CN_KI_BOARD_NUM*CN_KI_BOARD_CHNL)
#endif

#ifndef CN_KO_CHNL_MAX
#define CN_KO_CHNL_MAX					(CN_KO_BOARD_NUM*CN_KO_BOARD_CHNL+CN_KO_PWR_CHNL)
#endif

#ifndef CN_LED_MAX_NUM
#define CN_LED_MAX_NUM					(8)
#endif

/*  定值、三遥、事件等通道约束宏  */
#ifndef CN_SET_CHNL_MAX
#define CN_SET_CHNL_MAX					(100)
#define CN_SOFTYB_CHNL_MAX              (10)
#endif

#ifndef CN_VECTOR_CHNL_MAX
#define CN_8600_VECTOR_CHNL_MAX         (1000)                                        //8600核向量计算结果
#define CN_8100_VECTOR_CHNL_MAX         (1000)                                        //8100核向量计算结果
#define CN_8101_VECTOR_CHNL_MAX         (1000)                                      //8101核向量计算结果
#endif

#ifndef CN_SOFTYX_CHNL_MAX
#define CN_8600_SOFTYX_CHNL_MAX         (32)                                        //8600核软遥信结果
#define CN_8101_SOFTYX_CHNL_MAX         (256)                                       //8101核软遥信结果
#define CN_SOFTYX_CHNL_MAX              (CN_8600_SOFTYX_CHNL_MAX+CN_8101_SOFTYX_CHNL_MAX)   //所有软遥信结果
#endif

#ifndef CN_YK_CHNL_MAX
#define CN_YK_CHNL_MAX		   	 		(CN_SOFTYB_CHNL_MAX+CN_KO_CHNL_MAX)         //遥控通道数目                              //告警事件数目
#endif

#ifndef CN_ALM_CHNL_MAX
#define CN_ALM_CHNL_MAX		   	 		(150)                                       //告警事件数目
#endif

#ifndef CN_ACT_CHNL_MAX
#define CN_ACT_CHNL_MAX		   	 		(100)                                       //动作事件数目
#endif

#ifndef CN_CHECK_CHNL_MAX
#define CN_CHECK_CHNL_MAX		   	 		(20)                                       //自检事件数目
#endif

#ifndef CN_GOOSEIN_CHNL_MAX
#define CN_GOOSEIN_CHNL_MAX             (100)                                       //GOOSE开入数目
#endif

/*  实时记录相关宏 */
#ifndef CN_REC_NUM
#define CN_REC_NUM		   	 			(50)                                        //各类记录的记录数目
#endif

#ifndef CN_CALC_SECTION_NUM
#define CN_CALC_SECTION_NUM		   	 	(6)                                         //软遥信及遥测缓存断面数
#endif

#ifndef CN_REC_MEAS_NUM
#define CN_REC_MEAS_NUM                 (6)                                         //各类记录的记录数目
#endif

#ifndef CN_CMTRD_NUM
#define CN_CMTRD_NUM                    (16)                                        //录波记录的记录数目
#endif

#ifndef CN_PARA_NUM
#define CN_PARA_NUM                    (16)                                        //装置参数信息
#endif

/*  计算相关宏   */
#ifndef PI
#define PI		   	 					(3.1415926)
#endif

#ifndef SQRT_2
#define SQRT_2		   	 				(1.414)
#endif

#ifndef SQRT_3
#define SQRT_3		   	 				(1.732)
#endif

#ifndef AD_STATUS_OK
#define AD_STATUS_OK		   	 		(1)
#endif

#ifndef AD_STATUS_ERR
#define AD_STATUS_ERR		   	 		(0)
#endif

#ifndef CN_HARMONIC_MAX
#define CN_HARMONIC_MAX		   	 		(50)
#endif

#ifndef CN_DEFAULT_INDEX
#define CN_DEFAULT_INDEX		   	 	(0xFFFF)
#endif

#ifndef CN_REC_ACTION
#define CN_REC_ACTION                   (0x55)                                  // 记录动作标志
#endif

#ifndef CN_REC_RETURN
#define CN_REC_RETURN                   (0xAA)                                  // 记录返回标志
#endif

// BIT位定义
#define DB0                             (0x01)
#define DB1                             (0x02)
#define DB2                             (0x04)
#define DB3                             (0x08)
#define DB4                             (0x10)
#define DB5                             (0x20)
#define DB6                             (0x40)
#define DB7                             (0x80)
#define DB8                             (0x100)
#define DB9                             (0x200)
#define DB10                            (0x400)
#define DB11                            (0x800)
#define DB12                            (0x1000)
#define DB13                            (0x2000)
#define DB14                            (0x4000)
#define DB15                            (0x8000)
#define DB16                            (0x10000)
#define DB17                            (0x20000)
#define DB18                            (0x40000)
#define DB19                            (0x80000)
#define DB20                            (0x100000)
#define DB21                            (0x200000)
#define DB22                            (0x400000)
#define DB23                            (0x800000)
#define DB24                            (0x1000000)
#define DB25                            (0x2000000)
#define DB26                            (0x4000000)
#define DB27                            (0x8000000)
#define DB28                            (0x10000000)
#define DB29                            (0x20000000)
#define DB30                            (0x40000000)
#define DB31                            (0x80000000)

#define GET_BIT(n,b)					((n)&(1<<(b)))

/* 数组元素数目运算符 */
#ifndef countof
 #define countof(__x)	(sizeof(__x)/sizeof(__x[0]))
#endif /* countof */

/* 取结构体中某成员变量的偏移 */
#ifndef offsetof
 #define offsetof(structure, member) ((UINT_PTR)&((structure*)0)->member)
#endif /* offsetof */

/* 字节序交换的宏 */
#define LLSB(x)	 ((x) & 0xff)
#define LNLSB(x) (((x) >> 8) & 0xff)
#define LNMSB(x) (((x) >> 16) & 0xff)
#define LMSB(x)	 (((x) >> 24) & 0xff)
#define LONGSWAP(x)		((LLSB(x) << 24) | (LNLSB(x) << 16) | (LNMSB(x) << 8) | (LMSB(x)))

#if _BYTE_ORDER==_BIG_ENDIAN
 /* 本地字节序 -> 小端字节序, 或小端字节序 -> 本地字节序 */
 #define LITTLE_SWAP(x)		LONGSWAP(x)
 #define LITTLE_SWAP_I32(x)	LONGSWAP(x)
 #define LITTLE_SWAP_I16(x)	((LLSB(x)<<8) | LNLSB(x))

 /* 本地字节序 -> 大端字节序, 或大端字节序 -> 本地字节序 */
 #define BIG_SWAP(x)		(x)
 #define BIG_SWAP_I32(x)	(x)
 #define BIG_SWAP_I16(x)	(x)
#else
 #define LITTLE_SWAP(x)		(x)
 #define LITTLE_SWAP_I32(x)	(x)
 #define LITTLE_SWAP_I16(x)	(x)

 #define BIG_SWAP(x)		LONGSWAP(x)
 #define BIG_SWAP_I32(x)	LONGSWAP(x)
 #define BIG_SWAP_I16(x)	((LLSB(x)<<8) | LNLSB(x))
#endif /* _BIG_ENDIAN */

// BCD码与二进制转换，注意，只能转1字节的BCD
#define bin2bcd(x)		(((x)/10)<<4|((x)%10))
#define bcd2bin(x)		((((x)>>4)*10)+((x)&0xf))

#define CHAR_MAX_LEN        (32)
//CCD配置相关宏定义
#define MAX_ASSOC_CHANS (4)         /* 最大关联通道数，单一通道对应的短地址数量，对于PUB而言，必须一对一，对于SUB而言则存在同一外部虚段子对应多个内部通道的可能性 */
#define MAX_PHYSCONN_PORTS (4)      /* 最大物理端口数 */
#define MAX_STRING_LEN (64)

#define MAX_FCDA_ITEMS (128)

#define MAX_SV_LINKS (0)        //暂时不考虑SV接收
#define MAX_GOOSE_LINKS (4)

//公共宏定义 2022-07-01@hyj 从汇控柜项目移植过来
#define CN_SET                      (0x55)                      // 有效
#define CN_ESC                      (0xaa)                      // 无效

//#define CN_SV_RATE              (80)
//#define CN_SAM_RATE           (40)                            // 采样点数
//#define CN_SAM_COUNT			(CN_SAM_RATE*6)                 // 采样缓冲中采样点数
//#define CN_LEN_SAM_BUFF			(CN_SAM_COUNT *2)			// 采样缓冲长度
//#define	CN_SAM_HERTZ			(50)                        // 系统频率(单位：周波/秒)
#define CN_SAM_RATE_SEC         (CN_SAM_RATE*CN_SAM_HERTZ)    // 采样率

#ifdef __device_test
#define CN_SMPRATE_SEC		2000
#define CN_SMPRATE_DAY		(2000 * 120)
#define CN_SMPRATE_MINUTE	(2000 * 60)
#define CN_SMPRATE_HOUR		(2000 * 60)
#else
#define CN_SMPRATE_SEC		CN_SAM_RATE_SEC
#define CN_SMPRATE_MINUTE	(CN_SAM_RATE_SEC * 60)
#define CN_SMPRATE_HOUR		(CN_SMPRATE_MINUTE * 60)
#define CN_SMPRATE_DAY		(CN_SMPRATE_HOUR * 24)
#endif

#define Delay1s		(CN_SMPRATE_SEC * 1)
#define Delay2s		(CN_SMPRATE_SEC * 2)
#define Delay4s		(CN_SMPRATE_SEC * 4)
#define Delay5s		(CN_SMPRATE_SEC * 5)
#define Delay10s	(CN_SMPRATE_SEC * 10)
#define Delay20s	(CN_SMPRATE_SEC * 20)
#define Delay30s	(CN_SMPRATE_SEC * 30)
#define Delay60s	(CN_SMPRATE_SEC * 60)
#define Delay1800s	(CN_SMPRATE_SEC * 1800)
#define DeltaT10s	(10)
//end 2022-07-01@hyj

#endif /* INCL_DSP_MACRO_H_ */
