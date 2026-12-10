
#include <math.h>
#include <rtdevice.h>

#include "kiss_fft.h"
#include "kiss_fft_main.h"

#define FFT_LENGTH      64        //FFT长度，默认是1024点FFT

#define SAMPLE_SCALE (1 << 21)  // 22位含符号

kiss_fft_cpx FFT_InputBuf[FFT_LENGTH];
kiss_fft_cpx FFT_OutputBuf[FFT_LENGTH];

kiss_fft_cfg cfg;

void DSP_Init(void)
{
    cfg = kiss_fft_alloc(FFT_LENGTH, 0, NULL, NULL);
}


void dsp_fft(int32_t *p_sample, vector_f32 *p_vector_f32, float relay_cali_coe, const double *Harm_TableGain)
{
    rt_memset(FFT_InputBuf, 0, sizeof(FFT_InputBuf));
    rt_memset(FFT_OutputBuf, 0, sizeof(FFT_OutputBuf));

    for(int i = 0; i < FFT_LENGTH; i++) {
        FFT_InputBuf[i].r = 1.0 * p_sample[i] / SAMPLE_SCALE;  // 转化为浮点型并归一化
        FFT_InputBuf[i].i = 0;                  // 虚部为0
    }

    kiss_fft(cfg, FFT_InputBuf, FFT_OutputBuf);

    for(int i=0; i < FFT_LENGTH/2; i++)
    {
        p_vector_f32[i].Re_f  = FFT_OutputBuf[i].r * relay_cali_coe * Harm_TableGain[i];
        p_vector_f32[i].Im_f  = FFT_OutputBuf[i].i * relay_cali_coe * Harm_TableGain[i];
        p_vector_f32[i].Amp_f = sqrtf(p_vector_f32[i].Re_f * p_vector_f32[i].Re_f + p_vector_f32[i].Im_f * p_vector_f32[i].Im_f);
    }

}



// int main_test()
// {
//     int i;
    
//     // 64点原始整数数据
//     int data[FFT_LENGTH] = {
//         2600, 2834, 3042, 3220, 3366, 3482, 3562, 3608, 3621, 3596, 3538, 3446, 3320, 3162, 2973, 2755,
//         2511, 2244, 1955, 1645, 1319, 981, 633, 279, -78, -433, -785, -1129, -1462, -1782, -2083, -2365,
//         -2626, -2860, -3067, -3245, -3391, -3506, -3586, -3633, -3644, -3621, -3562, -3470, -3345, -3187, -2999, -2782,
//         -2539, -2270, -1981, -1671, -1347, -1010, -662, -309, 47, 403, 755, 1099, 1433, 1753, 2056, 2338
//     };
    
//     // 初始化 in 数组，转化为浮点型（归一化）
//     for(i = 0; i < FFT_LENGTH; i++) {
//         FFT_InputBuf[i].r = data[i] / 4000.0;  // 转化为浮点型并归一化
//         FFT_InputBuf[i].i = 0;                  // 虚部为0
//     }

//     cfg = kiss_fft_alloc(FFT_LENGTH, 0, NULL, NULL);

//     kiss_fft(cfg, FFT_InputBuf, FFT_OutputBuf);

//     // 打印 FFT 输出结果
//     printf("FFT Output:\n");
//     for(i = 0; i < FFT_LENGTH; i++) {
//         printf("[%d] Real: %f, Imag: %f\n", i, FFT_OutputBuf[i].r, FFT_OutputBuf[i].i);
//     }

//     printf("Hello, World!\n");
//     // system("pause");
//     return 0;
// }