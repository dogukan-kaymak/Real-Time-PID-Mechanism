/*
 * Simulink_PID_Controller_types.h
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

#ifndef Simulink_PID_Controller_types_h_
#define Simulink_PID_Controller_types_h_
#include "rtwtypes.h"
#include "MW_SVD.h"
#ifndef struct_tag_FHZ7JioS7qem7UEAKh2LfE
#define struct_tag_FHZ7JioS7qem7UEAKh2LfE

struct tag_FHZ7JioS7qem7UEAKh2LfE
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
  boolean_T TunablePropsChanged;
  uint8_T Index;
};

#endif                                 /* struct_tag_FHZ7JioS7qem7UEAKh2LfE */

#ifndef typedef_codertarget_arduinobase_inter_T
#define typedef_codertarget_arduinobase_inter_T

typedef struct tag_FHZ7JioS7qem7UEAKh2LfE codertarget_arduinobase_inter_T;

#endif                             /* typedef_codertarget_arduinobase_inter_T */

#ifndef struct_tag_7VFuPw0vSNrn5pRgG8Mc4C
#define struct_tag_7VFuPw0vSNrn5pRgG8Mc4C

struct tag_7VFuPw0vSNrn5pRgG8Mc4C
{
  MW_Handle_Type MW_PWM_HANDLE;
};

#endif                                 /* struct_tag_7VFuPw0vSNrn5pRgG8Mc4C */

#ifndef typedef_e_matlabshared_ioclient_perip_T
#define typedef_e_matlabshared_ioclient_perip_T

typedef struct tag_7VFuPw0vSNrn5pRgG8Mc4C e_matlabshared_ioclient_perip_T;

#endif                             /* typedef_e_matlabshared_ioclient_perip_T */

#ifndef struct_tag_RWocY1aAVmuibq0rYX5t0G
#define struct_tag_RWocY1aAVmuibq0rYX5t0G

struct tag_RWocY1aAVmuibq0rYX5t0G
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
  e_matlabshared_ioclient_perip_T PWMDriverObj;
};

#endif                                 /* struct_tag_RWocY1aAVmuibq0rYX5t0G */

#ifndef typedef_codertarget_arduinobase_int_i_T
#define typedef_codertarget_arduinobase_int_i_T

typedef struct tag_RWocY1aAVmuibq0rYX5t0G codertarget_arduinobase_int_i_T;

#endif                             /* typedef_codertarget_arduinobase_int_i_T */

#ifndef struct_tag_Pbgev5zVqPH5mwobtiKYmC
#define struct_tag_Pbgev5zVqPH5mwobtiKYmC

struct tag_Pbgev5zVqPH5mwobtiKYmC
{
  int16_T __dummy;
};

#endif                                 /* struct_tag_Pbgev5zVqPH5mwobtiKYmC */

#ifndef typedef_c_arduinodriver_ArduinoSerial_T
#define typedef_c_arduinodriver_ArduinoSerial_T

typedef struct tag_Pbgev5zVqPH5mwobtiKYmC c_arduinodriver_ArduinoSerial_T;

#endif                             /* typedef_c_arduinodriver_ArduinoSerial_T */

#ifndef struct_tag_9nWnLOWX6DqWTzZVGtpmOD
#define struct_tag_9nWnLOWX6DqWTzZVGtpmOD

struct tag_9nWnLOWX6DqWTzZVGtpmOD
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
  c_arduinodriver_ArduinoSerial_T SerialDriverObj;
};

#endif                                 /* struct_tag_9nWnLOWX6DqWTzZVGtpmOD */

#ifndef typedef_codertarget_arduinobase_in_i2_T
#define typedef_codertarget_arduinobase_in_i2_T

typedef struct tag_9nWnLOWX6DqWTzZVGtpmOD codertarget_arduinobase_in_i2_T;

#endif                             /* typedef_codertarget_arduinobase_in_i2_T */

#ifndef struct_tag_lEfVKSLRxhO8DhHRAG0Rz
#define struct_tag_lEfVKSLRxhO8DhHRAG0Rz

struct tag_lEfVKSLRxhO8DhHRAG0Rz
{
  boolean_T matlabCodegenIsDeleted;
  int32_T isInitialized;
  boolean_T isSetupComplete;
  real_T port;
  real_T dataSizeInBytes;
  real_T dataType;
  real_T sendModeEnum;
  real_T sendFormatEnum;
  c_arduinodriver_ArduinoSerial_T SerialDriverObj;
};

#endif                                 /* struct_tag_lEfVKSLRxhO8DhHRAG0Rz */

#ifndef typedef_codertarget_arduinobase_i_i2o_T
#define typedef_codertarget_arduinobase_i_i2o_T

typedef struct tag_lEfVKSLRxhO8DhHRAG0Rz codertarget_arduinobase_i_i2o_T;

#endif                             /* typedef_codertarget_arduinobase_i_i2o_T */

#ifndef struct_emxArray_char_T
#define struct_emxArray_char_T

struct emxArray_char_T
{
  char_T *data;
  int16_T *size;
  int16_T allocatedSize;
  int16_T numDimensions;
  boolean_T canFreeData;
};

#endif                                 /* struct_emxArray_char_T */

#ifndef typedef_emxArray_char_T_Simulink_PID__T
#define typedef_emxArray_char_T_Simulink_PID__T

typedef struct emxArray_char_T emxArray_char_T_Simulink_PID__T;

#endif                             /* typedef_emxArray_char_T_Simulink_PID__T */

/* Parameters (default storage) */
typedef struct P_Simulink_PID_Controller_T_ P_Simulink_PID_Controller_T;

/* Forward declaration for rtModel */
typedef struct tag_RTM_Simulink_PID_Controll_T RT_MODEL_Simulink_PID_Control_T;

#endif                                 /* Simulink_PID_Controller_types_h_ */
