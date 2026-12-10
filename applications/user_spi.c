// #include "user_spi.h"
// #include "hal_bsp.h"
// // #include "hal_spi.h"
// #include "hal_base.h"
// #include <rtdevice.h>


// #define SPI_MAX_SCLK_RATE (198000000)



// struct SPI_HANDLE instance = {0};



// void SPI0_Init(void)
// {
    
//     HAL_SPI_Init(&instance, g_spi0Dev.base, g_spi0Dev.isSlave);

//     instance.config.opMode = CR0_OPM_MASTER;
//     // instance.config.xfmMode = ;      // 在 HAL_SPI_Configure 中已配置
//     instance.config.nBytes = CR0_DATA_FRAME_SIZE_8BIT;
//     instance.config.clkPolarity = CR0_POLARITY_LOW;
//     instance.config.clkPhase = CR0_PHASE_2EDGE;
//     instance.config.firstBit = CR0_FIRSTBIT_MSB;
//     // instance.config.endianMode = ;   // 在 HAL_SPI_Init 中已配置
//     // instance.config.apbTransform = ; // 在 HAL_SPI_Init 中已配置
//     // instance.config.ssd = ;          // 在 HAL_SPI_Init 中已配置
//     // instance.config.ssiType = ;
//     // instance.config.csm = ;          // 在 HAL_SPI_Init 中已配置
//     instance.config.speed = 8000000;

//     /* CSM cycles */
//     instance.config.csm = CR0_CSM(0);


//     HAL_CRU_ClkSetFreq(g_spi0Dev.clkId, SPI_MAX_SCLK_RATE);

//     instance.maxFreq = HAL_CRU_ClkGetFreq(g_spi0Dev.clkId);

//     rt_kprintf("SPI0 SCLK freq: %ldHz\n", instance.maxFreq);
// }


// static void HAL_IOMUX_Spi0m0Config(void)
// {
//     /* Spi0m0_pins spi0m0_cs0 */
//     HAL_PINCTRL_SetIOMUX(GPIO_BANK0,
//                          GPIO_PIN_B5 |
//                          GPIO_PIN_C5 |
//                          GPIO_PIN_B6 |
//                          GPIO_PIN_C6,
//                          PIN_CONFIG_MUX_FUNC2);
//     HAL_PINCTRL_IOFuncSelForSPI0(IOFUNC_SEL_M0);
// }


// // 8MHz情况下，发2字节，读5字节需要15us
// int32_t HT7032L_Spi_Read(uint8_t *Tx_Buf, uint32_t Tx_len, uint8_t *Rx_Buf, uint32_t Rx_Len)
// {
//     struct SPI_HANDLE *pSPI = &instance;
//     HAL_SPI_SetCS(pSPI, 0, true);

//     pSPI->pTxBuffer = Tx_Buf;
//     pSPI->pTxBufferEnd = Tx_Buf + Tx_len;
//     pSPI->pRxBuffer = Rx_Buf;
//     pSPI->pRxBufferEnd = Rx_Buf + Tx_len;
//     pSPI->len = Tx_len;
//     HAL_SPI_PioTransfer(pSPI);

//     pSPI->pTxBuffer = &Tx_Buf[Tx_len];
//     pSPI->pTxBufferEnd = &Tx_Buf[Tx_len] + Rx_Len;
//     pSPI->pRxBuffer = &Rx_Buf[Tx_len];
//     pSPI->pRxBufferEnd = &Rx_Buf[Tx_len] + Rx_Len;
//     pSPI->len = Rx_Len;    
//     HAL_SPI_PioTransfer(pSPI);

//     HAL_SPI_SetCS(pSPI, 0, false);
// }





// #define READ_24BIT_CMD      0x04
// #define READ_32BIT_CMD      0x06

// #define READ_EX_32BIT_CMD      0x01
// #define READ_EX_24BIT_CMD      0x00


// #define WRITE_32BIT_CMD      0x08

// void User_Spi_Init(void)
// {
//     HAL_IOMUX_Spi0m0Config();

//     SPI0_Init();

//     HAL_SPI_SetCS(&instance, 0, false);

//     rt_thread_mdelay(1000);

//     uint8_t tx_buf[7] = {(READ_32BIT_CMD << 4) |(0 >> 8), 0 & 0xFF};

//     uint8_t rx_buf[7]  = {0};

//     HAL_SPI_Configure(&instance, tx_buf, rx_buf, 7);

//     HT7032L_Spi_Read(tx_buf, 2, rx_buf, 5);

//     rt_kprintf("\ntx_buf:0x");
//     for(int i = 0; i < 7; i++)
//     {
//         rt_kprintf("0x%02X ", tx_buf[i]);
//     }
//     rt_kprintf("\nrx_buf:0x");
//     for(int i = 0; i < 7; i++)
//     {
//         rt_kprintf("0x%02X ", rx_buf[i]);
//     }
// }



// void HT7032L_Cmd_Test(int argc, void** argv)
// {
//     if(argc >= 4)
//     {
//         if(0 == rt_memcmp("T", argv[1], 1))
//         {
//             uint16_t addr = strtol(argv[2], RT_NULL, 16);
//             uint32_t data = strtol(argv[3], RT_NULL, 16);
//             rt_kprintf("HT7032L_32Bit_Write(%04x, %04x)\n", addr, data);
//             // HT7032L_32Bit_Write(addr, data);
//             return ;
//         }
//     }
//     if(argc >= 3)
//     {
//         if(0 == rt_memcmp("R32_EX", argv[1], 5)) {
//             // uint16_t addr = strtol(argv[2], RT_NULL, 16);
//             // uint32_t Rx_Buf[4] = {0};
//             // HT7032L_32Bit_Read_EX(addr, Rx_Buf, 4);

//             // rt_kprintf("HT7032L_32Bit_Read_Once(%04x) = ", addr);
//             // for(uint16_t i = 0; i < 4; i++) {
//             //     rt_kprintf("[%08x]", Rx_Buf[i]);
//             // }
//             // rt_kprintf("\n");
//             // return ;
//         }
//         else if(0 == rt_memcmp("R32", argv[1], 2)) {
//             uint16_t addr = strtol(argv[2], RT_NULL, 16);
//             // uint32_t data = HT7032L_32Bit_Read_Once(addr);

//             // rt_kprintf("HT7032L_32Bit_Read_Once(%04x) = %08x\n", addr, data);

//             uint8_t tx_buf[7] = {(READ_32BIT_CMD << 4) |(0 >> 8), 0 & 0xFF};

//             uint8_t rx_buf[7]  = {0};

//             HT7032L_Spi_Read(tx_buf, 2, rx_buf, 5);

//             rt_kprintf("\ntx_buf:0x");
//             for(int i = 0; i < 7; i++)
//             {
//                 rt_kprintf("0x%02X ", tx_buf[i]);
//             }
//             rt_kprintf("\nrx_buf:0x");
//             for(int i = 0; i < 7; i++)
//             {
//                 rt_kprintf("0x%02X ", rx_buf[i]);
//             } 
//             return ;
//         }
//         // else if (0 == rt_memcmp("R24", argv[1], 2)) {
//         //     uint16_t addr = strtol(argv[2], RT_NULL, 16);
//         //     uint32_t data = HT7032L_24Bit_Read_Once(addr);

//         //     rt_kprintf("HT7032L_24Bit_Read_Once(%04x) = %08x\n", addr, data);
//         //     return ;
//         // }
//         // else if(0 == rt_memcmp("Cal", argv[1], 1)) {
//         //     uint32_t step = atoi(argv[2]);
//         //     HT7032L_Cali_Set(step);
//         // }
//     }
// }
// MSH_CMD_EXPORT(HT7032L_Cmd_Test, HT7032L_Cmd_Test);

                    
