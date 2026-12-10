/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-08-01     Administrator       the first version
 */
#ifndef APPLICATIONS_RELAY_RELAY_CFG_H_
#define APPLICATIONS_SRC_RELAY_CFG_H_

#include <stdint.h>
#include "AB_check.h"

#define RELAY_CFG_VER        1       //配置参数版本号

#define PROTECT_FUNC_ENABLE

#ifdef PROTECT_FUNC_ENABLE
enum {
    TEMP_CHAN_1 = 0,
    TEMP_CHAN_2 = 1,
    TEMP_CHAN_3 = 2,
//    TEMP_CHAN_4 = 3,
    TEMP_CHAN_MAX = 3,
};
#endif



#pragma pack(1) //一字节对齐

typedef struct
{
    rcd_head hdr;
    uint8_t  func_overload;                         //过载保护-功能投退
    uint8_t  func_short_circuit;                    //短路保护-功能投退
    uint8_t  func_quick_break_current;              //速断电流保护-功能投退
    uint8_t  func_limit_time_quickbreak_current;    //限时速断电流保护-功能投退
    uint8_t  func_over_current;                     //过电流保护-功能投退
    uint8_t  func_3I0;                              //零序过流保护-功能投退
    uint8_t  func_open_phase;                       //缺相检测-功能投退
    uint8_t  func_u_order;                          //电压相序检测-功能投退
    uint8_t  func_i_order;                          //电流相序检测-功能投退
    uint8_t  func_phase_break;                      //断零检测-功能投退
    uint8_t  func_residual_current;                 //接地检测-功能投退
    uint8_t  func_over_voltage;                     //电压越上限-功能投退
    uint8_t  func_under_voltage;                    //电压越下限-功能投退
    uint8_t  func_lost_phase;                       //全失压检测-功能投退
    uint8_t  func_high_frequence;                   //频率越上限-功能投退
    uint8_t  func_low_frequence;                    //频率越下限-功能投退
#ifdef PROTECT_FUNC_ENABLE
    uint8_t  func_temp[TEMP_CHAN_MAX];              //温度保护通道-功能投退
#endif
    uint32_t overload_setting;                      //过载保护-动作定值
    uint32_t overload_t_delay;                      //过载保护-时间定值
    uint16_t overload_ko_idx;                       //过载保护-动作出口

    uint32_t short_circuit_setting;                 //短路保护-动作定值
    uint32_t short_circuit_tdelay;                  //短路保护-时间定值
    uint16_t short_circuit_ko_idx;                  //短路保护-动作出口

    uint32_t quickbreak_current_setting;            //速断电流保护-动作定值
    uint32_t quickbreak_current_t_delay;            //速断电流保护-时间定值
    uint16_t quickbreak_current_ko_idx;             //速断电流保护-动作出口

    uint32_t limit_t_quickbreak_current_setting;    //限时速断电流保护-动作定值
    uint32_t limit_t_quickbreak_current_t_delay;    //限时速断电流保护-时间定值
    uint16_t limit_t_quickbreak_current_ko_idx;     //限时速断电流保护-动作出口

    uint32_t overcurrent_setting;                   //过电流保护-动作定值
    uint32_t overcurrent_t_delay;                   //过电流保护-时间定值
    uint16_t overcurrent_ko_idx;                    //过电流保护-动作出口

    uint32_t _3I0_setting;                          //零序过流保护-动作定值
    uint32_t _3I0_t_delay;                          //零序过流保护-时间定值
    uint16_t _3I0_ko_idx;                           //零序过流保护-动作出口

    uint16_t openphase_setting_h;                   //缺相检测-有压门槛值
    uint16_t openphase_setting_l;                   //缺相检测-无压门槛值
    uint32_t openphase_tdelay;                      //缺相检测-时间定值
    uint16_t openphase_ko_idx;                      //缺相检测-动作出口

    uint32_t phase_u_order_tdelay;                  //电压相序检测-时间定值
    uint16_t phase_u_order_ko_idx;                  //电压相序检测-动作出口

    uint32_t phase_i_order_tdelay;                  //电流相序检测-时间定值
    uint16_t phase_i_order_ko_idx;                  //电流相序检测-动作出口

    uint32_t phase_break_tdelay;                    //断零检测-时间定值
    uint16_t phase_break_ko_idx;                    //断零检测-动作出口

    uint16_t residual_current_setting;              //接地检测-动作定值
    uint32_t residual_current_t_delay;              //接地检测-时间定值
    uint16_t residual_current_ko_idx;               //接地检测-动作出口

    uint16_t overvoltage_setting;                   //电压越上限-动作定值
    uint32_t overvoltage_t_delay;                   //电压越上限-时间定值
    uint16_t overvoltage_ko_idx;                    //电压越上限-动作出口

    uint16_t undervoltage_setting;                  //电压越下限-动作定值
    uint32_t undervoltage_t_delay;                  //电压越下限-时间定值
    uint16_t undervoltage_ko_idx;                   //电压越下限-动作出口

    uint16_t lostphase_setting;                     //失压门检测-动作定值
    uint32_t lostphase_tdelay;                      //失压动检测-时间定值
    uint16_t lostphase_ko_idx;                      //失压动检测-动作出口

    uint16_t high_frequence_setting;                //频率越上限-动作定值
    uint32_t high_frequence_tdelay;                 //频率越上限-时间定值
    uint16_t high_frequence_ko_idx;                 //频率越上限-动作出口

    uint16_t low_frequence_setting;                 //频率越下限-动作定值
    uint32_t low_frequence_tdelay;                  //频率越下限-时间定值
    uint16_t low_frequence_ko_idx;                  //频率越下限-动作出口
#ifdef PROTECT_FUNC_ENABLE
    uint16_t temp_setting[TEMP_CHAN_MAX];           //温度保护-动作定值
    uint16_t temp_tdelay[TEMP_CHAN_MAX];            //温度保护-时间定值
    uint16_t temp_ko_idx[TEMP_CHAN_MAX];            //温度保护-动作出口
#endif
    uint16_t ct_primary_side;                       //CT一次侧
    uint16_t ct_secondary_side;                     //CT二次侧
    uint16_t Inc_ct_pri;                            //剩余电流CT一次侧
    uint16_t Inc_ct_sec;                            //剩余电流CT二次侧
}relay;

extern relay relay_cfg;

typedef struct
{
    /* 点号 */
    uint16_t modbus_idx;            //modbus序号;
    /* 原始数据 */
    const void *data_ptr;             //原始数据地址
    float realy_coe;             //系数，写入数值*系数=原始数值
    uint8_t Reg_Size;               // 寄存器大小
    uint8_t  data_Type;              //数据类型

    /* 读写相关 */
    uint8_t  r_w;                   //读写标志位，支持只读、只写、读写
    int32_t  min_val;               //数据下限   --仅支持ui
    int32_t  max_val;               //数据上限   --仅支持ui
    /* 描述 */
    uint8_t  DescribeType[12];      //该类型的描述
}relay_data_center_typedef;

struct relay_cfg_sta_str
{
    union {
        uint32_t relay_cfg_sta_bits;
        struct{
            uint32_t relay_cfg_check_sta_bit    :1; // 保护配置校验状态
            uint32_t relay_coe_check_sta_bit    :1; // 保护配置校验状态
        };
    };
};
extern struct relay_cfg_sta_str relay_cfg_sta;


#define RELAY_COE_VER        1       //保护校准系数版本号
enum Relay_ChnlIdx
{
    RELAY_CHNL_Ua,    RELAY_CHNL_Ub,    RELAY_CHNL_Uc,
    RELAY_CHNL_Ia,    RELAY_CHNL_Ib,    RELAY_CHNL_Ic,
    RELAY_CHNL_In,
    RELAY_CHNL_MAX,
};

struct relay_coe_str
{
    rcd_head hdr;
    float relay_cali_coe[RELAY_CHNL_MAX];  //保护模式-保护-各个通道COE系数
};
extern struct relay_coe_str  relay_coe;


struct FaultStatusBits  // 故障状态
{
    union
    {
        uint32_t all_fault_bits;
        struct
        {
            uint32_t open_phase             :1; //缺相检测状态
            uint32_t lost_phase             :1; //全失压检测状态
            uint32_t u_order                :1; //电压相序检测状态
            uint32_t break_phase            :1; //断零检测状态
            uint32_t i_r                    :1; //接地检测
            uint32_t over_voltage           :1; //电压越上限
            uint32_t under_voltage          :1; //电压越下限
            uint32_t high_freq              :1; //频率越上限
            uint32_t low_freq               :1; //频率越下限
            uint32_t over_load              :1; //过载保护
            uint32_t short_circuit          :1; //短路
            uint32_t fast_current           :1; //速断电流保护
            uint32_t limit_fast_current     :1; //限时速断电流保护
            uint32_t over_current           :1; //过流保护
            uint32_t i_3i0                  :1; //零序过流
            uint32_t reserve                :3; //预留

            uint32_t i_order                :1; //电流相序检测状态
            uint32_t u_balance              :1; //电压不平衡
            uint32_t i_balance              :1; //电流不平衡
            uint32_t temper1_stats          :1; //通道1温度保护状态
            uint32_t temper2_stats          :1; //通道2温度保护状态
            uint32_t temper3_stats          :1; //通道3温度保护状态
            uint32_t temper4_stats          :1; //通道4温度保护状态

            uint32_t LINE_VOLTAGE_SYMMETRY  :1; //线电压对称判断
        };
    };

};

extern struct FaultStatusBits g_relay_status_bits;



#pragma pack()

uint8_t get_relay_byte_by_idx(uint32_t modbus_idx);     /* 通过基址确定该基址要写入几个字节 */


void relay_cfg_init(void);
int32_t write_relay_val(uint32_t modbus_idx, int32_t val);
void relay_cfg_save();
void relay_cfg_reinit(void);

int32_t read_relay_val(uint32_t modbus_idx, int32_t *val);

void relay_coe_init(void);
void relay_coe_reinit(void);

void relay_coe_save(void);

#endif /* APPLICATIONS_RELAY_RELAY_CFG_H_ */
