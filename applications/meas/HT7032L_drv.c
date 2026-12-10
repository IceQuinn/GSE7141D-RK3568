#include "HT7032L_drv.h"
#include "drv_HT7032L_spi.h"
#include <stdio.h>
#include <rtdevice.h>
#include <math.h>

#include "hal_base.h"
#include "HT7032L_cfg.h"

// #define RST_GPIO        GPIO3
// #define RST_GPIO_BANK   GPIO_BANK3
// #define RST_GPIO_PIN    GPIO_PIN_B5

#define RST_GPIO        GPIO0
#define RST_GPIO_BANK   GPIO_BANK0
#define RST_GPIO_PIN    GPIO_PIN_A6

void HT7032L_Rst_Init(void)
{
    HAL_PINCTRL_SetIOMUX(RST_GPIO_BANK, RST_GPIO_PIN, PIN_CONFIG_MUX_FUNC0);
    HAL_GPIO_SetPinDirection(RST_GPIO, RST_GPIO_PIN, GPIO_OUT);
    HAL_GPIO_SetPinLevel(RST_GPIO, RST_GPIO_PIN, GPIO_LOW);
    rt_thread_mdelay(100);
    HAL_GPIO_SetPinLevel(RST_GPIO, RST_GPIO_PIN, GPIO_HIGH);
}

// GPIO3_B4
static const struct GPIO_IRQ_GROUP_CFG gpioIrqCfg[1] = {
    [0] = {
        GPIO_IRQ_GROUP_GPIO_CFG(GPIO_BANK0, GPIO0_IRQn, GPIO0),
        .groupIrqEn = GPIO_IRQ_GROUP_EN_BANK_TYPE,
        .bankTypeCfg = {
            .hwIrqCpuAff = CPU_GET_AFFINITY(3, 0),
            .prio = 0xd0,
        },
    },
};

extern void HT7032L_Irq_Callback(void *args);
static HAL_Status gpio0_isr(eGPIO_bankId bank, uint32_t pin, void *args)
{
    // �����ж�
    // rt_kprintf("GPIO0_B0 interrupt triggered!\n");
    HT7032L_Irq_Callback(NULL);
    // ����жϱ�־
    HAL_GPIO_IRQHandler(GPIO0, GPIO_BANK0);

    return HAL_OK;
}


void HT7032L_IRQ_Init(void)
{
    // HAL_CRU_EnablePclk(GPIO3);
    // HAL_CRU_EnableDbclk(GPIO3);
    HAL_GPIO_IRQ_GROUP_Init(CPU_GET_AFFINITY(3, 0), gpioIrqCfg, HAL_IRQ_HANDLER_GetGpioIrqGroupOps());

    HAL_PINCTRL_SetParam(GPIO_BANK0, GPIO_PIN_B0, PIN_CONFIG_MUX_FUNC0);

    printf("GPIO0_B0 irq group test start!\n");
    HAL_GPIO_SetPinDirection(GPIO0, GPIO_PIN_B0, GPIO_IN);
    HAL_GPIO_SetIntType(GPIO0, GPIO_PIN_B0, GPIO_INT_TYPE_EDGE_FALLING);
    HAL_IRQ_HANDLER_SetGpioIRQHandler(GPIO_BANK0, GPIO_PIN_B0, gpio0_isr, NULL);

    HAL_GPIO_IRQHandler(GPIO0, GPIO_PIN_B0);

    HAL_GIC_Enable(GPIO0_IRQn);
    HAL_GPIO_EnableIRQ(GPIO0, GPIO_PIN_B0);
    printf("GPIO irq group test ready!\n");    
}











#define READ_24BIT_CMD      0x04
#define READ_32BIT_CMD      0x06

#define READ_EX_32BIT_CMD      0x01
#define READ_EX_24BIT_CMD      0x00

#define WRITE_32BIT_CMD      0x08

// ��24Bit����
uint32_t HT7032L_24Bit_Read_Once(uint16_t addr)
{
    uint8_t Tx_Buf[2] = {(READ_24BIT_CMD << 4) |(addr >> 8), addr & 0xFF};

    uint8_t  Rx_Buf_Temp[4] = {0};  // 24Bit����+8bit CKS
    uint32_t Rx_Data_Temp = 0;
    uint8_t  Rx_CKS = 0;


    HT7032L_Spi_Read(Tx_Buf, 2, Rx_Buf_Temp, 4);

    Rx_CKS = ~(Tx_Buf[0] + Tx_Buf[1] + Rx_Buf_Temp[0] + Rx_Buf_Temp[1] + Rx_Buf_Temp[2]);
    if(Rx_CKS != Rx_Buf_Temp[3])
    {
        return 0;
    }

    Rx_Data_Temp |= Rx_Buf_Temp[0] << 0;
    Rx_Data_Temp |= Rx_Buf_Temp[1] << 8;
    Rx_Data_Temp |= Rx_Buf_Temp[2] << 16;

    return Rx_Data_Temp;
}

// ��32Bit����
int32_t HT7032L_32Bit_Read_Once(uint16_t addr)
{
    uint8_t CK_Sum = 0;
    uint8_t Tx_Buf[7] = {(READ_32BIT_CMD << 4) |(addr >> 8), addr & 0xFF};
    CK_Sum = Tx_Buf[0] + Tx_Buf[1];
    // ����2�ֽڣ�����5�ֽ�
    uint8_t Rx_Buf[7] = {0};

    int32_t Rx_Data_Temp = 0;
    uint8_t  Rx_CKS = 0;

    HT7032L_Spi_Read(Tx_Buf, 2, Rx_Buf, 5);

    // for(int i=0;i<2; i++){
    //     rt_kprintf("%02x ", Tx_Buf[i]);
    // }

    // for(int i=0;i<5; i++){
    //     rt_kprintf("%02x ", Rx_Buf[i]);
    // }
    // rt_kprintf("\n");
    

    Rx_CKS = ~(CK_Sum + Rx_Buf[0] + Rx_Buf[1] + Rx_Buf[2] + Rx_Buf[3]);
    if(Rx_CKS != Rx_Buf[4])
    {
        return 0;
    }
    Rx_Data_Temp |= Rx_Buf[0] << 0;
    Rx_Data_Temp |= Rx_Buf[1] << 8;
    Rx_Data_Temp |= Rx_Buf[2] << 16;
    Rx_Data_Temp |= Rx_Buf[3] << 24;

    return Rx_Data_Temp;
}

#define READ_EX_MAX 512
uint8_t Common_Buf[4*READ_EX_MAX+4+1];  // 32Bit����+��32Bit����+8BitCKS
// ������32Bit����
// lenָ���ǼĴ������������ֽ���
int32_t HT7032L_32Bit_Read_EX(uint16_t addr, void *Rx_Buf, uint16_t len)
{
//    union Read_EX_UNION Read_EX = {.CMD = READ_EX_24BIT_CMD, .Len = 4*len-4, .ADDR = addr};

    uint8_t Tx_Buf[3] = {(READ_EX_32BIT_CMD << 5) |(((len-1) >> 4) & 0x1F), (((len-1) & 0xF) << 4) |  addr >> 8, addr & 0xFF};

    uint8_t  Rx_CKS = 0;

    uint8_t *Rx_Buf_Temp = Rx_Buf;

    HT7032L_Spi_Read(Tx_Buf, 3, Common_Buf, 4*len+1);

    Rx_CKS = Tx_Buf[0] + Tx_Buf[1] + Tx_Buf[2];
    for (uint16_t i = 0; i < 4*len; ++i)
    {
        Rx_CKS += Common_Buf[i];
    }
    Rx_CKS = ~Rx_CKS;
    if(Rx_CKS != Common_Buf[4*len])
    {
        return 0;
    }

    rt_memcpy(Rx_Buf_Temp, Common_Buf, 4*len);


    return 0;
}

// д32Bit����
int32_t HT7032L_32Bit_Write(uint16_t addr, int32_t data)
{
    uint8_t Tx_Buf[2+5] = {(WRITE_32BIT_CMD << 4) |(addr >> 8),
                            addr & 0xFF,
                            ((data >> 24) & 0xff),
                            ((data >> 16) & 0xff),
                            ((data >> 8) & 0xff),
                            ((data >> 0) & 0xff)};   // 16Bit(CMD+Addr)+32Bit(data)+8Bit(CKS)

    Tx_Buf[6] = ~(Tx_Buf[0] + Tx_Buf[1] + Tx_Buf[2] + Tx_Buf[3] + Tx_Buf[4] + Tx_Buf[5]);

    HT7032L_Spi_Write(Tx_Buf, 7);
    return RT_EOK;
}

//--------------------------------------------------------------------------------------------------------------Ӧ������


#define AVG_NUM     10
#define Un          220
#define In          1

struct Meas_Cfg_Str HT7032L_Meas_Cfg;

void Meas_U_I_P_Calibration(struct Meas_Cfg_Str * P_Meas_Cfg)
{
    uint32_t All_RAMS_Ux[ENUM_UMAX] = {0};
    uint32_t All_RAMS_Ix[ENUM_IMAX] = {0};
    // �ɼ�10��7ͨ����Чֵ
    for (uint16_t j = 0; j < AVG_NUM; ++j) {
        rt_thread_mdelay(105);
        for (uint16_t i = 0; i < ENUM_UMAX; ++i) {
            All_RAMS_Ux[i] += HT7032L_32Bit_Read_Once(r_All_RMS_Ua + i);
        }

        for (uint16_t i = 0; i < ENUM_IMAX; ++i) {
            All_RAMS_Ix[i] += HT7032L_32Bit_Read_Once(r_All_RMS_Ia + i);
        }
    }
    // �����ѹ�������
    uint32_t PGAU = 1;
    double   Ku = Un/0.0998;
    //�ȼ��������Uͨ���ı�׼ֵ
    double Urms_std = (Un * PGAU * (1 << 23))/(0.93 * Ku);
    for (uint16_t i = 0; i < ENUM_UMAX; ++i) {
        All_RAMS_Ux[i] = All_RAMS_Ux[i]/AVG_NUM;

        if(Urms_std > All_RAMS_Ux[i]) {
            P_Meas_Cfg->Gain_Ux[i] = (Urms_std/All_RAMS_Ux[i] - 1) * (1 << 15);
        }
        else {
            P_Meas_Cfg->Gain_Ux[i] = (Urms_std/All_RAMS_Ux[i] - 1) * (1 << 15) + (1 << 16);
        }
        HT7032L_32Bit_Write(w_Gain_Ua+i, P_Meas_Cfg->Gain_Ux[i]);
        rt_kprintf("Ugain_x%d = %d\n", i, P_Meas_Cfg->Gain_Ux[i]);
    }

    // ��������������
    uint32_t PGAI = 1;
    double   Rct = 3.3 * 2;
    uint32_t Trans = 2000;
    //�ȼ��������Iͨ���ı�׼ֵ
    double Irms_std = (In * Rct * PGAI * (1 << 23))/(1.04 * Trans);
    for (uint16_t i = 0; i < ENUM_IMAX; ++i) {
        All_RAMS_Ix[i] = All_RAMS_Ix[i]/AVG_NUM;

        if(Irms_std > All_RAMS_Ix[i]) {
            P_Meas_Cfg->Gain_Ix[i] = (Irms_std/All_RAMS_Ix[i] - 1) * (1 << 15);
        }
        else {
            P_Meas_Cfg->Gain_Ix[i] = (Irms_std/All_RAMS_Ix[i] - 1) * (1 << 15) + (1 << 16);
        }
        HT7032L_32Bit_Write(w_Gain_Ia+i, P_Meas_Cfg->Gain_Ix[i]);
        rt_kprintf("Igain_x%d = %d\n", i, P_Meas_Cfg->Gain_Ix[i]);
    }

    rt_thread_mdelay(500);


    rt_memset(All_RAMS_Ux, 0, sizeof(All_RAMS_Ux));
    rt_memset(All_RAMS_Ix, 0, sizeof(All_RAMS_Ix));
    // ���²ɼ�10��7ͨ����Чֵ
    for (uint16_t j = 0; j < AVG_NUM; ++j) {
        rt_thread_mdelay(105);

        for (uint16_t i = 0; i < ENUM_UMAX; ++i) {
            All_RAMS_Ux[i] += HT7032L_32Bit_Read_Once(r_All_RMS_Ua + i);
        }
        for (uint16_t i = 0; i < ENUM_IMAX; ++i) {
            All_RAMS_Ix[i] += HT7032L_32Bit_Read_Once(r_All_RMS_Ia + i);
        }
    }
    // ����ת��ϵ��
    for (uint16_t i = 0; i < ENUM_UMAX; ++i) {
        All_RAMS_Ux[i] = All_RAMS_Ux[i]/AVG_NUM;
        P_Meas_Cfg->Trans_Ux[i] = Un * 10.0/All_RAMS_Ux[i];    // ����10������λ0.1V
    }
    for (uint16_t i = 0; i < ENUM_IMAX; ++i) {
        All_RAMS_Ix[i] = All_RAMS_Ix[i]/AVG_NUM;
        P_Meas_Cfg->Trans_Ix[i] = In * 1000.0/All_RAMS_Ix[i];    // ����1000������λ0.001A
    }


    // ����У��
    uint32_t PowerP[ENUM_PHASE_MAX] = {0};
    double Dev = 0;
    double Pgain = 0;
    for (uint16_t i = 0; i < 3; ++i) {
        for (uint16_t j = 0; j < AVG_NUM; ++j) {
            rt_thread_mdelay(105);
            PowerP[i] += HT7032L_32Bit_Read_Once(r_All_Power_Pa + i);
        }
    }

    for (uint16_t i = 0; i < ENUM_PHASE_MAX; ++i) {
        PowerP[i] = PowerP[i]/AVG_NUM;

        Dev = (1.0 * PowerP[i] * P_Meas_Cfg->Kpower - Un * In)/(Un * In);

        Pgain = (-Dev)/(1+Dev);
        if(Pgain > 0)
        {
            P_Meas_Cfg->ALL_GPQSx[i] = floor(Pgain * (1 << 15));
        }
        else {
            P_Meas_Cfg->ALL_GPQSx[i] = floor((1 << 16) + Pgain * (1 << 15));
        }

        HT7032L_32Bit_Write(w_All_GPa + i, P_Meas_Cfg->ALL_GPQSx[i]);
        HT7032L_32Bit_Write(w_All_GQa + i, P_Meas_Cfg->ALL_GPQSx[i]);
        HT7032L_32Bit_Write(w_All_GSa + i, P_Meas_Cfg->ALL_GPQSx[i]);
        // г������
        HT7032L_32Bit_Write(w_Fund_GPa + i, P_Meas_Cfg->ALL_GPQSx[i]);
        HT7032L_32Bit_Write(w_Fund_GQa + i, P_Meas_Cfg->ALL_GPQSx[i]);
        HT7032L_32Bit_Write(w_Fund_GSa + i, P_Meas_Cfg->ALL_GPQSx[i]);
        rt_kprintf("GPx = %d\n", P_Meas_Cfg->ALL_GPQSx[i]);
    }
}

//HFConst = 9.02*Vu*Vi*10^11 / (EC*Un*IB)
#define EC      3200
void Meas_HFConstAF_Cali(struct Meas_Cfg_Str * P_Meas_Cfg)
{
    double Vu = 0.0998 * 1;
    double Vi = 1.0 * In/2000 * 3.3 * 2 * 1;
    double HFConstAF_lf = 9.02*Vu*Vi*(1e11) / (EC*Un*In);
    P_Meas_Cfg->HFConstAF = HFConstAF_lf;

    rt_kprintf("HFConstAF = %d\n", P_Meas_Cfg->HFConstAF);

    HT7032L_32Bit_Write(w_HFConstAF, P_Meas_Cfg->HFConstAF);

    // ����ת��ϵ��
    P_Meas_Cfg->Kpower = 386.238/(P_Meas_Cfg->HFConstAF * EC);

//    // ADDR = 0x3D4/3D5/3D6, ��Ǳ����ֵ
//    PStart.Start = (0.6 * P_Q_Har_STart * HT7032L_Un * HT7032L_In * P_Meas_Cfg->HFConstAF * EC)/(386.238 * (1 << 8));
//    HT7032L_32Bit_Write(w_PStart, PStart.val);
//    HT7032L_32Bit_Write(w_QStart, PStart.val);
//    HT7032L_32Bit_Write(w_HarStart, PStart.val);

    char buf[64];
    sprintf(buf, "Kpower = %f\n", P_Meas_Cfg->Kpower);
    rt_kprintf("%s", buf);
}


void Meas_Phase_Calibration(struct Meas_Cfg_Str * P_Meas_Cfg)
{
    uint32_t PowerP[3] = {0};
    double Dev = 0;
    double Pgain = 0;
    for (uint16_t i = 0; i < 3; ++i) {
        for (uint16_t j = 0; j < AVG_NUM; ++j) {
            rt_thread_mdelay(105);
            PowerP[i] += HT7032L_32Bit_Read_Once(r_All_Power_Pa + i);
        }
    }

    for (uint16_t i = 0; i < 3; ++i) {
        PowerP[i] = PowerP[i]/AVG_NUM;

        Dev = (1.0 * PowerP[i] * P_Meas_Cfg->Kpower - Un * In * 0.5)/(Un * In * 0.5);

        Pgain = (-Dev)/(1.732050807568877);
        if(Pgain > 0)
        {
            P_Meas_Cfg->ALL_Gphs[i] = floor(Pgain * (1 << 15));
        }
        else {
            P_Meas_Cfg->ALL_Gphs[i] = floor((1 << 16) + Pgain * (1 << 15));
        }

        HT7032L_32Bit_Write(w_All_GphsA0 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
        HT7032L_32Bit_Write(w_All_GphsA1 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
        HT7032L_32Bit_Write(w_All_GphsA2 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
        // г������
        HT7032L_32Bit_Write(w_Fund_GphsA0 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
        HT7032L_32Bit_Write(w_Fund_GphsA1 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
        HT7032L_32Bit_Write(w_Fund_GphsA2 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
        rt_kprintf("GPhs = %d\n", P_Meas_Cfg->ALL_Gphs[i]);
    }
}

void Meas_Poffset_Calibration(struct Meas_Cfg_Str * P_Meas_Cfg)
{
    // ����У��
    uint32_t PowerP[ENUM_PHASE_MAX] = {0};
    double Dev = 0;
    int32_t Poffset = 0;
    for (uint16_t i = 0; i < 3; ++i) {
        for (uint16_t j = 0; j < AVG_NUM; ++j) {
            rt_thread_mdelay(105);
            PowerP[i] += HT7032L_32Bit_Read_Once(r_All_Power_Pa + i);
        }
    }

    for (uint16_t i = 0; i < ENUM_PHASE_MAX; ++i) {
        PowerP[i] = PowerP[i]/AVG_NUM;

        Dev = (1.0 * PowerP[i] * P_Meas_Cfg->Kpower - 220 * 0.05)/(220 * 0.05);

        Poffset = 220 * 0.05 * EC * P_Meas_Cfg->HFConstAF * Dev/386.238;

        HT7032L_32Bit_Write(w_All_PowerOffset_Pa + i, Poffset);
        // г������
        HT7032L_32Bit_Write(w_Fund_PowerOffset_Pa + i, Poffset);
        rt_kprintf("Poffset = %d\n", Poffset);
    }
}

void Meas_Qoffset_Calibration(struct Meas_Cfg_Str * P_Meas_Cfg)
{
    // ����У��
    uint32_t PowerP[ENUM_PHASE_MAX] = {0};
    double Dev = 0;
    int32_t Qoffset = 0;
    for (uint16_t i = 0; i < 3; ++i) {
        for (uint16_t j = 0; j < AVG_NUM; ++j) {
            rt_thread_mdelay(105);
            PowerP[i] += HT7032L_32Bit_Read_Once(r_All_Power_Qa + i);
        }
    }

    for (uint16_t i = 0; i < ENUM_PHASE_MAX; ++i) {
        PowerP[i] = PowerP[i]/AVG_NUM;

        Dev = (1.0 * PowerP[i] * P_Meas_Cfg->Kpower - Un * 0.05)/(Un * 0.05);

        Qoffset = Un * 0.05 * EC * P_Meas_Cfg->HFConstAF * Dev/386.238;

        HT7032L_32Bit_Write(w_All_PowerOffset_Qa + i, Qoffset);
        // г������
        HT7032L_32Bit_Write(w_Fund_PowerOffset_Qa + i, Qoffset);
        rt_kprintf("Qoffset = %d\n", Qoffset);
    }
}

void Meas_RMSoffset_Calibration(struct Meas_Cfg_Str * P_Meas_Cfg)
{
    // ����У��
    uint32_t RMS[6] = {0};
    int32_t RMSoffset = 0;
    for (uint16_t i = 0; i < 6; ++i) {
        for (uint16_t j = 0; j < AVG_NUM; ++j) {
            rt_thread_mdelay(105);
            RMS[i] += HT7032L_32Bit_Read_Once(r_All_RMS_Ua + i);
        }
    }

    for (uint16_t i = 0; i < 6; ++i) {
        RMS[i] = RMS[i]/AVG_NUM;

        RMSoffset = (RMS[i] * RMS[i])/(1 << 7);
        HT7032L_32Bit_Write(w_All_RmsOffset_Ua + i, RMSoffset);
        // г������
        HT7032L_32Bit_Write(w_Fund_RmsOffset_Ua + i, RMSoffset);
        rt_kprintf("RMSoffset = %d\n", RMSoffset);
    }
}




// ����У��ϵ��������ҵ��
void Meas_Calibration_Cache(struct Meas_Cfg_Str * P_Meas_Cfg)
{
    rt_memcpy(&HT7032L_Meas_Cfg, P_Meas_Cfg, sizeof(struct Meas_Cfg_Str));
}

// д��У׼ϵ��
void Meas_Calibration_Set(struct Meas_Cfg_Str * P_Meas_Cfg)
{
    Meas_Calibration_Cache(P_Meas_Cfg);
    for (uint16_t i = 0; i < ENUM_UMAX; ++i) {
        rt_thread_mdelay(10);
        HT7032L_32Bit_Write(w_Gain_Ua+i, P_Meas_Cfg->Gain_Ux[i]);
    }

    for (uint16_t i = 0; i < ENUM_IMAX; ++i) {
        rt_thread_mdelay(10);
        HT7032L_32Bit_Write(w_Gain_Ia+i, P_Meas_Cfg->Gain_Ix[i]);
    }

    // Ǳ����ֵ
//    PStart.Start = (0.6 * P_Q_Har_STart * HT7032L_Un * HT7032L_In * P_Meas_Cfg->HFConstAF * EC)/(386.238 * (1 << 8));
    PStart.Start = (1.0 * P_Q_Har_STart * HT7032L_Un * HT7032L_In * P_Meas_Cfg->HFConstAF * EC)/(386.238 * (1 << 8));
    HT7032L_32Bit_Write(w_PStart, PStart.val);
    HT7032L_32Bit_Write(w_QStart, PStart.val);
    HT7032L_32Bit_Write(w_HarStart, PStart.val);

    HT7032L_32Bit_Write(w_HFConstAF, P_Meas_Cfg->HFConstAF);

    // ��λУ��
    for (uint16_t i = 0; i < ENUM_PHASE_MAX; ++i) {
        HT7032L_32Bit_Write(w_All_GphsA0 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
        HT7032L_32Bit_Write(w_All_GphsA1 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
        HT7032L_32Bit_Write(w_All_GphsA2 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
        // г������
        HT7032L_32Bit_Write(w_Fund_GphsA0 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
        HT7032L_32Bit_Write(w_Fund_GphsA1 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
        HT7032L_32Bit_Write(w_Fund_GphsA2 + 3*i, P_Meas_Cfg->ALL_Gphs[i]);
    }

    for (uint16_t i = 0; i < ENUM_PHASE_MAX; ++i) {
        HT7032L_32Bit_Write(w_All_GPa + i, P_Meas_Cfg->ALL_GPQSx[i]);
        HT7032L_32Bit_Write(w_All_GQa + i, P_Meas_Cfg->ALL_GPQSx[i]);
        HT7032L_32Bit_Write(w_All_GSa + i, P_Meas_Cfg->ALL_GPQSx[i]);
        // г������
        HT7032L_32Bit_Write(w_Fund_GPa + i, P_Meas_Cfg->ALL_GPQSx[i]);
        HT7032L_32Bit_Write(w_Fund_GQa + i, P_Meas_Cfg->ALL_GPQSx[i]);
        HT7032L_32Bit_Write(w_Fund_GSa + i, P_Meas_Cfg->ALL_GPQSx[i]);
    }

//    HT7032L_32Bit_Write(w_All_PowerOffset_Pa, -46);
//    HT7032L_32Bit_Write(w_Fund_PowerOffset_Pa, -46);
//    HT7032L_32Bit_Write(w_All_PowerOffset_Pb, 52);
//    HT7032L_32Bit_Write(w_Fund_PowerOffset_Pb, 52);
//    HT7032L_32Bit_Write(w_All_PowerOffset_Pc, 47);
//    HT7032L_32Bit_Write(w_Fund_PowerOffset_Pc, 47);
//
//    HT7032L_32Bit_Write(w_All_PowerOffset_Qa, -62);
//    HT7032L_32Bit_Write(w_Fund_PowerOffset_Qa, -62);
//    HT7032L_32Bit_Write(w_All_PowerOffset_Qb, 98);
//    HT7032L_32Bit_Write(w_Fund_PowerOffset_Qb, 98);
//    HT7032L_32Bit_Write(w_All_PowerOffset_Qc, 32);
//    HT7032L_32Bit_Write(w_Fund_PowerOffset_Qc, 32);

    rt_kprintf("Meas_Calibration Write OK\n");
}


uint32_t Ux_Trans(uint8_t Channl, uint32_t Reg_Val)
{
    return Reg_Val *HT7032L_Meas_Cfg.Trans_Ux[Channl];
}

uint32_t Ix_Trans(uint8_t Channl, uint32_t Reg_Val, uint16_t CT)
{
    return 1.0 * Reg_Val * HT7032L_Meas_Cfg.Trans_Ix[Channl] * CT;
}

int32_t PQSx_Trans(uint8_t Channl, int32_t Reg_Val, uint16_t CT)
{
    if(ENUM_PT == Channl){
        return Reg_Val * HT7032L_Meas_Cfg.Kpower * 2 * CT;
    }
    else{
        return Reg_Val * HT7032L_Meas_Cfg.Kpower * CT;
    }
}

int32_t Freq_Trans(int32_t Reg_Val)
{
    return 100.0 * Reg_Val / (1 << 13);
}

int32_t All_PFx_Trans(int32_t Reg_Val)
{
    return 1000.0 * ((Reg_Val << 8) >> 8) / (1 << 23);
}

//ϰ�߷�ʽ
int16_t changAng(int16_t ang)
{
    //ϰ�߷�ʽ�л�����ʽ��ʽ
    ang = 3600 - ang;
    //0~360�л���-180~180
    if(ang > 1800) return ang - 3600;
    else return ang;
}
// ��Ǽ���
int32_t PhaseAngle_Trans(int32_t Reg_Val)
{
    return changAng(10.0 * 180 * Reg_Val / (1 << 20));
}


int16_t Tran2StdAng(int16_t Ang)
{
    if(Ang < -1800)
        Ang += 3600;
    if(Ang > 1800)
        Ang -= 3600;
    return Ang;
}


void HT7032L_Init(void)
{
    User_Spi_Init();
}



