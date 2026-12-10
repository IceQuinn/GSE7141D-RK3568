#include "drv_HT7032L_spi.h"
#include "hal_bsp.h"
// #include "hal_spi.h"
#include "hal_base.h"
#include <rtdevice.h>


#define SPI_MAX_SCLK_RATE (198000000)

struct SPI_HANDLE instance = {0};


void SPI0_Init(void)
{
    HAL_SPI_Init(&instance, g_spi0Dev.base, g_spi0Dev.isSlave);

    instance.config.opMode = CR0_OPM_MASTER;
    // instance.config.xfmMode = ;      // 在 HAL_SPI_Configure 中已配置
    instance.config.nBytes = CR0_DATA_FRAME_SIZE_8BIT;
    instance.config.clkPolarity = CR0_POLARITY_LOW;
    instance.config.clkPhase = CR0_PHASE_2EDGE;
    instance.config.firstBit = CR0_FIRSTBIT_MSB;
    // instance.config.endianMode = ;   // 在 HAL_SPI_Init 中已配置
    // instance.config.apbTransform = ; // 在 HAL_SPI_Init 中已配置
    // instance.config.ssd = ;          // 在 HAL_SPI_Init 中已配置
    // instance.config.ssiType = ;
    // instance.config.csm = ;          // 在 HAL_SPI_Init 中已配置
    instance.config.speed = 8000000;

    /* CSM cycles */
    instance.config.csm = CR0_CSM(0);

    HAL_CRU_ClkSetFreq(g_spi0Dev.clkId, SPI_MAX_SCLK_RATE);

    instance.maxFreq = HAL_CRU_ClkGetFreq(g_spi0Dev.clkId);

    rt_kprintf("SPI0 SCLK freq: %ldHz\n", instance.maxFreq);
}


static void HAL_IOMUX_Spi0m0Config(void)
{
    /* Spi0m0_pins spi0m0_cs0 */
    HAL_PINCTRL_SetIOMUX(GPIO_BANK0,
                         GPIO_PIN_B5 |
                         GPIO_PIN_C5 |
                         GPIO_PIN_B6 |
                         GPIO_PIN_C6,
                         PIN_CONFIG_MUX_FUNC2);
    HAL_PINCTRL_IOFuncSelForSPI0(IOFUNC_SEL_M0);
}


// 8MHz情况下，发2字节，读5字节需要15us
int32_t HT7032L_Spi_Read(uint8_t *Tx_Buf, uint32_t Tx_len, uint8_t *Rx_Buf, uint32_t Rx_Len)
{
    struct SPI_HANDLE *pSPI = &instance;

    HAL_SPI_Configure(pSPI, Tx_Buf, NULL, Tx_len);
    HAL_SPI_SetCS(pSPI, 0, true);
    HAL_SPI_PioTransfer(pSPI);
    while(HAL_OK != HAL_SPI_QueryBusState(pSPI));
    HAL_SPI_Stop(pSPI);

    HAL_SPI_Configure(pSPI, NULL, Rx_Buf, Rx_Len);
    HAL_SPI_PioTransfer(pSPI);
    while(HAL_OK != HAL_SPI_QueryBusState(pSPI));
    HAL_SPI_Stop(pSPI);

    HAL_SPI_SetCS(pSPI, 0, false);
    return RT_EOK;
}

// 写数据
int32_t HT7032L_Spi_Write(uint8_t *Tx_Buf, uint32_t Tx_len)
{
    struct SPI_HANDLE *pSPI = &instance;

    HAL_SPI_Configure(pSPI, Tx_Buf, NULL, Tx_len);

    HAL_SPI_SetCS(pSPI, 0, true);
    
    HAL_SPI_PioTransfer(pSPI);
    while(HAL_OK != HAL_SPI_QueryBusState(pSPI));
    HAL_SPI_Stop(pSPI);

    HAL_SPI_SetCS(pSPI, 0, false);

    return RT_EOK;
}

void User_Spi_Init(void)
{
    HAL_IOMUX_Spi0m0Config();

    SPI0_Init();

    HAL_SPI_SetCS(&instance, 0, false);

    rt_thread_mdelay(1000);
}





                    
