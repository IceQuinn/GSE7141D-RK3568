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
#include <stddef.h>

#define EVENTS_VER              1
#define MAX_EVENT               256

/* 事件上送共享内存 */
#define EVT_SHM_MAX_NUM         100     // 上送共享内存的最多事件条数

enum
{
    EVT_RESET,    // 事件复归
    EVT_SET,      // 事件动作
};


#pragma pack(1) //一字节对齐

struct act_val_str
{
    uint8_t  phase;     //故障相别， bit0: A相， bit1: B相， bit2: C相，
    uint16_t act_v_ua;  // A相动作值，单位:0.1V，   实际值=act_v_ua*0.1
    uint16_t act_v_ub;  // B相动作值，单位:0.1V，   实际值=act_v_ub*0.1
    uint16_t act_v_uc;  // C相动作值，单位:0.1V，   实际值=act_v_uc*0.1
    uint32_t act_v_ia;  // A相动作值，单位:0.001A， 实际值=act_v_ia*0.001A
    uint32_t act_v_ib;  // B相动作值，单位:0.001A， 实际值=act_v_ib*0.001A
    uint32_t act_v_ic;  // C相动作值，单位:0.001A， 实际值=act_v_ic*0.001A
    uint32_t act_v_3i0; // 3I0动作值，单位:0.001A，实际值=act_v_3i0*0.001A
};

struct Event_Str // 37字节（pack(1)）
{
    uint16_t event_idx;     //事件索引累加递增
    uint16_t event_id;      //事件序号
    uint16_t event_type;    //事件分类  1:裸核事件(目前仅一类事件)
    uint32_t times;         //事件触发时间
    uint16_t ms;            //事件触发时间-ms
    uint16_t val;           //动作值，0: 事件复归，1: 事件动作
    struct act_val_str act_val; //动作测量值
};

/*
 * 事件区裸数据布局：直接上送 struct Event_Str 本身（1 字节对齐，37 字节/条）
 *   +0   : 事件总数        uint16   （最后写入，Linux 侧以此判断记录是否就绪）
 *   +2   : 第一条事件，最新的一条，内容为 struct Event_Str 的原样字节
 *   之后 : 第二条、第三条……从新到旧，最多 EVT_SHM_MAX_NUM 条
 * 单条事件记录长度为 sizeof(struct Event_Str)，字段偏移与 5.10 节一致：
 *   +0  event_idx   uint16
 *   +2  event_id    uint16
 *   +4  event_type  uint16
 *   +6  times       uint32
 *   +10 ms          uint16
 *   +12 val         uint16
 *   +14 act_val     struct act_val_str（phase +14，act_v_ua +15，act_v_ub +17，
 *                   act_v_uc +19，act_v_ia +21，act_v_ib +25，act_v_ic +29，
 *                   act_v_3i0 +33）
 */
#define EVT_SHM_REC_LEN         37      // = sizeof(struct Event_Str)
#define EVT_SHM_TOTAL_LEN       2
#define EVT_SHM_NEED_SIZE       (EVT_SHM_TOTAL_LEN + EVT_SHM_REC_LEN * EVT_SHM_MAX_NUM)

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

/* 上送布局即 struct Event_Str 原样字节，字段偏移固定不可改动；
 * 事件区记录按 1 字节对齐存在非对齐字段，两侧均不得按默认对齐结构体直接解引用。 */
_Static_assert(sizeof(struct Event_Str) == EVT_SHM_REC_LEN, "Event_Str size mismatch");
_Static_assert(sizeof(struct act_val_str) == 23, "act_val_str size mismatch");
_Static_assert(offsetof(struct Event_Str, event_id) == 2, "Event_Str event_id offset mismatch");
_Static_assert(offsetof(struct Event_Str, times) == 6, "Event_Str times offset mismatch");
_Static_assert(offsetof(struct Event_Str, act_val) == 14, "Event_Str act_val offset mismatch");
_Static_assert(offsetof(struct act_val_str, act_v_ia) == 7, "act_val_str ia offset mismatch");
_Static_assert(offsetof(struct act_val_str, act_v_3i0) == 19, "act_val_str 3i0 offset mismatch");

void Clear_All_Events(void);
void Clear_Events_Type(uint16_t  event_class);

void Event_Init(void);

void Event_Deal_Loop(void *parameter);

int get_next_event_idx(int evt_class, int cur_idx);

int get_prev_event_idx(int evt_class, int cur_idx);

uint16_t get_event_num(int evt_class);
int16_t get_relatively_event_idx(int evt_class, int cur_idx);
struct Event_Str* get_event(int evt_class, int event_page_idx);

/* 事件上送共享内存 */
int32_t Event_Shm_Refresh(void);
uint16_t Event_Shm_GetTotal(void);

//int32_t Send_Event_To_Cache(struct Event_Str *p_Event_Date);
int32_t Send_Event_To_Cache(uint16_t event_id, uint16_t val, struct act_val_str *p_act_val);
void Clear_Events(uint8_t  event_class);

#endif /* APPLICATIONS_EVENT_EVENT_DEAL_H_ */
