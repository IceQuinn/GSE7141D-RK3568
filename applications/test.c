#include "test.h"
#include <rtthread.h>


void test_thread_entry(void *parameter)
{
    while (1)
    {
        // rt_kprintf("test Thread\n");

        rt_thread_mdelay(1000);
    }
}