// /*
//  * Copyright (c) 2006-2021, RT-Thread Development Team
//  *
//  * SPDX-License-Identifier: Apache-2.0
//  *
//  * Change Logs:
//  * Date           Author       Notes
//  * 2022-10-31     IP155       the first version
//  */
// #include <stdio.h>
// #include <stdbool.h>

// #include "drv_common.h"

// #define DBG_TAG "energy"
// #define DBG_LVL DBG_LOG
// #include <rtdbg.h>

// #include "meas_energy.h"
// #include "event_deal.h"
// #include "relay_cfg.h"
// #include "user_modbus.h"
// #include "modbus_deal.h"
// #include <ctu_cfg/eep_mgmt.h>
// #include "crc16.h"
// //#include "ATT7022_cfg.h"
// #include "user_ex_flash_mgmt.h"
// #include "drv_ex_flash.h"
// #include "crc32.h"
// #include "measurement.h"
// #include "AB_check.h"
// #include "sys.h"
// #include "meas_data.h"

// #define ENERGY_CT       (relay_cfg.ct_primary_side/relay_cfg.ct_secondary_side)

// PowerEnergy     g_power_energy;
// struct com_eq g_com_eq;         //无功组合，不需要存储

// //-------------------------------------------------------------------日冻结------------------------------------------------------------------
// #define DAILY_FROZEN_NUM     62

// struct daily_energy_manger
// {
//     struct energyDetail g_energyDetail;
//     /* 日冻结 */
//     struct daily_frozen_energy g_daily_frozen_energy[DAILY_FROZEN_NUM];
// };  // 占用4234Byte

// struct daily_energy_manger g_daily_energy = {0};

// struct rt_mutex daily_energy_mutex;       // 互斥量，防止多线程同时访问内存

// uint8_t lats_day = 0;

// void daily_frozen_show(void)
// {
//     uint8_t daily_frozen_allCnt = g_daily_energy.g_energyDetail.allCnt;
//     struct tm tm_info = {0};

//     uint8_t j = g_daily_energy.g_energyDetail.tailIdx;
//     LOG_D("allCnt = %d, tailIdx = %d", daily_frozen_allCnt, j);

//     if((g_daily_energy.g_energyDetail.allCnt < DAILY_FROZEN_NUM) && (g_daily_energy.g_energyDetail.tailIdx < DAILY_FROZEN_NUM-1))
//     {
//         for(uint8_t i=0; i<daily_frozen_allCnt; ++i)
//         {
//             j = (j+DAILY_FROZEN_NUM-1)%DAILY_FROZEN_NUM;
//             localtime_r(&g_daily_energy.g_daily_frozen_energy[j].time, &tm_info);
//             LOG_D("Time:%d, %4d-%02d-%02d %02d:%02d:%02d", g_daily_energy.g_daily_frozen_energy[j].time, tm_info.tm_year + 1900, tm_info.tm_mon + 1, tm_info.tm_mday, tm_info.tm_hour, tm_info.tm_min, tm_info.tm_sec);
//             LOG_D("ept:%d, r_ep_t:%d, com1_eqt:%d, com2_eqt:%d. e_4q_1:%d, e_4q_2:%d, e_4q_3:%d, e_4q_4:%d. p_t:%d, p_a:%d, p_b:%d, p_c:%d. q_t:%d, q_a:%d, q_b:%d, q_c:%d", \
//                     g_daily_energy.g_daily_frozen_energy[j].ep_t, g_daily_energy.g_daily_frozen_energy[j].r_ep_t,   \
//                     g_daily_energy.g_daily_frozen_energy[j].com1_eqt, g_daily_energy.g_daily_frozen_energy[j].com2_eqt, \
//                     g_daily_energy.g_daily_frozen_energy[j].e_4q_1, g_daily_energy.g_daily_frozen_energy[j].e_4q_2, g_daily_energy.g_daily_frozen_energy[j].e_4q_3, g_daily_energy.g_daily_frozen_energy[j].e_4q_4, \
//                     g_daily_energy.g_daily_frozen_energy[j].p_t, g_daily_energy.g_daily_frozen_energy[j].p_a, g_daily_energy.g_daily_frozen_energy[j].p_b, g_daily_energy.g_daily_frozen_energy[j].p_c, \
//                     g_daily_energy.g_daily_frozen_energy[j].q_t, g_daily_energy.g_daily_frozen_energy[j].q_a, g_daily_energy.g_daily_frozen_energy[j].q_b, g_daily_energy.g_daily_frozen_energy[j].q_c);

//         }
//     }
// }
// MSH_CMD_EXPORT(daily_frozen_show, daily_frozen_show);
// /* 保存日冻结 */
// int daily_frozen_save(void)
// {
//     if(0 == check_save_sta.daily_energy_sta) {
//         AB_save(flash_write,
//                 FLASH_DAILY_FREOZEN_A_ADDR,
//                 FLASH_DAILY_FREOZEN_B_ADDR,
//                 &g_daily_energy,
//                 DAILY_FROZEN_ENERGY_STR_VER,
//                 sizeof(g_daily_energy),
//                 "FLASH ENERGY DAILY Energy");
//     }
//     else
//     {
//         LOG_W("daily frozen energy check err, do not save");
//     }
//     return RT_EOK;
// }

// /* 读取日冻结 */
// int daily_frozen_load(void)
// {
//     int check_sta = 0;
//     check_sta = AB_check(flash_read,        //读接口
//                 flash_write,                //写接口
//                 FLASH_DAILY_FREOZEN_A_ADDR, //A区地址
//                 FLASH_DAILY_FREOZEN_B_ADDR, //B区地址
//                 &g_daily_energy,             //数据内存
//                 sizeof(g_daily_energy),      //数据大小
//                 "FLASH ENERGY DAILY Energy");     //描述
//     if(0 == check_sta){

//     }
//     else {
//         check_save_sta.daily_energy_sta = 1;
//         Send_Event_To_Cache(ETP_DAILY_ENGR_CHECK_ERROR, EVT_SET, RT_NULL);
//         rt_memset(&g_daily_energy, 0, sizeof(g_daily_energy));
//     }

// //    energy_show();
//     time_t now;
//     now = time(RT_NULL);

//     struct tm tm_info = {0};
//     localtime_r(&now, &tm_info);
//     lats_day = tm_info.tm_mday;

//     rt_mutex_init(&daily_energy_mutex, "daily_energy_mutex", RT_NULL);

//     return RT_EOK;
// }

// /* 清除日冻结 */
// void daily_frozen_energy_clear(void)
// {
//     rt_mutex_take(&daily_energy_mutex, RT_WAITING_FOREVER);

//     rt_memset(&g_daily_energy, 0, sizeof(g_daily_energy));
//     check_save_sta.daily_energy_sta = 0;
//     daily_frozen_save();

//     rt_mutex_release(&daily_energy_mutex);
// }
// MSH_CMD_EXPORT(daily_frozen_energy_clear, daily_frozen_energy_clear);

// /* 获取上n次日冻结数据 */
// struct daily_frozen_energy daily_frozen_get(uint8_t n)
// {
//     rt_mutex_take(&daily_energy_mutex, RT_WAITING_FOREVER);

//     struct daily_frozen_energy daily_frozen = {0};
//     if(n <= g_daily_energy.g_energyDetail.allCnt)
//     {
//         rt_memcpy(&daily_frozen, &g_daily_energy.g_daily_frozen_energy[(g_daily_energy.g_energyDetail.tailIdx-n+DAILY_FROZEN_NUM)%DAILY_FROZEN_NUM], sizeof(daily_frozen));
//     }
//     rt_mutex_release(&daily_energy_mutex);

//     return daily_frozen;
// }

// /* 执行日冻结 */
// void daily_frozen_energy_cb(void)
// {
//     rt_mutex_take(&daily_energy_mutex, RT_WAITING_FOREVER);

//     time_t now;
//     now = time(RT_NULL);

//     struct tm tm_info = {0};
//     localtime_r(&now, &tm_info);
//     if(tm_info.tm_mday != lats_day)
//     {
//         LOG_D("%d daily is up, frozen energy", tm_info.tm_mday);
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].time = now;
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].ep_t = g_power_energy.ep_t;
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].r_ep_t = g_power_energy.r_ep_t;
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].com1_eqt = g_com_eq.com1_eqt[PH_T];
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].com2_eqt = g_com_eq.com2_eqt[PH_T];
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].e_4q_1 = g_power_energy.e_4q[Q_1][PH_T];
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].e_4q_2 = g_power_energy.e_4q[Q_2][PH_T];
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].e_4q_3 = g_power_energy.e_4q[Q_3][PH_T];
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].e_4q_4 = g_power_energy.e_4q[Q_4][PH_T];
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].p_t = g_Show_Meas_Val.All_Power_PtP;//att7022e_user_reg.p_t;
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].p_a = g_Show_Meas_Val.All_Power_Pa;
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].p_b = g_Show_Meas_Val.All_Power_Pb;
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].p_c = g_Show_Meas_Val.All_Power_Pc;
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].q_t = g_Show_Meas_Val.All_Power_QtP;
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].q_a = g_Show_Meas_Val.All_Power_Qa;
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].q_b = g_Show_Meas_Val.All_Power_Qb;
//         g_daily_energy.g_daily_frozen_energy[g_daily_energy.g_energyDetail.tailIdx].q_c = g_Show_Meas_Val.All_Power_Qc;


//         if(g_daily_energy.g_energyDetail.allCnt < DAILY_FROZEN_NUM)
//         {
//             g_daily_energy.g_energyDetail.allCnt++;
//         }
//         else
//         {
//             g_daily_energy.g_energyDetail.allCnt = DAILY_FROZEN_NUM;
//         }
//         g_daily_energy.g_energyDetail.tailIdx = (g_daily_energy.g_energyDetail.tailIdx+1)%DAILY_FROZEN_NUM;
//         daily_frozen_save();
//         lats_day = tm_info.tm_mday;
//     }

//     rt_mutex_release(&daily_energy_mutex);
// }

// //-------------------------------------------------------------------整点冻结------------------------------------------------------------------
// #define HOUR_FROZEN_NUM     168

// struct hour_energy_manger
// {
//     struct energyDetail g_energyDetail;
//     /* 整点冻结 */
//     struct hour_frozen_energy g_hour_frozen_energy[HOUR_FROZEN_NUM];
// };  // 占用2034Byte

// struct hour_energy_manger g_hour_energy = {0};

// struct rt_mutex hour_energy_mutex;       // 互斥量，防止多线程同时访问内存

// uint8_t lats_hour = 0;  //上次冻结的小时值

// void hour_frozen_show(void)
// {
//     uint8_t hour_frozen_allCnt = g_hour_energy.g_energyDetail.allCnt;
//     struct tm tm_info = {0};

//     uint8_t j = g_hour_energy.g_energyDetail.tailIdx;
//     LOG_D("allCnt = %d, tailIdx = %d", hour_frozen_allCnt, j);

//     if((g_hour_energy.g_energyDetail.allCnt < HOUR_FROZEN_NUM) && (g_hour_energy.g_energyDetail.tailIdx < HOUR_FROZEN_NUM-1))
//     {
//         for(uint8_t i=0; i<hour_frozen_allCnt; ++i)
//         {
//             j = (j+HOUR_FROZEN_NUM-1)%HOUR_FROZEN_NUM;
//             localtime_r(&g_hour_energy.g_hour_frozen_energy[j].time, &tm_info);
//             LOG_D("Time:%d, %4d-%02d-%02d %02d:%02d:%02d", g_hour_energy.g_hour_frozen_energy[j].time, tm_info.tm_year + 1900, tm_info.tm_mon + 1, tm_info.tm_mday, tm_info.tm_hour, tm_info.tm_min, tm_info.tm_sec);
//             LOG_D("ept:%d, r_ep_t:%d", g_hour_energy.g_hour_frozen_energy[j].ep_t, g_hour_energy.g_hour_frozen_energy[j].r_ep_t);
//         }
//     }
// }
// MSH_CMD_EXPORT(hour_frozen_show, hour_frozen_show);

// /* 保存整点冻结 */
// int hour_frozen_save(void)
// {
//     if(0 == check_save_sta.hour_energy_sta) {
//         AB_save(flash_write,
//                 FLASH_HOUR_FREOZEN_A_ADDR,
//                 FLASH_HOUR_FREOZEN_B_ADDR,
//                 &g_hour_energy,
//                 HOUR_FROZEN_ENERGY_STR_VER,
//                 sizeof(g_hour_energy),
//                 "FLASH ENERGY HOUR Energy");
//     }
//     else
//     {
//         LOG_W("hour frozen energy check err, do not save");
//     }
//     return RT_EOK;
// }

// /* 从FLASH中读取日冻结 */
// int hour_frozen_load(void)
// {
//     int check_sta = 0;
//     check_sta = AB_check(flash_read,        //读接口
//                 flash_write,                //写接口
//                 FLASH_HOUR_FREOZEN_A_ADDR, //A区地址
//                 FLASH_HOUR_FREOZEN_B_ADDR, //B区地址
//                 &g_hour_energy,             //数据内存
//                 sizeof(g_hour_energy),      //数据大小
//                 "FLASH ENERGY HOUR Energy");     //描述
//     if(0 == check_sta){

//     }
//     else {
//         check_save_sta.hour_energy_sta = 1;
//         Send_Event_To_Cache(ETP_HOUR_ENGR_CHECK_ERROR, EVT_SET, RT_NULL);
//         rt_memset(&g_hour_energy, 0, sizeof(g_hour_energy));
//     }

// //    energy_show();
//     time_t now;
//     now = time(RT_NULL);

//     struct tm tm_info = {0};
//     localtime_r(&now, &tm_info);
//     lats_hour = tm_info.tm_hour;

//     rt_mutex_init(&hour_energy_mutex, "hour_energy_mutex", RT_NULL);
//     return RT_EOK;
// }

// void hour_frozen_energy_clear(void)
// {
//     rt_mutex_take(&hour_energy_mutex, RT_WAITING_FOREVER);

//     rt_memset(&g_hour_energy, 0, sizeof(g_hour_energy));
//     check_save_sta.hour_energy_sta = 0;
//     hour_frozen_save();

//     rt_mutex_release(&hour_energy_mutex);
// }
// MSH_CMD_EXPORT(hour_frozen_energy_clear, hour_frozen_energy_clear);

// /* 获取上n次整点冻结数据 */
// struct hour_frozen_energy hour_frozen_get(uint8_t n)
// {
//     rt_mutex_take(&hour_energy_mutex, RT_WAITING_FOREVER);

//     struct hour_frozen_energy hour_frozen = {0};
//     if(n <= g_hour_energy.g_energyDetail.allCnt)
//     {
//         rt_memcpy(&hour_frozen, &g_hour_energy.g_hour_frozen_energy[(g_hour_energy.g_energyDetail.tailIdx-n+HOUR_FROZEN_NUM)%HOUR_FROZEN_NUM], sizeof(hour_frozen));
//     }

//     rt_mutex_release(&hour_energy_mutex);
//     return hour_frozen;
// }

// void hour_frozen_energy_cb(void)
// {
//     rt_mutex_take(&hour_energy_mutex, RT_WAITING_FOREVER);

//     time_t now;
//     now = time(RT_NULL);

//     struct tm tm_info = {0};
//     localtime_r(&now, &tm_info);
//     if(tm_info.tm_hour != lats_hour)
//     {
//         LOG_D("%d hour is up, frozen energy", tm_info.tm_hour);
//         g_hour_energy.g_hour_frozen_energy[g_hour_energy.g_energyDetail.tailIdx].time = now;
//         g_hour_energy.g_hour_frozen_energy[g_hour_energy.g_energyDetail.tailIdx].ep_t = g_power_energy.ep_t;
//         g_hour_energy.g_hour_frozen_energy[g_hour_energy.g_energyDetail.tailIdx].r_ep_t = g_power_energy.r_ep_t;

//         if(g_hour_energy.g_energyDetail.allCnt < HOUR_FROZEN_NUM)
//         {
//             g_hour_energy.g_energyDetail.allCnt++;
//         }
//         else
//         {
//             g_hour_energy.g_energyDetail.allCnt = HOUR_FROZEN_NUM;
//         }
//         g_hour_energy.g_energyDetail.tailIdx = (g_hour_energy.g_energyDetail.tailIdx+1)%HOUR_FROZEN_NUM;
//         hour_frozen_save();
//         lats_hour = tm_info.tm_hour;
//     }

//     rt_mutex_release(&hour_energy_mutex);
// }
// //-------------------------------------------------------------------电能量------------------------------------------------------------------


// #define MAX_CIRCLE_RANGE        40000   //每次圈数最大变化量
// /* 电能量参数结构体 */
// EnergyCalaTypeDef EnergyCalaStruct[E_MAX];
// /* 四象限无功电能量参数结构体 */
// four_quadrant_cal four_quadrant_str[PH_MAX];

// struct rt_mutex energy_mutex;       // 互斥量，防止多线程同时访问内存

// /* 打印初始化参数 */
// void energy_show(void)
// {
//     rt_kprintf("circle      EP          A %2d, B %2d, C %2d, T %2d\n", EnergyCalaStruct[EPA].DeltaCircle,   EnergyCalaStruct[EPB].DeltaCircle,   EnergyCalaStruct[EPC].DeltaCircle,   EnergyCalaStruct[EPT].DeltaCircle);
//     rt_kprintf("circle      R_EP        A %2d, B %2d, C %2d, T %2d\n", EnergyCalaStruct[R_EPA].DeltaCircle, EnergyCalaStruct[R_EPB].DeltaCircle, EnergyCalaStruct[R_EPC].DeltaCircle, EnergyCalaStruct[R_EPT].DeltaCircle);

//     rt_kprintf("circle      EQ          A %2d, B %2d, C %2d, T %2d\n", EnergyCalaStruct[EQA].DeltaCircle,   EnergyCalaStruct[EQB].DeltaCircle,   EnergyCalaStruct[EQC].DeltaCircle,   EnergyCalaStruct[EQT].DeltaCircle);
//     rt_kprintf("circle      R_EQ        A %2d, B %2d, C %2d, T %2d\n", EnergyCalaStruct[R_EQA].DeltaCircle, EnergyCalaStruct[R_EQB].DeltaCircle, EnergyCalaStruct[R_EQC].DeltaCircle, EnergyCalaStruct[R_EQT].DeltaCircle);

//     rt_kprintf("circle      ES          A %2d, B %2d, C %2d, T %2d\n", EnergyCalaStruct[ESA].DeltaCircle,   EnergyCalaStruct[ESB].DeltaCircle,   EnergyCalaStruct[ESC].DeltaCircle,   EnergyCalaStruct[EST].DeltaCircle);
//     rt_kprintf("circle      R_ES        A %2d, B %2d, C %2d, T %2d\n", EnergyCalaStruct[R_ESA].DeltaCircle, EnergyCalaStruct[R_ESB].DeltaCircle, EnergyCalaStruct[R_ESC].DeltaCircle, EnergyCalaStruct[R_EST].DeltaCircle);

//     char tmp_str[100] = {0};
//     //自安装以来，正向有功电能累计电能电度数
//     sprintf(tmp_str, "total     EP(kWh)     A %.2f, B %.2f, C %.2f, T %.2f", g_power_energy.ep_a * 0.01, g_power_energy.ep_b * 0.01, g_power_energy.ep_c * 0.01, g_power_energy.ep_t * 0.01);
//     rt_kprintf("%s\n", tmp_str);
//     //自安装以来，正向无功电能累计电能电度数
//     sprintf(tmp_str, "total     EQ(kWh)     A %.2f, B %.2f, C %.2f, T %.2f", g_power_energy.eq_a * 0.01, g_power_energy.eq_b * 0.01, g_power_energy.eq_c * 0.01, g_power_energy.eq_t * 0.01);
//     rt_kprintf("%s\n", tmp_str);
//     //自安装以来，视在电能累计电能电度数
//     sprintf(tmp_str, "total     ES(kWh)     A %.2f, B %.2f, C %.2f, T %.2f", g_power_energy.es_a * 0.01, g_power_energy.es_b * 0.01, g_power_energy.es_c * 0.01, g_power_energy.es_t * 0.01);
//     rt_kprintf("%s\n\n", tmp_str);

//     //自安装以来，反向有功电能累计电能电度数
//     sprintf(tmp_str, "total     R_EP(kWh)   A %.2f, B %.2f, C %.2f, T %.2f", g_power_energy.r_ep_a * 0.01, g_power_energy.r_ep_b * 0.01, g_power_energy.r_ep_c * 0.01, g_power_energy.r_ep_t * 0.01);
//     rt_kprintf("%s\n", tmp_str);
//     //自安装以来，反向无功电能累计电能电度数
//     sprintf(tmp_str, "total     R_EQ(kWh)   A %.2f, B %.2f, C %.2f, T %.2f", g_power_energy.r_eq_a * 0.01, g_power_energy.r_eq_b * 0.01, g_power_energy.r_eq_c * 0.01, g_power_energy.r_eq_t * 0.01);
//     rt_kprintf("%s\n", tmp_str);
//     //自安装以来，视在电能累计电能电度数
//     sprintf(tmp_str, "total     R_ES(kWh)   A %.2f, B %.2f, C %.2f, T %.2f", g_power_energy.r_es_a * 0.01, g_power_energy.r_es_b * 0.01, g_power_energy.r_es_c * 0.01, g_power_energy.r_es_t * 0.01);
//     rt_kprintf("%s\n\n", tmp_str);

//     //自安装以来，四象限无功第一象限电能电度数
//     sprintf(tmp_str, "total     4Q_1(kWh)   A %.2f, B %.2f, C %.2f, T %.2f", g_power_energy.e_4q[Q_1][PH_A] * 0.01, g_power_energy.e_4q[Q_1][PH_B] * 0.01, g_power_energy.e_4q[Q_1][PH_C] * 0.01, g_power_energy.e_4q[Q_1][PH_T] * 0.01);
//     rt_kprintf("%s\n", tmp_str);
//     //自安装以来，四象限无功第二象限电能电度数
//     sprintf(tmp_str, "total     4Q_2(kWh)   A %.2f, B %.2f, C %.2f, T %.2f", g_power_energy.e_4q[Q_2][PH_A] * 0.01, g_power_energy.e_4q[Q_2][PH_B] * 0.01, g_power_energy.e_4q[Q_2][PH_C] * 0.01, g_power_energy.e_4q[Q_2][PH_T] * 0.01);
//     rt_kprintf("%s\n", tmp_str);
//     //自安装以来，四象限无功第二象限电能电度数
//     sprintf(tmp_str, "total     4Q_3(kWh)   A %.2f, B %.2f, C %.2f, T %.2f", g_power_energy.e_4q[Q_3][PH_A] * 0.01, g_power_energy.e_4q[Q_3][PH_B] * 0.01, g_power_energy.e_4q[Q_3][PH_C] * 0.01, g_power_energy.e_4q[Q_3][PH_T] * 0.01);
//     rt_kprintf("%s\n", tmp_str);
//     //自安装以来，四象限无功第三象限电能电度数
//     sprintf(tmp_str, "total     4Q_4(kWh)   A %.2f, B %.2f, C %.2f, T %.2f", g_power_energy.e_4q[Q_4][PH_A] * 0.01, g_power_energy.e_4q[Q_4][PH_B] * 0.01, g_power_energy.e_4q[Q_4][PH_C] * 0.01, g_power_energy.e_4q[Q_4][PH_T] * 0.01);
//     rt_kprintf("%s\n\n", tmp_str);
// }
// MSH_CMD_EXPORT(energy_show, energy_show);

// //显示能量寄存器的值
// void ATT7022E_Show_Energy_Reg(void)
// {
// //    extern uint32_t reg[];
// //    //自本次上电以来，有功电能所走圈数
// //    rt_kprintf("reg   EP A %d, B %d, C %d, T %d\n", reg[R_EPA], reg[R_EPB], reg[R_EPC], reg[R_EPT]);
// //    //自本次上电以来，无功电能所走圈数
// //    rt_kprintf("reg   EQ A %d, B %d, C %d, T %d\n", reg[R_EQA], reg[R_EQB], reg[R_EQC], reg[R_EQT]);
// //    //自本次上电以来，视在电能所走圈数
// //    rt_kprintf("reg   ES A %d, B %d, C %d, T %d\n\n", reg[R_ESA], reg[R_ESB], reg[R_ESC], reg[R_EST]);

//     energy_show();

// }
// MSH_CMD_EXPORT(ATT7022E_Show_Energy_Reg, RT-Thread ATT7022E_Show_Energy_Reg);

// /* 电能量圈数保存 */
// int enenrgy_circle_save(void)
// {
//     struct energy_cir energy_circle = {0};

//     for (int var = 0; var < E_MAX; ++var) {
//         energy_circle.DeltaCircle[var] = EnergyCalaStruct[var].DeltaCircle;
//     }

// 	energy_circle.circle_delta_1[PH_A]		= four_quadrant_str[PH_A].circle_delta_1; 
// 	energy_circle.circle_delta_2[PH_A]		= four_quadrant_str[PH_A].circle_delta_2; 
// 	energy_circle.circle_delta_3[PH_A]		= four_quadrant_str[PH_A].circle_delta_3; 
// 	energy_circle.circle_delta_4[PH_A]		= four_quadrant_str[PH_A].circle_delta_4; 

// 	energy_circle.circle_delta_1[PH_B]		= four_quadrant_str[PH_B].circle_delta_1; 
// 	energy_circle.circle_delta_2[PH_B]		= four_quadrant_str[PH_B].circle_delta_2; 
// 	energy_circle.circle_delta_3[PH_B]		= four_quadrant_str[PH_B].circle_delta_3; 
// 	energy_circle.circle_delta_4[PH_B]		= four_quadrant_str[PH_B].circle_delta_4; 

// 	energy_circle.circle_delta_1[PH_C]		= four_quadrant_str[PH_C].circle_delta_1; 
// 	energy_circle.circle_delta_2[PH_C]		= four_quadrant_str[PH_C].circle_delta_2; 
// 	energy_circle.circle_delta_3[PH_C]		= four_quadrant_str[PH_C].circle_delta_3; 
// 	energy_circle.circle_delta_4[PH_C]		= four_quadrant_str[PH_C].circle_delta_4; 

// 	energy_circle.circle_delta_1[PH_T]		= four_quadrant_str[PH_T].circle_delta_1; 
// 	energy_circle.circle_delta_2[PH_T]		= four_quadrant_str[PH_T].circle_delta_2; 
// 	energy_circle.circle_delta_3[PH_T]		= four_quadrant_str[PH_T].circle_delta_3; 
// 	energy_circle.circle_delta_4[PH_T]		= four_quadrant_str[PH_T].circle_delta_4;

// 	AB_save(flash_write,
// 	        FLASH_ENERGY_CIRCLE_A_ADDR,
// 	        FLASH_ENERGY_CIRCLE_B_ADDR,
// 	        &energy_circle,
// 	        POWERENERGY_RCD_VERSION,
// 	        sizeof(energy_circle),
// 	        "FLASH ENERGY CIRCLE");
// 	return 0;
// }

// int energy_circle_clear(void)
// {
//     struct energy_cir energy_circle = {0};
//     AB_save(flash_write,
//             FLASH_ENERGY_CIRCLE_A_ADDR,
//             FLASH_ENERGY_CIRCLE_B_ADDR,
//             &energy_circle,
//             POWERENERGY_RCD_VERSION,
//             sizeof(energy_circle),
//             "FLASH ENERGY CIRCLE");

//     return 0;
// }

// /* 电能量圈数校验 */
// int energy_circle_check(void)
// {
//     struct energy_cir energy_circle = {0};
//     int check_sta = 0;
//     check_sta = AB_check(flash_read,        //读接口
//                 flash_write,                //写接口
//                 FLASH_ENERGY_CIRCLE_A_ADDR, //A区地址
//                 FLASH_ENERGY_CIRCLE_B_ADDR, //B区地址
//                 &energy_circle,             //数据内存
//                 sizeof(energy_circle),      //数据大小
//                 "FLASH ENERGY CIRCLE");     //描述
//     if(0 == check_sta)
//     {
//         for (int var = 0; var < E_MAX; ++var) {
//             EnergyCalaStruct[var].DeltaCircle = energy_circle.DeltaCircle[var];
//         }

//         four_quadrant_str[PH_A].circle_delta_1 = energy_circle.circle_delta_1[PH_A];
//         four_quadrant_str[PH_A].circle_delta_2 = energy_circle.circle_delta_2[PH_A];
//         four_quadrant_str[PH_A].circle_delta_3 = energy_circle.circle_delta_3[PH_A];
//         four_quadrant_str[PH_A].circle_delta_4 = energy_circle.circle_delta_4[PH_A];

//         four_quadrant_str[PH_B].circle_delta_1 = energy_circle.circle_delta_1[PH_B];
//         four_quadrant_str[PH_B].circle_delta_2 = energy_circle.circle_delta_2[PH_B];
//         four_quadrant_str[PH_B].circle_delta_3 = energy_circle.circle_delta_3[PH_B];
//         four_quadrant_str[PH_B].circle_delta_4 = energy_circle.circle_delta_4[PH_B];

//         four_quadrant_str[PH_C].circle_delta_1 = energy_circle.circle_delta_1[PH_C];
//         four_quadrant_str[PH_C].circle_delta_2 = energy_circle.circle_delta_2[PH_C];
//         four_quadrant_str[PH_C].circle_delta_3 = energy_circle.circle_delta_3[PH_C];
//         four_quadrant_str[PH_C].circle_delta_4 = energy_circle.circle_delta_4[PH_C];

//         four_quadrant_str[PH_T].circle_delta_1 = energy_circle.circle_delta_1[PH_T];
//         four_quadrant_str[PH_T].circle_delta_2 = energy_circle.circle_delta_2[PH_T];
//         four_quadrant_str[PH_T].circle_delta_3 = energy_circle.circle_delta_3[PH_T];
//         four_quadrant_str[PH_T].circle_delta_4 = energy_circle.circle_delta_4[PH_T];

//         energy_circle_clear();

//         LOG_D("energy circle get, clear saving circle in flash");
//     }
//     else
//     {
//         energy_circle_clear();
//     }

//     return 0;
// }

// int power_energy_check(void)
// {
//     int check_sta = 0;
//     check_sta = AB_check(read_eeprom,        //读接口
//             write_eeprom,                //写接口
//                 EEPADDR_POWER_ENERGY, //A区地址
//                 EEPADDR_POWER_ENERGY_2, //B区地址
//                 &g_power_energy,             //数据内存
//                 sizeof(g_power_energy),      //数据大小
//                 "EEPROM Energy");     //描述
//     if(0 == check_sta){

//     }
//     else {
//         check_save_sta.check_energy_sta = 1;
//         Send_Event_To_Cache(ETP_ENERGY_CHECK_ERROR, EVT_SET, RT_NULL);
// //        rt_memset(&g_power_energy, 0, sizeof(g_power_energy));
//     }

//     energy_show();

//     rt_mutex_init(&energy_mutex, "energy_mutex", RT_NULL);

//     return RT_EOK;
// }


// /*                                                                                本次圈数             本次变化的圈数 */
// int check_energy_circle(e_last_record *Energy_Cala_Para_Struct, uint32_t *this_circle, uint32_t *this_delta_circle)
// {
//     if(*this_delta_circle < MAX_CIRCLE_RANGE)
//     {   //圈数合理,上一次圈数进行更新，上一次变化圈数进行更新
//         Energy_Cala_Para_Struct->last_circle = *this_circle;
//         Energy_Cala_Para_Struct->last_delta_circle = *this_delta_circle;
//         return RT_EOK;
//     }
//     else
//     {   //圈数不合理,只进行上一次圈数更新
//         LOG_W("this delta circle is invalid");
//         Energy_Cala_Para_Struct->last_circle = *this_circle;
//         return RT_ERROR;
//     }
// }


// //能量值的一个累积转换过程,
// // ret : 能量增量
// int ATT7022E_Total_E_Change(uint32_t tmp, EnergyCalaTypeDef *PEnergyCalaStruct, uint32_t *e)
// {
//     uint32_t this_circle = tmp;     //这一次计量芯片的圈数
//     uint32_t sec_side_delta_circle = 0; //二次侧变化圈数

//     ///2、计算圈数变化
//     if(PEnergyCalaStruct->last_record.last_circle > this_circle)
//     {   /* 变化圈数= 这一次读取到的 + 电能最大圈数 - 上一次读取到的 */
//         rt_kprintf("ATT7022E chip Energy overflow\n");
//         sec_side_delta_circle = this_circle + 0xffffff - PEnergyCalaStruct->last_record.last_circle;
//     }
//     else
//     {   /* 变化圈数 = 这一次读取到的 - 上一次读取到的  */
//         sec_side_delta_circle = this_circle - PEnergyCalaStruct->last_record.last_circle;
//     }
//     ///3、校验圈数是否合理
//     if(check_energy_circle(&PEnergyCalaStruct->last_record, &this_circle, &sec_side_delta_circle) == RT_ERROR)
//     {   //圈数不可用
//         return RT_ERROR;
//     }
//     ///4、圈数合理，保存当前时间戳
//     PEnergyCalaStruct->last_record.last_get_circle_time = rt_tick_get();
//     ///5、转换成一次侧圈数
//     uint32_t fri_side_delta_circle = sec_side_delta_circle*ENERGY_CT;
//     ///6、累计没有参与计算的一次侧圈数

//     /* 累计一次侧圈数 */
//     fri_side_delta_circle += PEnergyCalaStruct->DeltaCircle;

//     ///7、将一次侧圈数转化成电能量，单位0.01度
//     uint32_t N = (fri_side_delta_circle & (~0x1F))/32;
//     ///8、将剩余的一次侧圈数进行保存

//     /* 圈数为反向电能 */
//     PEnergyCalaStruct->DeltaCircle = fri_side_delta_circle & 0x1F;

//     ///9、累计一次侧电能量，累计显示电能量。
//     *e = N + *e ;

//     /* 处理溢出情况 */
//     if(*e > 99999999)
//     {
//         Send_Event_To_Cache(ETP_ENERGY_OVERFLOW, EVT_SET, RT_NULL);
//         usSRegHoldBuf[CHECK_ENERGY_OVFL] = 1;
//         LOG_D("Energy overflow!");
//         *e -= 99999999;
//     }
//     return RT_EOK;
// }

// int four_quadrant_energy_cal(uint32_t circle, four_quadrant_cal *e_tmp_str, uint32_t *e_1, uint32_t *e_2, uint32_t *e_3, uint32_t *e_4, uint8_t p_flg, uint8_t q_flg)
// {
//     uint32_t this_circle = circle;     //这一次计量芯片的圈数
//     uint32_t this_delta_circle = 0; //这一次变化的圈数

//     ///2、计算圈数变化
//     if(e_tmp_str->last_record.last_circle > this_circle)
//     {   /* 变化圈数= 这一次读取到的 + 电能最大圈数 - 上一次读取到的 */
//         rt_kprintf("ATT7022E chip Energy overflow\n");
//         this_delta_circle = this_circle + 0xffffff - e_tmp_str->last_record.last_circle;
//     }
//     else
//     {   /* 变化圈数 = 这一次读取到的 - 上一次读取到的  */
//         this_delta_circle = this_circle - e_tmp_str->last_record.last_circle;
//     }
//     ///3、校验圈数是否合理
//     if(check_energy_circle(&e_tmp_str->last_record, &this_circle, &this_delta_circle) == RT_ERROR)
//     {   //圈数不可用
//         return RT_ERROR;
//     }
//     ///4、圈数合理，保存当前时间戳
//     e_tmp_str->last_record.last_get_circle_time = rt_tick_get();
//     ///5、转换成一次侧圈数
//     uint32_t fir_delta_circle = this_delta_circle*ENERGY_CT;
//     ///5、累计没有参与计算的圈数
//     if(0 == p_flg)
//     {   /* 正向有功 */
//         if(0 == q_flg)
//         {   /* 正向无功 */
//             //累计第一象限无功
//             fir_delta_circle += e_tmp_str->circle_delta_1;
//         }
//         else
//         {   /* 反向无功 */
//             /* 累计第四象限无功 */
//             fir_delta_circle += e_tmp_str->circle_delta_4;
//         }
//     }
//     else
//     {
//         if(0 == q_flg)
//         {   /* 正向无功 */
//             //累计第二象限无功
//             fir_delta_circle += e_tmp_str->circle_delta_2;
//         }
//         else
//         {   /* 反向无功 */
//             /* 累计第三象限无功 */
//             fir_delta_circle += e_tmp_str->circle_delta_3;
//         }
//     }

//     ///6、将圈数转化成电能量，单位0.01度
//     uint32_t N = (fir_delta_circle & (~0x1F))/32;
//     ///7、将剩余的圈数进行保存，并累加电能量
//     if(0 == p_flg)
//     {   /* 正向有功 */
//         if(0 == q_flg)
//         {   /* 正向有功,且正向无功:累计第一象限无功 */
//             e_tmp_str->circle_delta_1 = fir_delta_circle & 0x1F;
//             *e_1 += N;
//         }
//         else
//         {   /* 正向有功,且反向无功:累计第四象限无功 */
//             e_tmp_str->circle_delta_4 = fir_delta_circle & 0x1F;
//             *e_4 += N;
//         }
//     }
//     else
//     {   /* 反向无功 */
//         if(0 == q_flg)
//         {   /* 反向无功,且正向无功: 累计第二象限无功*/
//             e_tmp_str->circle_delta_2 = fir_delta_circle & 0x1F;
//             *e_2 += N;
//         }
//         else
//         {   /* 反向无功,且反向无功: 累计第三象限无功*/
//             e_tmp_str->circle_delta_3 = fir_delta_circle & 0x1F;
//             *e_3 += N;
//         }
//     }

//     /* 处理溢出情况 */
//     if(*e_1 > 99999999){
//         LOG_D("Revese energy overflow!");
//         *e_1 -= 99999999;
//     }
//     if(*e_2 > 99999999){
//         LOG_D("Revese energy overflow!");
//         *e_2 -= 99999999;
//     }
//     if(*e_3 > 99999999){
//         LOG_D("Revese energy overflow!");
//         *e_3 -= 99999999;
//     }
//     if(*e_4 > 99999999){
//         LOG_D("Revese energy overflow!");
//         *e_4 -= 99999999;
//     }
//     return RT_EOK;
// }

// /* 组合无功计算方式 */
// int32_t com_eq_cal(uint8_t com_x, uint8_t phase)
// {
//     int32_t temp_val = 0;
//     if(0 != (com_x & 0x01))
//     {
//         temp_val += g_power_energy.e_4q[Q_1][phase];
//     }
//     if(0 != (com_x & 0x02))
//     {
//         temp_val -= g_power_energy.e_4q[Q_1][phase];
//     }
//     if(0 != (com_x & 0x04))
//     {
//         temp_val += g_power_energy.e_4q[Q_2][phase];
//     }
//     if(0 != (com_x & 0x08))
//     {
//         temp_val -= g_power_energy.e_4q[Q_2][phase];
//     }

//     if(0 != (com_x & 0x10))
//     {
//         temp_val += g_power_energy.e_4q[Q_3][phase];
//     }
//     if(0 != (com_x & 0x20))
//     {
//         temp_val -= g_power_energy.e_4q[Q_3][phase];
//     }

//     if(0 != (com_x & 0x40))
//     {
//         temp_val += g_power_energy.e_4q[Q_4][phase];
//     }
//     if(0 != (com_x & 0x80))
//     {
//         temp_val -= g_power_energy.e_4q[Q_4][phase];
//     }
//     return temp_val;
// }



// /* 保存电量(内存中保存的电量) */
// void ATT7022E_SaveEnergy(void)
// {
//     if(0 == check_save_sta.check_energy_sta) {
//         AB_save(write_eeprom,
//                 EEPADDR_POWER_ENERGY,
//                 EEPADDR_POWER_ENERGY_2,
//                 &g_power_energy,
//                 POWERENERGY_RCD_VERSION,
//                 sizeof(g_power_energy),
//                 "EEPROM Energy");
//     }
//     else
//     {
//         LOG_W("power energy check err, do not save");
//     }
// }
// MSH_CMD_EXPORT(ATT7022E_SaveEnergy, save power energy);

// //清零并保存所有电量
// void att7022e_set_all_energy_zero(void)
// {
//     rt_mutex_take(&energy_mutex, RT_WAITING_FOREVER);
//     /* 清显示电能 */
//     rt_memset(&g_power_energy, 0, sizeof(g_power_energy));

//     /* 清除剩余圈数 */
//     for(uint8_t i=0; i<E_MAX; i++)
//     {
//         EnergyCalaStruct[i].DeltaCircle = 0;
//     }
//     /* 清除四象限无功剩余圈数 */
//     for(uint8_t i=0; i<PH_MAX; i++)
//     {
//         four_quadrant_str[i].circle_delta_1 = 0;
//         four_quadrant_str[i].circle_delta_2 = 0;
//         four_quadrant_str[i].circle_delta_3 = 0;
//         four_quadrant_str[i].circle_delta_4 = 0;
//     }

//     check_save_sta.check_energy_sta = 0;
//     ATT7022E_SaveEnergy();

//     enenrgy_circle_save();


//     rt_kprintf("att7022e has been set all energy to zero finish!\n");
//     rt_mutex_release(&energy_mutex);
// }
// MSH_CMD_EXPORT(att7022e_set_all_energy_zero, att7022e set all energy to zero);

// #define ENERGY_SAVE_PER_TIME    20   //20分钟周期存储电能量
// /* 定时保存电能量 */
// void energy_per_save(uint8_t save_flg)
// {
//     static uint32_t save_tick = 0;

//     if(1 == save_flg){
//         ATT7022E_SaveEnergy();
//         enenrgy_circle_save();
//         LOG_W("Save power immediately ok", ENERGY_SAVE_PER_TIME);
//     }
//     else if((rt_tick_get() - save_tick) > 1000*60*ENERGY_SAVE_PER_TIME)
//     {
//         ATT7022E_SaveEnergy();
//         save_tick = rt_tick_get();
//         LOG_D("%d minutes up, save energy ok", ENERGY_SAVE_PER_TIME);
//     }
// }

// void ATT7022E_Set_E_Reg(struct meas_energy_reg *eng_reg)
// {
//     if(1 == check_save_sta.check_energy_sta){
//         return ;
//     }

//     rt_mutex_take(&energy_mutex, RT_WAITING_FOREVER);

//     if(0 == eng_reg->save_immediately){
//         // 正向有功累计
//         ATT7022E_Total_E_Change(eng_reg->ep[PH_A], &EnergyCalaStruct[EPA], &g_power_energy.ep_a);
//         ATT7022E_Total_E_Change(eng_reg->ep[PH_B], &EnergyCalaStruct[EPB], &g_power_energy.ep_b);
//         ATT7022E_Total_E_Change(eng_reg->ep[PH_C], &EnergyCalaStruct[EPC], &g_power_energy.ep_c);
//         ATT7022E_Total_E_Change(eng_reg->ep[PH_T], &EnergyCalaStruct[EPT], &g_power_energy.ep_t);
//         // 反向有功累计
//         ATT7022E_Total_E_Change(eng_reg->r_ep[PH_A], &EnergyCalaStruct[R_EPA], &g_power_energy.r_ep_a);
//         ATT7022E_Total_E_Change(eng_reg->r_ep[PH_B], &EnergyCalaStruct[R_EPB], &g_power_energy.r_ep_b);
//         ATT7022E_Total_E_Change(eng_reg->r_ep[PH_C], &EnergyCalaStruct[R_EPC], &g_power_energy.r_ep_c);
//         ATT7022E_Total_E_Change(eng_reg->r_ep[PH_T], &EnergyCalaStruct[R_EPT], &g_power_energy.r_ep_t);
//         // 正向无功累计
//         ATT7022E_Total_E_Change(eng_reg->eq[PH_A], &EnergyCalaStruct[EQA], &g_power_energy.eq_a);
//         ATT7022E_Total_E_Change(eng_reg->eq[PH_B], &EnergyCalaStruct[EQB], &g_power_energy.eq_b);
//         ATT7022E_Total_E_Change(eng_reg->eq[PH_C], &EnergyCalaStruct[EQC], &g_power_energy.eq_c);
//         ATT7022E_Total_E_Change(eng_reg->eq[PH_T], &EnergyCalaStruct[EQT], &g_power_energy.eq_t);
//         // 反向无功累计
//         ATT7022E_Total_E_Change(eng_reg->r_eq[PH_A], &EnergyCalaStruct[R_EQA], &g_power_energy.r_eq_a);
//         ATT7022E_Total_E_Change(eng_reg->r_eq[PH_B], &EnergyCalaStruct[R_EQB], &g_power_energy.r_eq_b);
//         ATT7022E_Total_E_Change(eng_reg->r_eq[PH_C], &EnergyCalaStruct[R_EQC], &g_power_energy.r_eq_c);
//         ATT7022E_Total_E_Change(eng_reg->r_eq[PH_T], &EnergyCalaStruct[R_EQT], &g_power_energy.r_eq_t);
//         // 正向视在
//         ATT7022E_Total_E_Change(eng_reg->es[PH_A], &EnergyCalaStruct[ESA], &g_power_energy.es_a);
//         ATT7022E_Total_E_Change(eng_reg->es[PH_B], &EnergyCalaStruct[ESB], &g_power_energy.es_b);
//         ATT7022E_Total_E_Change(eng_reg->es[PH_C], &EnergyCalaStruct[ESC], &g_power_energy.es_c);
//         ATT7022E_Total_E_Change(eng_reg->es[PH_T], &EnergyCalaStruct[EST], &g_power_energy.es_t);
//         // 反向视在
//         ATT7022E_Total_E_Change(eng_reg->r_es[PH_A], &EnergyCalaStruct[R_ESA], &g_power_energy.r_es_a);
//         ATT7022E_Total_E_Change(eng_reg->r_es[PH_B], &EnergyCalaStruct[R_ESB], &g_power_energy.r_es_b);
//         ATT7022E_Total_E_Change(eng_reg->r_es[PH_C], &EnergyCalaStruct[R_ESC], &g_power_energy.r_es_c);
//         ATT7022E_Total_E_Change(eng_reg->r_es[PH_T], &EnergyCalaStruct[R_EST], &g_power_energy.r_es_t);
//         // 计算正向+反向无功圈数和
//         eng_reg->eqt[PH_A] = eng_reg->eq[PH_A] + eng_reg->r_eq[PH_A];
//         eng_reg->eqt[PH_B] = eng_reg->eq[PH_B] + eng_reg->r_eq[PH_B];
//         eng_reg->eqt[PH_C] = eng_reg->eq[PH_C] + eng_reg->r_eq[PH_C];
//         eng_reg->eqt[PH_T] = eng_reg->eq[PH_T] + eng_reg->r_eq[PH_T];
//         // 计算四象限无功
//         four_quadrant_energy_cal(eng_reg->eqt[PH_A], &four_quadrant_str[PH_A], &g_power_energy.e_4q[Q_1][PH_A], &g_power_energy.e_4q[Q_2][PH_A], &g_power_energy.e_4q[Q_3][PH_A], &g_power_energy.e_4q[Q_4][PH_A], eng_reg->Rev_AllPa, eng_reg->Rev_AllQa);
//         four_quadrant_energy_cal(eng_reg->eqt[PH_B], &four_quadrant_str[PH_B], &g_power_energy.e_4q[Q_1][PH_B], &g_power_energy.e_4q[Q_2][PH_B], &g_power_energy.e_4q[Q_3][PH_B], &g_power_energy.e_4q[Q_4][PH_B], eng_reg->Rev_AllPb, eng_reg->Rev_AllQb);
//         four_quadrant_energy_cal(eng_reg->eqt[PH_C], &four_quadrant_str[PH_C], &g_power_energy.e_4q[Q_1][PH_C], &g_power_energy.e_4q[Q_2][PH_C], &g_power_energy.e_4q[Q_3][PH_C], &g_power_energy.e_4q[Q_4][PH_C], eng_reg->Rev_AllPc, eng_reg->Rev_AllQc);
//         four_quadrant_energy_cal(eng_reg->eqt[PH_T], &four_quadrant_str[PH_T], &g_power_energy.e_4q[Q_1][PH_T], &g_power_energy.e_4q[Q_2][PH_T], &g_power_energy.e_4q[Q_3][PH_T], &g_power_energy.e_4q[Q_4][PH_T], eng_reg->Rev_AllPt, eng_reg->Rev_AllQt);

//         for(uint8_t i=PH_A; i<PH_MAX ;i++)
//         {
//             g_com_eq.com1_eqt[i] = com_eq_cal(eng_reg->com1_eq_bit, i);
//             g_com_eq.com2_eqt[i] = com_eq_cal(eng_reg->com2_eq_bit, i);
//         }
//     }

//     energy_per_save(eng_reg->save_immediately);      //电能量定时存储

//     rt_mutex_release(&energy_mutex);

//     hour_frozen_energy_cb();    //整点冻结

//     daily_frozen_energy_cb();   //日冻结

// }

