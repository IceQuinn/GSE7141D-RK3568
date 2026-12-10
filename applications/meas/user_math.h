/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-10-28     mutou       the first version
 */
#ifndef APPLICATIONS_MEAS_USER_MATH_H_
#define APPLICATIONS_MEAS_USER_MATH_H_

#include <stdint.h>

#define PI         3.1415926

typedef struct _vector
{
    int32_t Re; // 实部
    int32_t Im; // 虚部
    uint64_t Amp;   // 幅值
}vector;

typedef struct _vector_f32
{
    float Re_f;   // 实部
    float Im_f;   // 虚部
    float Amp_f;   // 幅值
}vector_f32;

void createVector(vector * vec, uint32_t amp, int16_t ang);

void Alg_PositiveAmpVec(vector *ptAmpVec,  vector *ptVecSrcA,  vector *ptVecSrcB, vector *ptVecSrcC);
float Alg_PositiveCalc(vector *ptVecSrcA,  vector *ptVecSrcB, vector *ptVecSrcC);
float Alg_NegativeCalc(vector *ptVecSrcA,  vector *ptVecSrcB, vector *ptVecSrcC);

#endif /* APPLICATIONS_MEAS_USER_MATH_H_ */
