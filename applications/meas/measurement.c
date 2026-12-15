#include "measurement.h"
#include "HT7032L_cfg.h"
#include "HT7032L_drv.h"
#include "drv_tick.h"
#include "sys.h"
#include <rtdevice.h>
#include "meas_data.h"
#include <stdlib.h>
#include "kiss_fft_main.h"

#include "user_ex_flash_mgmt.h"
#include "event_deal.h"
#include "drv_ex_flash.h"
#include "share_memory.h"

#include <stdio.h>


struct Meas_Cfg_Str Meas_Cfg;

void HT7032L_Drv_Init(void)
{
    HT7032L_Rst_Init();

    HT7032L_IRQ_Init();

    HT7032L_Init();
}

// 正常运行时初始化调用step1
// 校准初始化时调用
void HT7032L_Calibration_Cfg_Init(void)
{
    //ADDR = 0x423, 软件复位寄存器
    HT7032L_32Bit_Write(w_SRSTREG, 0xA5);
    rt_thread_mdelay(40);

    // ADDR = 0x422, 写使能寄存器
    HT7032L_32Bit_Write(w_EMUWPREG, 0xA99A);

    //ADDR = 0x424, 数据通道选择寄存器
    HT7032L_32Bit_Write(w_SPICfg, SPI_CFG.val);

    //ADDR = 0x3E0, ADC配置寄存器
    HT7032L_32Bit_Write(w_PGACON, PGACON.val);

    //ADDR = 0x3E1, ADC配置寄存器
    HT7032L_32Bit_Write(w_ADCCFG, ADCCFG.val);

    // ADDR = 0x3E2, ADC相关功能开关寄存器
    HT7032L_32Bit_Write(w_ADCCON, ADCCON.val);
    // ADDR = 0x3E3, EMU配置寄存器
    HT7032L_32Bit_Write(w_EMUCFG, EMUCFG.val);

    // ADDR = 0x3E4, Rosi与常数电压寄存器
    HT7032L_32Bit_Write(w_FilterCon, FilterCon.val);

    // ADDR = 0x3E5, 常规滤波器系数配置
    HT7032L_32Bit_Write(w_FilterCFG, FilterCFG_UNION.val);

    // ADDR = 0x3E6, 起动潜动配置
    HT7032L_32Bit_Write(w_StartCFG, StartCFG.val);
}

// 正常运行时初始化调用 step2
void HT7032L_Func_Cfg_Init(void)
{
    // 谐波相关
    // ADDR = 0x3E7, 基波谐波功能配置寄存器
    HT7032L_32Bit_Write(w_MULCfg, MULCFG.val);

    // ADDR = 0x422, 写使能寄存器--打开滤波器写保护
    HT7032L_32Bit_Write(w_EMUWPREG, 0xA5BC);

   // ADDR = 0x605, 基波滤波器--多功能滤波器系数 1
   HT7032L_32Bit_Write(w_MultiFilter_1, 0x1B3085);
   // ADDR = 0x606, 基波滤波器--多功能滤波器系数 2
   HT7032L_32Bit_Write(w_MultiFilter_2, 0xE4D71A);
   // ADDR = 0x607, 基波滤波器--多功能滤波器系数 3
   HT7032L_32Bit_Write(w_MultiFilter_3, 0x1B3085);
   // ADDR = 0x608, 基波滤波器--多功能滤波器系数 4
   HT7032L_32Bit_Write(w_MultiFilter_4, 0x8095E2);
   // ADDR = 0x609, 基波滤波器--多功能滤波器系数 5
   HT7032L_32Bit_Write(w_MultiFilter_5, 0x7EfEA0);
   // ADDR = 0x60A, 基波滤波器--多功能滤波器系数 6
   HT7032L_32Bit_Write(w_MultiFilter_6, 0x1B3085);
   // ADDR = 0x60B, 基波滤波器--多功能滤波器系数 7
   HT7032L_32Bit_Write(w_MultiFilter_7, 0xE4DC39);
   // ADDR = 0x60C, 基波滤波器--多功能滤波器系数 8
   HT7032L_32Bit_Write(w_MultiFilter_8, 0x1B3085);
   // ADDR = 0x60D, 基波滤波器--多功能滤波器系数 9
   HT7032L_32Bit_Write(w_MultiFilter_9, 0x81F673);
   // ADDR = 0x60E, 基波滤波器--多功能滤波器系数 10
   HT7032L_32Bit_Write(w_MultiFilter_10, 0x7C3BD4);
   // ADDR = 0x60F, 基波滤波器--多功能滤波器系数 11
   HT7032L_32Bit_Write(w_MultiFilter_11, 0x1B2EC1);
   // ADDR = 0x610, 基波滤波器--多功能滤波器系数 12
   HT7032L_32Bit_Write(w_MultiFilter_12, 0xE5257C);
   // ADDR = 0x611, 基波滤波器--多功能滤波器系数 13
   HT7032L_32Bit_Write(w_MultiFilter_13, 0x1B2EC1);
   // ADDR = 0x612, 基波滤波器--多功能滤波器系数 14
   HT7032L_32Bit_Write(w_MultiFilter_14, 0x83E3CE);
   // ADDR = 0x613, 基波滤波器--多功能滤波器系数 15
   HT7032L_32Bit_Write(w_MultiFilter_15, 0x785E4E);

   // ADDR = 0x422, 写使能寄存器
   HT7032L_32Bit_Write(w_EMUWPREG, 0xA99A);


    // ADDR = 0x3F9, 能量控制寄存器
    HT7032L_32Bit_Write(w_EnergyCon, EnergyCon.val);

    // ADDR = 0x3FB, 功率选择模式寄存器
    HT7032L_32Bit_Write(w_PowerModeCFG, PowerModeCFG.val);

    // ADDR = 0x3D7, AVG平均模块
    HT7032L_32Bit_Write(w_AVG_Energy, AVG_Energy.val);
    // ADDR = 0x3D8, AVG平均模块
    HT7032L_32Bit_Write(w_AVG_PowerREG, AVG_PowerREG.val);
    // ADDR = 0x3D9, AVG平均模块
    HT7032L_32Bit_Write(w_AVG_RMS, AVG_PowerRMS.val);
    // ADDR = 0x3DA, AVG平均模块
    HT7032L_32Bit_Write(w_AVG_RMST, AVG_RMST.val);

    // ADDR = 0x3F8, 脉冲输出开关
    HT7032L_32Bit_Write(w_CFxRun, CFxRun.val);

    // ADDR = 0x480, EMU 中断使能寄存器 1
    HT7032L_32Bit_Write(w_EMUIE1, EMUIE1.val);

    // ADDR = 0x481, EMU 中断使能寄存器 2
    HT7032L_32Bit_Write(w_EMUIE2, EMUIE2.val);

    // ADDR = 0x482, EMU 中断使能寄存器 3
    HT7032L_32Bit_Write(w_EMUIE3, EMUIE3.val);

    // ADDR = 0x580, 数据通道选择寄存器
    HT7032L_32Bit_Write(w_DataChnCFG, DataChnCFG.val);

    rt_kprintf("Device_ID = %08x\n", HT7032L_32Bit_Read_Once(r_Device_ID));
}

void HT7032L_Sample_Cfg_Init(void)
{
    // 工频同步系统
    // ADDR = 0x500, 工频同步系统配置寄存器
    HT7032L_32Bit_Write(w_PLL_CTRL, PLL_CTRL.val);
    // ADDR = 0x501, 内部算法推荐设置
    HT7032L_32Bit_Write(w_PLL_Gain, 0x0E000A00);
    // ADDR = 0x505, 内部算法推荐设置
    HT7032L_32Bit_Write(w_LOCK_THO, 0x00000FA0);
    // ADDR = 0x506, 内部算法推荐设置
    HT7032L_32Bit_Write(w_AMP_THO, 0x00000064);
    // ADDR = 0x507, 内部算法推荐设置
    HT7032L_32Bit_Write(w_TED_RSA, 0x00000000);
    // ADDR = 0x540, LTV模块配置寄存器
    HT7032L_32Bit_Write(w_LTV_CFG, LTV_CFG.val);
    rt_thread_mdelay(1000);

    /// 通用缓存相关
    // ADDR = 0x591, 通用Buffer起始地址和长度设置寄存器
    HT7032L_32Bit_Write(w_ComBuffer_AddrLen, ComBuffer_AddrLen.val);
    // ADDR = 0x592, 通用Buffer未读数据阈值与缓存预留长度设置寄存器
    HT7032L_32Bit_Write(w_UnRLVL_NullNumCom, ComBuffer_UnRLVL_NullNum.val);
    // ADDR = 0x590, 通用Buffer配置寄存器
    HT7032L_32Bit_Write(w_ComBuff_CFG, ComBufferCFG.val);
}


// 校准系数
int32_t Meas_Cfg_Reset(void)
{
    Meas_Cfg.Gain_Ux[ENUM_UA] = -80;
    Meas_Cfg.Gain_Ux[ENUM_UB] = -184;
    Meas_Cfg.Gain_Ux[ENUM_UC] = -131;

    Meas_Cfg.Gain_Ix[ENUM_IA] = 215;
    Meas_Cfg.Gain_Ix[ENUM_IB] = 169;
    Meas_Cfg.Gain_Ix[ENUM_IC] = 134;
    Meas_Cfg.Gain_Ix[ENUM_IN] = -30725;

    Meas_Cfg.Trans_Ux[ENUM_UA] = 0.002443958368280;
    Meas_Cfg.Trans_Ux[ENUM_UB] = 0.002443963798231;
    Meas_Cfg.Trans_Ux[ENUM_UC] = 0.002443963798231;

    Meas_Cfg.Trans_Ix[ENUM_IA] = 0.037571385632702;
    Meas_Cfg.Trans_Ix[ENUM_IB] = 0.037568562626794;
    Meas_Cfg.Trans_Ix[ENUM_IC] = 0.037568562626794;
    Meas_Cfg.Trans_Ix[ENUM_IN] = 0.0375672603046046;

    Meas_Cfg.Kpower            = 0.00028669685273159147;
    Meas_Cfg.HFConstAF         = 421;

    Meas_Cfg.ALL_Gphs[ENUM_PHASE_A] = 182;
    Meas_Cfg.ALL_Gphs[ENUM_PHASE_B] = 175;
    Meas_Cfg.ALL_Gphs[ENUM_PHASE_C] = -826;

    Meas_Cfg.ALL_GPQSx[ENUM_PHASE_A] = 1622;
    Meas_Cfg.ALL_GPQSx[ENUM_PHASE_B] = 1618;
    Meas_Cfg.ALL_GPQSx[ENUM_PHASE_C] = 1629;

    Meas_Cfg.Cal_YIa            = -3;   //UaIa相角校准系数
    Meas_Cfg.Cal_YIb            = -3;   //UbIb相角校准系数
    Meas_Cfg.Cal_YIc            = -3;    //UcIc相角校准系数

    return RT_EOK;
}

void HT7032L_show_CF(void)
{
    char buffer[200];

    // 电压校准系数
    snprintf(buffer, sizeof(buffer), "Gain_Ua: %d Gain_Ub: %d Gain_Uc: %d", 
        Meas_Cfg.Gain_Ux[ENUM_UA], Meas_Cfg.Gain_Ux[ENUM_UB], Meas_Cfg.Gain_Ux[ENUM_UC]);
    rt_kprintf("%s\n", buffer);
    // 电流校准系数
    snprintf(buffer, sizeof(buffer), "Gain_Ia: %d Gain_Ib: %d Gain_Ic: %d Gain_Iin: %d", 
        Meas_Cfg.Gain_Ix[ENUM_IA], Meas_Cfg.Gain_Ix[ENUM_IB], Meas_Cfg.Gain_Ix[ENUM_IC], Meas_Cfg.Gain_Ix[ENUM_IN]);
    rt_kprintf("%s\n", buffer);
    // 电压转换系数
    snprintf(buffer, sizeof(buffer), "Trans_Ua: %.15f Trans_Ub: %.15f Trans_Uc: %.15f", 
        Meas_Cfg.Trans_Ux[ENUM_UA], Meas_Cfg.Trans_Ux[ENUM_UB], Meas_Cfg.Trans_Ux[ENUM_UC]);
    rt_kprintf("%s\n", buffer);
    // 电流转换系数
    snprintf(buffer, sizeof(buffer), "Trans_Ia: %.15f Trans_Ib: %.15f Trans_Ic: %.15f", 
        Meas_Cfg.Trans_Ix[ENUM_IA], Meas_Cfg.Trans_Ix[ENUM_IB], Meas_Cfg.Trans_Ix[ENUM_IC]);
    rt_kprintf("%s\n", buffer);
    // 功率转换系数
    snprintf(buffer, sizeof(buffer), "Kpower: %.20f", Meas_Cfg.Kpower);
    rt_kprintf("%s\n", buffer);  
    
    // 动波/基波电能系数
    snprintf(buffer, sizeof(buffer), "HFConst: %ld", Meas_Cfg.HFConstAF);
    rt_kprintf("%s\n", buffer);
    
    // ABC三相相相位校正系数
    snprintf(buffer, sizeof(buffer), "ALL_Gphs_A: %d ALL_Gphs_B: %d ALL_Gphs_C: %d", 
        Meas_Cfg.ALL_Gphs[ENUM_PHASE_A], Meas_Cfg.ALL_Gphs[ENUM_PHASE_B], Meas_Cfg.ALL_Gphs[ENUM_PHASE_C]);
    rt_kprintf("%s\n", buffer);

    // ABC三相相功率增益系数
    snprintf(buffer, sizeof(buffer), "ALL_Gph_A: %d ALL_Gph_B: %d ALL_Gph_C: %d", 
        Meas_Cfg.ALL_GPQSx[ENUM_PHASE_A], Meas_Cfg.ALL_GPQSx[ENUM_PHASE_B], Meas_Cfg.ALL_GPQSx[ENUM_PHASE_C]);
    rt_kprintf("%s\n", buffer);

    // ABC三相相功率益系数
    snprintf(buffer, sizeof(buffer), "Cal_YIa: %d Cal_YIb: %d Cal_YIc: %d", 
        Meas_Cfg.Cal_YIa, Meas_Cfg.Cal_YIb, Meas_Cfg.Cal_YIc);
    rt_kprintf("%s\n", buffer);
    
}
MSH_CMD_EXPORT(HT7032L_show_CF, HT7032L_show_CF);

int32_t Meas_Cfg_Save(void)
{
    tdsSetRamCalc *setting_Ptr = shm_get_setting2_ptr();
    setting_Ptr[CAIL_GAIN_UA].tSetAct.dwVal = Meas_Cfg.Gain_Ux[ENUM_UA];
    setting_Ptr[CAIL_GAIN_UB].tSetAct.dwVal = Meas_Cfg.Gain_Ux[ENUM_UB];
    setting_Ptr[CAIL_GAIN_UC].tSetAct.dwVal = Meas_Cfg.Gain_Ux[ENUM_UC];

    setting_Ptr[CAIL_GAIN_IA].tSetAct.dwVal = Meas_Cfg.Gain_Ix[ENUM_IA];
    setting_Ptr[CAIL_GAIN_IB].tSetAct.dwVal = Meas_Cfg.Gain_Ix[ENUM_IB];
    setting_Ptr[CAIL_GAIN_IC].tSetAct.dwVal = Meas_Cfg.Gain_Ix[ENUM_IC];
    setting_Ptr[CAIL_GAIN_IN].tSetAct.dwVal = Meas_Cfg.Gain_Ix[ENUM_IN];

    setting_Ptr[CAIL_TRANS_UA].tSetAct.fVal = Meas_Cfg.Trans_Ux[ENUM_UA];
    setting_Ptr[CAIL_TRANS_UB].tSetAct.fVal = Meas_Cfg.Trans_Ux[ENUM_UB];
    setting_Ptr[CAIL_TRANS_UC].tSetAct.fVal = Meas_Cfg.Trans_Ux[ENUM_UC];

    setting_Ptr[CAIL_TRANS_IA].tSetAct.fVal = Meas_Cfg.Trans_Ix[ENUM_IA];
    setting_Ptr[CAIL_TRANS_IB].tSetAct.fVal = Meas_Cfg.Trans_Ix[ENUM_IB];
    setting_Ptr[CAIL_TRANS_IC].tSetAct.fVal = Meas_Cfg.Trans_Ix[ENUM_IC];
    setting_Ptr[CAIL_TRANS_IN].tSetAct.fVal = Meas_Cfg.Trans_Ix[ENUM_IN];

    setting_Ptr[CAIL_KPOWER].tSetAct.fVal = Meas_Cfg.Kpower;
    setting_Ptr[CAIL_HFCONSTAF].tSetAct.dwVal = Meas_Cfg.HFConstAF;

    setting_Ptr[CAIL_ALL_Gphs_A].tSetAct.dwVal = Meas_Cfg.ALL_Gphs[ENUM_PHASE_A];
    setting_Ptr[CAIL_ALL_Gphs_B].tSetAct.dwVal = Meas_Cfg.ALL_Gphs[ENUM_PHASE_B];
    setting_Ptr[CAIL_ALL_Gphs_C].tSetAct.dwVal = Meas_Cfg.ALL_Gphs[ENUM_PHASE_C];

    setting_Ptr[CAIL_ALL_GPQSx_A].tSetAct.dwVal = Meas_Cfg.ALL_GPQSx[ENUM_PHASE_A];
    setting_Ptr[CAIL_ALL_GPQSx_B].tSetAct.dwVal = Meas_Cfg.ALL_GPQSx[ENUM_PHASE_B];
    setting_Ptr[CAIL_ALL_GPQSx_C].tSetAct.dwVal = Meas_Cfg.ALL_GPQSx[ENUM_PHASE_C];

    setting_Ptr[CAIL_Cal_YIa].tSetAct.dwVal = Meas_Cfg.Cal_YIa;   //UaIa相角校准系数
    setting_Ptr[CAIL_Cal_YIb].tSetAct.dwVal = Meas_Cfg.Cal_YIb;   //UbIb相角校准系数
    setting_Ptr[CAIL_Cal_YIc].tSetAct.dwVal = Meas_Cfg.Cal_YIc;    //Uc相角校准系数

    get_8600_data_frame()->shm_init_set_flg = 1;
    // AB_save(flash_write, FLASH_MEAS_CFG_A_ADDR, FLASH_MEAS_CFG_B_ADDR, &Meas_Cfg, MEAS_CFG_VER, sizeof(Meas_Cfg), "Flash Meas_Cfg");
    return RT_EOK;
}
MSH_CMD_EXPORT(Meas_Cfg_Save, Meas_Cfg_Save);

int32_t Meas_Cfg_Reset_Save(void)
{
    Meas_Cfg_Reset();
    Meas_Cfg_Save();
    return RT_EOK;
}
MSH_CMD_EXPORT(Meas_Cfg_Reset_Save, Meas_Cfg_Reset_Save);

int32_t Meas_Cfg_Init(void)
{

    tdsSetRamCalc *setting_Ptr = shm_get_setting2_ptr();
    Meas_Cfg.Gain_Ux[ENUM_UA] = setting_Ptr[CAIL_GAIN_UA].tSetAct.dwVal;
    Meas_Cfg.Gain_Ux[ENUM_UB] = setting_Ptr[CAIL_GAIN_UB].tSetAct.dwVal;
    Meas_Cfg.Gain_Ux[ENUM_UC] = setting_Ptr[CAIL_GAIN_UC].tSetAct.dwVal;

    Meas_Cfg.Gain_Ix[ENUM_IA] = setting_Ptr[CAIL_GAIN_IA].tSetAct.dwVal;
    Meas_Cfg.Gain_Ix[ENUM_IB] = setting_Ptr[CAIL_GAIN_IB].tSetAct.dwVal;
    Meas_Cfg.Gain_Ix[ENUM_IC] = setting_Ptr[CAIL_GAIN_IC].tSetAct.dwVal;
    Meas_Cfg.Gain_Ix[ENUM_IN] = setting_Ptr[CAIL_GAIN_IN].tSetAct.dwVal;

    Meas_Cfg.Trans_Ux[ENUM_UA] = setting_Ptr[CAIL_TRANS_UA].tSetAct.fVal;
    Meas_Cfg.Trans_Ux[ENUM_UB] = setting_Ptr[CAIL_TRANS_UB].tSetAct.fVal;
    Meas_Cfg.Trans_Ux[ENUM_UC] = setting_Ptr[CAIL_TRANS_UC].tSetAct.fVal;

    Meas_Cfg.Trans_Ix[ENUM_IA] = setting_Ptr[CAIL_TRANS_IA].tSetAct.fVal;
    Meas_Cfg.Trans_Ix[ENUM_IB] = setting_Ptr[CAIL_TRANS_IB].tSetAct.fVal;
    Meas_Cfg.Trans_Ix[ENUM_IC] = setting_Ptr[CAIL_TRANS_IC].tSetAct.fVal;
    Meas_Cfg.Trans_Ix[ENUM_IN] = setting_Ptr[CAIL_TRANS_IN].tSetAct.fVal;

    Meas_Cfg.Kpower            = setting_Ptr[CAIL_KPOWER].tSetAct.fVal;
    Meas_Cfg.HFConstAF         = setting_Ptr[CAIL_HFCONSTAF].tSetAct.dwVal;

    Meas_Cfg.ALL_Gphs[ENUM_PHASE_A] = setting_Ptr[CAIL_ALL_Gphs_A].tSetAct.dwVal;
    Meas_Cfg.ALL_Gphs[ENUM_PHASE_B] = setting_Ptr[CAIL_ALL_Gphs_B].tSetAct.dwVal;
    Meas_Cfg.ALL_Gphs[ENUM_PHASE_C] = setting_Ptr[CAIL_ALL_Gphs_C].tSetAct.dwVal;

    Meas_Cfg.ALL_GPQSx[ENUM_PHASE_A] = setting_Ptr[CAIL_ALL_GPQSx_A].tSetAct.dwVal;
    Meas_Cfg.ALL_GPQSx[ENUM_PHASE_B] = setting_Ptr[CAIL_ALL_GPQSx_B].tSetAct.dwVal;
    Meas_Cfg.ALL_GPQSx[ENUM_PHASE_C] = setting_Ptr[CAIL_ALL_GPQSx_C].tSetAct.dwVal;

    Meas_Cfg.Cal_YIa            = setting_Ptr[CAIL_Cal_YIa].tSetAct.dwVal;   //UaIa相角校准系数
    Meas_Cfg.Cal_YIb            = setting_Ptr[CAIL_Cal_YIb].tSetAct.dwVal;   //UbIb相角校准系数
    Meas_Cfg.Cal_YIc            = setting_Ptr[CAIL_Cal_YIc].tSetAct.dwVal;    //Uc相角校准系数    


#if 0
    int32_t check_sta = 0;
    check_sta = AB_check(flash_read,
                        flash_write,
                        FLASH_MEAS_CFG_A_ADDR,
                        FLASH_MEAS_CFG_B_ADDR,
                        &Meas_Cfg,
                        sizeof(Meas_Cfg),
                        "Flash Meas_Cfg");

    if(1 == check_sta)
    {
        check_save_sta.check_cal_sta = 1;
        Send_Event_To_Cache(ETP_CAL_PARA_CHECK_ERROR, EVT_SET, RT_NULL);
        // 恢复默认但不保存
        Meas_Cfg_Reset();
        return 1;
    }
#endif
    return 0;

    // Meas_Cfg_Reset();
}


void HT7032L_Err_timeout(void *parameter)
{

}


/* 事件控制块 */
static struct rt_event meas_event;
rt_uint32_t meas_e_flg;
#define MEAS_FLG_COMBUFFER_READ_0 (1 << 0)
#define MEAS_FLG_CALI_STEP (1 << 1)



uint32_t Tick_Buf[1000];
struct HW_Tick_Str HW_Tick_HT7032L_CB = {
        .tick_mode = HW_TICK_CYCLE,
        .tick_buf = Tick_Buf,
        .tick_max = countof(Tick_Buf),
};

uint8_t Cali_Step = 0;

void HT7032L_Irq_Callback(void *args)
{
    if(0 == Cali_Step) {
        rt_event_send(&meas_event, MEAS_FLG_COMBUFFER_READ_0);
    }

    hardware_tick_detal_cal(&HW_Tick_HT7032L_CB);
}



// 共享内存数据
struct HT7032L_Share_Mem_Str
{
    uint32_t g_sample_idx;
    int32_t  g_sample_buf[CHNL_MAX][SAMPLE_BUFF_LEN];
};


int32_t HT7032L_ComBuffer[32][7];   // 半波缓存
uint16_t g_start_sample_idx = 0;
void ComBuffer_To_sampleBuf(void)
{
    // Record_DO_Loop();

    for (uint16_t i = 0; i < 32; i++)   // 遍历行
    {
        for (uint16_t j = 0; j < 7; j++) // 遍历列
        {
             g_sample_buf[j][g_sample_idx] = ((HT7032L_ComBuffer[i][j] << 8) >> 10);
             g_sample_buf[j][g_sample_idx + SAMPLE_BUFF_SIMPLE_LEN] = g_sample_buf[j][g_sample_idx];    // 双倍缓冲区
        }
        g_sample_idx = (g_sample_idx + 1) % SAMPLE_BUFF_SIMPLE_LEN;
    }

    // p_share_mem->g_sample_idx = g_sample_idx;
    // rt_memcpy(p_share_mem->g_sample_buf, g_sample_buf, sizeof(g_sample_buf));

    if(g_start_sample_idx < 4)  // 计算4次，产生整周波*2个点
    {
       g_start_sample_idx++;
       return ;
    }
    //TODO 进行傅里叶计算
    extern void Harm_Sample_calc(void);
    Harm_Sample_calc(); // 64点 3.6ms左右

    // 判断频率有效性
    union SignalStatus_UNION SignalStatus;
    SignalStatus.val = HT7032L_Reg[r_SignalStatus];

    uint32_t Freq = 5000;
    if((0 == SignalStatus.VoltageFailA) && (SignalStatus.ZCValid_Ua)){
        Freq = Freq_Trans(HT7032L_Reg[r_FreqUa]);
    }
    else if ((0 == SignalStatus.VoltageFailB) && (SignalStatus.ZCValid_Ub)) {
        Freq = Freq_Trans(HT7032L_Reg[r_FreqUb]);
    }
    else if ((0 == SignalStatus.VoltageFailC) && (SignalStatus.ZCValid_Uc)) {
        Freq = Freq_Trans(HT7032L_Reg[r_FreqUc]);
    }

    

    //TODO 通知保护业务
    // do_relay(Freq);
}

uint32_t Tick_Meas_Read_Buf[1000];
struct HW_Tick_Str HW_Tick_Meas_Read = {
        .tick_mode = HW_TICK_CYCLE,
        .tick_buf = Tick_Meas_Read_Buf,
        .tick_max = countof(Tick_Meas_Read_Buf),
};


uint32_t Meas_Read_Cnt = 0; // 10ms累加一次
void Meas_Read(void)
{
    hardware_tick_start(&HW_Tick_Meas_Read);

    if(0 == SPI_CFG.FiX_ON){
        SPI_CFG.FiX_ON = 1; // 修改为读取固定地址
        HT7032L_32Bit_Write(w_SPICfg, SPI_CFG.val);
    }
    HT7032L_32Bit_Read_EX(r_ComBuffer, HT7032L_ComBuffer, 224);     // 读取126个数据要940us左右
    HT7032L_Reg[r_SignalStatus] = HT7032L_32Bit_Read_Once(r_SignalStatus);             // 状态寄存器
    HT7032L_Reg[r_FreqUa] = HT7032L_32Bit_Read_Once(r_FreqUa);             // A相电压频率
    HT7032L_Reg[r_FreqUb] = HT7032L_32Bit_Read_Once(r_FreqUb);             // B相电压频率
    HT7032L_Reg[r_FreqUc] = HT7032L_32Bit_Read_Once(r_FreqUc);             // C相电压频率

    union EMUIF3_UNION EMUIF3;
    EMUIF3.val = HT7032L_32Bit_Read_Once(w_EMUIF3);
    if(1 == EMUIF3.ComBuf_FullIF){
        // ADDR = 0x590, 通用Buffer配置寄存器
        ComBufferCFG.ComBuff_EN = 0;
        HT7032L_32Bit_Write(w_ComBuff_CFG, ComBufferCFG.val);
        ComBufferCFG.ComBuff_EN = 1;
        HT7032L_32Bit_Write(w_ComBuff_CFG, ComBufferCFG.val);
    }

    ComBuffer_To_sampleBuf();
//-----------------------------------------------------------------------------分批读取数据
    // 分批250ms读取一次数据
    if(0 == Meas_Read_Cnt%25){
        //ADDR = 0x424, SPI配置寄存器
        if(1 == SPI_CFG.FiX_ON){
            SPI_CFG.FiX_ON = 0; // 修改为读取连续地址
            HT7032L_32Bit_Write(w_SPICfg, SPI_CFG.val);
        }
        HT7032L_32Bit_Read_EX(r_Device_ID, &HT7032L_Reg[r_Device_ID], 42);     // 读取126个数据要360us左右
        HT7032L_32Bit_Read_EX(r_Fund_RMS_Ua, &HT7032L_Reg[r_Fund_RMS_Ua], 7);
        HT7032L_Reg[r_REV_Power] = HT7032L_32Bit_Read_Once(r_REV_Power);    //功率方向寄存器 REV_Power，注意和电能方向寄存器做区分。
        HT7032L_Reg[r_P90_Power] = HT7032L_32Bit_Read_Once(r_P90_Power);    //P90_Power 指示当前有功/无功的功率因数太小，或者说太靠近 90 度。


        send_meas_deal_evt();
    }
    else if(12 == Meas_Read_Cnt%25){   // 240ms读取一次
        HT7032L_Reg[r_All_EnergyPos_Pa]  = HT7032L_24Bit_Read_Once(r_All_EnergyPos_Pa);  // A 相全波正向有功电能
        HT7032L_Reg[r_All_EnergyPos_Pb]  = HT7032L_24Bit_Read_Once(r_All_EnergyPos_Pb);  // B 相全波正向有功电能
        HT7032L_Reg[r_All_EnergyPos_Pc]  = HT7032L_24Bit_Read_Once(r_All_EnergyPos_Pc);  // C 相全波正向有功电能
        HT7032L_Reg[r_All_EnergyPos_Pt]  = HT7032L_24Bit_Read_Once(r_All_EnergyPos_Pt);  // T 相全波正向有功电能

        HT7032L_Reg[r_EnergyPos_Qa    ]  = HT7032L_24Bit_Read_Once(r_EnergyPos_Qa);      // A 相正向无功电能-全波/基波共用可选
        HT7032L_Reg[r_EnergyPos_Qb    ]  = HT7032L_24Bit_Read_Once(r_EnergyPos_Qb);      // B 相正向无功电能-全波/基波共用可选
        HT7032L_Reg[r_EnergyPos_Qc    ]  = HT7032L_24Bit_Read_Once(r_EnergyPos_Qc);      // C 相正向无功电能-全波/基波共用可选
        HT7032L_Reg[r_EnergyPos_Qt    ]  = HT7032L_24Bit_Read_Once(r_EnergyPos_Qt);      // T 相正向无功电能-全波/基波共用可选

        HT7032L_Reg[r_Energy_Sa       ]  = HT7032L_24Bit_Read_Once(r_Energy_Sa);         // A 相视在电能-全波/基波共用可选
        HT7032L_Reg[r_Energy_Sb       ]  = HT7032L_24Bit_Read_Once(r_Energy_Sb);         // B 相视在电能-全波/基波共用可选
        HT7032L_Reg[r_Energy_Sc       ]  = HT7032L_24Bit_Read_Once(r_Energy_Sc);         // C 相视在电能-全波/基波共用可选
        HT7032L_Reg[r_Energy_St       ]  = HT7032L_24Bit_Read_Once(r_Energy_St);         // T 相视在电能-全波/基波共用可选

        HT7032L_Reg[r_All_EnergyNeg_Pa]  = HT7032L_24Bit_Read_Once(r_All_EnergyNeg_Pa);  // A 相全波反向有功电能
        HT7032L_Reg[r_All_EnergyNeg_Pb]  = HT7032L_24Bit_Read_Once(r_All_EnergyNeg_Pb);  // B 相全波反向有功电能
        HT7032L_Reg[r_All_EnergyNeg_Pc]  = HT7032L_24Bit_Read_Once(r_All_EnergyNeg_Pc);  // C 相全波反向有功电能
        HT7032L_Reg[r_All_EnergyNeg_Pt]  = HT7032L_24Bit_Read_Once(r_All_EnergyNeg_Pt);  // T 相全波反向有功电能

        HT7032L_Reg[r_EnergyNeg_Qa    ]  = HT7032L_24Bit_Read_Once(r_EnergyNeg_Qa);      // A 相反向无功电能
        HT7032L_Reg[r_EnergyNeg_Qb    ]  = HT7032L_24Bit_Read_Once(r_EnergyNeg_Qb);      // B 相反向无功电能
        HT7032L_Reg[r_EnergyNeg_Qc    ]  = HT7032L_24Bit_Read_Once(r_EnergyNeg_Qc);      // C 相反向无功电能
        HT7032L_Reg[r_EnergyNeg_Qt    ]  = HT7032L_24Bit_Read_Once(r_EnergyNeg_Qt);      // T 相反向无功电能

        send_energy_deal_evt(MEAS_FLG_ENERGY_OK);
    }

    Meas_Read_Cnt++;

    hardware_tick_stop(&HW_Tick_Meas_Read);
    
}

void HT7032L_Cali_Set(uint32_t step)
{
    Cali_Step = step;
    rt_kprintf("HT7032L_Cali_Set step = %d\n", step);
    rt_event_send(&meas_event, MEAS_FLG_CALI_STEP);
}

uint32_t HT7032L_Cali_Get(void)
{
    return Cali_Step;
}

void HT7032L_Cali_Setp(void)
{
    if(1 == Cali_Step)
    {
        HT7032L_Calibration_Cfg_Init();
        HT7032L_Func_Cfg_Init();
        rt_thread_mdelay(500);
        Meas_HFConstAF_Cali(&Meas_Cfg);
        Meas_U_I_P_Calibration(&Meas_Cfg);

        rt_kprintf("HT7032L Calibration step1 do ok\n");

        shm_down_cail_clear();
        Cali_Step = 0;
    }
    else if (2 == Cali_Step) {
        Meas_Phase_Calibration(&Meas_Cfg);
        Meas_Calibration_Cache(&Meas_Cfg);
        rt_thread_mdelay(500);
        Meas_Cfg_Save();

        rt_kprintf("HT7032L Calibration step2 do ok\n");
        HT7032L_Sample_Cfg_Init();
        shm_down_cail_clear();
        Cali_Step = 0;
    }
    else if (3 == Cali_Step) {
        extern void I_PhaseAngle_Cail(void);
        extern void wait_harm_calibration(uint32_t u_val,uint32_t i_val, uint32_t ir_val);
        I_PhaseAngle_Cail();
        wait_harm_calibration(2200, 1000, 1000);
        shm_down_cail_clear();
        Cali_Step = 0;
    }
    else if (4 == Cali_Step) {
        // 温度校准
        Cali_Step = 0;
    }
    else if (5 == Cali_Step) {  // 小信号offset校准
        Meas_Poffset_Calibration(&Meas_Cfg);
        Cali_Step = 0;
    }
    else if (6 == Cali_Step) {  // 小信号offset校准
        Meas_Qoffset_Calibration(&Meas_Cfg);
        HT7032L_Sample_Cfg_Init();
        Cali_Step = 0;
    }
    else if (7 == Cali_Step) {  // 有效值offset校准
        Meas_RMSoffset_Calibration(&Meas_Cfg);
        Cali_Step = 0;
    }


}

void measurement_entry(void *parameter)
{
    if(RT_EOK != rt_event_init(&meas_event, "event", RT_IPC_FLAG_PRIO))
    {
        rt_kprintf("init event failed.\n");
    }

    HT7032L_Drv_Init();

    HT7032L_Calibration_Cfg_Init();
    HT7032L_Func_Cfg_Init();

    rt_thread_mdelay(1000);

    Meas_Cfg_Init();

    Meas_Calibration_Set(&Meas_Cfg);

    DSP_Init();

    // HT7032L_IRQ_Init(HT7032L_Err_timeout, HT7032L_Irq_Callback);

    rt_kprintf("HT7032L_Drv_Init done!\n");
    HT7032L_Sample_Cfg_Init();

    while(1)
    {
        if (rt_event_recv(&meas_event, (MEAS_FLG_COMBUFFER_READ_0|MEAS_FLG_CALI_STEP),
                          RT_EVENT_FLAG_OR | RT_EVENT_FLAG_CLEAR,
                          RT_WAITING_FOREVER, &meas_e_flg) == RT_EOK)
        {
        }
        if(meas_e_flg & MEAS_FLG_COMBUFFER_READ_0) {
            Meas_Read();
            // 掉电检测
            // if(is_power_down())
            // {
            //     // ADDR = 0x482, EMU 中断使能寄存器 3
            //     EMUIE3.ComBuf_ReadIE = 0;
            //     HT7032L_32Bit_Write(w_EMUIE3, EMUIE3.val);

            //     if(is_power_down_legal_work()){
            //         send_energy_deal_evt(MEAS_FLG_ENERGY_SAVE_IMMEDIATELY);
            //     }

            //     TM74HC595_Out_GPIO_Set(KO_01, 0, 0);  // 开出2
            //     TM74HC595_Out_GPIO_Set(KO_02, 0, 1);  // 开出1

            //     rt_kprintf("power down, stop Meter function\n");
            //     write_ac_power_status(POWER_NONE);
            // }
        }
        else if (meas_e_flg & MEAS_FLG_CALI_STEP) {
            HT7032L_Cali_Setp();
        }            
        
        rt_thread_mdelay(2);
    }
}


int32_t g_show_sample_buf[CHNL_MAX][SAMPLE_BUFF_LEN];
void HT7032L_Show_ComBuffer(void)
{
    // rt_memcpy(g_show_sample_buf, g_sample_buf, sizeof(g_sample_buf));

    rt_kprintf("idx\tUa\tUb\tUc\tIa\tIb\tIc\tIn\n");
    for(uint32_t i=0; i<SAMPLE_BUFF_LEN; i++)
    {
        rt_kprintf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n", i,
                   g_sample_buf[CHNL_Ua][i], g_sample_buf[CHNL_Ub][i], g_sample_buf[CHNL_Uc][i],
                   g_sample_buf[CHNL_Ia][i], g_sample_buf[CHNL_Ib][i], g_sample_buf[CHNL_Ic][i],
                   g_sample_buf[CHNL_In][i]);
    }
}
MSH_CMD_EXPORT(HT7032L_Show_ComBuffer, HT7032L_Show_ComBuffer);


void HT7032L_Show_TickBuf(void)
{
    rt_kprintf("Tick_Buf:\n");
    for(uint32_t i=0; i<1000; i++)
    {
        rt_kprintf("%d\n", HW_Tick_HT7032L_CB.tick_buf[i]);
    }
}
MSH_CMD_EXPORT(HT7032L_Show_TickBuf, HT7032L_Show_TickBuf);

void HT7032L_Show_Read_TickBuf(void)
{
    rt_kprintf("Tick_Buf:\n");
    for(uint32_t i=0; i<1000; i++)
    {
        rt_kprintf("%d\n", HW_Tick_Meas_Read.tick_buf[i]);
    }
}
MSH_CMD_EXPORT(HT7032L_Show_Read_TickBuf, HT7032L_Show_Read_TickBuf);

void HT7032L_Cmd_Test(int argc, void** argv)
{
    if(argc >= 4)
    {
        if(0 == rt_memcmp("T", argv[1], 1))
        {
            uint16_t addr = strtol(argv[2], NULL, 16);
            uint32_t data = strtol(argv[3], NULL, 16);
            rt_kprintf("HT7032L_32Bit_Write(%04x, %04x)\n", addr, data);
            HT7032L_32Bit_Write(addr, data);
            return ;
        }
    }
    if(argc >= 3)
    {
        if(0 == rt_memcmp("R32_EX", argv[1], 5)) {
            uint16_t addr = strtol(argv[2], RT_NULL, 16);
            uint32_t Rx_Buf[4] = {0};
            HT7032L_32Bit_Read_EX(addr, Rx_Buf, 4);

            rt_kprintf("HT7032L_32Bit_Read_Once(%04x) = ", addr);
            for(uint16_t i = 0; i < 4; i++) {
                rt_kprintf("[%08x]", Rx_Buf[i]);
            }
            rt_kprintf("\n");
        }
        else if(0 == rt_memcmp("R32", argv[1], 2)) {
            uint16_t addr = strtol(argv[2], NULL, 16);
            uint32_t data = HT7032L_32Bit_Read_Once(addr);

            rt_kprintf("HT7032L_32Bit_Read_Once(%04x) = %08x\n", addr, data);
        }
        else if (0 == rt_memcmp("R24", argv[1], 2)) {
            uint16_t addr = strtol(argv[2], RT_NULL, 16);
            uint32_t data = HT7032L_24Bit_Read_Once(addr);

            rt_kprintf("HT7032L_24Bit_Read_Once(%04x) = %08x\n", addr, data);
            return ;
        }
        else if(0 == rt_memcmp("Cal", argv[1], 1)) {
            uint32_t step = atoi(argv[2]);
            HT7032L_Cali_Set(step);
        }
    }
}
MSH_CMD_EXPORT(HT7032L_Cmd_Test, HT7032L_Cmd_Test);