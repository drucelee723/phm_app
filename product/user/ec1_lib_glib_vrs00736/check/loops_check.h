/**
 * @file
 * @brief               Knihovna pro mereni periody a delky smycek.
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"
 * @par "File:"         loops_check.h
 * @par "Charset:"      UTF-8
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              vaclav.malat@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __LOOPS_CHECK_H__
#define __LOOPS_CHECK_H__

#include "ec1_lib_types_vrs00715.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

typedef struct
{
  U16 nPeriod;          ///< Perioda|Period
  U16 nPeriodMin;       ///< Minimal period
  U16 nPeriodMax;       ///< Maximal period
  U16 nLength;          ///< Running time
  U16 nLengthMin;       ///< Minimal running time
  U16 nLengthMax;       ///< Maximal running time
  U16 nState;           ///< State
  U16 nPeriodOld;       ///< Period measurement - last time
  U16 nLengthOld;       ///< Running time measurement - start time
} T_LOOPS_CHECK;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

void loopsCheck_Init(T_LOOPS_CHECK *pLoopsCheck);
void loopsCheck_Period(T_LOOPS_CHECK *pLoopsCheck, U16 nTime);
void loopsCheck_Length(T_LOOPS_CHECK *pLoopsCheck, U16 nTime);

#endif // __LOOPS_CHECK_H__

