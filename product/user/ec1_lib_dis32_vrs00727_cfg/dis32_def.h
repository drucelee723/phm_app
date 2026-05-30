/**
 * @file
 * @brief               Header file with definitions for DIS32 library.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_def.h
 * @par "Charset:"      UTF-8
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __DIS32_DEF_H__
#define __DIS32_DEF_H__

#include <limits.h>
#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
extern U16 n_trdp_thread_cnt;
extern U16 n_app_thread_cnt;


// DIS settings:
// *************

// archives:
#define Q_DIS_N_EVENTS            51             /**< Number of events */
/**< Event History Size (specifies the maximum number of events in history) */
#define Q_DIS_N_SAMPLES           10             /**< Number of saved samples */
/**< Graphic waveform history (determines the maximum number of graphics in history) */
#define Q_DIS_N_VARLIST           25             /**< Number of diagnostic records */
/**< Size of the sample history variable values (maximum number of samples determines the values of variables in history) */
#define Q_DIS_N_VAR               68             /**< Number of variables list in a diagnostic record */
/**< Number of stored variables per event */

// off-line sampling:
#define Q_DIS_N_PM                60             /**< Maximal number of sampled variables */
/**< Maximum number of sampled variables */

/* version for testing in VectorCast  */
#define Q_DIS_SAMPL_BUFF_SIZE      0xC000LU      /**< Sampling buffer size (as a number of 8-bit bytes) */
/**< Memory size in [B] for sample buffer */

#define Q_DIS_SAMPL_PER           1000            /**< Sampling period [tens of us] */
/**< Sampling period [10us] (corresponds to the looping period where the 'dis32SamplingFast' function is called) */
#define Q_DIS_SAMPL_OVERLAP       300            /**< Overlap [ms] */
/**< Stopping length sample [ms] (300 ms) */
//#define Q_DIS_SAMPL_RT_FAST_16B                /**< DEFINITION ENABLES - enable FAST version of realtime sampling - only 16b variable, uniform period */
//#define Q_DIS_SAMPL_RT_FAST_PER                /**< DEFINITION PERMITS - permits FAST version of realtime sampling - uniform period */

// off-line sampling - second sampling routine:
//#define Q_DIS_SAMPL2_RT_EN                               /**< DEFINITION ENABLES - enable second sampling routine */
#define Q_DIS_SAMPL2_INDEX_DIV    (5000 / Q_DIS_SAMPL_PER) /**< Sampling period - sampling with a second sampling routine (multiple to the first sampling routine) */
#define Q_DIS_N_PM2_OFF           (Q_DIS_N_PM - 1)           /**< Second Sampling Area Offset - Sampling by Second Sampling Routine */

// chart recorder:
#define Q_DIS_N_CHR               67             /**< Maximal number of monitored variables */
/**< The maximum number of real-time graph variables */
//#define Q_DIS_CHR_DATA_16B                     /**< DEFINITION ENABLES - enable FAST CHR version - does not support DWORD variables in CHR */

// DIS attachments definition:
// ***************************

// masks for attaching samples:
#define Q_DIS_SAMPLES_ERRF1  0xFFFF
#define Q_DIS_SAMPLES_ERRF2  0xFFFF
#define Q_DIS_SAMPLES_ERRF3  0xFFFF
#define Q_DIS_SAMPLES_ERRF4  0xFFFF
#define Q_DIS_SAMPLES_ERRF5  0xFFFF
#define Q_DIS_SAMPLES_ERRF6  0xFFFF
#define Q_DIS_SAMPLES_WARF1  0xFFFF
#define Q_DIS_SAMPLES_WARF2  0xFFFF
#define Q_DIS_SAMPLES_WARF3  0xFFFF
#define Q_DIS_SAMPLES_WARF4  0xFFFF
#define Q_DIS_SAMPLES_WARF5  0xFFFF
#define Q_DIS_SAMPLES_WARF6  0xFFFF
#define Q_DIS_SAMPLES_INFF1  0xFFFF
#define Q_DIS_SAMPLES_INFF2  0xFFFF

// masks for attaching values:
#define Q_DIS_VARIABLES_ERRF1 0xFFFF
#define Q_DIS_VARIABLES_ERRF2 0xFFFF
#define Q_DIS_VARIABLES_ERRF3 0xFFFF
#define Q_DIS_VARIABLES_ERRF4 0xFFFF
#define Q_DIS_VARIABLES_ERRF5 0xFFFF
#define Q_DIS_VARIABLES_ERRF6 0xFFFF
#define Q_DIS_VARIABLES_WARF1 0xFFFF
#define Q_DIS_VARIABLES_WARF2 0xFFFF
#define Q_DIS_VARIABLES_WARF3 0xFFFF
#define Q_DIS_VARIABLES_WARF4 0xFFFF
#define Q_DIS_VARIABLES_WARF5 0xFFFF
#define Q_DIS_VARIABLES_WARF6 0xFFFF
#define Q_DIS_VARIABLES_INFF1 0xFFFF
#define Q_DIS_VARIABLES_INFF2 0xFFFF

// DIS data models:
// ****************

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
#if defined(CPUTYPE_ST10)
#define DIS_WDT_KICK              _srvwdt_();    /**< Enable function of WDT refresh during init */
#else
#define DIS_WDT_KICK
#endif

// Following section enables testing this library in VectorCAST:
// *************************************************************
#if defined(VCAST_KEIL) || defined(VCAST_CC)

#endif
//like this, you can change variables that aren't visible to other modules


// Auxiliary macros and constants:
// *******************************
#define SIGN            (1u << 4u)
#define FLOAT           (1u << 8u)
#define BITS            (1u << 11u)
#define SIZEOF(x)       (sizeof(x) * CHAR_BIT / 8)

#define SAMPLING_PERIOD_FAST  1      // (SAMPLING_PERIOD + 1)*perioda_isr_adc = graph sampling period
#define SAMPLING_PERIOD_MID   2
#define SAMPLING_PERIOD_SLOW  3

// Conditions:
// ***********
// Definition of additional conditions for allowing the event to be stored in the archive:
//#define M_DIS_ADD_CONDITIONS  && !nInitActive

// Off-line sampling init(Diagnostic Record):
// ***********************
// { address, period, type of variable }
// Type of variable:
// bit   0-3: Variable size in Byte
// bit     4: Flag the variable is a sign
// bit     8: Variables in floating point (or fixed point)
// bit     9: Pointer (Unsupported here - must be addressed by regular type)
// bit    10: Structure or union (Unsupported here - must be addressed by regular type)
// bit    11: Bit's variable
// bit 12-15: Bit assignment for bit variable
#define Q_DIS_SAMPLING_INIT \
T_DIS_SAMPLING_INIT aDISSampleInit[Q_DIS_N_VAR] = {                                                    \
  { (U32) &n_trdp_thread_cnt,                               0,                         SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                               0,                         SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                               0,                         SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                               0,                         SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                               0,                         SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                               0,                         SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                               0,                         SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                0,                         SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                0,                         SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                0,                         SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                0,                         SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                0,                         SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                0,                         SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                0,                         SIZEOF(U16)}, \
};

// Chart recorder init(On line Simple):
// ********************
#define Q_DIS_CHARTREC_INIT \
  T_DIS_VAR_INIT aDISChartRecInit[Q_DIS_N_CHR] = {                                                   \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
};

// Diagnostic records init:
// ************************
#define Q_DIS_VAR_INIT \
  T_DIS_VAR_INIT  aDISVarInit[Q_DIS_N_VAR] = { \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
};

// Statistics records init:
// ************************
#define Q_DIS_DIAG_INIT \
  T_DIS_VAR_INIT nDISDiagInit[] = { \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
};

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

#endif  // __DIS32_DEF_H__

