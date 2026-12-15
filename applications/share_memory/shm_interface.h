#ifndef SHM_INTERFACE_H
#define SHM_INTERFACE_H
#include "shm_struct.h"

/************共享内存创建及连接接口***************/
enum EN_CHECK_SHM_ERROR_CODE_
{
    EN_CHECK_SHM_OK = 0,
    EN_CHECK_SHM_ERR_NULL,
    EN_CHECK_SHM_ERR_MAGIC,
    EN_CHECK_SHM_ERR_VERSION,
    EN_CHECK_SHM_ERR_SIZE,

    EN_CHECK_SHM_ERR_MODLE_OFFSET,
    EN_CHECK_SHM_ERR_MODLE_SIZE,

    EN_CHECK_SHM_ERR_8600_DATA_OFFSET,
    EN_CHECK_SHM_ERR_8600_DATA_SIZE,
};

enum EN_CORE_TYPE_
{
    EN_CORE_DEFAULT = 0,            //缺省
    EN_CORE_8100,                   //CK8100
    EN_CORE_8101,                   //CK8101
    EN_CORE_8600,                   //CK8600
};

enum EN_CREATE_TYPE_
{
    EN_CREATE_UP = 0,            //上电
    EN_CREATE_RESET,             //复位
};

/**创建共享内存，首先校验hdr部分，若校验不通过则初始化hdr，若通过则直接复用**/
BYTE create_shm(void * pShmFrame);

/**连接共享内存，并返回校验hdr结果**/
BYTE connect_shm(void * pShmFrame);

/************上电时间更新和读取接口**************/
/*
 *  更新上电时间
 *  入口参数1：core对应枚举EN_UPTIME_CORE
 *  入口参数2：time对应上电时间
*/
void updateResetTime(BYTE core,DWORD time);

/*
 *  获取上电时间
 *  入口参数：core对应枚举EN_UPTIME_CORE
 *  返回值：time上电时间
*/
DWORD getResetTime(BYTE core);

//当前时间更新及读取
void updateNowTime(DWORD time);

DWORD getNowTime();

/************共享内存模型交互类接口**************/

/**获取模型装置信息的指针**/
tdsDeviceInfo * getDeviceInfo();
tdsMeasureInfo *getMeasure8100Info(unsigned short index);
tdsMeasureInfo *getMeasure860Info(unsigned short index);
tdsSettingInfo  *   getSettingInfo1(WORD index);
tdsSettingInfo  *   getSettingInfo2(WORD index);
tdsSettingInfo  *   getSettingInfo3(WORD index);
tdsEvtInfo  *   getActInfo(WORD index);
tdsEvtInfo  *   getAlmInfo(WORD index);

/*
 * 名称id换索引index
 */
unsigned short getMeasure8100Index(char *id);
unsigned short getMeasure860Index(char *id);
WORD getSetting1Index(CHAR * id);
WORD getSetting2Index(CHAR * id);
WORD getSetting3Index(CHAR * id);
WORD getActIndex(CHAR * id);
WORD getAlmIndex(CHAR * id);


/************实时数据区更新数据以及读值接口**************/
/*  采样核同步采样部分   */
tdsSmpADFrame   *   get_8100_sample_frame();
BOOL				get_8100_sample_frame_is_full();

/*  采样核遥测遥信出口计算部分   */
tds8100CalcFrame    *   get_8100_calc_frame();
tds8100Calc *   get_8100_last_calc();

tds860CalcFrame    *   get_860_calc_frame();
tds860Calc *   get_860_last_calc();

//tdsEnergyFrame  * get_energy_frame();


/*  计算核事件记录部分   */
tdsActAlmFrame  *   get_8100_act_frame();
tdsActAlmFrame  *   get_8100_alm_frame();

/*  获取管理核共享内存指针  */
tds8600DataFrame    *   get_8600_data_frame();

/************应用接口封装**************/
enum EN_SHM_DATA_TYPE_
{
    EN_SHM_DATA_DEFAULT = 0,            //缺省
    EN_SHM_DATA_8100,                   //CK8100复位时间
    EN_SHM_DATA_8101,                   //CK8101复位时间
    EN_SHM_DATA_8600,                   //CK8600复位时间
};

/*
 * 读指针维护：
 * 1、需在loop函数开始时更新，防止写指针因其他核或线程更新导致后续使用偏差
 * 2、记录loop函数开始时原始采样区的写指针
 * 3、记录8100及8101计算区在loop函数开始时的读断面
*/
BOOL    updateCurrentReadCnt();
void	updateCurrentWriteCnt();
/*   定值同步接口   */
BOOL    getSettingInitFlg();    //定值初始化完成标志

//8600抢占定值修改标志,若返回TRUE则代表成功抢占定值修改标志
BOOL    setting1Modify(tdsSetRamCalc * setRam);
BOOL    setting2Modify(tdsSetRamCalc * setRam);
BOOL    setting3Modify(tdsSetRamCalc * setRam);

void    settingSync(BYTE core);

tdsSetRamCalc * getSetRam(WORD index);
BYTE            getCtlSet(WORD index);
BYTE            getSoftYB(WORD index);

/*  rtc时间同步接口 */
BOOL        rtcSet(time_t t);
//返回为0时不进行rtc时间修正
time_t      rtcSync(BYTE core);

/*  电能量交互接口 */
BOOL        opt_energy_calibration(int step);
BYTE        get_energy_calibration_step();
BOOL        opt_energy_zero(int bVal);
BYTE        get_energy_zero_flg();


/*  以下操作需在循环开始时执行读指针维护后使用   */
//获取某一采样通道的读指针，并保证偏移范围内均为连续新数据
BYTE    *   getADStatus(WORD offset);
INT     *   getADValue(WORD index, WORD offset);


//计算结果读取与推送
FLOAT * get8100Measure(unsigned short index);
void	set8100Measure(unsigned short index, FLOAT * pfVal);
//---------------------------------------------------------
FLOAT * get8100MeasurebyName(char *pName);
void	set8100MeasurebyName(char *pName, FLOAT * pfVal);

FLOAT * get860Measure(unsigned short index, BYTE **pbyQ);
void	set860Measure(unsigned short index, FLOAT * pfVal);
void    Reset860MeasureVQ(unsigned short index);

//860字符串返回结果
FLOAT * get860MeasurebyName(char *pName, BYTE **pbyQ);
void	set860MeasurebyName(char *pName, FLOAT * pfVal);
void    Reset860MeasureVQbyName(char *pName);


int getSettingInitFlg();

//事件推送接口
void        pushActEvt(tdsActAlmRec * rec);
void        pushAlmEvt(tdsActAlmRec * rec);

//事件区缓冲直接返回裸地址（取自 shm_Alm_ram），不做结构体映射，调用方按字节写入
//返回值为事件区起始地址，写入长度不能超过 getEvtAreaSize()
uint8_t *   getEvtAreaBase(void);
uint32_t    getEvtAreaSize(void);

//裸核8100维护的共享内存第几区
int updateCurrentReadCnt();
void updateCurrentWriteCnt();
//Linux860维护的共享内存第几区
//int update860CurrentReadCnt();
//void update860CurrentWriteCnt();

#endif // SHM_INTERFACE_H
