/*
 * Simulink_PID_Controller.c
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

#include "Simulink_PID_Controller.h"
#include "rtwtypes.h"
#include "Simulink_PID_Controller_types.h"
#include "Simulink_PID_Controller_private.h"
#include <string.h>
#include <math.h>
#include <stddef.h>
#include "rt_nonfinite.h"
#include <stdlib.h>
#include <float.h>
#include "rt_defines.h"

/* Block signals (default storage) */
B_Simulink_PID_Controller_T Simulink_PID_Controller_B;

/* Continuous states */
X_Simulink_PID_Controller_T Simulink_PID_Controller_X;

/* Disabled State Vector */
XDis_Simulink_PID_Controller_T Simulink_PID_Controller_XDis;

/* Block states (default storage) */
DW_Simulink_PID_Controller_T Simulink_PID_Controller_DW;

/* Real-time model */
static RT_MODEL_Simulink_PID_Control_T Simulink_PID_Controller_M_;
RT_MODEL_Simulink_PID_Control_T *const Simulink_PID_Controller_M =
  &Simulink_PID_Controller_M_;

/* Forward declaration for local functions */
static void Simulink_PID_Con_emxInit_char_T(emxArray_char_T_Simulink_PID__T
  **pEmxArray, int16_T numDimensions);
static void Simuli_emxEnsureCapacity_char_T(emxArray_char_T_Simulink_PID__T
  *emxArray, int16_T oldNumel);
static void Simulink_PID_Con_emxFree_char_T(emxArray_char_T_Simulink_PID__T
  **pEmxArray);
static real_T Simulink_PID_Control_parseFloat(const char_T str_data[], real_T
  startIdx, real_T len);
static void Simulink_PID_Cont_readNextFloat(const char_T str_data[], real_T
  startIdx, real_T len, real_T *val, real_T *nextIdx);
static void rate_monotonic_scheduler(void);

/*
 * Set which subrates need to run this base step (base rate always runs).
 * This function must be called prior to calling the model step function
 * in order to remember which rates need to run this base step.  The
 * buffering of events allows for overlapping preemption.
 */
void Simulink_PID_Controller_SetEventsForThisBaseStep(boolean_T *eventFlags)
{
  /* Task runs when its counter is zero, computed via rtmStepTask macro */
  eventFlags[2] = ((boolean_T)rtmStepTask(Simulink_PID_Controller_M, 2));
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
  if (Simulink_PID_Controller_M->Timing.TaskCounters.TID[1] == 0) {
    Simulink_PID_Controller_M->Timing.RateInteraction.TID1_2 =
      (Simulink_PID_Controller_M->Timing.TaskCounters.TID[2] == 0);
  }

  /* Compute which subrates run during the next base time step.  Subrates
   * are an integer multiple of the base rate counter.  Therefore, the subtask
   * counter is reset when it reaches its limit (zero means run).
   */
  (Simulink_PID_Controller_M->Timing.TaskCounters.TID[2])++;
  if ((Simulink_PID_Controller_M->Timing.TaskCounters.TID[2]) > 1) {/* Sample time: [0.1s, 0.0s] */
    Simulink_PID_Controller_M->Timing.TaskCounters.TID[2] = 0;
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
  Simulink_PID_Controller_derivatives();

  /* f(:,2) = feval(odefile, t + hA(1), y + f*hB(:,1), args(:)(*)); */
  hB[0] = h * rt_ODE3_B[0][0];
  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[0]);
  rtsiSetdX(si, f1);
  Simulink_PID_Controller_step0();
  Simulink_PID_Controller_derivatives();

  /* f(:,3) = feval(odefile, t + hA(2), y + f*hB(:,2), args(:)(*)); */
  for (i = 0; i <= 1; i++) {
    hB[i] = h * rt_ODE3_B[1][i];
  }

  for (i = 0; i < nXc; i++) {
    x[i] = y[i] + (f0[i]*hB[0] + f1[i]*hB[1]);
  }

  rtsiSetT(si, t + h*rt_ODE3_A[1]);
  rtsiSetdX(si, f2);
  Simulink_PID_Controller_step0();
  Simulink_PID_Controller_derivatives();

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

static void Simulink_PID_Con_emxInit_char_T(emxArray_char_T_Simulink_PID__T
  **pEmxArray, int16_T numDimensions)
{
  emxArray_char_T_Simulink_PID__T *emxArray;
  int16_T i;
  *pEmxArray = (emxArray_char_T_Simulink_PID__T *)malloc(sizeof
    (emxArray_char_T_Simulink_PID__T));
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

static void Simuli_emxEnsureCapacity_char_T(emxArray_char_T_Simulink_PID__T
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

static void Simulink_PID_Con_emxFree_char_T(emxArray_char_T_Simulink_PID__T
  **pEmxArray)
{
  if (*pEmxArray != (emxArray_char_T_Simulink_PID__T *)NULL) {
    if (((*pEmxArray)->data != (char_T *)NULL) && (*pEmxArray)->canFreeData) {
      free((*pEmxArray)->data);
    }

    free((*pEmxArray)->size);
    free(*pEmxArray);
    *pEmxArray = (emxArray_char_T_Simulink_PID__T *)NULL;
  }
}

/* Function for MATLAB Function: '<Root>/command_parser' */
static real_T Simulink_PID_Control_parseFloat(const char_T str_data[], real_T
  startIdx, real_T len)
{
  real_T fact;
  real_T val;
  int16_T b;
  int16_T b_k;
  char_T tmp;
  boolean_T exitg1;
  boolean_T hasVal;
  boolean_T isFrac;
  boolean_T isNeg;
  val = 0.0;
  fact = 1.0;
  isNeg = false;
  isFrac = false;
  hasVal = false;
  b = (int16_T)((1.0 - startIdx) + len);
  b_k = 0;
  exitg1 = false;
  while ((!exitg1) && (b_k <= b - 1)) {
    tmp = str_data[(int16_T)(startIdx + (real_T)b_k) - 1];
    if (tmp == '-') {
      isNeg = true;
      b_k++;
    } else if (tmp == '.') {
      isFrac = true;
      b_k++;
    } else if ((tmp >= '0') && (tmp <= '9')) {
      hasVal = true;
      if (isFrac) {
        fact *= 10.0;
        val += ((real_T)tmp - 48.0) / fact;
      } else {
        val = ((real_T)tmp - 48.0) + val * 10.0;
      }

      b_k++;
    } else {
      exitg1 = true;
    }
  }

  if (!hasVal) {
    val = (rtNaN);
  } else if (isNeg) {
    val = -val;
  }

  return val;
}

/* Function for MATLAB Function: '<Root>/command_parser' */
static void Simulink_PID_Cont_readNextFloat(const char_T str_data[], real_T
  startIdx, real_T len, real_T *val, real_T *nextIdx)
{
  real_T fact;
  real_T v;
  int16_T b;
  int16_T b_k;
  char_T tmp;
  boolean_T exitg1;
  boolean_T hasVal;
  boolean_T isFrac;
  boolean_T isNeg;
  *val = (rtNaN);
  *nextIdx = startIdx;
  if (!(startIdx > len)) {
    v = 0.0;
    fact = 1.0;
    isNeg = false;
    isFrac = false;
    hasVal = false;
    b = (int16_T)((1.0 - startIdx) + len);
    b_k = 0;
    exitg1 = false;
    while ((!exitg1) && (b_k <= b - 1)) {
      *nextIdx = startIdx + (real_T)b_k;
      tmp = str_data[(int16_T)*nextIdx - 1];
      if (tmp == ',') {
        exitg1 = true;
      } else {
        if (tmp == '-') {
          isNeg = true;
        } else if (tmp == '.') {
          isFrac = true;
        } else if ((tmp >= '0') && (tmp <= '9')) {
          hasVal = true;
          if (isFrac) {
            fact *= 10.0;
            v += ((real_T)tmp - 48.0) / fact;
          } else {
            v = ((real_T)tmp - 48.0) + v * 10.0;
          }
        }

        (*nextIdx)++;
        b_k++;
      }
    }

    if (hasVal) {
      if (isNeg) {
        v = -v;
      }

      *val = v;
    }
  }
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
void Simulink_PID_Controller_step0(void) /* Sample time: [0.0s, 0.0s] */
{
  if (rtmIsMajorTimeStep(Simulink_PID_Controller_M)) {
    /* set solver stop time */
    if (!(Simulink_PID_Controller_M->Timing.clockTick0+1)) {
      rtsiSetSolverStopTime(&Simulink_PID_Controller_M->solverInfo,
                            ((Simulink_PID_Controller_M->Timing.clockTickH0 + 1)
        * Simulink_PID_Controller_M->Timing.stepSize0 * 4294967296.0));
    } else {
      rtsiSetSolverStopTime(&Simulink_PID_Controller_M->solverInfo,
                            ((Simulink_PID_Controller_M->Timing.clockTick0 + 1) *
        Simulink_PID_Controller_M->Timing.stepSize0 +
        Simulink_PID_Controller_M->Timing.clockTickH0 *
        Simulink_PID_Controller_M->Timing.stepSize0 * 4294967296.0));
    }

    {                                  /* Sample time: [0.0s, 0.0s] */
      rate_monotonic_scheduler();
    }
  }                                    /* end MajorTimeStep */

  /* Update absolute time of base rate at minor time step */
  if (rtmIsMinorTimeStep(Simulink_PID_Controller_M)) {
    Simulink_PID_Controller_M->Timing.t[0] = rtsiGetT
      (&Simulink_PID_Controller_M->solverInfo);
  }

  {
    emxArray_char_T_Simulink_PID__T *str;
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
    if (Simulink_PID_Controller_DW.obj_j.TunablePropsChanged) {
      Simulink_PID_Controller_DW.obj_j.TunablePropsChanged = false;
    }

    MW_EncoderRead(Simulink_PID_Controller_DW.obj_j.Index, &rtb_Encoder_0);

    /* Gain: '<Root>/Gain2' incorporates:
     *  DataTypeConversion: '<Root>/Data Type Conversion1'
     *  Gain: '<Root>/Gain'
     *  Gain: '<Root>/Gain1'
     *  MATLABSystem: '<Root>/Encoder'
     */
    Simulink_PID_Controller_B.Gain2 = Simulink_PID_Controller_P.Gain_Gain *
      (real_T)rtb_Encoder_0 * Simulink_PID_Controller_P.Gain1_Gain *
      Simulink_PID_Controller_P.Gain2_Gain;

    /* RateTransition: '<Root>/RT3' incorporates:
     *  RateTransition: '<Root>/RT1'
     *  RateTransition: '<Root>/RT2'
     *  RateTransition: '<Root>/RT4'
     */
    tmp = rtmIsMajorTimeStep(Simulink_PID_Controller_M);
    if (tmp && Simulink_PID_Controller_M->Timing.RateInteraction.TID1_2) {
      /* RateTransition: '<Root>/RT3' */
      Simulink_PID_Controller_B.RT3 = Simulink_PID_Controller_DW.RT3_Buffer0;

      /* RateTransition: '<Root>/RT4' */
      Simulink_PID_Controller_B.RT4 = Simulink_PID_Controller_DW.RT4_Buffer0;

      /* RateTransition: '<Root>/RT5' */
      Simulink_PID_Controller_B.RT5 = Simulink_PID_Controller_DW.RT5_Buffer0;
    }

    /* End of RateTransition: '<Root>/RT3' */

    /* Sum: '<Root>/Sum' */
    Simulink_PID_Controller_B.Sum = Simulink_PID_Controller_B.RT3 -
      Simulink_PID_Controller_B.Gain2;

    /* MATLAB Function: '<Root>/data_packer' incorporates:
     *  Constant: '<Root>/Constant1'
     *  Math: '<Root>/Mod'
     */
    rtb_Derivative = rt_roundd_snf(rt_modd_snf(Simulink_PID_Controller_B.Gain2,
      Simulink_PID_Controller_P.Constant1_Value) * 10.0);
    if (rtb_Derivative < 2.147483648E+9) {
      if (rtb_Derivative >= -2.147483648E+9) {
        rtb_Encoder_0 = (int32_T)rtb_Derivative;
      } else {
        rtb_Encoder_0 = MIN_int32_T;
      }
    } else {
      rtb_Encoder_0 = MAX_int32_T;
    }

    rtb_Derivative = rt_roundd_snf(Simulink_PID_Controller_B.Sum * 10.0);
    if (rtb_Derivative < 2.147483648E+9) {
      if (rtb_Derivative >= -2.147483648E+9) {
        validatedHoleFilling_idx_1 = (int32_T)rtb_Derivative;
      } else {
        validatedHoleFilling_idx_1 = MIN_int32_T;
      }
    } else {
      validatedHoleFilling_idx_1 = MAX_int32_T;
    }

    rtb_Derivative = rt_roundd_snf(Simulink_PID_Controller_B.RT4 * 10.0);
    if (rtb_Derivative < 2.147483648E+9) {
      if (rtb_Derivative >= -2.147483648E+9) {
        validatedHoleFilling_idx_2 = (int32_T)rtb_Derivative;
      } else {
        validatedHoleFilling_idx_2 = MIN_int32_T;
      }
    } else {
      validatedHoleFilling_idx_2 = MAX_int32_T;
    }

    rtb_Derivative = rt_roundd_snf(Simulink_PID_Controller_B.RT5 * 10.0);
    if (rtb_Derivative < 2.147483648E+9) {
      if (rtb_Derivative >= -2.147483648E+9) {
        validatedHoleFilling_idx_3 = (int32_T)rtb_Derivative;
      } else {
        validatedHoleFilling_idx_3 = MIN_int32_T;
      }
    } else {
      validatedHoleFilling_idx_3 = MAX_int32_T;
    }

    rtb_Derivative = rt_roundd_snf(Simulink_PID_Controller_B.Gain2 * 10.0);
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
    Simulink_PID_Con_emxInit_char_T(&str, 2);

    /* MATLAB Function: '<Root>/data_packer' */
    i = str->size[0] * str->size[1];
    str->size[0] = 1;
    str->size[1] = nbytes + 1;
    Simuli_emxEnsureCapacity_char_T(str, i);
    snprintf(&str->data[0], (size_t)(nbytes + 1), "%ld,%ld,%ld,%ld,%ld\n",
             rtb_Encoder_0, validatedHoleFilling_idx_1,
             validatedHoleFilling_idx_2, validatedHoleFilling_idx_3,
             validatedHoleFilling_idx_4);

    /* MATLABSystem: '<Root>/Serial Transmit' incorporates:
     *  MATLAB Function: '<Root>/data_packer'
     */
    memset(&Simulink_PID_Controller_B.dataIn[0], 0, sizeof(uint8_T) << 6U);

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
      Simulink_PID_Controller_B.dataIn[i] = (uint8_T)str->data[i];
    }

    Simulink_PID_Con_emxFree_char_T(&str);

    /* MATLAB Function: '<Root>/data_packer' incorporates:
     *  MATLABSystem: '<Root>/Serial Transmit'
     */
    if ((64 - nbytes) - 1 >= 0) {
      memset(&Simulink_PID_Controller_B.dataIn[nbytes], 32, (uint16_T)(64 -
              nbytes) * sizeof(uint8_T));
    }

    /* MATLABSystem: '<Root>/Serial Transmit' */
    MW_Serial_write(Simulink_PID_Controller_DW.obj.port,
                    &Simulink_PID_Controller_B.dataIn[0], 64.0,
                    Simulink_PID_Controller_DW.obj.dataSizeInBytes,
                    Simulink_PID_Controller_DW.obj.sendModeEnum,
                    Simulink_PID_Controller_DW.obj.dataType,
                    Simulink_PID_Controller_DW.obj.sendFormatEnum, 2.0, '\x00',
                    NULL, 0.0, NULL, 0.0);

    /* RateTransition: '<Root>/RT1' incorporates:
     *  RateTransition: '<Root>/RT'
     */
    if (tmp && Simulink_PID_Controller_M->Timing.RateInteraction.TID1_2) {
      /* RateTransition: '<Root>/RT1' */
      Simulink_PID_Controller_B.RT1 = Simulink_PID_Controller_DW.RT1_Buffer0;

      /* RateTransition: '<Root>/RT' */
      Simulink_PID_Controller_B.RT_k = Simulink_PID_Controller_DW.RT_Buffer0;
    }

    /* Product: '<Root>/Product' */
    Simulink_PID_Controller_B.Product = Simulink_PID_Controller_B.RT_k *
      Simulink_PID_Controller_B.Sum;

    /* Derivative: '<Root>/Derivative' */
    rtb_Derivative = Simulink_PID_Controller_M->Timing.t[0];
    if ((Simulink_PID_Controller_DW.TimeStampA >= rtb_Derivative) &&
        (Simulink_PID_Controller_DW.TimeStampB >= rtb_Derivative)) {
      rtb_Derivative = 0.0;
    } else {
      Simulink_PID_Controller_B.Gain2 = Simulink_PID_Controller_DW.TimeStampA;
      lastU = &Simulink_PID_Controller_DW.LastUAtTimeA;
      if (Simulink_PID_Controller_DW.TimeStampA <
          Simulink_PID_Controller_DW.TimeStampB) {
        if (Simulink_PID_Controller_DW.TimeStampB < rtb_Derivative) {
          Simulink_PID_Controller_B.Gain2 =
            Simulink_PID_Controller_DW.TimeStampB;
          lastU = &Simulink_PID_Controller_DW.LastUAtTimeB;
        }
      } else if (Simulink_PID_Controller_DW.TimeStampA >= rtb_Derivative) {
        Simulink_PID_Controller_B.Gain2 = Simulink_PID_Controller_DW.TimeStampB;
        lastU = &Simulink_PID_Controller_DW.LastUAtTimeB;
      }

      rtb_Derivative = (Simulink_PID_Controller_B.Product - *lastU) /
        (rtb_Derivative - Simulink_PID_Controller_B.Gain2);
    }

    /* End of Derivative: '<Root>/Derivative' */

    /* Sum: '<Root>/Sum1' incorporates:
     *  Integrator: '<Root>/Integrator'
     *  Product: '<Root>/Product2'
     */
    rtb_Derivative += Simulink_PID_Controller_B.RT1 *
      Simulink_PID_Controller_B.Sum +
      Simulink_PID_Controller_X.Integrator_CSTATE;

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
    Simulink_PID_Controller_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE =
      MW_PWM_GetHandle(6UL);
    MW_PWM_SetDutyCycle
      (Simulink_PID_Controller_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE, (real_T)
       rtb_AIN1);

    /* MATLABSystem: '<Root>/PWM1' */
    Simulink_PID_Controller_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE =
      MW_PWM_GetHandle(5UL);
    MW_PWM_SetDutyCycle
      (Simulink_PID_Controller_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE, (real_T)
       rtb_AIN2);

    /* RateTransition: '<Root>/RT2' */
    if (tmp && Simulink_PID_Controller_M->Timing.RateInteraction.TID1_2) {
      /* RateTransition: '<Root>/RT2' */
      Simulink_PID_Controller_B.RT2 = Simulink_PID_Controller_DW.RT2_Buffer0;
    }

    /* Product: '<Root>/Product1' */
    Simulink_PID_Controller_B.Product1 = Simulink_PID_Controller_B.RT2 *
      Simulink_PID_Controller_B.Sum;
  }

  if (rtmIsMajorTimeStep(Simulink_PID_Controller_M)) {
    real_T *lastU;

    /* Update for Derivative: '<Root>/Derivative' */
    if (Simulink_PID_Controller_DW.TimeStampA == (rtInf)) {
      Simulink_PID_Controller_DW.TimeStampA =
        Simulink_PID_Controller_M->Timing.t[0];
      lastU = &Simulink_PID_Controller_DW.LastUAtTimeA;
    } else if (Simulink_PID_Controller_DW.TimeStampB == (rtInf)) {
      Simulink_PID_Controller_DW.TimeStampB =
        Simulink_PID_Controller_M->Timing.t[0];
      lastU = &Simulink_PID_Controller_DW.LastUAtTimeB;
    } else if (Simulink_PID_Controller_DW.TimeStampA <
               Simulink_PID_Controller_DW.TimeStampB) {
      Simulink_PID_Controller_DW.TimeStampA =
        Simulink_PID_Controller_M->Timing.t[0];
      lastU = &Simulink_PID_Controller_DW.LastUAtTimeA;
    } else {
      Simulink_PID_Controller_DW.TimeStampB =
        Simulink_PID_Controller_M->Timing.t[0];
      lastU = &Simulink_PID_Controller_DW.LastUAtTimeB;
    }

    *lastU = Simulink_PID_Controller_B.Product;

    /* End of Update for Derivative: '<Root>/Derivative' */
  }                                    /* end MajorTimeStep */

  if (rtmIsMajorTimeStep(Simulink_PID_Controller_M)) {
    rt_ertODEUpdateContinuousStates(&Simulink_PID_Controller_M->solverInfo);

    /* Update absolute time */
    /* The "clockTick0" counts the number of times the code of this task has
     * been executed. The absolute time is the multiplication of "clockTick0"
     * and "Timing.stepSize0". Size of "clockTick0" ensures timer will not
     * overflow during the application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick0 and the high bits
     * Timing.clockTickH0. When the low bit overflows to 0, the high bits increment.
     */
    if (!(++Simulink_PID_Controller_M->Timing.clockTick0)) {
      ++Simulink_PID_Controller_M->Timing.clockTickH0;
    }

    Simulink_PID_Controller_M->Timing.t[0] = rtsiGetSolverStopTime
      (&Simulink_PID_Controller_M->solverInfo);

    /* Update absolute time */
    /* The "clockTick1" counts the number of times the code of this task has
     * been executed. The resolution of this integer timer is 0.05, which is the step size
     * of the task. Size of "clockTick1" ensures timer will not overflow during the
     * application lifespan selected.
     * Timer of this task consists of two 32 bit unsigned integers.
     * The two integers represent the low bits Timing.clockTick1 and the high bits
     * Timing.clockTickH1. When the low bit overflows to 0, the high bits increment.
     */
    Simulink_PID_Controller_M->Timing.clockTick1++;
    if (!Simulink_PID_Controller_M->Timing.clockTick1) {
      Simulink_PID_Controller_M->Timing.clockTickH1++;
    }
  }                                    /* end MajorTimeStep */
}

/* Derivatives for root system: '<Root>' */
void Simulink_PID_Controller_derivatives(void)
{
  XDot_Simulink_PID_Controller_T *_rtXdot;
  _rtXdot = ((XDot_Simulink_PID_Controller_T *)
             Simulink_PID_Controller_M->derivs);

  /* Derivatives for Integrator: '<Root>/Integrator' */
  _rtXdot->Integrator_CSTATE = Simulink_PID_Controller_B.Product1;
}

/* Model step function for TID2 */
void Simulink_PID_Controller_step2(void) /* Sample time: [0.1s, 0.0s] */
{
  real_T A;
  real_T B;
  real_T c_val;
  real_T th4;
  int16_T i;
  int16_T len;
  uint8_T b_status;
  uint8_T varargin_6;

  /* MATLABSystem: '<Root>/Serial Receive' */
  varargin_6 = 10U;
  MW_Serial_readVariableLength(0, 64U,
    &Simulink_PID_Controller_B.rtb_SerialReceive_o1_m[0], &b_status, &varargin_6,
    1.0, NULL, 0.0, 0U, 1);

  /* MATLAB Function: '<Root>/command_parser' incorporates:
   *  MATLABSystem: '<Root>/Serial Receive'
   * */
  if (b_status > 0) {
    if (b_status <= 64) {
      len = b_status;
    } else {
      len = 64;
    }

    for (i = 0; i < len; i++) {
      Simulink_PID_Controller_B.str_data[i] = (int8_T)
        Simulink_PID_Controller_B.rtb_SerialReceive_o1_m[i];
    }

    if ((len >= 8) && (Simulink_PID_Controller_B.str_data[0] == 'C') &&
        (Simulink_PID_Controller_B.str_data[4] == 'S') &&
        (Simulink_PID_Controller_B.str_data[5] == 'T') &&
        (Simulink_PID_Controller_B.str_data[6] == 'O')) {
    } else if ((len >= 14) && (Simulink_PID_Controller_B.str_data[0] == 'O') &&
               (Simulink_PID_Controller_B.str_data[6] == 'T') &&
               (Simulink_PID_Controller_B.str_data[7] == 'A')) {
      Simulink_PID_Controller_B.val = Simulink_PID_Control_parseFloat
        (Simulink_PID_Controller_B.str_data, 14.0, (real_T)len);
      if (!rtIsNaN(Simulink_PID_Controller_B.val)) {
        Simulink_PID_Controller_DW.output_target_mem =
          Simulink_PID_Controller_B.val;
      }
    } else if ((len >= 6) && (Simulink_PID_Controller_B.str_data[0] == 'P') &&
               (Simulink_PID_Controller_B.str_data[1] == 'I') &&
               (Simulink_PID_Controller_B.str_data[2] == 'D')) {
      th4 = (rtNaN);
      Simulink_PID_Controller_B.val = (rtNaN);
      A = (rtNaN);
      Simulink_PID_Cont_readNextFloat(Simulink_PID_Controller_B.str_data, 5.0,
        (real_T)len, &B, &Simulink_PID_Controller_B.idx);
      if (!rtIsNaN(B)) {
        th4 = B;
      }

      if (!(Simulink_PID_Controller_B.idx > len)) {
        Simulink_PID_Cont_readNextFloat(Simulink_PID_Controller_B.str_data,
          Simulink_PID_Controller_B.idx + 1.0, (real_T)len, &c_val, &B);
        if (!rtIsNaN(c_val)) {
          Simulink_PID_Controller_B.val = c_val;
        }

        if (!(B > len)) {
          Simulink_PID_Cont_readNextFloat(Simulink_PID_Controller_B.str_data, B
            + 1.0, (real_T)len, &Simulink_PID_Controller_B.idx, &c_val);
          if (!rtIsNaN(Simulink_PID_Controller_B.idx)) {
            A = Simulink_PID_Controller_B.idx;
          }
        }
      }

      if (!rtIsNaN(th4)) {
        Simulink_PID_Controller_DW.p_mem = th4;
      }

      if (!rtIsNaN(Simulink_PID_Controller_B.val)) {
        Simulink_PID_Controller_DW.i_mem = Simulink_PID_Controller_B.val;
      }

      if (!rtIsNaN(A)) {
        Simulink_PID_Controller_DW.d_mem = A;
      }
    } else if ((len >= 8) && (Simulink_PID_Controller_B.str_data[0] == 'S') &&
               (Simulink_PID_Controller_B.str_data[1] == 'W') &&
               (Simulink_PID_Controller_B.str_data[2] == 'I')) {
      Simulink_PID_Controller_B.val = Simulink_PID_Control_parseFloat
        (Simulink_PID_Controller_B.str_data, 8.0, (real_T)len);
      if (!rtIsNaN(Simulink_PID_Controller_B.val)) {
        Simulink_PID_Controller_DW.switch_mem = Simulink_PID_Controller_B.val;
      }
    }
  }

  /* RateTransition: '<Root>/RT' */
  Simulink_PID_Controller_DW.RT_Buffer0 = Simulink_PID_Controller_DW.d_mem;

  /* RateTransition: '<Root>/RT1' */
  Simulink_PID_Controller_DW.RT1_Buffer0 = Simulink_PID_Controller_DW.p_mem;

  /* RateTransition: '<Root>/RT2' */
  Simulink_PID_Controller_DW.RT2_Buffer0 = Simulink_PID_Controller_DW.i_mem;

  /* MATLAB Function: '<Root>/fourbar_solver' incorporates:
   *  MATLAB Function: '<Root>/command_parser'
   */
  th4 = 0.017453292519943295 * Simulink_PID_Controller_DW.output_target_mem;
  Simulink_PID_Controller_B.val = cos(th4);
  A = (160.0 * Simulink_PID_Controller_B.val + 220.0) * -120.0;
  B = -19200.0 * sin(th4);
  th4 = rt_atan2d_snf(B, A);
  Simulink_PID_Controller_B.val = -(70400.0 * Simulink_PID_Controller_B.val +
    45200.0) / sqrt(A * A + B * B);
  if (fabs(Simulink_PID_Controller_B.val) > 1.0) {
    Simulink_PID_Controller_B.val = 0.0;
    th4 = 0.0;
  } else {
    A = acos(Simulink_PID_Controller_B.val);
    Simulink_PID_Controller_B.val = (th4 + A) * 57.295779513082323;
    if (rtIsNaN(Simulink_PID_Controller_B.val) || rtIsInf
        (Simulink_PID_Controller_B.val)) {
      Simulink_PID_Controller_B.val = (rtNaN);
    } else {
      Simulink_PID_Controller_B.val = fmod(Simulink_PID_Controller_B.val, 360.0);
      if (Simulink_PID_Controller_B.val == 0.0) {
        Simulink_PID_Controller_B.val = 0.0;
      } else if (Simulink_PID_Controller_B.val < 0.0) {
        Simulink_PID_Controller_B.val += 360.0;
      }
    }

    th4 = (th4 - A) * 57.295779513082323;
    if (rtIsNaN(th4) || rtIsInf(th4)) {
      th4 = (rtNaN);
    } else {
      th4 = fmod(th4, 360.0);
      if (th4 == 0.0) {
        th4 = 0.0;
      } else if (th4 < 0.0) {
        th4 += 360.0;
      }
    }
  }

  /* End of MATLAB Function: '<Root>/fourbar_solver' */

  /* Switch: '<Root>/Switch' incorporates:
   *  MATLAB Function: '<Root>/command_parser'
   */
  if (Simulink_PID_Controller_DW.switch_mem >
      Simulink_PID_Controller_P.Switch_Threshold) {
    A = Simulink_PID_Controller_B.val;
  } else {
    A = th4;
  }

  /* End of Switch: '<Root>/Switch' */

  /* RateTransition: '<Root>/RT3' */
  Simulink_PID_Controller_DW.RT3_Buffer0 = A;

  /* RateTransition: '<Root>/RT4' */
  Simulink_PID_Controller_DW.RT4_Buffer0 = Simulink_PID_Controller_B.val;

  /* RateTransition: '<Root>/RT5' */
  Simulink_PID_Controller_DW.RT5_Buffer0 = th4;
}

/* Model initialize function */
void Simulink_PID_Controller_initialize(void)
{
  /* Registration code */

  /* initialize non-finites */
  rt_InitInfAndNaN(sizeof(real_T));

  /* initialize real-time model */
  (void) memset((void *)Simulink_PID_Controller_M, 0,
                sizeof(RT_MODEL_Simulink_PID_Control_T));

  {
    /* Setup solver object */
    rtsiSetSimTimeStepPtr(&Simulink_PID_Controller_M->solverInfo,
                          &Simulink_PID_Controller_M->Timing.simTimeStep);
    rtsiSetTPtr(&Simulink_PID_Controller_M->solverInfo, &rtmGetTPtr
                (Simulink_PID_Controller_M));
    rtsiSetStepSizePtr(&Simulink_PID_Controller_M->solverInfo,
                       &Simulink_PID_Controller_M->Timing.stepSize0);
    rtsiSetdXPtr(&Simulink_PID_Controller_M->solverInfo,
                 &Simulink_PID_Controller_M->derivs);
    rtsiSetContStatesPtr(&Simulink_PID_Controller_M->solverInfo, (real_T **)
                         &Simulink_PID_Controller_M->contStates);
    rtsiSetNumContStatesPtr(&Simulink_PID_Controller_M->solverInfo,
      &Simulink_PID_Controller_M->Sizes.numContStates);
    rtsiSetNumPeriodicContStatesPtr(&Simulink_PID_Controller_M->solverInfo,
      &Simulink_PID_Controller_M->Sizes.numPeriodicContStates);
    rtsiSetPeriodicContStateIndicesPtr(&Simulink_PID_Controller_M->solverInfo,
      &Simulink_PID_Controller_M->periodicContStateIndices);
    rtsiSetPeriodicContStateRangesPtr(&Simulink_PID_Controller_M->solverInfo,
      &Simulink_PID_Controller_M->periodicContStateRanges);
    rtsiSetContStateDisabledPtr(&Simulink_PID_Controller_M->solverInfo,
      (boolean_T**) &Simulink_PID_Controller_M->contStateDisabled);
    rtsiSetErrorStatusPtr(&Simulink_PID_Controller_M->solverInfo,
                          (&rtmGetErrorStatus(Simulink_PID_Controller_M)));
    rtsiSetRTModelPtr(&Simulink_PID_Controller_M->solverInfo,
                      Simulink_PID_Controller_M);
  }

  rtsiSetSimTimeStep(&Simulink_PID_Controller_M->solverInfo, MAJOR_TIME_STEP);
  rtsiSetIsMinorTimeStepWithModeChange(&Simulink_PID_Controller_M->solverInfo,
    false);
  rtsiSetIsContModeFrozen(&Simulink_PID_Controller_M->solverInfo, false);
  Simulink_PID_Controller_M->intgData.y = Simulink_PID_Controller_M->odeY;
  Simulink_PID_Controller_M->intgData.f[0] = Simulink_PID_Controller_M->odeF[0];
  Simulink_PID_Controller_M->intgData.f[1] = Simulink_PID_Controller_M->odeF[1];
  Simulink_PID_Controller_M->intgData.f[2] = Simulink_PID_Controller_M->odeF[2];
  Simulink_PID_Controller_M->contStates = ((X_Simulink_PID_Controller_T *)
    &Simulink_PID_Controller_X);
  Simulink_PID_Controller_M->contStateDisabled =
    ((XDis_Simulink_PID_Controller_T *) &Simulink_PID_Controller_XDis);
  Simulink_PID_Controller_M->Timing.tStart = (0.0);
  rtsiSetSolverData(&Simulink_PID_Controller_M->solverInfo, (void *)
                    &Simulink_PID_Controller_M->intgData);
  rtsiSetSolverName(&Simulink_PID_Controller_M->solverInfo,"ode3");
  rtmSetTPtr(Simulink_PID_Controller_M,
             &Simulink_PID_Controller_M->Timing.tArray[0]);
  Simulink_PID_Controller_M->Timing.stepSize0 = 0.05;

  /* block I/O */
  (void) memset(((void *) &Simulink_PID_Controller_B), 0,
                sizeof(B_Simulink_PID_Controller_T));

  /* states (continuous) */
  {
    (void) memset((void *)&Simulink_PID_Controller_X, 0,
                  sizeof(X_Simulink_PID_Controller_T));
  }

  /* disabled states */
  {
    (void) memset((void *)&Simulink_PID_Controller_XDis, 0,
                  sizeof(XDis_Simulink_PID_Controller_T));
  }

  /* states (dwork) */
  (void) memset((void *)&Simulink_PID_Controller_DW, 0,
                sizeof(DW_Simulink_PID_Controller_T));

  /* Start for MATLABSystem: '<Root>/Encoder' */
  Simulink_PID_Controller_DW.obj_j.Index = 0U;
  Simulink_PID_Controller_DW.obj_j.matlabCodegenIsDeleted = false;
  Simulink_PID_Controller_DW.objisempty_a = true;
  Simulink_PID_Controller_DW.obj_j.isSetupComplete = false;
  Simulink_PID_Controller_DW.obj_j.isInitialized = 1L;
  MW_EncoderSetup(2UL, 3UL, &Simulink_PID_Controller_DW.obj_j.Index);
  Simulink_PID_Controller_DW.obj_j.isSetupComplete = true;
  Simulink_PID_Controller_DW.obj_j.TunablePropsChanged = false;

  /* Start for RateTransition: '<Root>/RT3' */
  Simulink_PID_Controller_B.RT3 = Simulink_PID_Controller_P.RT3_InitialCondition;

  /* Start for RateTransition: '<Root>/RT4' */
  Simulink_PID_Controller_B.RT4 = Simulink_PID_Controller_P.RT4_InitialCondition;

  /* Start for RateTransition: '<Root>/RT5' */
  Simulink_PID_Controller_B.RT5 = Simulink_PID_Controller_P.RT5_InitialCondition;

  /* Start for MATLABSystem: '<Root>/Serial Transmit' */
  Simulink_PID_Controller_DW.obj.matlabCodegenIsDeleted = false;
  Simulink_PID_Controller_DW.objisempty = true;
  Simulink_PID_Controller_DW.obj.isInitialized = 1L;
  Simulink_PID_Controller_DW.obj.port = 0.0;
  Simulink_PID_Controller_DW.obj.dataSizeInBytes = 1.0;
  Simulink_PID_Controller_DW.obj.dataType = 0.0;
  Simulink_PID_Controller_DW.obj.sendModeEnum = 0.0;
  Simulink_PID_Controller_DW.obj.sendFormatEnum = 0.0;
  MW_SCI_Open(0);
  Simulink_PID_Controller_DW.obj.isSetupComplete = true;

  /* Start for RateTransition: '<Root>/RT1' */
  Simulink_PID_Controller_B.RT1 = Simulink_PID_Controller_P.RT1_InitialCondition;

  /* Start for RateTransition: '<Root>/RT' */
  Simulink_PID_Controller_B.RT_k = Simulink_PID_Controller_P.RT_InitialCondition;

  /* Start for MATLABSystem: '<Root>/PWM' */
  Simulink_PID_Controller_DW.obj_n.matlabCodegenIsDeleted = false;
  Simulink_PID_Controller_DW.objisempty_h = true;
  Simulink_PID_Controller_DW.obj_n.isInitialized = 1L;
  Simulink_PID_Controller_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_Open(6UL,
    0.0, 0.0);
  Simulink_PID_Controller_DW.obj_n.isSetupComplete = true;

  /* Start for MATLABSystem: '<Root>/PWM1' */
  Simulink_PID_Controller_DW.obj_jy.matlabCodegenIsDeleted = false;
  Simulink_PID_Controller_DW.objisempty_p = true;
  Simulink_PID_Controller_DW.obj_jy.isInitialized = 1L;
  Simulink_PID_Controller_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE = MW_PWM_Open(5UL,
    0.0, 0.0);
  Simulink_PID_Controller_DW.obj_jy.isSetupComplete = true;

  /* Start for RateTransition: '<Root>/RT2' */
  Simulink_PID_Controller_B.RT2 = Simulink_PID_Controller_P.RT2_InitialCondition;

  /* Start for MATLABSystem: '<Root>/Serial Receive' */
  Simulink_PID_Controller_DW.obj_k.matlabCodegenIsDeleted = false;
  Simulink_PID_Controller_DW.objisempty_l = true;
  Simulink_PID_Controller_DW.obj_k.isInitialized = 1L;
  MW_SCI_Open(0);
  Simulink_PID_Controller_DW.obj_k.isSetupComplete = true;

  /* InitializeConditions for RateTransition: '<Root>/RT3' */
  Simulink_PID_Controller_DW.RT3_Buffer0 =
    Simulink_PID_Controller_P.RT3_InitialCondition;

  /* InitializeConditions for RateTransition: '<Root>/RT4' */
  Simulink_PID_Controller_DW.RT4_Buffer0 =
    Simulink_PID_Controller_P.RT4_InitialCondition;

  /* InitializeConditions for RateTransition: '<Root>/RT5' */
  Simulink_PID_Controller_DW.RT5_Buffer0 =
    Simulink_PID_Controller_P.RT5_InitialCondition;

  /* InitializeConditions for RateTransition: '<Root>/RT1' */
  Simulink_PID_Controller_DW.RT1_Buffer0 =
    Simulink_PID_Controller_P.RT1_InitialCondition;

  /* InitializeConditions for Integrator: '<Root>/Integrator' */
  Simulink_PID_Controller_X.Integrator_CSTATE =
    Simulink_PID_Controller_P.Integrator_IC;

  /* InitializeConditions for RateTransition: '<Root>/RT' */
  Simulink_PID_Controller_DW.RT_Buffer0 =
    Simulink_PID_Controller_P.RT_InitialCondition;

  /* InitializeConditions for Derivative: '<Root>/Derivative' */
  Simulink_PID_Controller_DW.TimeStampA = (rtInf);
  Simulink_PID_Controller_DW.TimeStampB = (rtInf);

  /* InitializeConditions for RateTransition: '<Root>/RT2' */
  Simulink_PID_Controller_DW.RT2_Buffer0 =
    Simulink_PID_Controller_P.RT2_InitialCondition;

  /* SystemInitialize for MATLAB Function: '<Root>/command_parser' */
  Simulink_PID_Controller_DW.output_target_mem = 0.0;
  Simulink_PID_Controller_DW.p_mem = 0.0;
  Simulink_PID_Controller_DW.i_mem = 0.0;
  Simulink_PID_Controller_DW.d_mem = 0.0;
  Simulink_PID_Controller_DW.switch_mem = 0.0;

  /* InitializeConditions for MATLABSystem: '<Root>/Encoder' */
  MW_EncoderReset(Simulink_PID_Controller_DW.obj_j.Index);
}

/* Model terminate function */
void Simulink_PID_Controller_terminate(void)
{
  /* Terminate for MATLABSystem: '<Root>/Encoder' */
  if (!Simulink_PID_Controller_DW.obj_j.matlabCodegenIsDeleted) {
    Simulink_PID_Controller_DW.obj_j.matlabCodegenIsDeleted = true;
    if ((Simulink_PID_Controller_DW.obj_j.isInitialized == 1L) &&
        Simulink_PID_Controller_DW.obj_j.isSetupComplete) {
      MW_EncoderRelease();
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/Encoder' */

  /* Terminate for MATLABSystem: '<Root>/Serial Transmit' */
  if (!Simulink_PID_Controller_DW.obj.matlabCodegenIsDeleted) {
    Simulink_PID_Controller_DW.obj.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<Root>/Serial Transmit' */

  /* Terminate for MATLABSystem: '<Root>/PWM' */
  if (!Simulink_PID_Controller_DW.obj_n.matlabCodegenIsDeleted) {
    Simulink_PID_Controller_DW.obj_n.matlabCodegenIsDeleted = true;
    if ((Simulink_PID_Controller_DW.obj_n.isInitialized == 1L) &&
        Simulink_PID_Controller_DW.obj_n.isSetupComplete) {
      Simulink_PID_Controller_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE =
        MW_PWM_GetHandle(6UL);
      MW_PWM_SetDutyCycle
        (Simulink_PID_Controller_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE, 0.0);
      Simulink_PID_Controller_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE =
        MW_PWM_GetHandle(6UL);
      MW_PWM_Close(Simulink_PID_Controller_DW.obj_n.PWMDriverObj.MW_PWM_HANDLE);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/PWM' */

  /* Terminate for MATLABSystem: '<Root>/PWM1' */
  if (!Simulink_PID_Controller_DW.obj_jy.matlabCodegenIsDeleted) {
    Simulink_PID_Controller_DW.obj_jy.matlabCodegenIsDeleted = true;
    if ((Simulink_PID_Controller_DW.obj_jy.isInitialized == 1L) &&
        Simulink_PID_Controller_DW.obj_jy.isSetupComplete) {
      Simulink_PID_Controller_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE =
        MW_PWM_GetHandle(5UL);
      MW_PWM_SetDutyCycle
        (Simulink_PID_Controller_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE, 0.0);
      Simulink_PID_Controller_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE =
        MW_PWM_GetHandle(5UL);
      MW_PWM_Close(Simulink_PID_Controller_DW.obj_jy.PWMDriverObj.MW_PWM_HANDLE);
    }
  }

  /* End of Terminate for MATLABSystem: '<Root>/PWM1' */

  /* Terminate for MATLABSystem: '<Root>/Serial Receive' */
  if (!Simulink_PID_Controller_DW.obj_k.matlabCodegenIsDeleted) {
    Simulink_PID_Controller_DW.obj_k.matlabCodegenIsDeleted = true;
  }

  /* End of Terminate for MATLABSystem: '<Root>/Serial Receive' */
}
