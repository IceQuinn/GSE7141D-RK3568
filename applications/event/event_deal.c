/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-11     mutou       the first version
 */
#include "event_deal.h"

// #include "user_rtc.h"
#include "user_ex_flash_mgmt.h"
#include "drv_ex_flash.h"
#include "AB_check.h"
#include <time.h>
#include "sys.h"
#include <string.h>
#include <stdlib.h>
#include "shm_interface.h"
// #include <rtthread.h>
// #include <stdio.h>

// #define DBG_TAG "event_deal"
// #define DBG_LVL DBG_LOG
// #include <rtdbg.h>

#define DBG_SECTION_NAME "event_deal"
#define DBG_LEVEL DBG_LOG
#include <rtdbg.h>

#pragma pack(1) //一字节对齐
// 事件摘要
struct EventDetail
{
    rcd_head hdr;
    uint16_t eventCnt;  // flash中一共有多少条记录
    uint16_t eventSize; // 单条记录的大小
    uint16_t headIdx;   // flash记录中，第一条记录的启动偏移
    uint16_t tailIdx;   // flash记录中，最后一条记录的启动偏移
    uint32_t crc32;     // 记录区的CRC32值
};


// 事件结构体
struct Events_Str
{
    struct EventDetail EvtDetail;
    struct Event_Str Event[MAX_EVENT];
};

struct Event_Manger_Str
{
    uint32_t Event_Flash_Addr_A;     // 事件A地址
    uint32_t Event_Flash_Addr_B;     // 事件B地址
    struct Events_Str Events;        // 事件结构

    char     *Event_Name;         // 事件描述
};

#pragma pack()


struct Event_Manger_Str Event_Manger[EVT_CLASS_MAX] =
{
    {.Event_Flash_Addr_A = FLASH_RELAY_EVENTS_A_ADDR,     .Event_Flash_Addr_B = FLASH_RELAY_EVENTS_B_ADDR,     .Event_Name = "Flash Event Relay      "},
    // {.Event_Flash_Addr_A = FLASH_KIKO_EVENT_A_ADDR,       .Event_Flash_Addr_B = FLASH_KIKO_EVENT_B_ADDR,       .Event_Name = "Flash Event KIKO       "},
    // {.Event_Flash_Addr_A = FLASH_SELF_CHECK_EVENT_A_ADDR, .Event_Flash_Addr_B = FLASH_SELF_CHECK_EVENT_B_ADDR, .Event_Name = "Flash Event Self Check "},
    // {.Event_Flash_Addr_A = FLASH_OPERATE_EVENT_A_ADDR,    .Event_Flash_Addr_B = FLASH_OPERATE_EVENT_A_ADDR,    .Event_Name = "Flash Event Operate    "},
};


#define EVENTS_CACHE_NUM_MAX        20
struct Event_Str Event_Cache_Date[EVENTS_CACHE_NUM_MAX];// 事件


/* 消息队列控制块 */
static struct rt_messagequeue Event_mq;

int32_t Event_Cache_Init(void)
{
    int32_t result;

    /* 初始化消息队列 */
    result = rt_mq_init(&Event_mq,
                        "Event_mq",
                        Event_Cache_Date,               /* 内存池指向 msg_pool */
                        sizeof(Event_Cache_Date[0]),    /* 每个消息的大小是 1 字节 */
                        sizeof(Event_Cache_Date),       /* 内存池的大小是 msg_pool 的大小 */
                        RT_IPC_FLAG_PRIO);              /* 如果有多个线程等待，优先级大小的方法分配消息 */

    if (result != RT_EOK)
    {
        rt_kprintf("init Event message queue failed.\n");
        return -RT_ERROR;
    }
    return RT_EOK;
}

int32_t Send_Event_To_Cache(uint16_t event_id, uint16_t val, struct act_val_str *p_act_val)
{
    struct Event_Str Event_Date = {
            .event_id = event_id,
            .times = time(NULL),
            .ms = rt_tick_get() % 1000,
            // .ms = get_rtc_ms(),
            .val = val,
            .act_val = (NULL==p_act_val) ? (struct act_val_str){0} : (*p_act_val),
    };

    if(RT_EOK != rt_mq_send(&Event_mq, &Event_Date, sizeof(Event_Date)))
    {
        rt_kprintf("Event Send Error\n");
        return -RT_ERROR;
    }
    return RT_EOK;
}

/*==========================================================================*/
/*                    事件上送共享内存                                        */
/*  直接取共享内存事件区地址，按裸数据布局逐字节写入，            */
/*  不经过共享内存里的任何结构体                                          */
/*==========================================================================*/

static uint8_t  s_evt_rec_buf[EVT_SHM_REC_LEN];                 // 单条事件记录打包缓冲

/* 所有分类事件条数之和 */
uint16_t Event_Shm_GetTotal(void)
{
    uint32_t total = 0;

    for (uint16_t i = 0; i < EVT_CLASS_MAX; ++i)
    {
        total += Event_Manger[i].Events.EvtDetail.eventCnt;
    }
    if (total > EVT_SHM_MAX_NUM)
    {
        total = EVT_SHM_MAX_NUM;
    }
    return (uint16_t)total;
}

/* 按固定偏移把单条事件写成裸数据，字段按小端存放 */
static void evt_shm_pack(const struct Event_Str *p_evt, uint8_t *p_out)
{
    rt_memset(p_out, 0, EVT_SHM_REC_LEN);

    p_out[0]  = (uint8_t)(p_evt->event_id & 0xFF);
    p_out[1]  = (uint8_t)(p_evt->event_id >> 8);
    p_out[2]  = (uint8_t)(p_evt->event_type & 0xFF);
    p_out[3]  = (uint8_t)(p_evt->event_type >> 8);
    p_out[4]  = (uint8_t)(p_evt->val & 0xFF);
    p_out[5]  = (uint8_t)(p_evt->val >> 8);
    p_out[6]  = (uint8_t)(p_evt->act_val.phase & 0xFF);
    p_out[7]  = (uint8_t)(p_evt->act_val.phase >> 8);

    p_out[8]  = (uint8_t)(p_evt->times & 0xFF);
    p_out[9]  = (uint8_t)((p_evt->times >> 8) & 0xFF);
    p_out[10] = (uint8_t)((p_evt->times >> 16) & 0xFF);
    p_out[11] = (uint8_t)((p_evt->times >> 24) & 0xFF);

    p_out[12] = (uint8_t)(p_evt->ms & 0xFF);
    p_out[13] = (uint8_t)(p_evt->ms >> 8);

    p_out[14] = (uint8_t)(p_evt->act_val.act_v_ua & 0xFF);
    p_out[15] = (uint8_t)(p_evt->act_val.act_v_ua >> 8);
    p_out[16] = (uint8_t)(p_evt->act_val.act_v_ub & 0xFF);
    p_out[17] = (uint8_t)(p_evt->act_val.act_v_ub >> 8);
    p_out[18] = (uint8_t)(p_evt->act_val.act_v_uc & 0xFF);
    p_out[19] = (uint8_t)(p_evt->act_val.act_v_uc >> 8);

    p_out[20] = (uint8_t)(p_evt->act_val.act_v_ia & 0xFF);
    p_out[21] = (uint8_t)((p_evt->act_val.act_v_ia >> 8) & 0xFF);
    p_out[22] = (uint8_t)((p_evt->act_val.act_v_ia >> 16) & 0xFF);
    p_out[23] = (uint8_t)((p_evt->act_val.act_v_ia >> 24) & 0xFF);

    p_out[24] = (uint8_t)(p_evt->act_val.act_v_ib & 0xFF);
    p_out[25] = (uint8_t)((p_evt->act_val.act_v_ib >> 8) & 0xFF);
    p_out[26] = (uint8_t)((p_evt->act_val.act_v_ib >> 16) & 0xFF);
    p_out[27] = (uint8_t)((p_evt->act_val.act_v_ib >> 24) & 0xFF);

    p_out[28] = (uint8_t)(p_evt->act_val.act_v_ic & 0xFF);
    p_out[29] = (uint8_t)((p_evt->act_val.act_v_ic >> 8) & 0xFF);
    p_out[30] = (uint8_t)((p_evt->act_val.act_v_ic >> 16) & 0xFF);
    p_out[31] = (uint8_t)((p_evt->act_val.act_v_ic >> 24) & 0xFF);

    p_out[32] = (uint8_t)(p_evt->act_val.act_v_3i0 & 0xFF);
    p_out[33] = (uint8_t)((p_evt->act_val.act_v_3i0 >> 8) & 0xFF);
    p_out[34] = (uint8_t)((p_evt->act_val.act_v_3i0 >> 16) & 0xFF);
    p_out[35] = (uint8_t)((p_evt->act_val.act_v_3i0 >> 24) & 0xFF);
    // +36~+63 保留，已在开头清零
}

/*
 * 事件全量刷新到共享内存事件区
 *   事件区 +0  ：事件总数
 *   事件区 +2  ：最新一条事件，之后从新到旧，最多 EVT_SHM_MAX_NUM 条
 * 先写记录、最后写总数；只能由事件线程调用
 */
int32_t Event_Shm_Refresh(void)
{
    uint16_t total;                     // 事件总数
    uint16_t fill_num;                  // 本次写入的事件条数
    uint16_t filled = 0;                // 已写入事件条数
    int cur_idx[EVT_CLASS_MAX];         // 各分类当前事件下标
    uint8_t *pArea = getEvtAreaBase();  // 共享内存事件区起始地址

    if (pArea == RT_NULL || getEvtAreaSize() < EVT_SHM_NEED_SIZE)
    {
        return -RT_ERROR;
    }

    total = Event_Shm_GetTotal();
    fill_num = total;
    if (fill_num > EVT_SHM_MAX_NUM)
    {
        fill_num = EVT_SHM_MAX_NUM;
    }

    // 各分类从最新一条开始，往前遍历，跨分类按时间合并
    for (uint16_t i = 0; i < EVT_CLASS_MAX; ++i)
    {
        cur_idx[i] = get_prev_event_idx(i, -1);     // -1 表示取最新一条
    }

    while (filled < fill_num)
    {
        uint16_t pick = EVT_CLASS_MAX;  // 选中分类，EVT_CLASS_MAX 表示无
        uint32_t pick_ms = 0;           // 选中事件时间，单位 ms

        for (uint16_t c = 0; c < EVT_CLASS_MAX; ++c)
        {
            if (get_event_num(c) == 0)
            {
                continue;   // 该分类无事件
            }

            struct Event_Str *pEvent = get_event(c, cur_idx[c]);
            uint32_t evt_ms = pEvent->times * 1000 + pEvent->ms;

            if (EVT_CLASS_MAX == pick || evt_ms > pick_ms)
            {
                pick = c;
                pick_ms = evt_ms;
            }
        }

        if (EVT_CLASS_MAX == pick)
        {
            break;          // 已无事件可取
        }

        evt_shm_pack(get_event(pick, cur_idx[pick]), s_evt_rec_buf);
        rt_memcpy(pArea + EVT_SHM_TOTAL_LEN + filled * EVT_SHM_REC_LEN,
                s_evt_rec_buf, EVT_SHM_REC_LEN);

        cur_idx[pick] = get_prev_event_idx(pick, cur_idx[pick]);   // 取下一条更旧的事件
        filled++;
    }

    // 记录写完后再更新事件总数
    pArea[0] = (uint8_t)(total & 0xFF);
    pArea[1] = (uint8_t)(total >> 8);

    return RT_EOK;
}

/* 打印共享内存事件区内容 */
void Event_Shm_Show_Cmd(int argc, char **argv)
{
    uint16_t total;
    uint16_t num;
    uint8_t *pRec;
    uint8_t *pArea = getEvtAreaBase();
    const struct event_desc_map *pDesc;

    if (pArea == RT_NULL || getEvtAreaSize() < EVT_SHM_NEED_SIZE)
    {
        rt_kprintf("Event shm not ready\n");
        return;
    }

    total = pArea[0] | (pArea[1] << 8);
    num = (2 == argc) ? atoi(argv[1]) : total;
    if (num > EVT_SHM_MAX_NUM)
    {
        num = EVT_SHM_MAX_NUM;
    }

    rt_kprintf("Event total: %d\n", total);
    for (uint16_t i = 0; i < num; ++i)
    {
        pRec = pArea + EVT_SHM_TOTAL_LEN + i * EVT_SHM_REC_LEN;
        pDesc = get_event_desc(pRec[0] | (pRec[1] << 8));

        rt_kprintf("[%03d] t=%d.%03d id=%d(%s) class=%d act=%d phase=%d ua=%d ub=%d uc=%d ia=%d ib=%d ic=%d 3i0=%d\n",
                i + 1,
                *(uint32_t *)(pRec + 8), pRec[12] | (pRec[13] << 8),
                pRec[0] | (pRec[1] << 8), (pDesc == RT_NULL) ? "?" : pDesc->evt_desc,
                pRec[2] | (pRec[3] << 8),
                pRec[4] | (pRec[5] << 8),
                pRec[6] | (pRec[7] << 8),
                pRec[14] | (pRec[15] << 8),
                pRec[16] | (pRec[17] << 8),
                pRec[18] | (pRec[19] << 8),
                *(uint32_t *)(pRec + 20), *(uint32_t *)(pRec + 24),
                *(uint32_t *)(pRec + 28), *(uint32_t *)(pRec + 32));
    }
}
MSH_CMD_EXPORT(Event_Shm_Show_Cmd, Show_Event_In_Shm);

// 根据事件类型保存事件到Flash
void Save_Events_To_Flash(uint8_t  event_class)
{
    // AB_save(flash_write,
    //         Event_Manger[event_class].Event_Flash_Addr_A,
    //         Event_Manger[event_class].Event_Flash_Addr_B,
    //         &Event_Manger[event_class].Events,
    //         EVENTS_VER,
    //         sizeof(Event_Manger[event_class].Events),
    //         Event_Manger[event_class].Event_Name);
}

// 删除事件
int32_t Clear_Event(uint8_t  event_class)
{
    rt_memset(&Event_Manger[event_class].Events, 0, sizeof(Event_Manger[event_class].Events));
    LOG_I("%s has been Clear", Event_Manger[event_class].Event_Name);
    Save_Events_To_Flash(event_class);
    return RT_EOK;
}

void Clear_Events(uint8_t  event_class)
{
    if(EVT_CLASS_MAX == event_class){
        for (uint16_t i = 0; i < EVT_CLASS_MAX; ++i)
        {
            Clear_Event(i);
        }
    }
    else if(event_class < EVT_CLASS_MAX){
        Clear_Event(event_class);
    }
}


void Event_Cmd_Clear(int argc, void** argv)
{
    if(1 == argc){
        Clear_Events(EVT_CLASS_MAX);
    }
    else {
        uint32_t event_type = atoi(argv[1]);
        Clear_Events(event_type);
    }
}
MSH_CMD_EXPORT(Event_Cmd_Clear, Event_Cmd_Clear);

// 事件初始化
void Event_Init(void)
{
    int32_t check_sta = 0;
    Event_Cache_Init();

    for (uint16_t i = 0; i < EVT_CLASS_MAX; ++i)
    {
        // check_sta = AB_check(flash_read,
        //                     flash_write,
        //                     Event_Manger[i].Event_Flash_Addr_A,
        //                     Event_Manger[i].Event_Flash_Addr_B,
        //                     &Event_Manger[i].Events,
        //                     sizeof(Event_Manger[i].Events),
        //                     Event_Manger[i].Event_Name);

        // if(1 == check_sta)
        {
            Clear_Event(i);
        }
    }
    Send_Event_To_Cache(ETP_POWER_UP, EVT_SET, RT_NULL);
}


void show_evt_act_val(struct act_val_str *act_vals)
{
    LOG_I("phase:%d", act_vals->phase);
    LOG_I("ua   :%-4d, ub   :%-4d, uc   :%-4d", act_vals->act_v_ua, act_vals->act_v_ub, act_vals->act_v_uc);
    LOG_I("ia   :%-4d, ib   :%-4d, ic   :%-4d, 3i0  :%-4d", act_vals->act_v_ia, act_vals->act_v_ib, act_vals->act_v_ic, act_vals->act_v_3i0);
}

// 打印单事件
int32_t Show_Event(struct Event_Str *p_Event_Date, uint16_t idx, uint8_t simple_en)
{
    struct tm t = {0};

    time_t tt = (time_t)p_Event_Date->times;
    localtime_r(&tt, &t);
    for(uint16_t i=0; i<Event_Table_Size; ++i)
    {
        if(p_Event_Date->event_id == event_desc[i].evt_id)
        {
            p_Event_Date->event_type = event_desc[i].evt_class;
            LOG_I("[%03d] [%010d]:%d-%02d-%02d %02d:%02d:%02d.%03d : <%s> %s", idx, p_Event_Date->times,
                    t.tm_year + 1900, t.tm_mon+1, t.tm_mday,
                    t.tm_hour, t.tm_min, t.tm_sec,
                    p_Event_Date->ms, event_desc[i].evt_desc, p_Event_Date->val?"动作":"复归");

            if(1 == simple_en){
                show_evt_act_val(&p_Event_Date->act_val);
            }
            return RT_EOK;
        }
    }
    LOG_I("Find Event Failed event_class = %d, event_type = %d", p_Event_Date->event_id, p_Event_Date->event_type);
    return -RT_ERROR;
}



// 保存事件到结构体中
void Save_Event(struct Event_Str *p_Event_Date)
{
    uint8_t  event_class = p_Event_Date->event_type;
    struct Events_Str *p_Events = &Event_Manger[event_class].Events;

    rt_memcpy(&p_Events->Event[p_Events->EvtDetail.tailIdx], p_Event_Date, sizeof(struct Event_Str));


    if(MAX_EVENT == p_Events->EvtDetail.eventCnt)
    {
        p_Events->EvtDetail.tailIdx = (p_Events->EvtDetail.tailIdx + 1) % MAX_EVENT;
        p_Events->EvtDetail.headIdx = (p_Events->EvtDetail.headIdx + 1) % MAX_EVENT;
    }
    else {
        p_Events->EvtDetail.tailIdx = (p_Events->EvtDetail.tailIdx + 1) % MAX_EVENT;
        p_Events->EvtDetail.eventCnt++;
    }
}

// 事件处理线程
void Event_Deal_Loop(void *parameter)
{
    struct Event_Str Event_Date;
    uint8_t Event_Save_Class_Bits_Flg = 0;
    rt_thread_mdelay(4000);
    while(1)
    {
        Event_Save_Class_Bits_Flg = 0;
        if (rt_mq_recv(&Event_mq, &Event_Date, sizeof(Event_Date), RT_WAITING_FOREVER) == RT_EOK)
        {
            Show_Event(&Event_Date, 0, 1);
            if(is_power_down() && !is_power_down_legal_work()){
                LOG_W("Power Down! Do not save new event");
                continue;
            }

            Save_Event(&Event_Date);
            // 记录需要保存的事件类型
            Event_Save_Class_Bits_Flg = Event_Save_Class_Bits_Flg | (1 << Event_Date.event_type);

            // 尝试取出队列里剩余消息（非阻塞）
            while (rt_mq_recv(&Event_mq, &Event_Date, sizeof(Event_Date), 0) == RT_EOK)
            {
                Show_Event(&Event_Date, 0, 1);
                Save_Event(&Event_Date);
                // 记录需要保存的事件类型
                Event_Save_Class_Bits_Flg = Event_Save_Class_Bits_Flg | (1 << Event_Date.event_type);
            }

            // 队列空了再统一写 Flash
            for (uint16_t i = 0; i < EVT_CLASS_MAX; ++i) {
                if(Event_Save_Class_Bits_Flg & (1 << i)){
                    Save_Events_To_Flash(i);
                }
            }

            // 保存完成后，把全部事件以全量快照上送到共享内存事件区
            if (RT_EOK != Event_Shm_Refresh())
            {
                LOG_W("Event push to shm failed");
            }
        }
    }
}


int get_next_event_idx(int evt_class, int cur_idx)
{
    struct Events_Str *p_Events = &Event_Manger[evt_class].Events;
    if(cur_idx == -1)
        cur_idx = p_Events->EvtDetail.tailIdx;
    int i = (cur_idx)%MAX_EVENT;

    if(p_Events->EvtDetail.tailIdx == (i + 1)%MAX_EVENT){
        i = p_Events->EvtDetail.headIdx;
        return i;
    }

    return (i + 1)%MAX_EVENT;
}

/* 根据当前事件下标获取旧一个事件 */
int get_prev_event_idx(int evt_class, int cur_idx)
{
    struct Events_Str *p_Events = &Event_Manger[evt_class].Events;

    if(cur_idx == -1)
        cur_idx = p_Events->EvtDetail.tailIdx;
    int i = (cur_idx)%MAX_EVENT;

    if(p_Events->EvtDetail.headIdx == cur_idx){
        i = p_Events->EvtDetail.tailIdx;
    }


    return (MAX_EVENT-1+i)%MAX_EVENT;
}

/* 获取事件个数 */
uint16_t get_event_num(int evt_class)
{
    struct Events_Str *p_Events = &Event_Manger[evt_class].Events;
    return p_Events->EvtDetail.eventCnt;
}

//-------------------------------------------------------------UI显示相关接口
/* 事件相对标号,UI用 */
int16_t get_relatively_event_idx(int evt_class, int cur_idx)
{
    int16_t display_idx = 0;
    if(get_prev_event_idx(evt_class, -1) >= cur_idx)
    {
        display_idx = get_prev_event_idx(evt_class, -1) - cur_idx + 1;
    }
    else
    {
        display_idx = MAX_EVENT - (cur_idx - get_prev_event_idx(evt_class, -1))+1;
    }

    return display_idx;
}

struct Event_Str* get_event(int evt_class, int event_page_idx)
{
    if(event_page_idx>= MAX_EVENT)
        event_page_idx = 0;
    struct Events_Str *p_Events = &Event_Manger[evt_class].Events;
    return &p_Events->Event[event_page_idx];


}

struct Event_Str *Get_Prev_Event(int evt_class, int cur_idx)
{
    uint16_t LastIdx = ((cur_idx + MAX_EVENT) - 1) % MAX_EVENT;
    return &Event_Manger[evt_class].Events.Event[LastIdx];
}


// 打印一类事件
int32_t Show_Class_Events(uint8_t  event_class)
{
    struct Event_Str *p_Event = RT_NULL;
    struct Events_Str *p_Events = &Event_Manger[event_class].Events;
    uint16_t LastIdx = p_Events->EvtDetail.tailIdx; // 最新事件记录下标
    uint16_t eventCnt = p_Events->EvtDetail.eventCnt;

    LOG_I("%s[%03d]:", Event_Manger[event_class].Event_Name, eventCnt);
    for(uint16_t i=0; i<eventCnt; ++i){
        p_Event = Get_Prev_Event(event_class, LastIdx);

        Show_Event(p_Event, i+1, 0);
        LastIdx = ((LastIdx + MAX_EVENT) - 1) % MAX_EVENT;
    }
    return RT_EOK;
}

void Show_All_Events(int argc, char **argv)
{
    if(1 == argc)
    {
        for (uint16_t i = 0; i < EVT_CLASS_MAX; ++i){
            Show_Class_Events(i);
        }
    }
    else if(2 == argc){
        uint16_t event_class = atoi(argv[1]);
        Show_Class_Events(event_class);
    }
}
MSH_CMD_EXPORT(Show_All_Events, Show_All_Events);
