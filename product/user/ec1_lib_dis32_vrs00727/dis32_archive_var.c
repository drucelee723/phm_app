/**
 * @file
 * @brief               DIS32 archive - variables
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_archive_var.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @authors             jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 * @updated             10.5.11
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------

#include <limits.h>

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#include "ec1_lib_types_vrs00715.h"
#include "dis32_archive.h"

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------
volatile U16  nErrF1Mem;      /**< Memory of error flag 1. */
volatile U16  nErrF2Mem;      /**< Memory of error flag 2. */
volatile U16  nErrF3Mem;      /**< Memory of error flag 3. */
volatile U16  nErrF4Mem;      /**< Memory of error flag 4. */
volatile U16  nErrF5Mem;      /**< Memory of error flag 5. */
volatile U16  nErrF6Mem;      /**< Memory of error flag 6. */
volatile U16  nWarF1Mem;      /**< Memory of warning flag 1. */
volatile U16  nWarF2Mem;      /**< Memory of warning flag 2. */
volatile U16  nWarF3Mem;      /**< Memory of warning flag 3. */
volatile U16  nWarF4Mem;      /**< Memory of warning flag 4. */
volatile U16  nWarF5Mem;      /**< Memory of warning flag 5. */
volatile U16  nWarF6Mem;      /**< Memory of warning flag 6. */
volatile U16  nInfF1Mem;      /**< Memory of information flag 1. */
volatile U16  nInfF2Mem;      /**< Memory of information flag 2. */

U32  nDISEventIndex;           /**< Index of current event from 0 to Q_DIS_N_EVENTS*/
U32  nDISEventTotalIndex;      /**< Index of current event from 0 to max not rollback */
U16  nDISEventNewIndex;        /**< flag when events reach  Q_DIS_N_EVENTS*/

U32  nDISSampleIndex;          /**< Index of current sample from 0 to Q_DIS_N_SAMPLES*/
U32  nDISSampleTotalIndex;     /**< Index of current sample from 0 to max not rollback */
U16  nDISSampleNewIndex;       /**< flag when sample reach  Q_DIS_N_SAMPLES*/

U32  nDISVarListIndex;         /**< Index of current varlist from 0 to Q_DIS_N_VARLIST*/
U32  nDISVarListTotalIndex;    /**< Index of current varlist from 0 to max not rollback */
U16  nDISVarListNewIndex;      /**< flag when varlist reach  Q_DIS_N_VARLIST*/

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

