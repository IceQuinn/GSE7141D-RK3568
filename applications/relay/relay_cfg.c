/*
#include <relay/relay_cfg.h>
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-08-01     Administrator       the first version
 */
#include <rtthread.h>
// #include "ctu_cfg.h"
//#include "measurement.h"
// #include "crc16.h"
// #include "types.h"
#include "relay_cfg.h"
// #include "user_modbus.h"
#include "sys.h"
#include "event_deal.h"
#include "eep_mgmt.h"
#include "drv_ex_flash.h"
#include "user_ex_flash_mgmt.h"
#include "share_memory.h"

#define DBG_TAG "relay_cfg"
#define DBG_LVL DBG_LOG
#include <rtdbg.h>

relay relay_cfg;

struct relay_cfg_sta_str relay_cfg_sta;

// relay_data_center_typedef relay_data_center[] = {
// {CT_PRIMARY_SIDE,                       &relay_cfg.ct_primary_side,                     1,  2, TYPE_U16,     _RW, 1,    9999,  },//CT一次侧
// {CT_SECONDARY_SIDE,                     &relay_cfg.ct_secondary_side,                   1,  2, TYPE_U16,     _RW, 1,    5,     },//CT二次侧
// {INC_CT_PRI,                            &relay_cfg.Inc_ct_pri,                          1,  2, TYPE_U16,     _RW, 500,  5000,  },//剩余电流CT一次侧
// {INC_CT_SEC,                            &relay_cfg.Inc_ct_sec,                          1,  2, TYPE_U16,     _RW, 1,    5,     },//剩余电流CT二次侧

// {CT_PRIMARY_RATE,                       &relay_cfg.ct_primary_side,                     1,  2, TYPE_U16,     _RW, 1,    9999,  },//CT一次侧
// {CT_SECOND_RATE,                        &relay_cfg.ct_secondary_side,                   1,  2, TYPE_U16,     _RW, 1,    5,     },//CT二次侧
// {IR_PRINARY_RATE,                       &relay_cfg.Inc_ct_pri,                          1,  2, TYPE_U16,     _RW, 500,  5000,  },//剩余电流CT一次侧
// {IR_SECOND_RATE,                        &relay_cfg.Inc_ct_sec,                          1,  2, TYPE_U16,     _RW, 1,    5,     },//剩余电流CT二次侧

// {_FUNC_SHORT_CIRCUIT,                   &relay_cfg.func_short_circuit,                  1,  2, TYPE_U8,      _RW, 0,     1,     },//短路保护-功能投退
// {_FUNC_OVERLOAD,                        &relay_cfg.func_overload,                       1,  2, TYPE_U8,      _RW, 0,     1,     },//短路保护-功能投退
// {_FUNC_OVER_VOLTAGE,                    &relay_cfg.func_over_voltage,                   1,  2, TYPE_U8,      _RW, 0,     1,     },//电压越上限-功能投退
// {_FUNC_UNDER_VOLTAGE,                   &relay_cfg.func_under_voltage,                  1,  2, TYPE_U8,      _RW, 0,     1,     },//电压越上限-功能投退
// {_FUNC_OPEN_PHASE,                      &relay_cfg.func_open_phase,                     1,  2, TYPE_U8,      _RW, 0,     1,     },//缺相检测-功能投退
// {_FUNC_U_ORDER,                         &relay_cfg.func_u_order,                        1,  2, TYPE_U8,      _RW, 0,     1,     },//电压相序检测-功能投退
// {_FUNC_I_ORDER,                         &relay_cfg.func_i_order,                        1,  2, TYPE_U8,      _RW, 0,     1,     },//电流相序检测-功能投退
// {_FUNC_PHASE_BREAK,                     &relay_cfg.func_phase_break,                    1,  2, TYPE_U8,      _RW, 0,     1,     },//断零检测-功能投退
// {_FUNC_RESIDUAL_CURRENT,                &relay_cfg.func_residual_current,               1,  2, TYPE_U8,      _RW, 0,     1,     },//断零检测-功能投退
// {_FUNC_TC1,                             &relay_cfg.func_temp[TEMP_CHAN_1],              1,  2, TYPE_U8,      _RW, 0,     1,     },//温度保护通道1-功能投退
// {_FUNC_TC2,                             &relay_cfg.func_temp[TEMP_CHAN_2],              1,  2, TYPE_U8,      _RW, 0,     1,     },//温度保护通道2-功能投退
// {_FUNC_TC3,                             &relay_cfg.func_temp[TEMP_CHAN_3],              1,  2, TYPE_U8,      _RW, 0,     1,     },//温度保护通道3-功能投退
// //{_FUNC_TC4,                             &relay_cfg.func_temp[TEMP_CHAN_4],              1,  2, TYPE_U8,      _RW, 0,     1,     },//温度保护通道4-功能投退
// {_FUNC_QUICK_BREAK_CURRENT,             &relay_cfg.func_quick_break_current,            1,  2, TYPE_U8,      _RW, 0,     1,     },//温度保护通道-功能投退
// {_FUNC_LIMIT_TIME_QUICKBREAK_CURRENT,   &relay_cfg.func_limit_time_quickbreak_current,  1,  2, TYPE_U8,      _RW, 0,     1,     },//限时速断电流保护-功能投退
// {_FUNC_OVER_CURRENT,                    &relay_cfg.func_over_current,                   1,  2, TYPE_U8,      _RW, 0,     1,     },//过电流保护-功能投退
// {_FUNC_LOST_PHASE,                      &relay_cfg.func_lost_phase,                     1,  2, TYPE_U8,      _RW, 0,     1,     },//全失压保护-功能投退
// {_FUNC_OUT_FREQUENCE_H,                 &relay_cfg.func_high_frequence,                 1,  2, TYPE_U8,      _RW, 0,     1,     },//频率越上限-功能投退
// {_FUNC_OUT_FREQUENCE_L,                 &relay_cfg.func_low_frequence,                  1,  2, TYPE_U8,      _RW, 0,     1,     },//频率越下限-功能投退
// {_FUNC_3I0,                             &relay_cfg.func_3I0,                            1,  2, TYPE_U8,      _RW, 0,     1,     },//零序过流保护-功能投退

// {_SHORT_CIRCUIT_SETTING,                 &relay_cfg.short_circuit_setting,              10, 2, TYPE_U32,     _RW, 5,    5000, },//短路保护-动作定值
// {_SHORT_CIRCUIT_TDELAY,                  &relay_cfg.short_circuit_tdelay,               10, 2, TYPE_U32,     _RW, 0,    9900, },//短路保护-动作延时
// {_SHORT_CIRCUIT_KO_IDX,                  &relay_cfg.short_circuit_ko_idx,               1,  2, TYPE_U16,     _RW, 0,    3,     },//短路保护-动作出口

// {_OVERCURRENT_SETTING,                   &relay_cfg.overcurrent_setting,                10, 2, TYPE_U32,     _RW, 5,    5000, },//过流保护-动作定值
// {_OVERCURRENT_T_DELAY,                   &relay_cfg.overcurrent_t_delay,                10, 2, TYPE_U32,     _RW, 0,    9900, },//过流保护-动作延时
// {_OVERCURRENT_KO_IDX,                    &relay_cfg.overcurrent_ko_idx,                 1,  2, TYPE_U16,     _RW, 0,    3,     },//过流保护-动作出口

// {_OVERLOAD_SETTING,                      &relay_cfg.overload_setting,                   10, 2, TYPE_U32,     _RW, 5,    5000, },//过载保护-动作定值
// {_OVERLOAD_TDELAY,                       &relay_cfg.overload_t_delay,                   10, 2, TYPE_U32,     _RW, 0,    9900, },//过载保护-动作时间
// {_OVERLOAD_KO_IDX,                       &relay_cfg.overload_ko_idx,                    1,  2, TYPE_U16,     _RW, 0,    3,     },//过载保护-动作出口

// {_QUICKBREAK_CURRENT_SETTING,            &relay_cfg.quickbreak_current_setting,         10, 2, TYPE_U32,     _RW, 5,    5000, },//速断电流保护-动作定值
// {_QUICKBREAK_CURRENT_T_DELAY,            &relay_cfg.quickbreak_current_t_delay,         10, 2, TYPE_U32,     _RW, 0,    9900, },//速断电流保护-动作延时
// {_QUICKBREAK_CURRENT_KO_IDX,             &relay_cfg.quickbreak_current_ko_idx,          1,  2, TYPE_U16,     _RW, 0,    3,     },//速断电流保护-动作出口

// {_LIMIT_T_QUICKBREAK_CURRENT_SETTING,    &relay_cfg.limit_t_quickbreak_current_setting, 10, 2, TYPE_U32,     _RW, 5,    5000, },//限时速断电流保护-动作定值
// {_LIMIT_T_QUICKBREAK_CURRENT_T_DELAY,    &relay_cfg.limit_t_quickbreak_current_t_delay, 10, 2, TYPE_U32,     _RW, 0,    9900, },//限时速断电流保护-动作延时
// {_LIMIT_T_QUICKBREAK_CURRENT_KO_IDX,     &relay_cfg.limit_t_quickbreak_current_ko_idx,  1,  2, TYPE_U16,     _RW, 0,    3,     },//限时速断电流保护-动作出口

// {_OPENPHASE_SETTING_H,                   &relay_cfg.openphase_setting_h,                0.1,2, TYPE_U16,     _RW, 13200, 13200,  },//电压缺相-有压门槛-动作定值
// {_OPENPHASE_SETTING_L,                   &relay_cfg.openphase_setting_l,                0.1,2, TYPE_U16,     _RW, 4400,  4400,   },//电压缺相-无压门槛-动作定值
// {_OPENPHASE_TDELAY,                      &relay_cfg.openphase_tdelay,                   10, 2, TYPE_U32,     _RW, 0,    9900, },//电压缺相-动作延时
// {_OPENPHASE_KO_IDX,                      &relay_cfg.openphase_ko_idx,                   1,  2, TYPE_U16,     _RW, 0,    3,     },//电压缺相-动作出口

// {_HIGH_FREQUENCE_SETTING,                &relay_cfg.high_frequence_setting,             1,  2, TYPE_U16,     _RW, 5000, 6500,  },//频率越上限-动作定值
// {_HIGH_FREQUENCE_TDELAY,                 &relay_cfg.high_frequence_tdelay,              10, 2, TYPE_U32,     _RW, 0,    9900, },//频率越上限-动作延时
// {_HIGH_FREQUENCE_KO_IDX,                 &relay_cfg.high_frequence_ko_idx,              1,  2, TYPE_U16,     _RW, 0,    3,     },//频率越上限-动作出口

// {_LOW_FREQUENCE_SETTING,                 &relay_cfg.low_frequence_setting,              1,  2, TYPE_U16,     _RW, 4500, 5000,  },//频率越下限-动作定值
// {_LOW_FREQUENCE_TDELAY,                  &relay_cfg.low_frequence_tdelay,               10, 2, TYPE_U32,     _RW, 0,    9900, },//频率越下限-动作延时
// {_LOW_FREQUENCE_KO_IDX,                  &relay_cfg.low_frequence_ko_idx,               1,  2, TYPE_U16,     _RW, 0,    3,     },//频率越下限-动作出口

// {_PHASE_UORDER_TDELAY,                   &relay_cfg.phase_u_order_tdelay,               10, 2, TYPE_U32,     _RW, 0,    9900, },//电压相序检测-动作延时
// {_PHASE_UORDER_KO_IDX,                   &relay_cfg.phase_u_order_ko_idx,               1,  2, TYPE_U16,     _RW, 0,    3,     },//电压相序检测-动作出口

// {_PHASE_IORDER_TDELAY,                   &relay_cfg.phase_i_order_tdelay,               10, 2, TYPE_U32,     _RW, 0,    9900, },//电流相序检测-动作延时
// {_PHASE_IORDER_KO_IDX,                   &relay_cfg.phase_i_order_ko_idx,               1,  2, TYPE_U16,     _RW, 0,    3,     },//电流相序检测-动作出口

// {_OVERVOLTAGE_SETTING,                   &relay_cfg.overvoltage_setting,                0.1,4, TYPE_U16,     _RW, 1000, 26400,  },//过压保护-动作定值
// {_OVERVOLTAGE_T_DELAY,                   &relay_cfg.overvoltage_t_delay,                10, 2, TYPE_U32,     _RW, 0,    9900, },//过压保护-动作延时
// {_OVERVOLTAGE_KO_IDX,                    &relay_cfg.overvoltage_ko_idx,                 1,  2, TYPE_U16,     _RW, 0,    3,     },//过压保护-动作出口

// {_UNDERVOLTAGE_SETTING,                  &relay_cfg.undervoltage_setting,               0.1,2, TYPE_U16,     _RW, 1000, 26400,  },//欠压保护-动作定值(欠压门槛)
// {_UNDERVOLTAGE_TDELAY,                   &relay_cfg.undervoltage_t_delay,               10, 2, TYPE_U32,     _RW, 0,    9900, },//欠压保护-动作延时
// {_UNDERVOLTAGE_KO_IDX,                   &relay_cfg.undervoltage_ko_idx,                1,  2, TYPE_U16,     _RW, 0,    3,     },//欠压保护-动作出口

// {_LOSTPHASE_SETTING,                     &relay_cfg.lostphase_setting,                  0.1,2, TYPE_U16,     _RW, 200,  11000,  },//失压-动作定值
// {_LOSTPHASE_TDELAY,                      &relay_cfg.lostphase_tdelay,                   10, 2, TYPE_U32,     _RW, 0,    9900, },//失压-动作延时
// {_LOSTPHASE_KO_IDX,                      &relay_cfg.lostphase_ko_idx,                   1,  2, TYPE_U16,     _RW, 0,    3,     },//失压-动作出口

// {_PHASE_BREAK_TDELAY,                    &relay_cfg.phase_break_tdelay,                 10, 2, TYPE_U32,     _RW, 0,    9900, },//断零检测-动作延时
// {_PHASE_BREAK_KO_IDX,                    &relay_cfg.phase_break_ko_idx,                 1,  2, TYPE_U16,     _RW, 0,    3,     },//断零检测-动作出口

// {__3I0_SETTING,                          &relay_cfg._3I0_setting,                       10, 2, TYPE_U32,     _RW, 5,    5000, },//零序过流保护-动作定值
// {__3I0_TDELAY,                           &relay_cfg._3I0_t_delay,                       10, 2, TYPE_U32,     _RW, 0,    9900, },//零序过流保护-动作延时
// {__3I0_KO_IDX,                           &relay_cfg._3I0_ko_idx,                        1,  2, TYPE_U16,     _RW, 0,    3,     },//零序过流保护-动作出口

// {_RESIDUAL_CURRENT_SETTING,              &relay_cfg.residual_current_setting,           1,  2, TYPE_U16,     _RW, 20,   2000,  },//接地(剩余电流)保护-动作定值
// {_RESIDUAL_CURRENT_T_DELAY,              &relay_cfg.residual_current_t_delay,           10, 2, TYPE_U32,     _RW, 0,    9900, },//接地(剩余电流)保护-动作延时
// {_RESIDUAL_CURRENT_KO_IDX,               &relay_cfg.residual_current_ko_idx,            1,  2, TYPE_U16,     _RW, 0,    3,     },//接地(剩余电流)保护-动作出口

// {_TEMP1_SETTING,                         &relay_cfg.temp_setting[TEMP_CHAN_1],          1,  2, TYPE_U16,     _RW, 400,  2000,  },//温度1通道-动作定值
// {_TEMP1_T_DELAY,                         &relay_cfg.temp_tdelay[TEMP_CHAN_1],           1,  2, TYPE_U16,     _RW, 1,    6000,  },//温度1通道-时间定值
// {_TEMP1_T_KO_IDX,                        &relay_cfg.temp_ko_idx[TEMP_CHAN_1],           1,  2, TYPE_U16,     _RW, 0,    3,     },//温度1通道-动作出口

// {_TEMP2_SETTING,                         &relay_cfg.temp_setting[TEMP_CHAN_2],          1,  2, TYPE_U16,     _RW, 400,  2000,  },//温度2通道-动作定值
// {_TEMP2_T_DELAY,                         &relay_cfg.temp_tdelay[TEMP_CHAN_2],           1,  2, TYPE_U16,     _RW, 1,    6000,  },//温度2通道-时间定值
// {_TEMP2_T_KO_IDX,                        &relay_cfg.temp_ko_idx[TEMP_CHAN_2],           1,  2, TYPE_U16,     _RW, 0,    3,     },//温度2通道-动作出口

// {_TEMP3_SETTING,                         &relay_cfg.temp_setting[TEMP_CHAN_3],          1,  2, TYPE_U16,     _RW, 400,  2000,  },//温度3通道-动作定值
// {_TEMP3_T_DELAY,                         &relay_cfg.temp_tdelay[TEMP_CHAN_3],           1,  2, TYPE_U16,     _RW, 1,    6000,  },//温度3通道-时间定值
// {_TEMP3_T_KO_IDX,                        &relay_cfg.temp_ko_idx[TEMP_CHAN_3],           1,  2, TYPE_U16,     _RW, 0,    3,     },//温度3通道-动作出口

// //{_TEMP4_SETTING,                         &relay_cfg.temp_setting[TEMP_CHAN_4],          1,  2, TYPE_U16,     _RW, 400,  2000,  },//温度4通道-动作定值
// //{_TEMP4_T_DELAY,                         &relay_cfg.temp_tdelay[TEMP_CHAN_4],           1,  2, TYPE_U16,     _RW, 1,    6000,  },//温度4通道-时间定值
// //{_TEMP4_T_KO_IDX,                        &relay_cfg.temp_ko_idx[TEMP_CHAN_4],           1,  2, TYPE_U16,     _RW, 0,    3,     },//温度4通道-动作出口


// };

// int16_t relay_data_search(uint32_t addr)
// {
//     int16_t i = 0;
//     while(i < countof(relay_data_center))
//     {
//         if(relay_data_center[i].modbus_idx == addr)
//         {
//             return i;
//         }
//         else
//         {
//             i++;
//         }
//     }
//     LOG_W("Find data form relay data center failed! Try again. modbus_idx=%d", addr);
//     return -RT_ERROR;
// }

// /* 通过序号查找原始数据地址并写入数据 */
// int32_t write_relay_val(uint32_t modbus_idx, int32_t val)
// {
//     int16_t i = 0;

//     i = relay_data_search(modbus_idx);

//     if(-RT_ERROR == i) return -RT_ERROR;

//     if((relay_data_center[i].r_w != _RW) && (relay_data_center[i].r_w != _W))
//     {
//         LOG_E("The address can not write. Addr = %d", modbus_idx);

//         return -RT_ERROR;
//     }

//     if((val < relay_data_center[i].min_val) || (relay_data_center[i].max_val < val))
//     {
//         LOG_E("Write relay val out of limit:%d(%d~%d)", val, relay_data_center[i].min_val, relay_data_center[i].max_val);
//         return -RT_EINVAL;
//     }
//     int32_t original_val = 0;
//     read_relay_val(modbus_idx, &original_val);      // 原始数值

//     int32_t temp_val = val * relay_data_center[i].realy_coe;                // 实际修改的数值
//     int32_t temp_original_val = temp_val / relay_data_center[i].realy_coe;  // Modbus实际有效的数值

//     if((original_val == temp_val) && (temp_original_val != val))
//     {
//         // 原始数值和舍弃精度后的数值一样，并且舍弃精度后的数值和写下的数值不一样，说明修改的数值，只有最小数值变化，这种修改，无效
//         // 如，过压定值，原始数值是2630，写下数值是26309，舍弃精度后2630，则写入无效。
//         rt_kprintf("Write Relay Val Accuracy exception\r\n");
//         return 1;
//     }
//     temp_val = val * relay_data_center[i].realy_coe;

//     SetDataFromAddr(relay_data_center[i].data_Type, relay_data_center[i].data_ptr, temp_val);

//     relay_cfg_save();

//     return RT_EOK;
// }

// /* 通过序号查找原始数据地址并读取数据 */
// int32_t read_relay_val(uint32_t modbus_idx, int32_t *val)
// {
//     int16_t i = 0;

//     i = relay_data_search(modbus_idx);
//     if(-1 == i) return -RT_ERROR;

//     *val = GetDataFromAddr(relay_data_center[i].data_Type, relay_data_center[i].data_ptr);

//     return *val;
// }

// /* 通过基址确定该基址要写入几个字节 */
// uint8_t get_relay_byte_by_idx(uint32_t modbus_idx)
// {
//     int16_t i = 0;
//     i = relay_data_search(modbus_idx);
//     if(-1 == i) return -RT_ERROR;

// //    return GetDataByteFromType(relay_data_center[i].data_Type);
//     return relay_data_center[i].Reg_Size;
// }

void relay_cfg_reset(void)
{
    relay_cfg.func_overload               = 0;        //过载保护-功能投退
    relay_cfg.func_short_circuit          = 0;        //短路保护-功能投退
    relay_cfg.func_quick_break_current    = 0;        //速断电流保护-功能投退
    relay_cfg.func_limit_time_quickbreak_current  = 0;//限时速断电流保护-功能投退
    relay_cfg.func_over_current           = 0;        //过电流保护-功能投退
    relay_cfg.func_3I0                    = 0;        //零序过流保护-功能投退
    relay_cfg.func_open_phase             = 0;        //缺相检测-功能投退
    relay_cfg.func_u_order                = 0;        //电压相序检测-功能投退
    relay_cfg.func_i_order                = 0;        //电流相序检测-功能投退
    relay_cfg.func_phase_break            = 0;        //断零检测-功能投退
    relay_cfg.func_residual_current       = 0;        //接地检测-功能投退
    relay_cfg.func_over_voltage           = 0;        //电压越上限-功能投退
    relay_cfg.func_under_voltage          = 0;        //电压越下限-功能投退
    relay_cfg.func_lost_phase             = 0;        //全失压检测-功能投退
    relay_cfg.func_high_frequence         = 0;        //频率越上限-功能投退
    relay_cfg.func_low_frequence          = 0;        //频率越下限-功能投退

    relay_cfg.func_temp[TEMP_CHAN_1]      = 0;        //TC1温度保护-功能投退
    relay_cfg.func_temp[TEMP_CHAN_2]      = 0;        //TC2温度保护-功能投退
    relay_cfg.func_temp[TEMP_CHAN_3]      = 0;        //TC3温度保护-功能投退
    //relay_cfg.func_temp[TEMP_CHAN_4]      = 0;        //TC4温度保护-功能投退

    relay_cfg.overload_setting            = 20000;     //过载保护电流阈值，20.000A
    relay_cfg.overload_t_delay            = 1000;    //过载保护动作时间,1.000s
    relay_cfg.overload_ko_idx             = 0;        //过载保护动作出口

    relay_cfg.short_circuit_setting       = 20000;     //短路保护二点电流阈值,20.000A
    relay_cfg.short_circuit_tdelay        = 100;    //短路保护动作延时,0.100s
    relay_cfg.short_circuit_ko_idx        = 0;        //短路保护动作出口

    relay_cfg.quickbreak_current_setting  = 20000;    //速断电流保护-动作定值,20.000A
    relay_cfg.quickbreak_current_t_delay  = 0;        //速断电流保护-动作延时，默认0，无延时（不可整定）
    relay_cfg.quickbreak_current_ko_idx   = 0;        //速断电流保护-动作出口

    relay_cfg.limit_t_quickbreak_current_setting = 20000; //限时速断电流保护-动作定值，20.000A
    relay_cfg.limit_t_quickbreak_current_t_delay = 0; //限时速断电流保护-动作延时，默认0s，
    relay_cfg.limit_t_quickbreak_current_ko_idx  = 0;     //限时速断电流保护-动作出口，默认0，无出口

    relay_cfg.overcurrent_setting         = 20000;    //过流保护-动作定值，默认20.000A
    relay_cfg.overcurrent_t_delay         = 0;    //过流保护-动作延时,0.000s
    relay_cfg.overcurrent_ko_idx          = 0;        //过流保护-动作出口

    relay_cfg._3I0_setting                = 10000;    //零序过流保护-动作定值，默认10000mA
    relay_cfg._3I0_t_delay                = 10000;    //零序过流保护-动作延时，默认10000ms，
    relay_cfg._3I0_ko_idx                 = 0;        //零序过流保护-动作出口，默认0，无出口

    relay_cfg.openphase_setting_h         = 1320;     //缺相-有压门槛值   132.0V
    relay_cfg.openphase_setting_l         = 440;      //缺相-有压门槛值   44.0V
    relay_cfg.openphase_tdelay            = 1000;     //缺相-有压动作延时,1.000s
    relay_cfg.openphase_ko_idx            = 0;        //缺相-有压动作出口

    relay_cfg.phase_u_order_tdelay           = 30000;   //电压相序检测-动作延时,30.000s
    relay_cfg.phase_u_order_ko_idx           = 0;       //电压相序检测-动作出口

    relay_cfg.phase_i_order_tdelay           = 30000;   //电流相序检测-动作延时,30.000s
    relay_cfg.phase_i_order_ko_idx           = 0;       //电流相序检测-动作出口

    relay_cfg.phase_break_tdelay          = 1000;    //断零触发时间,1.000s
    relay_cfg.phase_break_ko_idx          = 0;        //断零动作出口

    relay_cfg.residual_current_setting    = 500;     //接地(剩余电流)保护-动作定值，默认0.500S
    relay_cfg.residual_current_t_delay    = 20000;    //接地(剩余电流)保护-动作延时，默认20.000s
    relay_cfg.residual_current_ko_idx     = 0;        //接地(剩余电流)保护-动作出口，默认0，无出口

    relay_cfg.overvoltage_setting         = 2640;     //过压保护-动作定值，默认264.0V
    relay_cfg.overvoltage_t_delay         = 1000;    //过压保护-动作延时，默认1.000s
    relay_cfg.overvoltage_ko_idx          = 0;        //过压保护-动作出口，默认0，无出口

    relay_cfg.undervoltage_setting        = 1540;     //欠压保护-动作定值(欠压门槛)，默认154.0V
    relay_cfg.undervoltage_t_delay        = 1000;    //欠压保护-动作延时，默认1.000s，
    relay_cfg.undervoltage_ko_idx         = 0;        //欠压保护-动作出口，默认0，无出口

    relay_cfg.lostphase_setting           = 440;      //失压动作定值
    relay_cfg.lostphase_tdelay            = 10000;    //失压动作延时
    relay_cfg.lostphase_ko_idx            = 0;        //失压动作出口

    relay_cfg.high_frequence_setting      = 5050;     //频率越上限-动作定值
    relay_cfg.high_frequence_tdelay       = 10000;    //频率越上限-动作延时
    relay_cfg.high_frequence_ko_idx       = 0;        //频率越上限-动作出口

    relay_cfg.low_frequence_setting       = 4950;     //频率越下限-动作定值
    relay_cfg.low_frequence_tdelay        = 10000;    //频率越下限-动作延时
    relay_cfg.low_frequence_ko_idx        = 0;        //频率越下限-动作出口

    relay_cfg.temp_setting[TEMP_CHAN_1]   = 700,      //温度1通道-动作定值
    relay_cfg.temp_tdelay[TEMP_CHAN_1]    = 60,       //温度1通道-时间定值
    relay_cfg.temp_ko_idx[TEMP_CHAN_1]    = 0,        //温度1通道-动作出口

    relay_cfg.temp_setting[TEMP_CHAN_2]   = 700,      //温度2通道-动作定值
    relay_cfg.temp_tdelay[TEMP_CHAN_2]    = 60,       //温度2通道-时间定值
    relay_cfg.temp_ko_idx[TEMP_CHAN_2]    = 0,        //温度2通道-动作出口

    relay_cfg.temp_setting[TEMP_CHAN_3]   = 700,      //温度3通道-动作定值
    relay_cfg.temp_tdelay[TEMP_CHAN_3]    = 60,       //温度3通道-时间定值
    relay_cfg.temp_ko_idx[TEMP_CHAN_3]    = 0,        //温度3通道-动作出口

//    relay_cfg.temp_setting[TEMP_CHAN_4]   = 700,      //温度4通道-动作定值
//    relay_cfg.temp_tdelay[TEMP_CHAN_4]    = 60,       //温度4通道-时间定值
//    relay_cfg.temp_ko_idx[TEMP_CHAN_4]    = 0,        //温度4通道-动作出口

    relay_cfg.ct_primary_side             = 400;      //CT一次侧
    relay_cfg.ct_secondary_side           = 5;        //CT二次侧
    relay_cfg.Inc_ct_pri                  = 2000;     //剩余电流CT一次侧
    relay_cfg.Inc_ct_sec                  = 1;        //剩余电流CT二次侧
}

// 保存保护定值
uint32_t relay_power_down_time = 0;
void relay_cfg_save(void)
{
    if(is_power_down() && !is_power_down_legal_work()){
        LOG_E("Power Down! relay_cfg_save Quit");
        return ;
    }
    AB_save(write_eeprom, EEP_RELAY_ADDR_A, EEP_RELAY_ADDR_B, &relay_cfg, RELAY_CFG_VER, sizeof(relay_cfg), "EEPROM RELAY CFG");
}
MSH_CMD_EXPORT(relay_cfg_save, relay_cfg_save);

// 定值初始化并保存
void relay_cfg_reinit(void)
{
    relay_cfg_reset();
    relay_cfg_save();
    relay_cfg_sta.relay_cfg_check_sta_bit = 0;
    check_save_sta.check_relay_sta = 0;
}
MSH_CMD_EXPORT(relay_cfg_reinit, relay_cfg_reinit);


void relay_cfg_init(void)
{
    // int check_sta = 0;
    // check_sta = AB_check(read_eeprom,       //读接口
    //                 write_eeprom,           //写接口
    //                 EEP_RELAY_ADDR_A,       //A区地址
    //                 EEP_RELAY_ADDR_B,       //B区地址
    //                 &relay_cfg,             //数据内存
    //                 sizeof(relay_cfg),      //数据大小
    //                 "EEPROM RELAY CFG");    //描述
    // if(1 == check_sta)
    // {
    //     relay_cfg_sta.relay_cfg_check_sta_bit = 1;
    //     check_save_sta.check_relay_sta = 1;
    //     Send_Event_To_Cache(ETP_VALUE_CHECK_ERROR, EVT_SET, RT_NULL);
    //     relay_cfg_reinit();
    // }
}

//------------------------------------------------------------------- 保护校准系数 ------------------------------------------------------------------

struct relay_coe_str  relay_coe;


void relay_coe_reset(void)
{
    relay_coe.relay_cali_coe[RELAY_CHNL_Ua] = 453.113;
    relay_coe.relay_cali_coe[RELAY_CHNL_Ub] = 453.105;
    relay_coe.relay_cali_coe[RELAY_CHNL_Uc] = 453.091;

    relay_coe.relay_cali_coe[RELAY_CHNL_Ia] = 6966.82471;
    relay_coe.relay_cali_coe[RELAY_CHNL_Ib] = 6966.82471;
    relay_coe.relay_cali_coe[RELAY_CHNL_Ic] = 6966.82471;
    relay_coe.relay_cali_coe[RELAY_CHNL_In] = 6964.1792;
}

// 保存保护校准系数
//uint32_t relay_power_down_time = 0;
void relay_coe_save(void)
{
    if(is_power_down() && !is_power_down_legal_work()){
        LOG_E("Power Down relay_coe_save Quit");
        return ;
    }
    AB_save(flash_write, FLASH_RELAY_COE_A_ADDR, FLASH_RELAY_COE_B_ADDR, &relay_coe, RELAY_COE_VER, sizeof(relay_coe), "FLASH RELAY COE");
}
MSH_CMD_EXPORT(relay_coe_save, relay_coe_save);

// 保护校准系数初始化并保存
void relay_coe_reinit(void)
{
    relay_coe_reset();
    relay_coe_save();
    relay_cfg_sta.relay_coe_check_sta_bit = 0;
}
MSH_CMD_EXPORT(relay_coe_reinit, relay_coe_reinit);

void relay_coe_show(void)
{
    char tmp_str[100] = {0};

    //获取电压有效值
    sprintf(tmp_str, "relay coe ua: %f", relay_coe.relay_cali_coe[RELAY_CHNL_Ua]);
    rt_kprintf("%s\n", tmp_str);

    sprintf(tmp_str, "relay coe ub: %f", relay_coe.relay_cali_coe[RELAY_CHNL_Ub]);
    rt_kprintf("%s\n", tmp_str);

    sprintf(tmp_str, "relay coe uc: %f", relay_coe.relay_cali_coe[RELAY_CHNL_Uc]);
    rt_kprintf("%s\n", tmp_str);

    sprintf(tmp_str, "relay coe ia: %f", relay_coe.relay_cali_coe[RELAY_CHNL_Ia]);
    rt_kprintf("%s\n", tmp_str);

    sprintf(tmp_str, "relay coe ib: %f", relay_coe.relay_cali_coe[RELAY_CHNL_Ib]);
    rt_kprintf("%s\n", tmp_str);

    sprintf(tmp_str, "relay coe ic: %f", relay_coe.relay_cali_coe[RELAY_CHNL_Ic]);
    rt_kprintf("%s\n", tmp_str);

    sprintf(tmp_str, "relay coe in: %f", relay_coe.relay_cali_coe[RELAY_CHNL_In]);
    rt_kprintf("%s\n", tmp_str);

}
MSH_CMD_EXPORT(relay_coe_show, relay_coe_show);

void relay_coe_init(void)
{
    tdsSetRamCalc *setting_Ptr = shm_get_setting2_ptr();

    relay_coe.relay_cali_coe[RELAY_CHNL_Ua] = setting_Ptr[RELAY_COE_UA].tSetAct.fVal;
    relay_coe.relay_cali_coe[RELAY_CHNL_Ub] = setting_Ptr[RELAY_COE_UB].tSetAct.fVal;
    relay_coe.relay_cali_coe[RELAY_CHNL_Uc] = setting_Ptr[RELAY_COE_UC].tSetAct.fVal;

    relay_coe.relay_cali_coe[RELAY_CHNL_Ia] = setting_Ptr[RELAY_COE_IA].tSetAct.fVal;
    relay_coe.relay_cali_coe[RELAY_CHNL_Ib] = setting_Ptr[RELAY_COE_IB].tSetAct.fVal;
    relay_coe.relay_cali_coe[RELAY_CHNL_Ic] = setting_Ptr[RELAY_COE_IC].tSetAct.fVal;
    relay_coe.relay_cali_coe[RELAY_CHNL_In] = setting_Ptr[RELAY_COE_IN].tSetAct.fVal;

#if 0
    int check_sta = 0;
    check_sta = AB_check(flash_read,       //读接口
                    flash_write,           //写接口
                    FLASH_RELAY_COE_A_ADDR,//A区地址
                    FLASH_RELAY_COE_B_ADDR,//B区地址
                    &relay_coe,             //数据内存
                    sizeof(relay_coe),      //数据大小
                    "FLASH RELAY COE");    //描述
    if(1 == check_sta)
    {
        relay_cfg_sta.relay_coe_check_sta_bit = 1;
        Send_Event_To_Cache(ETP_RELAY_COE_CHECK_ERROR, EVT_SET, RT_NULL);
    }
#endif
}


