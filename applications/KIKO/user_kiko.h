/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-20     IP155       the first version
 */
#ifndef DRIVERS_USER_DRV_USER_KIKO_H_
#define DRIVERS_USER_DRV_USER_KIKO_H_

// #include "drv_common.h"
#include <rtdevice.h>

// #define KI_1_PIN                        GET_PIN(C, 8)
// #define KI_2_PIN                        GET_PIN(C, 9)
//#define KI_3_PIN                        GET_PIN(A, 11)
//#define KI_4_PIN                        GET_PIN(A, 12)



typedef struct
{
    uint16_t ki_filter_cnt;
    uint8_t ki_sta;
}DI_typedef;

// #define KO_1_PIN                        //GET_PIN(C, 6)
// #define KO_2_PIN                        //GET_PIN(C, 7)


typedef struct
{
    uint8_t  (*p_DO_Get)(uint8_t KO_Idx);
    void     (*p_DO_Set)(uint8_t KO_Idx, uint8_t Level);
    uint8_t ko_sta;
}DO_typedef;

typedef struct {
    uint16_t ki1_stat :1;
    uint16_t ki2_stat :1;
    uint16_t ki3_stat :1;
    uint16_t ki4_stat :1;
    uint16_t ko1_stat :1;
    uint16_t ko2_stat :1;
    uint16_t reserve  :10;
}ki_ko_str;
extern ki_ko_str ki_ko_sta;


#define KO_NUM_MAX  (sizeof(ko_sta)/sizeof(KO_STA))

int KI_KO_Init(void);

void yk_ko_set(uint8_t yk_ko, uint8_t lv);
uint8_t yk_ko_get(uint8_t yk_ko);
void relay_ko_set(uint8_t relay_ko, uint8_t val);

uint16_t getKI(int kiIdx);
uint16_t getKO(int koIdx);

#endif /* DRIVERS_USER_DRV_USER_KIKO_H_ */
