/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-10-20     mutou       the first version
 */
#include "harm_calc.h"

#include "meas_data.h"

#include "relay_cfg.h"

#include "kiss_fft_main.h"

#include <math.h>

#include "ctu_cfg.h"

#include "share_memory_cfg.h"



const double Harm_TableGain[] =
{
        1.0,            //直流分量
        1.0,            // 基波
        1.0,            // 2 次谐波
        1.0,            // 3 次谐波
        1.0,            // 4 次谐波
        1.0,            // 5 次谐波
        1.001251564,    // 6 次谐波
        1.001502253,    // 7 次谐波
        1.003260597,    // 8 次谐波
        1.004520342,    // 9 次谐波
        1.005530417,    // 10次谐波
        1.007556675,    // 11次谐波
        1.009336361,    // 12次谐波
        1.010866818,    // 13次谐波
        1.012401924,    // 14次谐波
        1.015486164,    // 15次谐波
        1.011889704,    // 16次谐波
        1.017035342,    // 17次谐波
        1.020929045,    // 18次谐波
        1.020929045,    // 19次谐波
        1.025378108,    // 20次谐波
        1.028806584,    // 21次谐波
        1.030131342,    // 22次谐波
        1.034928849,    // 23次谐波
        1.038961039,    // 24次谐波
        1.03950104 ,    // 25次谐波
        1.041124414,    // 26次谐波
        1.045751634,    // 27次谐波
        1.048492792,    // 28次谐波
        1.058761249,    // 29次谐波
        1.095890411,    // 30次谐波
        1.203007519,    // 31次谐波
};

struct Harm_Meas_Str Harm_Meas[Harm_Chnl_MAX] = {0};
struct Harm_Meas_Str Show_Harm_Meas[Harm_Chnl_MAX] = {0};
vector g_Harm_Vec[Harm_Chnl_MAX][Harm_Cnt_MAX]; // 最新算出来的谐波

struct Harm_Meas_f32_Str Harm_Meas_f32 = {0};
struct Harm_Meas_f32_Str Show_Harm_Meas_f32 = {0};

// 浮点型谐波
vector_f32 g_Harm_Vec_f32[Harm_Chnl_MAX][Harm_Cnt_MAX]; // 最新算出来的谐波
#define ZD_U_HRMS_F          10.0  // 1.0V
#define ZD_I_HRMS_F          5.0    // 0.005A
#define ZD_HR_MIN            40    // 0.40%

/* 计算谐波含有率 */
void Harm_meas_Calc(void)
{
    uint32_t tmp_ct = 0;
    if(1 == ctu_cfg.show_ctrl){
        tmp_ct = relay_cfg.ct_primary_side/relay_cfg.ct_secondary_side;
    }
    else {
        tmp_ct = 1;
    }
    float Temp_Hram_val_f;   // 含有率
//    uint32_t Temp_Rms_Val = 0;  // 谐波有效值
    float Temp_Rms_Val_f = 0;// 浮点型谐波有效值
    double  Temp_THRms_Val = 0; // 谐波总有效值
    double  Temp_THRms_O_Val = 0;  // 奇次谐波有效值
    double  Temp_THRms_E_Val = 0;  // 偶次谐波有效值
    double  Temp_KRMS_Val = 0;     // k因子各次有效值平方

    for(uint8_t i=Harm_Ua; i<=Harm_In; i++)
    {
        Temp_Hram_val_f = 0;
//        Temp_Rms_Val = 0;
        Temp_Rms_Val_f = 0;
        Temp_THRms_Val = 0;
        Temp_THRms_O_Val = 0;
        Temp_THRms_E_Val = 0;
        Temp_KRMS_Val = 0;
//        if(g_Harm_Vec_f32[i][1].Amp < Harm_Meas[i].ZD_RMS)
        if(g_Harm_Vec_f32[i][1].Amp_f < Harm_Meas[i].ZD_RMS)
        {
            // 基波有效值小于门槛值，谐波畸变率、谐波有效值、总谐波畸变率、奇次谐波畸变率、偶次谐波畸变率清零
            rt_memset(&Harm_Meas[i].HR[Harm_01], 0, (Harm_Cnt_MAX - Harm_01)*sizeof(uint16_t)); // 清空谐波畸变率值
            rt_memset(&Harm_Meas[i].HV[Harm_01], 0, (Harm_Cnt_MAX - Harm_01)*sizeof(uint32_t)); // 清空谐波有效值值
            rt_memset(&Harm_Meas[i].HV_f[Harm_01], 0, (Harm_Cnt_MAX - Harm_01)*sizeof(float)); // 清空谐波有效值值
            Harm_Meas[i].THD = 0;
            Harm_Meas[i].OHD = 0;
            Harm_Meas[i].EHD = 0;
            Harm_Meas[i].K_Factor = 10;
        }
        else
        {
            for(uint8_t j=2; j<32; j++)
            {
//                if(g_Harm_Vec_f32[i][j].Amp_f < Harm_Meas[i].ZD_RMS)
//                {
//                    g_Harm_Vec_f32[i][j].Amp_f = 0;
//                    Temp_Hram_val = 0;
//                    Temp_Rms_Val = 0;
//                    Temp_Rms_Val_f = 0;
//                }
//                else
                {
                    Temp_Hram_val_f   = g_Harm_Vec_f32[i][j].Amp_f*10000/g_Harm_Vec_f32[i][1].Amp_f;//计算畸变率
//                    Temp_Rms_Val    = 1.0 * g_Harm_Vec_f32[i][j].Amp_f/g_Harm_Vec_f32[i][1].Amp_f * Harm_Meas[i].HV[1];    // 计算有效值，有效值=畸变率*基波有效值
                    Temp_Rms_Val_f    = g_Harm_Vec_f32[i][j].Amp_f;
                }
                if((g_Harm_Vec_f32[i][j].Amp_f < Harm_Meas[i].ZD_RMS) || (Temp_Hram_val_f < Harm_Meas[i].ZD_HR)){
                    Temp_Hram_val_f = 0;
                    // Temp_Rms_Val = 0;
                    Temp_Rms_Val_f = 0;
                }
                // 仅保存前6通道谐波数据
                if(i < Harm_In){
                    Harm_Meas_f32.HR[i][j-2] = Temp_Hram_val_f; // 保存畸变率
                    if((Harm_Ia <=i) && (i <= Harm_Ic)){
                        Harm_Meas_f32.HV[i][j-2] = Temp_Rms_Val_f* tmp_ct; // 保存有效值
                    }
                    else{
                        Harm_Meas_f32.HV[i][j-2] = Temp_Rms_Val_f; // 保存有效值
                    }
                }

                Harm_Meas[i].HR[j] = Temp_Hram_val_f; // 保存畸变率
                if((Harm_Ia <=i) && (i <= Harm_Ic)){
                    Harm_Meas[i].HV[j] = Temp_Rms_Val_f* tmp_ct;  // 保存有效值
                }
                else{
                    Harm_Meas[i].HV[j] = Temp_Rms_Val_f;  // 保存有效值
                }
                Harm_Meas[i].HV_f[j] = Temp_Rms_Val_f;  // 保存浮点型有效值
                if(0 == j%2)
                {
                    // 偶次谐波累计
                    Temp_THRms_E_Val += (Temp_Rms_Val_f * Temp_Rms_Val_f);
                }
                else
                {
                    // 奇次谐波累计
                    Temp_THRms_O_Val += (Temp_Rms_Val_f * Temp_Rms_Val_f);
                }

                // 计算谐波总有效值
                Temp_THRms_Val += (Temp_Rms_Val_f * Temp_Rms_Val_f);
                // 计算K因子
                Temp_KRMS_Val += (Temp_Rms_Val_f * Temp_Rms_Val_f) * (j * j);

            }
            if(i < Harm_In){
                Harm_Meas_f32.THD[i] = sqrt(Temp_THRms_Val) * 10000 / g_Harm_Vec_f32[i][1].Amp_f;; // 保存畸变率
                Harm_Meas_f32.OHD[i] = sqrt(Temp_THRms_O_Val) * 10000 / g_Harm_Vec_f32[i][1].Amp_f; // 保存奇次谐波有效值
                Harm_Meas_f32.EHD[i] = sqrt(Temp_THRms_E_Val) * 10000 / g_Harm_Vec_f32[i][1].Amp_f; // 保存偶次谐波有效值
            }
            if((i >= Harm_Ia) && (i <= Harm_Ic)){
                Harm_Meas_f32.K_Factor[i-Harm_Ia] = 10+(Temp_KRMS_Val * 10)/(g_Harm_Vec_f32[i][1].Amp_f * g_Harm_Vec_f32[i][1].Amp_f); // 保存K因子
            }
            // 计算总谐波畸变率=谐波总有效值/基波有效值
            Harm_Meas[i].THD = sqrt(Temp_THRms_Val) * 10000 / g_Harm_Vec_f32[i][1].Amp_f;

            // 计算奇次谐波畸变率=奇次谐波有效值/基波有效值
            Harm_Meas[i].OHD = sqrt(Temp_THRms_O_Val) * 10000 / g_Harm_Vec_f32[i][1].Amp_f;

            // 计算偶次谐波畸变率=偶次谐波有效值/基波有效值
            Harm_Meas[i].EHD = sqrt(Temp_THRms_E_Val) * 10000 / g_Harm_Vec_f32[i][1].Amp_f;

            // 计算K因子
            Harm_Meas[i].K_Factor = 10+(Temp_KRMS_Val * 10)/(g_Harm_Vec_f32[i][1].Amp_f * g_Harm_Vec_f32[i][1].Amp_f);
        }
    }
}


struct harm_Calibration_str
{
    uint32_t un_Calibration_value;
    uint32_t in_Calibration_value;
    uint32_t ir_Calibration_value;

    uint32_t relay_Calibration_flg;
};
struct harm_Calibration_str harm_Calibration;

void wait_harm_calibration(uint32_t u_val,uint32_t i_val, uint32_t ir_val)
{
    harm_Calibration.un_Calibration_value = u_val;
    harm_Calibration.in_Calibration_value = i_val;
    harm_Calibration.ir_Calibration_value = ir_val;

    harm_Calibration.relay_Calibration_flg = 1;

//    while(harm_Calibration.relay_Calibration_flg)
//    {
//        rt_thread_mdelay(20);
//    }
}

void Harm_Sample_calc(void)
{
    float coe = 1;
    for(uint8_t i=0; i<Harm_Chnl_MAX; i++)
    {
        if(1 != harm_Calibration.relay_Calibration_flg){
            coe = relay_coe.relay_cali_coe[i];
        }
//        butterfly_one_channel(&g_sample_buf[i][g_sample_idx+SAMPLE_BUFF_SIMPLE_LEN -SAMPLE_POINT_PER_PERIOD], &g_Harm_Vec[i][0], 1.0, Harm_TableGain);
        dsp_fft(&g_sample_buf[i][g_sample_idx+SAMPLE_BUFF_SIMPLE_LEN -SAMPLE_POINT_PER_PERIOD], &g_Harm_Vec_f32[i][0], coe, Harm_TableGain);
    }

    if(1 == harm_Calibration.relay_Calibration_flg)
    {
        relay_coe.relay_cali_coe[CHNL_Ua] = 1.0 * harm_Calibration.un_Calibration_value/g_Harm_Vec_f32[Harm_Ua][Harm_01].Amp_f;
        relay_coe.relay_cali_coe[CHNL_Ub] = 1.0 * harm_Calibration.un_Calibration_value/g_Harm_Vec_f32[Harm_Ub][Harm_01].Amp_f;
        relay_coe.relay_cali_coe[CHNL_Uc] = 1.0 * harm_Calibration.un_Calibration_value/g_Harm_Vec_f32[Harm_Uc][Harm_01].Amp_f;
        relay_coe.relay_cali_coe[CHNL_Ia] = 1.0 * harm_Calibration.in_Calibration_value/g_Harm_Vec_f32[Harm_Ia][Harm_01].Amp_f;
        relay_coe.relay_cali_coe[CHNL_Ib] = 1.0 * harm_Calibration.in_Calibration_value/g_Harm_Vec_f32[Harm_Ib][Harm_01].Amp_f;
        relay_coe.relay_cali_coe[CHNL_Ic] = 1.0 * harm_Calibration.in_Calibration_value/g_Harm_Vec_f32[Harm_Ic][Harm_01].Amp_f;
        relay_coe.relay_cali_coe[CHNL_In] = 1.0 * harm_Calibration.ir_Calibration_value/g_Harm_Vec_f32[Harm_In][Harm_01].Amp_f;

//        if(abs(relay_coe.relay_cali_coe[CHNL_Ua]) >= COE_MAX || abs(relay_coe.relay_cali_coe[CHNL_Ua]) <= 1/COE_MAX)
//            relay_coe.relay_cali_coe[CHNL_Ua] = 26.1956806;
//        if(abs(relay_coe.relay_cali_coe[CHNL_Ub]) >= COE_MAX || abs(relay_coe.relay_cali_coe[CHNL_Ub]) <= 1/COE_MAX)
//            relay_coe.relay_cali_coe[CHNL_Ub] = 26.2200069;
//        if(abs(relay_coe.relay_cali_coe[CHNL_Uc]) >= COE_MAX || abs(relay_coe.relay_cali_coe[CHNL_Uc]) <= 1/COE_MAX)
//            relay_coe.relay_cali_coe[CHNL_Uc] = 26.2797546;
//        if(abs(relay_coe.relay_cali_coe[CHNL_Ia]) >= COE_MAX || abs(relay_coe.relay_cali_coe[CHNL_Ia]) <= 1/COE_MAX)
//            relay_coe.relay_cali_coe[CHNL_Ia] = 1.8964361;
//        if(abs(relay_coe.relay_cali_coe[CHNL_Ib]) >= COE_MAX || abs(relay_coe.relay_cali_coe[CHNL_Ib]) <= 1/COE_MAX)
//            relay_coe.relay_cali_coe[CHNL_Ib] = 1.90650594;
//        if(abs(relay_coe.relay_cali_coe[CHNL_Ic]) >= COE_MAX || abs(relay_coe.relay_cali_coe[CHNL_Ic]) <= 1/COE_MAX)
//            relay_coe.relay_cali_coe[CHNL_Ic] = 1.89638412;
//        if(abs(relay_coe.relay_cali_coe[CHNL_In]) >= COE_MAX || abs(relay_coe.relay_cali_coe[CHNL_In]) <= 1/COE_MAX)
//            relay_coe.relay_cali_coe[CHNL_In] = 14.3227997;
        relay_coe_save();
        harm_Calibration.relay_Calibration_flg = 0;
    }

    // 基波启动阈值
    Harm_Meas[Harm_Ua].ZD_RMS = ZD_U_HRMS_F;
    Harm_Meas[Harm_Ub].ZD_RMS = ZD_U_HRMS_F;
    Harm_Meas[Harm_Uc].ZD_RMS = ZD_U_HRMS_F;
    Harm_Meas[Harm_Ia].ZD_RMS = ZD_I_HRMS_F;
    Harm_Meas[Harm_Ib].ZD_RMS = ZD_I_HRMS_F;
    Harm_Meas[Harm_Ic].ZD_RMS = ZD_I_HRMS_F;
    // 谐波含有率 零漂
    for(uint16_t i = Harm_Ua; i< Harm_Chnl_MAX; i++){
        Harm_Meas[i].ZD_HR = ZD_HR_MIN;
    }

    Harm_meas_Calc();

    rt_memcpy(&Show_Harm_Meas, &Harm_Meas, sizeof(Show_Harm_Meas));
    rt_memcpy(&Show_Harm_Meas_f32, &Harm_Meas_f32, sizeof(Show_Harm_Meas_f32)); 



}
