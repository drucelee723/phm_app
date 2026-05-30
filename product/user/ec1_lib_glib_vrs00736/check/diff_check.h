/**
 * @file
 * @brief               Funkce pro vyhodnoceni rozdilu dvou hodnot s
 *                      casovou prodlevou (timeoutem).
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         diff_check.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              vaclav.malat@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __DIFF_CHECK_H__
#define __DIFF_CHECK_H__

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
  U16 nTimeout;         ///< Preset delay time of state change of error
  U16 nTimerOn_ctc;     ///< Delay timer of transition to active state of error
  U16 nTimerOff_ctc;    ///< Delay timer of transition to inactive state of error
  U16 nFlags;           ///< Flag of check state bit0->error is active
} T_SHIELDS_TIMER;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

Bool diffCheck_IsDiff(T_SHIELDS_TIMER *tShieldsTimer, U16 nCondition1, U16 nCondition2);
Bool diffCheck_IsDiffOnTime(T_SHIELDS_TIMER *tShieldsTimer, U16 nCondition1, U16 nCondition2);
void diffCheck_Init(T_SHIELDS_TIMER *tShieldsTimer, U16 nTimeout);
void diffCheck_ReInit(T_SHIELDS_TIMER *tShieldsTimer);
Bool diffCheck_Diff(T_SHIELDS_TIMER *tShieldsTimer, U16 nCondition1, U16 nCondition2);
Bool diffCheck_Same(T_SHIELDS_TIMER *tShieldsTimer, U16 nVar1, U16 nVar2, U16 nCondition);
Bool diffCheck_Conflict(T_SHIELDS_TIMER *tShieldsTimer, U16 nCondition1, U16 nCondition2);
#endif //__DIFF_CHECK_H__

