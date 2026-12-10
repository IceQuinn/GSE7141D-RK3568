/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-26     IP155       the first version
 */
#ifndef APPLICATIONS_USER_EX_FLASH_MGMT_H_
#define APPLICATIONS_USER_EX_FLASH_MGMT_H_

//总扇数， 外部FLASH大小
#define EXTFLASH_TOTAL_SIZE     (8*1024*1024)
#define EXTFLASH_PAGE_SIZE      (4096)
#define EXTFLASH_PAGE_NUM_MAX   (EXTFLASH_TOTAL_SIZE/EXTFLASH_PAGE_SIZE)    //共2048个扇

//--------------------------------------------------------------------------------温度校准系数--------------------------------
#define TEMP_KB_A_ADDR                  (13     * EXTFLASH_PAGE_SIZE)
#define TEMP_KB_B_ADDR                  (14     * EXTFLASH_PAGE_SIZE)

//--------------------------------------------------------------------------------事件记录区--------------------------------
#if 0
// 保护记录
#define FLASH_RELAY_EVENTS_A_ADDR       (128    * EXTFLASH_PAGE_SIZE)   // 4个扇区
#define FLASH_RELAY_EVENTS_B_ADDR       (132    * EXTFLASH_PAGE_SIZE)   // 4个扇区
// 开关变位记录
#define FLASH_KIKO_EVENT_A_ADDR         (136    * EXTFLASH_PAGE_SIZE)   // 4个扇区
#define FLASH_KIKO_EVENT_B_ADDR         (140    * EXTFLASH_PAGE_SIZE)   // 4个扇区
// 自检事项
#define FLASH_SELF_CHECK_EVENT_A_ADDR   (144    * EXTFLASH_PAGE_SIZE)   // 4个扇区
#define FLASH_SELF_CHECK_EVENT_B_ADDR   (148    * EXTFLASH_PAGE_SIZE)   // 4个扇区
// 操作事项
#define FLASH_OPERATE_EVENT_A_ADDR      (152    * EXTFLASH_PAGE_SIZE)   // 4个扇区
#define FLASH_OPERATE_EVENT_B_ADDR      (156    * EXTFLASH_PAGE_SIZE)   // 4个扇区
#endif
// 保护记录
#define FLASH_RELAY_EVENTS_A_ADDR       20000   // 4个扇区
#define FLASH_RELAY_EVENTS_B_ADDR       40000   // 4个扇区
// 开关变位记录
#define FLASH_KIKO_EVENT_A_ADDR         60000   // 4个扇区
#define FLASH_KIKO_EVENT_B_ADDR         80000   // 4个扇区
// 自检事项
#define FLASH_SELF_CHECK_EVENT_A_ADDR   100000   // 4个扇区
#define FLASH_SELF_CHECK_EVENT_B_ADDR   120000   // 4个扇区
// 操作事项
#define FLASH_OPERATE_EVENT_A_ADDR      140000   // 4个扇区
#define FLASH_OPERATE_EVENT_B_ADDR      160000   // 4个扇区

//--------------------------------------------------------------------------------校准系数区--------------------------------
#if 0
/// 校准系数
#define FLASH_MEAS_CFG_A_ADDR           (256    * EXTFLASH_PAGE_SIZE)
#define FLASH_MEAS_CFG_B_ADDR           (260    * EXTFLASH_PAGE_SIZE)

/// 保护校准系数
#define FLASH_RELAY_COE_A_ADDR          (272    * EXTFLASH_PAGE_SIZE)
#define FLASH_RELAY_COE_B_ADDR          (274    * EXTFLASH_PAGE_SIZE)
#endif
/// 校准系数
#define FLASH_MEAS_CFG_A_ADDR           3000
#define FLASH_MEAS_CFG_B_ADDR           3500

/// 保护校准系数
#define FLASH_RELAY_COE_A_ADDR          4000
#define FLASH_RELAY_COE_B_ADDR          4500
//--------------------------------------------------------------------------------整点冻结区--------------------------------
#define FLASH_HOUR_FREOZEN_A_ADDR       (288    * EXTFLASH_PAGE_SIZE)
#define FLASH_HOUR_FREOZEN_B_ADDR       (289    * EXTFLASH_PAGE_SIZE)

//--------------------------------------------------------------------------------日冻结区--------------------------------
#define FLASH_DAILY_FREOZEN_A_ADDR      (292    * EXTFLASH_PAGE_SIZE)   // 2个扇区
#define FLASH_DAILY_FREOZEN_B_ADDR      (294    * EXTFLASH_PAGE_SIZE)   // 2个扇区

//--------------------------------------------------------------------------------电能量圈数区--------------------------------
#define FLASH_ENERGY_CIRCLE_A_ADDR      (296    * EXTFLASH_PAGE_SIZE)
#define FLASH_ENERGY_CIRCLE_B_ADDR      (297    * EXTFLASH_PAGE_SIZE)

//--------------------------------------------------------------------------------录波区--------------------------------
#define RECORD_WAVE_DETAIL_ADDR         (320    * EXTFLASH_PAGE_SIZE)
#define RECORD_WAVE_START_ADDR          (321    * EXTFLASH_PAGE_SIZE)


#endif /* APPLICATIONS_USER_EX_FLASH_MGMT_H_ */
