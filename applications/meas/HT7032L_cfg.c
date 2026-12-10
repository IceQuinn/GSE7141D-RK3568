/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-17     mutou       the first version
 */
#include "HT7032L_cfg.h"

// ADDR = 0x101, 功率反向标志
union REV_Power_UNION REV_Power;

// ADDR = 0x103, 功率因数过小标志
union P90_Power_UNION P90_Power;

// ADDR = 0x3D4/3D5/3D6, 起动潜动阈值
union Start_UNION PStart;
union Start_UNION QStart;
union Start_UNION HarStart;

// ADDR = 0x3D7/3D8/3D9/3DA, AVG平均模块
union AVG_UNION AVG_Energy      = {.val = 1440};    //14400/1440=10，1s更新10次，5周波/100ms更新一次
union AVG_UNION AVG_PowerREG    = {.val = 1440};    //14400/1440=10，1s更新10次，5周波/100ms更新一次
union AVG_UNION AVG_PowerRMS    = {.val = 1440};    //14400/1440=10，1s更新10次，5周波/100ms更新一次
union AVG_UNION AVG_RMST        = {.val = 1440};    //14400/1440=10，1s更新10次，5周波/100ms更新一次

// ADDR = 0x3E0, 模拟PGA控制
union PGACON_UNION PGACON = {
    .PGAIa          = 0, //Bit00~01: A 相火线电流通道 ADC 放大倍数配置:00: x1(default); 01: x2; 10: x4; 11: x8;
    .PGAIb          = 0, //Bit02~03: B 相火线电流通道 ADC 放大倍数配置:00: x1(default); 01: x2; 10: x4; 11: x8;
    .PGAIc          = 0, //Bit04~05: C 相火线电流通道 ADC 放大倍数配置:00: x1(default); 01: x2; 10: x4; 11: x8;
    .PGAIn          = 0, //Bit06~08: 零线 相火线电流通道 ADC 放大倍数配置:00: x1(default); 01: x2; 10: x4; 11: x8;
    .PGAU           = 0, //Bit9~10: 三路电压通道 ADC 放大倍数配置:00: x1(default); 01: x2; 10: x4; 11: x8;
};

//ADDR = 0x3E1, ADC配置寄存器
union ADCCFG_UNION ADCCFG = {
    .HPFON_U        = 1, //Bit00: 三路 U 通道高通滤波器开关位 1：开启（ default） 0：关闭
    .HPFON_I        = 1, //Bit01: 三路 I 通道高通滤波器开关位 1：开启（ default） 0：关闭
    .HPFON_In       = 1, //Bit02: 零线电流 In 通道高通滤波器开关位 1：开启（ default） 0：关闭
    .OSR128         = 1, //Bit03: 正常计量模式下 OSR 选择位： (Default 0 即 64)，1：选择 128
    .COMP_EN        = 1, //Bit04: COMP 补偿滤波器使能0 ： 不使能 default ; 1 ：使能
    .EMUClk_Sel     = 1, //Bit05: EMU 时钟控制位： 0： femu 为 5.5296M/6 = 921600(Default) 1： femu 为 5.5296M/3 = 1843200
    .ZCINTSrc_Sel   = 0, //Bit06~07: 过零中断事件的数据源选择 00：高通后的数据(Default) 01： 高通前的数据 1X: 基波滤波器之后的数据
    .SPL            = 1, //Bit08~10: SPL 波形更新频率选择控制位 波形更新频率为： 000：Femu/OSR/8; 001：Femu/OSR/4 ; 010：Femu/OSR/2 011 或 1XX：Femu/OSR
    .ZCd            = 0, //Bit11~12: 电压电流过零中断方式选择控制位 00：正向过零中断 01：反向过零中断 1X：双向过零中断
    .WaveSel        = 3, //Bit13~14: ADC 波形数据(SPL 数据)的源头选择控制位 00 ：选择 ADC 波形数据为未经高通的原始数据； DEFAULT 01 ：选择 ADC 波形数据为经过高通的数据；
    .Auto_Tc_EN     = 0, //Bit15: 自动温度补偿控制位
    .AVGSrc_Sel     = 0, //Bit16: 功率寄存器的平均模块 AVG_Power 数据源头选择位:
    .MODE3P3        = 0, //Bit17: 电网系统配置
    .FreqSel        = 0, //Bit18: 系统频率选择控制位
    .ZCSrSel        = 0, //Bit19: 过零数据源和半波峰值数据源 选择位
    .SlowFreqSel    = 0, //Bit20: Bit20: 分相频率寄存器设置0：分相频率寄存器更新频率固定为单周波更新，1：分相频率寄存器的更新频率受 SlowFreqSel 控制
    .SlowFreqCtrl   = 2, //Bit21~22: 00/ 01/ 10/ 11: 4 周波/8 周波/16 周波/32 周波
};

// ADDR = 0x3E2, ADC相关功能开关寄存器
union ADCCON_UNION ADCCON = {
    .ADC_En_Ia      = 1, //Bit00: 0：关闭（Default）,1：开启, ADC_En_Xx：Ua/Ub/Uc/Ia/Ib/Ic/In 的 ADC 通道使能位
    .ADC_En_Ib      = 1, //Bit01: 0：关闭（Default）,1：开启
    .ADC_En_Ic      = 1, //Bit02: 0：关闭（Default）,1：开启
    .ADC_En_In      = 1, //Bit03: 0：关闭（Default）,1：开启
    .ADC_En_Ua      = 1, //Bit04: 0：关闭（Default）,1：开启
    .ADC_En_Ub      = 1, //Bit05: 0：关闭（Default）,1：开启
    .ADC_En_Uc      = 1, //Bit06: 0：关闭（Default）,1：开启
    .CTdetEn        = 0, //Bit07: CT 二次侧检测功能使能,=0：关闭 CT 二次侧检测功能，In 通道用于检测零线电流；=1：开启 CT 二次侧检测功能
    .Phase_Sel      = 0, //Bit08: 相位分段校正电流有效值源头选择,0：全波电流有效值,1：基波电流有效值
    .OSR_CT         = 0, //Bit09: CT 二次侧的 OSR, 0： 16 (Default), 1： 32
    .IovEn          = 0, //Bit10: 0：不使能(Default),1: 使能
    .IntEn          = 0, //Bit11: 0：不使能(Default),1: 使能
    .SagEn          = 0, //Bit12: 0：不使能(Default),1: 使能
    .PeakEn         = 0, //Bit13: 电压通道 Peak/Sag/INT 功能使能，电流通道 OverFlowing 使能 0：不使能(Default),1: 使能
    .PeakSagSrc     = 0, //Bit14: Peak 、Sag 、INT 、IOV 这四种事件的数据源头
    .IRQ_Sel        = 1, //Bit15: SIG 与 IRQ 管脚的输出选择
    .ADCEn_ANA_Ia   = 1, //Bit16: Ia 通道 Σ-δADC 的使能开关，只作用于模拟
    .ADCEn_ANA_Ib   = 1, //Bit17: Ib 通道 Σ-δADC 的使能开关，只作用于模拟
    .ADCEn_ANA_Ic   = 1, //Bit18: Ic 通道 Σ-δADC 的使能开关，只作用于模拟
    .ADCEn_ANA_In   = 1, //Bit19: In 通道 Σ-δADC 的使能开关，只作用于模拟
    .ADCEn_ANA_Ua   = 1, //Bit20: Ua 通道 Σ-δADC 的使能开关，只作用于模拟
    .ADCEn_ANA_Ub   = 1, //Bit21: Ub 通道 Σ-δADC 的使能开关，只作用于模拟
    .ADCEn_ANA_Uc   = 1, //Bit22: Uc 通道 Σ-δADC 的使能开关，只作用于模拟
};

// ADDR = 0x3E3, EMU配置寄存器
union EMUCFG_UNION EMUCFG = {
    .ItFund_En      = 0, //Bit00: 合相电流有效值源头选择 0：选择全波电流计算合相有效值（Default） 1：选择基波电流计算合相有效值
    .UtFund_En      = 0, //Bit01: 合相电压有效值源头选择 0：选择全波电压计算合相有效值（Default） 1：选择基波电压计算合相有效值
    .FundLineu_En   = 0, //Bit02: 线电压有效值寄存器计算源选择：0：选择全波电压信号计算线电压（Default）1：选择基波电压信号计算线电压
    .PowerSCal_Sel  = 0, //Bit03: 视在功率计算方式选择：0：PQS 方式计算视在功率 1：RMS 方式计算视在功率
    .IRQMode        = 0, //Bit04: IRQ 管脚中断功能输出的选择位 0：输出电平方式; 1：输出脉冲方式(脉宽宽度 64 个 Emuclk)
    .ItCfgA         = 0, //Bit05: 选择 A 相电流通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
    .ItCfgB         = 0, //Bit06: 选择 B 相电流通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
    .ItCfgC         = 0, //Bit07: 选择 C 相电流通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
    .ItCfgN         = 1, //Bit08: 选择 零线电流通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
    .UtCfgA         = 0, //Bit09: 选择 A 相电压通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
    .UtCfgB         = 0, //Bit10: 选择 B 相电压通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
    .UtCfgC         = 0, //Bit11: 选择 C 相电压通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
    .PtCfgA         = 0, //Bit12~13: 选择某单相功率参与合相功率的计算(包括全/基/谐波，有功无功视在) (00：除 2 参与)(01：功率值取反并除2 后参与)(10：功率值除 4 后参与)(11: 不参与)
    .PtCfgB         = 0, //Bit14~15: 选择某单相功率参与合相功率的计算(包括全/基/谐波，有功无功视在) (00：除 2 参与)(01：功率值取反并除2 后参与)(10：功率值除 4 后参与)(11: 不参与)
    .PtCfgC         = 0, //Bit16~17: 选择某单相功率参与合相功率的计算(包括全/基/谐波，有功无功视在) (00：除 2 参与)(01：功率值取反并除2 后参与)(10：功率值除 4 后参与)(11: 不参与)
    .AutoAngBase    = 1, //Bit18: 基准信号自动切换位 0；基准信号手动选择 1：基准信号自动切换
    .AngleBaseSel   = 0, //Bit19~21: 角度基准信号选择位 000/001/010/011/100/101/11X : ua/ub/uc/ia/ib/ic/in
    .AngleAVGCtrl   = 4, //Bit22~24: 角度寄存器更新频率选择位 000~111 分别对应 更新周期 1/2/4/8/16/32/32/32 周波
    .HarPtPNCtrl    = 0, //Bit25: Har P 合相功率使能正反向功能使能 bit 0:合相功率不区分正反向，即不开启 PowerN 寄存器功能 1：使能
    .FundPtPNCtrl   = 0, //Bit26: Fund P 合相功率使能正反向功能使能 bit 0:合相功率不区分正反向，即不开启 PowerN 寄存器功能 1：使能
    .AllQtPNCtrl    = 0, //Bit27: All Q (含 Fund Q)合相功率使能正反向功能使能 bit 0:合相功率不区分正反向，即不开启 PowerN 寄存器功能 1：使能
    .AllPtPNCtrl    = 0, //Bit28: All P 合相功率使能正反向功能使能 bit 0:合相功率不区分正反向，即不开启 PowerN 寄存器功能 1：使能
};

// ADDR = 0x3E4, Rosi与常数电压寄存器
union FilterCon_UNION FilterCon = {
    .Rosi_En_Ia     = 0, //Bit00: Ia 通道的罗氏线圈使能位 0：不使能电流通道 Ia 罗氏线圈功能(default) 1：使能电流通道 Ia 罗氏线圈功能
    .Rosi_En_Ib     = 0, //Bit01: Ib 通道的罗氏线圈使能位 0：不使能电流通道 Ib 罗氏线圈功能(default) 1：使能电流通道 Ib 罗氏线圈功能
    .Rosi_En_Ic     = 0, //Bit02: Ic 通道的罗氏线圈使能位 0：不使能电流通道 Ic 罗氏线圈功能(default) 1：使能电流通道 Ic 罗氏线圈功能
    .Rosi_En_In     = 0, //Bit03: In 通道的罗氏线圈使能位 0：不使能电流通道 In 罗氏线圈功能(default) 1：使能电流通道 In 罗氏线圈功能
    .RosiShift      = 0, //Bit04~05: 四路电流罗氏线圈增益控制档 00:1 ； 01:2 ； 10:4 ； 11:8
    .PowerLpf_En    = 1, //Bit06: 功率低通使能控制位 0：关闭功率通道的低通滤波器(default) 1：开启功率通道的低通滤波器
    .RmsLpf_En      = 1, //Bit07: 有效值低通使能控制位 0：关闭有效值通道的低通滤波器(default) 1：开启有效值通道的低通滤波器
    .S_Pro_En       = 0, //Bit08: 系统控制让 PowerS 永远大于等于 PowerP 和 PowerQ 0：不使能（Default） 1：使能
    .UconstA_En     = 0, //Bit09: 常数电压有效值使能位； 0：不使能(Default)； 1：使能
    .UconstB_En     = 0, //Bit10: 常数电压有效值使能位 ；0：不使能(Default)； 1：使能
    .UconstC_En     = 0, //Bit11: 常数电压有效值使能位 ；0：不使能(Default)； 1：使能
    .FundZCDelay    = 86, //Bit12~20: FundZCDelay 和 ZCNumMin，ZCNumMax NumFund 组合应用于过零有效
    .CNT_PT_SIGN    = 0, //Bit21~25: 当分相功率小于阈值时，每 CNT_PT_SIGN 个功率点，判断一次符号pPower->AllPt_M.pos_neg_ctrl = AllPtPNCtrl
};

// ADDR = 0x3E5, 常规滤波器系数配置
union FilterCFG_UNION FilterCFG_UNION = {
    .HpfCtrl        =6, //Bit00~02: 高通滤波器系数
    .RosiCtrl       =2, //Bit03~04: 罗氏滤波器系数
    .LPF2RMSCtrl1   =5, //Bit05~07: 低通滤波器 LPF2 第一级系数
    .LPF2RMSCtrl2   =5, //Bit08~10: 低通滤波器 LPF2 第二级系数
    .LPF2PowerCtrl1 =5, //Bit11~13: 低通滤波器 LPF2_P 第一级系数
    .LPF2PowerCtrl2 =5, //Bit14~16: 低通滤波器 LPF2_P 第二级系数
    .PH90Ctrl       =2, //Bit17~18: 基波无功 90 度移相滤波器系数
    .LPF3Ctrl       =0, //Bit19~20: LPF3 系数
};

// ADDR = 0x3E6, 起动潜动配置
union StartCFG_UNION StartCFG = {
    .Start_CFG      = 0, //Bit00~01: //Bit00~01: 起动潜动选择：(00 ：功率起动方式 1)  (1 ：功率起动方式 2(Default)) (10 ：有效值起动方式 1) (11 ：有效值起动方式 2)
    .HarStart_CFG   = 0, //Bit02: 谐波起动潜动可选有效值/功率 0 是功率(default)， 1 是有效值
};

// ADDR = 0x3E7, 基波谐波功能配置寄存器
union MULCFG_UNION MULCFG = {
    .FundHar_Func_En= 1, //Bit00: 基波谐波功能的使能开关，0： Default，基波谐波功能不使能，1：基波谐波功能的使能，此时 MUL_Fund 滤波器也即使能
    .MUL_All_En     = 0, //Bit01: 可读可写但无功能
    .Har_Alg_Mode   = 0, //Bit02: 谐波通路的算法选择，0：选择全波减基波的方式计算谐波参数(Default),1：选择 MUL 实现谐波滤波器的方式计算谐波参数
    .MUL_Har_Shift  = 0, //Bit03~05: MUL 谐波通路 Gain 配置，可配 1/2/4/8，MUL 滤波器和 All- Fund 共用一个，000: 1 倍，001: 2 倍，010: 4 倍，011 :8 倍，100: 16 倍，101/110/111 :1 倍
};

// ADDR = 0x3F8, 脉冲输出开关
union CFxRun_UNION CFxRun = {
    .CFRun_All_Pa   = 1, //Bit00: 0：不累加电能； 1：使能累加电能
    .CFRun_All_Pb   = 1, //Bit01: 0：不累加电能； 1：使能累加电能
    .CFRun_All_Pc   = 1, //Bit02: 0：不累加电能； 1：使能累加电能
    .CFRun_All_Pt   = 1, //Bit03: 0：不累加电能； 1：使能累加电能
    .CFRun_Qa       = 1, //Bit04: 0：不累加电能； 1：使能累加电能
    .CFRun_Qb       = 1, //Bit05: 0：不累加电能； 1：使能累加电能
    .CFRun_Qc       = 1, //Bit06: 0：不累加电能； 1：使能累加电能
    .CFRun_Qt       = 1, //Bit07: 0：不累加电能； 1：使能累加电能
    .CFRun_Sa       = 1, //Bit08: 0：不累加电能； 1：使能累加电能
    .CFRun_Sb       = 1, //Bit09: 0：不累加电能； 1：使能累加电能
    .CFRun_Sc       = 1, //Bit10: 0：不累加电能； 1：使能累加电能
    .CFRun_St       = 1, //Bit11: 0：不累加电能； 1：使能累加电能
    .CFRun_Fund_Pa  = 0, //Bit12: 0：不累加电能； 1：使能累加电能
    .CFRun_Fund_Pb  = 0, //Bit13: 0：不累加电能； 1：使能累加电能
    .CFRun_Fund_Pc  = 0, //Bit14: 0：不累加电能； 1：使能累加电能
    .CFRun_Fund_Pt  = 0, //Bit15: 0：不累加电能； 1：使能累加电能
    .CFRun_Har_Pa   = 0, //Bit16: 0：不累加电能； 1：使能累加电能
    .CFRun_Har_Pb   = 0, //Bit17: 0：不累加电能； 1：使能累加电能
    .CFRun_Har_Pc   = 0, //Bit18: 0：不累加电能； 1：使能累加电能
    .CFRun_Har_Pt   = 0, //Bit19: 0：不累加电能； 1：使能累加电能
};

// ADDR = 0x3F9, 能量控制寄存器
union EnergyCon_UNION EnergyCon = {
    .CFP            = 0x48, //Bit00~07: 脉冲宽度配置位   Default 0x48;对应脉冲宽度为 80mS。
    .POS            = 0, //Bit08: 脉冲有效电平选择位, 0：表示脉冲为高电平有效(Default) 1：表示脉冲为低电平有效
    .PtAddMode      = 0, //Bit09: 分相去计算合相功率的相加方式 0 ：分相功率带符号相加计算合相功率（代数和相加）1 ：分相功率取绝对值后相加计算合相功率（绝对值相加）
    .EnergyRC_En    = 0, //Bit10: 电能寄存器是否配为读后清零型 0：读后不清零 1：读后清零 Default
    .EnergySSrc_Sel = 0, //Bit11: 视在电能选择 Bit 0：选择全波视在功率计算视在电能（Default） 1：选择基波视在功率计算视在电能
    .EQSel          = 0, //Bit12: EnergyQ 源头选择位，参与电能计量 0：全波无功 （Default） 1：基波无功
    .PassMode_All_P = 0, //Bit13~14: 功率选通模式:对功率符号判断
    .PassMode_Q     = 0, //Bit15~16: 00 全通模式： Power = IN;(正负不做判断，均通过) (Default)
    .PassMode_S     = 0, //Bit17~18: 01 只正模式：（只正通过） PowerP+: = IN， PowerP-: = 0
    .PassMode_Fund_P= 0, //Bit19~20: 1X 只负模式：（只负通过） PowerP+: = 0， PowerP-: = IN
    .PassMode_Har_P = 0, //Bit21~22:     
};

// ADDR = 0x3FB, 功率选择模式寄存器
union PowerModeCFG_UNION PowerModeCFG ={
    .AccuMode_All_P     = 3, //Bit00~01: 电能累加的四种模式：
    .AccuMode_Q         = 3, //Bit02~03: 电能累加的四种模式：
    .AccuMode_S         = 3, //Bit04~05: 电能累加的四种模式：
    .AccuMode_Fund_P    = 3, //Bit06~07: 电能累加的四种模式：
    .AccuMode_Har_P     = 3, //Bit08~09: 电能累加的四种模式：
    .PowerOVSel_AllP    = 0, //Bit10: 在 AccuMode 模式 0 的前提下0： 正反电能均累加到正向能量寄存器 1： 正反电能分别累计 到正向电能寄存器和反向电能寄存器
    .PowerOVSel_Q       = 0, //Bit11: 在 AccuMode 模式 0 的前提下0： 正反电能均累加到正向能量寄存器 1： 正反电能分别累计 到正向电能寄存器和反向电能寄存器
    .PowerOVSel_S       = 0, //Bit12: 在 AccuMode 模式 0 的前提下0： 正反电能均累加到正向能量寄存器 1： 正反电能分别累计 到正向电能寄存器和反向电能寄存器
    .PowerOVSel_FundP   = 0, //Bit13: 在 AccuMode 模式 0 的前提下0： 正反电能均累加到正向能量寄存器 1： 正反电能分别累计 到正向电能寄存器和反向电能寄存器
    .PowerOVSel_HarP    = 0, //Bit14: 在 AccuMode 模式 0 的前提下0： 正反电能均累加到正向能量寄存器 1： 正反电能分别累计 到正向电能寄存器和反向电能寄存器

    .Judge90En_All_P    = 0, //Bit15: 用来设定电能各自通道的 90 度判断是否使能0：不使能 ；1：使能注意
    .Judge90En_All_Q    = 0, //Bit16: 用来设定电能各自通道的 90 度判断是否使能0：不使能 ；1：使能注意
    .Judge90En_All_S    = 0, //Bit17: 用来设定电能各自通道的 90 度判断是否使能0：不使能 ；1：使能注意
    .Judge90En_Fund_P   = 0, //Bit18: 用来设定电能各自通道的 90 度判断是否使能0：不使能 ；1：使能注意
    .Judge90En_Har      = 0, //Bit19: 用来设定电能各自通道的 90 度判断是否使能0：不使能 ；1：使能注意

    .Power_Shift        = 0, //Bit20~22: 脉冲(功率)加倍功能---除谐波外的功率使用000/101/110/111 :1 倍，001:2 倍 ， 010:4 倍 ， 011:8 倍， 100:16 倍

};

//ADDR = 0x424, 数据通道选择寄存器
union SPI_CFG_UNION SPI_CFG = {
    .LMSB        = 1,    // 大小端选择, 0小端，1大端，默认0，这里改为1
    .FiX_ON      = 1,    // 连读模式下固定地址或地址连续控制位，0连续，1固定，默认0
    .SPI_Mode    = 0,    // SPI 模式选择：0/1：选择 SPI 高速/低速模式(SCLK 频率 0~10MHz)，0高速，1低速，默认0
    .CsCtrl      = 1,    // SPI 接口 DIN 脚的内部状态，=1 表示 300k 上拉电阻；=0 为 floating
    .SclkCtrl    = 1,    // SPI 接口 SCLK 脚的内部状态，=1 表示 300k 上拉电阻；=0 为 floating
    .DinCtrl     = 1,    // SPI 接口 CS 脚的内部状态，=1 表示 300k 上拉电阻；=0 为 floating
};

// ADDR = 0x480, EMU 中断使能寄存器 1
union EMUIE1_UNION EMUIE1 = {
    .AllP_CFIE      = 0, //Bit00: 全波有功通路 CF 脉冲中断使能，P|N 方式
    .Q_CFIE         = 0, //Bit01: 
    .S_CFIE         = 0, //Bit02: 
    .FundP_CFIE     = 0, //Bit03: 
    .HarP_CFIE      = 0, //Bit04: 谐波有功通路 CF 脉冲中断使能，P|N 方式
    .VpupdUaIE      = 0, //Bit05: 
    .VpupdUbIE      = 0, //Bit06: 
    .VpupdUcIE      = 0, //Bit07: 
    .VpupdIaIE      = 0, //Bit08: 
    .VpupdIbIE      = 0, //Bit09: 
    .VpupdIcIE      = 0, //Bit10: 
    .VpupdInIE      = 0, //Bit11: 
    .ZCUaLostIE     = 0, //Bit12: 过零丢失中断使能
    .ZCUbLostIE     = 0, //Bit13:
    .ZCUcLostIE     = 0, //Bit14:
    .EnergyOVIE     = 0, //Bit15: 24 路共 48 个电能寄存器有某个寄存器发生了电能溢出中断使能
    .SPLUpdateIE    = 0, //Bit16: SPL 寄存器的更新中断使能
    .PowerUpdateIE  = 0, //Bit17: Power 寄存器的更新中断使能
    .RMSUpdateIE    = 0, //Bit18: RMS 寄存器的更新中断使能
    .RMSTUpdateIE   = 0, //Bit19: RMST 寄存器的更新中断使能
    .RMSUtOVIE      = 0, //Bit20: RMS_It 大于 RMSIt_THO，触发 RMSItOVIF 中断
    .RMSItOVIE      = 0, //Bit21: RMS_Ut 大于 RMSUt_THO，触发 RMSUtOVIF 中断
    .FlickerUpdIE   = 0, //Bit22: Flicker result updated
    .LtvDftUpdIE    = 0, //Bit23: LTV DFT updated full-period rms
    .HpRmsIE        = 0, //Bit24: LTV Half-period rms updated
    .PLL_LOLIE      = 0, //Bit25: LTV PLL loss of lock
    .PLL_LOSIE      = 0, //Bit26: LTV PLL loss of signal
    .PLL_SOLIE      = 0, //Bit27: LTV PLL success of lock
};

// ADDR = 0x481, EMU 中断使能寄存器 2
union EMUIE2_UNION EMUIE2 = {
    .PeakUaIE       = 0, // Bit00: Ux 相发生 PEAK 事件中断使能
    .PeakUbIE       = 0, // Bit01: 
    .PeakUcIE       = 0, // Bit02: 
    .SagUaIE        = 0, // Bit03: Ux 相发生 SAG 事件中断使能    
    .SagUbIE        = 0, // Bit04: 
    .SagUcIE        = 0, // Bit05:     
    .UaEndIE        = 0, // Bit06: Ux 相退出 Peak 或 SAG 事件中断使能    
    .UbEndIE        = 0, // Bit07:     
    .UcEndIE        = 0, // Bit08:     
    .INTUaIE        = 0, // Bit09: Ux 发生 INT 事件中断    
    .INTUbIE        = 0, // Bit10:     
    .INTUcIE        = 0, // Bit11:     
    .INTUIE         = 0, // Bit12: 
    .UaINTEndIE     = 0, // Bit13: Ux 退出 INT 事件中断
    .UbINTEndIE     = 0, // Bit14:         
    .UcINTEndIE     = 0, // Bit15: 
    .IaOVIE         = 0, // Bit16: Ix 发生 OV 事件中断
    .IbOVIE         = 0, // Bit17: 
    .IcOVIE         = 0, // Bit18: 
    .InOVIE         = 0, // Bit19: 
    .IaOVEndIE      = 0, // Bit20: Ix 退出 OV 事件中断
    .IbOVEndIE      = 0, // Bit21: 
    .IcOVEndIE      = 0, // Bit22: 
    .InOVEndIE      = 0, // Bit23: 
    .ZCUaIE         = 0, // Bit24: 过零中断使能
    .ZCUbIE         = 0, // Bit25: 
    .ZCUcIE         = 0, // Bit26: 
    .ZCIaIE         = 0, // Bit27: 
    .ZCIbIE         = 0, // Bit28: 
    .ZCIcIE         = 0, // Bit29: 
    .ZCInIE         = 0, // Bit30: 
};

// ADDR = 0x482, EMU 中断使能寄存器 3
union EMUIE3_UNION EMUIE3 = {
    .Buf0_ReadIE    = 0, // Bit00: 专用寄存器未读数据阈值大于设定值中断使能
    .Buf0_FullIE    = 0, // Bit01:
    .Buf1_ReadIE    = 0, // Bit02:
    .Buf1_FullIE    = 0, // Bit03:
    .Buf2_ReadIE    = 0, // Bit04:
    .Buf2_FullIE    = 0, // Bit05:
    .Buf3_ReadIE    = 0, // Bit06:
    .Buf3_FullIE    = 0, // Bit07:
    .Buf4_ReadIE    = 0, // Bit08:
    .Buf4_FullIE    = 0, // Bit09:
    .ComBuf_ReadIE  = 1, // Bit10:
    .ComBuf_FullIE  = 0, // Bit11:
    .reserve1       = 0, // Bit12:
    .reserve2       = 0, // Bit13:
    .reserve3       = 0, // Bit14:
    .TPSUpdateIE    = 0, // Bit15:
};

// ADDR = 0x483, EMU 中断标志寄存器 1

// ADDR = 0x500, 工频同步系统配置寄存器
union PLL_CTRL_UNION PLL_CTRL = {
    .PLL_Enable     = 1, //Bit00: PLL 使能，0:Disable(Default) ; 1:Enable
    .PLL_Freeze     = 0, //Bit01: PLL 冻结标志位，0 = PLL 更新，1 = PLL 冻结 ，可读可写
    .PLL_Reset      = 0, //Bit02: PLL 复位功能 Bit，写入 1 则复位 PLL 模块，但是该寄存器读出仍为 0
    .PLL_Source     = 0, //Bit03~04: PLL 输入源选择，00/01/10/11: UA/Ub/UC/UA --Default 00
    .PLL_Manual_Sfo = 0, //Bit05: PLL SFO 填入方式，0 = 自动 Default，1 = 手动
    .PLL_Locked     = 0, //Bit06: PLL 锁定状态，该 Bit 不能写，0=UnLock ，1=Lock
};

// ADDR = 0x540, LTV模块配置寄存器
union LTV_CFG_UNION LTV_CFG = {
    .LTV_Enable     = 1, //Bit00: LTV 使能,0:不使能(Default) ; 1:使能
    .LTV_Reset      = 0, //Bit01: LTV 复位,0:保持状态(Default) ;1:写入 1 复位 LTV
    .LTV_UaEn       = 1, //Bit02: A 相电压 LTV 的通道使能位
    .LTV_UbEn       = 1, //Bit03: B 相电压 LTV 的通道使能位
    .LTV_UcEn       = 1, //Bit04: C 相电压 LTV 的通道使能位
    .LTV_IaEn       = 1, //Bit05: A 相电流 LTV 的通道使能位
    .LTV_IbEn       = 1, //Bit06: B 相电流 LTV 的通道使能位
    .LTV_IcEn       = 1, //Bit07: C 相电流 LTV 的通道使能位
    .LTV_InEn       = 1, //Bit08: 零线电流 LTV 的通道使能位,0:不使能 (Default) ;1:使能
    .SyncoutEn      = 1, //Bit09: sync out 使能开关， syncout 是否输出结果的使能开关,0:不使能(Default) ; 1:使能
    .SyncoutRate    = 4, //Bit10~12: SyncOut 输出的数据源选择：(000:256点/每周波)(001:128点/每周波)(010:1024点/每10周波(用于50Hz系统间谐波))(011:1024点/每12周波(用于60Hz系统间谐波))(100:64点/每周波)...
    .LTV_DFTEn      = 1, //Bit13: LTV 的 DFT 结果输出使能,0:不使能(Default) ;1:使能
    .LTV_Dislpf     = 1, //Bit14: LTV 低通控制位,0: 使能,1: 不使能(Default) 注意默认是 LPF 关闭的;
    .Sfo_En         = 1, //Bit15: SFO 使能,0 ：SFO Bypass，1：正常使用 （init 时要配 1）
    .RmsUpdHp       = 1, //Bit16: 全波 RMS 计算每半周波更新一次的功能使能 Bit,0: Default 半波有效值每半个周波更新一次,1: 全波有效值每半个周波更新一次
};

// ADDR = 0x580, 数据通道选择寄存器
union DataChnCFG_UNION DataChnCFG = {
    .RmsUa_Opt      = 0, //Bit00: A 相电压有效值是否缓存选择位：0:不缓存； 1:缓存
    .RmsUb_Opt      = 0, //Bit01:
    .RmsUc_Opt      = 0, //Bit02:
    .RmsIa_Opt      = 0, //Bit03: A 相电流有效值是否缓存选择位：0:不缓存； 1:缓存
    .RmsIb_Opt      = 0, //Bit04: 
    .RmsIc_Opt      = 0, //Bit05:
    .RmsIn_Opt      = 0, //Bit06:
    .RmsSrcSel      = 0, //Bit07: 有效值缓存数据源选择位：0:半波更新的全波/半波有效值；1:全波有效值(更新频率同有效值寄存器)
    .ADCUa_Opt      = 1, //Bit08: A 相电压波形数据是否缓存选择位：0:不缓存； 1:缓存
    .ADCUb_Opt      = 1, //Bit09:
    .ADCUc_Opt      = 1, //Bit10:
    .ADCIa_Opt      = 1, //Bit11: A 相电流波形数据是否缓存选择位：0:不缓存； 1:缓存
    .ADCIb_Opt      = 1, //Bit12: 
    .ADCIc_Opt      = 1, //Bit13:
    .ADCIn_Opt      = 1, //Bit14:
    .ADCSrcSel      = 1, //Bit15: ADC 波形缓存数据源选择位, 0:SPL 波形数据；1:工频同步波形数据
    .PinstUa_Opt    = 0, //Bit16: A 相电压闪变数据是否缓存选择位：0:不缓存； 1:缓存
    .PinstUb_Opt    = 0, //Bit17: 
    .PinstUc_Opt    = 0, //Bit18: 
    .ADC_BW         = 0, //Bit19: ADC 波形数据在专用 Buffer 中缓存数据位宽选择：0:24bit；1:16bit
    .ADC_ChnID_On   = 0, //Bit20: ADC 波形数据在专用 Buffer 中缓存时通道标识开关（仅24bit 缓存格式时有效）：
    .PinstChnID_On  = 0, //Bit21: 闪变数据通道标识开关：
    .Rms_ChnID_On   = 0, //Bit22: RMS 数据在专用 Buffer 中缓存时通道标识开关：
};

// ADDR = 0x581, Buffer0 配置寄存器
union BufferXCFG_UNION Buffer0CFG = {
    .BufferXTypeSel = 0x18, //Bit00~07: BufferX 缓存数据类型选择：(00H:不启用)(08H:闪变值数据)(10H:有效值数据)(18H:ADC 波形数据)
    .BufferX_LoopSel= 1,    //Bit08: BufferX 缓存方式选择位(0:单次模式)；(1:循环模式)
    .BufferX_LMSB   = 1,    //Bit09: BufferX 数据缓存大小端模式选择：0:大端；1:小端
    .BufferX_En     = 0,    //Bit10: BufferX 缓存数据使能位：0：禁止(不会清除所配置长度的 Memory 内的数据)1：使能
    .BufferX_ClrRPr = 0,    //Bit11: BufferX 单次模式读指针清 0(0:不清);(1:写 1 清 0 (该 bit 读出为 0))
};

// ADDR = 0x582, Buffer0起始地址和长度设置寄存器
union Buffer_AddrLen_UNION Buffer0_AddrLen = {
    .BufferX_Len    = 180,  //Bit00~11: Buffer0 长度，默认180个寄存器长
    .BufferX_Addr   = 0,    //Bit12~23: Buffer0 起始地址，默认地址为0
};

// ADDR = 0x583, Buffer0未读数据阈值与缓存预留长度设置寄存器
union Buffer_UnRLVL_NullNum_UNION Buffer_UnRLVL_NullNum = {
    .NullNum        =3,     //Bit00~11: BufferX 循环缓存预留长度设置寄存器 (当Buffer_Len-NullNum =UnReadLVL时，Buffer 停止缓存，仅循环模式时有效)
    .UnReadLVL      =90,    //Bit12~23: BufferX 未读数据阈值设置寄存器（UnreadNum 大于等于 UnReadLVL 时产生中断）
};

// ADDR = 0x590, 通用Buffer配置寄存器
union ComBufferCFG_UNION ComBufferCFG = {
    .ComBuff_EN     = 1,    //Bit00: ComBuffer 缓存使能位 0：禁止;1：使能
    .ComBufferLoopSel = 1,  //Bit01: ComBuffer 缓存方式选择位：0:单次模式;1:循环模式
    .ComBuff_LMSB   = 0,    //Bit02: ComBuffer 数据缓存大小端模式选择：0:大端;1:小端
    .CacheRms       = 0,    //Bit03: 有效值数据向 ComBuffer 缓存选择位：0:不缓存;1:缓存
    .CacheADC       = 1,    //Bit04: ADC 波形数据向 ComBuffer 缓存选择位：0:不缓存;1:缓存
    .Com_ClrRPr     = 0,    //Bit05: ComBuffer 单次模式读指针清 0 位：0:不清;1:写 1 清 0 (该 bit 读出为 0)    
};

// ADDR = 0x591, 通用Buffer起始地址和长度设置寄存器
union Buffer_AddrLen_UNION ComBuffer_AddrLen = {
    .BufferX_Len    = 896,  //Bit00~11: ComBuffer 长度，默认512个寄存器长
    .BufferX_Addr   = 0, //Bit12~23: ComBuffer 起始地址，默认地址为2048
};

// ADDR = 0x592, 通用Buffer未读数据阈值与缓存预留长度设置寄存器
union Buffer_UnRLVL_NullNum_UNION ComBuffer_UnRLVL_NullNum = {
    .NullNum        =3,     //Bit00~11: BufferX 循环缓存预留长度设置寄存器 (当Buffer_Len-NullNum =UnReadLVL时，Buffer 停止缓存，仅循环模式时有效)
    .UnReadLVL      =32*7,  //Bit12~23: BufferX 未读数据阈值设置寄存器（UnreadNum 大于等于 UnReadLVL 时产生中断）
};



