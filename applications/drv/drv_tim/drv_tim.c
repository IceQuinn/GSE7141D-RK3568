#include "drv_tim.h"


#include "hal_base.h"

// rt_hw_interrupt_install相关函数头文件
#include <rthw.h>


void (*g_tim_irq_cb)(void) = NULL;;
void HAL_TIM4_Handler(int vector, void *param)
{
    // rt_kprintf("TIM4 IRQ\n");
    if(g_tim_irq_cb)
    {
        g_tim_irq_cb();
    }
    HAL_TIMER_ClrInt(TIMER4);
    // HAL_GIC_EndOfInterrupt(TIMER2_IRQn);
}

void TIM0_Init(uint32_t ms)
{
    rt_hw_interrupt_install(TIMER4_IRQn, HAL_TIM4_Handler, NULL, "tick");
    rt_hw_interrupt_umask(TIMER4_IRQn);
    // HAL_IRQ_HANDLER_SetIRQHandler(TIMER2_IRQn, HAL_TIM0_Handler, NULL);
    HAL_GIC_Enable(TIMER4_IRQn);

    HAL_TIMER_Init(TIMER4, TIMER_FREE_RUNNING);
    HAL_TIMER_SetCount(TIMER4, (PLL_INPUT_OSC_RATE / 1000)); /* Ms count */
}

void TIM0_Restart(void (*tim_irq_cb)(void))
{
    g_tim_irq_cb = tim_irq_cb;
    HAL_TIMER_Start_IT(TIMER4);
}