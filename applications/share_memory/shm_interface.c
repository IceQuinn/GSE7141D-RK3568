#include "shm_interface.h"
#include <string.h>
#include <stdio.h>

tdsShmFrame * m_pShmFrame = NULL;

WORD current_sampADFrame_saveCnt = 0;
WORD current_8100CalcFrame_readCnt = 0;
WORD current_860CalcFrame_readCnt = 0;//860维护的共享内存断面只使用0区其他区暂时不需要
WORD current_8101CalcFrame_readCnt = 0;
linux_timeval   current_timeval = {0,0};

tdsSetRamCalc   m_set_ram1[CN_SET_CHNL_MAX];
tdsSetRamCalc   m_set_ram2[CN_SET_CHNL_MAX];
tdsSetRamCalc   m_set_ram3[CN_SET_CHNL_MAX];
BYTE            m_softyb_ram[CN_SOFTYB_CHNL_MAX];

void init_shm()
{
    if(m_pShmFrame == NULL) return;
    memset((void*)m_pShmFrame, 0, sizeof (tdsShmFrame));
#if 0    
// 替代 memset：使用 volatile 指针逐个 word (4字节) 写入
    volatile int *pDatBuf = (volatile int *)m_pShmFrame;
    int words = sizeof(tdsShmFrame) / sizeof(int);
    
    for (int i = 0; i < words; i++) {
        pDatBuf[i] = 0;
    } 
    
    // 2. 处理末尾不足 4 字节的部分
    int remainder = sizeof(tdsShmFrame) % 4;
    if (remainder > 0) {
        volatile char* d8 = (volatile char*)&pDatBuf[words];
        for (int i = 0; i < remainder; i++) {
            d8[i] = 0;
        }
    }
//====================================================    
#endif

    tdsShmHdr * pHdr = &m_pShmFrame->hdr;
    pHdr->magic = SHM_MAGIC_NUMBER;
    pHdr->version = SHM_VERSION;
    pHdr->size = sizeof (tdsShmFrame);

    pHdr->shm_modle_offset = sizeof (tdsShmHdr);
    pHdr->shm_modle_size = sizeof (tdsShmModle);

    pHdr->shm_8600_data_offset = pHdr->shm_modle_offset + pHdr->shm_modle_size;
    pHdr->shm_8600_data_size = sizeof (tds8600DataFrame);
    printf("===========init_shm--OK\n");
}

void init_shm2()
{
    if(m_pShmFrame == NULL) return;
    //memset((void*)m_pShmFrame, 0, sizeof (tdsShmFrame));
#if 1    
// 替代 memset：使用 volatile 指针逐个 word (4字节) 写入
    volatile int *pDatBuf = (volatile int *)m_pShmFrame;
    int words = sizeof(tdsShmFrame) / sizeof(int);
    
    for (int i = 0; i < words; i++) {
        pDatBuf[i] = 0;
    } 
    
    // 2. 处理末尾不足 4 字节的部分
    int remainder = sizeof(tdsShmFrame) % 4;
    if (remainder > 0) {
        volatile char* d8 = (volatile char*)&pDatBuf[words];
        for (int i = 0; i < remainder; i++) {
            d8[i] = 0;
        }
    }
//====================================================    
#endif

    tdsShmHdr * pHdr = &m_pShmFrame->hdr;
    pHdr->magic = SHM_MAGIC_NUMBER;
    pHdr->version = SHM_VERSION;
    pHdr->size = sizeof (tdsShmFrame);

    pHdr->shm_modle_offset = sizeof (tdsShmHdr);
    pHdr->shm_modle_size = sizeof (tdsShmModle);

    pHdr->shm_8600_data_offset = pHdr->shm_modle_offset + pHdr->shm_modle_size;
    pHdr->shm_8600_data_size = sizeof (tds8600DataFrame);
    printf("===========init_shm--OK\n");
}


BYTE check_shm()
{
    if(m_pShmFrame == NULL) return EN_CHECK_SHM_ERR_NULL;

    tdsShmHdr * pHdr = &m_pShmFrame->hdr;

    if(pHdr->magic != SHM_MAGIC_NUMBER) return EN_CHECK_SHM_ERR_MAGIC;
    if(pHdr->version != SHM_VERSION) return EN_CHECK_SHM_ERR_VERSION;
    if(pHdr->size != sizeof (tdsShmFrame)) return EN_CHECK_SHM_ERR_SIZE;

    if(pHdr->shm_modle_offset != sizeof (tdsShmHdr)) return EN_CHECK_SHM_ERR_MODLE_OFFSET;
    if(pHdr->shm_modle_size != sizeof (tdsShmModle)) return EN_CHECK_SHM_ERR_MODLE_SIZE;

    if(pHdr->shm_8600_data_offset != pHdr->shm_modle_offset + pHdr->shm_modle_size) return EN_CHECK_SHM_ERR_8600_DATA_OFFSET;
    if(pHdr->shm_8600_data_size != sizeof (tds8600DataFrame)) return EN_CHECK_SHM_ERR_8600_DATA_SIZE;

    return EN_CHECK_SHM_OK;
}

BYTE create_shm(void *pShmFrame)
{
    m_pShmFrame = (tdsShmFrame *)pShmFrame;
    printf("===create_shm=m_pShmFrame=%p=========1\n", m_pShmFrame);
	//否则需要初始化共享内存
	init_shm();
    
    if(EN_CHECK_SHM_OK == check_shm())
    {printf("===create_shm==========2\n");
        //若校验一致，则说明共享内存已经被初始化过，可直接连接使用
        return EN_CREATE_RESET;
    }
    return EN_CREATE_UP;
}

BYTE connect_shm(void *pShmFrame)
{
#if 0    
    m_pShmFrame = (tdsShmFrame *)pShmFrame;
    printf("============here 1  m_pShmFrame=%p\n", m_pShmFrame);
	init_shm2();
    printf("============interface \n");
    //返回校验结果
    return check_shm();
 #else
    m_pShmFrame = (tdsShmFrame *)pShmFrame;
    printf("============connect_shm  m_pShmFrame=%p\n", m_pShmFrame);
    if(EN_CHECK_SHM_OK == check_shm())
    {printf("===connect_shm=check_shm OK=========2\n");
        //若校验一致，则说明共享内存已经被初始化过，可直接连接使用
        return EN_CHECK_SHM_OK;
    }
    //否则需要初始化共享内存
    init_shm2();
    return EN_CREATE_UP;    
 #endif
}


tdsDeviceInfo *getDeviceInfo()
{
    if(m_pShmFrame == NULL) return NULL;
    printf("===getDeviceInfo=====\n");
    return &m_pShmFrame->modle.deviceInfo;
}

tdsMeasureInfo *getMeasure8100Info(unsigned short index)
{
	if(m_pShmFrame == NULL || index >= CN_8100_VECTOR_CHNL_MAX )
    {
        printf("Bare Measure Shm Index Over end!\n");
        return NULL;
    } 

	return &m_pShmFrame->modle.measure_8100_Info[index];
}

tdsMeasureInfo *getMeasure860Info(unsigned short index)
{
	if(m_pShmFrame == NULL || index >= CN_8600_VECTOR_CHNL_MAX )
    {
        printf("Linux Measure Shm Index Over end!\n");
        return NULL;
    } 

	return &m_pShmFrame->modle.measure_860_Info[index];
}


tdsSettingInfo *getSettingInfo1(unsigned short index)
{
    if(m_pShmFrame == NULL || index >= CN_SET_CHNL_MAX )
    {
        printf("Setting1 Shm Index Over end!\n");
        return NULL;
    } 

    return &m_pShmFrame->modle.settingInfo1[index];
}

tdsSettingInfo *getSettingInfo2(unsigned short index)
{
	if(m_pShmFrame == NULL || index >= CN_SET_CHNL_MAX )
    {
        printf("Setting2 Shm Index Over end!\n");
        return NULL;
    }     

	return &m_pShmFrame->modle.settingInfo2[index];
}


tdsSettingInfo *getSettingInfo3(unsigned short index)
{
	if(m_pShmFrame == NULL || index >= CN_SET_CHNL_MAX )
    {
        printf("Setting3 Shm Index Over end!\n");
        return NULL;
    }     

	return &m_pShmFrame->modle.settingInfo3[index];
}



tdsEvtInfo *getActInfo(unsigned short index)
{
    if(m_pShmFrame == NULL || index >= CN_ACT_CHNL_MAX )
    {
        printf("Act Shm Index Over end!\n");
        return NULL;
    }     

    return &m_pShmFrame->modle.actInfo[index];
}

tdsEvtInfo *getAlmInfo(unsigned short index)
{
    if(m_pShmFrame == NULL || index >= CN_ALM_CHNL_MAX )
    {
        printf("Alm Shm Index Over end!\n");
        return NULL;
    }        

    return &m_pShmFrame->modle.almInfo[index];
}

//事件区缓冲地址，事件全量刷新直接在此地址上按字节写入，不经过任何数据结构
uint8_t *getEvtAreaBase(void)
{
    if(m_pShmFrame == NULL) return NULL;

    return (uint8_t *)&m_pShmFrame->shm_8600_data_frame.shm_Alm_ram;
}

//事件区可用字节数
uint32_t getEvtAreaSize(void)
{
    if(m_pShmFrame == NULL) return 0;

    return (uint32_t)sizeof (m_pShmFrame->shm_8600_data_frame.shm_Alm_ram);
}


// tdsEnergyFrame  * get_energy_frame()
// {
//     if(m_pShmFrame == NULL) return NULL;
// 
//     return &m_pShmFrame->shm_8600_data_frame.shm_energy_ram;
// }


tdsActAlmFrame *get_8100_act_frame()
{
	if(m_pShmFrame == NULL) return NULL;

	return &m_pShmFrame->shm_8600_data_frame.shm_Act_ram;
}

tdsActAlmFrame *get_8100_alm_frame()
{
	if(m_pShmFrame == NULL) return NULL;

	return &m_pShmFrame->shm_8600_data_frame.shm_Alm_ram;
}


tds8600DataFrame *get_8600_data_frame()
{
    if(m_pShmFrame == NULL) return NULL;
    //printf("get_8600_data_frame===%p\n", m_pShmFrame);
    return &m_pShmFrame->shm_8600_data_frame;
}

unsigned short getMeasure8100Index(char *id)
{
	WORD index = 0;
	while (index < CN_8100_VECTOR_CHNL_MAX) 
    {
		tdsMeasureInfo * pInfo = getMeasure8100Info(index);
        //printf("-----tmp 02-1 %p\n", pInfo);
		if((pInfo == NULL) ||(pInfo->ch_id[0] == '\0'))
			return CN_DEFAULT_INDEX;

        CHAR cStrVal[32] = {0};
        for(int i = 0; i<32;  i++)
        {
            cStrVal[i] = pInfo->ch_id[i];  
        }      
        //printf("id = %s shm-chlname = %s \n", id, cStrVal);

		//if(strcmp(id, pInfo->ch_id) == 0)
        if(strcmp(id, cStrVal) == 0)
		{
            // printf("Measure8100Index = %d\n", index);
			return index;
		}
		index++;
	}
	return CN_DEFAULT_INDEX;
}

unsigned short getMeasure860Index(char *id)
{
	WORD index = 0;
	while (index < CN_8600_VECTOR_CHNL_MAX) 
    {
		tdsMeasureInfo * pInfo = getMeasure860Info(index);
        //printf("-----tmp 02-1 %p\n", pInfo);
		if((pInfo == NULL) ||(pInfo->ch_id[0] == '\0'))
			return CN_DEFAULT_INDEX;

        CHAR cStrVal[32] = {0};
        for(int i = 0; i<32;  i++)
        {
            cStrVal[i] = pInfo->ch_id[i];  
        }      
        //printf("id = %s shm-chlname = %s \n", id, cStrVal);

		//if(strcmp(id, pInfo->ch_id) == 0)
        if(strcmp(id, cStrVal) == 0)
		{
            // printf("Measure860Index = %d\n", index);
			return index;
		}
		index++;
	}
	return CN_DEFAULT_INDEX;
}


unsigned short getSetting1Index(char *id)
{
    WORD index = 0;
    while (index < CN_SET_CHNL_MAX) {
        tdsSettingInfo * pInfo = getSettingInfo1(index);

        if((pInfo == NULL) ||(pInfo->ch_id[0] == '\0'))
            return CN_DEFAULT_INDEX;

        CHAR cStrVal[32] = {0};
        for(int i = 0; i<32;  i++)
        {
            cStrVal[i] = pInfo->ch_id[i];    
        }    
        printf("id = %s shm-Set1chlname = %s \n", id, cStrVal);

        //if(strcmp(id, pInfo->ch_id) == 0)
        if(strcmp(id, cStrVal) == 0)
        {
            return index;
        }
        index++;
    }
    return CN_DEFAULT_INDEX;
}

unsigned short getSetting2Index(char *id)
{
	WORD index = 0;
	while (index < CN_SET_CHNL_MAX) {
		tdsSettingInfo * pInfo = getSettingInfo2(index);

		if((pInfo == NULL) ||(pInfo->ch_id[0] == '\0'))
			return CN_DEFAULT_INDEX;
        CHAR cStrVal[32] = {0};
        for(int i = 0; i<32;  i++)
        {
            cStrVal[i] = pInfo->ch_id[i];   
        }     
        printf("id = %s shm-Set2chlname = %s \n", id, cStrVal);

		//if(strcmp(id,pInfo->ch_id) == 0)
        if(strcmp(id, cStrVal) == 0)
		{
			return index;
		}
		index++;
	}
	return CN_DEFAULT_INDEX;
}

unsigned short getSetting3Index(char *id)
{
	WORD index = 0;
	while (index < CN_SET_CHNL_MAX) {
		tdsSettingInfo * pInfo = getSettingInfo3(index);

		if((pInfo == NULL) ||(pInfo->ch_id[0] == '\0'))
			return CN_DEFAULT_INDEX;
        CHAR cStrVal[32] = {0};
        for(int i = 0; i<32;  i++)
        {
            cStrVal[i] = pInfo->ch_id[i];    
        }    
        printf("id = %s shm-Set3chlname = %s \n", id, cStrVal);

		//if(strcmp(id,pInfo->ch_id) == 0)
        if(strcmp(id, cStrVal) == 0)
		{
			return index;
		}
		index++;
	}
	return CN_DEFAULT_INDEX;
}


unsigned short getActIndex(char *id)
{
    WORD index = 0;
    while (index < CN_ACT_CHNL_MAX) {
        tdsEvtInfo * pInfo = getActInfo(index);

        if((pInfo == NULL) ||(pInfo->ch_id[0] == '\0'))
            return CN_DEFAULT_INDEX;
        CHAR cStrVal[32] = {0};
        for(int i = 0; i<32;  i++)
        {
            cStrVal[i] = pInfo->ch_id[i];   
        }     
        printf("id = %s shm-Actchlname = %s \n", id, cStrVal);

        //if(strcmp(id,pInfo->ch_id) == 0)
        if(strcmp(id, cStrVal) == 0)
        {
            return index;
        }
        index++;
    }

    return CN_DEFAULT_INDEX;
}

unsigned short getAlmIndex(char *id)
{
    WORD index = 0;
    while (index < CN_ALM_CHNL_MAX) {
        tdsEvtInfo * pInfo = getAlmInfo(index);

        if((pInfo == NULL) ||(pInfo->ch_id[0] == '\0'))
            return CN_DEFAULT_INDEX;
        CHAR cStrVal[32] = {0};
        for(int i = 0; i<32;  i++)
        {
            cStrVal[i] = pInfo->ch_id[i];
        }        
        printf("id = %s shm-Almchlname = %s \n", id, cStrVal);

        //if(strcmp(id, pInfo->ch_id) == 0)
        if(strcmp(id, cStrVal) == 0)
        {
            return index;
        }
        index++;
    }
    return CN_DEFAULT_INDEX;
}

//采样缓存暂时不需要
// tdsSmpADFrame *get_8100_sample_frame()
// {
// 	if(m_pShmFrame == NULL) return NULL;
// 
// 	return &m_pShmFrame->shm_8600_data_frame.shm_sample_ram;
// }


// BOOL get_8100_sample_frame_is_full()
// {
// 	if(m_pShmFrame == NULL) return FALSE;
// 	return m_pShmFrame->shm_8600_data_frame.shm_sample_ram.tCtrl.bFull;
// }

tds8100CalcFrame *get_8100_calc_frame()
{
	if(m_pShmFrame == NULL) return NULL;

	return &m_pShmFrame->shm_8600_data_frame.shm_calc_ram;
}

tds8100Calc *get_8100_last_calc()
{
	tds8100CalcFrame * p8100CalcFrame = get_8100_calc_frame();
	if(p8100CalcFrame == NULL) return NULL;
	WORD wSaveCnt = p8100CalcFrame->tCtrl.wSaveCnt;
	WORD wReadCnt = (wSaveCnt + CN_CALC_SECTION_NUM - 1)%CN_CALC_SECTION_NUM;
	return &p8100CalcFrame->calc[wReadCnt];
}

//========860Mesure================
tds860CalcFrame *get_860_calc_frame()
{
	if(m_pShmFrame == NULL) return NULL;

	return &m_pShmFrame->shm_8600_data_frame.shm_calc_ram860;
}

tds860Calc *get_860_last_calc()
{
	tds860CalcFrame * p860CalcFrame = get_860_calc_frame();
	if(p860CalcFrame == NULL) return NULL;
	WORD wSaveCnt = p860CalcFrame->tCtrl.wSaveCnt;
	WORD wReadCnt = (wSaveCnt + CN_CALC_SECTION_NUM - 1)%CN_CALC_SECTION_NUM;
	return &p860CalcFrame->calc[wReadCnt];
}
//=============================

//==for 维护CK8100索引=====
int updateCurrentReadCnt()
{
    if(m_pShmFrame == NULL) return FALSE;
    current_8100CalcFrame_readCnt = (get_8100_calc_frame()->tCtrl.wSaveCnt + CN_CALC_SECTION_NUM -1)%CN_CALC_SECTION_NUM;
    return TRUE;
}

void updateCurrentWriteCnt()
{
	//step5:维护写指针
	get_8100_calc_frame()->tCtrl.wSaveCnt = (get_8100_calc_frame()->tCtrl.wSaveCnt + 1)%CN_CALC_SECTION_NUM;
	if(get_8100_calc_frame()->tCtrl.wSaveCnt == 0 && get_8100_calc_frame()->tCtrl.bFull == 0)
	{
		get_8100_calc_frame()->tCtrl.bFull = 1;
	}
}
//==for 维护CK860索引=====
int update860CurrentReadCnt()
{
    if(m_pShmFrame == NULL) return FALSE;
    current_860CalcFrame_readCnt = (get_860_calc_frame()->tCtrl.wSaveCnt + CN_CALC_SECTION_NUM -1)%CN_CALC_SECTION_NUM;
    return TRUE;
}

void update860CurrentWriteCnt()
{
	//step5:维护写指针
	get_860_calc_frame()->tCtrl.wSaveCnt = (get_860_calc_frame()->tCtrl.wSaveCnt + 1)%CN_CALC_SECTION_NUM;
	if(get_860_calc_frame()->tCtrl.wSaveCnt == 0 && get_860_calc_frame()->tCtrl.bFull == 0)
	{
		get_860_calc_frame()->tCtrl.bFull = 1;
	}
}
//====================================================

// signed int *getADValue(unsigned short index, unsigned short offset)
// {
//     tdsSmpADFrame * pADFrame = get_8100_sample_frame();
// 
//     if((pADFrame == NULL)
//             || (offset >=  CN_SAM_COUNT)
//             || (index >= CN_ANALOG_CHNL_MAX))
//         return NULL;
// 
//     WORD readCnt = current_sampADFrame_saveCnt + CN_SAM_COUNT - offset;
// 
//     return &pADFrame->adValue[index][readCnt];
// }
// 
// unsigned char *getADStatus(unsigned short offset)
// {
//     tdsSmpADFrame * pADFrame = get_8100_sample_frame();
// 
//     if((pADFrame == NULL)
//             || (offset >=  CN_SAM_COUNT))
//         return NULL;
// 
//     WORD readCnt = current_sampADFrame_saveCnt + CN_SAM_COUNT - offset;
// 
//     return &pADFrame->adStatus[readCnt];
// }




//获取裸核的某项测量值
FLOAT * get8100Measure(unsigned short index)
{
    tds8100CalcFrame * pCalcFrame = get_8100_calc_frame();

    if(pCalcFrame == NULL || index >= CN_8100_VECTOR_CHNL_MAX)
        return NULL;

    return &pCalcFrame->calc[current_8100CalcFrame_readCnt].measure[index];
}

//裸核更新设置测量值
void set8100Measure(unsigned short index, FLOAT * pfVal)
{
	tds8100CalcFrame * pCalcFrame = get_8100_calc_frame();

	if(pCalcFrame == NULL || index >= CN_8100_VECTOR_CHNL_MAX)
		return;

	WORD wSaveCnt = pCalcFrame->tCtrl.wSaveCnt;
	memcpy(&pCalcFrame->calc[wSaveCnt].measure[index], pfVal, sizeof (FLOAT));
}

//-----------------------------------------------
FLOAT * get8100MeasurebyName(char *pName)
{
    unsigned int index  = 0;
    FLOAT * pfVal = NULL;
	if(pName == NULL)
    {
        printf("Empty Name\n");
        return NULL;
    }    
    index = getMeasure8100Index(pName);
    if(index == CN_DEFAULT_INDEX)
    {
        printf("错误的内存索引\n");
        return NULL;
    }    
    pfVal =  get8100Measure(index);
    return pfVal;    
}

void set8100MeasurebyName(char *pName, FLOAT * pfVal)
{
    unsigned int index  = 0;
	if(pName == NULL)
    {
        printf("Empty Name\n");
        return;
    }    
    index = getMeasure8100Index(pName);
    if(index == CN_DEFAULT_INDEX)
    {
        printf("错误的内存索引\n");
        return;
    }
    set8100Measure(index, pfVal);
}



//====860共享内存区值读取和设置============================
FLOAT * get860Measure(unsigned short index, BYTE **pbyQ)
{
    tds860CalcFrame * pCalcFrame = get_860_calc_frame();

    if(pCalcFrame == NULL || index >= CN_8600_VECTOR_CHNL_MAX)
        return NULL;
    current_860CalcFrame_readCnt = 0;//Linux维护共享内存断面目前只使用第1断面
    *pbyQ = &pCalcFrame->calc[current_860CalcFrame_readCnt].quality[index];
    return &pCalcFrame->calc[current_860CalcFrame_readCnt].measure[index];
}

void set860Measure(unsigned short index, FLOAT * pfVal)
{
	tds860CalcFrame * pCalcFrame = get_860_calc_frame();

	if(pCalcFrame == NULL || index >= CN_8600_VECTOR_CHNL_MAX)
    {
        printf("Linux Measure索引越界(%d)\n", CN_8600_VECTOR_CHNL_MAX);
        return;
    }

	WORD wSaveCnt = pCalcFrame->tCtrl.wSaveCnt;
    wSaveCnt = 0;//Linux维护共享内存断面目前只使用第1断面
	memcpy(&pCalcFrame->calc[wSaveCnt].measure[index], pfVal, sizeof (FLOAT));//值修改
    pCalcFrame->calc[wSaveCnt].quality[index] = 1;//品质修改
    //BYTE byQ = 1;
    //memcpy(&pCalcFrame->calc[wSaveCnt].quality[index], &byQ, sizeof(BYTE));
}

void Reset860MeasureVQ(unsigned short index)
{
	tds860CalcFrame * pCalcFrame = get_860_calc_frame();

	if(pCalcFrame == NULL || index >= CN_8600_VECTOR_CHNL_MAX)
    {
        printf("Linux Measure索引越界(%d)\n", CN_8600_VECTOR_CHNL_MAX);
        return;
    }

	WORD wSaveCnt = pCalcFrame->tCtrl.wSaveCnt;
    wSaveCnt = 0;//Linux维护共享内存断面目前只使用第1断面
	pCalcFrame->calc[wSaveCnt].measure[index] = 0;//值修改
    pCalcFrame->calc[wSaveCnt].quality[index] = 0;//品质修改
}
//==============================================================
FLOAT * get860MeasurebyName(char *pName, BYTE **pbyQ)
{
    unsigned int index  = 0;
    FLOAT * pfVal = NULL;
	if(pName == NULL)
    {
        printf("Empty Name\n");
        return NULL;
    }    
    index = getMeasure860Index(pName);
    if(index == CN_DEFAULT_INDEX)
    {
        printf("错误的内存索引\n");
        return NULL;
    }    
    pfVal =  get860Measure(index, pbyQ);
    return pfVal;
}

void set860MeasurebyName(char *pName, FLOAT * pfVal)
{
    unsigned int index  = 0;
	if(pName == NULL)
    {
        printf("Empty Name\n");
        return;
    }    
    index = getMeasure860Index(pName);
    if(index == CN_DEFAULT_INDEX)
    {
        printf("错误的内存索引\n");
        return;
    }
    set860Measure(index, pfVal);
}

void Reset860MeasureVQbyName(char *pName)
{
    unsigned int index  = 0;
	if(pName == NULL)
    {
        printf("Empty Name\n");
        return;
    }    
    index = getMeasure860Index(pName);
    if(index == CN_DEFAULT_INDEX)
    {
        printf("错误的内存索引\n");
        return;
    }
    Reset860MeasureVQ(index);
}


//==============================================================


int getSettingInitFlg()
{
    tds8600DataFrame * pDataFrame = get_8600_data_frame();
    if(pDataFrame == NULL) return 0;
    return pDataFrame->shm_init_set_flg;
}

#if 0 //for 二进制定值文件保存用
//修改定值一的定值
int setting1Modify(tdsSetRamCalc *setRam)
{
    tds8600DataFrame * pDataFrame = get_8600_data_frame();
    if(pDataFrame == NULL || setRam == NULL) return FALSE;

    if(pDataFrame->shm_setsync_8100_flg)
        return FALSE;

    memcpy(pDataFrame->shm_set1_ram, setRam, sizeof (tdsSetRamCalc)*CN_SET_CHNL_MAX);

    pDataFrame->shm_setsync_8100_flg = 1;
    pDataFrame->shm_init_set_flg = 1;
    return TRUE;
}

//修改定值二的定值
int setting2Modify(tdsSetRamCalc *setRam)
{
	tds8600DataFrame * pDataFrame = get_8600_data_frame();
	if(pDataFrame == NULL || setRam == NULL) return FALSE;

	if(pDataFrame->shm_setsync_8100_flg)
		return FALSE;

	memcpy(pDataFrame->shm_set2_ram, setRam, sizeof (tdsSetRamCalc)*CN_SET_CHNL_MAX);

	pDataFrame->shm_setsync_8100_flg = 1;
	pDataFrame->shm_init_set_flg = 1;
	return TRUE;
}

//修改定值三的定值
int setting3Modify(tdsSetRamCalc *setRam)
{
	tds8600DataFrame * pDataFrame = get_8600_data_frame();
	if(pDataFrame == NULL || setRam == NULL) return FALSE;

	if(pDataFrame->shm_setsync_8100_flg)
		return FALSE;

	memcpy(pDataFrame->shm_set3_ram, setRam, sizeof (tdsSetRamCalc)*CN_SET_CHNL_MAX);

	pDataFrame->shm_setsync_8100_flg = 1;
	pDataFrame->shm_init_set_flg = 1;
	return TRUE;
}
#endif


//定值同步到
void settingSync_8100()
{
    tds8600DataFrame * pDataFrame = get_8600_data_frame();
    if(pDataFrame == NULL || (pDataFrame->shm_setsync_8100_flg == 0)) return;

    memcpy(m_set_ram1, pDataFrame->shm_set1_ram, sizeof (tdsSetRamCalc)*CN_SET_CHNL_MAX);
	memcpy(m_set_ram2, pDataFrame->shm_set2_ram, sizeof (tdsSetRamCalc)*CN_SET_CHNL_MAX);
	memcpy(m_set_ram3, pDataFrame->shm_set3_ram, sizeof (tdsSetRamCalc)*CN_SET_CHNL_MAX);
    pDataFrame->shm_setsync_8100_flg = 0;
}



tdsSetRamCalc *getSetRam1(unsigned short index)
{
    if(getSettingInitFlg() == 0 || index >= CN_SET_CHNL_MAX) return NULL;
    return &m_set_ram1[index];
}

BYTE getCtlSet1(WORD index)
{
    if(getSettingInitFlg() == 0 || index >= CN_SET_CHNL_MAX) return 0;
    return m_set_ram1[index].tSetAct.dwVal;
}

tdsSetRamCalc *getSetRam2(unsigned short index)
{
	if(getSettingInitFlg() == 0 || index >= CN_SET_CHNL_MAX) return NULL;
	return &m_set_ram2[index];
}

BYTE getCtlSet2(WORD index)
{
	if(getSettingInitFlg() == 0 || index >= CN_SET_CHNL_MAX) return 0;
	return m_set_ram2[index].tSetAct.dwVal;
}

tdsSetRamCalc *getSetRam3(unsigned short index)
{
	if(getSettingInitFlg() == 0 || index >= CN_SET_CHNL_MAX) return NULL;
	return &m_set_ram3[index];
}

BYTE getCtlSet3(WORD index)
{
	if(getSettingInitFlg() == 0 || index >= CN_SET_CHNL_MAX) return 0;
	return m_set_ram3[index].tSetAct.dwVal;
}



BOOL   opt_energy_calibration(int step)
{
    tds8600DataFrame * pDataFrame = get_8600_data_frame();
    if(pDataFrame == NULL) return FALSE;

    pDataFrame->shm_energy_calibration = step;
    return TRUE;
}

BYTE   get_energy_calibration_step()
{
    tds8600DataFrame * pDataFrame = get_8600_data_frame();
    if(pDataFrame == NULL) return 0;

    return pDataFrame->shm_energy_calibration;
}

BOOL   opt_energy_zero(int bVal)
{
    tds8600DataFrame * pDataFrame = get_8600_data_frame();
    if(pDataFrame == NULL) return FALSE;

    pDataFrame->shm_energy_zero = bVal;
    return TRUE;
}

BYTE   get_energy_zero_flg()
{
    tds8600DataFrame * pDataFrame = get_8600_data_frame();
    if(pDataFrame == NULL) return 0;

    return pDataFrame->shm_energy_zero;
}


//存Act事件
void pushActEvt(tdsActAlmRec *rec)
{
    tdsActAlmFrame * pActFrame = get_8100_act_frame();
    if(pActFrame == NULL || rec == NULL) return;

    WORD wSaveCnt = pActFrame->tCtrl.wSaveCnt;
    memcpy(&pActFrame->tActAlmRec[wSaveCnt],rec,sizeof (tdsActAlmRec));
    //不管存事件时候有更新时间，在共享内存中更新事件时间与同步采样时间保持一致
    pActFrame->tActAlmRec[wSaveCnt].tvActTick = current_timeval;
    pActFrame->tCtrl.wSaveCnt = (pActFrame->tCtrl.wSaveCnt + 1)%CN_REC_NUM;
    if(pActFrame->tCtrl.wSaveCnt == 0 && pActFrame->tCtrl.bFull == 0)
    {
        pActFrame->tCtrl.bFull = 1;
    }
}

//存Alm事件
void pushAlmEvt(tdsActAlmRec *rec)
{
    tdsActAlmFrame * pAlmFrame = get_8100_alm_frame();
    if(pAlmFrame == NULL || rec == NULL) return;

    WORD wSaveCnt = pAlmFrame->tCtrl.wSaveCnt;
    memcpy(&pAlmFrame->tActAlmRec[wSaveCnt],rec,sizeof (tdsActAlmRec));
    //不管存事件时候有更新时间，在共享内存中更新事件时间与同步采样时间保持一致
    pAlmFrame->tActAlmRec[wSaveCnt].tvActTick = current_timeval;
    pAlmFrame->tCtrl.wSaveCnt = (pAlmFrame->tCtrl.wSaveCnt + 1)%CN_REC_NUM;
    if(pAlmFrame->tCtrl.wSaveCnt == 0 && pAlmFrame->tCtrl.bFull == 0)
    {
        pAlmFrame->tCtrl.bFull = 1;
    }
}
