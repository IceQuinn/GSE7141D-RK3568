/*
 * Copyright (c) 2021 Rockchip Electronics Co., Ltd.
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2021-04-12     Steven Liu   the first version
 */
#include <rtthread.h>
#include <rtdevice.h>
#include "hal_base.h"
#include "test.h"
#include "user_led.h"
// #include "user_spi.h"
#include "drv_HT7032L_spi.h"
#include "sys.h"
#include "measurement.h"
#include "meas_data.h"
#include "event_deal.h"
#include "drv_ex_flash.h"
#include "eep_mgmt.h"
#include "user_kiko.h"
#include "ctu_cfg.h"
#include "user_iwdg.h"
#include "relay_cfg.h"
#include "share_memory.h"




/* 线程结构体 */
typedef struct
{
    char        *name;                                  /**< the name of thread */
    void        (*entry)(void *parameter);              /**entry the entry function of thread*/
    void        *parameter;                             /**parameter the parameter of thread enter function*/
    rt_uint32_t stack_size;                             /**stack_size the size of thread stack*/
    rt_uint8_t  priority;                               /**priority the priority of thread*/
    rt_uint32_t tick;                                   /**tick the time slice if there are same priority thread*/
}user_thread_table_typedef;

const user_thread_table_typedef user_thread_table[] = {
        {"measure",     measurement_entry,  RT_NULL,    1024,   17, 15},    /* 计量线程 */
        {"meas_data",   meas_data_deal,     RT_NULL,    1024,   22, 15},    /* 测量数据线程 */

        // {"record",      Record_Wave_Thread, RT_NULL,    1024,   6,  15},    /* 录波线程 */
        {"event",       Event_Deal_Loop,    RT_NULL,    1024,   30, 10},    /* 事件记录线程 */
        // {"btn",         btn_thread_entry,   RT_NULL,    768,    9,  10},    /* 按键线程 */
        // {"ui",          ui_loop,            RT_NULL,    2048,   26, 10},    /* 显示线程 */

        // {"relay",       relay_thread_entry, RT_NULL,    768,    8, 10},    /* 保护+交流量计算线程 */
        // {"md_send",     send_thread_entry,  RT_NULL,    1024,   29, 10},    /* 转存数据线程 */
        {"shm_up",     Share_memory_Trans_Thread,  RT_NULL,    4096,   29, 10},    /* 转存数据线程 */
        {"shm_down",    shm_down_Thread,  RT_NULL,    1024,   23, 10},    /* 转存数据线程 */

        // {"md_s_poll",   modbus_deal_thread, RT_NULL,    1024,   21, 10},    /* ModBus解析线程 */
        // {"temp",        user_temp_thread,      RT_NULL,    4096,   29, 10},       /* 温度检测线程 */
        // {"led_run",         User_Led_Thread_Entry,  NULL,   2048,    25, 10},    /* LED灯运行线程 */
        // {"LED",             User_Led_Thread_Entry,  NULL,   1024,  25,  15},   /* 645解析线程 */
        // {"test",            test_thread_entry,      NULL,   1024,   20, 15},
};

void user_thread_init(void)
{
    rt_thread_t tid1 = RT_NULL;
    for(uint16_t i=0; i<countof(user_thread_table); i++)
    {
        tid1 = rt_thread_create(user_thread_table[i].name,
                user_thread_table[i].entry,
                user_thread_table[i].parameter,
                user_thread_table[i].stack_size,
                user_thread_table[i].priority,
                user_thread_table[i].tick);
        if (tid1 != RT_NULL)
        {
	        rt_kprintf("[%-08s]\ttrhread start!\n", user_thread_table[i].name);
            rt_thread_startup(tid1);
        }
        else
        {
            rt_kprintf("%s thread create fail\n", user_thread_table[i].name);
        }
    }
}


int main(int argc, char **argv)
{
    rt_kprintf("Mian Thread Wait Share Memory Ok\n");

    Share_Mem_Init();

    Event_Init();
    
    shm_init();
    
    rt_kprintf("Share Memory is Ok, continue\n");

    show_ctu_msg();

    rt_kprintf("HAL_GetTickFreq = %d\n", HAL_GetTickFreq());

    Sys_Run_Time_Init();

    flash_init();               /*flash_sfud初始化*/

    eeprom_init();              /*eeprom初始化*/

    

    ctu_cfg_check();                    /*配置参数初始化*/

    relay_cfg_init();           /*保护定值初始化*/

    relay_coe_init();           /* 保护校准系数初始化 */

    KI_KO_Init();                    /*开入检测、开出控制初始化*/

    // user_iwdg_init();                    /*看门狗初始化*/

    user_thread_init();

    while (1)
    {
        rt_thread_mdelay(1000);
    }
    

    return RT_EOK;
}
