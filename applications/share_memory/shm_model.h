#ifndef SHM_MODEL_H
#define SHM_MODEL_H

#include "base_struct.h"
#pragma pack(4)


/**********模型区共享内存结构************/
//设备信息
typedef struct
{
    CHAR    name[MAX_STRING_LEN];           //装置型号,设备名
    CHAR    desc[MAX_STRING_LEN];           //装置名称
    CHAR    version[MAX_STRING_LEN];        //版本信息
    CHAR    date[MAX_STRING_LEN];           //日期
    CHAR    crc[MAX_STRING_LEN];            //校验码

    WORD    para[CN_PARA_NUM];              //预留参数定值，不支持定值修改的参数放于此处
}tdsDeviceInfo;



//遥测量模型
typedef struct
{
    CHAR    ch_id[CHAR_MAX_LEN];                //通道名，非必需，字母
    WORD    ch_attr;                            //DB1:信号上送标志(信号上送者需做遥信变位判断),DB3:是否上送相角，若上送相角且需单独上送，则用ch_id后加“_ang”
    CHAR    unit[CHAR_MAX_LEN];                 //通道单位（比如 kV， V， kA， A），字母
    CHAR    calibration_k_id[CHAR_MAX_LEN];     //遥测校准乘系数，对应定值模型的key，为遥测整定参数，为空时表面无需精度校准，不应针对采样值校准，应针对具体遥测校准
    CHAR    calibration_b_id[CHAR_MAX_LEN];     //遥测校准加系数，对应定值模型的key，为遥测整定参数，为空时表面无需精度校准，不应针对采样值校准，应针对具体遥测校准
    CHAR    change_set_id[CHAR_MAX_LEN];        //遥测死区门槛系数，对应定值模型的key，为遥测整定参数，为空时表面无需精度校准，不应针对采样值校准，应针对具体遥测校准
}tdsMeasureInfo;


//跳闸矩阵配置，用于配置遥控及事件对应出口
typedef struct
{
    WORD    matrix1;                       //出口配置1，每一个bit位对应TripInfo表中的第0-31个出口是否配置
    WORD    matrix2;                       //出口配置2，每一个bit位对应TripInfo表中的第32-63个出口是否配置
    WORD    matrix3;                       //出口配置3，每一个bit位对应TripInfo表中的第64-95个出口是否配置
    WORD    matrix4;                       //出口配置4，每一个bit位对应TripInfo表中的第96-127个出口是否配置
    WORD    light;                         //出口点灯配置，每一个bit位对应一个硬件灯
}tdsTripMatrix;


//事件模型
typedef struct
{
    CHAR                ch_id[CHAR_MAX_LEN];            //通道名，字母
    WORD                ch_attr;                       //DB1:信号上送标志(信号上送者需做遥信变位判断)，DB2:录波标志，DB15:启动录波标志
    tdsTripMatrix       matrix;                         //事件对应出口矩阵
}tdsEvtInfo;

//定值模型
typedef struct
{
    CHAR                ch_id[CHAR_MAX_LEN];            //通道名，字母
    WORD                ch_attr;                        //定值类型,分组与不分组，0x08:不分组定值
    CHAR                type[CHAR_MAX_LEN];             //定值数据类型,NULL,CTL,CUR,VOL,IMP,ANG,TIME
    FLOAT               coe_ret;                        //定值返回系数

    FLOAT               min_val;                        //最小值
    FLOAT               max_val;                        //最大值
    FLOAT               default_val;                    //缺省值
    FLOAT               step_val;                       //步长
    CHAR                ch_secIn[CHAR_MAX_LEN];         //关联的二次电流额定值通道名，字母
    CHAR                unit[CHAR_MAX_LEN];             //定值单位
}tdsSettingInfo;


//装置模型
typedef struct
{
    tdsDeviceInfo       deviceInfo;                              //模型头配置

    /**************************采集区**************************************/
    //tdsAnalogInfo       analogInfo[CN_ANALOG_CHNL_MAX];         //采样值模型
    /**************************三遥区**************************************/
    tdsMeasureInfo      measure_8100_Info[CN_8100_VECTOR_CHNL_MAX];   //8100采样核遥测模型

    tdsMeasureInfo      measure_860_Info[CN_8600_VECTOR_CHNL_MAX]; //860采样遥测模型

    //tdsYKInfo           ykInfo[CN_YK_CHNL_MAX];                     //遥控模型

    /**************************定值区**************************************/
	tdsSettingInfo      settingInfo1[CN_SET_CHNL_MAX];                    //定值模型
	tdsSettingInfo      settingInfo2[CN_SET_CHNL_MAX];                    //定值模型
    tdsSettingInfo      settingInfo3[CN_SET_CHNL_MAX];                    //定值模型

    /**************************事件区**************************************/
    tdsEvtInfo          actInfo[CN_ACT_CHNL_MAX];                       //动作事件模型
    tdsEvtInfo          almInfo[CN_ALM_CHNL_MAX];                       //告警事件模型
}tdsShmModle;



#endif // SHM_MODEL_H
