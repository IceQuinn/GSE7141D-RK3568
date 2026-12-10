/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-17     IP155       the first version
 */
#ifndef APPLICATIONS_CTU_CFG_EEP_MGMT_H_
#define APPLICATIONS_CTU_CFG_EEP_MGMT_H_

#include <stdint.h>


/* 参数分区 */
#define EEP_CTU_ADDR_A         1000
#define EEP_CTU_MAX            (500)
#define EEP_CTU_ADDR_B         1500

/* 保护定值 */
#define EEP_RELAY_ADDR_A         2000
#define EEP_RELAY_MAX            (500)
#define EEP_RELAY_ADDR_B         2500

// 电度量保存，不与配置混在一起
#define EEPADDR_POWER_ENERGY        (1280)
#define MAX_POWERENERGY_RCD_SIZE    (262)
#define EEPADDR_POWER_ENERGY_2      (EEPADDR_POWER_ENERGY + MAX_POWERENERGY_RCD_SIZE)

// 设备编号
#define EEP_DEV_ID              (1804)
#define EEP_DEV_ID_SIZE         (64)
#define EEP_DEV_ID_2            (EEP_DEV_ID + EEP_DEV_ID_SIZE)

int16_t eeprom_init(void);
int32_t read_eeprom(uint32_t eep_addr, void* data, uint32_t data_len);
int32_t write_eeprom(uint32_t eep_addr, void* data, uint32_t data_len);

#endif /* APPLICATIONS_CTU_CFG_EEP_MGMT_H_ */
