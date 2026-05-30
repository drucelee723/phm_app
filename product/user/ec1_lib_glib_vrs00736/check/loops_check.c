/**
 * @file
 * @brief               Knihovna pro mereni periody a delky smycek.
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"
 * @par "File:"         loops_check.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              vaclav.malat@skoda.cz
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#include "../glib_global.h"
#include "loops_check.h"

//---------------------------------------------------------------------------
// EC1 C2 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private symbolic constants definitions
//---------------------------------------------------------------------------
const U32 huge N_GLIB_LOOPS_CHECK_VERSION = Q_GLIB_GLOBAL_VERSION;

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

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
/*
 * Initialization of measurement.
 */
void loopsCheck_Init(T_LOOPS_CHECK *pLoopsCheck)
{
  pLoopsCheck->nLength = 0;
  pLoopsCheck->nLengthMax = 0;
  pLoopsCheck->nLengthMin = 0xFFFF;
  pLoopsCheck->nPeriod = 0;
  pLoopsCheck->nPeriodMax = 0;
  pLoopsCheck->nPeriodMin = 0xFFFF;
  pLoopsCheck->nState = 0;
  pLoopsCheck->nPeriodOld = 0;
  pLoopsCheck->nLengthOld = 0;
}
/*
 * A function to calculate your call period based on a given time nTime
 */
void loopsCheck_Period(T_LOOPS_CHECK *pLoopsCheck, U16 nTime)
{
  pLoopsCheck->nPeriod = nTime - pLoopsCheck->nPeriodOld;
  pLoopsCheck->nPeriodOld = nTime;
  pLoopsCheck->nLengthOld = nTime;

  //Evaluation of minimum and maximum
  if (pLoopsCheck->nState & 0x01)
  {
    if (pLoopsCheck->nPeriod > pLoopsCheck->nPeriodMax)
    {
      pLoopsCheck->nPeriodMax = pLoopsCheck->nPeriod;
    }

    if (pLoopsCheck->nPeriod < pLoopsCheck->nPeriodMin)
    {
      pLoopsCheck->nPeriodMin = pLoopsCheck->nPeriod;
    }
  }

  pLoopsCheck->nState |= 0x01;
}
/*
 * The function calculates the time between calling loopsCheck_Period based on nTime
 */
void loopsCheck_Length(T_LOOPS_CHECK *pLoopsCheck, U16 nTime)
{
  pLoopsCheck->nLength = nTime - pLoopsCheck->nLengthOld;

  if (pLoopsCheck->nState & 0x02)
  {
    if (pLoopsCheck->nLength > pLoopsCheck->nLengthMax)
    {
      pLoopsCheck->nLengthMax = pLoopsCheck->nLength;
    }

    if (pLoopsCheck->nLength < pLoopsCheck->nLengthMin)
    {
      pLoopsCheck->nLengthMin = pLoopsCheck->nLength;
    }
  }

  pLoopsCheck->nState |= 0x02;
}
//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------
