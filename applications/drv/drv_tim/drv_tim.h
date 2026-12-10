#ifndef DRIVERS_USER_DRV_DRV_TIM_H_
#define DRIVERS_USER_DRV_DRV_TIM_H_

#include <stdint.h>

void TIM0_Init(uint32_t ms);
void TIM0_Restart(void (*tim_irq_cb)(void));

#endif /* DRIVERS_USER_DRV_DRV_TIM_H_ */
