/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-18     IP155       the first version
 */
#ifndef APPLICATIONS_SYS_H_
#define APPLICATIONS_SYS_H_

#include <stdint.h>

#ifndef countof
#define countof(x)      (sizeof(x)/sizeof(x[0]))
#endif

#ifndef PRINT_VAR_NAME
#define PRINT_VAR_NAME(name)    (#name)
#endif

#define SQUARE(x)   (x)*(x)

#define DO_NOT_SAVE_TIME    60*8
#define POWER_DOWN_SAVE_WIN 30
extern uint32_t Power_UP_Time;
extern uint32_t Power_Down_Time;

///GSE8625-QR所有------此注释表明GSE8625-QR和GSE8625-DG-A工程的差异
//南网数研院版本，增加温度检测-在开入开出界面，增加分辨率显示240*240
#define GSE8625_NW_SYY

////TODO ::GSE8625-QR与GSE8625-DG-B(有屏)，引脚略有差异，使用DG时请定义该宏
////#define GSE8625_QR_DG
//
//// 二维码定义
//#define DEFAULT_QR_VERSION  3
//#define QR_BITMAP_PIX       (17+DEFAULT_QR_VERSION*4)
//#define QR_BITMAP_BUFSIZE   ((QR_BITMAP_PIX*QR_BITMAP_PIX+7)/8)

//数据类型
enum    data_type
{
    TYPE_I8,
    TYPE_U8,
    TYPE_I16,
    TYPE_U16,
    TYPE_I32,
    TYPE_U32,
    TYPE_FLOAT,
    TYPE_NONE,
};

//读写权限
enum
{
    _R,
    _W,
    _RW,
};

enum{
    POSITIVE_NUM,
    NEGATIVE_NUM,
};

typedef struct
{
    uint16_t    major_version_number;
    uint16_t    minor_version_number;
    uint16_t    revision_number;
    uint16_t    build_number;
}APP_Version;
extern const APP_Version g_app_version;
extern const APP_Version g_show_app_ver;

typedef struct project_date
{
    uint16_t hardware_year;     //工程编译年份
    uint16_t hardware_mon;      //工程编译月份
    uint16_t hardware_day;      //工程编译日份
}project_date;
extern project_date hardware_date;

typedef struct
{
    uint16_t    major_version_number;
    uint16_t    minor_version_number;
}ModBus_Version;
extern const ModBus_Version g_modbus_version;

typedef union
{
    uint16_t check_sta;
    struct
    {
        uint16_t check_para_sta     :1;     //参数校验状态
        uint16_t check_relay_sta    :1;     //定值校验状态

        uint16_t check_cal_sta      :1;     //校准系数校验状态
        uint16_t check_energy_sta   :1;     //电能量校验状态
        uint16_t hour_energy_sta    :1;     //整点冻结电能量校验状态
        uint16_t daily_energy_sta   :1;     //日冻结电能量校验状态

        uint16_t scap_err           :1;     //超级电容故障

//        uint16_t check_event_ki_sta :1;     //开关量变位事件校验状态
//        uint16_t check_event_ko_sta :1;     //开关动作事件校验状态
//        uint16_t check_event_relay_sta :1;  //保护事件校验状态
//        uint16_t check_event_fault_sta :1;  //故障事件校验状态
//        uint16_t check_record_sta   :1;     //录波校验状态

        uint16_t reserve            :12;    //预留
    };


}check_save_sta_typedef;

typedef struct
{
    uint16_t ver;       // 版本号
    uint16_t len;       // 配置长度，从ugain_a开始到结构体结束
    uint16_t crc16b;    // 校验和（从第一个参数开始计算，len长度）
}rcd_header;

extern check_save_sta_typedef check_save_sta;

extern char app_firmware_ver_ascll[];
extern char app_show_ver_ascll[];

void show_ctu_msg(void);

//void set_att7022e_adc_sample_enable(void);
//void set_att7022e_adc_sample_disable(void);
//uint8_t get_att7022e_adc_sample_flg(void);
//void set_call_roll_feature_msg_lock(uint8_t value);
//uint8_t get_call_roll_feature_msg_lock(void);
//uint8_t get_feature_analysis_stop_flg(void);
//void set_feature_analysis_stop_flg(uint8_t value);

int32_t SetDataFromAddr(uint8_t DataType, void *PAddr, int32_t val);
/* 从指定地址读数据 */
int32_t GetDataFromAddr(uint8_t DataType, const uint32_t *PAddr);
/* 从根据类型返回该类型字节数 */
int8_t  GetDataByteFromType(uint8_t DataType);

void show_arr(char* name, void* data, int len);

void Sys_Run_Time_Init(void);
void Sys_Power_Down_CB(void);
int32_t is_power_down(void);
int32_t is_power_down_legal_work(void);

#endif /* APPLICATIONS_SYS_H_ */
