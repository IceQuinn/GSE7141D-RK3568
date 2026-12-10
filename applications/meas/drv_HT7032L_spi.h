#ifndef DRIVERS_USER_DRV_HT7032L_DRV_HT7032L_SPI_H_
#define DRIVERS_USER_DRV_HT7032L_DRV_HT7032L_SPI_H_

#include <stdint.h>

void User_Spi_Init(void);
int32_t HT7032L_Spi_Read(uint8_t *Tx_Buf, uint32_t Tx_len, uint8_t *Rx_Buf, uint32_t Rx_Len);
int32_t HT7032L_Spi_Write(uint8_t *Tx_Buf, uint32_t Tx_len);

#endif /* __HT7032L_DRV_H__ */