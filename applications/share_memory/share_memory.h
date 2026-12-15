#ifndef __SHARE_MEMORY_H__
#define __SHARE_MEMORY_H__

#include <stdint.h>

#include "shm_interface.h"//共享内存结构

enum SHM_SETTING1
{
    para1_flg ,        // 参数1标志位

    CTU_CFG_SHOW_CTRL_,    // 显示配置 1：显示一次值，2：显示二次值

    CTU_CFG_DI_DELAY_1,     // DI去抖时间
    CTU_CFG_DI_DELAY_2,
    CTU_CFG_DI_DELAY_3,
    CTU_CFG_DI_DELAY_4,

    CTU_CFG_DO_DELAY_1,     // DO保持时间
    CTU_CFG_DO_DELAY_2,   
    
    CTU_CFG_YK_DO_DELAY_1,     // 手动开出保持时间
    CTU_CFG_YK_DO_DELAY_2,
    
    // 保护功能
    RELAY_FUNC_OVERLOAD,                        //过载保护-功能投退
    RELAY_FUNC_SHORT_CIRCUIT,                   //短路保护-功能投退
    RELAY_FUNC_QUICK_BREAK_CURRENT,             //速断电流保护-功能投退
    RELAY_FUNC_LIMIT_TIME_QUICKBREAK_CURRENT,   //速断电流保护-功能投退
    RELAY_FUNC_OVER_CURRENT,                    //过电流保护-功能投退
    RELAY_FUNC_3I0,                             //零序过流保护-功能投退
    RELAY_FUNC_OPEN_PHASE,                      //缺相检测-功能投退
    RELAY_FUNC_U_ORDER,                         //电压相序检测-功能投退
    RELAY_FUNC_I_ORDER,                         //电流相序检测-功能投退
    RELAY_FUNC_PHASE_BREAK,                     //断零检测-功能投退
    RELAY_FUNC_RESIDUAL_CURRENT,                //接地检测-功能投退
    RELAY_FUNC_OVER_VOLTAGE,                    //电压越上限-功能投退
    RELAY_FUNC_UNDER_VOLTAGE,                   //电压越下限-功能投退
    RELAY_FUNC_LOST_PHASE,                      //全失压检测-功能投退
    RELAY_FUNC_HIGH_FREQUENCE,                  //频率越上限-功能投退
    RELAY_FUNC_LOW_FREQUENCE,                   //频率越下限-功能投退
    // REALY_FUNC_TEMP_CHAN_1,                  //温度保护通道1-功能投退
    // REALY_FUNC_TEMP_CHAN_2,                  //温度保护通道2-功能投退
    // REALY_FUNC_TEMP_CHAN_3,                  //温度保护通道3-功能投退
    // REALY_FUNC_TEMP_CHAN_4,                  //温度保护通道4-功能投退

    RELAY_OVERLOAD_SETTING,                     //过载保护-动作定值
    RELAY_OVERLOAD_TDELAY,                      //过载保护-动作时间
    RELAY_OVERLOAD_KO_IDX,                      //过载保护-动作出口

    RELAY_SHORT_CIRCUIT_SETTING,                //短路保护-动作定值
    RELAY_SHORT_CIRCUIT_TDELAY,                 //短路保护-动作时间
    RELAY_SHORT_CIRCUIT_KO_IDX,                 //短路保护-动作出口

    RELAY_QUICKBREAK_CURRENT_SETTING,           //速断电流保护-动作定值
    RELAY_QUICKBREAK_CURRENT_TDELAY,            //速断电流保护-动作时间
    RELAY_QUICKBREAK_CURRENT_KO_IDX,            //速断电流保护-动作出口

    RELAY_LIMIT_T_QUICKBREAK_CURRENT_SETTING,    //限时速断电流保护-动作定值
    RELAY_LIMIT_T_QUICKBREAK_CURRENT_TDELAY,     //限时速断电流保护-动作时间
    RELAY_LIMIT_T_QUICKBREAK_CURRENT_KO_IDX,     //限时速断电流保护-动作出口

    RELAY_OVER_CURRENT_SETTING,                 //过电流保护-动作定值
    RELAY_OVER_CURRENT_TDELAY,                  //过电流保护-动作时间
    RELAY_OVER_CURRENT_KO_IDX,                  //过电流保护-动作出口

    RELAY_3I0_SETTING,                          //零序过流保护-动作定值
    RELAY_3I0_TDELAY,                           //零序过流保护-动作时间
    RELAY_3I0_KO_IDX,                           //零序过流保护-动作出口

    RELAY_OPEN_PHASE_SETTING_H,                 //缺相检测-动作定值-有压门槛值
    RELAY_OPEN_PHASE_SETTING_L,                 //缺相检测-动作定值-无压门槛值
    RELAY_OPEN_PHASE_TDELAY,                    //缺相检测-动作时间
    RELAY_OPEN_PHASE_KO_IDX,                    //缺相检测-动作出口

    RELAY_U_ORDER_TDELAY,                       //电压相序检测-动作时间
    RELAY_U_ORDER_KO_IDX,                       //电压相序检测-动作出口
 
    RELAY_I_ORDER_TDELAY,                       //电流相序检测-动作时间
    RELAY_I_ORDER_KO_IDX,                       //电流相序检测-动作出口
 
    RELAY_PHASE_BREAK_TDELAY,                   //断零检测-动作时间
    RELAY_PHASE_BREAK_KO_IDX,                   //断零检测-动作出口
 
    RELAY_RESIDUAL_CURRENT_SETTING,             //接地检测-动作定值
    RELAY_RESIDUAL_CURRENT_TDELAY,              //接地检测-动作时间
    RELAY_RESIDUAL_CURRENT_KO_IDX,              //接地检测-动作出口
 
    RELAY_OVER_VOLTAGE_SETTING,                 //电压越上限-动作定值
    RELAY_OVER_VOLTAGE_TDELAY,                  //电压越上限-动作时间
    RELAY_OVER_VOLTAGE_KO_IDX,                  //电压越上限-动作出口

    RELAY_UNDER_VOLTAGE_SETTING,                //电压越下限-动作定值
    RELAY_UNDER_VOLTAGE_TDELAY,                 //电压越下限-动作时间
    RELAY_UNDER_VOLTAGE_KO_IDX,                 //电压越下限-动作出口

    RELAY_LOST_PHASE_SETTING,                   //全失压检测-动作定值
    RELAY_LOST_PHASE_TDELAY,                    //全失压检测-动作时间
    RELAY_LOST_PHASE_KO_IDX,                    //全失压检测-动作出口

    RELAY_HIGH_FREQUENCE_SETTING,               //频率越上限-动作定值
    RELAY_HIGH_FREQUENCE_TDELAY,                //频率越上限-动作时间
    RELAY_HIGH_FREQUENCE_KO_IDX,                //频率越上限-动作出口

    RELAY_LOW_FREQUENCE_SETTING,                //频率越下限-动作定值
    RELAY_LOW_FREQUENCE_TDELAY,                 //频率越下限-动作时间
    RELAY_LOW_FREQUENCE_KO_IDX,                 //频率越下限-动作出口

    // RELAY_TEMP_CHAN_1_SETTING,               //温度保护通道1-动作定值
    // RELAY_TEMP_CHAN_1_TDELAY,                //温度保护通道1-动作时间
    // RELAY_TEMP_CHAN_1_KO_IDX,                //温度保护通道1-动作出口

    // RELAY_TEMP_CHAN_2_SETTING,               //温度保护通道2-动作定值
    // RELAY_TEMP_CHAN_2_TDELAY,                //温度保护通道2-动作时间
    // RELAY_TEMP_CHAN_2_KO_IDX,                //温度保护通道2-动作出口

    // RELAY_TEMP_CHAN_3_SETTING,               //温度保护通道3-动作定值
    // RELAY_TEMP_CHAN_3_TDELAY,                //温度保护通道3-动作时间
    // RELAY_TEMP_CHAN_3_KO_IDX,                //温度保护通道3-动作出口

    RELAY_CT_1,                                 // CT_1
    RELAY_CT_2,                                 // CT_2 

    RELAY_INC_CT_1,                             // 剩余电流CT_1增量
    RELAY_INC_CT_2,                             // 剩余电流CT_2增量
};

enum SHM_SETTING2
{
    para2_flg,        // 参数2标志位
    RELAY_COE_UA = 0,     // 保护电压校准系数
    RELAY_COE_UB,
    RELAY_COE_UC,
    RELAY_COE_IA,       // 保护电流校准系数
    RELAY_COE_IB,
    RELAY_COE_IC,
    RELAY_COE_IN,

    CAIL_GAIN_UA,       // 校准增益电压校准系数
    CAIL_GAIN_UB,
    CAIL_GAIN_UC,
    CAIL_GAIN_IA,
    CAIL_GAIN_IB,
    CAIL_GAIN_IC,
    CAIL_GAIN_IN,

    CAIL_TRANS_UA,        // 校准增益电压转换系数
    CAIL_TRANS_UB,
    CAIL_TRANS_UC,
    CAIL_TRANS_IA,
    CAIL_TRANS_IB,
    CAIL_TRANS_IC,
    CAIL_TRANS_IN,

    CAIL_KPOWER,            // 校准增益功率转换系数
    CAIL_HFCONSTAF,    // 校准增益全波/基波电能高频脉冲

    CAIL_ALL_Gphs_A,   // 校准增益ABC三相相位校正
    CAIL_ALL_Gphs_B,   // 校准增益ABC三相相位校正
    CAIL_ALL_Gphs_C,   // 校准增益ABC三相相位校正

    CAIL_ALL_GPQSx_A, // 校准增益ABC三相相功率增益
    CAIL_ALL_GPQSx_B, // 校准增益ABC三相相功率增益
    CAIL_ALL_GPQSx_C, // 校准增益ABC三相相功率增益

    CAIL_Cal_YIa,        // 校准增益UaIa相角校准系数
    CAIL_Cal_YIb,        // 校准增益UbIb相角校准系数    
    CAIL_Cal_YIc,        // 校准增益UcIc相角校准系数
};


void shm_init(void);
void share_memory_evt_clear(void);

tdsSetRamCalc* shm_get_setting1_ptr(void);
tdsSetRamCalc* shm_get_setting2_ptr(void);

extern uint8_t *p_share_mem;
void Share_Mem_Init(void);
void wait_shm_ready(void);

void Share_memory_Trans_Thread(void *args);
void shm_down_Thread(void *args);

int Share_Mem_Read(uint32_t flashaddr, void* data, uint32_t len);
int Share_Mem_Write(uint32_t flashaddr, void* data, uint32_t len);


#endif /* __SHARE_MEMORY_H__ */
