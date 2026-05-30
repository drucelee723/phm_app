/**
 * @file
 * @brief               Funkce pro vyhodnoceni zmeny hodnoty promenne
 *                      casovou prodlevou (timeoutem)
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"
 * @par "File:"         diff_check.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              vaclav.malat@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __LIFE_CHECK_H__
#define __LIFE_CHECK_H__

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
  U16 nState;           ///< Stav vyhodnocení - 1->čítač živosti aktivní 0->čítač živosti neaktivní|State of check - 1->lifetime counter is active 0->lifetime counter is inactive
  U16 nLifetimeOld;     ///< Předchozí hodnota čítače živosti pro zjistění změny|Last lifetime count to detect changes
  U16 nCheckCtc;        ///< Měření doby nečinnosti čítače živosti|Time measurement of lifetime counter inactivity
  U16 nTimeout;         ///< Timeout pro vyhodnocení nečinnosti čítače živosti|Timeout of lifetime counter inactivity detection
  U16 nLifetimeCnt;     ///< Počet změn čítače živosti pro vyhodnocení aktivního stavu|Count of lifetime counter changes for lifetime counter activity detection
} T_CHECK_LIFETIME;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

void lifeCheck_Init(T_CHECK_LIFETIME *tCheckLifetime, U16 nTimeout);
Bool lifeCheck_IsErr(T_CHECK_LIFETIME *tCheckLifetime, U16 nEnable, U16 nLifetimeAct);

#endif // __LIFE_CHECK_H__

