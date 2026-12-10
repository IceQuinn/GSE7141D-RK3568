#ifndef APPLICATIONS_CTU_CFG_CTU_CFG_H_
#define APPLICATIONS_CTU_CFG_CTU_CFG_H_


#include <stdint.h>
#include "AB_check.h"

enum { UART_1,  UART_3, UART_6, UART_MAX};

enum { KI_1,    KI_2,   KI_3,   KI_4,   KI_MAX};

enum { KO_1,    KO_2,   KO_MAX};


// enum {
//     CTU_CFG_RESERVED = 0,     // 保留位
//     CTU_CFG_SHOW_CTRL_, CTU_CFG_SHOW_CTRL_x,    // 显示配置 1：显示一次值，2：显示二次值

//     CTU_CFG_DI_DELAY_1, CTU_CFG_DI_DELAY_1x,     // DI去抖时间
//     CTU_CFG_DI_DELAY_2, CTU_CFG_DI_DELAY_2x,
//     CTU_CFG_DI_DELAY_3, CTU_CFG_DI_DELAY_3x,
//     CTU_CFG_DI_DELAY_4, CTU_CFG_DI_DELAY_4x,

//     CTU_CFG_DO_DELAY_1, CTU_CFG_DO_DELAY_1x,     // DO保持时间
//     CTU_CFG_DO_DELAY_2, CTU_CFG_DO_DELAY_2x,   
    
//     CTU_CFG_YK_DO_DELAY_1, CTU_CFG_YK_DO_DELAY_1x,     // 手动开出保持时间
//     CTU_CFG_YK_DO_DELAY_2, CTU_CFG_YK_DO_DELAY_2x,
    
//     // 保护功能
//     RELAY_FUNC_OVERLOAD, RELAY_FUNC_OVERLOAD_x,                         //过载保护-功能投退
//     RELAY_FUNC_SHORT_CIRCUIT, RELAY_FUNC_SHORT_CIRCUIT_x,               //短路保护-功能投退
//     RELAY_FUNC_QUICK_BREAK_CURRENT, RELAY_FUNC_QUICK_BREAK_CURRENT_x,     //速断电流保护-功能投退
//     RELAY_FUNC_LIMIT_TIME_QUICKBREAK_CURRENT, RELAY_FUNC_LIMIT_TIME_QUICKBREAK_CURRENT_x,     //速断电流保护-功能投退
//     RELAY_FUNC_OVER_CURRENT, RELAY_FUNC_OVER_CURRENT_x,                   //过电流保护-功能投退
//     RELAY_FUNC_3I0, RELAY_FUNC_3I0_x,                           //零序过流保护-功能投退
//     RELAY_FUNC_OPEN_PHASE, RELAY_FUNC_OPEN_PHASE_x,                     //缺相检测-功能投退
//     RELAY_FUNC_U_ORDER, RELAY_FUNC_U_ORDER_x,                          //电压相序检测-功能投退
//     RELAY_FUNC_I_ORDER, RELAY_FUNC_I_ORDER_x,                          //电流相序检测-功能投退
//     RELAY_FUNC_PHASE_BREAK, RELAY_FUNC_PHASE_BREAK_x,                      //断零检测-功能投退
//     RELAY_FUNC_RESIDUAL_CURRENT, RELAY_FUNC_RESIDUAL_CURRENT_x,          //接地检测-功能投退
//     RELAY_FUNC_OVER_VOLTAGE, RELAY_FUNC_OVER_VOLTAGE_x,                   //电压越上限-功能投退
//     RELAY_FUNC_UNDER_VOLTAGE, RELAY_FUNC_UNDER_VOLTAGE_x,                    //电压越下限-功能投退
//     RELAY_FUNC_LOST_PHASE, RELAY_FUNC_LOST_PHASE_x,                       //全失压检测-功能投退
//     RELAY_FUNC_HIGH_FREQUENCE, RELAY_FUNC_HIGH_FREQUENCE_x,                   //频率越上限-功能投退
//     RELAY_FUNC_LOW_FREQUENCE, RELAY_FUNC_LOW_FREQUENCE_x,                   //频率越下限-功能投退
//     // REALY_FUNC_TEMP_CHAN_1, REALY_FUNC_TEMP_CHAN_1_x,                   //温度保护通道1-功能投退
//     // REALY_FUNC_TEMP_CHAN_2, REALY_FUNC_TEMP_CHAN_2_x,                   //温度保护通道2-功能投退
//     // REALY_FUNC_TEMP_CHAN_3, REALY_FUNC_TEMP_CHAN_3_x,                   //温度保护通道3-功能投退
//     // REALY_FUNC_TEMP_CHAN_4, REALY_FUNC_TEMP_CHAN_4_x,                   //温度保护通道4-功能投退

//     RELAY_OVERLOAD_SETTING, RELAY_OVERLOAD_SETTING_x,                      //过载保护-动作定值
//     RELAY_OVERLOAD_TDELAY, RELAY_OVERLOAD_TDELAY_x,                       //过载保护-动作时间
//     RELAY_OVERLOAD_KO_IDX, RELAY_OVERLOAD_KO_IDX_x,                    //过载保护-动作出口

//     RELAY_SHORT_CIRCUIT_SETTING, RELAY_SHORT_CIRCUIT_SETTING_x,                 //短路保护-动作定值
//     RELAY_SHORT_CIRCUIT_TDELAY, RELAY_SHORT_CIRCUIT_TDELAY_x,                       //短路保护-动作时间
//     RELAY_SHORT_CIRCUIT_KO_IDX, RELAY_SHORT_CIRCUIT_KO_IDX_x,                    //短路保护-动作出口

//     RELAY_QUICKBREAK_CURRENT_SETTING, RELAY_QUICKBREAK_CURRENT_SETTING_x,                 //速断电流保护-动作定值
//     RELAY_QUICKBREAK_CURRENT_TDELAY, RELAY_QUICKBREAK_CURRENT_TDELAY_x,                       //速断电流保护-动作时间
//     RELAY_QUICKBREAK_CURRENT_KO_IDX, RELAY_QUICKBREAK_CURRENT_KO_IDX_x,                    //速断电流保护-动作出口

//     RELAY_LIMIT_T_QUICKBREAK_CURRENT_SETTING, RELAY_LIMIT_T_QUICKBREAK_CURRENT_SETTING_x,   //限时速断电流保护-动作定值
//     RELAY_LIMIT_T_QUICKBREAK_CURRENT_TDELAY, RELAY_LIMIT_T_QUICKBREAK_CURRENT_TDELAY_x,     //限时速断电流保护-动作时间
//     RELAY_LIMIT_T_QUICKBREAK_CURRENT_KO_IDX, RELAY_LIMIT_T_QUICKBREAK_CURRENT_KO_IDX_x,     //限时速断电流保护-动作出口

//     RELAY_OVER_CURRENT_SETTING, RELAY_OVER_CURRENT_SETTING_x,                 //过电流保护-动作定值
//     RELAY_OVER_CURRENT_TDELAY, RELAY_OVER_CURRENT_TDELAY_x,                       //过电流保护-动作时间
//     RELAY_OVER_CURRENT_KO_IDX, RELAY_OVER_CURRENT_KO_IDX_x,                    //过电流保护-动作出口

//     RELAY_3I0_SETTING, RELAY_3I0_SETTING_x,                 //零序过流保护-动作定值
//     RELAY_3I0_TDELAY, RELAY_3I0_TDELAY_x,                       //零序过流保护-动作时间
//     RELAY_3I0_KO_IDX, RELAY_3I0_KO_IDX_x,                    //零序过流保护-动作出口

//     RELAY_OPEN_PHASE_SETTING_H, RELAY_OPEN_PHASE_SETTING_H_x,                 //缺相检测-动作定值-有压门槛值
//     RELAY_OPEN_PHASE_SETTING_L, RELAY_OPEN_PHASE_SETTING_L_x,                 //缺相检测-动作定值-无压门槛值
//     RELAY_OPEN_PHASE_TDELAY, RELAY_OPEN_PHASE_TDELAY_x,                       //缺相检测-动作时间
//     RELAY_OPEN_PHASE_KO_IDX, RELAY_OPEN_PHASE_KO_IDX_x,                    //缺相检测-动作出口

//     RELAY_U_ORDER_TDELAY, RELAY_U_ORDER_TDELAY_x,                       //电压相序检测-动作时间
//     RELAY_U_ORDER_KO_IDX, RELAY_U_ORDER_KO_IDX_x,                    //电压相序检测-动作出口

//     RELAY_I_ORDER_TDELAY, RELAY_I_ORDER_TDELAY_x,                       //电流相序检测-动作时间
//     RELAY_I_ORDER_KO_IDX, RELAY_I_ORDER_KO_IDX_x,                    //电流相序检测-动作出口

//     RELAY_PHASE_BREAK_TDELAY, RELAY_PHASE_BREAK_TDELAY_x,                       //断零检测-动作时间
//     RELAY_PHASE_BREAK_KO_IDX, RELAY_PHASE_BREAK_KO_IDX_x,                    //断零检测-动作出口

//     RELAY_RESIDUAL_CURRENT_SETTING, RELAY_RESIDUAL_CURRENT_SETTING_x,                 //接地检测-动作定值
//     RELAY_RESIDUAL_CURRENT_TDELAY, RELAY_RESIDUAL_CURRENT_TDELAY_x,                       //接地检测-动作时间
//     RELAY_RESIDUAL_CURRENT_KO_IDX, RELAY_RESIDUAL_CURRENT_KO_IDX_x,                    //接地检测-动作出口

//     RELAY_OVER_VOLTAGE_SETTING, RELAY_OVER_VOLTAGE_SETTING_x,                 //电压越上限-动作定值
//     RELAY_OVER_VOLTAGE_TDELAY, RELAY_OVER_VOLTAGE_TDELAY_x,                       //电压越上限-动作时间
//     RELAY_OVER_VOLTAGE_KO_IDX, RELAY_OVER_VOLTAGE_KO_IDX_x,                    //电压越上限-动作出口

//     RELAY_UNDER_VOLTAGE_SETTING, RELAY_UNDER_VOLTAGE_SETTING_x,                 //电压越下限-动作定值
//     RELAY_UNDER_VOLTAGE_TDELAY, RELAY_UNDER_VOLTAGE_TDELAY_x,                       //电压越下限-动作时间
//     RELAY_UNDER_VOLTAGE_KO_IDX, RELAY_UNDER_VOLTAGE_KO_IDX_x,                    //电压越下限-动作出口

//     RELAY_LOST_PHASE_SETTING, RELAY_LOST_PHASE_SETTING_x,                 //全失压检测-动作定值
//     RELAY_LOST_PHASE_TDELAY, RELAY_LOST_PHASE_TDELAY_x,                       //全失压检测-动作时间
//     RELAY_LOST_PHASE_KO_IDX, RELAY_LOST_PHASE_KO_IDX_x,                    //全失压检测-动作出口

//     RELAY_HIGH_FREQUENCE_SETTING, RELAY_HIGH_FREQUENCE_SETTING_x,                 //频率越上限-动作定值
//     RELAY_HIGH_FREQUENCE_TDELAY, RELAY_HIGH_FREQUENCE_TDELAY_x,                       //频率越上限-动作时间
//     RELAY_HIGH_FREQUENCE_KO_IDX, RELAY_HIGH_FREQUENCE_KO_IDX_x,                    //频率越上限-动作出口

//     RELAY_LOW_FREQUENCE_SETTING, RELAY_LOW_FREQUENCE_SETTING_x,                 //频率越下限-动作定值
//     RELAY_LOW_FREQUENCE_TDELAY, RELAY_LOW_FREQUENCE_TDELAY_x,                       //频率越下限-动作时间
//     RELAY_LOW_FREQUENCE_KO_IDX, RELAY_LOW_FREQUENCE_KO_IDX_x,                    //频率越下限-动作出口

//     // RELAY_TEMP_CHAN_1_SETTING, RELAY_TEMP_CHAN_1_SETTING_x,                 //温度保护通道1-动作定值
//     // RELAY_TEMP_CHAN_1_TDELAY, RELAY_TEMP_CHAN_1_TDELAY_x,                       //温度保护通道1-动作时间
//     // RELAY_TEMP_CHAN_1_KO_IDX, RELAY_TEMP_CHAN_1_KO_IDX_x,                    //温度保护通道1-动作出口

//     // RELAY_TEMP_CHAN_2_SETTING, RELAY_TEMP_CHAN_2_SETTING_x,                 //温度保护通道2-动作定值
//     // RELAY_TEMP_CHAN_2_TDELAY, RELAY_TEMP_CHAN_2_TDELAY_x,                       //温度保护通道2-动作时间
//     // RELAY_TEMP_CHAN_2_KO_IDX, RELAY_TEMP_CHAN_2_KO_IDX_x,                    //温度保护通道2-动作出口

//     // RELAY_TEMP_CHAN_3_SETTING, RELAY_TEMP_CHAN_3_SETTING_x,                 //温度保护通道3-动作定值
//     // RELAY_TEMP_CHAN_3_TDELAY, RELAY_TEMP_CHAN_3_TDELAY_x,                       //温度保护通道3-动作时间
//     // RELAY_TEMP_CHAN_3_KO_IDX, RELAY_TEMP_CHAN_3_KO_IDX_x,                    //温度保护通道3-动作出口

//     RELAY_CT_1, RELAY_CT_1_x,                   // CT_1
//     RELAY_CT_2, RELAY_CT_2_x,                   // CT_2

//     RELAY_INC_CT_1, RELAY_INC_CT_1_x,                   // 剩余电流CT_1增量
//     RELAY_INC_CT_2, RELAY_INC_CT_2_x,                   // 剩余电流CT_2增量

// };


#define CTU_CFG_VER        1       //配置参数版本号
#pragma pack(1) //一字节对齐
/* Ver:1
 *
 *  */
typedef struct GSE8615_CONFIG_V1
{
    // rcd_head hdr;
    // /* 通信参数 */
    // uint16_t uart_protocol[UART_MAX];           //通信协议  0=ModBus协议，1=DLT645协议
    // uint32_t uart_baud[UART_MAX];               //串口波特率
    // uint16_t modbus_slave_addr;                     //modbus从机地址
    // uint16_t uart_check[UART_MAX];              //串口校验位格式
    // uint8_t dlt645_bcd_addr[6];                     //dlt645通信地址
    /* 基本参数 */
    uint32_t show_ctrl;                             //显示配置 0：显示二次值，1：显示一次值
    /* IO参数 */
    uint32_t DI_delay[KI_MAX];                      //DI防抖时间

    uint32_t DO_delay[KO_MAX];                      //DO保持时间
    // /* 显示参数 */
    // uint16_t backlight_time;                        //背光时间
    // uint16_t backlight_Rate;                        //背光亮度
    // uint16_t constrast;                             //对比度
    // /* 装置维护 */
    // uint16_t user_password;                         //用户密码
    // uint16_t admin_password;                        //厂商密码
    // uint16_t button_func;                           //按键模式
    // uint16_t iwdg_timeout;                          //独立看门狗看门狗超时时间
    // uint16_t power_ctrl;                            //电源中断投退
    // uint16_t n_topo;                //N相拓扑识别功能，0：不使能，1：使能
    // /* 拓扑识别参数 */
    // uint32_t trig_setting_hi;                       //特征识别门槛上限
    // uint32_t trig_setting_low;                      //特征识别门槛下限
    // uint16_t trig_cycle_dc_setting;                 //周波直流门槛值
    // uint16_t trig_sample_setting;                   //采样值突变量门槛值
    // uint16_t trig_confirm_num;                      //特征识别次数
    // uint32_t n_trig_setting_hi;                     //N相特征识别门槛上限
    // uint32_t n_trig_setting_low;                    //N相特征识别门槛下限
    // uint16_t n_trig_cycle_dc_setting;               //N相周波直流门槛值
    // uint16_t n_trig_sample_setting;                 //N相采样值突变量门槛值
    // uint16_t topo_timeout;                          //拓扑识别超时时间
    // uint16_t topo_pxy_setting;                      //相关系数门槛值
    // uint16_t topo_filter_threshold;                 //滤波门槛值
    // uint16_t topo_mutation_threshold;               //突变量门槛值
    // /* 无线配置 */
    // uint8_t  wl_channel;                            //无线信道
    // uint16_t wl_addr;                               //无线地址

    uint32_t yk_do_delay[KO_MAX];                   // 手动开出保持时间

}GSE8625_CfgTypeDef_Vlast;

#pragma pack()

extern GSE8625_CfgTypeDef_Vlast ctu_cfg;

void ctu_cfg_check(void);
void ctu_cfg_save(void);

#endif /* APPLICATIONS_CTU_CFG_CTU_CFG_H_ */