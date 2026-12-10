#include "user_led.h"
#include <rtthread.h>
#include "hal_base.h"
#include "user_iwdg.h"

#define LED_GPIO_BANK       GPIO_BANK1
#define LED_GPIO_PORT       GPIO1
#define LED_GPIO_PIN        GPIO_PIN_B2

#define LED_HIGH()          HAL_GPIO_SetPinLevel(LED_GPIO_PORT, LED_GPIO_PIN, GPIO_HIGH)
#define LED_LOW()           HAL_GPIO_SetPinLevel(LED_GPIO_PORT, LED_GPIO_PIN, GPIO_LOW)

void LED_Init(void)
{
    HAL_PINCTRL_SetIOMUX(LED_GPIO_BANK, LED_GPIO_PIN, PIN_CONFIG_MUX_FUNC0);
}


void User_Led_Thread_Entry(void *parameter)
{
    LED_Init();

    rt_kprintf("led thread running...\n");
    while(1)
    {
        iwdg_entry();  /*Î¹¹·*/
        LED_HIGH();
        rt_thread_mdelay(500);
        LED_LOW();
        rt_thread_mdelay(500);
    }
}