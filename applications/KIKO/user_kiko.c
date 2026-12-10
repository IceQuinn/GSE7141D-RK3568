/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-20     IP155       the first version
 */
#include <string.h>
#include <rtdevice.h>


#include "user_kiko.h"
#include "drv_tim.h"
#include "ctu_cfg.h"
#include "event_deal.h"

// #include "drv_TM74HC.h"
#include "drv_tick.h"
#include "sys.h"
#include "drv_tick.h"

// 请根据使用的内核或操作系统决定
#define OS_RTTHREAD         0   // 基于RT-Thread操作系统
#define OS_KEIL_NANO        0   // 基于KEIL库函数版本
#define OS_KEIL_HAL         0   // 基于KEIL HAL库函数版本
#define OS_OPENHARMONY      0   // 基于OpenHarmony操作系统
#define OS_RK3568_RTTHREAD  1   // 基于RK3568 RT-Thread操作系统

#if OS_RK3568_RTTHREAD
#include "hal_base.h"
#endif

void ki_ko_check(void);

static uint32_t *ptr_DO_delay = &ctu_cfg.DO_delay[KO_1];
static uint32_t *yk_DO_delay = &ctu_cfg.yk_do_delay[KO_1];   // 手动开出保持时间
static uint32_t *ptr_DI_delay = &ctu_cfg.DI_delay[KI_1];

static uint16_t DI_delay[KI_MAX] = {0};

uint8_t  KI_Level_Get(uint8_t KI_Idx)
{
    switch (KI_Idx) {
    case KI_1:
        return HAL_GPIO_GetPinLevel(GPIO4, GPIO_PIN_B5);
        // return TM74HC595_Out_GPIO_Get(KO_01);
        break;
    case KI_2:
        return HAL_GPIO_GetPinLevel(GPIO4, GPIO_PIN_B2);
        // return TM74HC595_Out_GPIO_Get(KO_02);
        break;
    case KI_3:
        return HAL_GPIO_GetPinLevel(GPIO3, GPIO_PIN_B4);
        // return TM74HC595_Out_GPIO_Get(KO_03);
        break;
    case KI_4:
        return HAL_GPIO_GetPinLevel(GPIO3, GPIO_PIN_B5);
        // return TM74HC595_Out_GPIO_Get(KO_04);
        break;
    default:
        return 0;
        break;
    }
    return 0;
}


ki_ko_str ki_ko_sta;

void KI_KO_GPIO_Init(void)
{
#if OS_RK3568_RTTHREAD
    // KI1 GPIO4_B5
    HAL_PINCTRL_SetIOMUX(GPIO_BANK4, GPIO_PIN_B5, PIN_CONFIG_MUX_FUNC0);
    HAL_GPIO_SetPinDirection(GPIO4, GPIO_PIN_B5, GPIO_IN);
    // KI2 GPIO4_B2
    HAL_PINCTRL_SetIOMUX(GPIO_BANK4, GPIO_PIN_B2, PIN_CONFIG_MUX_FUNC0);
    HAL_GPIO_SetPinDirection(GPIO4, GPIO_PIN_B2, GPIO_IN);
    // KI3 GPIO3_B4
    HAL_PINCTRL_SetIOMUX(GPIO_BANK3, GPIO_PIN_B4, PIN_CONFIG_MUX_FUNC0);
    HAL_GPIO_SetPinDirection(GPIO3, GPIO_PIN_B4, GPIO_IN);
    // KI4 GPIO3_B5
    HAL_PINCTRL_SetIOMUX(GPIO_BANK3, GPIO_PIN_B5, PIN_CONFIG_MUX_FUNC0);
    HAL_GPIO_SetPinDirection(GPIO3, GPIO_PIN_B5, GPIO_IN);

    // KO1 GPIO3_B2
    HAL_PINCTRL_SetIOMUX(GPIO_BANK3, GPIO_PIN_B2, PIN_CONFIG_MUX_FUNC0);
    HAL_GPIO_SetPinDirection(GPIO3, GPIO_PIN_B2, GPIO_OUT);
    // KO2 GPIO3_C0
    HAL_PINCTRL_SetIOMUX(GPIO_BANK3, GPIO_PIN_C0, PIN_CONFIG_MUX_FUNC0);
    HAL_GPIO_SetPinDirection(GPIO3, GPIO_PIN_C0, GPIO_OUT);
#endif
}

/* 4开入2开出控制管脚初始化 */
int KI_KO_Init(void)
{
    KI_KO_GPIO_Init();

    TIM0_Init(1000);
    TIM0_Restart(ki_ko_check);

    return RT_EOK;
}

DI_typedef ki_table[KI_MAX] = {0};

void ki_check(void) // KI扫描及消抖
{
    memcpy(DI_delay, ptr_DI_delay, sizeof(DI_delay));

    for(int i=KI_1; i<KI_MAX; i++)
    {
        uint8_t level = KI_Level_Get(i);
        // uint8_t level = rt_pin_read(ki_table[i].ki_pin);
        if(level != ki_table[i].ki_sta)
        {
            ki_table[i].ki_filter_cnt++;
            if(ki_table[i].ki_filter_cnt >= DI_delay[i])
            {
                ki_table[i].ki_sta = level;
                ki_table[i].ki_filter_cnt = 0;
                // 确认
                if(level == 0)
                {
                    Send_Event_To_Cache(ETP_KI1+i, EVT_RESET, RT_NULL);
                }
                else
                {
                    Send_Event_To_Cache(ETP_KI1+i, EVT_SET, RT_NULL);
                }
            }
        }
        else
        {
            ki_table[i].ki_filter_cnt = 0;
        }
    }
}



uint16_t getKI(int kiIdx)
{
    if(kiIdx>=KI_1 && kiIdx<KI_MAX)
    {
        return ki_table[kiIdx].ki_sta;
    }
    else
    {
        return 0;
    }
}

void DO_Set(uint8_t DO_Idx, uint8_t Level)
{
    switch (DO_Idx) {
        case 0:
            HAL_GPIO_SetPinLevel(GPIO3, GPIO_PIN_B2, Level);
            // TM74HC595_Out_GPIO_Set(KO_01, Level, 1);
            break;
        case 1:
            HAL_GPIO_SetPinLevel(GPIO3, GPIO_PIN_C0, Level);
            // TM74HC595_Out_GPIO_Set(KO_02, Level, 1);
            break;
        default:
            break;
    }
}

uint8_t DO_Get(uint8_t DO_Idx)
{

    switch (DO_Idx) {
        case 0:
            return HAL_GPIO_GetPinLevel(GPIO3, GPIO_PIN_B2);
            // return TM74HC595_Out_GPIO_Get(KO_01);
            break;
        case 1:
            return HAL_GPIO_GetPinLevel(GPIO3, GPIO_PIN_C0);
            // return TM74HC595_Out_GPIO_Get(KO_02);
            break;
        default:
            return 0;
            break;
    }
    return 0;
}

/* 开出 */
DO_typedef ko_table[KO_MAX] =
{
    {DO_Get, DO_Set, 0},
    {DO_Get, DO_Set, 0},

};



uint16_t getKO(int koIdx)
{
    if(koIdx>=KO_1 && koIdx<=KO_MAX)
    {
        return ko_table[koIdx].ko_sta;
    }
    else
    {
        return 0;
    }
}

uint8_t setKO(int koIdx, uint8_t val)
{
    if(koIdx>=KO_1 && koIdx<KO_MAX)
    {
        //rt_base_t pin = ko_table[koIdx].ko_pin;
        ko_table[koIdx].ko_sta = val ? 1 : 0;
        //if(rt_pin_read(pin) ^ ko_table[koIdx].ko_sta)
        if(ko_table[koIdx].p_DO_Get(koIdx) ^ ko_table[koIdx].ko_sta)
        {
            //rt_pin_write(pin, ko_table[koIdx].ko_sta);
            ko_table[koIdx].p_DO_Set(koIdx, ko_table[koIdx].ko_sta);
            if(ko_table[koIdx].ko_sta)
            {
                Send_Event_To_Cache(ETP_KO1 + koIdx, EVT_SET, RT_NULL);
            }
            else
            {
                Send_Event_To_Cache(ETP_KO1 + koIdx, EVT_RESET, RT_NULL);
            }
        }
        return 1;
    }
    else
    {
        return 0;
    }
}

typedef struct
{
    uint8_t yk_ko_val;              //遥控开出投退
    uint8_t relay_ko_val;           //保护开出投退

    uint8_t ko_start_flg;           //开出启动标志位
    uint16_t ko_start_cnt;          //保持时间记录

    uint8_t yk_ko_start_flg;        //遥控开出启动标志位
    uint8_t relay_ko_start_flg;     //保护开出启动标志位

    uint16_t yk_ko_start_cnt;       //遥控保持时间记录
    uint16_t relay_ko_start_cnt;    //保护保持时间记录
}ko_ctrl_typdedef;
ko_ctrl_typdedef ko_ctrl_struct[KO_MAX] = {0};

/* 遥控控制开出
 * 参数:KO1、KO2等
 *  */
void yk_ko_set(uint8_t yk_ko, uint8_t lv)
{
    for(uint8_t i=KO_1; i<KO_MAX; i++)
    {
        if(i == yk_ko)
        {
            ko_ctrl_struct[i].yk_ko_val = lv;
            break;
        }
    }
}

uint8_t yk_ko_get(uint8_t yk_ko)
{
    for(uint8_t i=KO_1; i<KO_MAX; i++)
    {
        if(i == yk_ko)
        {
            return ko_ctrl_struct[i].yk_ko_val;
        }
    }
    return -1;
}

/* 保护控制开出
 * 参数:KO1、KO2等
 *  */
void relay_ko_set(uint8_t relay_ko, uint8_t val)
{
    for(uint8_t i=KO_1; i<KO_MAX; i++)
    {
        if(i == relay_ko)
        {
            ko_ctrl_struct[i].relay_ko_val = val;
            break;
        }
    }
}

uint8_t ko1_start_flg = 0;      //是否开出标志位
uint8_t ko1_start_cnt = 0;      //
void ko_check(void)
{
    for(uint8_t i=KO_1; i<KO_MAX; i++)
    {
        // 遥控开出判断
        if(ko_ctrl_struct[i].yk_ko_val)
        {
            if(0 == ko_ctrl_struct[i].yk_ko_start_flg)
            {   // 遥控开出标志未置位，则置位，并开始计时
                ko_ctrl_struct[i].yk_ko_start_flg = 1;
                ko_ctrl_struct[i].yk_ko_start_cnt = yk_DO_delay[i];
                ko_ctrl_struct[i].yk_ko_start_cnt--;
            }
            else
            {   // 遥控开出已经置位了，则继续计时，如果计时时间到，则清除开出标志位
                if(0 == ko_ctrl_struct[i].yk_ko_start_cnt)
                {
                    ko_ctrl_struct[i].yk_ko_val = 0;
                    ko_ctrl_struct[i].yk_ko_start_flg = 0;
                }
                else
                {
                    ko_ctrl_struct[i].yk_ko_start_cnt--;
                }
            }
        }
        else
        {
            ko_ctrl_struct[i].yk_ko_start_flg = 0;
            ko_ctrl_struct[i].yk_ko_start_cnt = 0;
        }
        // 保护开出判断
        if (ko_ctrl_struct[i].relay_ko_val)
        {
            if(0 == ko_ctrl_struct[i].relay_ko_start_flg)
            {   // 保护开出标志未置位，则置位，并开始倒计时
                ko_ctrl_struct[i].relay_ko_start_flg = 1;
                ko_ctrl_struct[i].relay_ko_start_cnt = ptr_DO_delay[i];
                ko_ctrl_struct[i].relay_ko_start_cnt--;
            }
            else
            {   // 保护开出标志已置位，则继续计时，计时到0不动，需等保护开出退
                if(0 != ko_ctrl_struct[i].relay_ko_start_cnt)
                {
                    ko_ctrl_struct[i].relay_ko_start_cnt--;
                }
            }
        }
        else
        {   // 保护开出退，如果有计时器则计时，如果计时到0，则可以控开出退了
            if(0 == ko_ctrl_struct[i].relay_ko_start_cnt)
            {
                ko_ctrl_struct[i].relay_ko_start_flg = 0;
            }
            else
            {
                ko_ctrl_struct[i].relay_ko_start_cnt--;
            }
        }
        // 判断开出逻辑，保护开出或遥控开出控合，则合
        if((ko_ctrl_struct[i].yk_ko_start_flg) || (ko_ctrl_struct[i].relay_ko_start_flg))
        {
            if(0 == ko_ctrl_struct[i].ko_start_flg)
            {
                setKO(i, 1);
                ko_ctrl_struct[i].ko_start_flg = 1;
            }
        }
        // 判断开出退逻辑，保护开出和遥控都控分，则分
        if((0 == ko_ctrl_struct[i].yk_ko_start_flg) && (0 == ko_ctrl_struct[i].relay_ko_start_flg))
        {
            if(1 == ko_ctrl_struct[i].ko_start_flg)
            {
                setKO(i, 0);
                ko_ctrl_struct[i].ko_start_flg = 0;
            }
        }
    }
}


uint32_t KIKO_TIM_Buf[1000];
struct HW_Tick_Str HW_Tick_KIKO_TIM_CB = {
        .tick_mode = HW_TICK_CYCLE,
        .tick_buf = KIKO_TIM_Buf,
        .tick_max = countof(KIKO_TIM_Buf),
};

/* 开入检测、开出控制函数接口
 * 根据需求1ms调用一次
 *  */
void ki_ko_check(void)
{
    hardware_tick_detal_cal(&HW_Tick_KIKO_TIM_CB);

    ki_check();
    ko_check();


}


void KIKO_Cmd(int argc, void** argv)
{
    if(argc >= 2){
        if(0 == rt_memcmp("KI", argv[1], 2)){
            rt_kprintf("KI_Get: idx=%d, level=%d\n", 0, getKI(0));
            rt_kprintf("KI_Get: idx=%d, level=%d\n", 1, getKI(1));
        }
        else if(0 == rt_memcmp("KO", argv[1], 2)){
            if(4 == argc){
                uint16_t idx = strtol(argv[2], RT_NULL, 10);
                uint16_t level = strtol(argv[3], RT_NULL, 10);
                rt_kprintf("yk_ko_set: idx=%d, level=%d\n", idx, level);
                yk_ko_set(idx, level);
            }
            else{
                rt_kprintf("KO_Get: idx=%d, level=%d\n", 0, getKO(0));
                rt_kprintf("KO_Get: idx=%d, level=%d\n", 1, getKO(1));
            }

        }
    }
}
MSH_CMD_EXPORT(KIKO_Cmd, KIKO_Cmd);

void KIKO_Show_TickBuf(void)
{
    rt_kprintf("Tick_Buf:\n");
    for(uint32_t i=0; i<1000; i++)
    {
        rt_kprintf("%d\n", HW_Tick_KIKO_TIM_CB.tick_buf[i]);
    }
}
MSH_CMD_EXPORT(KIKO_Show_TickBuf, KIKO_Show_TickBuf);
