/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-09-15     mutou       the first version
 */
#ifndef APPLICATIONS_MEAS_HT7032L_CFG_H_
#define APPLICATIONS_MEAS_HT7032L_CFG_H_

#include <stdint.h>


enum{
    r_Device_ID 		= 0x000,	    //Device_ID 读出为 0x7232A0
    r_All_Power_Pa 		= 0x001,	    //A 相全波有功功率
    r_All_Power_Pb 		= 0x002,	    //B 相全波有功功率
    r_All_Power_Pc 		= 0x003,	    //C 相全波有功功率
    r_All_Power_PtP 	= 0x004,	    //合相全波正向有功功率
    r_All_Power_PtN 	= 0x005,	    //合相全波反向有功功率
    r_All_Power_Qa 		= 0x006,	    //A 相全波无功功率
    r_All_Power_Qb 		= 0x007,	    //B 相全波无功功率
    r_All_Power_Qc 		= 0x008,	    //C 相全波无功功率
    r_All_Power_QtP 	= 0x009,	    //合相全波正向无功功率
    r_All_Power_QtN 	= 0x00A,	    //合相全波反向无功功率
    r_All_Power_Sa 		= 0x00B,	    //A 相全波视在功率
    r_All_Power_Sb 		= 0x00C,	    //B 相全波视在功率
    r_All_Power_Sc 		= 0x00D,	    //C 相全波视在功率
    r_All_Power_St 		= 0x00E,	    //合相全波视在功率
    r_All_RMS_Ua 		= 0x00F,	    //A 相全波电压有效值
    r_All_RMS_Ub 		= 0x010,	    //B 相全波电压有效值
    r_All_RMS_Uc 		= 0x011,	    //C 相全波电压有效值
    r_All_RMS_Ia 		= 0x012,	    //A 相全波电流有效值
    r_All_RMS_Ib 		= 0x013,	    //B 相全波电流有效值
    r_All_RMS_Ic 		= 0x014,	    //C 相全波电流有效值
    r_All_RMS_In 		= 0x015,	    //合线全波电流有效值
    r_RMS_Ut 			= 0x016,	    //电压矢量和有效值（全波/基波共用可选）
    r_RMS_It 			= 0x017,	    //电流矢量和有效值（全波/基波共用可选）
    r_RMS_UAB 			= 0x018,	    //AB 线电压有效值（全波/基波共用可选）
    r_RMS_UBC 			= 0x019,	    //BC 线电压有效值（全波/基波共用可选）
    r_RMS_UCA 			= 0x01A,	    //AC 线电压有效值（全波/基波共用可选）
    r_FreqUa 			= 0x01B,	    //A 相电压频率
    r_FreqUb 			= 0x01C,	    //B 相电压频率
    r_FreqUc 			= 0x01D,	    //C 相电压频率
    r_FreqU 			= 0x01E,	    //合相电压频率
    r_All_PFa 			= 0x01F,	    //A 相全波功率因数
    r_All_PFb 			= 0x020,	    //B 相全波功率因数
    r_All_PFc 			= 0x021,	    //C 相全波功率因数
    r_All_PFt 			= 0x022,	    //合相全波功率因数
    r_PhaseAngle_Ua 	= 0x023,	    //A 相电压角度（全波/基波共用可选）
    r_PhaseAngle_Ub 	= 0x024,	    //B 相电压角度（全波/基波共用可选）
    r_PhaseAngle_Uc 	= 0x025,	    //C 相电压角度（全波/基波共用可选）
    r_PhaseAngle_Ia 	= 0x026,	    //A 相电流角度（全波/基波共用可选）
    r_PhaseAngle_Ib 	= 0x027,	    //B 相电流角度（全波/基波共用可选）
    r_PhaseAngle_Ic 	= 0x028,	    //C 相电流角度（全波/基波共用可选）
    r_PhaseAngle_In 	= 0x029,	    //合线电流角度（全波/基波共用可选）
    r_All_EnergyPos_Pa 	= 0x02A,	    //A 相全波正向有功电能
    r_All_EnergyPos_Pb 	= 0x02B,	    //B 相全波正向有功电能
    r_All_EnergyPos_Pc 	= 0x02C,	    //C 相全波正向有功电能
    r_All_EnergyPos_Pt 	= 0x02D,	    //合相全波正向有功电能
    r_EnergyPos_Qa 		= 0x02E,	    //A 相正向无功电能（全波/基波共用可选）
    r_EnergyPos_Qb 		= 0x02F,	    //B 相正向无功电能（全波/基波共用可选）
    r_EnergyPos_Qc 		= 0x030,	    //C 相正向无功电能（全波/基波共用可选）
    r_EnergyPos_Qt 		= 0x031,	    //合相正向无功电能（全波/基波共用可选）
    r_Energy_Sa 		= 0x032,	    //A 相视在电能（全波/基波共用可选）
    r_Energy_Sb 		= 0x033,	    //B 相视在电能（全波/基波共用可选）
    r_Energy_Sc 		= 0x034,	    //C 相视在电能（全波/基波共用可选）
    r_Energy_St 		= 0x035,	    //合相视在电能（全波/基波共用可选）
    r_All_EnergyNeg_Pa 	= 0x036,	    //A 相全波反向有功电能
    r_All_EnergyNeg_Pb 	= 0x037,	    //B 相全波反向有功电能
    r_All_EnergyNeg_Pc 	= 0x038,	    //C 相全波反向有功电能
    r_All_EnergyNeg_Pt 	= 0x039,	    //合相全波反向有功电能
    r_EnergyNeg_Qa 		= 0x03A,	    //A 相反向无功电能
    r_EnergyNeg_Qb 		= 0x03B,	    //B 相反向无功电能
    r_EnergyNeg_Qc 		= 0x03C,	    //C 相反向无功电能
    r_EnergyNeg_Qt 		= 0x03D,	    //合相反向无功电能
    r_EnergyNeg_SaConst = 0x03E,	    //A 相视在通路的反向电能
    r_EnergyNeg_SbConst = 0x03F,	    //B 相视在通路的反向电能
    r_EnergyNeg_ScConst = 0x040,	    //C 相视在通路的反向电能
    r_EnergyNeg_StConst = 0x041,	    //合相视在通路的反向电能
    r_Fund_Power_Pa 	= 0x042,	    //A 相基波有功功率
    r_Fund_Power_Pb 	= 0x043,	    //B 相基波有功功率
    r_Fund_Power_Pc 	= 0x044,	    //C 相基波有功功率
    r_Fund_Power_PtP 	= 0x045,	    //合相基波有功正向功率
    r_Fund_Power_PtN 	= 0x046,	    //合相基波有功反向功率
    r_Fund_Power_Qa 	= 0x047,	    //A 相基波无功功率
    r_Fund_Power_Qb 	= 0x048,	    //B 相基波无功功率
    r_Fund_Power_Qc 	= 0x049,	    //C 相基波无功功率
    r_Fund_Power_QtP 	= 0x04A,	    //合相基波无功正向功率
    r_Fund_Power_QtN 	= 0x04B,	    //合相基波无功反向功率
    r_Fund_Power_Sa 	= 0x04C,	    //A 相基波视在功率
    r_Fund_Power_Sb 	= 0x04D,	    //B 相基波视在功率
    r_Fund_Power_Sc 	= 0x04E,	    //C 相基波视在功率
    r_Fund_Power_St 	= 0x04F,	    //合相基波视在功率
    r_Fund_RMS_Ua 		= 0x050,	    //A 相基波电压有效值
    r_Fund_RMS_Ub 		= 0x051,	    //B 相基波电压有效值
    r_Fund_RMS_Uc 		= 0x052,	    //C 相基波电压有效值
    r_Fund_RMS_Ia 		= 0x053,	    //A 相基波电流有效值
    r_Fund_RMS_Ib 		= 0x054,	    //B 相基波电流有效值
    r_Fund_RMS_Ic 		= 0x055,	    //C 相基波电流有效值
    r_Fund_RMS_In 		= 0x056,	    //合线基波电流有效值
    r_Fund_PFa 			= 0x057,	    //A 相基波功率因数
    r_Fund_PFb 			= 0x058,	    //B 相基波功率因数
    r_Fund_PFc 			= 0x059,	    //C 相基波功率因数
    r_Fund_PFt 			= 0x05A,	    //合相基波功率因数
    r_Fund_EnergyPos_Pa = 0x05B,	    //A 相基波正向有功电能
    r_Fund_EnergyPos_Pb = 0x05C,	    //B 相基波正向有功电能
    r_Fund_EnergyPos_Pc = 0x05D,	    //C 相基波正向有功电能
    r_Fund_EnergyPos_Pt = 0x05E,	    //合相基波正向有功电能
    r_Fund_EnergyNeg_Pa = 0x05F,	    //A 相基波反向有功电能
    r_Fund_EnergyNeg_Pb = 0x060,	    //B 相基波反向有功电能
    r_Fund_EnergyNeg_Pc = 0x061,	    //C 相基波反向有功电能
    r_Fund_EnergyNeg_Pt = 0x062,	    //合相基波反向有功电能
    r_Har_Power_Pa 		= 0x063,	    //A 相谐波有功功率
    r_Har_Power_Pb 		= 0x064,	    //B 相谐波有功功率
    r_Har_Power_Pc 		= 0x065,	    //C 相谐波有功功率
    r_Har_Power_PtP 	= 0x066,	    //合相谐波正向有功功率
    r_Har_Power_PtN 	= 0x067,	    //合相谐波反向有功功率
    r_Har_RMS_Ua 		= 0x068,	    //A 相谐波电压有效值
    r_Har_RMS_Ub 		= 0x069,	    //B 相谐波电压有效值
    r_Har_RMS_Uc 		= 0x06A,	    //C 相谐波电压有效值
    r_Har_RMS_Ia 		= 0x06B,	    //A 相谐波电流有效值
    r_Har_RMS_Ib 		= 0x06C,	    //B 相谐波电流有效值
    r_Har_RMS_Ic 		= 0x06D,	    //C 相谐波电流有效值
    r_Har_RMS_In 		= 0x06E,	    //合线谐波电流有效值
    r_Har_EnergyPos_Pa 	= 0x06F,	    //A 相谐波正向有功电能
    r_Har_EnergyPos_Pb 	= 0x070,	    //B 相谐波正向有功电能
    r_Har_EnergyPos_Pc 	= 0x071,	    //C 相谐波正向有功电能
    r_Har_EnergyPos_Pt 	= 0x072,	    //合相谐波正向有功电能
    r_Har_EnergyNeg_Pa 	= 0x073,	    //A 相谐波反向有功电能
    r_Har_EnergyNeg_Pb 	= 0x074,	    //B 相谐波反向有功电能
    r_Har_EnergyNeg_Pc 	= 0x075,	    //C 相谐波反向有功电能
    r_Har_EnergyNeg_Pt 	= 0x076,	    //合相谐波反向有功电能
    r_SPL_Ua 			= 0x080,	    //A 相电压通道 ADC 采样数据
    r_SPL_Ub 			= 0x081,	    //B 相电压通道 ADC 采样数据
    r_SPL_Uc 			= 0x082,	    //C 相电压通道 ADC 采样数据
    r_SPL_Ia 			= 0x083,	    //A 相电流通道 ADC 采样数据
    r_SPL_Ib 			= 0x084,	    //B 相电流通道 ADC 采样数据
    r_SPL_Ic 			= 0x085,	    //C 相电流通道 ADC 采样数据
    r_SPL_In 			= 0x086,	    //合线电流通道 ADC 采样数据
    r_DCVar_Ua 			= 0x087,	    //A 相电压通道 ADC 采样直流数据
    r_DCVar_Ub 			= 0x088,	    //B 相电压通道 ADC 采样直流数据
    r_DCVar_Uc 			= 0x089,	    //C 相电压通道 ADC 采样直流数据
    r_DCVar_Ia 			= 0x08A,	    //A 相电流通道 ADC 采样直流数据
    r_DCVar_Ib 			= 0x08B,	    //B 相电流通道 ADC 采样直流数据
    r_DCVar_Ic 			= 0x08C,	    //C 相电流通道 ADC 采样直流数据
    r_DCVar_In 			= 0x08D,	    //合线电流通道 ADC 采样直流数据
    r_UpdHalfWave_Ua 	= 0x08E,	    //A 相电压通道半波峰值
    r_UpdHalfWave_Ub 	= 0x08F,	    //B 相电压通道半波峰值
    r_UpdHalfWave_Uc 	= 0x090,	    //C 相电压通道半波峰值
    r_UpdHalfWave_Ia 	= 0x091,	    //A 相电流通道半波峰值
    r_UpdHalfWave_Ib 	= 0x092,	    //B 相电流通道半波峰值
    r_UpdHalfWave_Ic 	= 0x093,	    //C 相电流通道半波峰值
    r_UpdHalfWave_In 	= 0x094,	    //合线电流通道半波峰值
    r_HpRMS_Reg_Ua 		= 0x095,	    //Ua 半波有效值数据,来自 ltv&Adcpll
    r_HpRMS_Reg_Ub 		= 0x096,	    //Ub 半波有效值数据,来自 ltv&Adcpll
    r_HpRMS_Reg_Uc 		= 0x097,	    //Uc 半波有效值数据,来自 ltv&Adcpll
    r_HpRMS_Reg_Ia 		= 0x098,	    //Ia 半波有效值数据,来自 ltv&Adcpll
    r_HpRMS_Reg_Ib 		= 0x099,	    //Ib 半波有效值数据,来自 ltv&Adcpll
    r_HpRMS_Reg_Ic 		= 0x09A,	    //Ic 半波有效值数据,来自 ltv&Adcpll
    r_HpRMS_Reg_In 		= 0x09B,	    //In 半波有效值数据,来自 ltv&Adcpll
    r_PeakVpUa 			= 0x09C,	    //A 相 peak 事件期间电压最大峰值
    r_PeakVpUb 			= 0x09D,	    //B 相 peak 事件期间电压最大峰值
    r_PeakVpUc 			= 0x09E,	    //C 相 peak 事件期间电压最大峰值
    r_PeakCntUa 		= 0x09F,	    //A 相 peak 事件期间持续半周数 Q0.24
    r_PeakCntUb 		= 0x0A0,	    //B 相 peak 事件期间持续半周数 Q0.24
    r_PeakCntUc 		= 0x0A1,	    //C 相 peak 事件期间持续半周数 Q0.24
    r_SagVpUa 			= 0x0A2,	    //A 相 sag 事件期间电压最小峰值
    r_SagVpUb 			= 0x0A3,	    //B 相 sag 事件期间电压最小峰值
    r_SagVpUc 			= 0x0A4,	    //C 相 sag 事件期间电压最小峰值
    r_SagCntUa 			= 0x0A5,	    //A 相 sag 事件期间持续半周数 Q0.24
    r_SagCntUb 			= 0x0A6,	    //B 相 sag 事件期间持续半周数 Q0.24
    r_SagCntUc 			= 0x0A7,	    //C 相 sag 事件期间持续半周数 Q0.24
    r_IntVpUa 			= 0x0A8,	    //A 相 INT 事件期间电压最小峰值
    r_IntVpUb 			= 0x0A9,	    //B 相 INT 事件期间电压最小峰值
    r_IntVpUc 			= 0x0AA,	    //C 相 INT 事件期间电压最小峰值
    r_IntCntUa 			= 0x0AB,	    //A 相 INT 事件期间持续半周数 Q0.24
    r_IntCntUb 			= 0x0AC,	    //B 相 INT 事件期间持续半周数 Q0.24
    r_IntCntUc 			= 0x0AD,	    //C 相 INT 事件期间持续半周数 Q0.24
    r_OverFlowVpIa 		= 0x0AE,	    //A 相电流过流事件最大峰值
    r_OverFlowVpIb 		= 0x0AF,	    //B 相电流过流事件最大峰值
    r_OverFlowVpIc 		= 0x0B0,	    //C 相电流过流事件最大峰值
    r_OverFlowVpIn 		= 0x0B1,	    //合线电流过流事件最大峰值
    r_OverFlowCntIa 	= 0x0B2,	    //A 相电流过流事件持续半周数 Q0.24
    r_OverFlowCntIb 	= 0x0B3,	    //B 相电流过流事件持续半周数 Q0.24
    r_OverFlowCntIc 	= 0x0B4,	    //C 相电流过流事件持续半周数 Q0.24
    r_OverFlowCntIn 	= 0x0B5,	    //合线电流过流事件持续半周数 Q0.24
    r_AutoTgain_U 		= 0x0B6,	    //U 采样通道的温度增益(自动补偿开启后计算的 Tgain 增益值)
    r_AutoTgain_I 		= 0x0B7,	    //I 采样通道的温度增益(自动补偿开启后计算的 Tgain 增益值)
    r_AutoTgain_In 		= 0x0B8,	    //In 采样通道的温度增益(自动补偿开启后计算的 Tgain 增益值)
    r_FlickerUaPinst 	= 0x0B9,	    //A 相电压通道闪变 32bit 补码格式，最高位为符号位
    r_FlickerUbPinst 	= 0x0BA,	    //B 相电压通道闪变 32bit 补码格式，最高位为符号位
    r_FlickerUcPinst 	= 0x0BB,	    //C 相电压通道闪变 32bit 补码格式，最高位为符号位
    r_DFT_Value_UaReal 	= 0x0BC,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_UaImage	= 0x0BD,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_UbReal	= 0x0BE,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_UbImage	= 0x0BF,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_UcReal	= 0x0C0,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_UcImage	= 0x0C1,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_IaReal	= 0x0C2,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_IaImage	= 0x0C3,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_IbReal	= 0x0C4,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_IbImage	= 0x0C5,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_IcReal	= 0x0C6,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_IcImage	= 0x0C7,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_InReal	= 0x0C8,	    //DFT 结果， Real & image 3Byte 带符号
    r_DFT_Value_InImage	= 0x0C9,	    //DFT 结果， Real & image 3Byte 带符号
    r_TPS_Data 			= 0x0D1,	    //TPS 温度传感器转换结果
    r_Com_BAK 			= 0x0D2,	    //SPI 本次通信的备份寄存器
    r_Com_Checksum 		= 0x0D3,	    //SPI 本次通信的校验和寄存器
    r_Checksum0 		= 0x0D4,	    //校表参数的校验和。Checksum0 存放计算结果的高 10bit 。
    r_Checksum1 		= 0x0D5,	    //校表参数的校验和。Checksum1 存放计算结果的低 24bit 。
    r_Checksum2 		= 0x0D6,	    //校表参数的校验和。
    r_Noload 			= 0x100,	    //Noload 状态寄存器
    r_REV_Power 		= 0x101,	    //功率方向寄存器 REV_Power，注意和电能方向寄存器做区分。
    r_REV_Energy 		= 0x102,	    //REV_Energy 各电能通路的反向标志。
    r_P90_Power 		= 0x103,	    //P90_Power 指示当前有功/无功的功率因数太小，或者说太靠近 90 度。
    r_SignalStatus 		= 0x104,	    //信号状态寄存器。包括角度基准、相位分段区间、错序标志、失压标志、
    r_PeakSagIntIovStau	= 0x105,	    //Peak / Sag / Int / Iov 这四种事件的状态Status
    r_RST_STA 			= 0x106,	    //复位状态标志
    r_Buffer0 			= 0x180,	    //Buffer0 缓存数据寄存器，内部自增，重复读取获取内部数据.
    r_UnreadNum0 		= 0x181,	    //Buffer0 未读数据的数量寄存器
    r_Buffer1 			= 0x182,	    //Buffer1 缓存数据寄存器，内部自增，重复读取获取内部数据
    r_UnreadNum1 		= 0x183,	    //Buffer1 未读数据的数量寄存器
    r_Buffer2 			= 0x184,	    //Buffer2 缓存数据寄存器，内部自增，重复读取获取内部数据
    r_UnreadNum2 		= 0x185,	    //Buffer2 未读数据的数量寄存器
    r_Buffer3 			= 0x186,	    //Buffer3 缓存数据寄存器，内部自增，重复读取获取内部数据
    r_UnreadNum3 		= 0x187,	    //Buffer3 未读数据的数量寄存器
    r_Buffer4 			= 0x188,	    //Buffer4 缓存数据寄存器，内部自增，重复读取获取内部数据
    r_UnreadNum4 		= 0x189,	    //Buffer4 未读数据的数量寄存器
    r_ComBuffer 		= 0x18A,	    //ComBuffer 缓存数据寄存器，内部自增，重复读取获取内部数据
    r_ComB_UnreadNum 	= 0x18B,	    //ComBuffer 未读数据的数量寄存器

};

enum {
    w_All_GPa               = 0x300,   //A相全波有功功率增益(R/W)
    w_All_GPb               = 0x301,   //B相全波有功功率增益(R/W)
    w_All_GPc               = 0x302,   //C相全波有功功率增益(R/W)
    w_All_GQa               = 0x303,   //A相全波无功功率增益(R/W)
    w_All_GQb               = 0x304,   //B相全波无功功率增益(R/W)
    w_All_GQc               = 0x305,   //C相全波无功功率增益(R/W)
    w_All_GSa               = 0x306,   //A相全波视在功率增益(R/W)
    w_All_GSb               = 0x307,   //B相全波视在功率增益(R/W)
    w_All_GSc               = 0x308,   //C相全波视在功率增益(R/W)
    w_All_GphsA0            = 0x309,   //A相全波PQ方式相位校正0(R/W)
    w_All_GphsA1            = 0x30A,   //A相全波PQ方式相位校正1(R/W)
    w_All_GphsA2            = 0x30B,   //A相全波PQ方式相位校正2(R/W)
    w_All_GphsB0            = 0x30C,   //B相全波PQ方式相位校正0(R/W)
    w_All_GphsB1            = 0x30D,   //B相全波PQ方式相位校正1(R/W)
    w_All_GphsB2            = 0x30E,   //B相全波PQ方式相位校正2(R/W)
    w_All_GphsC0            = 0x30F,   //C相全波PQ方式相位校正0(R/W)
    w_All_GphsC1            = 0x310,   //C相全波PQ方式相位校正1(R/W)
    w_All_GphsC2            = 0x311,   //C相全波PQ方式相位校正2(R/W)
    w_All_PowerOffset_Pa    = 0x313,   //A相全波有功功率偏置校正(R/W)
    w_All_PowerOffset_Pb    = 0x314,   //B相全波有功功率偏置校正(R/W)
    w_All_PowerOffset_Pc    = 0x315,   //C相全波有功功率偏置校正(R/W)
    w_All_PowerOffset_Qa    = 0x316,   //A相全波无功功率偏置校正(R/W)
    w_All_PowerOffset_Qb    = 0x317,   //B相全波无功功率偏置校正(R/W)
    w_All_PowerOffset_Qc    = 0x318,   //C相全波无功功率偏置校正(R/W)
    w_All_RmsOffset_Ua      = 0x319,   //Ua全波电压有效值偏置校正(R/W)
    w_All_RmsOffset_Ub      = 0x31A,   //Ub全波电压有效值偏置校正(R/W)
    w_All_RmsOffset_Uc      = 0x31B,   //Uc全波电压有效值偏置校正(R/W)
    w_All_RmsOffset_Ia      = 0x31C,   //Ia全波电流有效值偏置校正(R/W)
    w_All_RmsOffset_Ib      = 0x31D,   //Ib全波电流有效值偏置校正(R/W)
    w_All_RmsOffset_Ic      = 0x31E,   //Ic全波电流有效值偏置校正(R/W)
    w_All_RmsOffset_In      = 0x31F,   //In全波电流有效值偏置校正(R/W)
    w_RMSOffset_Ut          = 0x320,   //合相电压有效值偏置校正(R/W)
    w_RMSOffset_It          = 0x321,   //合相电流有效值偏置校正(R/W)
    w_Fund_GPa              = 0x330,   //A相基波有功功率增益(R/W)
    w_Fund_GPb              = 0x331,   //B相基波有功功率增益(R/W)
    w_Fund_GPc              = 0x332,   //C相基波有功功率增益(R/W)
    w_Fund_GQa              = 0x333,   //A相基波无功功率增益(R/W)
    w_Fund_GQb              = 0x334,   //B相基波无功功率增益(R/W)
    w_Fund_GQc              = 0x335,   //C相基波无功功率增益(R/W)
    w_Fund_GSa              = 0x336,   //A相基波视在功率增益(R/W)
    w_Fund_GSb              = 0x337,   //B相基波视在功率增益(R/W)
    w_Fund_GSc              = 0x338,   //C相基波视在功率增益(R/W)
    w_Fund_GphsA0           = 0x339,   //A相基波PQ方式相位校正0(R/W)
    w_Fund_GphsA1           = 0x33A,   //A相基波PQ方式相位校正1(R/W)
    w_Fund_GphsA2           = 0x33B,   //A相基波PQ方式相位校正2(R/W)
    w_Fund_GphsB0           = 0x33C,   //B相基波PQ方式相位校正0(R/W)
    w_Fund_GphsB1           = 0x33D,   //B相基波PQ方式相位校正1(R/W)
    w_Fund_GphsB2           = 0x33E,   //B相基波PQ方式相位校正2(R/W)
    w_Fund_GphsC0           = 0x33F,   //C相基波PQ方式相位校正0(R/W)
    w_Fund_GphsC1           = 0x340,   //C相基波PQ方式相位校正1(R/W)
    w_Fund_GphsC2           = 0x341,   //C相基波PQ方式相位校正2(R/W)
    w_Fund_PowerOffset_Pa   = 0x343,   //A相基波有功功率偏置校正(R/W)
    w_Fund_PowerOffset_Pb   = 0x344,   //B相基波有功功率偏置校正(R/W)
    w_Fund_PowerOffset_Pc   = 0x345,   //C相基波有功功率偏置校正(R/W)
    w_Fund_PowerOffset_Qa   = 0x346,   //A相基波无功功率偏置校正(R/W)
    w_Fund_PowerOffset_Qb   = 0x347,   //B相基波无功功率偏置校正(R/W)
    w_Fund_PowerOffset_Qc   = 0x348,   //C相基波无功功率偏置校正(R/W)
    w_Fund_RmsOffset_Ua     = 0x349,   //Ua基波电压有效值偏置校正(R/W)
    w_Fund_RmsOffset_Ub     = 0x34A,   //Ub基波电压有效值偏置校正(R/W)
    w_Fund_RmsOffset_Uc     = 0x34B,   //Uc基波电压有效值偏置校正(R/W)
    w_Fund_RmsOffset_Ia     = 0x34C,   //Ia基波电流有效值偏置校正(R/W)
    w_Fund_RmsOffset_Ib     = 0x34D,   //Ib基波电流有效值偏置校正(R/W)
    w_Fund_RmsOffset_Ic     = 0x34E,   //Ic基波电流有效值偏置校正(R/W)
    w_Fund_RmsOffset_In     = 0x34F,   //In基波电流有效值偏置校正(R/W)
    w_Har_GPa               = 0x350,   //A相谐波有功功率增益(R/W)
    w_Har_GPb               = 0x351,   //B相谐波有功功率增益(R/W)
    w_Har_GPc               = 0x352,   //C相谐波有功功率增益(R/W)
    w_Har_PowerOffset_Pa    = 0x353,   //A相谐波有功功率偏置校正(R/W)
    w_Har_PowerOffset_Pb    = 0x354,   //B相谐波有功功率偏置校正(R/W)
    w_Har_PowerOffset_Pc    = 0x355,   //C相谐波有功功率偏置校正(R/W)
    w_Har_RmsOffset_Ua      = 0x356,   //Ua谐波电压有效值偏置校正(R/W)
    w_Har_RmsOffset_Ub      = 0x357,   //Ub谐波电压有效值偏置校正(R/W)
    w_Har_RmsOffset_Uc      = 0x358,   //Uc谐波电压有效值偏置校正(R/W)
    w_Har_RmsOffset_Ia      = 0x359,   //Ia谐波电流有效值偏置校正(R/W)
    w_Har_RmsOffset_Ib      = 0x35A,   //Ib谐波电流有效值偏置校正(R/W)
    w_Har_RmsOffset_Ic      = 0x35B,   //Ic谐波电流有效值偏置校正(R/W)
    w_Har_RmsOffset_In      = 0x35C,   //In谐波电流有效值偏置校正(R/W)
    w_ADCOffset_Ua          = 0x35D,   //Ua通道ADC直流偏置校正(R/W)
    w_ADCOffset_Ub          = 0x35E,   //Ub通道ADC直流偏置校正(R/W)
    w_ADCOffset_Uc          = 0x35F,   //Uc通道ADC直流偏置校正(R/W)
    w_ADCOffset_Ia          = 0x360,   //Ia通道ADC直流偏置校正(R/W)
    w_ADCOffset_Ib          = 0x361,   //Ib通道ADC直流偏置校正(R/W)
    w_ADCOffset_Ic          = 0x362,   //Ic通道ADC直流偏置校正(R/W)
    w_ADCOffset_In          = 0x363,   //In通道ADC直流偏置校正(R/W)
    w_Tgain_U               = 0x364,   //U采样通道的温度增益(R/W)
    w_Tgain_I               = 0x365,   //I采样通道的温度增益(R/W)
    w_Tgain_In              = 0x366,   //In零线电流采样通道专用温度增益(R/W)
    w_Gain_Ua               = 0x367,   //Ua采样通道增益(R/W)
    w_Gain_Ub               = 0x368,   //Ub采样通道增益(R/W)
    w_Gain_Uc               = 0x369,   //Uc采样通道增益(R/W)
    w_Gain_Ia               = 0x36A,   //Ia采样通道增益(R/W)
    w_Gain_Ib               = 0x36B,   //Ib采样通道增益(R/W)
    w_Gain_Ic               = 0x36C,   //Ic采样通道增益(R/W)
    w_Gain_In               = 0x36D,   //In采样通道增益(R/W)
    w_Digtal_gain           = 0x36E,   //数字增益(R/W)
    w_DECShift_UaH          = 0x36F,   //Ua通道移动Onebit相位校正大拍(R/W)
    w_DECShift_UbH          = 0x370,   //Ub通道移动Onebit相位校正大拍(R/W)
    w_DECShift_UcH          = 0x371,   //Uc通道移动Onebit相位校正大拍(R/W)
    w_DECShift_UaL          = 0x372,   //Ua通道移动Onebit相位校正小拍(R/W)
    w_DECShift_UbL          = 0x373,   //Ub通道移动Onebit相位校正小拍(R/W)
    w_DECShift_UcL          = 0x374,   //Uc通道移动Onebit相位校正小拍(R/W)
    w_DECShift_IaH          = 0x375,   //Ia通道移动Onebit相位校正大拍(R/W)
    w_DECShift_IbH          = 0x376,   //Ib通道移动Onebit相位校正大拍(R/W)
    w_DECShift_IcH          = 0x377,   //Ic通道移动Onebit相位校正大拍(R/W)
    w_DECShift_InH          = 0x378,   //In通道移动Onebit相位校正大拍(R/W)
    w_DECShift_IaL          = 0x379,   //Ia通道移动Onebit相位校正小拍(R/W)
    w_DECShift_IbL          = 0x37A,   //Ib通道移动Onebit相位校正小拍(R/W)
    w_DECShift_IcL          = 0x37B,   //Ic通道移动Onebit相位校正小拍(R/W)
    w_DECShift_InL          = 0x37C,   //In通道移动Onebit相位校正小拍(R/W)
    //                          0x37D~0x390 //第1-20电能通路常数功率                 x
    //                          0x391~0x398 //A,B,C,合相谐波正反向电能偏置功率           x
    //                          0x3A0~0x3C7 //A,B,C,合相（全波正向有功、全波正向无功、全波正向视在、全波反向有功、全波反向无功、全波反向视在、基波正向有功、基波反向有功、谐波正向有功、谐波反向有功）
    //                          0x3D0~0x3D2 //A,B,C相常数电压通道                      x
    w_ZXLostCFG             = 0x3D3,   //ZCNumMin/ZCNumMax/NumFund(R/W)
    w_PStart                = 0x3D4,   //起动功率设置寄存器(R/W)
    w_QStart                = 0x3D5,   //起动功率设置寄存器(R/W)
    w_HarStart              = 0x3D6,   //谐波起动设置寄存器(R/W)
    w_AVG_Energy            = 0x3D7,   //量通路平均模块点数设置(R/W)
    w_AVG_PowerREG          = 0x3D8,   //功率通路平均模块点数设置(R/W)
    w_AVG_RMS               = 0x3D9,   //分相有效值通路平均模块点数设置(R/W)
    w_AVG_RMST              = 0x3DA,   //合相有效值通路平均模块点数设置(R/W)
    w_HFConstAF             = 0x3DB,   //全波/基波电能高频脉冲HFConst(R/W)
    w_HFConstHar            = 0x3DC,   //谐波电能高频脉冲HFConst(R/W)
    w_AFDIV                 = 0x3DD,   //全波/基波电能脉冲分辨率(R/W)
    w_HarDIV                = 0x3DE,   //谐波电能脉冲分辨率(R/W)
    w_ChannelSel            = 0x3DF,   //采样通道互换与反向寄存器(R/W)
    w_PGACON                = 0x3E0,   //7路采样通道的模拟PGA控制(R/W)
    w_ADCCFG                = 0x3E1,   //系统时钟源头等ADC配置(R/W)
    w_ADCCON                = 0x3E2,   //ADC开关事件的功能开关(R/W)
    w_EMUCFG                = 0x3E3,   //计量相关配置(R/W)
    w_FilterCon             = 0x3E4,   //Rosi与常数电压寄存器(R/W)
    w_FilterCFG             = 0x3E5,   //常规滤波器系数配置(R/W)
    w_StartCFG              = 0x3E6,   //启动潜动配置(R/W)
    w_MULCfg                = 0x3E7,   //基波谐波功能配置(R/W)
    w_GainMULFund           = 0x3E8,   //基波MULGain"全-基“计算谐波时，用于补偿基波滤波器的衰减
    w_ANACFG1               = 0x3E9,   //模拟参数配置寄存器(R/W)
    w_ANACFG2               = 0x3EA,   //模拟参数配置寄存器(R/W)
    w_ANACFG3               = 0x3EB,   //模拟参数配置寄存器(R/W)
    w_ADCTM_LOAD            = 0x3EC,   //ADC数据外灌模式配置
    w_TPSCtl                = 0x3F5,   //TPS配置
    w_TPSCal                = 0x3F6,   //TPS校准
    w_FailVoltage           = 0x3F7,   //失压阈值，和ALL_RMSU的Bit[23:8]对齐(R/W)
    w_CFxRun                = 0x3F8,   //电能通路的能量累加独立使能(R/W)
    w_EnergyCon             = 0x3F9,   //计算电能的功率选择(R/W)
    w_PowerSrcCFG           = 0x3FA,   //选择用于电能累加的功率(R/W)
    w_PowerModeCFG          = 0x3FB,   //电能累加模块与功率分拣四种模式(R/W)
    w_CFCFG                 = 0x3FC,   //能量脉冲选择寄存器1(R/W)
    w_PowerPN_THO           = 0x3FD,   //分相正反向阈值寄存器(R/W)                   x
    w_PowerConstLoad        = 0x3FE,   //常数功率的Load同步指令对24路生效(R/W)      x
    w_EnergyBakLoad         = 0x3FF,   //电能与CFxCnt的备份Load指令
    w_UPeakSagCyc           = 0x400,   //sag/peak持续半周波数设置(R/W)
    w_UIntCyc               = 0x401,   //电压Int持续半周波数设置(R/W)
    w_IOVCyc                = 0x402,   //过流持续半周波数设置(R/W)
    w_PeakLVL               = 0x403,   //Upeak阈值(R/W)
    w_SagLVL                = 0x404,   //Usag阈值(R/W)
    w_IntLVL                = 0x405,   //UINT阈值(R/W)
    w_IOVLVL                = 0x406,   //电流过流OVerflow阈值(R/W)
    w_PeakLVLHys            = 0x407,   //Upeak迟滞(R/W)
    w_SagLVLHys             = 0x408,   //Usag迟滞(R/W)
    w_IntLVLHys             = 0x409,   //UINT迟滞(R/W)
    w_IOVLVLHys             = 0x40A,   //电流过流OVerflow迟滞(R/W)
    w_UZCLVL                = 0x40B,   //电压通道过零阈值(R/W)
    w_IZCLVL                = 0x40C,   //电流通道过零阈值(R/W)
    w_TU_CCOFF_A            = 0x40D,   //自动温补系数U二次项(R/W)
    w_TU_CCOFF_B            = 0x40E,   //自动温补系数U一次项(R/W)
    w_TU_CCOFF_C            = 0x40F,   //自动温补系数U常数项(R/W)
    w_TI_CCOFF_A            = 0x410,   //自动温补系数I二次项(R/W)
    w_TI_CCOFF_B            = 0x411,   //自动温补系数I一次项(R/W)
    w_TI_CCOFF_C            = 0x412,   //自动温补系数I常数项(R/W)
    w_TIn_CCOFF_A           = 0x413,   //自动温补系数In二次项(R/W)
    w_TIn_CCOFF_B           = 0x414,   //自动温补系数In一次项(R/W)
    w_TIn_CCOFF_C           = 0x415,   //自动温补系数In常数项(R/W)
    w_Iregion0              = 0x416,   //相位分段校正电流阈值0(R/W)
    w_Iregion1              = 0x417,   //相位分段校正电流阈值1(R/W)
    w_Iregion0Hys           = 0x418,   //相位分段校正电流阈值0的滞回区间(R/W)
    w_Iregion1Hys           = 0x419,   //相位分段校正电流阈值1的滞回区间(R/W)
    w_FlickerCfg            = 0x41A,   //闪变配置(R/W)
    w_FlickerUaSqrOffset    = 0x41B,   //闪变A相电压通道OFFSET(R/W)               x
    w_FlickerUbSqrOffset    = 0x41C,   //闪变B相电压通道OFFSET(R/W)               x
    w_FlickerUcSqrOffset    = 0x41D,   //闪变C相电压通道OFFSET(R/W)               x
    w_FlickerReset          = 0x41E,   //用于复位Flicker功能模块(R/W)              x
    w_RMSUt_THO             = 0x41F,   //电压矢量和阈值寄存器(R/W)
    w_RMSIt_THO             = 0x420,   //电流矢量和阈值寄存器(R/W)
    w_DECReset              = 0x421,   //DEC滤波器清零寄存器，重置DEC滤波器(R/W) x
    w_EMUWPREG              = 0x422,   //EMU的部分写保护(R/W)                        x
    w_SRSTREG               = 0x423,   //软件复位寄存器(R/W)                      x
    w_SPICfg                = 0x424,   //SPI配置寄存器                                      x
    w_HSDCCfg               = 0x425,   //HSDC配置寄存器                                             x
    w_FrameCfg              = 0x426,   //HSDC组帧寄存器                                         x
    w_EMUIE1                = 0x480,   //EMU中断使能1(R/W)                         x
    w_EMUIE2                = 0x481,   //EMU中断使能2-PeakSagIntIOV事件专用(R/W)   x
    w_EMUIE3                = 0x482,   //EMU中断使能1(R/W)                         x
    w_EMUIF1                = 0x483,   //EMU中断使能1(R/W)                         x
    w_EMUIF2                = 0x484,   //EMU中断标志2-PeakSagIntIOV事件专用(R/W)   x
    w_EMUIF3                = 0x485,   //EMU中断使能1(R/W)                         x
    w_EMUIF_EnergyPOVIF     = 0x486,   //EMU溢出中断(R/W)                          x
    w_EMUIF_EnergyNOVIF     = 0x487,   //EMU溢出中断(R/W)                          x
    w_PLL_CTRL              = 0x500,   //PLL配置寄存器
    w_PLL_Gain              = 0x501,   //用户需要保持默认(推荐)值
    w_PLL_ACC               = 0x503,   //用户需要保持默认(推荐)值
    w_SFO_EST               = 0x504,   //用户需要保持默认(推荐)值
    w_LOCK_THO              = 0x505,   //用户需要保持默认(推荐)值
    w_AMP_THO               = 0x506,   //用户需要保持默认(推荐)值
    w_TED_RSA               = 0x507,   //用户需要保持默认(推荐)值
    w_LTV_CFG               = 0x540,   //LVT模块配置寄存器
    w_SFO_Value             = 0x541,   //SFO数据
    w_DFT_CFG               = 0x543,   //Ux,Ix的右移，用户需要保持默认(推荐)值
    w_HpRMS_Ctl_U           = 0x545,   //半波有效值的过零点校正
    w_HpRMS_Ctl_I           = 0x546,   //半波有效值的过零点校正
    w_DataChnCFG            = 0x580,   //数据通道选择寄存器
    w_Buffer0CFG            = 0x581,   //Buffer0配置寄存器
    w_Buffer0_AddrLen       = 0x582,   //Buffer0起始地址和长度设置寄存器
    w_UnRLVL_NullNum0       = 0x583,   //Buffer0未读数据阈值与缓存预留长度设置寄存器
    w_Buffer1CFG            = 0x584,   //Buffer1配置寄存器
    w_Buffer1_AddrLen       = 0x585,   //Buffer1起始地址和长度设置寄存器
    w_UnRLVL_NullNum1       = 0x586,   //Buffer1未读数据阈值与缓存预留长度设置寄存器
    w_Buffer2CFG            = 0x587,   //Buffer2配置寄存器
    w_Buffer2_AddrLen       = 0x588,   //Buffer2起始地址和长度设置寄存器
    w_UnRLVL_NullNum2       = 0x589,   //Buffer2未读数据阈值与缓存预留长度设置寄存器
    w_Buffer3CFG            = 0x58A,   //Buffer3配置寄存器
    w_Buffer3_AddrLen       = 0x58B,   //Buffer3起始地址和长度设置寄存器
    w_UnRLVL_NullNum3       = 0x58C,   //Buffer3未读数据阈值与缓存预留长度设置寄存器
    w_Buffer4CFG            = 0x58D,   //Buffer4配置寄存器
    w_Buffer4_AddrLen       = 0x58E,   //Buffer4起始地址和长度设置寄存器
    w_UnRLVL_NullNum4       = 0x58F,   //Buffer4未读数据阈值与缓存预留长度设置寄存器
    w_ComBuff_CFG           = 0x590,   //通用Buffer配置寄存器
    w_ComBuffer_AddrLen     = 0x591,   //通用Buffer起始地址和长度设置寄存器
    w_UnRLVL_NullNumCom     = 0x592,   //通用Buffer未读数据阈值与缓存预留长度设置寄存器
    // 基波滤波器
    w_CompFilter_1          = 0x600,   //Comp 滤波器系数 1 寄存器
    w_CompFilter_2          = 0x601,   //Comp 滤波器系数 2 寄存器
    w_CompFilter_3          = 0x602,   //Comp 滤波器系数 3 寄存器
    w_CompFilter_4          = 0x603,   //Comp 滤波器系数 4 寄存器
    w_CompFilter_5          = 0x604,   //Comp 滤波器系数 5 寄存器

    w_MultiFilter_1         = 0x605,   //多功能滤波器系数 1 
    w_MultiFilter_2         = 0x606,   //多功能滤波器系数 2 
    w_MultiFilter_3         = 0x607,   //多功能滤波器系数 3 
    w_MultiFilter_4         = 0x608,   //多功能滤波器系数 4 
    w_MultiFilter_5         = 0x609,   //多功能滤波器系数 5 
    w_MultiFilter_6         = 0x60A,   //多功能滤波器系数 6 
    w_MultiFilter_7         = 0x60B,   //多功能滤波器系数 7 
    w_MultiFilter_8         = 0x60C,   //多功能滤波器系数 8 
    w_MultiFilter_9         = 0x60D,   //多功能滤波器系数 9 
    w_MultiFilter_10        = 0x60E,   //多功能滤波器系数 10
    w_MultiFilter_11        = 0x60F,   //多功能滤波器系数 11
    w_MultiFilter_12        = 0x610,   //多功能滤波器系数 12
    w_MultiFilter_13        = 0x611,   //多功能滤波器系数 13
    w_MultiFilter_14        = 0x612,   //多功能滤波器系数 14
    w_MultiFilter_15        = 0x613,   //多功能滤波器系数 15
    w_MultiFilter_16        = 0x614,   //多功能滤波器系数 16
    w_MultiFilter_17        = 0x615,   //多功能滤波器系数 17
    w_MultiFilter_18        = 0x616,   //多功能滤波器系数 18
    w_MultiFilter_19        = 0x617,   //多功能滤波器系数 19
    w_MultiFilter_20        = 0x618,   //多功能滤波器系数 20
    w_MultiFilter_21        = 0x619,   //多功能滤波器系数 21
    w_MultiFilter_22        = 0x61A,   //多功能滤波器系数 22
    w_MultiFilter_23        = 0x61B,   //多功能滤波器系数 23
    w_MultiFilter_24        = 0x61C,   //多功能滤波器系数 24
    w_MultiFilter_25        = 0x61D,   //多功能滤波器系数 25
    w_MultiFilter_26        = 0x61E,   //多功能滤波器系数 26
    w_MultiFilter_27        = 0x61F,   //多功能滤波器系数 27
    w_MultiFilter_28        = 0x620,   //多功能滤波器系数 28
    w_MultiFilter_29        = 0x621,   //多功能滤波器系数 29
    w_MultiFilter_30        = 0x621,   //多功能滤波器系数 30
    w_MultiFilter_31        = 0x623,   //多功能滤波器系数 31
    w_MultiFilter_32        = 0x624,   //多功能滤波器系数 32

};

// ADDR = 0x101, 功率反向标志
union REV_Power_UNION
{
    uint32_t val;
    struct{
        uint32_t Rev_AllPa         :1; //Bit00: A 相全波有功功率方向标志       0 表示为正向功率，1 表示为负向功率
        uint32_t Rev_AllPb         :1; //Bit01: B 相全波有功功率方向标志
        uint32_t Rev_AllPc         :1; //Bit02: C 相全波有功功率方向标志
        uint32_t Rev_AllPt         :1; //Bit03: 合相全波有功功率方向标志

        uint32_t Rev_AllQa         :1; //Bit04: A 相全波无功功率方向标志
        uint32_t Rev_AllQb         :1; //Bit05: B 相全波无功功率方向标志
        uint32_t Rev_AllQc         :1; //Bit06: C 相全波无功功率方向标志
        uint32_t Rev_AllQt         :1; //Bit07: 合相全波无功功率方向标志

        uint32_t Rev_FundPa        :1; //Bit08: A 相基波有功功率方向标志
        uint32_t Rev_FundPb        :1; //Bit09: B 相基波有功功率方向标志
        uint32_t Rev_FundPc        :1; //Bit10: C 相基波有功功率方向标志
        uint32_t Rev_FundPt        :1; //Bit11: 合相基波有功功率方向标志

        uint32_t Rev_FundQa        :1; //Bit12: A 相基波无功功率方向标志
        uint32_t Rev_FundQb        :1; //Bit13: B 相基波无功功率方向标志
        uint32_t Rev_FundQc        :1; //Bit14: C 相基波无功功率方向标志
        uint32_t Rev_FundQt        :1; //Bit15: 合相基波无功功率方向标志
    };
};
extern union REV_Power_UNION REV_Power;

// ADDR = 0x103, 功率因数过小标志
union P90_Power_UNION
{
    uint32_t val;
    struct{
        uint32_t P90_AllEPa         :1; //Bit00: A 相全波有功功率因数过小标志
        uint32_t P90_AllEPb         :1; //Bit01: B 相全波有功功率因数过小标志
        uint32_t P90_AllEPc         :1; //Bit02: C 相全波有功功率因数过小标志
        uint32_t P90_AllEPt         :1; //Bit03: 合相全波有功功率因数过小标志

        uint32_t P90_AllEQa         :1; //Bit04: A 相全波无功功率因数过小标志
        uint32_t P90_AllEQb         :1; //Bit05: B 相全波无功功率因数过小标志
        uint32_t P90_AllEQc         :1; //Bit06: C 相全波无功功率因数过小标志
        uint32_t P90_AllEQt         :1; //Bit07: 合相全波无功功率因数过小标志

        uint32_t P90_FundEPa        :1; //Bit08: A 相基波有功功率因数过小标志
        uint32_t P90_FundEPb        :1; //Bit09: B 相基波有功功率因数过小标志
        uint32_t P90_FundEPc        :1; //Bit10: C 相基波有功功率因数过小标志
        uint32_t P90_FundEPt        :1; //Bit11: 合相基波有功功率因数过小标志

        uint32_t P90_FundEQa        :1; //Bit12: A 相基波无功功率因数过小标志
        uint32_t P90_FundEQb        :1; //Bit13: B 相基波无功功率因数过小标志
        uint32_t P90_FundEQc        :1; //Bit14: C 相基波无功功率因数过小标志
        uint32_t P90_FundEQt        :1; //Bit15: 合相基波无功功率因数过小标志
    };
};
extern union P90_Power_UNION P90_Power;

// ADDR = 0x104, 信号状态标志
union SignalStatus_UNION
{
    uint32_t val;
    struct{
        uint32_t VoltageFailA       :1; //Bit00: 电压通道的失压状态标志 = 1 表示 A/B/C 相当前失压，失压的定义为 Urms 寄存器更新时，小于了 (FailVoltage<<8)设置的阈值
        uint32_t VoltageFailB       :1; //Bit01: 电压通道的失压状态标志 = 1 表示 A/B/C 相当前失压，失压的定义为 Urms 寄存器更新时，小于了 (FailVoltage<<8)设置的阈值
        uint32_t VoltageFailC       :1; //Bit02: 电压通道的失压状态标志 = 1 表示 A/B/C 相当前失压，失压的定义为 Urms 寄存器更新时，小于了 (FailVoltage<<8)设置的阈值
        uint32_t Mod3P3Status       :1; //Bit03: 三相系统的 3P3/3P4 模式  =0 当前系统为三相四线模式  =1 当前系统为三相三线模式
        uint32_t Iorder             :1; //Bit04: 电流错序标志
        uint32_t Uorder             :1; //Bit05: 电压错序标志

        uint32_t RegionIA           :2; //Bit06~07: RegionIx 指示各相的电流有效值，所处的相位分段的区间 (00：电流处于区域 0) (01：电流处于区域 1) (1X：电流处于区域 2)
        uint32_t RegionIB           :2; //Bit08~09:
        uint32_t RegionIC           :2; //Bit10~11:

        uint32_t ZCValid_Ua         :1; //Bit12:A 相电压过零有效标志
        uint32_t ZCValid_Ub         :1; //Bit13:B 相电压过零有效标志
        uint32_t ZCValid_Uc         :1; //Bit14:C 相电压过零有效标志
        uint32_t ZCValid_Ia         :1; //Bit15:A 相电流过零有效标志
        uint32_t ZCValid_Ib         :1; //Bit16:B 相电流过零有效标志
        uint32_t ZCValid_Ic         :1; //Bit17:C 相电流过零有效标志
        uint32_t ZCValid_In         :1; //Bit18:C 相电流过零有效标志

        uint32_t AngleBaseFlag      :3; //Bit19~21:C 角度基准参考信号状态标志 000/001/010/011/100/101/11X : ua/ub/uc/ia/ib/ic/in
    };
};

// ADDR = 0x3D4/3D5/3D6, 起动潜动阈值
union Start_UNION
{
    uint32_t val;
    struct{
        uint32_t Start          :16; //Bit00~15: PStart 初值 0x0040 QStart 初值 0x0080 HarStart 初值 0x0040
    };
};
extern union Start_UNION PStart;
extern union Start_UNION QStart;
extern union Start_UNION HarStart;

// ADDR = 0x3D7/3D8/3D9/3DA, AVG平均模块
//AVG_Energy/AVG_PowerREG/AVG_PowerRMS/AVG_RMST
union AVG_UNION
{
    uint32_t val;
};
extern union AVG_UNION AVG_Energy;
extern union AVG_UNION AVG_PowerREG;
extern union AVG_UNION AVG_PowerRMS;
extern union AVG_UNION AVG_RMST;


// ADDR = 0x3E0, 模拟PGA控制
union PGACON_UNION
{
    uint32_t val;
    struct{
        uint32_t PGAIa          :2; //Bit00~01: A 相火线电流通道 ADC 放大倍数配置:00: x1(default); 01: x2; 10: x4; 11: x8;
        uint32_t PGAIb          :2; //Bit02~03: B 相火线电流通道 ADC 放大倍数配置:00: x1(default); 01: x2; 10: x4; 11: x8;
        uint32_t PGAIc          :2; //Bit04~05: C 相火线电流通道 ADC 放大倍数配置:00: x1(default); 01: x2; 10: x4; 11: x8;
        uint32_t PGAIn          :3; //Bit06~08: 零线 相火线电流通道 ADC 放大倍数配置:00: x1(default); 01: x2; 10: x4; 11: x8;
        uint32_t PGAU           :2; //Bit9~10: 三路电压通道 ADC 放大倍数配置:00: x1(default); 01: x2; 10: x4; 11: x8;
    };
};
extern union PGACON_UNION PGACON;

// ADDR = 0x3E1, ADC配置寄存器
union ADCCFG_UNION
{
    uint32_t val;
    struct{
        uint32_t HPFON_U        :1; //Bit00: 三路 U 通道高通滤波器开关位 1：开启（ default） 0：关闭
        uint32_t HPFON_I        :1; //Bit01: 三路 I 通道高通滤波器开关位 1：开启（ default） 0：关闭
        uint32_t HPFON_In       :1; //Bit02: 零线电流 In 通道高通滤波器开关位 1：开启（ default） 0：关闭
        uint32_t OSR128         :1; //Bit03: 正常计量模式下 OSR 选择位： (Default 0 即 64)，1：选择 128
        uint32_t COMP_EN        :1; //Bit04: COMP 补偿滤波器使能0 ： 不使能 default ; 1 ：使能
        uint32_t EMUClk_Sel     :1; //Bit05: EMU 时钟控制位： 0： femu 为 5.5296M/6 = 921600(Default) 1： femu 为 5.5296M/3 = 1843200
        uint32_t ZCINTSrc_Sel   :2; //Bit06~07: 过零中断事件的数据源选择 00：高通后的数据(Default) 01： 高通前的数据 1X: 基波滤波器之后的数据
        uint32_t SPL            :3; //Bit08~10: SPL 波形更新频率选择控制位 波形更新频率为： 000：Femu/OSR/8; 001：Femu/OSR/4 ; 010：Femu/OSR/2 011 或 1XX：Femu/OSR
        uint32_t ZCd            :2; //Bit11~12: 电压电流过零中断方式选择控制位 00：正向过零中断 01：反向过零中断 1X：双向过零中断
        uint32_t WaveSel        :2; //Bit13~14: ADC 波形数据(SPL 数据)的源头选择控制位 00 ：选择 ADC 波形数据为未经高通的原始数据； DEFAULT 01 ：选择 ADC 波形数据为经过高通的数据；
        uint32_t Auto_Tc_EN     :1; //Bit15: 自动温度补偿控制位
        uint32_t AVGSrc_Sel     :1; //Bit16: 功率寄存器的平均模块 AVG_Power 数据源头选择位:
        uint32_t MODE3P3        :1; //Bit17: 电网系统配置
        uint32_t FreqSel        :1; //Bit18: 系统频率选择控制位
        uint32_t ZCSrSel        :1; //Bit19: 过零数据源和半波峰值数据源 选择位
        uint32_t SlowFreqSel    :1; //Bit20: 分相频率寄存器设置0：分相频率寄存器更新频率固定为单周波更新，1：分相频率寄存器的更新频率受 SlowFreqSel 控制
        uint32_t SlowFreqCtrl   :2; //Bit21~22: 00/ 01/ 10/ 11: 4 周波/8 周波/16 周波/32 周波
    };
};
extern union ADCCFG_UNION ADCCFG;

// ADDR = 0x3E2, ADC相关功能开关寄存器
union ADCCON_UNION
{
    uint32_t val;
    struct{
        uint32_t ADC_En_Ia      :1; //Bit00: 0：关闭（Default）,1：开启, ADC_En_Xx：Ua/Ub/Uc/Ia/Ib/Ic/In 的 ADC 通道使能位
        uint32_t ADC_En_Ib      :1; //Bit01: 0：关闭（Default）,1：开启
        uint32_t ADC_En_Ic      :1; //Bit02: 0：关闭（Default）,1：开启
        uint32_t ADC_En_In      :1; //Bit03: 0：关闭（Default）,1：开启
        uint32_t ADC_En_Ua      :1; //Bit04: 0：关闭（Default）,1：开启
        uint32_t ADC_En_Ub      :1; //Bit05: 0：关闭（Default）,1：开启
        uint32_t ADC_En_Uc      :1; //Bit06: 0：关闭（Default）,1：开启
        uint32_t CTdetEn        :1; //Bit07: CT 二次侧检测功能使能,=0：关闭 CT 二次侧检测功能，In 通道用于检测零线电流；=1：开启 CT 二次侧检测功能
        uint32_t Phase_Sel      :1; //Bit08: 相位分段校正电流有效值源头选择,0：全波电流有效值,1：基波电流有效值
        uint32_t OSR_CT         :1; //Bit09: CT 二次侧的 OSR, 0： 16 (Default), 1： 32
        uint32_t IovEn          :1; //Bit10: 0：不使能(Default),1: 使能
        uint32_t IntEn          :1; //Bit11: 0：不使能(Default),1: 使能
        uint32_t SagEn          :1; //Bit12: 0：不使能(Default),1: 使能
        uint32_t PeakEn         :1; //Bit13: 电压通道 Peak/Sag/INT 功能使能，电流通道 OverFlowing 使能 0：不使能(Default),1: 使能
        uint32_t PeakSagSrc     :1; //Bit14: Peak 、Sag 、INT 、IOV 这四种事件的数据源头
        uint32_t IRQ_Sel        :1; //Bit15: SIG 与 IRQ 管脚的输出选择
        uint32_t ADCEn_ANA_Ia   :1; //Bit16: Ia 通道 Σ-δADC 的使能开关，只作用于模拟
        uint32_t ADCEn_ANA_Ib   :1; //Bit17: Ib 通道 Σ-δADC 的使能开关，只作用于模拟
        uint32_t ADCEn_ANA_Ic   :1; //Bit18: Ic 通道 Σ-δADC 的使能开关，只作用于模拟
        uint32_t ADCEn_ANA_In   :1; //Bit19: In 通道 Σ-δADC 的使能开关，只作用于模拟
        uint32_t ADCEn_ANA_Ua   :1; //Bit20: Ua 通道 Σ-δADC 的使能开关，只作用于模拟
        uint32_t ADCEn_ANA_Ub   :1; //Bit21: Ub 通道 Σ-δADC 的使能开关，只作用于模拟
        uint32_t ADCEn_ANA_Uc   :1; //Bit22: Uc 通道 Σ-δADC 的使能开关，只作用于模拟
    };
};
extern union ADCCON_UNION ADCCON;

// ADDR = 0x3E3, EMU配置寄存器
union EMUCFG_UNION
{
    uint32_t val;
    struct{
        uint32_t ItFund_En      :1; //Bit00: 合相电流有效值源头选择 0：选择全波电流计算合相有效值（Default） 1：选择基波电流计算合相有效值
        uint32_t UtFund_En      :1; //Bit01: 合相电压有效值源头选择 0：选择全波电压计算合相有效值（Default） 1：选择基波电压计算合相有效值
        uint32_t FundLineu_En   :1; //Bit02: 线电压有效值寄存器计算源选择：0：选择全波电压信号计算线电压（Default）1：选择基波电压信号计算线电压
        uint32_t PowerSCal_Sel  :1; //Bit03: 视在功率计算方式选择：0：PQS 方式计算视在功率 1：RMS 方式计算视在功率
        uint32_t IRQMode        :1; //Bit04: IRQ 管脚中断功能输出的选择位 0：输出电平方式; 1：输出脉冲方式(脉宽宽度 64 个 Emuclk)
        uint32_t ItCfgA         :1; //Bit05: 选择 A 相电流通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
        uint32_t ItCfgB         :1; //Bit06: 选择 B 相电流通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
        uint32_t ItCfgC         :1; //Bit07: 选择 C 相电流通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
        uint32_t ItCfgN         :1; //Bit08: 选择 零线电流通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
        uint32_t UtCfgA         :1; //Bit09: 选择 A 相电压通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
        uint32_t UtCfgB         :1; //Bit10: 选择 B 相电压通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
        uint32_t UtCfgC         :1; //Bit11: 选择 C 相电压通道参与合相电流有效值的计算 0: 参与 (Default) 1:不参与
        uint32_t PtCfgA         :2; //Bit12~13: 选择某单相功率参与合相功率的计算(包括全/基/谐波，有功无功视在) (00：除 2 参与)(01：功率值取反并除2 后参与)(10：功率值除 4 后参与)(11: 不参与)
        uint32_t PtCfgB         :2; //Bit14~15: 选择某单相功率参与合相功率的计算(包括全/基/谐波，有功无功视在) (00：除 2 参与)(01：功率值取反并除2 后参与)(10：功率值除 4 后参与)(11: 不参与)
        uint32_t PtCfgC         :2; //Bit16~17: 选择某单相功率参与合相功率的计算(包括全/基/谐波，有功无功视在) (00：除 2 参与)(01：功率值取反并除2 后参与)(10：功率值除 4 后参与)(11: 不参与)
        uint32_t AutoAngBase    :1; //Bit18: 基准信号自动切换位 0；基准信号手动选择 1：基准信号自动切换
        uint32_t AngleBaseSel   :3; //Bit19~21: 角度基准信号选择位 000/001/010/011/100/101/11X : ua/ub/uc/ia/ib/ic/in
        uint32_t AngleAVGCtrl   :3; //Bit22~24: 角度寄存器更新频率选择位 000~111 分别对应 更新周期 1/2/4/8/16/32/32/32 周波
        uint32_t HarPtPNCtrl    :1; //Bit25: Har P 合相功率使能正反向功能使能 bit 0:合相功率不区分正反向，即不开启 PowerN 寄存器功能 1：使能
        uint32_t FundPtPNCtrl   :1; //Bit26: Fund P 合相功率使能正反向功能使能 bit 0:合相功率不区分正反向，即不开启 PowerN 寄存器功能 1：使能
        uint32_t AllQtPNCtrl    :1; //Bit27: All Q (含 Fund Q)合相功率使能正反向功能使能 bit 0:合相功率不区分正反向，即不开启 PowerN 寄存器功能 1：使能
        uint32_t AllPtPNCtrl    :1; //Bit28: All P 合相功率使能正反向功能使能 bit 0:合相功率不区分正反向，即不开启 PowerN 寄存器功能 1：使能
    };
};
extern union EMUCFG_UNION EMUCFG;

// ADDR = 0x3E4, Rosi与常数电压寄存器
union FilterCon_UNION {
    uint32_t val;
    struct{
        uint32_t Rosi_En_Ia     :1; //Bit00: Ia 通道的罗氏线圈使能位 0：不使能电流通道 Ia 罗氏线圈功能(default) 1：使能电流通道 Ia 罗氏线圈功能
        uint32_t Rosi_En_Ib     :1; //Bit01: Ib 通道的罗氏线圈使能位 0：不使能电流通道 Ib 罗氏线圈功能(default) 1：使能电流通道 Ib 罗氏线圈功能
        uint32_t Rosi_En_Ic     :1; //Bit02: Ic 通道的罗氏线圈使能位 0：不使能电流通道 Ic 罗氏线圈功能(default) 1：使能电流通道 Ic 罗氏线圈功能
        uint32_t Rosi_En_In     :1; //Bit03: In 通道的罗氏线圈使能位 0：不使能电流通道 In 罗氏线圈功能(default) 1：使能电流通道 In 罗氏线圈功能
        uint32_t RosiShift      :2; //Bit04~05: 四路电流罗氏线圈增益控制档 00:1 ； 01:2 ； 10:4 ； 11:8
        uint32_t PowerLpf_En    :1; //Bit06: 功率低通使能控制位 0：关闭功率通道的低通滤波器(default) 1：开启功率通道的低通滤波器
        uint32_t RmsLpf_En      :1; //Bit07: 有效值低通使能控制位 0：关闭有效值通道的低通滤波器(default) 1：开启有效值通道的低通滤波器
        uint32_t S_Pro_En       :1; //Bit08: 系统控制让 PowerS 永远大于等于 PowerP 和 PowerQ 0：不使能（Default） 1：使能
        uint32_t UconstA_En     :1; //Bit09: 常数电压有效值使能位； 0：不使能(Default)； 1：使能
        uint32_t UconstB_En     :1; //Bit10: 常数电压有效值使能位 ；0：不使能(Default)； 1：使能
        uint32_t UconstC_En     :1; //Bit11: 常数电压有效值使能位 ；0：不使能(Default)； 1：使能
        uint32_t FundZCDelay    :9; //Bit12~20: FundZCDelay 和 ZCNumMin，ZCNumMax NumFund 组合应用于过零有效
        uint32_t CNT_PT_SIGN    :5; //Bit21~25: 当分相功率小于阈值时，每 CNT_PT_SIGN 个功率点，判断一次符号pPower->AllPt_M.pos_neg_ctrl = AllPtPNCtrl
    };
};
extern union FilterCon_UNION FilterCon;

// ADDR = 0x3E5, 常规滤波器系数配置
union FilterCFG_UNION {
    uint32_t val;
    struct{
        uint32_t HpfCtrl        :3; //Bit00~02: 高通滤波器系数
        uint32_t RosiCtrl       :2; //Bit03~04: 罗氏滤波器系数
        uint32_t LPF2RMSCtrl1   :3; //Bit05~07: 低通滤波器 LPF2 第一级系数
        uint32_t LPF2RMSCtrl2   :3; //Bit08~10: 低通滤波器 LPF2 第二级系数
        uint32_t LPF2PowerCtrl1 :3; //Bit11~13: 低通滤波器 LPF2_P 第一级系数
        uint32_t LPF2PowerCtrl2 :3; //Bit14~16: 低通滤波器 LPF2_P 第二级系数
        uint32_t PH90Ctrl       :2; //Bit17~18: 基波无功 90 度移相滤波器系数
        uint32_t LPF3Ctrl       :2; //Bit19~20: LPF3 系数
    };
};
extern union FilterCFG_UNION FilterCFG_UNION;

// ADDR = 0x3E6, 起动潜动配置
union StartCFG_UNION {
    uint32_t val;
    struct{
        uint32_t Start_CFG      :2; //Bit00~01: 起动潜动选择：(00 ：功率起动方式 10)  (1 ：功率起动方式 2(Default)) (10 ：有效值起动方式 1) (11 ：有效值起动方式 2)
        uint32_t HarStart_CFG   :1; //Bit02: 谐波起动潜动可选有效值/功率 0 是功率(default)， 1 是有效值
    };
};
extern union StartCFG_UNION StartCFG;

// ADDR = 0x3E7, 基波谐波功能配置寄存器
union MULCFG_UNION {
    uint32_t val;
    struct{
        uint32_t FundHar_Func_En:1; //Bit00: 基波谐波功能的使能开关，0： Default，基波谐波功能不使能，1：基波谐波功能的使能，此时 MUL_Fund 滤波器也即使能
        uint32_t MUL_All_En     :1; //Bit01: 可读可写但无功能
        uint32_t Har_Alg_Mode   :1; //Bit02: 谐波通路的算法选择，0：选择全波减基波的方式计算谐波参数(Default),1：选择 MUL 实现谐波滤波器的方式计算谐波参数
        uint32_t MUL_Har_Shift  :3; //Bit03~05: MUL 谐波通路 Gain 配置，可配 1/2/4/8，MUL 滤波器和 All- Fund 共用一个，000: 1 倍，001: 2 倍，010: 4 倍，011 :8 倍，100: 16 倍，101/110/111 :1 倍
    };
};
extern union MULCFG_UNION MULCFG;

// ADDR = 0x3F8, 脉冲输出开关
union CFxRun_UNION
{
    uint32_t val;
    struct{
        uint32_t CFRun_All_Pa   :1; //Bit00: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_All_Pb   :1; //Bit01: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_All_Pc   :1; //Bit02: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_All_Pt   :1; //Bit03: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Qa       :1; //Bit04: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Qb       :1; //Bit05: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Qc       :1; //Bit06: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Qt       :1; //Bit07: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Sa       :1; //Bit08: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Sb       :1; //Bit09: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Sc       :1; //Bit10: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_St       :1; //Bit11: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Fund_Pa  :1; //Bit12: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Fund_Pb  :1; //Bit13: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Fund_Pc  :1; //Bit14: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Fund_Pt  :1; //Bit15: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Har_Pa   :1; //Bit16: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Har_Pb   :1; //Bit17: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Har_Pc   :1; //Bit18: 0：不累加电能； 1：使能累加电能
        uint32_t CFRun_Har_Pt   :1; //Bit19: 0：不累加电能； 1：使能累加电能
    };
};
extern union CFxRun_UNION CFxRun;

// ADDR = 0x3F9, 能量控制寄存器
union EnergyCon_UNION{
    uint32_t val;
    struct{
        uint32_t CFP            :8; //Bit00~07: 脉冲宽度配置位   Default 0x48;对应脉冲宽度为 80mS。
        uint32_t POS            :1; //Bit08: 脉冲有效电平选择位, 0：表示脉冲为高电平有效(Default) 1：表示脉冲为低电平有效
        uint32_t PtAddMode      :1; //Bit09: 分相去计算合相功率的相加方式 0 ：分相功率带符号相加计算合相功率（代数和相加）1 ：分相功率取绝对值后相加计算合相功率（绝对值相加）
        uint32_t EnergyRC_En    :1; //Bit10: 电能寄存器是否配为读后清零型 0：读后不清零 1：读后清零 Default
        uint32_t EnergySSrc_Sel :1; //Bit11: 视在电能选择 Bit 0：选择全波视在功率计算视在电能（Default） 1：选择基波视在功率计算视在电能
        uint32_t EQSel          :1; //Bit12: EnergyQ 源头选择位，参与电能计量 0：全波无功 （Default） 1：基波无功
        uint32_t PassMode_All_P :2; //Bit13~14: 功率选通模式:对功率符号判断
        uint32_t PassMode_Q     :2; //Bit15~16: 00 全通模式： Power = IN;(正负不做判断，均通过) (Default)
        uint32_t PassMode_S     :2; //Bit17~18: 01 只正模式：（只正通过） PowerP+: = IN， PowerP-: = 0
        uint32_t PassMode_Fund_P:2; //Bit19~20: 1X 只负模式：（只负通过） PowerP+: = 0， PowerP-: = IN
        uint32_t PassMode_Har_P :2; //Bit21~22: 
    };
};
extern union EnergyCon_UNION EnergyCon;

// ADDR = 0x3FB, 功率选择模式寄存器
union PowerModeCFG_UNION{
    uint32_t val;
    struct{
        uint32_t AccuMode_All_P     :2; //Bit00~01: 电能累加的四种模式：
        uint32_t AccuMode_Q         :2; //Bit02~03: 电能累加的四种模式：
        uint32_t AccuMode_S         :2; //Bit04~05: 电能累加的四种模式：
        uint32_t AccuMode_Fund_P    :2; //Bit06~07: 电能累加的四种模式：
        uint32_t AccuMode_Har_P     :2; //Bit08~09: 电能累加的四种模式：
        uint32_t PowerOVSel_AllP    :1; //Bit10: 在 AccuMode 模式 0 的前提下0： 正反电能均累加到正向能量寄存器 1： 正反电能分别累计 到正向电能寄存器和反向电能寄存器
        uint32_t PowerOVSel_Q       :1; //Bit11: 在 AccuMode 模式 0 的前提下0： 正反电能均累加到正向能量寄存器 1： 正反电能分别累计 到正向电能寄存器和反向电能寄存器
        uint32_t PowerOVSel_S       :1; //Bit12: 在 AccuMode 模式 0 的前提下0： 正反电能均累加到正向能量寄存器 1： 正反电能分别累计 到正向电能寄存器和反向电能寄存器
        uint32_t PowerOVSel_FundP   :1; //Bit13: 在 AccuMode 模式 0 的前提下0： 正反电能均累加到正向能量寄存器 1： 正反电能分别累计 到正向电能寄存器和反向电能寄存器
        uint32_t PowerOVSel_HarP    :1; //Bit14: 在 AccuMode 模式 0 的前提下0： 正反电能均累加到正向能量寄存器 1： 正反电能分别累计 到正向电能寄存器和反向电能寄存器

        uint32_t Judge90En_All_P    :1; //Bit15: 用来设定电能各自通道的 90 度判断是否使能0：不使能 ；1：使能注意
        uint32_t Judge90En_All_Q    :1; //Bit16: 用来设定电能各自通道的 90 度判断是否使能0：不使能 ；1：使能注意
        uint32_t Judge90En_All_S    :1; //Bit17: 用来设定电能各自通道的 90 度判断是否使能0：不使能 ；1：使能注意
        uint32_t Judge90En_Fund_P   :1; //Bit18: 用来设定电能各自通道的 90 度判断是否使能0：不使能 ；1：使能注意
        uint32_t Judge90En_Har      :1; //Bit19: 用来设定电能各自通道的 90 度判断是否使能0：不使能 ；1：使能注意

        uint32_t Power_Shift        :3; //Bit20~22: 脉冲(功率)加倍功能---除谐波外的功率使用000/101/110/111 :1 倍，001:2 倍 ， 010:4 倍 ， 011:8 倍， 100:16 倍
    };
};
extern union PowerModeCFG_UNION PowerModeCFG;

//ADDR = 0x424, 数据通道选择寄存器
union SPI_CFG_UNION
{
    uint32_t val;
    struct{
        uint32_t LMSB           :1; //大小端选择, 0小端，1大端，默认0
        uint32_t FiX_ON         :1; //连读模式下固定地址或地址连续控制位，0连续，1固定，默认0
        uint32_t SPI_Mode       :1; //SPI 模式选择：0/1：选择 SPI 高速/低速模式(SCLK 频率 0~10MHz)
        uint32_t CsCtrl         :1; //PI 接口 DIN 脚的内部状态，=1 表示 300k 上拉电阻；=0 为 floating
        uint32_t SclkCtrl       :1; //SPI 接口 SCLK 脚的内部状态，=1 表示 300k 上拉电阻；=0 为 floating
        uint32_t DinCtrl        :1; //SPI 接口 CS 脚的内部状态，=1 表示 300k 上拉电阻；=0 为 floating        
    };
};
extern union SPI_CFG_UNION SPI_CFG;

// ADDR = 0x480, EMU 中断使能寄存器 1
union EMUIE1_UNION
{
    uint32_t val;
    struct{
        uint32_t AllP_CFIE      :1; //Bit00: 全波有功通路 CF 脉冲中断使能，P|N 方式
        uint32_t Q_CFIE         :1; //Bit01: 
        uint32_t S_CFIE         :1; //Bit02: 
        uint32_t FundP_CFIE     :1; //Bit03: 
        uint32_t HarP_CFIE      :1; //Bit04: 谐波有功通路 CF 脉冲中断使能，P|N 方式
        uint32_t VpupdUaIE      :1; //Bit05: 
        uint32_t VpupdUbIE      :1; //Bit06: 
        uint32_t VpupdUcIE      :1; //Bit07: 
        uint32_t VpupdIaIE      :1; //Bit08: 
        uint32_t VpupdIbIE      :1; //Bit09: 
        uint32_t VpupdIcIE      :1; //Bit10: 
        uint32_t VpupdInIE      :1; //Bit11: 
        uint32_t ZCUaLostIE     :1; //Bit12: 过零丢失中断使能
        uint32_t ZCUbLostIE     :1; //Bit13:
        uint32_t ZCUcLostIE     :1; //Bit14:
        uint32_t EnergyOVIE     :1; //Bit15: 24 路共 48 个电能寄存器有某个寄存器发生了电能溢出中断使能
        uint32_t SPLUpdateIE    :1; //Bit16: SPL 寄存器的更新中断使能
        uint32_t PowerUpdateIE  :1; //Bit17: Power 寄存器的更新中断使能
        uint32_t RMSUpdateIE    :1; //Bit18: RMS 寄存器的更新中断使能
        uint32_t RMSTUpdateIE   :1; //Bit19: RMST 寄存器的更新中断使能
        uint32_t RMSUtOVIE      :1; //Bit20: RMS_It 大于 RMSIt_THO，触发 RMSItOVIF 中断
        uint32_t RMSItOVIE      :1; //Bit21: RMS_Ut 大于 RMSUt_THO，触发 RMSUtOVIF 中断
        uint32_t FlickerUpdIE   :1; //Bit22: Flicker result updated
        uint32_t LtvDftUpdIE    :1; //Bit23: LTV DFT updated full-period rms
        uint32_t HpRmsIE        :1; //Bit24: LTV Half-period rms updated
        uint32_t PLL_LOLIE      :1; //Bit25: LTV PLL loss of lock
        uint32_t PLL_LOSIE      :1; //Bit26: LTV PLL loss of signal
        uint32_t PLL_SOLIE      :1; //Bit27: LTV PLL success of lock
    };
};
extern union EMUIE1_UNION EMUIE1;

// ADDR = 0x481, EMU 中断使能寄存器 2
union EMUIE2_UNION
{
    uint32_t val;
    struct{
        uint32_t PeakUaIE       :1; // Bit00: Ux 相发生 PEAK 事件中断使能
        uint32_t PeakUbIE       :1; // Bit01: 
        uint32_t PeakUcIE       :1; // Bit02: 
        uint32_t SagUaIE        :1; // Bit03: Ux 相发生 SAG 事件中断使能    
        uint32_t SagUbIE        :1; // Bit04: 
        uint32_t SagUcIE        :1; // Bit05:     
        uint32_t UaEndIE        :1; // Bit06: Ux 相退出 Peak 或 SAG 事件中断使能    
        uint32_t UbEndIE        :1; // Bit07:     
        uint32_t UcEndIE        :1; // Bit08:     
        uint32_t INTUaIE        :1; // Bit09: Ux 发生 INT 事件中断    
        uint32_t INTUbIE        :1; // Bit10:     
        uint32_t INTUcIE        :1; // Bit11:     
        uint32_t INTUIE         :1; // Bit12: 
        uint32_t UaINTEndIE     :1; // Bit13: Ux 退出 INT 事件中断
        uint32_t UbINTEndIE     :1; // Bit14:         
        uint32_t UcINTEndIE     :1; // Bit15: 
        uint32_t IaOVIE         :1; // Bit16: Ix 发生 OV 事件中断
        uint32_t IbOVIE         :1; // Bit17: 
        uint32_t IcOVIE         :1; // Bit18: 
        uint32_t InOVIE         :1; // Bit19: 
        uint32_t IaOVEndIE      :1; // Bit20: Ix 退出 OV 事件中断
        uint32_t IbOVEndIE      :1; // Bit21: 
        uint32_t IcOVEndIE      :1; // Bit22: 
        uint32_t InOVEndIE      :1; // Bit23: 
        uint32_t ZCUaIE         :1; // Bit24: 过零中断使能
        uint32_t ZCUbIE         :1; // Bit25: 
        uint32_t ZCUcIE         :1; // Bit26: 
        uint32_t ZCIaIE         :1; // Bit27: 
        uint32_t ZCIbIE         :1; // Bit28: 
        uint32_t ZCIcIE         :1; // Bit29: 
        uint32_t ZCInIE         :1; // Bit30: 
    };
};
extern union EMUIE2_UNION EMUIE2;


// ADDR = 0x482, EMU 中断使能寄存器 3
union EMUIE3_UNION
{
    uint32_t val;
    struct{
        uint32_t Buf0_ReadIE    :1; // Bit00: 专用寄存器未读数据阈值大于设定值中断使能
        uint32_t Buf0_FullIE    :1; // Bit01:
        uint32_t Buf1_ReadIE    :1; // Bit02:
        uint32_t Buf1_FullIE    :1; // Bit03:
        uint32_t Buf2_ReadIE    :1; // Bit04:
        uint32_t Buf2_FullIE    :1; // Bit05:
        uint32_t Buf3_ReadIE    :1; // Bit06:
        uint32_t Buf3_FullIE    :1; // Bit07:
        uint32_t Buf4_ReadIE    :1; // Bit08:
        uint32_t Buf4_FullIE    :1; // Bit09:
        uint32_t ComBuf_ReadIE  :1; // Bit10:
        uint32_t ComBuf_FullIE  :1; // Bit11:
        uint32_t reserve1       :1; // Bit12:
        uint32_t reserve2       :1; // Bit13:
        uint32_t reserve3       :1; // Bit14:
        uint32_t TPSUpdateIE    :1; // Bit15:
 
    };
};
extern union EMUIE3_UNION EMUIE3;

// ADDR = 0x483, EMU 中断标志寄存器 1
union EMUIF1_UNION
{
    uint32_t val;
    struct{
        uint32_t AllP_CFIF      :1; //Bit00: 全波有功通路 CF 脉冲中断使能，P|N 方式
        uint32_t Q_CFIF         :1; //Bit01: 
        uint32_t S_CFIF         :1; //Bit02: 
        uint32_t FundP_CFIF     :1; //Bit03: 
        uint32_t HarP_CFIF      :1; //Bit04: 谐波有功通路 CF 脉冲中断使能，P|N 方式
        uint32_t VpupdUaIF      :1; //Bit05: 
        uint32_t VpupdUbIF      :1; //Bit06: 
        uint32_t VpupdUcIF      :1; //Bit07: 
        uint32_t VpupdIaIF      :1; //Bit08: 
        uint32_t VpupdIbIF      :1; //Bit09: 
        uint32_t VpupdIcIF      :1; //Bit10: 
        uint32_t VpupdInIF      :1; //Bit11: 
        uint32_t ZCUaLostIF     :1; //Bit12: 过零丢失中断使能
        uint32_t ZCUbLostIF     :1; //Bit13:
        uint32_t ZCUcLostIF     :1; //Bit14:
        uint32_t EnergyOVIF     :1; //Bit15: 24 路共 48 个电能寄存器有某个寄存器发生了电能溢出中断使能
        uint32_t SPLUpdateIF    :1; //Bit16: SPL 寄存器的更新中断使能
        uint32_t PowerUpdateIF  :1; //Bit17: Power 寄存器的更新中断使能
        uint32_t RMSUpdateIF    :1; //Bit18: RMS 寄存器的更新中断使能
        uint32_t RMSTUpdateIF   :1; //Bit19: RMST 寄存器的更新中断使能
        uint32_t RMSUtOVIF      :1; //Bit20: RMS_It 大于 RMSIt_THO，触发 RMSItOVIF 中断
        uint32_t RMSItOVIF      :1; //Bit21: RMS_Ut 大于 RMSUt_THO，触发 RMSUtOVIF 中断
        uint32_t FlickerUpdIF   :1; //Bit22: Flicker result updated
        uint32_t LtvDftUpdIF    :1; //Bit23: LTV DFT updated full-period rms
        uint32_t HpRmsIF        :1; //Bit24: LTV Half-period rms updated
        uint32_t PLL_LOLIF      :1; //Bit25: LTV PLL loss of lock
        uint32_t PLL_LOSIF      :1; //Bit26: LTV PLL loss of signal
        uint32_t PLL_SOLIF      :1; //Bit27: LTV PLL success of lock
        uint32_t PLL_4IF        :1; //Bit28: 
        uint32_t PLL_3IF        :1; //Bit29: 
        uint32_t PLL_2IF        :1; //Bit30: 
        uint32_t PLL_1IF        :1; //Bit31: 
    };
};

// ADDR = 0x484, EMU 中断标志寄存器 2
union EMUIF2_UNION
{
    uint32_t val;
    struct{
        uint32_t PeakUaIF       :1; //Bit00: A 相发生 Peak 事件中断标志
        uint32_t PeakUbIF       :1; //Bit01: B 相发生 Peak 事件中断标志
        uint32_t PeakUcIF       :1; //Bit02: C 相发生 Peak 事件中断标志
        uint32_t SagUaIF        :1; //Bit03: A 相发生 SAG 事件中断标志
        uint32_t SagUbIF        :1; //Bit04: B 相发生 SAG 事件中断标志
        uint32_t SagUcIF        :1; //Bit05: C 相发生 SAG 事件中断标志
        uint32_t UaEndIF        :1; //Bit06: A 相退出 Peak 或 SAG 事件中断标志
        uint32_t UbEndIF        :1; //Bit07: B 相退出 Peak 或 SAG 事件中断标志
        uint32_t UcEndIF        :1; //Bit08: C 相退出 Peak 或 SAG 事件中断标志
        uint32_t INTUaIF        :1; //Bit09: A 相电压发生 INT 事件中断标志
        uint32_t INTUbIF        :1; //Bit10: B 相电压发生 INT 事件中断标志
        uint32_t INTUcIF        :1; //Bit11: C 相电压发生 INT 事件中断标志
        uint32_t INTUIF         :1; //Bit12: ABC 三相都发生 INT 事件中断标志
        uint32_t UaINTEndIF     :1; //Bit13: A 相电压退出 INT 事件中断标志
        uint32_t UbINTEndIF     :1; //Bit14: B 相电压退出 INT 事件中断标志
        uint32_t UcINTEndIF     :1; //Bit15: C 相电压退出 INT 事件中断标志
        uint32_t IaOVIF         :1; //Bit16: A 相电流发生 OverFlow 事件中断标志
        uint32_t IbOVIF         :1; //Bit17: B 相电流发生 OverFlow 事件中断标志
        uint32_t IcOVIF         :1; //Bit18: C 相电流发生 OverFlow 事件中断标志
        uint32_t InOVIF         :1; //Bit19: 零线电流发生 OverFlow 事件中断标志
        uint32_t IaOVEndIF      :1; //Bit20: A 相电流退出 OverFlow 事件中断标志
        uint32_t IbOVEndIF      :1; //Bit21: B 相电流退出 OverFlow 事件中断标志
        uint32_t IcOVEndIF      :1; //Bit22: C 相电流退出 OverFlow 事件中断标志
        uint32_t InOVEndIF      :1; //Bit23: 零线电流退出 OverFlow 事件中断标志
        uint32_t ZCUaIF         :1; //Bit24: A 相电压过零中断标志
        uint32_t ZCUbIF         :1; //Bit25: B 相电压过零中断标志
        uint32_t ZCUcIF         :1; //Bit26: C 相电压过零中断标志
        uint32_t ZCIaIF         :1; //Bit27: A 相电流过零中断标志
        uint32_t ZCIbIF         :1; //Bit28: B 相电流过零中断标志
        uint32_t ZCIcIF         :1; //Bit29: C 相电流过零中断标志
        uint32_t ZCInIF         :1; //Bit30: 零线电流过零中断标志
    };
};

// ADDR = 0x485, EMU 中断标志寄存器 3
union EMUIF3_UNION
{
    uint32_t val;
    struct{
        uint32_t Buf0_ReadIF    :1; //Bit00: Buffer0 未读数量达到阈值中断标志
        uint32_t Buf0_FullIF    :1; //Bit01: Buffer0 存满中断标志
        uint32_t Buf1_ReadIF    :1; //Bit02: Buffer1 未读数量达到阈值中断标志
        uint32_t Buf1_FullIF    :1; //Bit03: Buffer1 存满中断标志
        uint32_t Buf2_ReadIF    :1; //Bit04: Buffer2 未读数量达到阈值中断标志
        uint32_t Buf2_FullIF    :1; //Bit05: Buffer2 存满中断标志
        uint32_t Buf3_ReadIF    :1; //Bit06: Buffer3 未读数量达到阈值中断标志
        uint32_t Buf3_FullIF    :1; //Bit07: Buffer3 存满中断标志
        uint32_t Buf4_ReadIF    :1; //Bit08: Buffer4 未读数量达到阈值中断标志
        uint32_t Buf4_FullIF    :1; //Bit09: Buffer4 存满中断标志
        uint32_t ComBuf_ReadIF  :1; //Bit10: ComBuffer 未读数量达到阈值中断标志
        uint32_t ComBuf_FullIF  :1; //Bit11: ComBuffer 存满中断标志
        uint32_t reserve1       :1; //Bit12:
        uint32_t reserve2       :1; //Bit13:
        uint32_t reserve3       :1; //Bit14:
        uint32_t TPSUpdateIF    :1; //Bit15: TPS Code 更新中断标志
    };
};


// ADDR = 0x500, 工频同步系统配置寄存器
union PLL_CTRL_UNION{
    uint32_t val;
    struct{
        uint32_t PLL_Enable     :1; //Bit00: PLL 使能，0:Disable(Default) ; 1:Enable
        uint32_t PLL_Freeze     :1; //Bit01: PLL 冻结标志位，0 = PLL 更新，1 = PLL 冻结 ，可读可写
        uint32_t PLL_Reset      :1; //Bit02: PLL 复位功能 Bit，写入 1 则复位 PLL 模块，但是该寄存器读出仍为 0
        uint32_t PLL_Source     :2; //Bit03~04: PLL 输入源选择，00/01/10/11: UA/Ub/UC/UA --Default 00
        uint32_t PLL_Manual_Sfo :1; //Bit05: PLL SFO 填入方式，0 = 自动 Default，1 = 手动
        uint32_t PLL_Locked     :1; //Bit06: PLL 锁定状态，该 Bit 不能写，0=UnLock ，1=Lock
    };
};
extern union PLL_CTRL_UNION PLL_CTRL;

// ADDR = 0x540, LTV模块配置寄存器
union LTV_CFG_UNION{
    uint32_t val;
    struct{
        uint32_t LTV_Enable     :1; //Bit00: LTV 使能,0:不使能(Default) ; 1:使能
        uint32_t LTV_Reset      :1; //Bit01: LTV 复位,0:保持状态(Default) ;1:写入 1 复位 LTV
        uint32_t LTV_UaEn       :1; //Bit02: A 相电压 LTV 的通道使能位
        uint32_t LTV_UbEn       :1; //Bit03: B 相电压 LTV 的通道使能位
        uint32_t LTV_UcEn       :1; //Bit04: C 相电压 LTV 的通道使能位
        uint32_t LTV_IaEn       :1; //Bit05: A 相电流 LTV 的通道使能位
        uint32_t LTV_IbEn       :1; //Bit06: B 相电流 LTV 的通道使能位
        uint32_t LTV_IcEn       :1; //Bit07: C 相电流 LTV 的通道使能位
        uint32_t LTV_InEn       :1; //Bit08: 零线电流 LTV 的通道使能位,0:不使能 (Default) ;1:使能
        uint32_t SyncoutEn      :1; //Bit09: sync out 使能开关， syncout 是否输出结果的使能开关,0:不使能(Default) ; 1:使能
        uint32_t SyncoutRate    :3; //Bit10~12: SyncOut 输出的数据源选择：(000:256点/每周波)(001:128点/每周波)(010:1024点/每10周波(用于50Hz系统间谐波))(011:1024点/每12周波(用于60Hz系统间谐波))(100:64点/每周波)...
        uint32_t LTV_DFTEn      :1; //Bit13: LTV 的 DFT 结果输出使能,0:不使能(Default) ;1:使能
        uint32_t LTV_Dislpf     :1; //Bit14: LTV 低通控制位,0: 使能,1: 不使能(Default) 注意默认是 LPF 关闭的;
        uint32_t Sfo_En         :1; //Bit15: SFO 使能,0 ：SFO Bypass，1：正常使用 （init 时要配 1）
        uint32_t RmsUpdHp       :1; //Bit16: 全波 RMS 计算每半周波更新一次的功能使能 Bit,0: Default 半波有效值每半个周波更新一次,1: 全波有效值每半个周波更新一次
    };
};
extern union LTV_CFG_UNION LTV_CFG;


// ADDR = 0x580, 数据通道选择寄存器
union DataChnCFG_UNION
{
    uint32_t val;
    struct{
        uint32_t RmsUa_Opt      :1; //Bit00: A 相电压有效值是否缓存选择位：0:不缓存； 1:缓存
        uint32_t RmsUb_Opt      :1; //Bit01:
        uint32_t RmsUc_Opt      :1; //Bit02:
        uint32_t RmsIa_Opt      :1; //Bit03: A 相电流有效值是否缓存选择位：0:不缓存； 1:缓存
        uint32_t RmsIb_Opt      :1; //Bit04: 
        uint32_t RmsIc_Opt      :1; //Bit05:
        uint32_t RmsIn_Opt      :1; //Bit06:
        uint32_t RmsSrcSel      :1; //Bit07: 有效值缓存数据源选择位：0:半波更新的全波/半波有效值；1:全波有效值(更新频率同有效值寄存器)
        uint32_t ADCUa_Opt      :1; //Bit08: A 相电压波形数据是否缓存选择位：0:不缓存； 1:缓存
        uint32_t ADCUb_Opt      :1; //Bit09:
        uint32_t ADCUc_Opt      :1; //Bit10:
        uint32_t ADCIa_Opt      :1; //Bit11: A 相电流波形数据是否缓存选择位：0:不缓存； 1:缓存
        uint32_t ADCIb_Opt      :1; //Bit12: 
        uint32_t ADCIc_Opt      :1; //Bit13:
        uint32_t ADCIn_Opt      :1; //Bit14:
        uint32_t ADCSrcSel      :1; //Bit15: ADC 波形缓存数据源选择位, 0:SPL 波形数据；1:工频同步波形数据
        uint32_t PinstUa_Opt    :1; //Bit16: A 相电压闪变数据是否缓存选择位：0:不缓存； 1:缓存
        uint32_t PinstUb_Opt    :1; //Bit17: 
        uint32_t PinstUc_Opt    :1; //Bit18: 
        uint32_t ADC_BW         :1; //Bit19: ADC 波形数据在专用 Buffer 中缓存数据位宽选择：0:24bit；1:16bit
        uint32_t ADC_ChnID_On   :1; //Bit20: ADC 波形数据在专用 Buffer 中缓存时通道标识开关（仅24bit 缓存格式时有效）：
        uint32_t PinstChnID_On  :1; //Bit21: 闪变数据通道标识开关：
        uint32_t Rms_ChnID_On   :1; //Bit22: RMS 数据在专用 Buffer 中缓存时通道标识开关：
    };
};
extern union DataChnCFG_UNION DataChnCFG;


// ADDR = 0x581/584/587/58A/58D, Buffer0/1/2/3/4 配置寄存器
union BufferXCFG_UNION
{
    uint32_t val;
    struct{
        uint32_t BufferXTypeSel     :8; //Bit00~07: BufferX 缓存数据类型选择：(00H:不启用)(08H:闪变值数据)(10H:有效值数据)(18H:ADC 波形数据)
        uint32_t BufferX_LoopSel    :1; //Bit08: BufferX 缓存方式选择位(0:单次模式)；(1:循环模式)
        uint32_t BufferX_LMSB       :1; //Bit09: BufferX 数据缓存大小端模式选择：0:大端；1:小端
        uint32_t BufferX_En         :1; //Bit10: BufferX 缓存数据使能位：0：禁止(不会清除所配置长度的 Memory 内的数据)1：使能
        uint32_t BufferX_ClrRPr     :1; //Bit11: BufferX 单次模式读指针清 0(0:不清);(1:写 1 清 0 (该 bit 读出为 0))
    };
};
extern union BufferXCFG_UNION Buffer0CFG;

// ADDR = 0x582/585/588/58B/58E, Buffer0/1/2/3/4起始地址和长度设置寄存器
union Buffer_AddrLen_UNION
{
    uint32_t val;
    struct{
        uint32_t BufferX_Len     :12; //Bit00~11: BufferX 长度
        uint32_t BufferX_Addr    :12; //Bit12~23: BufferX 起始地址
    };
};

// ADDR = 0x583/586/589/58C/58F, Buffer0/1/2/3/4未读数据阈值与缓存预留长度设置寄存器
union Buffer_UnRLVL_NullNum_UNION
{
    uint32_t val;
    struct{
        uint32_t NullNum        :12; //Bit00~11: BufferX 循环缓存预留长度设置寄存器 (当Buffer_Len-NullNum =UnReadLVL时，Buffer 停止缓存，仅循环模式时有效)
        uint32_t UnReadLVL      :12; //Bit12~23: BufferX 未读数据阈值设置寄存器（UnreadNum 大于等于 UnReadLVL 时产生中断）
    };
};

// ADDR = 0x590, 通用Buffer配置寄存器
union ComBufferCFG_UNION
{
    uint32_t val;
    struct{
        uint32_t ComBuff_EN     :1;  //Bit00: ComBuffer 缓存使能位 0：禁止;1：使能
        uint32_t ComBufferLoopSel :1;//Bit01: ComBuffer 缓存方式选择位：0:单次模式;1:循环模式
        uint32_t ComBuff_LMSB   :1;  //Bit02: ComBuffer 数据缓存大小端模式选择：0:大端;1:小端
        uint32_t CacheRms       :1;  //Bit03: 有效值数据向 ComBuffer 缓存选择位：0:不缓存;1:缓存
        uint32_t CacheADC       :1;  //Bit04: ADC 波形数据向 ComBuffer 缓存选择位：0:不缓存;1:缓存
        uint32_t Com_ClrRPr     :1;  //Bit05: ComBuffer 单次模式读指针清 0 位：0:不清;1:写 1 清 0 (该 bit 读出为 0)
    };
};
extern union ComBufferCFG_UNION ComBufferCFG;

// ADDR = 0x591, 通用Buffer起始地址和长度设置寄存器
extern union Buffer_AddrLen_UNION ComBuffer_AddrLen;
// ADDR = 0x592, 通用Buffer未读数据阈值与缓存预留长度设置寄存器
extern union Buffer_UnRLVL_NullNum_UNION ComBuffer_UnRLVL_NullNum;



#endif /* APPLICATIONS_MEAS_HT7032L_CFG_H_ */
