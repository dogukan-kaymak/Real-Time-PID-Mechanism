/*
 * project_428_model.c
 *
 * Academic License - for use in teaching, academic research, and meeting
 * course requirements at degree granting institutions only.  Not for
 * government, commercial, or other organizational use.
 *
 * Code generation for model "project_428_model".
 *
 * Model version              : 1.28
 * Simulink Coder version : 25.2 (R2025b) 28-Jul-2025
 * C source code generated on : Sun May 10 16:37:41 2026
 *
 * Target selection: ert.tlc
 * Note: GRT includes extra infrastructure and instrumentation for prototyping
 * Embedded hardware selection: Atmel->AVR
 * Code generation objectives: Unspecified
 * Validation result: Not run
 */

#include "project_428_model.h"
#include "rtwtypes.h"
#include "project_428_model_types.h"
#include "project_428_model_private.h"
#include <string.h>
#include <math.h>
#include <stddef.h>
#include "rt_nonfinite.h"
#include <stdlib.h>
#include <float.h>
#include "rt_defines.h"

/* Block signals (default storage) */
B_project_428_model_T project_428_model_B;

/* Continuous states */
X_project_428_model_T project_428_model_X;

/* Disabled State Vector */
XDis_project_428_model_T project_428_model_XDis;

/* Block states (default storage) */
DW_project_428_model_T project_428_model_DW;

/* Real-time model */
static RT_MODEL_project_428_model_T project_428_model_M_;
RT_MODEL_project_428_model_T *const project_428_model_M = &project_428_model_M_;

/* Forward declaration for local functions */
static void project_428_mode_emxInit_char_T(emxArray_char_T_project_428_m_T
  **pEmxArray, int16_T numDimensions);
static void projec_emxEnsureCapacity_char_T(emxArray_char_T_project_428_m_T
  *emxArray, int16_T oldNumel);
static void project_428_mode_emxFree_char_T(emxArray_char_T_project_428_m_T
  **pEmxArray);
static real_T project_428_model_parseFloat(const char_T str_data[], real_T
  startIdx, real_T endIdx);
static void rate_monotonic_scheduler(void);

/*
 * Set which subrates need to run this base step (base rate always runs).
 * This function must be called prior to calling the model step function
 * in order to remember which rates need to run this base step.  The
 * buffering of events allows for overlapping preemption.
 */
void project_428_model_SetEventsForThisBaseStep(boolean_T *eventFlags)
{
  /* Task runs when its counter is zero, computed via rtmStepTask macro */
  eventFlags[2] = ((boolean_T)rtmStepTask(project_428_model_M, 2));
}

/*
 *         This function updates active task flag for each subrate
 *         and rate transition flags for tasks that exchange data.
 *         The function assumes rate-monotonic multitasking scheduler.
 *         The function must be called at model base rate so that
 *         the generated code self-manages all its subrates and rate
 *         transition flags.
 */
static void rate_monotonic_scheduler(void)
{
  /* To ensure a deterministic data transfer between two rates,
   * data is transferred at the priority of a fast task and the frequency
   * of the slow task.  The following flags indicate when the data transfer
   * happens.  That is, a rate interaction flag is set true when both rates
   * will run, and false otherwise.
   */

  /* tid 1 shares data with slower tid rate: 2 */
  if (project_428_model_M->Timing.TaskCounters.TID[1] == 0) {
    project_428_model_M->Timing.RateInteraction.TID1_2 =
      (project_428_model_M->Timing.TaskCounters.TID[2] == 0);
  }

  /* Compute which subrates run during the next base time step.  Subrates
   * are an integer multiple of the base rate counter.  Therefore, the subtask
   * counter is reset when it reaches its limit (zero means run).
   */
  (project_428_model_M->Timing.TaskCounters.TID[2])++;
  if ((project_428_model_M->Timing.TaskCounters.TID[2]) > 1) {/* Sample time: [0.1s, 0.0s] */
    project_428_model_M->Timing.TaskCounters.TID[2] = 0;
  }
}

/*
 * This function updates continuous states using the ODE3 fixed-step
 * solver algorithm
 */
static void rt_ertODEUpdateContinuousStates(RTWSolverInfo *si )
{
  /* Solver Matrices */
  static const real_T rt_ODE3_A[3] = {
    1.0/2.0, 3.0/4.0, 1.0
  };

  static const real_T rt_ODE3_B[3][3] = {
    { 1.0/2.0, 0.0, 0.0 },

    { 0.0, 3.0/4.0, 0.0 },

    { 2.0/9.0, 1.0/3.0, 4.0/9.0 }
  };

  time_T t = rtsiGetT(si);
  time_T tnew = rtsiGetSolverStopTime(si);
  time_T h = rtsiGetStepSize(si);
  real_T *x = rtsiGetContStates(si);
  ODE3_IntgData *id = (ODE3_IntgData *)rtsiGetSolverData(si);
  real_T *y = id->y;
  real_T *f0 = id->f[0];
  real_T *f1 = id->f[1];
  real_T *f2 = id->f[2];
  real_T hB[3];
  int_T i;
  int_T nXc = 1;
  rtsiSetSimTimeStep(si,MINOR_TIME_STEP);

  /* Save the state values at time t in y, we'll use x as ynew. */
  (void) memcpy(y, x,
                (uint_T)nXc*sizeof(real_T));

  /* Assumes that rtsiSetT and ModelOutputs are up-to-date */
  /* f0 = f(t,y) */
  rtsiSetdX(si, f0);
  project_428_model_derivatives();

  /* f(:,2) = feval(odefile, t + hA(1), y + f*hB(:,1), args(:)(*)); */
  hB[0] = h * rt_ODE3_B[0][0];
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[0]);
  rtsiSetdX(si, f1);
  project_428_model_step0();
  project_428_model_derivatives();

  /* f(:,3) = feval(odefile, t + hA(2), y + f*hB(:,2), args(:)(*)); */
  for (i = 0; i <= 1; i++) {
    hB[i] = h * rt_ODE3_B[1][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[1]);
  rtsiSetdX(si, f2);
  project_428_model_step0();
  project_428_model_derivatives();

  /* tnew = t + hA(3);
     ynew = y + f*hB(:,3); */
  for (i = 0; i <= 2; i++) {
    hB[i] = h * rt_ODE3_B[2][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1] + f2[i]*hB[2]);
  }

  rtsiSetT(si, tnew);
  rtsiSetSimTimeStep(si,MAJOR_TIME_STEP);
}

real_T rt_modd_snf(real_T u0, real_T u1)
{
  real_T q;
  real_T y;
  boolean_T yEq;
  y = u0;
  if (u1 == 0.0) {
    if (u0 == 0.0) {
      y = u1;
    }
  } else if (rtIsNaN(u0) || rtIsNaN(u1) || rtIsInf(u0)) {
    y = (rtNaN);
  } else if (u0 == 0.0) {
    y = 0.0 / u1;
  } else if (rtIsInf(u1)) {
    if ((u1 < 0.0) != (u0 < 0.0)) {
      y = u1;
    }
  } else {
    y = fmod(u0, u1);
    yEq = (y == 0.0);
    if ((!yEq) && (u1 > floor(u1))) {
      q = fabs(u0 / u1);
      yEq = !(fabs(q - floor(q + 0.5)) > DBL_EPSILON * q);
    }

    if (yEq) {
      y = u1 * 0.0;
    } else if ((u0 < 0.0) != (u1 < 0.0)) {
      y += u1;
    }
  }

  return y;
}

real_T rt_roundd_snf(real_T u)
{
  real_T y;
  if (fabs(u) < 4.503599627370496E+15) {
    if (u >= 0.5) {
      y = floor(u + 0.5);
    } else if (u > -0.5) {
      y = u * 0.0;
    } else {
      y = ceil(u - 0.5);
    }
  } else {
    y = u;
  }

  return y;
}

static void project_428_mode_emxInit_char_T(emxArray_char_T_project_428_m_T
  **pEmxArray, int16_T numDimensions)
{
  emxArray_char_T_project_428_m_T *emxArray;
  int16_T i;
  *pEmxArray = (emxArray_char_T_project_428_m_T *)malloc(sizeof
    (emxArray_char_T_project_428_m_T));
  emxArray = *pEmxArray;
  emxArray->data = (char_T *)NULL;
  emxArray->numDimensions = numDimensions;
  emxArray->size = (int16_T *)malloc(sizeof(int16_T) * (uint16_T)numDimensions);
  emxArray->allocatedSize = 0;
  emxArray->canFreeData = true;
  for (i = 0; i < numDimensions; i++) {
    emxArray->size[i] = 0;
  }
}

static void projec_emxEnsureCapacity_char_T(emxArray_char_T_project_428_m_T
  *emxArray, int16_T oldNumel)
{
  int16_T i;
  int16_T newNumel;
  void *newData;
  if (oldNumel < 0) {
    oldNumel = 0;
  }

  newNumel = 1;
  for (i = 0; i < emxArray->numDimensions; i++) {
    newNumel *= emxArray->size[i];
  }

  if (newNumel > emxArray->allocatedSize) {
    i = emxArray->allocatedSize;
    if (i < 16) {
      i = 16;
    }

    while (i < newNumel) {
      if (i > 16383) {
        i = MAX_int16_T;
      } else {
        i <<= 1;
      }
    }

    newData = malloc((uint16_T)i * sizeof(char_T));
    if (emxArray->data != NULL) {
      memcpy(newData, emxArray->data, sizeof(char_T) * (uint16_T)oldNumel);
      if (emxArray->canFreeData) {
        free(emxArray->data);
      }
    }

    emxArray->data = (char_T *)newData;
    emxArray->allocatedSize = i;
    emxArray->canFreeData = true;
  }
}

static void project_428_mode_emxFree_char_T(emxArray_char_T_project_428_m_T
  **pEmxArray)
{
  if (*pEmxArray != (emxArray_char_T_project_428_m_T *)NULL) {
    if (((*pEmxArray)->data != (char_T *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_char_T_project_428_m_T *)NULL;
  }
}

real_T rt_powd_snf(real_T u0, real_T u1)
{
  real_T tmp;
  real_T tmp_0;
  real_T y;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else {
    tmp = fabs(u0);
    tmp_0 = fabs(u1);
    if (rtIsInf(u1)) {
      if (tmp == 1.0) {
        y = 1.0;
      } else if (tmp > 1.0) {
        if (u1 > 0.0) {
          y = (rtInf);
        } else {
          y = 0.0;
        }
      } else if (u1 > 0.0) {
        y = 0.0;
      } else {
        y = (rtInf);
      }
    } else if (tmp_0 == 0.0) {
      y = 1.0;
    } else if (tmp_0 == 1.0) {
      if (u1 > 0.0) {
        y = u0;
      } else {
        y = 1.0 / u0;
      }
    } else if (u1 == 2.0) {
      y = u0 * u0;
    } else if ((u1 == 0.5) && (u0 >= 0.0)) {
      y = sqrt(u0);
    } else if ((u0 < 0.0) && (u1 > floor(u1))) {
      y = (rtNaN);
    } else {
      y = pow(u0, u1);
    }
  }

  return y;
}

/* Function for MATLAB Function: '<Root>/command_parser' */
static real_T project_428_model_parseFloat(const char_T str_data[], real_T
  startIdx, real_T endIdx)
{
  real_T decimal;
  real_T decimalPlace;
  real_T i;
  real_T val;
  int16_T b_sign;
  char_T tmp;
  boolean_T exitg1;
  boolean_T found;
  boolean_T inDecimal;
  val = 0.0;
  b_sign = 1;
  decimal = 0.0;
  decimalPlace = 0.0;
  inDecimal = false;
  found = false;
  i = startIdx;
  exitg1 = false;
  while ((!exitg1) && (i <= endIdx)) {
    tmp = str_data[(int16_T)i - 1];
    if ((tmp == ' ') || (tmp == '\r') || (tmp == '\n')) {
      i++;
    } else {
      exitg1 = true;
    }
  }

  if ((i <= endIdx) && (str_data[(int16_T)i - 1] == '-')) {
    b_sign = -1;
    i++;
  }

  exitg1 = false;
  while ((!exitg1) && (i <= endIdx)) {
    tmp = str_data[(int16_T)i - 1];
    if ((tmp >= '0') && (tmp <= '9')) {
      if (inDecimal) {
        decimalPlace++;
        decimal += ((real_T)tmp - 48.0) / rt_powd_snf(10.0, decimalPlace);
      } else {
        val = ((real_T)tmp - 48.0) + val * 10.0;
      }

      found = true;
      i++;
    } else if (tmp == '.') {
      inDecimal = true;
      i++;
    } else {
      exitg1 = true;
    }
  }

  if (found) {
    val = (val + decimal) * (real_T)b_sign;
  } else {
    val = (rtNaN);
  }

  return val;
}

real_T rt_atan2d_snf(real_T u0, real_T u1)
{
  real_T y;
  int16_T tmp;
  int16_T tmp_0;
  if (rtIsNaN(u0) || rtIsNaN(u1)) {
    y = (rtNaN);
  } else if (rtIsInf(u0) && rtIsInf(u1)) {
    if (u0 > 0.0) {
      tmp = 1;
    } else {
      tmp = -1;
    }

    if (u1 > 0.0) {
      tmp_0 = 1;
    } else {
      tmp_0 = -1;
    }

    y = atan2(tmp, tmp_0);
  } else if (u1 == 0.0) {
    if (u0 > 0.0) {
      y = RT_PI / 2.0;
    } else if (u0 < 0.0) {
      y = -(RT_PI / 2.0);
    } else {
      y = 0.0;
    }
  } else {
    y = atan2(u0, u1);
  }

  return y;
}

/* Model step function for TID0 */
void project_428_model_step0(void)     /* Sample time: [0.0s, 0.0s] */
{
  if (rtmIsMajorTimeStep(project_428_model_M)) {
    /* set solver stop time */
    if (!(project_428_model_M->Timing.clockTick0+1)) {
      rtsiSetSolverStopTime(&project_428_model_M->solverInfo,
                            ((project_428_model_M->Timing.clockTickH0 + 1) *
        project_428_model_M->Timing.stepSize0 * 4294967296.0));
    } else {
      rtsiSetSolverStopTime(&project_428_model_M->solverInfo,
                            ((project_428_model_M->Timing.clockTick0 + 1) *
        project_428_model_M->Timing.stepSize0 +
        project_428_model_M->Timing.clockTickH0 *
        project_428_model_M->Timing.stepSize0 * 4294967296.0));
    }

    {                                  /* Sample time: [0.0s, 0.0s] */
      rate_monotonic_scheduler();
    }
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(project_428_model_M)) {
    project_428_model_M->Timing.t[0] = rtsiGetT(&project_428_model_M->solverInfo);
  }

  {
    emxArray_char_T_project_428_m_T *str;
    real_T rtb_Derivative;
    real_T *lastU;
    int32_T rtb_Encoder_0;
    int32_T validatedHoleFilling_idx_1;
    int32_T validatedHoleFilling_idx_2;
    int32_T validatedHoleFilling_idx_3;
    int32_T validatedHoleFilling_idx_4;
    int16_T i;
    int16_T nbytes;
    uint8_T rtb_AIN1;
    uint8_T rtb_AIN2;
    boolean_T tmp;

    /* MATLABSystem: '<Root>/Encoder' */
    if (project_428_model_DW.obj_j.TunablePropsChanged) {
      project_428_model_DW.obj_j.TunablePropsChanged = false;
    }

    MW_EncoderRead(project_428_model_DW.obj_j.Index, &rtb_Encoder_0);

    /* Gain: '<Root>/Gain2' incorporates:
     *  DataTypeConversion: '<Root>/Data Type Conversion1'
     *  Gain: '<Root>/Gain'
     *  Gain: '<Root>/Gain1'
     *  MATLABSystem: '<Root>/Encoder'
     */
    project_428_model_B.Gain2 = project_428_model_P.Gain_Gain * (real_T)
      rtb_Encoder_0 * project_428_model_P.Gain1_Gain *
      project_428_model_P.Gain2_Gain;

    /* RateTransition: '<Root>/RT3' incorporates:
     *  RateTransition: '<Root>/RT1'
     *  RateTransition: '<Root>/RT2'
     *  RateTransition: '<Root>/RT4'
     */
    tmp = rtmIsMajorTimeStep(project_428_model_M);
    if (tmp && project_428_model_M->Timing.RateInteraction.TID1_2) {
      /* RateTransition: '<Root>/RT3' */
      project_428_model_B.RT3 = project_428_model_DW.RT3_Buffer0;

      /* RateTransition: '<Root>/RT4' */
      project_428_model_B.RT4 = project_428_model_DW.RT4_Buffer0;

      /* RateTransition: '<Root>/RT5' */
      project_428_model_B.RT5 = project_428_model_DW.RT5_Buffer0;
    }

    /* End of RateTransition: '<Root>/RT3' */

    /* Sum: '<Root>/Sum' */
    project_428_model_B.Sum = project_428_model_B.RT3 -
      project_428_model_B.Gain2;

    /* MATLAB Function: '<Root>/data_packer' incorporates:
     *  Constant: '<Root>/Constant1'
     *  Math: '<Root>/Mod'
     */
    rtb_Derivative = rt_roundd_snf(rt_modd_snf(project_428_model_B.Gain2,
      project_428_model_P.Constant1_Value) * 10.0);
    if (rtb_Derivative < 2.147483648E+9) {
      if (rtb_Derivative >= -2.147483648E+9) {
        rtb_Encoder_0 = (int32_T)rtb_Derivative;
      } else {
        rtb_Encoder_0 = MIN_int32_T;
      }
    } else {
      rtb_Encoder_0 = MAX_int32_T;
    }

    rtb_Derivative = rt_roundd_snf(project_428_model_B.Sum * 10.0);
    if (rtb_Derivative < 2.147483648E+9) {
      if (rtb_Derivative >= -2.147483648E+9) {
        validatedHoleFilling_idx_1 = (int32_T)rtb_Derivative;
      } else {
        validatedHoleFilling_idx_1 = MIN_int32_T;
      }
    } else {
      validatedHoleFilling_idx_1 = MAX_int32_T;
    }

    rtb_Derivative = rt_roundd_snf(project_428_model_B.RT4 * 10.0);
    if (rtb_Derivative < 2.147483648E+9) {
      if (rtb_Derivative >= -2.147483648E+9) {
        validatedHoleFilling_idx_2 = (int32_T)rtb_Derivative;
      } else {
        validatedHoleFilling_idx_2 = MIN_int32_T;
      }
    } else {
      validatedHoleFilling_idx_2 = MAX_int32_T;
    }

    rtb_Derivative = rt_roundd_snf(project_428_model_B.RT5 * 10.0);
    if (rtb_Derivative < 2.147483648E+9) {
      if (rtb_Derivative >= -2.147483648E+9) {
        validatedHoleFilling_idx_3 = (int32_T)rtb_Derivative;
      } else {
        validatedHoleFilling_idx_3 = MIN_int32_T;
      }
    } else {
      validatedHoleFilling_idx_3 = MAX_int32_T;
    }

    rtb_Derivative = rt_roundd_snf(project_428_model_B.Gain2 * 10.0);
    if (rtb_Derivative < 2.147483648E+9) {
      if (rtb_Derivative >= -2.147483648E+9) {
        validatedHoleFilling_idx_4 = (int32_T)rtb_Derivative;
      } else {
        validatedHoleFilling_idx_4 = MIN_int32_T;
      }
    } else {
      validatedHoleFilling_idx_4 = MAX_int32_T;
    }

    nbytes = snprintf(NULL, 0, "%ld,%ld,%ld,%ld,%ld\n", rtb_Encoder_0,
                      validatedHoleFilling_idx_1, validatedHoleFilling_idx_2,
                      validatedHoleFilling_idx_3, validatedHoleFilling_idx_4);
    project_428_mode_emxInit_char_T(&str, 2);

    /* MATLAB Function: '<Root>/data_packer' */
    i = str->size[0] * str->size[1];
    str->size[0] = 1;
    str->size[1] = nbytes + 1;
    projec_emxEnsureCapacity_char_T(str, i);
    snprintf(&str->data[0], (size_t)(nbytes + 1), "%ld,%ld,%ld,%ld,%ld\n",
             rtb_Encoder_0, validatedHoleFilling_idx_1,
             validatedHoleFilling_idx_2, validatedHoleFilling_idx_3,
             validatedHoleFilling_idx_4);

    /* MATLABSystem: '<Root>/Serial Transmit' incorporates:
     *  MATLAB Function: '<Root>/data_packer'
     */
    memset(&project_428_model_B.dataIn[0], 0, sizeof(uint8_T) << 6U);

    /* MATLAB Function: '<Root>/data_packer' incorporates:
     *  MATLABSystem: '<Root>/Serial Transmit'
     */
    if (nbytes < 1) {
      nbytes = 0;
    }

    if (nbytes > 64) {
      nbytes = 64;
    }

    for (i = 0; i < nbytes; i++) {
      project_428_model_B.dataIn[i] = (uint8_T)str->data[i];
    }

    project_428_mode_emxFree_char_T(&str);

    /* MATLAB Function: '<Root>/data_packer' incorporates:
     *  MATLABSystem: '<Root>/Serial Transmit'
     */
    if ((64 - nbytes) - 1 >= 0) {
      memset(&project_428_model_B.dataIn[nbytes], 32, (uint16_T)(64 - nbytes) *
             sizeof(uint8_T));
    }

    /* MATLABSystem: '<Root>/Serial Transmit' */
    MW_Serial_write(project_428_model_DW.obj.port, &project_428_model_B.dataIn[0],
                    64.0, project_428_model_DW.obj.dataSizeInBytes,
                    project_428_model_DW.obj.sendModeEnum,
                    project_428_model_DW.obj.dataType,
                    project_428_model_DW.obj.sendFormatEnum, 2.0, '\x00', NULL,
                    0.0, NULL, 0.0);

    /* RateTransition: '<Root>/RT1' incorporates:
     *  RateTransition: '<Root>/RT'
     */
    if (tmp && project_428_model_M->Timing.RateInteraction.TID1_2) {
      /* RateTransition: '<Root>/RT1' */
      project_428_model_B.RT1 = project_428_model_DW.RT1_Buffer0;

      /* RateTransition: '<Root>/RT' */
      project_428_model_B.RT_k = project_428_model_DW.RT_Buffer0;
    }

    /* Product: '<Root>/Product' */
    project_428_model_B.Product = project_428_model_B.RT_k *
      project_428_model_B.Sum;

    /* Derivative: '<Root>/Derivative' */
    rtb_Derivative = project_428_model_M->Timing.t[0];
    if ((project_428_model_DW.TimeStampA >= rtb_Derivative) &&
        (project_428_model_DW.TimeStampB >= rtb_Derivative)) {
      rtb_Derivative = 0.0;
    } else {
      project_428_model_B.Gain2 = project_428_model_DW.TimeStampA;
      lastU = &project_428_model_DW.LastUAtTimeA;
      if (project_428_model_DW.TimeStampA < project_428_model_DW.TimeStampB) {
        if (project_428_model_DW.TimeStampB < rtb_Derivative) {
          project_428_model_B.Gain2 = project_428_model_DW.TimeStampB;
          lastU = &project_428_model_DW.LastUAtTimeB;
        }
      } else if (project_428_model_DW.TimeStampA >= rtb_Derivative) {
        project_428_model_B.Gain2 = project_428_model_DW.TimeStampB;
        lastU = &project_428_model_DW.LastUAtTimeB;
      }

      rtb_Derivative = (project_428_model_B.Product - *lastU) / (rtb_Derivative
        - project_428_model_B.Gain2);
    }

    /* End of Derivative: '<Root>/Derivative' */

    /* Sum: '<Root>/Sum1' incorporates:
     *  Integrator: '<Root>/Integrator'
     *  Product: '<Root>/Product2'
     */
    rtb_Derivative += project_428_model_B.RT1 * project_428_model_B.Sum +
      project_428_model_X.Integrator_CSTATE;

    /* MATLAB Function: '<Root>/a4950_driver' */
    if (rtb_Derivative > 0.0) {
      rtb_Derivative = rt_roundd_snf(rtb_Derivative);
      if (rtb_Derivative < 256.0) {
        rtb_AIN1 = (uint8_T)rtb_Derivative;
      } else {
        rtb_AIN1 = MAX_uint8_T;
      }

      rtb_AIN2 = 0U;
    } else {
      rtb_AIN1 = 0U;
      rtb_Derivative = rt_roundd_snf(fabs(rtb_Derivative));
      if (rtb_Derivative < 256.0) {
        rtb_AIN2 = (uint8_T)rtb_Derivative;
      } else {
        rtb_AIN2 = MAX_uint8_T;
      }
    }

    /* End of MATLAB Function: '<Root>/a4950_driver' */

    /* MATLABSystem: '<Root>/PWM' */
    project_428_model_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_GetHandle(5UL);
    MW_PWM_SetDutyCycle(project_428_model_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE,
                        (real_T)rtb_AIN1);

    /* MATLABSystem: '<Root>/PWM1' */
    project_428_model_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_GetHandle
      (6UL);
    MW_PWM_SetDutyCycle(project_428_model_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE,
                        (real_T)rtb_AIN2);

    /* RateTransition: '<Root>/RT2' */
    if (tmp && project_428_model_M->Timing.RateInteraction.TID1_2) {
      /* RateTransition: '<Root>/RT2' */
      project_428_model_B.RT2 = project_428_model_DW.RT2_Buffer0;
    }

    /* Product: '<Root>/Product1' */
    project_428_model_B.Product1 = project_428_model_B.RT2 *
      project_428_model_B.Sum;
  }

  if (rtmIsMajorTimeStep(project_428_model_M)) {
    real_T *lastU;

    /* Update for Derivative: '<Root>/Derivative' */
    if (project_428_model_DW.TimeStampA == (rtInf)) {
      project_428_model_DW.TimeStampA = project_428_model_M->Timing.t[0];
      lastU = &project_428_model_DW.LastUAtTimeA;
    } else if (project_428_model_DW.TimeStampB == (rtInf)) {
      project_428_model_DW.TimeStampB = project_428_model_M->Timing.t[0];
      lastU = &project_428_model_DW.LastUAtTimeB;
    } else if (project_428_model_DW.TimeStampA < project_428_model_DW.TimeStampB)
    {
      project_428_model_DW.TimeStampA = project_428_model_M->Timing.t[0];
      lastU = &project_428_model_DW.LastUAtTimeA;
    } else {
      project_428_model_DW.TimeStampB = project_428_model_M->Timing.t[0];
      lastU = &project_428_model_DW.LastUAtTimeB;
    }

    *lastU = project_428_model_B.Product;

    /* End of Update for Derivative: '<Root>/Derivative' */
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(project_428_model_M)) {
    rt_ertODEUpdateContinuousStates(&project_428_model_M->solverInfo);

    /* Update absolute time */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick0 and the high bits
     * Timing.clockTickH0. When the low bit overflows to 0, the high bits increment.
     */
    if (!(++project_428_model_M->Timing.clockTick0)) {
      ++project_428_model_M->Timing.clockTickH0;
    }

    project_428_model_M->Timing.t[0] = rtsiGetSolverStopTime
      (&project_428_model_M->solverInfo);

    /* Update absolute time */
    /* The "clockTick1" counts the number of times the code of this task has
     * been executed. The resolution of this integer timer is 0.05, which is the step size
     * of the task. Size of "clockTick1" ensures timer will not overflow during the
     * application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick1 and the high bits
     * Timing.clockTickH1. When the low bit overflows to 0, the high bits increment.
     */
    project_428_model_M->Timing.clockTick1++;
    if (!project_428_model_M->Timing.clockTick1) {
      project_428_model_M->Timing.clockTickH1++;
    }
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void project_428_model_derivatives(void)
{
  XDot_project_428_model_T *_rtXdot;
  _rtXdot = ((XDot_project_428_model_T *) project_428_model_M->derivs);

  /* Derivatives for Integrator: '<Root>/Integrator' */
  _rtXdot->Integrator_CSTATE = project_428_model_B.Product1;
}

/* Model step function for TID2 */
void project_428_model_step2(void)     /* Sample time: [0.1s, 0.0s] */
{
  real_T B;
  int16_T idx1;
  int16_T idx2;
  int16_T k;
  int16_T len;
  uint8_T b_status;
  uint8_T varargin_6;
  boolean_T exitg1;

  /* MATLABSystem: '<Root>/Serial Receive' */
  varargin_6 = 10U;
  MW_Serial_readVariableLength(0, 64U,
    &project_428_model_B.rtb_SerialReceive_o1_m[0], &b_status, &varargin_6, 1.0,
    NULL, 0.0, 0U, 1);

  /* MATLAB Function: '<Root>/command_parser' incorporates:
   *  MATLABSystem: '<Root>/Serial Receive'
   * */
  if (b_status > 0) {
    if (b_status <= 64) {
      len = b_status;
    } else {
      len = 64;
    }

    for (idx1 = 0; idx1 < len; idx1++) {
      project_428_model_B.str_data[idx1] = (int8_T)
        project_428_model_B.rtb_SerialReceive_o1_m[idx1];
    }

    if ((len >= 9) && (project_428_model_B.str_data[0] == 'C') &&
        (project_428_model_B.str_data[4] == 'S') &&
        (project_428_model_B.str_data[5] == 'T') &&
        (project_428_model_B.str_data[6] == 'A')) {
    } else if ((len >= 8) && (project_428_model_B.str_data[0] == 'C') &&
               (project_428_model_B.str_data[4] == 'S') &&
               (project_428_model_B.str_data[5] == 'T') &&
               (project_428_model_B.str_data[6] == 'O')) {
      project_428_model_DW.target_mem = 0.0;
    } else if ((len >= 13) && (project_428_model_B.str_data[0] == 'M') &&
               (project_428_model_B.str_data[1] == 'O') &&
               (project_428_model_B.str_data[5] == 'T') &&
               (project_428_model_B.str_data[6] == 'A')) {
      project_428_model_B.iv = project_428_model_parseFloat
        (project_428_model_B.str_data, 13.0, (real_T)len);
      if (!rtIsNaN(project_428_model_B.iv)) {
        project_428_model_DW.target_mem = project_428_model_B.iv;
      }
    } else if ((len >= 14) && (project_428_model_B.str_data[0] == 'O') &&
               (project_428_model_B.str_data[1] == 'U') &&
               (project_428_model_B.str_data[6] == 'T') &&
               (project_428_model_B.str_data[7] == 'A')) {
      project_428_model_B.iv = project_428_model_parseFloat
        (project_428_model_B.str_data, 14.0, (real_T)len);
      if (!rtIsNaN(project_428_model_B.iv)) {
        project_428_model_DW.target_mem = project_428_model_B.iv;
      }
    } else if ((len >= 8) && (project_428_model_B.str_data[0] == 'P') &&
               (project_428_model_B.str_data[1] == 'I') &&
               (project_428_model_B.str_data[2] == 'D') &&
               (project_428_model_B.str_data[3] == ':')) {
      idx1 = 0;
      idx2 = 0;
      k = 5;
      exitg1 = false;
      while ((!exitg1) && (k - 5 <= len - 5)) {
        if (project_428_model_B.str_data[k - 1] == ',') {
          if (idx1 == 0) {
            idx1 = k;
            k++;
          } else {
            idx2 = k;
            exitg1 = true;
          }
        } else {
          k++;
        }
      }

      if ((idx1 > 0) && (idx2 > 0) && (idx2 < len)) {
        project_428_model_B.pv = project_428_model_parseFloat
          (project_428_model_B.str_data, 5.0, (real_T)idx1 - 1.0);
        project_428_model_B.iv = project_428_model_parseFloat
          (project_428_model_B.str_data, (real_T)idx1 + 1.0, (real_T)idx2 - 1.0);
        project_428_model_B.dv = project_428_model_parseFloat
          (project_428_model_B.str_data, (real_T)idx2 + 1.0, (real_T)len);
        if (!rtIsNaN(project_428_model_B.pv)) {
          project_428_model_DW.p_mem = project_428_model_B.pv;
        }

        if (!rtIsNaN(project_428_model_B.iv)) {
          project_428_model_DW.i_mem = project_428_model_B.iv;
        }

        if (!rtIsNaN(project_428_model_B.dv)) {
          project_428_model_DW.d_mem = project_428_model_B.dv;
        }
      }
    }
  }

  /* MATLAB Function: '<Root>/fourbar_solver' incorporates:
   *  MATLAB Function: '<Root>/command_parser'
   */
  project_428_model_B.pv = 0.017453292519943295 *
    project_428_model_DW.target_mem;
  project_428_model_B.iv = cos(project_428_model_B.pv);
  project_428_model_B.dv = (160.0 * project_428_model_B.iv + 220.0) * -120.0;
  B = -19200.0 * sin(project_428_model_B.pv);
  project_428_model_B.pv = rt_atan2d_snf(B, project_428_model_B.dv);
  project_428_model_B.iv = -(70400.0 * project_428_model_B.iv + 45200.0) / sqrt
    (project_428_model_B.dv * project_428_model_B.dv + B * B);
  if (fabs(project_428_model_B.iv) > 1.0) {
    project_428_model_B.iv = 0.0;
    project_428_model_B.pv = 0.0;
  } else {
    project_428_model_B.dv = acos(project_428_model_B.iv);
    project_428_model_B.iv = (project_428_model_B.pv + project_428_model_B.dv) *
      57.295779513082323;
    if (rtIsNaN(project_428_model_B.iv) || rtIsInf(project_428_model_B.iv)) {
      project_428_model_B.iv = (rtNaN);
    } else {
      project_428_model_B.iv = fmod(project_428_model_B.iv, 360.0);
      if (project_428_model_B.iv == 0.0) {
        project_428_model_B.iv = 0.0;
      } else if (project_428_model_B.iv < 0.0) {
        project_428_model_B.iv += 360.0;
      }
    }

    project_428_model_B.pv = (project_428_model_B.pv - project_428_model_B.dv) *
      57.295779513082323;
    if (rtIsNaN(project_428_model_B.pv) || rtIsInf(project_428_model_B.pv)) {
      project_428_model_B.pv = (rtNaN);
    } else {
      project_428_model_B.pv = fmod(project_428_model_B.pv, 360.0);
      if (project_428_model_B.pv == 0.0) {
        project_428_model_B.pv = 0.0;
      } else if (project_428_model_B.pv < 0.0) {
        project_428_model_B.pv += 360.0;
      }
    }
  }

  /* End of MATLAB Function: '<Root>/fourbar_solver' */

  /* RateTransition: '<Root>/RT4' */
  project_428_model_DW.RT4_Buffer0 = project_428_model_B.iv;

  /* RateTransition: '<Root>/RT5' */
  project_428_model_DW.RT5_Buffer0 = project_428_model_B.pv;

  /* ManualSwitch: '<Root>/Manual Switch' */
  if (project_428_model_P.ManualSwitch_CurrentSetting == 1) {
    project_428_model_B.pv = project_428_model_B.iv;
  }

  /* End of ManualSwitch: '<Root>/Manual Switch' */

  /* RateTransition: '<Root>/RT3' */
  project_428_model_DW.RT3_Buffer0 = project_428_model_B.pv;

  /* RateTransition: '<Root>/RT' */
  project_428_model_DW.RT_Buffer0 = project_428_model_DW.d_mem;

  /* RateTransition: '<Root>/RT1' */
  project_428_model_DW.RT1_Buffer0 = project_428_model_DW.p_mem;

  /* RateTransition: '<Root>/RT2' */
  project_428_model_DW.RT2_Buffer0 = project_428_model_DW.i_mem;
}

/* Model initialize function */
void project_428_model_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize real-time model */
  (void) memset((void *)project_428_model_M, 0,
                sizeof(RT_MODEL_project_428_model_T));

  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&project_428_model_M->solverInfo,
                          &project_428_model_M->Timing.simTimeStep);
    rtsiSetTPtr(&project_428_model_M->solverInfo, &rtmGetTPtr
                (project_428_model_M));
    rtsiSetStepSizePtr(&project_428_model_M->solverInfo,
                       &project_428_model_M->Timing.stepSize0);
    rtsiSetdXPtr(&project_428_model_M->solverInfo, &project_428_model_M->derivs);
    rtsiSetContStatesPtr(&project_428_model_M->solverInfo, (real_T **)
                         &project_428_model_M->contStates);
    rtsiSetNumContStatesPtr(&project_428_model_M->solverInfo,
      &project_428_model_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&project_428_model_M->solverInfo,
      &project_428_model_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&project_428_model_M->solverInfo,
      &project_428_model_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&project_428_model_M->solverInfo,
      &project_428_model_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&project_428_model_M->solverInfo, (boolean_T**)
      &project_428_model_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&project_428_model_M->solverInfo, (&rtmGetErrorStatus
      (project_428_model_M)));
    rtsiSetRTModelPtr(&project_428_model_M->solverInfo, project_428_model_M);
  }

  rtsiSetSimTimeStep(&project_428_model_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&project_428_model_M->solverInfo, false);
  rtsiSetIsContModeFrozen(&project_428_model_M->solverInfo, false);
  project_428_model_M->intgData.y = project_428_model_M->odeY;
  project_428_model_M->intgData.f[0] = project_428_model_M->odeF[0];
  project_428_model_M->intgData.f[1] = project_428_model_M->odeF[1];
  project_428_model_M->intgData.f[2] = project_428_model_M->odeF[2];
  project_428_model_M->contStates = ((X_project_428_model_T *)
    &project_428_model_X);
  project_428_model_M->contStateDisabled = ((XDis_project_428_model_T *)
    &project_428_model_XDis);
  project_428_model_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&project_428_model_M->solverInfo, (void *)
                    &project_428_model_M->intgData);
  rtsiSetSolverName(&project_428_model_M->solverInfo,"ode3");
  rtmSetTPtr(project_428_model_M, &project_428_model_M->Timing.tArray[0]);
  project_428_model_M->Timing.stepSize0 = 0.05;

  /* block I/O */
  (void) memset(((void *) &project_428_model_B), 0,
                sizeof(B_project_428_model_T));

  /* states (continuous) */
  {
    (void) memset((void *)&project_428_model_X, 0,
                  sizeof(X_project_428_model_T));
  }

  /* disabled states */
  {
    (void) memset((void *)&project_428_model_XDis, 0,
                  sizeof(XDis_project_428_model_T));
  }

  /* states (dwork) */
  (void) memset((void *)&project_428_model_DW, 0,
                sizeof(DW_project_428_model_T));

  /* Start for MATLABSystem: '<Root>/Encoder' */
  project_428_model_DW.obj_j.Index = 0U;
  project_428_model_DW.obj_j.matlabCodegenIsDeleted = false;
  project_428_model_DW.objisempty_a = true;
  project_428_model_DW.obj_j.isSetupComplete = false;
  project_428_model_DW.obj_j.isInitialized = 1L;
  MW_EncoderSetup(2UL, 3UL, &project_428_model_DW.obj_j.Index);
  project_428_model_DW.obj_j.isSetupComplete = true;
  project_428_model_DW.obj_j.TunablePropsChanged = false;

  /* Start for RateTransition: '<Root>/RT3' */
  project_428_model_B.RT3 = project_428_model_P.RT3_InitialCondition;

  /* Start for RateTransition: '<Root>/RT4' */
  project_428_model_B.RT4 = project_428_model_P.RT4_InitialCondition;

  /* Start for RateTransition: '<Root>/RT5' */
  project_428_model_B.RT5 = project_428_model_P.RT5_InitialCondition;

  /* Start for MATLABSystem: '<Root>/Serial Transmit' */
  project_428_model_DW.obj.matlabCodegenIsDeleted = false;
  project_428_model_DW.objisempty = true;
  project_428_model_DW.obj.isInitialized = 1L;
  project_428_model_DW.obj.port = 0.0;
  project_428_model_DW.obj.dataSizeInBytes = 1.0;
  project_428_model_DW.obj.dataType = 0.0;
  project_428_model_DW.obj.sendModeEnum = 0.0;
  project_428_model_DW.obj.sendFormatEnum = 0.0;
  MW_SCI_Open(0);
  project_428_model_DW.obj.isSetupComplete = true;

  /* Start for RateTransition: '<Root>/RT1' */
  project_428_model_B.RT1 = project_428_model_P.RT1_InitialCondition;

  /* Start for RateTransition: '<Root>/RT' */
  project_428_model_B.RT_k = project_428_model_P.RT_InitialCondition;

  /* Start for MATLABSystem: '<Root>/PWM' */
  project_428_model_DW.obj_n.matlabCodegenIsDeleted = false;
  project_428_model_DW.objisempty_h = true;
  project_428_model_DW.obj_n.isInitialized = 1L;
  project_428_model_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_Open(5UL, 0.0,
    0.0);
  project_428_model_DW.obj_n.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/PWM1' */
  project_428_model_DW.obj_jy.matlabCodegenIsDeleted = false;
  project_428_model_DW.objisempty_p = true;
  project_428_model_DW.obj_jy.isInitialized = 1L;
  project_428_model_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_Open(6UL, 0.0,
    0.0);
  project_428_model_DW.obj_jy.isSetupComplete = true;

  /* Start for RateTransition: '<Root>/RT2' */
  project_428_model_B.RT2 = project_428_model_P.RT2_InitialCondition;

  /* Start for MATLABSystem: '<Root>/Serial Receive' */
  project_428_model_DW.obj_k.matlabCodegenIsDeleted = false;
  project_428_model_DW.objisempty_l = true;
  project_428_model_DW.obj_k.isInitialized = 1L;
  MW_SCI_Open(0);
  project_428_model_DW.obj_k.isSetupComplete = true;

  /* InitializeConditions for RateTransition: '<Root>/RT3' */
  project_428_model_DW.RT3_Buffer0 = project_428_model_P.RT3_InitialCondition;

  /* InitializeConditions for RateTransition: '<Root>/RT4' */
  project_428_model_DW.RT4_Buffer0 = project_428_model_P.RT4_InitialCondition;

  /* InitializeConditions for RateTransition: '<Root>/RT5' */
  project_428_model_DW.RT5_Buffer0 = project_428_model_P.RT5_InitialCondition;

  /* InitializeConditions for RateTransition: '<Root>/RT1' */
  project_428_model_DW.RT1_Buffer0 = project_428_model_P.RT1_InitialCondition;

  /* InitializeConditions for Integrator: '<Root>/Integrator' */
  project_428_model_X.Integrator_CSTATE = project_428_model_P.Integrator_IC;

  /* InitializeConditions for RateTransition: '<Root>/RT' */
  project_428_model_DW.RT_Buffer0 = project_428_model_P.RT_InitialCondition;

  /* InitializeConditions for Derivative: '<Root>/Derivative' */
  project_428_model_DW.TimeStampA = (rtInf);
  project_428_model_DW.TimeStampB = (rtInf);

  /* InitializeConditions for RateTransition: '<Root>/RT2' */
  project_428_model_DW.RT2_Buffer0 = project_428_model_P.RT2_InitialCondition;

  /* SystemInitialize for MATLAB Function: '<Root>/command_parser' */
  project_428_model_DW.target_mem = 120.0;
  project_428_model_DW.p_mem = 0.6;
  project_428_model_DW.i_mem = 0.1;
  project_428_model_DW.d_mem = 0.01;

  /* InitializeConditions for MATLABSystem: '<Root>/Encoder' */
  MW_EncoderReset(project_428_model_DW.obj_j.Index);
}

/* Model terminate function */
void project_428_model_terminate(void)
{
  /* Terminate for MATLABSystem: '<Root>/Encoder' */
  if (!project_428_model_DW.obj_j.matlabCodegenIsDeleted) {
    project_428_model_DW.obj_j.matlabCodegenIsDeleted = true;
    if ((project_428_model_DW.obj_j.isInitialized == 1L) &&
        project_428_model_DW.obj_j.isSetupComplete) {
      MW_EncoderRelease();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Encoder' */

  /* Terminate for MATLABSystem: '<Root>/Serial Transmit' */
  if (!project_428_model_DW.obj.matlabCodegenIsDeleted) {
    project_428_model_DW.obj.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<Root>/Serial Transmit' */

  /* Terminate for MATLABSystem: '<Root>/PWM' */
  if (!project_428_model_DW.obj_n.matlabCodegenIsDeleted) {
    project_428_model_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((project_428_model_DW.obj_n.isInitialized == 1L) &&
        project_428_model_DW.obj_n.isSetupComplete) {
      project_428_model_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_GetHandle
        (5UL);
      MW_PWM_SetDutyCycle(project_428_model_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE,
                          0.0);
      project_428_model_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_GetHandle
        (5UL);
      MW_PWM_Close(project_428_model_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/PWM' */

  /* Terminate for MATLABSystem: '<Root>/PWM1' */
  if (!project_428_model_DW.obj_jy.matlabCodegenIsDeleted) {
    project_428_model_DW.obj_jy.matlabCodegenIsDeleted = true;
    if ((project_428_model_DW.obj_jy.isInitialized == 1L) &&
        project_428_model_DW.obj_jy.isSetupComplete) {
      project_428_model_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_GetHandle
        (6UL);
      MW_PWM_SetDutyCycle(project_428_model_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE,
                          0.0);
      project_428_model_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_GetHandle
        (6UL);
      MW_PWM_Close(project_428_model_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/PWM1' */

  /* Terminate for MATLABSystem: '<Root>/Serial Receive' */
  if (!project_428_model_DW.obj_k.matlabCodegenIsDeleted) {
    project_428_model_DW.obj_k.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<Root>/Serial Receive' */
}
