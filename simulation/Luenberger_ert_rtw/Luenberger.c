/*
 * File: Luenberger.c
 *
 * Code generated for Simulink model 'Luenberger'.
 *
 * Model version                  : 1.1
 * Simulink Coder version         : 25.2 (R2025b) 28-Jul-2025
 * C/C++ source code generated on : Sun Nov 15 15:36:55 2026
 *
 * Target selection: ert.tlc
 * Embedded hardware selection: Intel->x86-64 (Windows64)
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "Luenberger.h"
#include <emmintrin.h>
#include "rtwtypes.h"

/* Invariant block signals (default storage) */
const ConstB_Luenberger_T Luenberger_ConstB = {
  -441.73894436273622,                 /* '<S2>/K11' */
  0.0,                                 /* '<S2>/K12' */
  0.0,                                 /* '<S2>/K21' */
  -441.73894436273622,                 /* '<S2>/K22' */
  -315.55515000025838,                 /* '<S2>/K31' */
  0.0,                                 /* '<S2>/K32' */
  0.0,                                 /* '<S2>/K41' */
  -315.55515000025838                  /* '<S2>/K42' */
};

/* Block states (default storage) */
DW_Luenberger_T Luenberger_DW;

/* Real-time model */
static RT_MODEL_Luenberger_T Luenberger_M_;
RT_MODEL_Luenberger_T *const Luenberger_M = &Luenberger_M_;

/* Model step function */
void Luenberger_step(void)
{
  __m128d tmp_2;
  __m128d tmp_3;
  __m128d tmp_4;
  __m128d tmp_6;
  __m128d tmp_8;
  real_T rtb_K_0[16];
  real_T tmp[16];
  real_T tmp_0[16];
  real_T rtb_K[8];
  real_T tmp_1[4];
  real_T tmp_5[2];
  real_T rtb_K_1;
  real_T rtb_K_2;
  real_T rtb_K_3;
  real_T rtb_K_4;
  int32_T i;
  int32_T rtb_K_tmp;
  int32_T tmp_7;
  static const int8_T b[8] = { 1, 0, 0, 1, 0, 0, 0, 0 };

  /* MATLAB Function: '<S2>/reshape' incorporates:
   *  SignalConversion generated from: '<S5>/ SFunction '
   */
  rtb_K[0] = Luenberger_ConstB.K11;
  rtb_K[4] = Luenberger_ConstB.K12;
  rtb_K[1] = Luenberger_ConstB.K21;
  rtb_K[5] = Luenberger_ConstB.K22;
  rtb_K[2] = Luenberger_ConstB.K31;
  rtb_K[6] = Luenberger_ConstB.K32;
  rtb_K[3] = Luenberger_ConstB.K41;
  rtb_K[7] = Luenberger_ConstB.K42;

  /* MATLAB Function: '<S1>/Áú²®¸ñ¹Û²âÆ÷' incorporates:
   *  Constant: '<S1>/Constant'
   *  Constant: '<S1>/Constant1'
   *  Constant: '<S1>/Constant2'
   *  Delay: '<S1>/Delay'
   *  SignalConversion generated from: '<S4>/ SFunction '
   */
  tmp[0] = -6442.7389443651928;
  tmp[4] = 0.0;
  tmp[8] = -28530.670470756064;
  tmp[12] = 0.0;
  tmp[1] = 0.0;
  tmp[5] = -6442.7389443651928;
  tmp[9] = 0.0;
  tmp[13] = -28530.670470756064;
  tmp[2] = 0.0;
  tmp[6] = 0.0;
  tmp[10] = 0.0;
  tmp[14] = -0.0;
  tmp[3] = 0.0;
  tmp[7] = 0.0;
  tmp[11] = 0.0;
  tmp[15] = 0.0;
  for (i = 0; i < 4; i++) {
    rtb_K_1 = 0.0;
    rtb_K_2 = 0.0;
    rtb_K_3 = 0.0;
    rtb_K_4 = 0.0;
    for (rtb_K_tmp = 0; rtb_K_tmp < 2; rtb_K_tmp++) {
      tmp_7 = rtb_K_tmp << 2;
      tmp_8 = _mm_set1_pd(b[(i << 1) + rtb_K_tmp]);
      tmp_6 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&rtb_K[tmp_7]), tmp_8),
                         _mm_set_pd(rtb_K_2, rtb_K_1));
      _mm_storeu_pd(&tmp_5[0], tmp_6);
      rtb_K_1 = tmp_5[0];
      rtb_K_2 = tmp_5[1];
      tmp_8 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&rtb_K[tmp_7 + 2]), tmp_8),
                         _mm_set_pd(rtb_K_4, rtb_K_3));
      _mm_storeu_pd(&tmp_5[0], tmp_8);
      rtb_K_3 = tmp_5[0];
      rtb_K_4 = tmp_5[1];
    }

    rtb_K_tmp = i << 2;
    rtb_K_0[rtb_K_tmp + 3] = rtb_K_4;
    rtb_K_0[rtb_K_tmp + 2] = rtb_K_3;
    rtb_K_0[rtb_K_tmp + 1] = rtb_K_2;
    rtb_K_0[rtb_K_tmp] = rtb_K_1;
  }

  for (i = 0; i <= 14; i += 2) {
    tmp_8 = _mm_loadu_pd(&tmp[i]);
    tmp_6 = _mm_loadu_pd(&rtb_K_0[i]);
    _mm_storeu_pd(&tmp_0[i], _mm_sub_pd(tmp_8, tmp_6));
  }

  rtb_K_1 = 0.0;
  rtb_K_2 = 0.0;
  rtb_K_3 = 0.0;
  rtb_K_4 = 0.0;
  for (i = 0; i < 4; i++) {
    rtb_K_tmp = i << 2;
    tmp_8 = _mm_set1_pd(Luenberger_DW.Delay_DSTATE[i]);
    tmp_6 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&tmp_0[rtb_K_tmp]), tmp_8),
                       _mm_set_pd(rtb_K_2, rtb_K_1));
    _mm_storeu_pd(&tmp_5[0], tmp_6);
    rtb_K_1 = tmp_5[0];
    rtb_K_2 = tmp_5[1];
    tmp_8 = _mm_add_pd(_mm_mul_pd(_mm_loadu_pd(&tmp_0[rtb_K_tmp + 2]), tmp_8),
                       _mm_set_pd(rtb_K_4, rtb_K_3));
    _mm_storeu_pd(&tmp_5[0], tmp_8);
    rtb_K_3 = tmp_5[0];
    rtb_K_4 = tmp_5[1];
  }

  tmp_1[3] = rtb_K_4;
  tmp_1[2] = rtb_K_3;
  tmp_1[1] = rtb_K_2;
  tmp_1[0] = rtb_K_1;
  for (i = 0; i <= 2; i += 2) {
    tmp_8 = _mm_loadu_pd(&rtb_K[i + 4]);
    tmp_6 = _mm_set1_pd(0.0);
    tmp_2 = _mm_loadu_pd(&rtb_K[i]);
    tmp_3 = _mm_loadu_pd(&tmp_1[i]);
    tmp_4 = _mm_loadu_pd(&Luenberger_DW.Delay_DSTATE[i]);
    _mm_storeu_pd(&Luenberger_DW.Delay_DSTATE[i], _mm_add_pd(_mm_mul_pd
      (_mm_add_pd(_mm_add_pd(_mm_mul_pd(tmp_8, tmp_6), _mm_mul_pd(tmp_2, tmp_6)),
                  tmp_3), _mm_set1_pd(5.0E-5)), tmp_4));
  }

  /* End of MATLAB Function: '<S1>/Áú²®¸ñ¹Û²âÆ÷' */
}

/* Model initialize function */
void Luenberger_initialize(void)
{
  /* (no initialization code required) */
}

/* Model terminate function */
void Luenberger_terminate(void)
{
  /* (no terminate code required) */
}

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
