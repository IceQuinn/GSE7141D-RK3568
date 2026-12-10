#include "eep_mgmt.h"
/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2022-10-17     IP155       the first version
 */
#include <rtdevice.h>
// #include "drv_common.h"

// #include "user_iic.h"


// 调整为从共享内存读取
#define FLASH_DATA_SHARE_MEM      1
#if FLASH_DATA_SHARE_MEM
#include "share_memory.h"
#endif

struct rt_mutex eep_handle;     //操作EEPROM互斥量，同时只能有一个位置调用

int16_t eeprom_init(void)
{
    // i2c1_init();
    rt_err_t result = RT_EOK;
    result = rt_mutex_init(&eep_handle, "eep_handle", RT_NULL);
    if (result != RT_EOK)
    {
        rt_kprintf("eeprom mutex init failed.\n");
        return -1;
    }
    return 0;
}

int32_t read_eeprom(uint32_t eep_addr, void* data, uint32_t data_len)
{
    rt_err_t result;
    result = rt_mutex_take(&eep_handle, RT_WAITING_FOREVER);
    if (result != RT_EOK)
    {
        rt_kprintf("write_eeprom take a mutex, failed.\n");
    }
    int16_t nLen = 0;
#if FLASH_DATA_SHARE_MEM
    // Share_Mem_Read(eep_addr, data, data_len);
#endif
    // nLen = AT24CXX_Page_Read(eep_addr, (uint8_t*)data, (uint16_t)data_len);//I2C_24CXX_Read(eep_addr, (uint8_t*)data, (uint16_t)data_len);

    rt_mutex_release(&eep_handle);
    return nLen;
}

int32_t write_eeprom(uint32_t eep_addr, void* data, uint32_t data_len)
{
    rt_err_t result;
    result = rt_mutex_take(&eep_handle, RT_WAITING_FOREVER);
    if (result != RT_EOK)
    {
        rt_kprintf("write_eeprom take a mutex, failed.\n");
    }
    
#if FLASH_DATA_SHARE_MEM
    // Share_Mem_Write(eep_addr, data, data_len);
#endif
    // AT24CXX_Page_write(eep_addr, (uint8_t*)data, data_len);
    //I2C_24CXX_Write(eep_addr, (uint8_t*)data, data_len);
    // TODO::: 回读校验

    rt_mutex_release(&eep_handle);
    return 1;
}

void erase_eeprom(void)
{
    uint16_t erase_buf[16] = {0};

    rt_memset(erase_buf, 1, sizeof(erase_buf));

    for (int i = 0; i < 2048/16; ++i)
    {
        write_eeprom(i*16, erase_buf, sizeof(erase_buf));
    }
    rt_kprintf("Erase EEPROM Succes\n");
}
MSH_CMD_EXPORT(erase_eeprom, erase_eeprom);
