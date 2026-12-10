/*
 * Copyright (c) 2006-2021, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 *
 * Change Logs:
 * Date           Author       Notes
 * 2025-10-13     mutou       the first version
 */
#include "logic_func.h"
#include "user_math.h"

// #include <arm_math.h>
#include <stdlib.h>




/***
 *二阶插值
 *假设y=a*x*x + b*x + c
 *已知（0，y1),(1,y2),(2,y3)
 *求解x=deltT时，y的解
 *
 * 由已知条件可得
 * y1 = c
 * y2 = a+b+c
 * y3 = 4a+2b+c
 * 解得：
 * a = (y1+y3)/2  - y2
 * b = 2*y2 - (3y1+y3)/2
 * c = y1
 * 故x=deltT时，
 * y = a*deltT*deltT+b*deltT+c
 * y = ((y1+y3)/2 -y2)*deltT*deltT+(2*y2 - (3y1+y3)/2)*deltT+y1
 * */
int32_t resample_points_org(int32_t y1, int32_t y2, int32_t y3, float deltT){
    float a = (y1+y3)/2 - y2;
    float b = 2*y2 - (3*y1+y3)/2;
    float c = y1;
    float y = a*deltT*deltT+b*deltT+c;
    return y;
}

float spec_sqrt(float x) {
    float xhalf = 0.5f * x;
    union {
        float f;
        int   i;
    } u;
    u.f = x;                              // float → bits
    u.i = 0x5f3759df - (u.i >> 1);        // 魔法数
    x = u.f;                              // bits → float
    x = x * (1.5f - xhalf * x * x);       // 牛顿迭代一次
    return 1.0f / x;                      // 你原本就要 sqrt(x)
}

//-------------------------复数运算相关-----------------------------
void add(vector * z, vector * z1, vector * z2) {  //复数加法
    z->Re = z1->Re + z2->Re;
    z->Im = z1->Im + z2->Im;
    z->Amp = (int64_t)z->Re*z->Re + z->Im*z->Im;
    z->Amp /= 2;
    //z->Amp = SquareRootFloat(z->Amp);
}


void sub(vector * z, vector * z1, vector * z2) {  //复数减法
    z->Re = z1->Re - z2->Re;
    z->Im = z1->Im - z2->Im;
    z->Amp = (int64_t)z->Re*z->Re + z->Im*z->Im;
    z->Amp /= 2;
    //z->Amp = SquareRootFloat(z->Amp);
}

void sub_f32(vector_f32 * z, vector_f32 * z1, vector_f32 * z2) {  //浮点型复数减法
    z->Re_f = z1->Re_f - z2->Re_f;
    z->Im_f = z1->Im_f - z2->Im_f;
    z->Amp_f = sqrtf(z->Re_f*z->Re_f + z->Im_f*z->Im_f);
}

#define     EPSILON                 0.001

static const float atan2_p1 = 0.9997878412794807*(float)(180/PI);
static const float atan2_p3 = -0.3258083974640975*(float)(180/PI);
static const float atan2_p5 = 0.1555786518463281*(float)(180/PI);
static const float atan2_p7 = -0.04432655554792128*(float)(180/PI);

float fast_actan2f(float y, float x, int rate, int angle) //rate表示倍率，例如10表示计算结果为0.1°
{
    float abs_x = abs(x);
    float abs_y = abs(y);
    float a, c, c2;
    if( abs_x >= abs_y )
    {
        c = abs_y/(abs_x + EPSILON);
        c2 = c*c;
        a = (((atan2_p7*c2 + atan2_p5)*c2 + atan2_p3)*c2 + atan2_p1)*c;
    }
    else
    {
        c = abs_x/(abs_y + EPSILON);
        c2 = c*c;
        a = 90 - (((atan2_p7*c2 + atan2_p5)*c2 + atan2_p3)*c2 + atan2_p1)*c;
    }
    float ir = a * rate;
    if(x < 0) ir = 180*rate - ir;
    if(angle == 180)
        if(y < 0) ir = /*360*rate*/ - ir;
    if(angle == 360)
        if(y < 0) ir = 360*rate - ir; //若希望范围为0~360则用360来修正
    return ir;
}

//计算结果为vec2.ang - vec1.ang
int calc_delt_ang(vector * vec1, vector * vec2, int rate, int angle)
{
    if(vec1->Amp < 100 || vec2->Amp < 100) return 0;
    float fsin = vec1->Re * vec2->Im - vec2->Re * vec1->Im;
    float fcos = vec1->Re * vec2->Re + vec1->Im * vec2->Im;

    int deltAng = fast_actan2f(fsin, fcos, rate, angle);
    return deltAng;
}

//计算结果为vec2.ang - vec1.ang
int calc_delt_ang_f32(vector_f32 * vec1, vector_f32 * vec2, int rate, int angle)
{
    if(vec1->Amp_f < 100 || vec2->Amp_f < 100) return 0;
    float fsin = vec1->Re_f * vec2->Im_f - vec2->Re_f * vec1->Im_f;
    float fcos = vec1->Re_f * vec2->Re_f + vec1->Im_f * vec2->Im_f;

    int deltAng = fast_actan2f(fsin, fcos, rate, angle);
    return deltAng;
}





// 全周付氏算法常量表-基波虚部
// 40点采样,N=40时,为cos(1*cnt*9),
const float  S1ImTab[]=
{
    1.000000,   0.987688,   0.951057,     0.891007,    0.809107,
    0.707107,   0.587785,   0.453990,     0.309017,    0.156434,
    0.000000,   -0.156434,  -0.309017,    -0.453990,   -0.587785,
    -0.707107,  -0.809107,  -0.891007,    -0.951057,   -0.987688,
    -1.000000 , -0.987688,  -0.951057,    -0.891007,   -0.809107,
    -0.707107,  -0.587785,  -0.453990,    -0.309017,   -0.156434,
    0.000000 ,  0.156434,   0.309017,     0.453990,    0.587785,
    0.707107,   0.809107,   0.891007,     0.951057,    0.987688
};

// 全周付氏算法常量表-基波实部
// 40点采样,N=40时,为sin(1*cnt*9),
const float  S1ReTab[]=
{
    0.000000,   0.156434,   0.309017,   0.453990,   0.587785,
    0.707107,   0.809107,   0.891007,   0.951057,   0.987688,
    1.000000,   0.987688,   0.951057,   0.891007,   0.809107,
    0.707107,   0.587785,   0.453990,   0.309017,   0.156434,
    0.000000,   -0.156434,  -0.309017,  -0.453990,  -0.587785,
    -0.707107,  -0.809107,  -0.891007,  -0.951057,  -0.987688,
    -1.000000 , -0.987688,  -0.951057,  -0.891007,  -0.809107,
    -0.707107,  -0.587785,  -0.453990,  -0.309017,  -0.156434
};

#define CN_SAM_RATE_DER (0.025) //1/N = 1/40
/**
   @brief   交流量的傅氏算法,计算基波幅值和向量(简易，加速) 40点
   @param   *ptAmpVec   输出的向量
   @param   *piSamData  一个周波的采样值
   @param   通道系数
   @param   平衡系数
   @return  无
 */
void Alg_FourierAmpVecS1P40(vector *ptAmpVec, int32_t *piSamData, float fChannelCoe, float fBalanceCoe)
{
    float    fRe=0.0;
    float    fIm=0.0;

    fRe += (piSamData[10] - piSamData[30]) * S1ReTab[10];//加快计算速度
    fIm += (piSamData[0] - piSamData[20]) * S1ImTab[0];
    fRe += ((piSamData[1] - piSamData[21]) + (piSamData[19] - piSamData[39])) * S1ReTab[1];
    fIm += ((piSamData[1] - piSamData[21]) - (piSamData[19] - piSamData[39])) * S1ImTab[1];
    fRe += ((piSamData[2] - piSamData[22]) + (piSamData[18] - piSamData[38])) * S1ReTab[2];
    fIm += ((piSamData[2] - piSamData[22]) - (piSamData[18] - piSamData[38])) * S1ImTab[2];
    fRe += ((piSamData[3] - piSamData[23]) + (piSamData[17] - piSamData[37])) * S1ReTab[3];
    fIm += ((piSamData[3] - piSamData[23]) - (piSamData[17] - piSamData[37])) * S1ImTab[3];
    fRe += ((piSamData[4] - piSamData[24]) + (piSamData[16] - piSamData[36])) * S1ReTab[4];
    fIm += ((piSamData[4] - piSamData[24]) - (piSamData[16] - piSamData[36])) * S1ImTab[4];
    fRe += ((piSamData[5] - piSamData[25]) + (piSamData[15] - piSamData[35])) * S1ReTab[5];
    fIm += ((piSamData[5] - piSamData[25]) - (piSamData[15] - piSamData[35])) * S1ImTab[5];
    fRe += ((piSamData[6] - piSamData[26]) + (piSamData[14] - piSamData[34])) * S1ReTab[6];
    fIm += ((piSamData[6] - piSamData[26]) - (piSamData[14] - piSamData[34])) * S1ImTab[6];
    fRe += ((piSamData[7] - piSamData[27]) + (piSamData[13] - piSamData[33])) * S1ReTab[7];
    fIm += ((piSamData[7] - piSamData[27]) - (piSamData[13] - piSamData[33])) * S1ImTab[7];
    fRe += ((piSamData[8] - piSamData[28]) + (piSamData[12] - piSamData[32])) * S1ReTab[8];
    fIm += ((piSamData[8] - piSamData[28]) - (piSamData[12] - piSamData[32])) * S1ImTab[8];
    fRe += ((piSamData[9] - piSamData[29]) + (piSamData[11] - piSamData[31])) * S1ReTab[9];
    fIm += ((piSamData[9] - piSamData[29]) - (piSamData[11] - piSamData[31])) * S1ImTab[9];

   fRe *= (2.0 * CN_SAM_RATE_DER * fChannelCoe * fBalanceCoe);      //需注意40点的时候，CN_SAM_RATE_DER要记得更改
   fIm *= (2.0 * CN_SAM_RATE_DER * fChannelCoe * fBalanceCoe);

   ptAmpVec->Re = fRe;                            // 实部
   ptAmpVec->Im = fIm;                            // 虚部
   ptAmpVec->Amp = (fRe*fRe + fIm*fIm)/2;
}

/**
   @brief   计算负序幅值和向量(单倍)
   @param   *ptAmpVec   输出的向量
   @param   *ptVecSrcA  A相向量
   @param   *ptVecSrcB  B相向量
   @param   *ptVecSrcC  C相向量
   @return  无
 */
void Alg_NegativeAmpVec(vector *ptAmpVec,  vector *ptVecSrcA,  vector *ptVecSrcB, vector *ptVecSrcC)
{
   float      fRe;
   float      fIm;

   // (SrcA+aSrcB+a2SrcC)/3
   fRe = ((ptVecSrcA->Re)*0.3333333-(ptVecSrcB->Re)*0.1666667+(ptVecSrcB->Im)*0.2886667-(ptVecSrcC->Re)*0.1666667-(ptVecSrcC->Im)*0.2886667);
   fIm = ((ptVecSrcA->Im)*0.3333333-(ptVecSrcB->Im)*0.1666667-(ptVecSrcB->Re)*0.2886667-(ptVecSrcC->Im)*0.1666667+(ptVecSrcC->Re)*0.2886667);

   ptAmpVec->Re = fRe;                            // 实部
   ptAmpVec->Im = fIm;                            // 虚部
   ptAmpVec->Amp = fRe*fRe + fIm*fIm;
   ptAmpVec->Amp /= 2;
   //ptAmpVec->Amp = SquareRootFloat(ptAmpVec->Amp);
}

//float Alg_NegativeCalc(vector *ptVecSrcA,  vector *ptVecSrcB, vector *ptVecSrcC)
//{
//   float      fRe;
//   float      fIm;
//
//   // (SrcA+aSrcB+a2SrcC)/3
//   fRe = ((ptVecSrcA->Re)*0.3333333-(ptVecSrcB->Re)*0.1666667+(ptVecSrcB->Im)*0.2886667-(ptVecSrcC->Re)*0.1666667-(ptVecSrcC->Im)*0.2886667);
//   fIm = ((ptVecSrcA->Im)*0.3333333-(ptVecSrcB->Im)*0.1666667-(ptVecSrcB->Re)*0.2886667-(ptVecSrcC->Im)*0.1666667+(ptVecSrcC->Re)*0.2886667);
//
//   float      fAmp = sqrtf((fRe*fRe + fIm*fIm)/2);
//   return fAmp;
//}


///**
//   @brief   计算正序幅值和向量
//   @param   *ptAmpVec   输出的向量
//   @param   *ptVecSrcA  A相向量
//   @param   *ptVecSrcB  B相向量
//   @param   *ptVecSrcC  C相向量
//   @return  无
// */
//void Alg_PositiveAmpVec(vector *ptAmpVec,  vector *ptVecSrcA,  vector *ptVecSrcB, vector *ptVecSrcC)
//{
//   float      fRe;
//   float      fIm;
//   // (SrcA+aSrcB+a2SrcC)/3
//   fRe = ((ptVecSrcA->Re)*0.3333333-(ptVecSrcC->Re)*0.1666667+(ptVecSrcC->Im)*0.2886667-(ptVecSrcB->Re)*0.1666667-(ptVecSrcB->Im)*0.2886667);
//   fIm = ((ptVecSrcA->Im)*0.3333333-(ptVecSrcC->Im)*0.1666667-(ptVecSrcC->Re)*0.2886667-(ptVecSrcB->Im)*0.1666667+(ptVecSrcB->Re)*0.2886667);
//   ptAmpVec->Re = fRe;                            // 实部
//   ptAmpVec->Im = fIm;                            // 虚部
//   ptAmpVec->Amp = fRe*fRe + fIm*fIm;
//   ptAmpVec->Amp /= 2;
//   //ptAmpVec->Amp = SquareRootFloat(ptAmpVec->Amp);
//}
//
//float Alg_PositiveCalc(vector *ptVecSrcA,  vector *ptVecSrcB, vector *ptVecSrcC)
//{
//   float      fRe;
//   float      fIm;
//   // (SrcA+aSrcB+a2SrcC)/3
//   fRe = ((ptVecSrcA->Re)*0.3333333-(ptVecSrcC->Re)*0.1666667+(ptVecSrcC->Im)*0.2886667-(ptVecSrcB->Re)*0.1666667-(ptVecSrcB->Im)*0.2886667);
//   fIm = ((ptVecSrcA->Im)*0.3333333-(ptVecSrcC->Im)*0.1666667-(ptVecSrcC->Re)*0.2886667-(ptVecSrcB->Im)*0.1666667+(ptVecSrcB->Re)*0.2886667);
//   float      fAmp = sqrtf((fRe*fRe + fIm*fIm)/2);
//   return fAmp;
//}


/**
   @brief   计算3倍零序幅值和向量(3U0/3I0)
   @param   *ptAmpVec   输出的向量
   @param   *ptVecSrcA  A相向量
   @param   *ptVecSrcB  B相向量
   @param   *ptVecSrcC  C相向量
   @return 无
 */
void Alg_ThreeZeroAmpVec(vector *ptAmpVec, vector *ptVecSrcA, vector *ptVecSrcB, vector *ptVecSrcC)
{
   int64_t      fRe;
   int64_t      fIm;

   // 3I0 = Ia + Ib + Ic
   fRe = ptVecSrcA->Re + ptVecSrcB->Re + ptVecSrcC->Re;
   fIm = ptVecSrcA->Im + ptVecSrcB->Im + ptVecSrcC->Im;

   ptAmpVec->Re = fRe;                            // 实部
   ptAmpVec->Im = fIm;                            // 虚部
   ptAmpVec->Amp = ((fRe * fRe + fIm * fIm) / 2);
}

/**
   @brief   计算3倍零序幅值和向量(3U0/3I0)
   @param   *ptAmpVec   输出的向量
   @param   *ptVecSrcA  A相向量
   @param   *ptVecSrcB  B相向量
   @param   *ptVecSrcC  C相向量
   @return 无
 */
void Alg_ThreeZeroAmpVec_f32(vector_f32 *ptAmpVec, vector_f32 *ptVecSrcA, vector_f32 *ptVecSrcB, vector_f32 *ptVecSrcC)
{
   int64_t      fRe;
   int64_t      fIm;

   // 3I0 = Ia + Ib + Ic
   fRe = ptVecSrcA->Re_f + ptVecSrcB->Re_f + ptVecSrcC->Re_f;
   fIm = ptVecSrcA->Im_f + ptVecSrcB->Im_f + ptVecSrcC->Im_f;

   ptAmpVec->Re_f = fRe;                            // 实部
   ptAmpVec->Im_f = fIm;                            // 虚部
   ptAmpVec->Amp_f = sqrtf((fRe * fRe + fIm * fIm) / 2);
}

#define ATT7022E_USER_REG_U_COE 10      //存储单位为100mv
#define ATT7022E_USER_REG_I_COE 1000    //存储单位为1mA
#define ATT7022E_USER_REG_P_COE 1000    //存储单位为1mW
#define ATT7022E_USER_REG_PF_COE 1000   //功率因素存储单位为0.001
/**
   @brief   向量功率的计算
   @param   U: 电压向量
   @param   I: 电流向量
   @param   *pS: 输出的功率向量
   @param   需要注意的是P = UICos , 这里的UI都是有效值，所以在向量乘法后需除2才是真正的结果
   @param   另结果除1000是将单位从VA转换为kVA
   @param   功率因数cos = P/S = Re/Amp
   @return  无
 */
void Alg_CacuVecPower(vector * tU, vector * tI, int32_t * P, int32_t * Q, int32_t * S)
{
   int32_t           fRe, fIm;                                         // 实虚部临时变量
   int32_t           fa, fb;                                           // 临时变量

   fa = tU->Re;
   fb = tU->Im;

   fRe = tI->Re;
   fIm = tI->Im;

   //电压以100mV为单位，电流以1mA为单位，功率以1mW为单位，需进行coe修正
   uint16_t coe = ATT7022E_USER_REG_U_COE*ATT7022E_USER_REG_I_COE/ATT7022E_USER_REG_P_COE;
   int64_t tP = (fa*fRe + fb * fIm) / (2*coe);                                  // 有功P
   int64_t tQ = (fb*fRe - fa * fIm) / (2*coe);                                  // 无功Q
   *P = tP;
   *Q = tQ;
   //*S = SquareRootFloat(tP * tP + tQ * tQ);                                               // 视在功率S
   *S = spec_sqrt(tP*tP+tQ*tQ);
}


//每隔10ms计算出的向量，根据相角差修正频率
int32_t calc_Fr(vector vec1, vector vec2, uint32_t * relay_fr)
{
    if(vec1.Amp < 100 || vec2.Amp < 100) return 0;
    float fsin = vec1.Re * vec2.Im - vec2.Re * vec1.Im;
    float fcos = vec1.Re * vec2.Re + vec1.Im * vec2.Im;

    float deltAng = fast_actan2f(fsin, fcos,100,360);
    uint32_t fr = deltAng *100/ 360;;
    if(fr > 8500 || fr < 4000)
    {
        return 0;
        //fr = 5000;
    }
    *relay_fr = fr;
    return 1;
}

//每隔10ms计算出的向量，根据相角差修正频率
int32_t calc_Fr_f32(vector_f32 vec1, vector_f32 vec2, uint32_t * relay_fr)
{
    if(vec1.Amp_f < 100 || vec2.Amp_f < 100) return 0;
    float fsin = vec1.Re_f * vec2.Im_f - vec2.Re_f * vec1.Im_f;
    float fcos = vec1.Re_f * vec2.Re_f + vec1.Im_f * vec2.Im_f;

    float deltAng = fast_actan2f(fsin, fcos,100,360);
    uint32_t fr = deltAng *100/ 360;;
    if(fr > 8500 || fr < 4000)
    {
        return 0;
        //fr = 5000;
    }
    *relay_fr = fr;
    return 1;
}

enum LOGIC_STAT
{
    LOGIC_OFF = 0,
    LOGIC_ON = 1,
};
enum RESULT_CODE
{
    RSL_OK,
    RSL_INVALID_PARA = 1,
};
//延时动作
int Inst_DeferredAction(uint8_t act_in, uint8_t* act_out, uint32_t* tick, uint32_t deferredtime)
{
    if(NULL == act_out || NULL == tick)
    {
        return RSL_INVALID_PARA;
    }
    if(LOGIC_ON == act_in)
    {
        if((rt_tick_get()-(*tick)) >= deferredtime)
        {
            *act_out = LOGIC_ON;
        }
    }
    else
    {
        *tick = rt_tick_get();
        *act_out = LOGIC_OFF;

    }
    return RSL_OK;
}


int32_t chkLogic( uint8_t byVal )
{
    if ( LOGIC_OFF == byVal )
    {
        return 0;
    }
    return 1;
}
//非门
int NotLogic( uint8_t* o_pbyVal, uint8_t* i_pbyVal )
{
    if ( NULL == i_pbyVal || NULL == o_pbyVal )
    {
        return RSL_INVALID_PARA;
    }

    *o_pbyVal = chkLogic(*i_pbyVal) ? 0 : 1;
    return RSL_OK;
}
//或门
int OrLogic( uint8_t* o_pbyV, uint8_t* i_pbyV1, uint8_t* i_pbyV2 )
{
    if ( (NULL == o_pbyV) || (NULL == i_pbyV1) || (NULL == i_pbyV2) )
    {
        return RSL_INVALID_PARA;
    }

    *o_pbyV = ((*i_pbyV1) || (*i_pbyV2)) ? 1: 0;
    return RSL_OK;
}
//或非门
int NotOrLogic( uint8_t* o_pbyV, uint8_t* i_pbyV1, uint8_t* i_pbyV2 )
{
    int nRet = OrLogic( o_pbyV, i_pbyV1, i_pbyV2 );
    if ( RSL_OK != nRet )
    {
        return nRet;
    }
    return NotLogic( o_pbyV, o_pbyV );
}

//SR锁存器
//一般只使用参数1(o_pbySet)作为输出
int SRlatchLogic( uint8_t* o_pbySet, uint8_t* i_pbySet, uint8_t* i_pbyReset )
{
    uint8_t tmpSet = LOGIC_OFF;
    int nRet = NotOrLogic( &tmpSet, i_pbySet, o_pbySet );
    if ( RSL_OK != nRet )
    {
        return nRet;
    }
    nRet = NotOrLogic( o_pbySet, i_pbyReset, &tmpSet );
    if ( RSL_OK != nRet )
    {
        return nRet;
    }
    return RSL_OK;
}
