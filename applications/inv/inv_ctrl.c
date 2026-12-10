#include "inv_ctrl.h"




float ux[4] = {0};
float ixx[4] = {0};
float p[4][3] = {0};


void write_inv_ctrl(float u, float i, uint32_t idx, uint32_t phase)
{
    if(idx < 4 && phase < 3) {
        ux[idx] = u;
        ixx[idx] = i;
        p[idx][phase] = ux[idx] * ixx[idx];
    }
}

float get_inv_ctrl(uint32_t idx, uint32_t phase)
{    
    char buf[100];
    
    float val = 0;
    if(idx < 4 && phase < 3) {
        sprintf(buf, "get_inv_ctrl: %f\n", p[idx][phase]);
        rt_kprintf("%s\n", buf);
        val = p[idx][phase];
        return val;
    }
    return 0;
}