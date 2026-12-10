#ifndef SHM_DATA_H
#define SHM_DATA_H

#include "base_struct.h"
#pragma pack(4)
/**********采样缓冲区结构体---由8100采样核维护，其他核读取,方便稳态录波用************/
typedef struct
{
    tdsQueueCtrl        tCtrl;
    linux_timeval       current_timeval[CN_LEN_SAM_BUFF];                       //采样时刻裸核时间，用于事件记录的时标
    BYTE                adStatus[CN_LEN_SAM_BUFF];                              //AD状态，考虑到多AD采样，分通道综合判断AD品质，任意AD异常，品质异常
    INT                 adValue[CN_ANALOG_CHNL_MAX][CN_LEN_SAM_BUFF];           //AD采样值
    /***************此部分的采样频率低于AD采样，需低采样率往高采样率对齐，方便录波******************/
    BYTE                DIn[CN_KI_CHNL_MAX][CN_LEN_SAM_BUFF];                   //KI采样值
    BYTE                DOn[CN_KO_CHNL_MAX][CN_LEN_SAM_BUFF];                   //KO继电器状态
    BYTE                act[CN_ACT_CHNL_MAX][CN_LEN_SAM_BUFF];                  //动作事件采样值
    BYTE                alm[CN_ALM_CHNL_MAX][CN_LEN_SAM_BUFF];                  //告警事件采样值
}tdsSmpADFrame;


/*  8100的计算缓冲区不跟同步采样区一样主要是考虑到计算频率与采样频率不一定一致，可能高频采样，低频计算 */
typedef struct
{
    BYTE                quality;
	FLOAT               measure[CN_8100_VECTOR_CHNL_MAX];
    //tdsRamMeasure       measure[CN_8100_VECTOR_CHNL_MAX];
}tds8100Calc;

typedef struct
{
    tdsQueueCtrl 		tCtrl;
    tds8100Calc			calc[CN_CALC_SECTION_NUM];
}tds8100CalcFrame;
//=================================================================
typedef struct
{
    BYTE                quality[CN_8600_VECTOR_CHNL_MAX];
	FLOAT               measure[CN_8600_VECTOR_CHNL_MAX];
}tds860Calc;

typedef struct
{
    tdsQueueCtrl 		tCtrl;
    tds860Calc			calc[CN_CALC_SECTION_NUM];
}tds860CalcFrame;
//==================================================================
typedef struct
{
    tdsQueueCtrl 		tCtrl;
    tdsEnergy			energy[CN_CALC_SECTION_NUM];    //累积电能，由裸核负责更新
}tdsEnergyFrame;


//动作告警事件结构体
typedef struct
{
    tdsQueueCtrl        tCtrl;
    tdsActAlmRec        tActAlmRec[CN_REC_NUM];
}tdsActAlmFrame;



/* 8600管理核实时数据区共享内存结构 */
typedef struct
{
	/*  采样核遥测遥信出口计算部分   */
	tds8100CalcFrame    shm_calc_ram;

    tds860CalcFrame    shm_calc_ram860;
	/*  采样核电能量采样部分   */
	//tdsEnergyFrame      shm_energy_ram; //暂时不需要

	/*  定值部分    */
	BYTE                shm_init_set_flg; //shm_init_set_flg上电初始化为0，当管理板完成定值初始化后，置1
	tdsSetRamCalc       shm_set1_ram[CN_SET_CHNL_MAX];
	tdsSetRamCalc       shm_set2_ram[CN_SET_CHNL_MAX];
	tdsSetRamCalc       shm_set3_ram[CN_SET_CHNL_MAX];
    /*
     * 1、shm_setsync_8100_flg和shm_setsync_8101_flg均为0时，管理核修改实时区定值，修改完成后置1，否则阻塞等待修改
     * 2、当shm_setsync_8100_flg = 1时，裸核8100进行定值同步，同步完成后请标志
     */
    BYTE			shm_setsync_8100_flg;

	/*  计算核事件记录部分   */
	tdsActAlmFrame      shm_Alm_ram;
	tdsActAlmFrame      shm_Act_ram;


    /* 电能量操作相关 */
    BYTE            shm_energy_calibration;     //校准步骤，由8600置数，8100响应后清0
    BYTE            shm_energy_zero;            //电能量清零，由8600置数，8100响应
}tds8600DataFrame;

#endif // SHM_DATA_H
