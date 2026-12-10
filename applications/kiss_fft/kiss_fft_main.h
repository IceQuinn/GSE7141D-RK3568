#ifndef __KISS_FFT_MAIN_H__
#define __KISS_FFT_MAIN_H__

#include "user_math.h"



void DSP_Init(void);

void dsp_fft(int32_t *p_sample, vector_f32 *p_vector_f32, float relay_cali_coe, const double *Harm_TableGain);

#endif  /* __KISS_FFT_MAIN_H__ */
