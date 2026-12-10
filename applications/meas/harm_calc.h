/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-10-20     mutou       the first version
 */
#ifndef APPLICATIONS_MEAS_HARM_CALC_H_
#define APPLICATIONS_MEAS_HARM_CALC_H_

// #include <drv_common.h>
#include "rtdevice.h"
// #include "bufferfly_algorithm.h"
// #include "dsp_fft.h"

#include "user_math.h"



enum Harm_Chnl
{
    Harm_Ua,    Harm_Ub,    Harm_Uc,
    Harm_Ia,    Harm_Ib,    Harm_Ic,
    Harm_In,
    Harm_Chnl_MAX,
};

enum Harm_Cnt
{
    Harm_00, Harm_01, Harm_02, Harm_03, Harm_04, Harm_05, Harm_06, Harm_07,
    Harm_08, Harm_09, Harm_10, Harm_11, Harm_12, Harm_13, Harm_14, Harm_15,
    Harm_16, Harm_17, Harm_18, Harm_19, Harm_20, Harm_21, Harm_22, Harm_23,
    Harm_24, Harm_25, Harm_26, Harm_27, Harm_28, Harm_29, Harm_30, Harm_31,
//    Harm_32, Harm_33, Harm_34, Harm_35, Harm_36, Harm_37, Harm_38, Harm_39,
//    Harm_40, Harm_41, Harm_42, Harm_43, Harm_44, Harm_45, Harm_46, Harm_47,
//    Harm_48, Harm_49, Harm_50, Harm_51, Harm_52, Harm_53, Harm_54, Harm_55,
//    Harm_56, Harm_57, Harm_58, Harm_59, Harm_60, Harm_61, Harm_62, Harm_63,
    Harm_Cnt_MAX,
};

struct Harm_Meas_Str
{
    uint16_t HR[Harm_Cnt_MAX];        // 谐波含有率

    uint32_t HV[Harm_Cnt_MAX];        // 谐波有效值
    float    HV_f[Harm_Cnt_MAX];     // 浮点型谐波有效值

    uint16_t THD;          // 总谐波畸变率

    uint16_t OHD;          // 奇次谐波畸变率
    uint16_t EHD;          // 偶次谐波畸变率

    uint16_t K_Factor;      // K因子

    uint16_t ZD_RMS;        // 基波启动阈值
    uint16_t ZD_HRMS;       // 谐波启动阈值

    uint16_t ZD_HR;         // 谐波含有量阈值

};



struct Harm_Meas_f32_Str
{
    float HR[6][Harm_Cnt_MAX - 2];        // A相电压谐波含有率

    float HV[6][Harm_Cnt_MAX - 2];        // A相电压谐波有效值

    float THD[6];          // 总谐波畸变率

    float OHD[6];          // 奇次谐波畸变率
    float EHD[6];          // 偶次谐波畸变率

    float K_Factor[3];      // K因子
};

extern struct Harm_Meas_f32_Str Show_Harm_Meas_f32;


extern struct Harm_Meas_Str Show_Harm_Meas[Harm_Chnl_MAX];
extern vector g_Harm_Vec[Harm_Chnl_MAX][Harm_Cnt_MAX];

extern vector_f32 g_Harm_Vec_f32[Harm_Chnl_MAX][Harm_Cnt_MAX]; // 最新算出来的浮点谐波

void Harm_Sample_calc(void);

void wait_harm_calibration(uint32_t u_val,uint32_t i_val, uint32_t ir_val);

#endif /* APPLICATIONS_MEAS_HARM_CALC_H_ */
