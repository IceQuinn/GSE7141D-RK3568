#ifndef APPLICATIONS_MEAS_HT7032L_DRV_H_
#define APPLICATIONS_MEAS_HT7032L_DRV_H_

#include <stdint.h>

#include "AB_check.h"


#define HT7032L_Un      220     // 额定电压
#define HT7032L_In      5       // 额定电流(实际是校准电流)
#define P_Q_Har_STart   0.005   // 潜动阈值

enum{
    ENUM_PHASE_A = 0, ENUM_PHASE_B = 1, ENUM_PHASE_C = 2,                   ENUM_PHASE_MAX = 3,
    ENUM_CHNL_UA = 0, ENUM_CHNL_UB = 1, ENUM_CHNL_UC = 2, ENUM_CHNL_IA = 3, ENUM_CHNL_IB   = 4, ENUM_CHNL_IC = 5, ENUM_CHNL_IN = 6, ENUM_CHNL_MAX= 7,
    ENUM_UA      = 0, ENUM_UB      = 1, ENUM_UC      = 2,                   ENUM_UMAX      = 3,
    ENUM_IA      = 0, ENUM_IB      = 1, ENUM_IC      = 2, ENUM_IN      = 3, ENUM_IMAX      = 4,
    ENUM_PA      = 0, ENUM_PB      = 1, ENUM_PC      = 2, ENUM_PT      = 3, ENUM_PMAX      = 4,

};

#define     MEAS_CFG_VER        1
#pragma pack(1) //一字节对齐
struct Meas_Cfg_Str
{
    rcd_head hdr;

    int16_t Gain_Ux[ENUM_UMAX];     // 电压增益寄存器
    int16_t Gain_Ix[ENUM_IMAX];     // 电流增益寄存器

    double Trans_Ux[ENUM_UMAX];     // 电压转换系数
    double Trans_Ix[ENUM_IMAX];     // 电流转换系数
    double Kpower;                  // 功率转换系数

    uint32_t HFConstAF;             // 全波/基波电能高频脉冲

    int16_t  ALL_Gphs[ENUM_PHASE_MAX];             // ABC三相相相位校正

    int16_t  ALL_GPQSx[ENUM_PHASE_MAX];             // ABC三相相功率增益

    int16_t  Cal_YIa;     //UaIa相角校准系数
    int16_t  Cal_YIb;     //UbIb相角校准系数
    int16_t  Cal_YIc;     //UcIc相角校准系数
};
#pragma pack() //一字节对齐

extern struct Meas_Cfg_Str Meas_Cfg;

void HT7032L_Rst_Init(void);
void HT7032L_IRQ_Init(void);
void HT7032L_Init(void);


uint32_t HT7032L_24Bit_Read_Once(uint16_t addr);

int32_t HT7032L_32Bit_Read_Once(uint16_t addr);

int32_t HT7032L_32Bit_Read_EX(uint16_t addr, void *Rx_Buf, uint16_t len);

int32_t HT7032L_32Bit_Write(uint16_t addr, int32_t data);


void Meas_U_I_P_Calibration(struct Meas_Cfg_Str * P_Meas_Cfg);
void Meas_HFConstAF_Cali(struct Meas_Cfg_Str * P_Meas_Cfg);

uint32_t Ux_Trans(uint8_t Channl, uint32_t Reg_Val);
uint32_t Ix_Trans(uint8_t Channl, uint32_t Reg_Val, uint16_t CT);
int32_t PQSx_Trans(uint8_t Channl, int32_t Reg_Val, uint16_t CT);
int32_t Freq_Trans(int32_t Reg_Val);
int32_t All_PFx_Trans(int32_t Reg_Val);
int32_t PhaseAngle_Trans(int32_t Reg_Val);
int16_t Tran2StdAng(int16_t Ang);

void Meas_Calibration_Cache(struct Meas_Cfg_Str * P_Meas_Cfg);
void Meas_Calibration_Set(struct Meas_Cfg_Str * P_Meas_Cfg);

void Meas_Phase_Calibration(struct Meas_Cfg_Str * P_Meas_Cfg);
void Meas_Poffset_Calibration(struct Meas_Cfg_Str * P_Meas_Cfg);
void Meas_Qoffset_Calibration(struct Meas_Cfg_Str * P_Meas_Cfg);

void Meas_RMSoffset_Calibration(struct Meas_Cfg_Str * P_Meas_Cfg);  //有效值偏执校正

#endif /* __HT7032L_DRV_H__ */