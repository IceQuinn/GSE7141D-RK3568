/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-10-13     mutou       the first version
 */
#ifndef APPLICATIONS_RELAY_LOGIC_FUNC_H_
#define APPLICATIONS_RELAY_LOGIC_FUNC_H_

// #include <drv_common.h>
#include <rtdevice.h>
#include <math.h>
#include <stdint.h>
#include <user_math.h>
// #include "types.h"

// #include "bufferfly_algorithm.h"

// #include "dsp_fft.h"

int32_t resample_points_org(int32_t y1, int32_t y2, int32_t y3, float deltT);
float spec_sqrt(float x);
void add(vector * z, vector * z1, vector * z2);
void sub(vector * z, vector * z1, vector * z2);
void sub_f32(vector_f32 * z, vector_f32 * z1, vector_f32 * z2);

float fast_actan2f(float y, float x, int rate, int angle);
//计算结果为vec2.ang - vec1.ang
int calc_delt_ang(vector * vec1, vector * vec2, int rate, int angle);
int calc_delt_ang_f32(vector_f32 * vec1, vector_f32 * vec2, int rate, int angle);
void Alg_ThreeZeroAmpVec_f32(vector_f32 *ptAmpVec, vector_f32 *ptVecSrcA, vector_f32 *ptVecSrcB, vector_f32 *ptVecSrcC);
int32_t calc_Fr_f32(vector_f32 vec1, vector_f32 vec2, uint32_t * relay_fr);

// 交流量的傅氏算法,计算基波幅值和向量(简易，加速) 40点
void Alg_FourierAmpVecS1P40(vector *ptAmpVec, int32_t *piSamData, float fChannelCoe, float fBalanceCoe);
void Alg_ThreeZeroAmpVec(vector *ptAmpVec, vector *ptVecSrcA, vector *ptVecSrcB, vector *ptVecSrcC);

//每隔10ms计算出的向量，根据相角差修正频率
int32_t calc_Fr(vector vec1, vector vec2, uint32_t * relay_fr);

int Inst_DeferredAction(uint8_t act_in, uint8_t* act_out, uint32_t* tick, uint32_t deferredtime);
//或非门
int NotOrLogic( uint8_t* o_pbyV, uint8_t* i_pbyV1, uint8_t* i_pbyV2 );
int SRlatchLogic( uint8_t* o_pbySet, uint8_t* i_pbySet, uint8_t* i_pbyReset );

#endif /* APPLICATIONS_RELAY_LOGIC_FUNC_H_ */
