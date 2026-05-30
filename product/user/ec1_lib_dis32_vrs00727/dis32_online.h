/**
 * @file
 * @brief               Header file for DIS32 chart recorder.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_online.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @authors             jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 * @updated             10.5.11
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#ifndef DIS32_ONLINE_H
#define DIS32_ONLINE_H

#include "ec1_lib_types_vrs00715.h"
#include "dis32_def.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

/**
 * @brief Information about on-line chart recorder.
 */
typedef struct
{
  U16 nMaxItems;                        /**< Max. number of sampled variables */
  U16 nOptions;                         /**< DIS32 options */
  // bit0 - enables faster version: no U32's are allowed
  U16 nReserved1[2];
  U16 nActItems;                        /**< Actual number of sampled variables */
  U16 nReserved2[3];
} T_DIS_CHART_REC_INFO;

/**
 * @brief Sampled data and time stamp.
 */
typedef struct
{
  U32 nTStamp;                          /**< Time stamp [ms] */
#if defined(Q_DIS_CHR_DATA_16B)
  I16 aData[Q_DIS_N_CHR];               /**< Space for sampled data */
#else
  I32 aData[Q_DIS_N_CHR];               /**< Space for sampled data */
#endif
} T_DIS_CHART_REC;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

#endif

