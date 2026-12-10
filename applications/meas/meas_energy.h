/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-31     IP155       the first version
 */
#ifndef APPLICATIONS_MEAS_MEAS_ENERGY_H_
#define APPLICATIONS_MEAS_MEAS_ENERGY_H_

#include <stdint.h>
#include "sys.h"
#include <time.h>


/* 四象限无功电能 */
#define FUNC_4_Q                1
/* 整点冻结功能 */
#define FUNC_HOUR_FROZEN        1
/* 日冻结功能 */
#define FUNC_DAILY_FROZEN       1
/* 组合无功功能 */
#define FUNC_COM_EQ             1

/* 相位枚举 */
enum
{
    PH_A, PH_B, PH_C, PH_T, PH_MAX,
};
/* 电能量枚举 */
enum{
    EPA, EPB, EPC, EPT, R_EPA, R_EPB, R_EPC, R_EPT,
    EQA, EQB, EQC, EQT, R_EQA, R_EQB, R_EQC, R_EQT,
    ESA, ESB, ESC, EST, R_ESA, R_ESB, R_ESC, R_EST,
    E_MAX,
};
/* 四象限枚举 */
enum
{
    Q_1, Q_2, Q_3, Q_4, Q_MAX,
};

#define POWERENERGY_RCD_VERSION         1

#pragma pack(1)

///* 日冻结电量 */
//typedef struct
//{
//    time_t frozen_time;     //日冻结时间，UNIX时间戳(本地时间)
//
//    uint32_t ep_t;    //合相正向有功总电能
//    uint32_t r_ep_t;  //合相反向有功总电能
//
//    uint8_t frozen_state;
//}DailyFrozenPower;

typedef struct
{
    rcd_header hdr;
    // 正向电能
    uint32_t ep_a;          //A相有功电能
    uint32_t ep_b;          //B相有功电能
    uint32_t ep_c;          //C相有功电能
    uint32_t ep_t;          //合相有功电能
    uint32_t eq_a;          //A相无功电能
    uint32_t eq_b;          //B相无功电能
    uint32_t eq_c;          //C相无功电能
    uint32_t eq_t;          //合相无功电能
    uint32_t es_a;          //A相视在电能
    uint32_t es_b;          //B相视在电能
    uint32_t es_c;          //C相视在电能
    uint32_t es_t;          //合相视在电能

    // 反向电能
    uint32_t r_ep_a;          //A相有功电能
    uint32_t r_ep_b;          //B相有功电能
    uint32_t r_ep_c;          //C相有功电能
    uint32_t r_ep_t;          //合相有功电能
    uint32_t r_eq_a;          //A相无功电能
    uint32_t r_eq_b;          //B相无功电能
    uint32_t r_eq_c;          //C相无功电能
    uint32_t r_eq_t;          //合相无功电能
    uint32_t r_es_a;          //A相反向视在电能
    uint32_t r_es_b;          //B相反向视在电能
    uint32_t r_es_c;          //C相反向视在电能
    uint32_t r_es_t;          //反向视在电能

    /* 四象限无功 */
    uint32_t e_4q[Q_MAX][PH_MAX];        //四象限无功

    //新增尖峰平谷电能值
    uint32_t ep_Sharp;              //尖正向有功电能
    uint32_t ep_Peak;               //峰正向有功电能
    uint32_t ep_Flat;               //平正向有功电能
    uint32_t ep_Valley;             //谷正向有功电能

    uint32_t r_ep_Sharp;              //尖反向有功电能
    uint32_t r_ep_Peak;               //峰反向有功电能
    uint32_t r_ep_Flat;               //平反向有功电能
    uint32_t r_ep_Valley;             //谷反向有功电能

    /* 日冻结电量 */
//    DailyFrozenPower g_daily_frozen_power;
}PowerEnergy;

// 环形记录区中的记录摘要
struct energyDetail
{
    rcd_header hdr;
    uint16_t allCnt;        // flash中一共有多少条记录
    uint16_t singleSize;    // 单条记录的大小
    uint16_t headIdx;       // flash记录中，第一条记录的启动偏移
    uint16_t tailIdx;       // flash记录中，最后一条记录的启动偏移
    uint32_t crc32;         // 记录区的CRC32值
};

#define HOUR_FROZEN_ENERGY_STR_VER     1
/* 整点冻结结构体 */
struct hour_frozen_energy
{
    time_t time;      //整点冻结时间
    uint32_t ep_t;    //合相正向有功总电能
    uint32_t r_ep_t;  //合相反向有功总电能
};

#define DAILY_FROZEN_ENERGY_STR_VER     1
/* 日冻结结构体 */
struct daily_frozen_energy
{
    time_t time;        //日冻结时间
    uint32_t ep_t;      //合相正向有功总电能
    uint32_t r_ep_t;    //合相反向有功总电能
    uint32_t com1_eqt;  //日冻结组合无功1
    uint32_t com2_eqt;  //日冻结组合无功2
    uint32_t e_4q_1;    //日冻结第一象限无功电能
    uint32_t e_4q_2;    //日冻结第二象限无功电能
    uint32_t e_4q_3;    //日冻结第三象限无功电能
    uint32_t e_4q_4;    //日冻结第四象限无功电能

    int32_t     p_t;        //总有功功率
    int32_t     p_a ;        //A相有功功率
    int32_t     p_b;        //B相有功功率
    int32_t     p_c;        //C相有功功率

    int32_t     q_t;        //总无功功率
    int32_t     q_a;        //A相无功功率
    int32_t     q_b;        //B相无功功率
    int32_t     q_c;        //C相无功功率
};

struct com_eq
{
    int32_t com1_eqt[PH_MAX];       //无功组合方式1特征字
    int32_t com2_eqt[PH_MAX];       //无功组合方式2特征字
};

/* 电能量圈数 */
struct meas_energy_reg
{
    uint32_t ep[PH_MAX];    // 正向有功圈数
    uint32_t eq[PH_MAX];    // 正向无功圈数
    uint32_t es[PH_MAX];    // 正向视在圈数
    uint32_t r_ep[PH_MAX];  // 反向有功圈数
    uint32_t r_eq[PH_MAX];  // 反向无功圈数
    uint32_t r_es[PH_MAX];  // 反向视在圈数

    uint32_t all_es[PH_MAX];    // 总视在圈数=正向视在圈数+反向视在圈数

    //用于四象限无功计算，正向+反向无功圈数，配合有功、无功功率方向计算四想想无功
    uint32_t eqt[PH_MAX];    // 正向+反向无功圈数
    union
    {
        uint32_t powerDir;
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
    uint8_t  com1_eq_bit;   // 无功组合方式1特征字
    uint8_t  com2_eq_bit;   // 无功组合方式2特征字
    union{
        uint32_t ops;
        struct{
            uint32_t save_immediately   :1;     // 立即存储标志位
            uint32_t reserve            :31;
        };
    };
};

typedef struct
{
    uint32_t last_circle;           //上一次读取的圈数
    uint32_t last_delta_circle;     //上一次变化的圈数
    uint32_t last_get_circle_time;  //上一次获取圈数的时间戳（目前使用的系统时间tick）
}e_last_record;

/* 电能量累计变量 */
typedef struct
{
    e_last_record last_record;      //上一次的记录
    uint8_t  DeltaCircle;        //剩余没有参数计算的正向圈数
//    uint8_t  NegDeltaCircle;        //剩余没有参与计算的反向圈数
}EnergyCalaTypeDef;

/* 四象限无功累计变量 */
typedef struct
{
    e_last_record last_record;      //上一次的记录
    uint8_t  circle_delta_1;        //一象限剩余圈数
    uint8_t  circle_delta_2;        //二象限剩余圈数
    uint8_t  circle_delta_3;        //三象限剩余圈数
    uint8_t  circle_delta_4;        //四象限剩余圈数
}four_quadrant_cal;


struct energy_cir
{
    rcd_header hdr;
    uint8_t  DeltaCircle[E_MAX];         //剩余没有参数计算的正向圈数

    uint8_t  circle_delta_1[PH_MAX];        //一象限剩余圈数
    uint8_t  circle_delta_2[PH_MAX];;       //二象限剩余圈数
    uint8_t  circle_delta_3[PH_MAX];;       //三象限剩余圈数
    uint8_t  circle_delta_4[PH_MAX];;       //四象限剩余圈数
};

#pragma pack()

extern PowerEnergy     g_power_energy;
extern struct com_eq g_com_eq;         //无功组合，不需要存储


int daily_frozen_save(void);

int daily_frozen_load(void);
/* 获取上n次日冻结数据 */
struct daily_frozen_energy daily_frozen_get(uint8_t n);
void daily_frozen_energy_clear(void);

int hour_frozen_save(void);
int hour_frozen_load(void);
/* 获取上n次整点冻结数据 */
struct hour_frozen_energy hour_frozen_get(uint8_t n);
void hour_frozen_energy_clear(void);

/* 电能量圈数保存 */
int enenrgy_circle_save(void);
/* 电能量圈数校验 */
int energy_circle_check(void);

void ATT7022E_SaveEnergy(void);
void energy_per_save(uint8_t save_flg);

int power_energy_check(void);
void att7022e_set_all_energy_zero(void);
void ATT7022E_Set_E_Reg(struct meas_energy_reg *p_meas_energy_reg);

#endif /* APPLICATIONS_MEAS_MEAS_ENERGY_H_ */
