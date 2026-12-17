/*
 * File: Luenberger.h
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

#ifndef Luenberger_h_
#define Luenberger_h_
#ifndef Luenberger_COMMON_INCLUDES_
#define Luenberger_COMMON_INCLUDES_
#include "rtwtypes.h"
#include "math.h"
#endif                                 /* Luenberger_COMMON_INCLUDES_ */

/* Macros for accessing real-time model data structure */
#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

/* Forward declaration for rtModel */
typedef struct tag_RTM_Luenberger_T RT_MODEL_Luenberger_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  real_T Delay_DSTATE[4];              /* '<S1>/Delay' */
} DW_Luenberger_T;

/* Invariant block signals (default storage) */
typedef struct {
  const real_T K11;                    /* '<S2>/K11' */
  const real_T K12;                    /* '<S2>/K12' */
  const real_T K21;                    /* '<S2>/K21' */
  const real_T K22;                    /* '<S2>/K22' */
  const real_T K31;                    /* '<S2>/K31' */
  const real_T K32;                    /* '<S2>/K32' */
  const real_T K41;                    /* '<S2>/K41' */
  const real_T K42;                    /* '<S2>/K42' */
} ConstB_Luenberger_T;

/* Real-time Model Data Structure */
struct tag_RTM_Luenberger_T {
  const char_T * volatile errorStatus;
};

/* Block states (default storage) */
extern DW_Luenberger_T Luenberger_DW;
extern const ConstB_Luenberger_T Luenberger_ConstB;/* constant block i/o */

/* Model entry point functions */
extern void Luenberger_initialize(void);
extern void Luenberger_step(void);
extern void Luenberger_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Luenberger_T *const Luenberger_M;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<S3>/Add' : Unused code path elimination
 * Block '<S3>/Constant' : Unused code path elimination
 * Block '<S3>/Cos' : Unused code path elimination
 * Block '<S3>/Cos1' : Unused code path elimination
 * Block '<S3>/Discrete-Time Integrator' : Unused code path elimination
 * Block '<S3>/Gain' : Unused code path elimination
 * Block '<S3>/Mod' : Unused code path elimination
 * Block '<S6>/Add' : Unused code path elimination
 * Block '<S6>/Discrete-Time Integrator2' : Unused code path elimination
 * Block '<S6>/Gain' : Unused code path elimination
 * Block '<S6>/Gain1' : Unused code path elimination
 * Block '<S3>/Product' : Unused code path elimination
 * Block '<S3>/Product1' : Unused code path elimination
 */

/*-
 * The generated code includes comments that allow you to trace directly
 * back to the appropriate location in the model.  The basic format
 * is <system>/block_name, where system is the system number (uniquely
 * assigned by Simulink) and block_name is the name of the block.
 *
 * Use the MATLAB hilite_system command to trace the generated code back
 * to the model.  For example,
 *
 * hilite_system('<S3>')    - opens system 3
 * hilite_system('<S3>/Kp') - opens and selects block Kp which resides in S3
 *
 * Here is the system hierarchy for this model
 *
 * '<Root>' : 'Luenberger'
 * '<S1>'   : 'Luenberger/Áú²®¸ñ¹Û²âÆ÷'
 * '<S2>'   : 'Luenberger/Áú²®¸ñ¹Û²âÆ÷/K_we_LUT'
 * '<S3>'   : 'Luenberger/Áú²®¸ñ¹Û²âÆ÷/PLL'
 * '<S4>'   : 'Luenberger/Áú²®¸ñ¹Û²âÆ÷/Áú²®¸ñ¹Û²âÆ÷'
 * '<S5>'   : 'Luenberger/Áú²®¸ñ¹Û²âÆ÷/K_we_LUT/reshape'
 * '<S6>'   : 'Luenberger/Áú²®¸ñ¹Û²âÆ÷/PLL/PI'
 */
#endif                                 /* Luenberger_h_ */

/*
 * File trailer for generated code.
 *
 * [EOF]
 */
