/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-25     mutou       the first version
 */
#include "meas_data.h"
#include "HT7032L_drv.h"
#include <rtthread.h>
#include <stdio.h>

#include "meas_energy.h"
#include "drv_tick.h"
#include "user_math.h"
#include "HT7032L_cfg.h"
#include <stdlib.h>
#include "relay_cfg.h"
#include "measurement.h"
#include "logic_func.h"
#include "ctu_cfg.h"

#include "share_memory_cfg.h"

int32_t HT7032L_Reg[HT7032L_REG_MAX] = {0};

struct Meas_Val_Str Meas_Val;
struct Meas_Val_Str g_Show_Meas_Val;
struct Meas_Float_Val_Str g_ShowMeas_Float_Val;


uint16_t g_sample_idx = 0;
int32_t g_sample_buf[CHNL_MAX][SAMPLE_BUFF_LEN];

////GSE8615一次侧互感器变比，参数从显示屏配置中获得
uint32_t g_PCT_N = 2;
uint32_t g_CT_IR = 0;


uint32_t I_PhaseAngle_Flg = 0;
void I_PhaseAngle_Cail(void)
{
    I_PhaseAngle_Flg = 1;
}


#define ZD_UPABC_RMS    10      //相电压零漂阈值:1.0V
#define ZD_ULABC_RMS    50      //线电压零漂阈值:5.0V

#define ZD_PQS          1000    //功率零漂处理，小于1.000W

#define ZD_IABC_RMS     10     //A相电流零漂阈值:10mA
#define ZD_INC          10     //剩余电流零漂阈值

#define ZD_IABC_RRMS    20     //基波电流阈值

#define ZD_ADC_RRMS     2000     //采样基波值

#define XB_ADC_RRMS     50      //采样谐波下限阈值

//零漂电流处理函数
//当零漂值小于某个值时，做0处理
void set_start_power(uint32_t CT_Val)
{
    uint8_t u_to_zero = RT_FALSE;
    uint8_t i_to_zero = RT_FALSE;
//相电压值为0的情况
    if (Meas_Val.All_RMS_Ua < ZD_UPABC_RMS) {
        Meas_Val.YUa = 0;
        Meas_Val.All_RMS_Ua = 0;
        Meas_Val.All_Power_Pa = 0;
        Meas_Val.All_Power_Qa = 0;
        Meas_Val.All_Power_Sa = 0;
        Meas_Val.All_PFa = 0;
    }
    if (Meas_Val.All_RMS_Ub < ZD_UPABC_RMS) {
        Meas_Val.YUb = 0;
        Meas_Val.All_RMS_Ub = 0;
        Meas_Val.All_Power_Pb = 0;
        Meas_Val.All_Power_Qb = 0;
        Meas_Val.All_Power_Sb = 0;
        Meas_Val.All_PFb = 0;
    }
    if (Meas_Val.All_RMS_Uc < ZD_UPABC_RMS) {
        Meas_Val.YUc = 0;
        Meas_Val.All_RMS_Uc = 0;
        Meas_Val.All_Power_Pc = 0;
        Meas_Val.All_Power_Qc = 0;
        Meas_Val.All_Power_Sc = 0;
        Meas_Val.All_PFc = 0;
    }
    if (Meas_Val.RMS_Ut < ZD_UPABC_RMS) {
            Meas_Val.RMS_Ut = 0;
    }




    if ((0 == Meas_Val.All_RMS_Ua) && (0 == Meas_Val.All_RMS_Ub) && (0 == Meas_Val.All_RMS_Uc)) {
        u_to_zero = RT_TRUE;
        Meas_Val.YUaUb     = 0;
        Meas_Val.YUbUc     = 0;
        Meas_Val.YUcUa     = 0;
        Meas_Val.FreqU = 0;
        Meas_Val.RMS_Ut = 0;
        Meas_Val.All_Power_PtP = 0;
        Meas_Val.All_Power_QtP = 0;
        Meas_Val.All_Power_St = 0;
        Meas_Val.All_PFt = 0;
    }
//线电压为0情况
    if (Meas_Val.RMS_UAB < ZD_ULABC_RMS) {
        Meas_Val.RMS_UAB = 0;
    }
    if (Meas_Val.RMS_UBC < ZD_ULABC_RMS) {
        Meas_Val.RMS_UBC = 0;
    }
    if (Meas_Val.RMS_UCA < ZD_ULABC_RMS) {
        Meas_Val.RMS_UCA = 0;
    }

//电流一次侧、二次侧零漂处理
    if ((Meas_Val.All_RMS_Ia        < ZD_IABC_RMS)  || (Meas_Val.Fund_RMS_Ia        < ZD_IABC_RMS) ||
        (Meas_Val.All_RMS_Ia/CT_Val < ZD_IABC_RMS)  || (Meas_Val.Fund_RMS_Ia/CT_Val < ZD_IABC_RMS)) {
        Meas_Val.YIa = 0;
        Meas_Val.All_RMS_Ia = 0;
        Meas_Val.Fund_RMS_Ia = 0;
        Meas_Val.All_Power_Pa = 0;
        Meas_Val.All_Power_Qa = 0;
        Meas_Val.All_Power_Sa = 0;
        Meas_Val.All_PFa = 0;
    }
    if ((Meas_Val.All_RMS_Ib        < ZD_IABC_RMS) || (Meas_Val.Fund_RMS_Ib         < ZD_IABC_RMS) ||
        (Meas_Val.All_RMS_Ib/CT_Val < ZD_IABC_RMS) || (Meas_Val.Fund_RMS_Ib/CT_Val  < ZD_IABC_RMS)) {
        Meas_Val.YIb = 0;
        Meas_Val.All_RMS_Ib = 0;
        Meas_Val.Fund_RMS_Ib = 0;
        Meas_Val.All_Power_Pb = 0;
        Meas_Val.All_Power_Qb = 0;
        Meas_Val.All_Power_Sb = 0;
        Meas_Val.All_PFb = 0;
    }
    if ((Meas_Val.All_RMS_Ic        < ZD_IABC_RMS) || (Meas_Val.Fund_RMS_Ic         < ZD_IABC_RMS) ||
        (Meas_Val.All_RMS_Ic/CT_Val < ZD_IABC_RMS) || (Meas_Val.Fund_RMS_Ic/CT_Val  < ZD_IABC_RMS)) {
        Meas_Val.YIc = 0;
        Meas_Val.All_RMS_Ic = 0;
        Meas_Val.Fund_RMS_Ic = 0;
        Meas_Val.All_Power_Pc = 0;
        Meas_Val.All_Power_Qc = 0;
        Meas_Val.All_Power_Sc = 0;
        Meas_Val.All_PFc = 0;
    }

    if (Meas_Val.RMS_It < ZD_UPABC_RMS) {
        Meas_Val.RMS_It = 0;
    }
    if ((0 == Meas_Val.All_RMS_Ia) && (0 == Meas_Val.All_RMS_Ib) && (0 == Meas_Val.All_RMS_Ic)) {
        i_to_zero = RT_TRUE;
        Meas_Val.RMS_It = 0;
        Meas_Val.All_Power_PtP = 0;
        Meas_Val.All_Power_QtP = 0;
        Meas_Val.All_Power_St = 0;
        Meas_Val.All_PFt = 0;
    }
//剩余电流为0
    if(Meas_Val.YIn < ZD_INC){
        Meas_Val.YIn = 0;
    }
//电压电流均为0
    if((u_to_zero == RT_TRUE) && (i_to_zero == RT_TRUE)){
        Meas_Val.FreqU = 0;
        Meas_Val.YUaUb     = 0;
        Meas_Val.YUbUc     = 0;
        Meas_Val.YUcUa     = 0;
        Meas_Val.YUaIa     = 0;
        Meas_Val.YUbIb     = 0;
        Meas_Val.YUcIc     = 0;
    }
//    if(reg[R_LINE_IA_RRMS] < ZD_IABC_RRMS){
//        Meas_Val.ia_rrms = 0;
//    }
//    if(reg[R_LINE_IB_RRMS] < ZD_IABC_RRMS){
//        Meas_Val.ib_rrms = 0;
//    }
//    if(reg[R_LINE_IC_RRMS] < ZD_IABC_RRMS){
//        Meas_Val.ic_rrms = 0;
//    }

    if((abs(Meas_Val.All_Power_Pa)  < ZD_UPABC_RMS)  || P90_Power.P90_AllEPa)    Meas_Val.All_Power_Pa = 0;
    if((abs(Meas_Val.All_Power_Pb)  < ZD_UPABC_RMS)  || P90_Power.P90_AllEPb)    Meas_Val.All_Power_Pb = 0;
    if((abs(Meas_Val.All_Power_Pc)  < ZD_UPABC_RMS)  || P90_Power.P90_AllEPc)    Meas_Val.All_Power_Pc = 0;
    if((abs(Meas_Val.All_Power_PtP) < ZD_UPABC_RMS)  || P90_Power.P90_AllEPt)    Meas_Val.All_Power_PtP = 0;

    if((abs(Meas_Val.All_Power_Qa)  < ZD_UPABC_RMS) || P90_Power.P90_AllEQa)    Meas_Val.All_Power_Qa = 0;
    if((abs(Meas_Val.All_Power_Qb)  < ZD_UPABC_RMS) || P90_Power.P90_AllEQb)    Meas_Val.All_Power_Qb = 0;
    if((abs(Meas_Val.All_Power_Qc)  < ZD_UPABC_RMS) || P90_Power.P90_AllEQc)    Meas_Val.All_Power_Qc = 0;
    if((abs(Meas_Val.All_Power_QtP) < ZD_UPABC_RMS) || P90_Power.P90_AllEQt)   Meas_Val.All_Power_QtP = 0;

//    if(abs(Meas_Val.All_Power_Pa)  < ZD_UPABC_RMS)    Meas_Val.All_Power_Pa = 0;
//    if(abs(Meas_Val.All_Power_Pb)  < ZD_UPABC_RMS)    Meas_Val.All_Power_Pb = 0;
//    if(abs(Meas_Val.All_Power_Pc)  < ZD_UPABC_RMS)    Meas_Val.All_Power_Pc = 0;
//    if(abs(Meas_Val.All_Power_PtP) < ZD_UPABC_RMS)    Meas_Val.All_Power_PtP = 0;
//
//    if(abs(Meas_Val.All_Power_Qa)  < ZD_UPABC_RMS)    Meas_Val.All_Power_Qa = 0;
//    if(abs(Meas_Val.All_Power_Qb)  < ZD_UPABC_RMS)    Meas_Val.All_Power_Qb = 0;
//    if(abs(Meas_Val.All_Power_Qc)  < ZD_UPABC_RMS)    Meas_Val.All_Power_Qc = 0;
//    if(abs(Meas_Val.All_Power_QtP) < ZD_UPABC_RMS)   Meas_Val.All_Power_QtP = 0;

    if(Meas_Val.All_Power_Sa < ZD_UPABC_RMS)    Meas_Val.All_Power_Sa = 0;
    if(Meas_Val.All_Power_Sb < ZD_UPABC_RMS)    Meas_Val.All_Power_Sb = 0;
    if(Meas_Val.All_Power_Sc < ZD_UPABC_RMS)    Meas_Val.All_Power_Sc = 0;
    if(Meas_Val.All_Power_St < ZD_UPABC_RMS)    Meas_Val.All_Power_St = 0;

    //功率零漂
    if((Meas_Val.All_Power_Qa == 0) && (Meas_Val.All_Power_Qb == 0) && (Meas_Val.All_Power_Qc == 0))
    {
        Meas_Val.All_Power_QtP = 0;
    }
    if((Meas_Val.All_Power_Pa == 0) && (Meas_Val.All_Power_Pb == 0) && (Meas_Val.All_Power_Pc == 0))
    {
        Meas_Val.All_Power_PtP = 0;
    }
    if((Meas_Val.All_Power_Sa == 0) && (Meas_Val.All_Power_Sb == 0) && (Meas_Val.All_Power_Sc == 0))
    {
        Meas_Val.All_Power_St = 0;
    }
    if((Meas_Val.All_PFa == 0) && (Meas_Val.All_PFb == 0) && (Meas_Val.All_PFc == 0))
    {
        Meas_Val.All_PFt = 0;
    }

    if (Meas_Val.Fund_RMS_Ua < ZD_UPABC_RMS)
    {
        Meas_Val.Fund_RMS_Ua = 0;
    }
    if (Meas_Val.Fund_RMS_Ub < ZD_UPABC_RMS)
    {
        Meas_Val.Fund_RMS_Ub = 0;
    }
    if (Meas_Val.Fund_RMS_Uc < ZD_UPABC_RMS)
    {
        Meas_Val.Fund_RMS_Uc = 0;
    }

    if (Meas_Val.Fund_RMS_Ia < ZD_UPABC_RMS)
    {
        Meas_Val.Fund_RMS_Ia = 0;
    }
    if (Meas_Val.Fund_RMS_Ib < ZD_UPABC_RMS)
    {
        Meas_Val.Fund_RMS_Ib = 0;
    }
    if (Meas_Val.Fund_RMS_Ic < ZD_UPABC_RMS)
    {
        Meas_Val.Fund_RMS_Ic = 0;
    }
}

float cnt_id = 1;

void meas_deal_float_loop(void)
{
    float float_val = 234.56f;
    cnt_id += 0.1f;
    g_ShowMeas_Float_Val.Device_ID = cnt_id;

    uint32_t tmp_ct = 1;

    if(1 == ctu_cfg.show_ctrl){
        tmp_ct = 1;
    }
    else {
        tmp_ct = g_PCT_N;
    }
#if 0
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Device_ID]]     = cnt_id;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_Pa]]   = 1.0 * g_Show_Meas_Val.All_Power_Pa / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_Pb]]   = 1.0 * g_Show_Meas_Val.All_Power_Pb / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_Pc]]   = 1.0 * g_Show_Meas_Val.All_Power_Pc / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_PtP]]  = 1.0 * g_Show_Meas_Val.All_Power_PtP / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_PtN]]  = 1.0 * g_Show_Meas_Val.All_Power_PtN / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_Qa]]   = 1.0 * g_Show_Meas_Val.All_Power_Qa / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_Qb]]   = 1.0 * g_Show_Meas_Val.All_Power_Qb / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_Qc]]   = 1.0 * g_Show_Meas_Val.All_Power_Qc / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_QP]]   = 1.0 * g_Show_Meas_Val.All_Power_QtP / tmp_ct; 
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_QN]]   = 1.0 * g_Show_Meas_Val.All_Power_QtN / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_Sa]]   = 1.0 * g_Show_Meas_Val.All_Power_Sa / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_Sb]]   = 1.0 * g_Show_Meas_Val.All_Power_Sb / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_Sc]]   = 1.0 * g_Show_Meas_Val.All_Power_Sc / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_Power_St]]   = 1.0 * g_Show_Meas_Val.All_Power_St / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_RMS_Ua]]     = 0.1 * g_Show_Meas_Val.All_RMS_Ua;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_RMS_Ub]]     = 0.1 * g_Show_Meas_Val.All_RMS_Ub;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_RMS_Uc]]     = 0.1 * g_Show_Meas_Val.All_RMS_Uc;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_RMS_Ia]]     = 0.001 * g_Show_Meas_Val.All_RMS_Ia / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_RMS_Ib]]     = 0.001 * g_Show_Meas_Val.All_RMS_Ib / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_RMS_Ic]]     = 0.001 * g_Show_Meas_Val.All_RMS_Ic / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_RMS_In]]     = 0.001 * g_Show_Meas_Val.All_RMS_In / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[RMS_Ut]]         = 0.1 * g_Show_Meas_Val.RMS_Ut;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[RMS_It]]         = 0.001 * g_Show_Meas_Val.RMS_It / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[RMS_UAB]]        = 0.1 * g_Show_Meas_Val.RMS_UAB;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[RMS_UBC]]        = 0.1 * g_Show_Meas_Val.RMS_UBC;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[RMS_UCA]]        = 0.1 * g_Show_Meas_Val.RMS_UCA;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[FreqUa]]         = 0.01 * g_Show_Meas_Val.FreqUa;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[FreqUb]]         = 0.01 * g_Show_Meas_Val.FreqUb;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[FreqUc]]         = 0.01 * g_Show_Meas_Val.FreqUc;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[FreqU]]          = 0.01 * g_Show_Meas_Val.FreqU;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_PFa]]        = 0.001 * g_Show_Meas_Val.All_PFa;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_PFb]]        = 0.001 * g_Show_Meas_Val.All_PFb;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_PFc]]        = 0.001 * g_Show_Meas_Val.All_PFc;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_PFt]]        = 0.001 * g_Show_Meas_Val.All_PFt;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUa]]            = 0.1 * g_Show_Meas_Val.YUa;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUb]]            = 0.1 * g_Show_Meas_Val.YUb;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUc]]            = 0.1 * g_Show_Meas_Val.YUc;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YIa]]            = 0.1 * g_Show_Meas_Val.YIa;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YIb]]            = 0.1 * g_Show_Meas_Val.YIb;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YIc]]            = 0.1 * g_Show_Meas_Val.YIc;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YIn]]            = 0.1 * g_Show_Meas_Val.YIn;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_EnergyPos_Pa]]   = 0.01 * g_Show_Meas_Val.All_EnergyPos_Pa / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_EnergyPos_Pb]]   = 0.01 * g_Show_Meas_Val.All_EnergyPos_Pb / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_EnergyPos_Pc]]   = 0.01 * g_Show_Meas_Val.All_EnergyPos_Pc / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_EnergyPos_Pt]]   = 0.01 * g_Show_Meas_Val.All_EnergyPos_Pt / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[EnergyPos_Qa]]       = 0.01 * g_Show_Meas_Val.EnergyPos_Qa / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[EnergyPos_Qb]]       = 0.01 * g_Show_Meas_Val.EnergyPos_Qb / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[EnergyPos_Qc]]       = 0.01 * g_Show_Meas_Val.EnergyPos_Qc / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[EnergyPos_Qt]]       = 0.01 * g_Show_Meas_Val.EnergyPos_Qt / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Energy_Sa]]          = 0.01 * g_Show_Meas_Val.Energy_Sa / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Energy_Sb]]          = 0.01 * g_Show_Meas_Val.Energy_Sb / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Energy_Sc]]          = 0.01 * g_Show_Meas_Val.Energy_Sc / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Energy_St]]          = 0.01 * g_Show_Meas_Val.Energy_St / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_EnergyNeg_Pa]]   = 0.01 * g_Show_Meas_Val.All_EnergyNeg_Pa / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_EnergyNeg_Pb]]   = 0.01 * g_Show_Meas_Val.All_EnergyNeg_Pb / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_EnergyNeg_Pc]]   = 0.01 * g_Show_Meas_Val.All_EnergyNeg_Pc / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[All_EnergyNeg_Pt]]   = 0.01 * g_Show_Meas_Val.All_EnergyNeg_Pt / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[EnergyNeg_Qa]]       = 0.01 * g_Show_Meas_Val.EnergyNeg_Qa / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[EnergyNeg_Qb]]       = 0.01 * g_Show_Meas_Val.EnergyNeg_Qb / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[EnergyNeg_Qc]]       = 0.01 * g_Show_Meas_Val.EnergyNeg_Qc / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[EnergyNeg_Qt]]       = 0.01 * g_Show_Meas_Val.EnergyNeg_Qt / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Fund_RMS_Ua]]        = 0.1 * g_Show_Meas_Val.Fund_RMS_Ua;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Fund_RMS_Ub]]        = 0.1 * g_Show_Meas_Val.Fund_RMS_Ub;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Fund_RMS_Uc]]        = 0.1 * g_Show_Meas_Val.Fund_RMS_Uc;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Fund_RMS_Ia]]        = 0.001 * g_Show_Meas_Val.Fund_RMS_Ia / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Fund_RMS_Ib]]        = 0.001 * g_Show_Meas_Val.Fund_RMS_Ib / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Fund_RMS_Ic]]        = 0.001 * g_Show_Meas_Val.Fund_RMS_Ic / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Fund_RMS_In]]        = 0.001 * g_Show_Meas_Val.Fund_RMS_In / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUab]]               = 0.1 * g_Show_Meas_Val.YUab;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUbc]]               = 0.1 * g_Show_Meas_Val.YUbc;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUca]]               = 0.1 * g_Show_Meas_Val.YUca;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUaUb]]              = 0.1 * g_Show_Meas_Val.YUaUb;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUcUa]]              = 0.1 * g_Show_Meas_Val.YUcUa;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUbUc]]              = 0.1 * g_Show_Meas_Val.YUbUc;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUaIa]]              = 0.1 * g_Show_Meas_Val.YUaIa;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUbIb]]              = 0.1 * g_Show_Meas_Val.YUbIb;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[YUcIc]]              = 0.1 * g_Show_Meas_Val.YUcIc;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[U_Pos]]              = 0.1 * g_Show_Meas_Val.U_Pos;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[U_Neg]]              = 0.1 * g_Show_Meas_Val.U_Neg;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[U_Zero]]             = 0.1 * g_Show_Meas_Val.U_Zero;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[I_Pos]]              = 0.001 * g_Show_Meas_Val.I_Pos / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[I_Neg]]              = 0.001 * g_Show_Meas_Val.I_Neg / tmp_ct;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[I_Zero]]             = 0.001 * g_Show_Meas_Val.I_Zero / tmp_ct;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[ua_deviation]]       = 0.01 * g_Show_Meas_Val.ua_deviation;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[ub_deviation]]       = 0.01 * g_Show_Meas_Val.ub_deviation;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[uc_deviation]]       = 0.01 * g_Show_Meas_Val.uc_deviation;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[I_Unbalance_Neg]]    = 0.01 * g_Show_Meas_Val.I_Unbalance_Neg;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[I_Unbalance_Zero]]   = 0.01 * g_Show_Meas_Val.I_Unbalance_Zero;

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[U_Unbalance_Neg]]    = 0.01 * g_Show_Meas_Val.U_Unbalance_Neg;
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[U_Unbalance_Zero]]   = 0.01 * g_Show_Meas_Val.U_Unbalance_Zero;    
#endif
#if 1
    g_ShowMeas_Float_Val.All_Power_Pa   = 1.0 * g_Show_Meas_Val.All_Power_Pa / tmp_ct;
    g_ShowMeas_Float_Val.All_Power_Pb   = 1.0 * g_Show_Meas_Val.All_Power_Pb / tmp_ct;
    g_ShowMeas_Float_Val.All_Power_Pc   = 1.0 * g_Show_Meas_Val.All_Power_Pc / tmp_ct;
    g_ShowMeas_Float_Val.All_Power_PtP  = 1.0 * g_Show_Meas_Val.All_Power_PtP / tmp_ct;
    g_ShowMeas_Float_Val.All_Power_PtN  = 1.0 * g_Show_Meas_Val.All_Power_PtN / tmp_ct;

    g_ShowMeas_Float_Val.All_Power_Qa   = 1.0 * g_Show_Meas_Val.All_Power_Qa / tmp_ct;
    g_ShowMeas_Float_Val.All_Power_Qb   = 1.0 * g_Show_Meas_Val.All_Power_Qb / tmp_ct;
    g_ShowMeas_Float_Val.All_Power_Qc   = 1.0 * g_Show_Meas_Val.All_Power_Qc / tmp_ct;
    g_ShowMeas_Float_Val.All_Power_QtP  = 1.0 * g_Show_Meas_Val.All_Power_QtP / tmp_ct; 
    g_ShowMeas_Float_Val.All_Power_QtN  = 1.0 * g_Show_Meas_Val.All_Power_QtN / tmp_ct;

    g_ShowMeas_Float_Val.All_Power_Sa   = 1.0 * g_Show_Meas_Val.All_Power_Sa / tmp_ct;
    g_ShowMeas_Float_Val.All_Power_Sb   = 1.0 * g_Show_Meas_Val.All_Power_Sb / tmp_ct;
    g_ShowMeas_Float_Val.All_Power_Sc   = 1.0 * g_Show_Meas_Val.All_Power_Sc / tmp_ct;
    g_ShowMeas_Float_Val.All_Power_St   = 1.0 * g_Show_Meas_Val.All_Power_St / tmp_ct;

    g_ShowMeas_Float_Val.All_RMS_Ua     = 0.1 * g_Show_Meas_Val.All_RMS_Ua;
    g_ShowMeas_Float_Val.All_RMS_Ub     = 0.1 * g_Show_Meas_Val.All_RMS_Ub;
    g_ShowMeas_Float_Val.All_RMS_Uc     = 0.1 * g_Show_Meas_Val.All_RMS_Uc;

    g_ShowMeas_Float_Val.All_RMS_Ia     = 0.001 * g_Show_Meas_Val.All_RMS_Ia / tmp_ct;
    g_ShowMeas_Float_Val.All_RMS_Ib     = 0.001 * g_Show_Meas_Val.All_RMS_Ib / tmp_ct;
    g_ShowMeas_Float_Val.All_RMS_Ic     = 0.001 * g_Show_Meas_Val.All_RMS_Ic / tmp_ct;
    g_ShowMeas_Float_Val.All_RMS_In     = 0.001 * g_Show_Meas_Val.All_RMS_In / tmp_ct;

    g_ShowMeas_Float_Val.RMS_Ut         = 0.1 * g_Show_Meas_Val.RMS_Ut;
    g_ShowMeas_Float_Val.RMS_It         = 0.001 * g_Show_Meas_Val.RMS_It / tmp_ct;

    g_ShowMeas_Float_Val.RMS_UAB        = 0.1 * g_Show_Meas_Val.RMS_UAB;
    g_ShowMeas_Float_Val.RMS_UBC        = 0.1 * g_Show_Meas_Val.RMS_UBC;
    g_ShowMeas_Float_Val.RMS_UCA        = 0.1 * g_Show_Meas_Val.RMS_UCA;

    g_ShowMeas_Float_Val.FreqUa         = 0.01 * g_Show_Meas_Val.FreqUa;
    g_ShowMeas_Float_Val.FreqUb         = 0.01 * g_Show_Meas_Val.FreqUb;
    g_ShowMeas_Float_Val.FreqUc         = 0.01 * g_Show_Meas_Val.FreqUc;
    g_ShowMeas_Float_Val.FreqU          = 0.01 * g_Show_Meas_Val.FreqU;

    g_ShowMeas_Float_Val.All_PFa        = 0.001 * g_Show_Meas_Val.All_PFa;
    g_ShowMeas_Float_Val.All_PFb        = 0.001 * g_Show_Meas_Val.All_PFb;
    g_ShowMeas_Float_Val.All_PFc        = 0.001 * g_Show_Meas_Val.All_PFc;
    g_ShowMeas_Float_Val.All_PFt        = 0.001 * g_Show_Meas_Val.All_PFt;

    g_ShowMeas_Float_Val.YUa            = 0.1 * g_Show_Meas_Val.YUa;
    g_ShowMeas_Float_Val.YUb            = 0.1 * g_Show_Meas_Val.YUb;
    g_ShowMeas_Float_Val.YUc            = 0.1 * g_Show_Meas_Val.YUc;

    g_ShowMeas_Float_Val.YIa            = 0.1 * g_Show_Meas_Val.YIa;
    g_ShowMeas_Float_Val.YIb            = 0.1 * g_Show_Meas_Val.YIb;
    g_ShowMeas_Float_Val.YIc            = 0.1 * g_Show_Meas_Val.YIc;
    g_ShowMeas_Float_Val.YIn            = 0.1 * g_Show_Meas_Val.YIn;

    g_ShowMeas_Float_Val.All_EnergyPos_Pa   = 0.01 * g_Show_Meas_Val.All_EnergyPos_Pa / tmp_ct;
    g_ShowMeas_Float_Val.All_EnergyPos_Pb   = 0.01 * g_Show_Meas_Val.All_EnergyPos_Pb / tmp_ct;
    g_ShowMeas_Float_Val.All_EnergyPos_Pc   = 0.01 * g_Show_Meas_Val.All_EnergyPos_Pc / tmp_ct;
    g_ShowMeas_Float_Val.All_EnergyPos_Pt   = 0.01 * g_Show_Meas_Val.All_EnergyPos_Pt / tmp_ct;

    g_ShowMeas_Float_Val.EnergyPos_Qa       = 0.01 * g_Show_Meas_Val.EnergyPos_Qa / tmp_ct;
    g_ShowMeas_Float_Val.EnergyPos_Qb       = 0.01 * g_Show_Meas_Val.EnergyPos_Qb / tmp_ct;
    g_ShowMeas_Float_Val.EnergyPos_Qc       = 0.01 * g_Show_Meas_Val.EnergyPos_Qc / tmp_ct;
    g_ShowMeas_Float_Val.EnergyPos_Qt       = 0.01 * g_Show_Meas_Val.EnergyPos_Qt / tmp_ct;

    g_ShowMeas_Float_Val.Energy_Sa          = 0.01 * g_Show_Meas_Val.Energy_Sa / tmp_ct;
    g_ShowMeas_Float_Val.Energy_Sb          = 0.01 * g_Show_Meas_Val.Energy_Sb / tmp_ct;
    g_ShowMeas_Float_Val.Energy_Sc          = 0.01 * g_Show_Meas_Val.Energy_Sc / tmp_ct;
    g_ShowMeas_Float_Val.Energy_St          = 0.01 * g_Show_Meas_Val.Energy_St / tmp_ct;

    g_ShowMeas_Float_Val.All_EnergyNeg_Pa   = 0.01 * g_Show_Meas_Val.All_EnergyNeg_Pa / tmp_ct;
    g_ShowMeas_Float_Val.All_EnergyNeg_Pb   = 0.01 * g_Show_Meas_Val.All_EnergyNeg_Pb / tmp_ct;
    g_ShowMeas_Float_Val.All_EnergyNeg_Pc   = 0.01 * g_Show_Meas_Val.All_EnergyNeg_Pc / tmp_ct;
    g_ShowMeas_Float_Val.All_EnergyNeg_Pt   = 0.01 * g_Show_Meas_Val.All_EnergyNeg_Pt / tmp_ct;

    g_ShowMeas_Float_Val.EnergyNeg_Qa       = 0.01 * g_Show_Meas_Val.EnergyNeg_Qa / tmp_ct;
    g_ShowMeas_Float_Val.EnergyNeg_Qb       = 0.01 * g_Show_Meas_Val.EnergyNeg_Qb / tmp_ct;
    g_ShowMeas_Float_Val.EnergyNeg_Qc       = 0.01 * g_Show_Meas_Val.EnergyNeg_Qc / tmp_ct;
    g_ShowMeas_Float_Val.EnergyNeg_Qt       = 0.01 * g_Show_Meas_Val.EnergyNeg_Qt / tmp_ct;

    g_ShowMeas_Float_Val.Fund_RMS_Ua        = 0.1 * g_Show_Meas_Val.Fund_RMS_Ua;
    g_ShowMeas_Float_Val.Fund_RMS_Ub        = 0.1 * g_Show_Meas_Val.Fund_RMS_Ub;
    g_ShowMeas_Float_Val.Fund_RMS_Uc        = 0.1 * g_Show_Meas_Val.Fund_RMS_Uc;

    g_ShowMeas_Float_Val.Fund_RMS_Ia        = 0.001 * g_Show_Meas_Val.Fund_RMS_Ia / tmp_ct;
    g_ShowMeas_Float_Val.Fund_RMS_Ib        = 0.001 * g_Show_Meas_Val.Fund_RMS_Ib / tmp_ct;
    g_ShowMeas_Float_Val.Fund_RMS_Ic        = 0.001 * g_Show_Meas_Val.Fund_RMS_Ic / tmp_ct;
    g_ShowMeas_Float_Val.Fund_RMS_In        = 0.001 * g_Show_Meas_Val.Fund_RMS_In / tmp_ct;

    g_ShowMeas_Float_Val.YUab               = 0.1 * g_Show_Meas_Val.YUab;
    g_ShowMeas_Float_Val.YUbc               = 0.1 * g_Show_Meas_Val.YUbc;
    g_ShowMeas_Float_Val.YUca               = 0.1 * g_Show_Meas_Val.YUca;

    g_ShowMeas_Float_Val.YUaUb              = 0.1 * g_Show_Meas_Val.YUaUb;
    g_ShowMeas_Float_Val.YUcUa              = 0.1 * g_Show_Meas_Val.YUcUa;
    g_ShowMeas_Float_Val.YUbUc              = 0.1 * g_Show_Meas_Val.YUbUc;

    g_ShowMeas_Float_Val.YUaIa              = 0.1 * g_Show_Meas_Val.YUaIa;
    g_ShowMeas_Float_Val.YUbIb              = 0.1 * g_Show_Meas_Val.YUbIb;
    g_ShowMeas_Float_Val.YUcIc              = 0.1 * g_Show_Meas_Val.YUcIc;

    g_ShowMeas_Float_Val.U_Pos              = 0.1 * g_Show_Meas_Val.U_Pos;
    g_ShowMeas_Float_Val.U_Neg              = 0.1 * g_Show_Meas_Val.U_Neg;
    g_ShowMeas_Float_Val.U_Zero             = 0.1 * g_Show_Meas_Val.U_Zero;

    g_ShowMeas_Float_Val.I_Pos              = 0.001 * g_Show_Meas_Val.I_Pos / tmp_ct;
    g_ShowMeas_Float_Val.I_Neg              = 0.001 * g_Show_Meas_Val.I_Neg / tmp_ct;
    g_ShowMeas_Float_Val.I_Zero             = 0.001 * g_Show_Meas_Val.I_Zero / tmp_ct;

    g_ShowMeas_Float_Val.ua_deviation       = 0.01 * g_Show_Meas_Val.ua_deviation;
    g_ShowMeas_Float_Val.ub_deviation       = 0.01 * g_Show_Meas_Val.ub_deviation;
    g_ShowMeas_Float_Val.uc_deviation       = 0.01 * g_Show_Meas_Val.uc_deviation;

    g_ShowMeas_Float_Val.I_Unbalance_Neg    = 0.01 * g_Show_Meas_Val.I_Unbalance_Neg;
    g_ShowMeas_Float_Val.I_Unbalance_Zero   = 0.01 * g_Show_Meas_Val.I_Unbalance_Zero;

    g_ShowMeas_Float_Val.U_Unbalance_Neg    = 0.01 * g_Show_Meas_Val.U_Unbalance_Neg;
    g_ShowMeas_Float_Val.U_Unbalance_Zero   = 0.01 * g_Show_Meas_Val.U_Unbalance_Zero;
#endif
}


void meas_deal_Loop(void)
{
    Meas_Val.Device_ID = HT7032L_Reg[r_Device_ID];
    if(0x7232a0 != Meas_Val.Device_ID)
    {
        rt_kprintf("Meas_Reg1 Error\n");
        return ;
    }
    P90_Power.val = HT7032L_Reg[r_P90_Power];
    Meas_Val.All_Power_Pa   = PQSx_Trans(ENUM_PA, HT7032L_Reg[r_All_Power_Pa], g_PCT_N);      // A 相全波有功功率 Q1.31
    Meas_Val.All_Power_Pb   = PQSx_Trans(ENUM_PB, HT7032L_Reg[r_All_Power_Pb], g_PCT_N);
    Meas_Val.All_Power_Pc   = PQSx_Trans(ENUM_PC, HT7032L_Reg[r_All_Power_Pc], g_PCT_N);
    Meas_Val.All_Power_PtP  = PQSx_Trans(ENUM_PT, HT7032L_Reg[r_All_Power_PtP], g_PCT_N);      // 合相全波正向有功功率 Q1.31
    Meas_Val.All_Power_PtN  = PQSx_Trans(ENUM_PT, HT7032L_Reg[r_All_Power_PtN], g_PCT_N);      // 合相全波反向有功功率 Q1.31

    Meas_Val.All_Power_Qa   = PQSx_Trans(ENUM_PA, HT7032L_Reg[r_All_Power_Qa], g_PCT_N);      // A 相全波无功功率 Q1.31
    Meas_Val.All_Power_Qb   = PQSx_Trans(ENUM_PB, HT7032L_Reg[r_All_Power_Qb], g_PCT_N);
    Meas_Val.All_Power_Qc   = PQSx_Trans(ENUM_PC, HT7032L_Reg[r_All_Power_Qc], g_PCT_N);
    Meas_Val.All_Power_QtP  = PQSx_Trans(ENUM_PT, HT7032L_Reg[r_All_Power_QtP], g_PCT_N);     // 合相全波正向无功功率 Q1.31
    Meas_Val.All_Power_QtN  = PQSx_Trans(ENUM_PT, HT7032L_Reg[r_All_Power_QtN], g_PCT_N);     // 合相全波反向无功功率 Q1.31

    Meas_Val.All_Power_Sa   = PQSx_Trans(ENUM_PA, HT7032L_Reg[r_All_Power_Sa], g_PCT_N);      // A 相全波视在功率 Q1.31
    Meas_Val.All_Power_Sb   = PQSx_Trans(ENUM_PB, HT7032L_Reg[r_All_Power_Sb], g_PCT_N);
    Meas_Val.All_Power_Sc   = PQSx_Trans(ENUM_PC, HT7032L_Reg[r_All_Power_Sc], g_PCT_N);
    Meas_Val.All_Power_St   = PQSx_Trans(ENUM_PT, HT7032L_Reg[r_All_Power_St], g_PCT_N);      // 合相全波视在功率 Q1.31

    Meas_Val.All_RMS_Ua     = Ux_Trans(ENUM_UA, HT7032L_Reg[r_All_RMS_Ua]);    // A 相全波电压有效值
    Meas_Val.All_RMS_Ub     = Ux_Trans(ENUM_UB, HT7032L_Reg[r_All_RMS_Ub]);    // B 相全波电压有效值
    Meas_Val.All_RMS_Uc     = Ux_Trans(ENUM_UC, HT7032L_Reg[r_All_RMS_Uc]);    // C 相全波电压有效值

    Meas_Val.All_RMS_Ia     = Ix_Trans(ENUM_IA, HT7032L_Reg[r_All_RMS_Ia], g_PCT_N);    // A 相全波电流有效值
    Meas_Val.All_RMS_Ib     = Ix_Trans(ENUM_IB, HT7032L_Reg[r_All_RMS_Ib], g_PCT_N);    // B 相全波电流有效值
    Meas_Val.All_RMS_Ic     = Ix_Trans(ENUM_IC, HT7032L_Reg[r_All_RMS_Ic], g_PCT_N);    // C 相全波电流有效值
    Meas_Val.All_RMS_In     = Ix_Trans(ENUM_IN, HT7032L_Reg[r_All_RMS_In], 1);          // 合线全波电流有效值

    Meas_Val.RMS_Ut         = Ux_Trans(ENUM_UA, HT7032L_Reg[r_RMS_Ut])*2;      // 电压矢量和有效值-全波/基波共用可选
    Meas_Val.RMS_It         = Ix_Trans(ENUM_IA, HT7032L_Reg[r_RMS_It], g_PCT_N)*2;      // 电流矢量和有效值-全波/基波共用可选

    Meas_Val.RMS_UAB        = Ux_Trans(ENUM_UA, HT7032L_Reg[r_RMS_UAB]);       // AB 线电压有效值-全波/基波共用可选
    Meas_Val.RMS_UBC        = Ux_Trans(ENUM_UB, HT7032L_Reg[r_RMS_UBC]);       // BC 线电压有效值-全波/基波共用可选
    Meas_Val.RMS_UCA        = Ux_Trans(ENUM_UC, HT7032L_Reg[r_RMS_UCA]);       // CA 线电压有效值-全波/基波共用可选

    Meas_Val.FreqUa         = Freq_Trans(HT7032L_Reg[r_FreqUa]);               // A 相电压频率
    Meas_Val.FreqUb         = Freq_Trans(HT7032L_Reg[r_FreqUb]);               // B 相电压频率
    Meas_Val.FreqUc         = Freq_Trans(HT7032L_Reg[r_FreqUc]);               // C 相电压频率
    Meas_Val.FreqU          = Freq_Trans(HT7032L_Reg[r_FreqU]);                // 合相电压频率

    Meas_Val.All_PFa        = All_PFx_Trans(HT7032L_Reg[r_All_PFa]);           // A 相全波功率因数
    Meas_Val.All_PFb        = All_PFx_Trans(HT7032L_Reg[r_All_PFb]);           // B 相全波功率因数
    Meas_Val.All_PFc        = All_PFx_Trans(HT7032L_Reg[r_All_PFc]);           // C 相全波功率因数
    Meas_Val.All_PFt        = All_PFx_Trans(HT7032L_Reg[r_All_PFt]);           // 合相全波功率因数

    Meas_Val.YUa  = PhaseAngle_Trans(HT7032L_Reg[r_PhaseAngle_Ua]);           // A 相电压角度-全波/基波共用可选
    Meas_Val.YUb  = PhaseAngle_Trans(HT7032L_Reg[r_PhaseAngle_Ub]);           // B 相电压角度-全波/基波共用可选
    Meas_Val.YUc  = PhaseAngle_Trans(HT7032L_Reg[r_PhaseAngle_Uc]);           // C 相电压角度-全波/基波共用可选

    Meas_Val.YIa  = PhaseAngle_Trans(HT7032L_Reg[r_PhaseAngle_Ia]) - Meas_Cfg.Cal_YIa;           // A 相电流角度-全波/基波共用可选
    Meas_Val.YIb  = PhaseAngle_Trans(HT7032L_Reg[r_PhaseAngle_Ib]) - Meas_Cfg.Cal_YIb;           // B 相电流角度-全波/基波共用可选
    Meas_Val.YIc  = PhaseAngle_Trans(HT7032L_Reg[r_PhaseAngle_Ic]) - Meas_Cfg.Cal_YIc;           // C 相电流角度-全波/基波共用可选
    Meas_Val.YIn  = PhaseAngle_Trans(HT7032L_Reg[r_PhaseAngle_In]);           // 合线电流角度-全波/基波共用可选

    if(1 == I_PhaseAngle_Flg)
    {
        Meas_Cfg.Cal_YIa -= 0 - Meas_Val.YIa;
        Meas_Cfg.Cal_YIb -= -1200 - Meas_Val.YIb;
        Meas_Cfg.Cal_YIc -= 1200 - Meas_Val.YIc;
        extern int32_t Meas_Cfg_Save(void);
        Meas_Cfg_Save();
        rt_kprintf("Phase angle calibration success\n");
        I_PhaseAngle_Flg = 0;
    }

    Meas_Val.Fund_RMS_Ua  = Ux_Trans(ENUM_UA, HT7032L_Reg[r_Fund_RMS_Ua]);    // A 相基波电压有效值
    Meas_Val.Fund_RMS_Ub  = Ux_Trans(ENUM_UB, HT7032L_Reg[r_Fund_RMS_Ub]);    // B 相基波电压有效值
    Meas_Val.Fund_RMS_Uc  = Ux_Trans(ENUM_UC, HT7032L_Reg[r_Fund_RMS_Uc]);    // C 相基波电压有效值

    Meas_Val.Fund_RMS_Ia  = Ix_Trans(ENUM_IA, HT7032L_Reg[r_Fund_RMS_Ia], g_PCT_N);    // A 相基波电流有效值 Q0.23
    Meas_Val.Fund_RMS_Ib  = Ix_Trans(ENUM_IB, HT7032L_Reg[r_Fund_RMS_Ib], g_PCT_N);    // B 相基波电流有效值 Q0.23
    Meas_Val.Fund_RMS_Ic  = Ix_Trans(ENUM_IC, HT7032L_Reg[r_Fund_RMS_Ic], g_PCT_N);    // C 相基波电流有效值 Q0.23
    Meas_Val.Fund_RMS_In  = Ix_Trans(ENUM_IN, HT7032L_Reg[r_Fund_RMS_In], 1);           // 零线基波电流有效值 Q0.23

    // TODO 零漂处理
    set_start_power(g_PCT_N);

    // 计量无此数据，需计算得出
    Meas_Val.YUaUb = Tran2StdAng(Meas_Val.YUa - Meas_Val.YUb);
    Meas_Val.YUbUc = Tran2StdAng(Meas_Val.YUb - Meas_Val.YUc);
    Meas_Val.YUcUa = Tran2StdAng(Meas_Val.YUc - Meas_Val.YUa);

    Meas_Val.YUaIa = Meas_Val.YUa - Meas_Val.YIa;
    Meas_Val.YUbIb = Meas_Val.YUb - Meas_Val.YIb;
    Meas_Val.YUcIc = Meas_Val.YUc - Meas_Val.YIc;

    vector result,vec_Ua,vec_Ub,vec_Uc,vec_Ia,vec_Ib,vec_Ic;
    createVector(&vec_Ua, Meas_Val.All_RMS_Ua, Meas_Val.YUa);
    createVector(&vec_Ub, Meas_Val.All_RMS_Ub, Meas_Val.YUb);
    createVector(&vec_Uc, Meas_Val.All_RMS_Uc, Meas_Val.YUc);

    createVector(&vec_Ia, Meas_Val.All_RMS_Ia, Meas_Val.YIa);
    createVector(&vec_Ib, Meas_Val.All_RMS_Ib, Meas_Val.YIb);
    createVector(&vec_Ic, Meas_Val.All_RMS_Ic, Meas_Val.YIc);

    sub(&result, &vec_Ua, &vec_Ub);
    Meas_Val.YUab = calc_delt_ang(&vec_Ua, &result, 10, 180);//Uab相角

    sub(&result, &vec_Ub, &vec_Uc);
    Meas_Val.YUbc = calc_delt_ang(&vec_Ua, &result, 10, 180);//Ubc相角

    sub(&result, &vec_Uc, &vec_Ua);
    Meas_Val.YUca = calc_delt_ang(&vec_Ua, &result, 10, 180);//Ubc相角

    float res = 0;
    res = Alg_PositiveCalc(&vec_Ua, &vec_Ub, &vec_Uc);          //电压正序
    Meas_Val.U_Pos = (uint16_t) res;
    res = Alg_NegativeCalc(&vec_Ua, &vec_Ub, &vec_Uc);
    Meas_Val.U_Neg = (uint16_t) res;//sqrt(result.Amp);                         //电压负序
    //Meas_Val.U_3U0 = sqrt(result.Amp);//Meas_Val.U_3U0/3;               //电压零序
    Meas_Val.U_Zero = Meas_Val.RMS_Ut;

    Meas_Val.I_Pos = Alg_PositiveCalc(&vec_Ia, &vec_Ib, &vec_Ic);                 //电流正序
    Meas_Val.I_Neg = Alg_NegativeCalc(&vec_Ia, &vec_Ib, &vec_Ic);                 //电流负序
    Meas_Val.I_Zero = Meas_Val.RMS_It;    //电流零序

    int32_t u_n = 220*10;
    Meas_Val.ua_deviation = ((int32_t)Meas_Val.All_RMS_Ua - u_n)*10000/u_n;             //A相电压偏差
    Meas_Val.ub_deviation = ((int32_t)Meas_Val.All_RMS_Ub - u_n)*10000/u_n;             //B相电压偏差
    Meas_Val.uc_deviation = ((int32_t)Meas_Val.All_RMS_Uc - u_n)*10000/u_n;             //C相电压偏差

    Meas_Val.I_Unbalance_Neg  = (int64_t)Meas_Val.I_Neg*10000/Meas_Val.I_Pos;          //电流负序不平衡度
    Meas_Val.I_Unbalance_Zero = (int64_t)Meas_Val.I_Zero*10000/Meas_Val.I_Pos;        //电流零序不平衡度

    Meas_Val.U_Unbalance_Neg  = (int64_t)Meas_Val.U_Neg*10000/Meas_Val.U_Pos;          //电压负序不平衡度
    Meas_Val.U_Unbalance_Zero = (int64_t)Meas_Val.U_Zero*10000/Meas_Val.U_Pos;         //电压零序不平衡度


    
}

/* 事件控制块 */
static struct rt_event meas_deal_event;
rt_uint32_t meas_deal_e_flg;



void send_energy_deal_evt(uint32_t flg)
{
    rt_event_send(&meas_deal_event, flg);
}

void send_meas_deal_evt(void)
{
    rt_event_send(&meas_deal_event, MEAS_FLG_MEAS_OK);
}

uint32_t Tick_energy_deal_Buf[100];
struct HW_Tick_Str HW_Tick_energy_deal = {
        .tick_mode = HW_TICK_CYCLE,
        .tick_buf = Tick_energy_deal_Buf,
        .tick_max = countof(Tick_energy_deal_Buf),
};
struct meas_energy_reg meas_energy_reg = {0};
void energy_deal(uint32_t ops)
{
    hardware_tick_detal_cal(&HW_Tick_energy_deal);
//    if((1 == check_save_sta.check_energy_sta) || (1 == check_save_sta.check_cal_sta))
//    {   //电能量校验错误或校准系数校验错误则电能量不累计
//        return ;
//    }

    if(1 == ops){
        meas_energy_reg.save_immediately = 1;
    }
    else {
        REV_Power.val = HT7032L_Reg[r_REV_Power];
        meas_energy_reg.powerDir    = HT7032L_Reg[r_REV_Power];
        meas_energy_reg.ep[PH_A]    = HT7032L_Reg[r_All_EnergyPos_Pa];
        meas_energy_reg.ep[PH_B]    = HT7032L_Reg[r_All_EnergyPos_Pb];
        meas_energy_reg.ep[PH_C]    = HT7032L_Reg[r_All_EnergyPos_Pc];
        meas_energy_reg.ep[PH_T]    = HT7032L_Reg[r_All_EnergyPos_Pt];

        meas_energy_reg.eq[PH_A]    = HT7032L_Reg[r_EnergyPos_Qa];
        meas_energy_reg.eq[PH_B]    = HT7032L_Reg[r_EnergyPos_Qb];
        meas_energy_reg.eq[PH_C]    = HT7032L_Reg[r_EnergyPos_Qc];
        meas_energy_reg.eq[PH_T]    = HT7032L_Reg[r_EnergyPos_Qt];

        // 如果有功功率为正，则累计正向视在圈数
        // 正向视在累计圈数=上一次正向视在累计圈数 + 这次圈数变化量
        meas_energy_reg.es[PH_A]    += (REV_Power.Rev_AllPa ? 0 : (HT7032L_Reg[r_Energy_Sa] - meas_energy_reg.all_es[PH_A]));
        meas_energy_reg.es[PH_B]    += (REV_Power.Rev_AllPb ? 0 : (HT7032L_Reg[r_Energy_Sb] - meas_energy_reg.all_es[PH_B]));
        meas_energy_reg.es[PH_C]    += (REV_Power.Rev_AllPc ? 0 : (HT7032L_Reg[r_Energy_Sc] - meas_energy_reg.all_es[PH_C]));
        meas_energy_reg.es[PH_T]    += (REV_Power.Rev_AllPt ? 0 : (HT7032L_Reg[r_Energy_St] - meas_energy_reg.all_es[PH_T]));

        meas_energy_reg.r_es[PH_A]  += (REV_Power.Rev_AllPa ? (HT7032L_Reg[r_Energy_Sa] - meas_energy_reg.all_es[PH_A]) : 0);
        meas_energy_reg.r_es[PH_B]  += (REV_Power.Rev_AllPb ? (HT7032L_Reg[r_Energy_Sb] - meas_energy_reg.all_es[PH_B]) : 0);
        meas_energy_reg.r_es[PH_C]  += (REV_Power.Rev_AllPc ? (HT7032L_Reg[r_Energy_Sc] - meas_energy_reg.all_es[PH_C]) : 0);
        meas_energy_reg.r_es[PH_T]  += (REV_Power.Rev_AllPt ? (HT7032L_Reg[r_Energy_St] - meas_energy_reg.all_es[PH_T]) : 0);

        meas_energy_reg.all_es[PH_A]    = HT7032L_Reg[r_Energy_Sa];
        meas_energy_reg.all_es[PH_B]    = HT7032L_Reg[r_Energy_Sb];
        meas_energy_reg.all_es[PH_C]    = HT7032L_Reg[r_Energy_Sc];
        meas_energy_reg.all_es[PH_T]    = HT7032L_Reg[r_Energy_St];

        meas_energy_reg.r_ep[PH_A]  = HT7032L_Reg[r_All_EnergyNeg_Pa];
        meas_energy_reg.r_ep[PH_B]  = HT7032L_Reg[r_All_EnergyNeg_Pb];
        meas_energy_reg.r_ep[PH_C]  = HT7032L_Reg[r_All_EnergyNeg_Pc];
        meas_energy_reg.r_ep[PH_T]  = HT7032L_Reg[r_All_EnergyNeg_Pt];

        meas_energy_reg.r_eq[PH_A]  = HT7032L_Reg[r_EnergyNeg_Qa];
        meas_energy_reg.r_eq[PH_B]  = HT7032L_Reg[r_EnergyNeg_Qb];
        meas_energy_reg.r_eq[PH_C]  = HT7032L_Reg[r_EnergyNeg_Qc];
        meas_energy_reg.r_eq[PH_T]  = HT7032L_Reg[r_EnergyNeg_Qt];
    }
    // ATT7022E_Set_E_Reg(&meas_energy_reg);
}



void meas_data_deal(void *parameter)
{
    /* 初始化事件对象 */
    if(RT_EOK != rt_event_init(&meas_deal_event, "meas_deal", RT_IPC_FLAG_PRIO))
    {
        rt_kprintf("init event failed.\n");
    }


    rt_thread_mdelay(3000);
    while(1)
    {
        if (rt_event_recv(&meas_deal_event, (MEAS_FLG_ENERGY_OK|MEAS_FLG_MEAS_OK|MEAS_FLG_ENERGY_SAVE_IMMEDIATELY),
                          RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR,
                          RT_WAITING_FOREVER, &meas_deal_e_flg) == RT_EOK)
        {

        }
        g_PCT_N = relay_cfg.ct_primary_side/relay_cfg.ct_secondary_side;
        g_CT_IR = relay_cfg.Inc_ct_pri/relay_cfg.Inc_ct_sec;
        // g_PCT_N = 80;
        // g_CT_IR = 2000;
        if(meas_deal_e_flg & MEAS_FLG_ENERGY_OK) {
            energy_deal(0);
        }
        if(meas_deal_e_flg & MEAS_FLG_ENERGY_SAVE_IMMEDIATELY) {
            energy_deal(1);
        }
        if(meas_deal_e_flg & MEAS_FLG_MEAS_OK) {
            meas_deal_Loop();
        }
        rt_memcpy(&g_Show_Meas_Val, &Meas_Val, sizeof(struct Meas_Val_Str));
        meas_deal_float_loop();
    }
}



void Show_Meas_Val(void)
{
    char tmp_str[100] = {0};

    //获取电压有效值
    sprintf(tmp_str, "(V) UA   : %.1f, UB  : %.1f, UC  : %.1f, UT  : %.1f", Meas_Val.All_RMS_Ua * 0.1, Meas_Val.All_RMS_Ub * 0.1, Meas_Val.All_RMS_Uc * 0.1, Meas_Val.RMS_Ut * 0.1);
    rt_kprintf("%s\n", tmp_str);
    //电压频率
    sprintf(tmp_str, "(Hz) FreqUa  : %.1f, FreqUb : %.1f, FreqUc : %.1f, FreqU : %.1f", Meas_Val.FreqUa * 0.01, Meas_Val.FreqUb * 0.01, Meas_Val.FreqUc * 0.01, Meas_Val.FreqU * 0.01);
    rt_kprintf("%s\n", tmp_str);
    //获取线电压
    sprintf(tmp_str, "(V) UAB  : %.1f, UBC : %.1f, UCA : %.1f", Meas_Val.RMS_UAB * 0.1, Meas_Val.RMS_UBC * 0.1, Meas_Val.RMS_UCA * 0.1);
    rt_kprintf("%s\n", tmp_str);

    //获取电流有效值
    sprintf(tmp_str, "(A) IA   : %.3f, IB  : %.3f, IC  : %.3f, IT  : %.3f, In  : %.3f", Meas_Val.All_RMS_Ia * 0.001, Meas_Val.All_RMS_Ib * 0.001, Meas_Val.All_RMS_Ic * 0.001, Meas_Val.RMS_It * 0.001, Meas_Val.All_RMS_In * 0.001);
    rt_kprintf("%s\n", tmp_str);

    //有功功率
    sprintf(tmp_str, "(W) PA   : %.3f, PB  : %.3f, PC  : %.3f, PTP  : %.3f, PTN  : %.3f", Meas_Val.All_Power_Pa * 0.001, Meas_Val.All_Power_Pb * 0.001, Meas_Val.All_Power_Pc * 0.001, Meas_Val.All_Power_PtP * 0.001, Meas_Val.All_Power_PtN * 0.001);
    rt_kprintf("%s\n", tmp_str);
    //无功功率
    sprintf(tmp_str, "(W) QA   : %.3f, QB  : %.3f, QC  : %.3f, QTP  : %.3f, QTN  : %.3f", Meas_Val.All_Power_Qa * 0.001, Meas_Val.All_Power_Qb * 0.001, Meas_Val.All_Power_Qc * 0.001, Meas_Val.All_Power_QtP * 0.001, Meas_Val.All_Power_QtN * 0.001);
    rt_kprintf("%s\n", tmp_str);
    //视在功率
    sprintf(tmp_str, "(W) SA   : %.3f, SB  : %.3f, SC  : %.3f, ST  : %.3f", Meas_Val.All_Power_Sa * 0.001, Meas_Val.All_Power_Sb * 0.001, Meas_Val.All_Power_Sb * 0.001, Meas_Val.All_Power_St * 0.001);
    rt_kprintf("%s\n", tmp_str);
    //功率因数
    sprintf(tmp_str, "    PFA : %.3f, PFB : %.3f, PFC : %.3f, PFT : %.3f", Meas_Val.All_PFa * 0.001, Meas_Val.All_PFb * 0.001, Meas_Val.All_PFc * 0.001, Meas_Val.All_PFt * 0.001);
    rt_kprintf("%s\n", tmp_str);

   //电压角
   sprintf(tmp_str, "(Angle) YUa: %.1f, YUb  : %.1f, YUc  : %.1f", Meas_Val.YUa * 0.1, Meas_Val.YUb * 0.1, Meas_Val.YUc * 0.1);
   rt_kprintf("%s\n", tmp_str);

   //电流角
   sprintf(tmp_str, "(Angle) YIa: %.1f, YIb  : %.1f, YIc  : %.1f, YIn  : %.1f", Meas_Val.YIa * 0.1, Meas_Val.YIb * 0.1, Meas_Val.YIc * 0.1, Meas_Val.YIn * 0.1);
   rt_kprintf("%s\n", tmp_str);


//    //电压角
//    sprintf(tmp_str, "(Deg) YUaUb: %.1f, YUbUc  : %.1f, YUcUa  : %.1f", Meas_Val.YUaUb * 0.1, Meas_Val.YUbUc * 0.1, Meas_Val.YUcUa * 0.1);
//    rt_kprintf("%s\n", tmp_str);
//    //电压电流角
//    sprintf(tmp_str, "(Deg) YUaIa: %.1f, YUbIb  : %.1f, YUcIc  : %.1f", Meas_Val.YUaIa * 0.1, Meas_Val.YUbIb * 0.1, Meas_Val.YUcIc * 0.1);
//    rt_kprintf("%s\n", tmp_str);
//
    // 基波电压有效值
    sprintf(tmp_str, "(Fund) RMS_Ua: %.1f, RMS_Ub  : %.1f, RMS_Uc  : %.1f", Meas_Val.Fund_RMS_Ua * 0.1, Meas_Val.Fund_RMS_Ub * 0.1, Meas_Val.Fund_RMS_Uc * 0.1);
    rt_kprintf("%s\n", tmp_str);

    // 基波电流有效值
    sprintf(tmp_str, "(Fund) RMS_Ia: %.3f, RMS_Ib  : %.3f, RMS_Ic  : %.3f", Meas_Val.Fund_RMS_Ia * 0.001, Meas_Val.Fund_RMS_Ib * 0.001, Meas_Val.Fund_RMS_Ib * 0.001);
    rt_kprintf("%s\n", tmp_str);
//
//    //NEW！2021-1-21 wwq 总谐波电压有效值
//    sprintf(tmp_str, "(UHrms) ua_hrms: %.1f, ub_hrms  : %.1f, uc_hrms  : %.1f", Meas_Val.ua_hrms * 0.1, Meas_Val.ub_hrms * 0.1, Meas_Val.uc_hrms * 0.1);
//    rt_kprintf("%s\n", tmp_str);
//
//    //NEW！2021-1-21 wwq 总谐波电压有效值
//    sprintf(tmp_str, "(IHrms) ia_hrms: %.1f, ib_hrms  : %.1f, ic_hrms  : %.1f", Meas_Val.ia_hrms * 0.1, Meas_Val.ib_hrms * 0.1, Meas_Val.ic_hrms * 0.1);
//    rt_kprintf("%s\n", tmp_str);





//    //剩余电流
//    sprintf(tmp_str, "(I) Inc   : %.3f",Meas_Val.i_n * 0.001);
//    rt_kprintf("%s\n", tmp_str);
}
MSH_CMD_EXPORT(Show_Meas_Val, Show_Meas_Val);
