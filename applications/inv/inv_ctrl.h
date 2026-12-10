#ifndef __INV_CTRL_H__
#define __INV_CTRL_H__

#include <stdint.h>

void write_inv_ctrl(float u, float i, uint32_t idx, uint32_t phase);
float get_inv_ctrl(uint32_t idx, uint32_t phase);

#endif
