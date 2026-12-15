/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-11     mutou       the first version
 */
#include "event_cfg.h"
#include "sys.h"


struct event_desc_map event_desc[] =
{
//系统事件
{ETP_REBOOT,                        EVT_CLASS_BAER_CORE,                  1,    0,  "",     "装置重启"},
{ETP_POWER_DOWN,                    EVT_CLASS_BAER_CORE,                  1,    0,  "",     "装置失电"},
{ETP_POWER_UP,                      EVT_CLASS_BAER_CORE,                  1,    0,  "",     "装置上电"},
{ETP_SCAP_ERR,                      EVT_CLASS_BAER_CORE,               1,    0,  "",     "超级电容故障"},

{ETP_VALUE_CHECK_ERROR,             EVT_CLASS_BAER_CORE,               1,    0,  "",     "保护定值校验错"},
{ETP_PARA_CHECK_ERROR,              EVT_CLASS_BAER_CORE,               1,    0,  "",     "系统参数校验错"},
{ETP_ENERGY_CHECK_ERROR,            EVT_CLASS_BAER_CORE,               1,    0,  "",     "电能量校验错"},
{ETP_HOUR_ENGR_CHECK_ERROR,         EVT_CLASS_BAER_CORE,               1,    0,  "",     "整点冻结校验错"},
{ETP_DAILY_ENGR_CHECK_ERROR,        EVT_CLASS_BAER_CORE,               1,    0,  "",     "日冻结校验错"},
{ETP_CAL_PARA_CHECK_ERROR,          EVT_CLASS_BAER_CORE,               1,    0,  "",     "校准系数校验错"},
{ETP_RELAY_COE_CHECK_ERROR,         EVT_CLASS_BAER_CORE,               1,    0,  "",     "保护校准系数校验错"},
{ETP_CAL_PARA_REINIT,               EVT_CLASS_BAER_CORE,                  1,    0,  "",     "校准系数初始化"},
{ETP_CAL_PARA_TEST_ERROR,           EVT_CLASS_BAER_CORE,               1,    0,  "",     "校准系数超限"},
{ETP_ENERGY_OVERFLOW,               EVT_CLASS_BAER_CORE,               1,    0,  "",     "电能量溢出"},
{ETP_EVENT_CHECK_ERROR,             EVT_CLASS_BAER_CORE,               1,    0,  "",     "事件校验错"},
{ETP_WAVERCD_DETAIL_ERROR,          EVT_CLASS_BAER_CORE,               1,    0,  "",     "录波摘要错"},
{ETP_WAVERCD_CHECK_ERROR,           EVT_CLASS_BAER_CORE,               1,    0,  "",     "录波校验错"},
{ETP_RES_DEFAULT_PARA,              EVT_CLASS_BAER_CORE,                  1,    0,  "",     "系统参数初始化"},
{ETP_DEVID_CHECK_ERROR,             EVT_CLASS_BAER_CORE,               1,    0,  "",     "设备ID校验错"},
{ETP_TEMP_KB_CHECK_ERROR,           EVT_CLASS_BAER_CORE,               1,    0,  "",     "温度系数校验错"},
{ETP_SHM_MODEL_NO,                  EVT_CLASS_BAER_CORE,               1,    0,  "",     "shm无此模型"},
{ETP_SHM_MODEL_ERROR,               EVT_CLASS_BAER_CORE,               1,    0,  "",     "shm模型序号错误"},
//开关量变位
{ETP_KI1,                           EVT_CLASS_BAER_CORE,                    1,    0,  "",     "开入1 "},
{ETP_KI2,                           EVT_CLASS_BAER_CORE,                    1,    0,  "",     "开入2 "},
{ETP_KI3,                           EVT_CLASS_BAER_CORE,                    1,    0,  "",     "开入3 "},
{ETP_KI4,                           EVT_CLASS_BAER_CORE,                    1,    0,  "",     "开入4 "},
//开关动作
{ETP_KO1,                           EVT_CLASS_BAER_CORE,                    1,    0,  "",     "开出1 "},
{ETP_KO2,                           EVT_CLASS_BAER_CORE,                    1,    0,  "",     "开出2 "},
//故障事件
{ETP_FREQ_OVER_UP,                  EVT_CLASS_BAER_CORE,                    1,    0,  "",     "频率越上限"},
{ETP_FREQ_OVER_DOWN,                EVT_CLASS_BAER_CORE,                    1,    0,  "",     "频率越下限"},
{ETP_U_OUT_PHASE,                   EVT_CLASS_BAER_CORE,                    1,    0,  "",     "缺相检测"},
{ETP_U_ORDER,                       EVT_CLASS_BAER_CORE,                    1,    0,  "",     "电压相序检测"},
{ETP_I_ORDER,                       EVT_CLASS_BAER_CORE,                    1,    0,  "",     "电流相序检测"},
{ETP_OVER_VOLTAGE,                  EVT_CLASS_BAER_CORE,                    1,    0,  "",     "电压越上限"},
{ETP_UNDER_VOLTAGE,                 EVT_CLASS_BAER_CORE,                    1,    0,  "",     "电压越下限"},
{ETP_NEUTRAL_LINE_FAULT,            EVT_CLASS_BAER_CORE,                    1,    0,  "",     "断零检测"},
{ETP_RESIDUAL_CURRENT,              EVT_CLASS_BAER_CORE,                    1,    0,  "",     "接地检测"},
{ETP_LOSTPHASE,                     EVT_CLASS_BAER_CORE,                    1,    0,  "",     "全失压检测"},
// 没有需求
{ETP_U_BALANCE,                     EVT_CLASS_BAER_CORE,                    1,    1,  "A",    "电压不平衡"},
{ETP_I_BALANCE,                     EVT_CLASS_BAER_CORE,                    1,    1,  "A",    "电流不平衡"},
//保护事件
{ETP_SHORT_CIRCUIT,                 EVT_CLASS_BAER_CORE,                    1,    3,  "A",    "短路保护"},
{ETP_OVER_CURRENT,                  EVT_CLASS_BAER_CORE,                    1,    3,  "A",    "过电流保护"},
{ETP_OVERLOAD,                      EVT_CLASS_BAER_CORE,                    1,    3,  "A",    "过载保护"},
{ETP_QUICKBREAK_CURRENT,            EVT_CLASS_BAER_CORE,                    1,    3,  "A",    "速断电流保护"},
{ETP_LIMITED_T_QUICKBREAK_CURRENT,  EVT_CLASS_BAER_CORE,                    1,    3,  "A",    "限时速断保护"},
{ETP_ZERO_SEQUENCE_CURRENT,         EVT_CLASS_BAER_CORE,                    1,    1,  "A",    "零序过流保护"},
// 新增
{ETP_TEMPERATURE1,                  EVT_CLASS_BAER_CORE,                    1,    0,  "",     "温度1异常"},
{ETP_TEMPERATURE2,                  EVT_CLASS_BAER_CORE,                    1,    0,  "",     "温度2异常"},
{ETP_TEMPERATURE3,                  EVT_CLASS_BAER_CORE,                    1,    0,  "",     "温度3异常"},
{ETP_TEMPERATURE4,                  EVT_CLASS_BAER_CORE,                    1,    0,  "",     "温度4异常"},

};

uint32_t Event_Table_Size = sizeof(event_desc);


const struct event_desc_map* get_event_desc(uint16_t evt_id)
{
    for(int i=0; i<countof(event_desc); i++)
    {
        if(event_desc[i].evt_id == evt_id)
            return &event_desc[i];
    }
    return RT_NULL;
}
