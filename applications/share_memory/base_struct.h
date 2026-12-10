/*
 * base_struct.h
 *
 *  Created on: 2021年11月12日
 *      Author: Administrator
 */

#ifndef INCL_DSP_BASE_STRUCT_H_
#define INCL_DSP_BASE_STRUCT_H_

#include <stddef.h>
#include <time.h>
#include "base_type.h"
#include "macro.h"

#pragma pack(4)
typedef struct linux_timeval {
  unsigned int   tv_sec;         /* seconds */
  unsigned int    tv_usec;        /* microseconds */
}linux_timeval;

// 向量数据结构
typedef struct
{
    FLOAT           fRe;      ///< 实部
    FLOAT           fIm;      ///< 虚部
    FLOAT           fAm;      ///< 幅值有效值平方
}tdsVector;

typedef struct 
{
	union
	{
		FLOAT fVal;
		INT dwVal;
	}tUNMeasure;
}tdsRamMeasure;

// 计算用定值结构体
typedef struct
{
    union
    {
        FLOAT fVal;           ///< 数值型定值使用
        INT dwVal;          ///< 控制字使用
    }tSetAct;                 ///< 解析后计算用定值动作值

    union
    {
        FLOAT fVal;           ///< 数值型定值使用
        INT dwVal;          ///< 控制字使用
    }tSetRet;                 ///< 解析后计算用定值返回值
}tdsSetRamCalc;   // 经解析用的定值

// 队列控制结构
typedef struct
{
    WORD    wSaveCnt;       ///< 保存指针<为下一个将要存的指针,取模为数组下标>
    BOOLEAN bFull;          ///< 队列满否
}tdsQueueCtrl;

// 保护动作事件记录结构
typedef struct
{
    struct linux_timeval	tvActTick;                                  //< 记录时间
    DWORD                   dwTripTime;                                 //< 动作相对时间(从故障启动开始)
    DWORD                   dwQuality;                                  //< 品质
    FLOAT                   fDataVal[CN_REC_MEAS_NUM];                  //< 测量值数值,需要记录的故障遥测的值，目前支持最大或最小故障量，针对过量或欠量逻辑
    CHAR                    dataId[CN_REC_MEAS_NUM][CHAR_MAX_LEN];		//< 测量值类型,需要记录的故障遥测索引，目前支持最大或最小故障量，针对过量或欠量逻辑
    CHAR                    evtId[CHAR_MAX_LEN];                        //< 事件ID
    BYTE                    byActPhase;                                 //< 故障相别  =0xff 表示无效 ，参考faultType_tab表，与bit0~2对应：bit0:a相故障，bit1:b相故障，bit2:c相故障
    BYTE                    byActState;                                 //< 事件状态(动作=CN_REC_ACTION  返回=CN_REC_RETURN)
}tdsActAlmRec;


typedef  struct
{
	FLOAT			fAct;				///< 动作值
	FLOAT			fRet;				///< 返回值
	WORD			wActTim;			///< 延时
	WORD			wRetTim;
}tdsRlyData;

typedef struct   // 单个继电器标志缓冲区
{
	WORD			wFcn;				///< 动作计时
	WORD			wRst; 				///< 返回计时
	FLOAT			fData;  			///< 故障量大小
	WORD			wFlag; 				///< BIT8:启动标志，BIT9：动作标志，
	WORD			wOther;    			///< 计数器
}tdsRlyBuff;

typedef struct  // 单相继电器标志缓冲区
{
	tdsRlyBuff		tAph;				///< A相
	WORD			wSaveFlag;			///< 事件已存标志
}tdsRly1Phs;

typedef  struct	// 3相继电器标志缓冲区
{
	tdsRlyBuff		tAph;				///< A相
	tdsRlyBuff		tBph;				///< B相
	tdsRlyBuff		tCph;				///< C相
	WORD			wSaveFlag;			///< 事件已存标志
}tdsRly3Phs;

/// 电能量
typedef struct _energy
{
	DWORD ep_a; 	//A相有功电能
	DWORD ep_b; 	//B相有功电能
	DWORD ep_c; 	//C相有功电能
	DWORD ep_t; 	//合相有功电能
	DWORD eq_a; 	//A相无功电能
	DWORD eq_b; 	//B相无功电能
	DWORD eq_c; 	//C相无功电能
	DWORD eq_t; 	//合相无功电能
	DWORD es_a; 	//A相视在电能
	DWORD es_b; 	//B相视在电能
	DWORD es_c; 	//C相视在电能
	DWORD es_t; 	//合相视在电能

	// 反向电能
	DWORD r_ep_a; //A相有功电能
	DWORD r_ep_b; //B相有功电能
	DWORD r_ep_c; //C相有功电能
	DWORD r_ep_t; //合相有功电能
	DWORD r_eq_a; //A相无功电能
	DWORD r_eq_b; //B相无功电能
	DWORD r_eq_c; //C相无功电能
	DWORD r_eq_t; //合相无功电能

	DWORD eq_quad_1; //第一象限无功电能
	DWORD eq_quad_2; //第二象限无功电能
	DWORD eq_quad_3; //第三象限无功电能
	DWORD eq_quad_4; //第四象限无功电能
}tdsEnergy;

#endif /* INCL_DSP_BASE_STRUCT_H_ */
