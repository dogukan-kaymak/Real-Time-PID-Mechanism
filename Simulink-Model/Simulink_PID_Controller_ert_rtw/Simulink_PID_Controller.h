/*
 * Simulink_PID_Controller.h
 *
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Code generation for model "Simulink_PID_Controller".
 *
 * Model version              : 1.40
 * Simulink Coder version : 25.2 (R2025b) 28-Jul-2025
 * C source code generated on : Sat Jun 13 16:31:33 2026
 *
 * Target selection: ert.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Atmel->AVR
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#ifndef Simulink_PID_Controller_h_
#define Simulink_PID_Controller_h_
#ifndef Simulink_PID_Controller_COMMON_INCLUDES_
#define Simulink_PID_Controller_COMMON_INCLUDES_
#include <stdio.h>
#include "rtwtypes.h"
#include "rtw_continuous.h"
#include "rtw_solver.h"
#include "MW_ArduinoEncoder.h"
#include "MW_PWM.h"
#include "MW_SerialRead.h"
#include "MW_SerialWrite.h"
#endif                            /* Simulink_PID_Controller_COMMON_INCLUDES_ */

#include "Simulink_PID_Controller_types.h"
#include "rt_nonfinite.h"
#include "rtGetInf.h"
#include "rtGetNaN.h"
#include <string.h>
#include <stddef.h>
#include "MW_target_hardware_resources.h"

/* Macros for accessing real-time model data structure */
#ifndef rtmGetContStateDisabled
#define rtmGetContStateDisabled(rtm)   ((rtm)->contStateDisabled)
#endif

#ifndef rtmSetContStateDisabled
#define rtmSetContStateDisabled(rtm, val) ((rtm)->contStateDisabled = (val))
#endif

#ifndef rtmGetContStates
#define rtmGetContStates(rtm)          ((rtm)->contStates)
#endif

#ifndef rtmSetContStates
#define rtmSetContStates(rtm, val)     ((rtm)->contStates = (val))
#endif

#ifndef rtmGetContTimeOutputInconsistentWithStateAtMajorStepFlag
#define rtmGetContTimeOutputInconsistentWithStateAtMajorStepFlag(rtm) ((rtm)->CTOutputIncnstWithState)
#endif

#ifndef rtmSetContTimeOutputInconsistentWithStateAtMajorStepFlag
#define rtmSetContTimeOutputInconsistentWithStateAtMajorStepFlag(rtm, val) ((rtm)->CTOutputIncnstWithState = (val))
#endif

#ifndef rtmGetDerivCacheNeedsReset
#define rtmGetDerivCacheNeedsReset(rtm) ((rtm)->derivCacheNeedsReset)
#endif

#ifndef rtmSetDerivCacheNeedsReset
#define rtmSetDerivCacheNeedsReset(rtm, val) ((rtm)->derivCacheNeedsReset = (val))
#endif

#ifndef rtmGetIntgData
#define rtmGetIntgData(rtm)            ((rtm)->intgData)
#endif

#ifndef rtmSetIntgData
#define rtmSetIntgData(rtm, val)       ((rtm)->intgData = (val))
#endif

#ifndef rtmGetOdeF
#define rtmGetOdeF(rtm)                ((rtm)->odeF)
#endif

#ifndef rtmSetOdeF
#define rtmSetOdeF(rtm, val)           ((rtm)->odeF = (val))
#endif

#ifndef rtmGetOdeY
#define rtmGetOdeY(rtm)                ((rtm)->odeY)
#endif

#ifndef rtmSetOdeY
#define rtmSetOdeY(rtm, val)           ((rtm)->odeY = (val))
#endif

#ifndef rtmGetPeriodicContStateIndices
#define rtmGetPeriodicContStateIndices(rtm) ((rtm)->periodicContStateIndices)
#endif

#ifndef rtmSetPeriodicContStateIndices
#define rtmSetPeriodicContStateIndices(rtm, val) ((rtm)->periodicContStateIndices = (val))
#endif

#ifndef rtmGetPeriodicContStateRanges
#define rtmGetPeriodicContStateRanges(rtm) ((rtm)->periodicContStateRanges)
#endif

#ifndef rtmSetPeriodicContStateRanges
#define rtmSetPeriodicContStateRanges(rtm, val) ((rtm)->periodicContStateRanges = (val))
#endif

#ifndef rtmGetZCCacheNeedsReset
#define rtmGetZCCacheNeedsReset(rtm)   ((rtm)->zCCacheNeedsReset)
#endif

#ifndef rtmSetZCCacheNeedsReset
#define rtmSetZCCacheNeedsReset(rtm, val) ((rtm)->zCCacheNeedsReset = (val))
#endif

#ifndef rtmGetdX
#define rtmGetdX(rtm)                  ((rtm)->derivs)
#endif

#ifndef rtmSetdX
#define rtmSetdX(rtm, val)             ((rtm)->derivs = (val))
#endif

#ifndef rtmGetErrorStatus
#define rtmGetErrorStatus(rtm)         ((rtm)->errorStatus)
#endif

#ifndef rtmSetErrorStatus
#define rtmSetErrorStatus(rtm, val)    ((rtm)->errorStatus = (val))
#endif

#ifndef rtmStepTask
#define rtmStepTask(rtm, idx)          ((rtm)->Timing.TaskCounters.TID[(idx)] == 0)
#endif

#ifndef rtmGetStopRequested
#define rtmGetStopRequested(rtm)       ((rtm)->Timing.stopRequestedFlag)
#endif

#ifndef rtmSetStopRequested
#define rtmSetStopRequested(rtm, val)  ((rtm)->Timing.stopRequestedFlag = (val))
#endif

#ifndef rtmGetStopRequestedPtr
#define rtmGetStopRequestedPtr(rtm)    (&((rtm)->Timing.stopRequestedFlag))
#endif

#ifndef rtmGetT
#define rtmGetT(rtm)                   (rtmGetTPtr((rtm))[0])
#endif

#ifndef rtmGetTPtr
#define rtmGetTPtr(rtm)                ((rtm)->Timing.t)
#endif

#ifndef rtmGetTStart
#define rtmGetTStart(rtm)              ((rtm)->Timing.tStart)
#endif

#ifndef rtmTaskCounter
#define rtmTaskCounter(rtm, idx)       ((rtm)->Timing.TaskCounters.TID[(idx)])
#endif

/* Block signals (default storage) */
typedef struct {
  char_T str_data[64];
  uint8_T rtb_SerialReceive_o1_m[64];
  uint8_T dataIn[64];
  real_T RT3;                          /* '<Root>/RT3' */
  real_T RT4;                          /* '<Root>/RT4' */
  real_T RT5;                          /* '<Root>/RT5' */
  real_T RT1;                          /* '<Root>/RT1' */
  real_T RT_k;                         /* '<Root>/RT' */
  real_T Product;                      /* '<Root>/Product' */
  real_T RT2;                          /* '<Root>/RT2' */
  real_T Product1;                     /* '<Root>/Product1' */
  real_T val;
  real_T idx;
  real_T Gain2;                        /* '<Root>/Gain2' */
  real_T Sum;                          /* '<Root>/Sum' */
} B_Simulink_PID_Controller_T;

/* Block states (default storage) for system '<Root>' */
typedef struct {
  codertarget_arduinobase_i_i2o_T obj; /* '<Root>/Serial Transmit' */
  codertarget_arduinobase_inter_T obj_j;/* '<Root>/Encoder' */
  codertarget_arduinobase_int_i_T obj_jy;/* '<Root>/PWM1' */
  codertarget_arduinobase_int_i_T obj_n;/* '<Root>/PWM' */
  codertarget_arduinobase_in_i2_T obj_k;/* '<Root>/Serial Receive' */
  real_T RT3_Buffer0;                  /* '<Root>/RT3' */
  real_T RT4_Buffer0;                  /* '<Root>/RT4' */
  real_T RT5_Buffer0;                  /* '<Root>/RT5' */
  real_T RT1_Buffer0;                  /* '<Root>/RT1' */
  real_T RT_Buffer0;                   /* '<Root>/RT' */
  real_T TimeStampA;                   /* '<Root>/Derivative' */
  real_T LastUAtTimeA;                 /* '<Root>/Derivative' */
  real_T TimeStampB;                   /* '<Root>/Derivative' */
  real_T LastUAtTimeB;                 /* '<Root>/Derivative' */
  real_T RT2_Buffer0;                  /* '<Root>/RT2' */
  real_T output_target_mem;            /* '<Root>/command_parser' */
  real_T p_mem;                        /* '<Root>/command_parser' */
  real_T i_mem;                        /* '<Root>/command_parser' */
  real_T d_mem;                        /* '<Root>/command_parser' */
  real_T switch_mem;                   /* '<Root>/command_parser' */
  boolean_T objisempty;                /* '<Root>/Serial Transmit' */
  boolean_T objisempty_l;              /* '<Root>/Serial Receive' */
  boolean_T objisempty_p;              /* '<Root>/PWM1' */
  boolean_T objisempty_h;              /* '<Root>/PWM' */
  boolean_T objisempty_a;              /* '<Root>/Encoder' */
} DW_Simulink_PID_Controller_T;

/* Continuous states (default storage) */
typedef struct {
  real_T Integrator_CSTATE;            /* '<Root>/Integrator' */
} X_Simulink_PID_Controller_T;

/* State derivatives (default storage) */
typedef struct {
  real_T Integrator_CSTATE;            /* '<Root>/Integrator' */
} XDot_Simulink_PID_Controller_T;

/* State disabled  */
typedef struct {
  boolean_T Integrator_CSTATE;         /* '<Root>/Integrator' */
} XDis_Simulink_PID_Controller_T;

#ifndef ODE3_INTG
#define ODE3_INTG

/* ODE3 Integration Data */
typedef struct {
  real_T *y;                           /* output */
  real_T *f[3];                        /* derivatives */
} ODE3_IntgData;

#endif

/* Parameters (default storage) */
struct P_Simulink_PID_Controller_T_ {
  real_T Gain_Gain;                    /* Expression: 1/64
                                        * Referenced by: '<Root>/Gain'
                                        */
  real_T Gain1_Gain;                   /* Expression: 1/102
                                        * Referenced by: '<Root>/Gain1'
                                        */
  real_T Gain2_Gain;                   /* Expression: 360
                                        * Referenced by: '<Root>/Gain2'
                                        */
  real_T RT3_InitialCondition;         /* Expression: 0
                                        * Referenced by: '<Root>/RT3'
                                        */
  real_T Constant1_Value;              /* Expression: 360
                                        * Referenced by: '<Root>/Constant1'
                                        */
  real_T RT4_InitialCondition;         /* Expression: 0
                                        * Referenced by: '<Root>/RT4'
                                        */
  real_T RT5_InitialCondition;         /* Expression: 0
                                        * Referenced by: '<Root>/RT5'
                                        */
  real_T RT1_InitialCondition;         /* Expression: 0
                                        * Referenced by: '<Root>/RT1'
                                        */
  real_T Integrator_IC;                /* Expression: 0
                                        * Referenced by: '<Root>/Integrator'
                                        */
  real_T RT_InitialCondition;          /* Expression: 0
                                        * Referenced by: '<Root>/RT'
                                        */
  real_T RT2_InitialCondition;         /* Expression: 0
                                        * Referenced by: '<Root>/RT2'
                                        */
  real_T Switch_Threshold;             /* Expression: 0.5
                                        * Referenced by: '<Root>/Switch'
                                        */
};

/* Real-time Model Data Structure */
struct tag_RTM_Simulink_PID_Controll_T {
  const char_T *errorStatus;
  RTWSolverInfo solverInfo;
  X_Simulink_PID_Controller_T *contStates;
  int_T *periodicContStateIndices;
  real_T *periodicContStateRanges;
  real_T *derivs;
  XDis_Simulink_PID_Controller_T *contStateDisabled;
  boolean_T zCCacheNeedsReset;
  boolean_T derivCacheNeedsReset;
  boolean_T CTOutputIncnstWithState;
  real_T odeY[1];
  real_T odeF[3][1];
  ODE3_IntgData intgData;

  /*
   * Sizes:
   * The following substructure contains sizes information
   * for many of the model attributes such as inputs, outputs,
   * dwork, sample times, etc.
   */
  struct {
    int_T numContStates;
    int_T numPeriodicContStates;
    int_T numSampTimes;
  } Sizes;

  /*
   * Timing:
   * The following substructure contains information regarding
   * the timing information for the model.
   */
  struct {
    uint32_T clockTick0;
    uint32_T clockTickH0;
    time_T stepSize0;
    uint32_T clockTick1;
    uint32_T clockTickH1;
    struct {
      uint8_T TID[3];
    } TaskCounters;

    struct {
      boolean_T TID1_2;
    } RateInteraction;

    time_T tStart;
    SimTimeStep simTimeStep;
    boolean_T stopRequestedFlag;
    time_T *t;
    time_T tArray[3];
  } Timing;
};

/* Block parameters (default storage) */
extern P_Simulink_PID_Controller_T Simulink_PID_Controller_P;

/* Block signals (default storage) */
extern B_Simulink_PID_Controller_T Simulink_PID_Controller_B;

/* Continuous states (default storage) */
extern X_Simulink_PID_Controller_T Simulink_PID_Controller_X;

/* Disabled states (default storage) */
extern XDis_Simulink_PID_Controller_T Simulink_PID_Controller_XDis;

/* Block states (default storage) */
extern DW_Simulink_PID_Controller_T Simulink_PID_Controller_DW;

/* External function called from main */
extern void Simulink_PID_Controller_SetEventsForThisBaseStep(boolean_T
  *eventFlags);

/* Model entry point functions */
extern void Simulink_PID_Controller_initialize(void);
extern void Simulink_PID_Controller_step0(void);
extern void Simulink_PID_Controller_step2(void);/* Sample time: [0.1s, 0.0s] */
extern void Simulink_PID_Controller_terminate(void);

/* Real-time Model object */
extern RT_MODEL_Simulink_PID_Control_T *const Simulink_PID_Controller_M;
extern volatile boolean_T stopRequested;
extern volatile boolean_T runModel;

/*-
 * These blocks were eliminated from the model due to optimizations:
 *
 * Block '<Root>/ContinousAngle' : Unused code path elimination
 * Block '<Root>/ErrorAngle' : Unused code path elimination
 * Block '<Root>/PossibleAngle1' : Unused code path elimination
 * Block '<Root>/PossibleAngle2' : Unused code path elimination
 * Block '<Root>/RealAngle' : Unused code path elimination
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
 * '<Root>' : 'Simulink_PID_Controller'
 * '<S1>'   : 'Simulink_PID_Controller/a4950_driver'
 * '<S2>'   : 'Simulink_PID_Controller/command_parser'
 * '<S3>'   : 'Simulink_PID_Controller/data_packer'
 * '<S4>'   : 'Simulink_PID_Controller/fourbar_solver'
 */
#endif                                 /* Simulink_PID_Controller_h_ */
