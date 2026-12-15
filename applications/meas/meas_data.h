/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-25     mutou       the first version
 */
#ifndef APPLICATIONS_MEAS_MEAS_DATA_H_
#define APPLICATIONS_MEAS_MEAS_DATA_H_

#include <stdint.h>


enum ChnlIdx
{
    CHNL_Ua,    CHNL_Ub,    CHNL_Uc,
    CHNL_Ia,    CHNL_Ib,    CHNL_Ic,
    CHNL_In,
    CHNL_MAX,
};

#define CYCLE_TIME_50HZ             (20000) //一周波时间，单位us
/* 原始采样缓冲区 */
#define QUARTER_SAMPLE_POINT        (16)    //1/4周波点数
#define HALF_SAMPLE_POINT           (2*QUARTER_SAMPLE_POINT)    //半周波点数
#define SAMPLE_POINT_PER_PERIOD     (2*HALF_SAMPLE_POINT)    //每周采样点数
#define ADC_SAMPLE_PERIOD           (CYCLE_TIME_50HZ/SAMPLE_POINT_PER_PERIOD)   //每点采样间隔
#define CACHE_CYCLE_NUM             (6)     //缓存周波数
#define RELAY_CALC_PEROID           (SAMPLE_POINT_PER_PERIOD)   // 保护计算周期

#define SAMPLE_BUFF_SIMPLE_LEN      (CACHE_CYCLE_NUM*SAMPLE_POINT_PER_PERIOD)
#define SAMPLE_BUFF_LEN             (SAMPLE_BUFF_SIMPLE_LEN*2)

extern uint16_t g_sample_idx;
extern int32_t g_sample_buf[CHNL_MAX][SAMPLE_BUFF_LEN];

#define HT7032L_REG_MAX      (0x106)     // 最大到0x56寄存器:零线基波电流有效值
extern int32_t HT7032L_Reg[HT7032L_REG_MAX];


#pragma pack(1) //一字节对齐
struct Meas_Val_Str {
    // 计量芯片提供数据段1
    uint32_t Device_ID;      // Device_ID 读出为 0x7232A0
    int32_t  All_Power_Pa;   // A 相全波有功功率 Q1.31
    int32_t  All_Power_Pb;
    int32_t  All_Power_Pc;
    int32_t  All_Power_PtP;  // 合相全波正向有功功率 Q1.31
    int32_t  All_Power_PtN;  // 合相全波反向有功功率 Q1.31

    int32_t  All_Power_Qa;   // A 相全波无功功率 Q1.31
    int32_t  All_Power_Qb;
    int32_t  All_Power_Qc;
    int32_t  All_Power_QtP;  // 合相全波正向无功功率 Q1.31
    int32_t  All_Power_QtN;  // 合相全波反向无功功率 Q1.31

    int32_t  All_Power_Sa;   // A 相全波视在功率 Q1.31
    int32_t  All_Power_Sb;
    int32_t  All_Power_Sc;
    int32_t  All_Power_St;   // 合相全波视在功率 Q1.31

    uint32_t All_RMS_Ua;    // A 相全波电压有效值
    uint32_t All_RMS_Ub;    // B 相全波电压有效值
    uint32_t All_RMS_Uc;    // C 相全波电压有效值

    uint32_t All_RMS_Ia;    // A 相全波电流有效值
    uint32_t All_RMS_Ib;    // B 相全波电流有效值
    uint32_t All_RMS_Ic;    // C 相全波电流有效值
    uint32_t All_RMS_In;    // 合线全波电流有效值

    uint32_t RMS_Ut;        // 电压矢量和有效值-全波/基波共用可选
    uint32_t RMS_It;        // 电流矢量和有效值-全波/基波共用可选

    uint32_t RMS_UAB;       // AB 线电压有效值-全波/基波共用可选
    uint32_t RMS_UBC;       // BC 线电压有效值-全波/基波共用可选
    uint32_t RMS_UCA;       // CA 线电压有效值-全波/基波共用可选

    uint32_t FreqUa;        // A 相电压频率
    uint32_t FreqUb;        // B 相电压频率
    uint32_t FreqUc;        // C 相电压频率
    uint32_t FreqU;         // 合相电压频率

    int32_t  All_PFa;       // A 相全波功率因数
    int32_t  All_PFb;       // B 相全波功率因数
    int32_t  All_PFc;       // C 相全波功率因数
    int32_t  All_PFt;       // 合相全波功率因数

    int32_t  YUa;           // A 相电压角度-全波/基波共用可选
    int32_t  YUb;           // B 相电压角度-全波/基波共用可选
    int32_t  YUc;           // C 相电压角度-全波/基波共用可选

    int32_t  YIa;           // A 相电流角度-全波/基波共用可选
    int32_t  YIb;           // B 相电流角度-全波/基波共用可选
    int32_t  YIc;           // C 相电流角度-全波/基波共用可选
    int32_t  YIn;           // 合线电流角度-全波/基波共用可选
    
    // 计量芯片提供数据段2
    uint32_t All_EnergyPos_Pa;  // A 相全波正向有功电能
    uint32_t All_EnergyPos_Pb;  // B 相全波正向有功电能
    uint32_t All_EnergyPos_Pc;  // C 相全波正向有功电能
    uint32_t All_EnergyPos_Pt;  // T 相全波正向有功电能

    uint32_t EnergyPos_Qa;      // A 相正向无功电能-全波/基波共用可选
    uint32_t EnergyPos_Qb;      // B 相正向无功电能-全波/基波共用可选
    uint32_t EnergyPos_Qc;      // C 相正向无功电能-全波/基波共用可选
    uint32_t EnergyPos_Qt;      // T 相正向无功电能-全波/基波共用可选

    uint32_t Energy_Sa;         // A 相视在电能-全波/基波共用可选
    uint32_t Energy_Sb;         // B 相视在电能-全波/基波共用可选
    uint32_t Energy_Sc;         // C 相视在电能-全波/基波共用可选
    uint32_t Energy_St;         // T 相视在电能-全波/基波共用可选

    uint32_t All_EnergyNeg_Pa;         // A 相全波反向有功电能
    uint32_t All_EnergyNeg_Pb;         // B 相全波反向有功电能
    uint32_t All_EnergyNeg_Pc;         // C 相全波反向有功电能
    uint32_t All_EnergyNeg_Pt;         // T 相全波反向有功电能

    uint32_t EnergyNeg_Qa;         // A 相反向无功电能
    uint32_t EnergyNeg_Qb;         // B 相反向无功电能
    uint32_t EnergyNeg_Qc;         // C 相反向无功电能
    uint32_t EnergyNeg_Qt;         // T 相反向无功电能
    
    // 计量芯片提供数据段3
    uint32_t Fund_RMS_Ua;           // A 相基波电压有效值
    uint32_t Fund_RMS_Ub;           // B 相基波电压有效值
    uint32_t Fund_RMS_Uc;           // C 相基波电压有效值

    uint32_t Fund_RMS_Ia;           // A 相基波电流有效值 Q0.23
    uint32_t Fund_RMS_Ib;           // B 相基波电流有效值 Q0.23
    uint32_t Fund_RMS_Ic;           // C 相基波电流有效值 Q0.23
    uint32_t Fund_RMS_In;           // 零线基波电流有效值 Q0.23

    // 计量无此数据，需计算得出
    int32_t  YUab;          // AB 相电压角度
    int32_t  YUbc;          // BC 相电压角度
    int32_t  YUca;          // CA 相电压角度

    int16_t  YUaUb;             //UaUb相位角
    int16_t  YUcUa;             //UcUa相位角
    int16_t  YUbUc;             //UbUc相位角

    int16_t  YUaIa;             // A 相电压电流角度
    int16_t  YUbIb;             // B 相电压电流角度
    int16_t  YUcIc;             // C 相电压电流角度

    uint32_t U_Pos;                 //电压正序
    uint32_t U_Neg;                 //电压负序
    uint32_t U_Zero;                //电压零序
    uint32_t I_Pos;                 //电流正序
    uint32_t I_Neg;                 //电流负序
    uint32_t I_Zero;                //电流零序

    int32_t ua_deviation;             //A相电压偏差
    int32_t ub_deviation;             //B相电压偏差
    int32_t uc_deviation;             //C相电压偏差

    uint16_t I_Unbalance_Neg;       //电流负序不平衡度
    uint16_t I_Unbalance_Zero;      //电流零序不平衡度
    uint16_t U_Unbalance_Neg;       //电压负序不平衡度
    uint16_t U_Unbalance_Zero;      //电压零序不平衡度
};

struct Meas_Float_Val_Str {
    // 计量芯片提供数据段1
    float RTThread_Tick;      // 裸核心跳数
    float RTThread_status;    // 系统运行状态
    float RTThread_Ver;       // 裸核软件版本
    float All_Power_Pa;   // A 相全波有功功率 Q1.31
    float All_Power_Pb;
    float All_Power_Pc;
    float All_Power_PtP;  // 合相全波正向有功功率 Q1.31
    float All_Power_PtN;  // 合相全波反向有功功率 Q1.31

    float All_Power_Qa;   // A 相全波无功功率 Q1.31
    float All_Power_Qb;
    float All_Power_Qc;
    float All_Power_QtP;  // 合相全波正向无功功率 Q1.31
    float All_Power_QtN;  // 合相全波反向无功功率 Q1.31

    float All_Power_Sa;   // A 相全波视在功率 Q1.31
    float All_Power_Sb;
    float All_Power_Sc;
    float All_Power_St;   // 合相全波视在功率 Q1.31

    float All_RMS_Ua;    // A 相全波电压有效值
    float All_RMS_Ub;    // B 相全波电压有效值
    float All_RMS_Uc;    // C 相全波电压有效值

    float All_RMS_Ia;    // A 相全波电流有效值
    float All_RMS_Ib;    // B 相全波电流有效值
    float All_RMS_Ic;    // C 相全波电流有效值
    float All_RMS_In;    // 合线全波电流有效值

    float RMS_Ut;        // 电压矢量和有效值-全波/基波共用可选
    float RMS_It;        // 电流矢量和有效值-全波/基波共用可选

    float RMS_UAB;       // AB 线电压有效值-全波/基波共用可选
    float RMS_UBC;       // BC 线电压有效值-全波/基波共用可选
    float RMS_UCA;       // CA 线电压有效值-全波/基波共用可选

    float FreqUa;        // A 相电压频率
    float FreqUb;        // B 相电压频率
    float FreqUc;        // C 相电压频率
    float FreqU;         // 合相电压频率

    float All_PFa;       // A 相全波功率因数
    float All_PFb;       // B 相全波功率因数
    float All_PFc;       // C 相全波功率因数
    float All_PFt;       // 合相全波功率因数

    float YUa;           // A 相电压角度-全波/基波共用可选
    float YUb;           // B 相电压角度-全波/基波共用可选
    float YUc;           // C 相电压角度-全波/基波共用可选

    float YIa;           // A 相电流角度-全波/基波共用可选
    float YIb;           // B 相电流角度-全波/基波共用可选
    float YIc;           // C 相电流角度-全波/基波共用可选
    float YIn;           // 合线电流角度-全波/基波共用可选
    
    // 计量芯片提供数据段2
    float All_EnergyPos_Pa;  // A 相全波正向有功电能
    float All_EnergyPos_Pb;  // B 相全波正向有功电能
    float All_EnergyPos_Pc;  // C 相全波正向有功电能
    float All_EnergyPos_Pt;  // T 相全波正向有功电能

    float EnergyPos_Qa;      // A 相正向无功电能-全波/基波共用可选
    float EnergyPos_Qb;      // B 相正向无功电能-全波/基波共用可选
    float EnergyPos_Qc;      // C 相正向无功电能-全波/基波共用可选
    float EnergyPos_Qt;      // T 相正向无功电能-全波/基波共用可选

    float Energy_Sa;         // A 相视在电能-全波/基波共用可选
    float Energy_Sb;         // B 相视在电能-全波/基波共用可选
    float Energy_Sc;         // C 相视在电能-全波/基波共用可选
    float Energy_St;         // T 相视在电能-全波/基波共用可选

    float All_EnergyNeg_Pa;         // A 相全波反向有功电能
    float All_EnergyNeg_Pb;         // B 相全波反向有功电能
    float All_EnergyNeg_Pc;         // C 相全波反向有功电能
    float All_EnergyNeg_Pt;         // T 相全波反向有功电能

    float EnergyNeg_Qa;         // A 相反向无功电能
    float EnergyNeg_Qb;         // B 相反向无功电能
    float EnergyNeg_Qc;         // C 相反向无功电能
    float EnergyNeg_Qt;         // T 相反向无功电能
    
    // 计量芯片提供数据段3
    float Fund_RMS_Ua;           // A 相基波电压有效值
    float Fund_RMS_Ub;           // B 相基波电压有效值
    float Fund_RMS_Uc;           // C 相基波电压有效值

    float Fund_RMS_Ia;           // A 相基波电流有效值 Q0.23
    float Fund_RMS_Ib;           // B 相基波电流有效值 Q0.23
    float Fund_RMS_Ic;           // C 相基波电流有效值 Q0.23
    float Fund_RMS_In;           // 零线基波电流有效值 Q0.23

    // 计量无此数据，需计算得出
    float YUab;          // AB 相电压角度
    float YUbc;          // BC 相电压角度
    float YUca;          // CA 相电压角度

    float YUaUb;             //UaUb相位角
    float YUcUa;             //UcUa相位角
    float YUbUc;             //UbUc相位角

    float YUaIa;             // A 相电压电流角度
    float YUbIb;             // B 相电压电流角度
    float YUcIc;             // C 相电压电流角度

    float U_Pos;                 //电压正序
    float U_Neg;                 //电压负序
    float U_Zero;                //电压零序
    float I_Pos;                 //电流正序
    float I_Neg;                 //电流负序
    float I_Zero;                //电流零序

    float ua_deviation;             //A相电压偏差
    float ub_deviation;             //B相电压偏差
    float uc_deviation;             //C相电压偏差

    float I_Unbalance_Neg;       //电流负序不平衡度
    float I_Unbalance_Zero;      //电流零序不平衡度
    float U_Unbalance_Neg;       //电压负序不平衡度
    float U_Unbalance_Zero;      //电压零序不平衡度
};


extern struct Meas_Val_Str g_Show_Meas_Val;
extern struct Meas_Float_Val_Str g_ShowMeas_Float_Val;

#pragma pack() //一字节对齐

extern uint32_t g_PCT_N;

#define MEAS_FLG_ENERGY_OK (1 << 0)
#define MEAS_FLG_MEAS_OK (1 << 1)

#define MEAS_FLG_ENERGY_SAVE_IMMEDIATELY (1 << 2)


void send_energy_deal_evt(uint32_t flg);
void send_meas_deal_evt(void);
void I_PhaseAngle_Cail(void);

void meas_data_deal(void *parameter);



#endif /* APPLICATIONS_MEAS_MEAS_DATA_H_ */
