#include "share_memory.h"


#include "meas_data.h"
#include "harm_calc.h"

#include <rtdevice.h>

#include "user_kiko.h"

#include "share_memory_cfg.h"

#include "inv_ctrl.h"



extern uint32_t __linux_share_rpmsg_start__[];
extern uint32_t __linux_share_rpmsg_end__[];

uint8_t *p_share_mem = (uint8_t *)__linux_share_rpmsg_start__;



struct shm_data_str{
    struct Meas_Float_Val_Str g_Show_Meas_Val;
    struct Harm_Meas_f32_Str Show_Harm_Meas_f32;

    // float INV_PWR_CTRL[10];
    float KI_STA[10];        // 开入状态
    float KO_STA[10];        // 开出状态
    // float CTRL_POINT[10];   // 控制点，由独立核写入，Linux核读取使用

    
};
// // 下行值品质quality
// struct shm_860data_quality_str{
//     BYTE quality[SHM_860_DOWN_DATA_MAX];
// };
// //Linux下行值
// struct shm_860data_calc_str{
//     float calc[SHM_860_DOWN_DATA_MAX];
// };

// linux提供共享内存数据结构
// 由Linux提供初始化结构体函数接口，初始化共享内存数据结构
// 上电等待共享内存，shm_setsync_8100_flg标志置1，则所有定值就准备好了
/// 李凡提供共享内存数据交互接口
#define SHM_PHYS_ADDR 0x07800000

// 上电清掉共享内存里的事件记录区，避免残留上一次运行的事件
void share_memory_evt_clear(void)
{
    uint8_t  *pArea = getEvtAreaBase();
    uint32_t  size  = getEvtAreaSize();

    if (pArea == NULL || size == 0)
    {
        rt_kprintf("share_memory_evt_clear: evt area not ready\n");
        return;
    }

    rt_memset(pArea, 0, size);
    rt_kprintf("share_memory_evt_clear: %p, %d bytes\n", pArea, size);
}

void shm_init(void)
{
    tdsShmFrame    *g_pshmFrame;
    g_pshmFrame = (tdsShmFrame *)SHM_PHYS_ADDR;
    connect_shm(g_pshmFrame);

    rt_kprintf("%p\n", &((get_8600_data_frame()->shm_init_set_flg)));

    while(get_8600_data_frame()->shm_init_set_flg == 0)
    {
        rt_kprintf("wait_shm_ready...\n");
        rt_thread_mdelay(1000);
    }
    rt_kprintf("shm is ready!\n");

    share_memory_model_init();
    share_memory_evt_clear();
}

tdsSetRamCalc* shm_get_setting1_ptr(void)
{
    return get_8600_data_frame()->shm_set1_ram;

}

tdsSetRamCalc* shm_get_setting2_ptr(void)
{
    return get_8600_data_frame()->shm_set2_ram;

}

struct ctrl_point_str
{
    float ctrl_point;
    uint32_t ctrl_point_flg;
};
struct ctrl_point_str ctrl_point[10];

void ctrl_point_set(uint32_t index, float val)
{
    if(index < 10){
        ctrl_point[index].ctrl_point = val;
        ctrl_point[index].ctrl_point_flg = 1;
    }
}

void ctrl_point_set_cmd(int argc, void** argv)
{
    if(argc >= 3){
        uint32_t index = strtol(argv[1], RT_NULL, 10);
        int int_val = strtol(argv[2], RT_NULL, 10);
        float val = int_val;
        ctrl_point_set(index, val);
        rt_kprintf("ctrl_point_set_cmd: index=%d, val=%d\n", index, int_val);
    }
}
MSH_CMD_EXPORT(ctrl_point_set_cmd, ctrl_point_set_cmd);


void shm_up_meas_8100(void)
{
    tds8100CalcFrame * pCalcFrame = get_8100_calc_frame();

    // if(pCalcFrame == NULL || index >= CN_8100_VECTOR_CHNL_MAX)
    if(pCalcFrame == NULL)
    return;

    WORD wSaveCnt = pCalcFrame->tCtrl.wSaveCnt;

    // 更新数据
    struct shm_data_str *pShmData = (struct shm_data_str *)&pCalcFrame->calc[wSaveCnt].measure;
#if 0
    rt_memcpy(&shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[Ua_HRat_H02]],
            &Show_Harm_Meas_f32, 
            sizeof(Show_Harm_Meas_f32)); 

    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[KI01_STA]] = getKI(0);
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[KI02_STA]] = getKI(1);
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[KI03_STA]] = getKI(2);
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[KI04_STA]] = getKI(3);
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[KO01_STA]] = getKO(0);
    shm_up_cfg.shm_up_val[shm_up_cfg.shm_up_idx[KO02_STA]] = getKO(1);

    rt_memcpy(pShmData, shm_up_cfg.shm_up_val, sizeof(shm_up_cfg.shm_up_val));
#endif

#if 1
    rt_memcpy(&pShmData->g_Show_Meas_Val, &g_ShowMeas_Float_Val, sizeof (g_ShowMeas_Float_Val));
    rt_memcpy(&pShmData->Show_Harm_Meas_f32, &Show_Harm_Meas_f32, sizeof (Show_Harm_Meas_f32));
    pShmData->KI_STA[0] = getKI(0);
    pShmData->KI_STA[1] = getKI(1);
    pShmData->KI_STA[2] = getKI(2);
    pShmData->KI_STA[3] = getKI(3);
    pShmData->KO_STA[0] = getKO(0);
    pShmData->KO_STA[1] = getKO(1);

    // pShmData->INV_PWR_CTRL[0] = get_inv_ctrl(0);
    // pShmData->INV_PWR_CTRL[1] = get_inv_ctrl(1);
    // pShmData->INV_PWR_CTRL[2] = get_inv_ctrl(2);
    // pShmData->INV_PWR_CTRL[3] = get_inv_ctrl(3);
    // pShmData->INV_PWR_CTRL[4] = get_inv_ctrl(4);
    // pShmData->INV_PWR_CTRL[5] = get_inv_ctrl(5);
    // pShmData->INV_PWR_CTRL[6] = get_inv_ctrl(6);
    // pShmData->INV_PWR_CTRL[7] = get_inv_ctrl(7);
    // pShmData->INV_PWR_CTRL[8] = get_inv_ctrl(8);
    // pShmData->INV_PWR_CTRL[9] = get_inv_ctrl(9);

#endif
    updateCurrentWriteCnt();
}



void shm_set_measure(void)
{
    shm_up_meas_8100();

}


void Share_memory_Trans_Thread(void *args)
{
    
    while(1) {
        shm_set_measure();


        ctu_cfg_check();
        rt_thread_mdelay(1000);
    }

}


struct shm_860data_quality_val_str
{
    BYTE *quality;      // 共享内存品质指针
    BYTE quality_val;   // 品质值，由共享内存中数据转存得到
    float *pfVal;       // 共享内存值指针
    float fVal;         // 值，由共享内存中数据转存得到
    char *name;         // 下行值模型名称
};
struct shm_860data_quality_val_str quality_val[] = {
    {NULL, 0, NULL, 0.0f, TO_STR(Timestamp)},        // 时间戳

    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL01)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL02)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL03)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL04)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL05)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL06)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL07)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL08)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL09)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL10)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL11)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_PWR_CTRL12)},

    {NULL, 0, NULL, 0.0f, TO_STR(CTRL_POINT01)},
    {NULL, 0, NULL, 0.0f, TO_STR(CTRL_POINT02)},
    {NULL, 0, NULL, 0.0f, TO_STR(CTRL_POINT03)},
    {NULL, 0, NULL, 0.0f, TO_STR(CTRL_POINT04)},
    {NULL, 0, NULL, 0.0f, TO_STR(CTRL_POINT05)},
    {NULL, 0, NULL, 0.0f, TO_STR(CTRL_POINT06)},
    {NULL, 0, NULL, 0.0f, TO_STR(CTRL_POINT07)},
    {NULL, 0, NULL, 0.0f, TO_STR(CTRL_POINT08)},
    {NULL, 0, NULL, 0.0f, TO_STR(CTRL_POINT09)},
    {NULL, 0, NULL, 0.0f, TO_STR(CTRL_POINT10)},
        

    {NULL, 0, NULL, 0.0f, TO_STR(INV_U1A)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_U1B)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_U1C)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I1A)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I1B)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I1C)},

    {NULL, 0, NULL, 0.0f, TO_STR(INV_U2A)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_U2B)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_U2C)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I2A)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I2B)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I2C)},

    {NULL, 0, NULL, 0.0f, TO_STR(INV_U3A)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_U3B)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_U3C)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I3A)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I3B)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I3C)},

    {NULL, 0, NULL, 0.0f, TO_STR(INV_U4A)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_U4B)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_U4C)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I4A)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I4B)},
    {NULL, 0, NULL, 0.0f, TO_STR(INV_I4C)},

    {NULL, 0, NULL, 0.0f, TO_STR(KO01_SET)},
    {NULL, 0, NULL, 0.0f, TO_STR(KO02_SET)},
    {NULL, 0, NULL, 0.0f, TO_STR(KO03_SET)},
    {NULL, 0, NULL, 0.0f, TO_STR(KO04_SET)},
    {NULL, 0, NULL, 0.0f, TO_STR(KO05_SET)},
    {NULL, 0, NULL, 0.0f, TO_STR(KO06_SET)},
    {NULL, 0, NULL, 0.0f, TO_STR(KO07_SET)},
    {NULL, 0, NULL, 0.0f, TO_STR(KO08_SET)},
    {NULL, 0, NULL, 0.0f, TO_STR(KO09_SET)},
    {NULL, 0, NULL, 0.0f, TO_STR(KO10_SET)},
    
    {NULL, 0, NULL, 0.0f, TO_STR(Cali_Set)},
};

// 打印单个模型数据
void show_shm_860_data(char *name, BYTE quality, float fVal)
{
    int int_val = fVal;
    char buf[100];
    sprintf(buf, "%s\t: quality=%d, fVal=%f, int_val=%d", name, quality, fVal, int_val);
    rt_kprintf("%s\n", buf);
}


void shm_down_cail_clear(void)
{
    *quality_val[Cali_Set].pfVal = 0;
}

void shm_down_data_860(void)
{
    // for(uint32_t i = 0; i < sizeof(quality_val) / sizeof(quality_val[0]); i++) {
    //     if(0 != *quality_val[i].quality){
    //         show_shm_860_data(quality_val[i].name, *quality_val[i].quality, *quality_val[i].pfVal);
    //     }
    // }
    if(0 != *quality_val[Cali_Set].quality){
        if(0 != *quality_val[Cali_Set].pfVal){
            uint32_t quality_val_int = *quality_val[Cali_Set].pfVal;
            HT7032L_Cali_Set(quality_val_int);
        }
        *quality_val[Cali_Set].quality = 0;
    }

    if(0 != *quality_val[KO01_SET].quality){
        if(0 == *quality_val[KO01_SET].pfVal){
            yk_ko_set(0, 0);
        }
        else{
            yk_ko_set(0, 1);
        }
        *quality_val[KO01_SET].quality = 0;
    }

    if(0 != *quality_val[KO02_SET].quality){
        if(0 == *quality_val[KO02_SET].pfVal){
            yk_ko_set(1, 0);
        }
        else{
            yk_ko_set(1, 1);
        }
        *quality_val[KO02_SET].quality = 0;
    }
    // 逆变器控制
    for(uint32_t i = 0; i < 4; i++) {
        for(uint32_t j = 0; j < 3; j++) {
            if(*quality_val[INV_U1A + i * 3 * 2 + j].quality == 1 && *quality_val[INV_I1A + i * 3 * 2 + j].quality == 1){
                *quality_val[INV_U1A + i * 3 * 2 + j].quality = 0;
                *quality_val[INV_I1A + i * 3 * 2 + j].quality = 0;
                write_inv_ctrl(*quality_val[INV_U1A + i * 3 * 2 + j].pfVal, *quality_val[INV_I1A + i * 3 * 2 + j].pfVal, i, j);
                *quality_val[INV_PWR_CTRL01 + i * 3 + j].pfVal = get_inv_ctrl(i, j);
                *quality_val[INV_PWR_CTRL01 + i * 3 + j].quality = 1;
            }
        }
    }
    
}

void shm_down_Thread(void *args)
{
    for(uint32_t i = 0; i < sizeof(quality_val) / sizeof(quality_val[0]); i++) {
        quality_val[i].pfVal = get860MeasurebyName(quality_val[i].name, &quality_val[i].quality);
        if(quality_val[i].pfVal == NULL || quality_val[i].quality == NULL)
        {
            rt_kprintf("pfVal failed, quality failed\n");
        }
    }
    rt_kprintf("shm_down_Thread: 860 modle init done\n");
    while(1) {
        shm_down_data_860();
        rt_thread_mdelay(50);
    }
}

// 打印所有模型数据
void Show_Shm_860_Cmd(int argc, void** argv)
{
    for(uint32_t i = 0; i < sizeof(quality_val) / sizeof(quality_val[0]); i++) {
        show_shm_860_data(quality_val[i].name, quality_val[i].quality_val, quality_val[i].fVal);
    }
}
MSH_CMD_EXPORT(Show_Shm_860_Cmd, show shm 860 data);


// 事件记录上送功能 pushActEvt
void shm_evt_push(void)
{
    tdsActAlmRec rec = {0};
    rec.tvActTick.tv_sec = 1234567890;
    rec.tvActTick.tv_usec = 123456;
    rec.dwTripTime = 1234;
    rec.dwQuality = 0x00000001;
    rec.byActPhase = 0xff;
    rec.byActState = CN_REC_ACTION;

    pushActEvt(&rec);
}
MSH_CMD_EXPORT(shm_evt_push, shm evt push);



void Share_Mem_Init(void)
{
    rt_kprintf("Share Memory size: = %d\n", __linux_share_rpmsg_end__ - __linux_share_rpmsg_start__);
}


int Share_Mem_Read(uint32_t flashaddr, void* data, uint32_t len)
{
    rt_memcpy(data, &p_share_mem[flashaddr], len);
    return 0;
}

int Share_Mem_Write(uint32_t flashaddr, void* data, uint32_t len)
{
    rt_memcpy(&p_share_mem[flashaddr], data, len);
    return 0;
}


void Share_Mem_Cmd(int argc, void** argv)
{
    if(argc >= 4){
        if(0 == rt_memcmp("R", argv[1], 1)) {
            uint32_t addr = strtol(argv[2], NULL, 10);
            uint32_t len  = strtol(argv[3], NULL, 10);
            rt_kprintf("Share Mem Read: addr = %d, len = %d\n", addr, len);
            for(uint32_t i = 0; i < len; i++) {
                rt_kprintf("%02x ", p_share_mem[addr + i]);
            }
            rt_kprintf("\n");
        }
        else if(0 == rt_memcmp("W", argv[1], 1)) {
            uint32_t addr = strtol(argv[2], NULL, 10);
            uint8_t val = strtol(argv[3], NULL, 10);
            p_share_mem[addr] = val;
            rt_kprintf("Share Mem Write: addr = %d, val = %d\n", addr, val);
            return;
        }
    }
}
MSH_CMD_EXPORT(Share_Mem_Cmd, share memory command);
