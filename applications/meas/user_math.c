/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-10-28     mutou       the first version
 */
#include "user_math.h"
#include <math.h>





void createVector(vector * vec, uint32_t amp, int16_t ang)
{
    vec->Amp = amp;
    vec->Re = 1.414*amp*cos((float)ang*PI/1800);
    vec->Im = 1.414*amp*sin((float)ang*PI/1800);
}

/**
   @brief   计算正序幅值和向量
   @param   *ptAmpVec   输出的向量
   @param   *ptVecSrcA  A相向量
   @param   *ptVecSrcB  B相向量
   @param   *ptVecSrcC  C相向量
   @return  无
 */
void Alg_PositiveAmpVec(vector *ptAmpVec,  vector *ptVecSrcA,  vector *ptVecSrcB, vector *ptVecSrcC)
{
    float      fRe;
    float      fIm;
   // (SrcA+aSrcB+a2SrcC)/3
   fRe = ((ptVecSrcA->Re)*0.3333333-(ptVecSrcC->Re)*0.1666667+(ptVecSrcC->Im)*0.2886667-(ptVecSrcB->Re)*0.1666667-(ptVecSrcB->Im)*0.2886667);
   fIm = ((ptVecSrcA->Im)*0.3333333-(ptVecSrcC->Im)*0.1666667-(ptVecSrcC->Re)*0.2886667-(ptVecSrcB->Im)*0.1666667+(ptVecSrcB->Re)*0.2886667);
   ptAmpVec->Re = fRe;                            // 实部
   ptAmpVec->Im = fIm;                            // 虚部
   ptAmpVec->Amp = fRe*fRe + fIm*fIm;
   ptAmpVec->Amp /= 2;
   //ptAmpVec->Amp = SquareRootFloat(ptAmpVec->Amp);
}

float Alg_PositiveCalc(vector *ptVecSrcA,  vector *ptVecSrcB, vector *ptVecSrcC)
{
    float      fRe;
    float      fIm;
   // (SrcA+aSrcB+a2SrcC)/3
   fRe = ((ptVecSrcA->Re)*0.3333333-(ptVecSrcC->Re)*0.1666667+(ptVecSrcC->Im)*0.2886667-(ptVecSrcB->Re)*0.1666667-(ptVecSrcB->Im)*0.2886667);
   fIm = ((ptVecSrcA->Im)*0.3333333-(ptVecSrcC->Im)*0.1666667-(ptVecSrcC->Re)*0.2886667-(ptVecSrcB->Im)*0.1666667+(ptVecSrcB->Re)*0.2886667);
   float      fAmp = sqrtf((fRe*fRe + fIm*fIm)/2);
   return fAmp;
}

float Alg_NegativeCalc(vector *ptVecSrcA,  vector *ptVecSrcB, vector *ptVecSrcC)
{
    float      fRe;
    float      fIm;

    // (SrcA+aSrcB+a2SrcC)/3
    fRe = ((ptVecSrcA->Re)*0.3333333-(ptVecSrcB->Re)*0.1666667+(ptVecSrcB->Im)*0.2886667-(ptVecSrcC->Re)*0.1666667-(ptVecSrcC->Im)*0.2886667);
    fIm = ((ptVecSrcA->Im)*0.3333333-(ptVecSrcB->Im)*0.1666667-(ptVecSrcB->Re)*0.2886667-(ptVecSrcC->Im)*0.1666667+(ptVecSrcC->Re)*0.2886667);

    float      fAmp = sqrtf((fRe*fRe + fIm*fIm)/2);
    return fAmp;
}
