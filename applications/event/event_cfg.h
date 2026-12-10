/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-11     mutou       the first version
 */
#ifndef APPLICATIONS_EVENT_EVENT_CFG_H_
#define APPLICATIONS_EVENT_EVENT_CFG_H_

// #include "drv_common.h"
#include <rtdevice.h>
#include <stdint.h>

/* 事件表 */
struct event_desc_map
{
    uint16_t evt_id;          //事件id
    uint16_t evt_class;         //事件分类
    uint16_t save_act_val_flg;  //要不要保存动作值
    uint16_t act_val_num;       //保存几个动作值
    uint8_t  symbol_type[4];    //显示屏显示的符号
    const char* evt_desc;
};

extern struct event_desc_map event_desc[];
extern uint32_t Event_Table_Size;

/* 事件分类 */
enum
{
    EVT_CLASS_RELAY,    // 保护事项
    EVT_CLASS_KI_KO,       // 开关量变位
    EVT_CLASS_SELF_CHECK,       // 自检事项
    EVT_CLASS_OPERATE,    // 操作事项

    EVT_CLASS_MAX,
};



enum EVENT_TYPE_2
{
    // 遥信事件，事件类型1
    ETP_KO1     = 1,  // 开出1
    ETP_KO2     = 2,  // 开出2

    ETP_KI1     = 11,  // 开入1
    ETP_KI2     = 12,  // 开入2
    ETP_KI3     = 13,  // 开入3
    ETP_KI4     = 14,  // 开入4

    // 自检事件
    ETP_VALUE_CHECK_ERROR   = 66,              //定值校验出错
    ETP_PARA_CHECK_ERROR    = 69,               //参数校验出错
    ETP_CAL_PARA_CHECK_ERROR = 70,           //校准参数校验出错
    ETP_RELAY_COE_CHECK_ERROR,              //保护校准系数校验出错

    ETP_ENERGY_CHECK_ERROR,             //电能量校验出错
    ETP_HOUR_ENGR_CHECK_ERROR,          //整点冻结电能量校验出错
    ETP_DAILY_ENGR_CHECK_ERROR,         //日冻结电能量校验出错

    ETP_CAL_PARA_TEST_ERROR,           //校准参数检验出错
    ETP_ENERGY_OVERFLOW,                //电能量溢出翻转
    ETP_EVENT_CHECK_ERROR,              //事件校验出错
    ETP_WAVERCD_DETAIL_ERROR,           //录波摘要出错
    ETP_WAVERCD_CHECK_ERROR,            //录波校验出错
    ETP_DEVID_CHECK_ERROR,              // 设备ID校验错
    ETP_TEMP_KB_CHECK_ERROR,            // 温度系数校验错
    ETP_SHM_MODEL_NO,                   // 共享内存无此模型
    ETP_SHM_MODEL_ERROR,                // 共享内存模型错误
    
    // 操作事件 事件类型3
    ETP_POWER_DOWN      = 30,       //掉电
    ETP_POWER_UP        = 31,       //上电
    ETP_CAL_PARA_REINIT,            //校准参数初始化
    ETP_RES_DEFAULT_PARA,           // 参数初始化
    ETP_REBOOT,                     //重启
    ETP_SCAP_ERR,                   //超级电容故障

    // 保护事件 事件类型0


    ETP_FREQ_OVER_UP = 100,             //频率越限:上限
    ETP_FREQ_OVER_DOWN,                 //频率越限:下限
    ETP_U_OUT_PHASE,                    //电压缺相
    ETP_U_ORDER,                        //电压相序检测
    ETP_I_ORDER,                        //电流相序检测
    ETP_OVER_VOLTAGE,                   //过压
    ETP_UNDER_VOLTAGE,                  //欠压
    ETP_LOSTPHASE,                      //失压

    ETP_SHORT_CIRCUIT,                  //短路
    ETP_OVER_CURRENT,                   //过流
    ETP_OVERLOAD,                       //过载
    ETP_NEUTRAL_LINE_FAULT,             //断零
    ETP_QUICKBREAK_CURRENT,             //速断电流
    ETP_LIMITED_T_QUICKBREAK_CURRENT,   //限时速断电流
    ETP_ZERO_SEQUENCE_CURRENT,          //零序过流
    ETP_RESIDUAL_CURRENT,               //接地
    ETP_U_BALANCE,                      //电压不平衡
    ETP_I_BALANCE,                      //电流不平衡

    ETP_TEMPERATURE1,                   // 通道1温度保护
    ETP_TEMPERATURE2,                   // 通道2温度保护
    ETP_TEMPERATURE3,                   // 通道3温度保护
    ETP_TEMPERATURE4,                   // 通道4温度保护

    ETP_MAX = 44,
};


const struct event_desc_map* get_event_desc(uint16_t evt_type);



#endif /* APPLICATIONS_EVENT_EVENT_CFG_H_ */
