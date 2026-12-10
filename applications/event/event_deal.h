/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-11     mutou       the first version
 */
#ifndef APPLICATIONS_EVENT_EVENT_DEAL_H_
#define APPLICATIONS_EVENT_EVENT_DEAL_H_

// #include "drv_common.h"
#include <rtdevice.h>
#include "event_cfg.h"
#include <time.h>

#define EVENTS_VER              1
#define MAX_EVENT               256

enum
{
    EVT_RESET,    // 事件动作
    EVT_SET,      // 事件复归
};


#pragma pack(1) //一字节对齐

struct act_val_str
{
    uint8_t  phase;     //故障相别
    uint16_t act_v_ua;
    uint16_t act_v_ub;
    uint16_t act_v_uc;
    uint32_t act_v_ia;
    uint32_t act_v_ib;
    uint32_t act_v_ic;
    uint32_t act_v_3i0;
};

struct Event_Str // 28字节
{
    uint16_t event_id;      //事件类型
    uint16_t event_type;    //事件序号
    uint32_t times;         //事件触发时间
    uint16_t ms;            //事件触发时间-ms
    uint16_t val;           //动作值
    struct act_val_str act_val; //动作测量值
};

typedef struct
{
    time_t   now;
    uint16_t ms;
    uint16_t evtType;
    uint16_t val;
    struct act_val_str act_vals;
}RngEventTypeDef;

// 新规范里Modbus上送的数据格式
typedef struct
{
    uint8_t  event_id;          // 事件代码
    uint8_t  event_type;        // 事件分类
    uint8_t  event_month;       // 事件年月
    uint8_t  event_year;
    uint8_t  event_hour;        // 事件日时
    uint8_t  event_day;
    uint8_t  event_second;      // 事件分秒
    uint8_t  event_minute;
    uint16_t event_ms;          // 事件毫秒

    uint8_t  event_val;         // 事件动作值
    uint8_t  event_alarm_level; // 事件告警等级

    int32_t  event_act_val1;    // 事件动作测量值1
    int32_t  event_act_val2;    // 事件动作测量值2
    int32_t  event_act_val3;    // 事件动作测量值3

    uint16_t reserve1;
    uint16_t reserve2;
    uint16_t reserve3;
    uint16_t reserve4;

}UpEventTypeDef;

#pragma pack() //一字节对齐

void Clear_All_Events(void);
void Clear_Events_Type(uint16_t  event_class);

void Event_Init(void);

void Event_Deal_Loop(void *parameter);

int get_next_event_idx(int evt_class, int cur_idx);

int get_prev_event_idx(int evt_class, int cur_idx);

uint16_t get_event_num(int evt_class);
int16_t get_relatively_event_idx(int evt_class, int cur_idx);
struct Event_Str* get_event(int evt_class, int event_page_idx);

//int32_t Send_Event_To_Cache(struct Event_Str *p_Event_Date);
int32_t Send_Event_To_Cache(uint16_t event_id, uint16_t val, struct act_val_str *p_act_val);
void Clear_Events(uint8_t  event_class);

#endif /* APPLICATIONS_EVENT_EVENT_DEAL_H_ */
