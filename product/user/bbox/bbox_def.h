/**
 * @file
 * @brief               Header file with definitions for BBOX library.
 * @par "Archive:"      BBOX
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         bbox_def.h
 * @par "Charset:"      UTF-8
 * @par "Copyright:"    kingway
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __BBOX_DEF_H__
#define __BBOX_DEF_H__

#include <limits.h>
#include "ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
//#include "dismonCfg.h"
#include "log.h"
//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
#define  rtos_kprintf  log_t_i
#define  rtos_aprintf  log_t_i
#define  uart_printf   log_t_i

extern U16 n_trdp_thread_cnt;
extern U16 n_app_thread_cnt;
extern U16 n_fat_thread_cnt;

// BBOX settings:
// *******************************
#define Q_BBOX_PERIOD              100          /**< Default Sample Period[1s] of bbox*/
#define Q_BBOX_PERIOD_MIN          100          /**< Min Sample Period[ms] of bbox*/
#define Q_BBOX_N_VAR               70           /**< Maximal Number of variables in a bbox sample*/

// Auxiliary macros and constants:
// *******************************
#define SIGN            (1u << 4u)
#define FLOAT           (1u << 8u)
#define BITS            (1u << 11u)
#define SIZEOF(x)       (sizeof(x) * CHAR_BIT / 8)

// Diagnostic records init:
// *******************************
#define Q_BBOX_VAR_INIT \
  T_BBOX_VAR  aBBoxVarInit[Q_BBOX_N_VAR] = {                                                     \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_app_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_trdp_thread_cnt,                                                          SIZEOF(U16)}, \
  { (U32) &n_fat_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_fat_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_fat_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_fat_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_fat_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_fat_thread_cnt,                                                           SIZEOF(U16)}, \
  { (U32) &n_fat_thread_cnt,                                                           SIZEOF(U16)}, \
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

#endif  // __BBOX_DEF_H__

