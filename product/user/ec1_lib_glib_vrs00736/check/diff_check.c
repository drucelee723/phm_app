/**
 * @file
 * @brief               Funkce pro vyhodnoceni rozdilu dvou hodnot s
 *                      casovou prodlevou (timeoutem)
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         diff_check.c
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

#include "ec1_lib_types_vrs00715.h"
#include "../glib_global.h"
#include "diff_check.h"

//---------------------------------------------------------------------------
// EC1 C2 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private symbolic constants definitions
//---------------------------------------------------------------------------
const U32 huge N_GLIB_DIFF_CHECK_VERSION = Q_GLIB_GLOBAL_VERSION;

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

/**
 * @brief Inicializuje casovac a nastavuje dobu zpozdeni.
 * @param tShieldsTimer Struktura casovace.
 * @param nTimeout Casove zpozdeni pro vyhodnoceni rozdilu dvou promennych.
 */
void diffCheck_Init(T_SHIELDS_TIMER *tShieldsTimer, U16 nTimeout)
{
  tShieldsTimer->nTimeout = nTimeout;
  tShieldsTimer->nTimerOn_ctc = 0;
  tShieldsTimer->nTimerOff_ctc = 0;
  tShieldsTimer->nFlags = 0;
}

/**
 * @brief Reinicializuje casovac - nastavy timeout a zrusi chybu casovace
 * @param tShieldsTimer Struktura casovace.
 */
void diffCheck_ReInit(T_SHIELDS_TIMER *tShieldsTimer)
{
  tShieldsTimer->nTimerOn_ctc = 0;
  tShieldsTimer->nTimerOff_ctc = 0;
  tShieldsTimer->nFlags = 0;
}

Bool diffCheck_Same(T_SHIELDS_TIMER *tShieldsTimer, U16 nVar1, U16 nVar2, U16 nCondition)
{
  Bool nRetVal = False;

  if ((nVar1 == nCondition) && (nVar2 == nCondition))
  {
    tShieldsTimer->nTimerOn_ctc = 0;

    if (tShieldsTimer->nTimerOff_ctc >= tShieldsTimer->nTimeout)
    {
      tShieldsTimer->nFlags |= 0x01;
    }
    else
    {
      tShieldsTimer->nTimerOff_ctc++;
    }
  }
  else
  {
    tShieldsTimer->nTimerOff_ctc = 0;
    tShieldsTimer->nFlags &= ~0x01;
  }

  if (tShieldsTimer->nFlags & 0x01)
  {
    nRetVal = True;
  }

  return nRetVal;
}

Bool diffCheck_Conflict(T_SHIELDS_TIMER *tShieldsTimer, U16 nCondition1, U16 nCondition2)
{
  Bool nRetVal = False;

  if (nCondition1 != nCondition2)
  {
    tShieldsTimer->nTimerOn_ctc = 0;

    if (tShieldsTimer->nTimerOff_ctc >= tShieldsTimer->nTimeout)
    {
      tShieldsTimer->nFlags |= 0x01;
    }
    else
    {
      tShieldsTimer->nTimerOff_ctc++;
    }
  }
  else
  {
    tShieldsTimer->nTimerOff_ctc = 0;
    tShieldsTimer->nFlags &= ~0x01;
  }

  if (tShieldsTimer->nFlags & 0x01)
  {
    nRetVal = True;
  }

  return nRetVal;
}


/**
 * @brief Funkce vraci diferenci mezi promennymi
 * @param tShieldsTimer Struktura casovace.
 * @param nCondition1 Promenna pro porovnani.
 * @param nCondition2 Promenna pro porovnani.
 * @return True Pokud se promenna 1 a 2 nerovna a ubehl timeout.
 */
Bool diffCheck_Diff(T_SHIELDS_TIMER *tShieldsTimer, U16 nCondition1, U16 nCondition2)
{
  Bool nRetVal = False;

  if (nCondition1 != nCondition2)
  {
    tShieldsTimer->nTimerOn_ctc = 0;

    if (tShieldsTimer->nTimerOff_ctc >= tShieldsTimer->nTimeout)
    {
      tShieldsTimer->nFlags &= ~0x01;
    }
    else
    {
      tShieldsTimer->nTimerOff_ctc++;
    }
  }
  else
  {
    tShieldsTimer->nTimerOff_ctc = 0;
    tShieldsTimer->nFlags |= 0x01;
  }

  if (tShieldsTimer->nFlags & 0x01)
  {
    nRetVal = True;
  }

  return nRetVal;
}

/**
 * @brief Funkce vraci diferenci mezi promennymi
 * @param tShieldsTimer Struktura casovace.
 * @param nCondition1 Promenna pro porovnani.
 * @param nCondition2 Promenna pro porovnani.
 * @return True Pokud se promenna 1 a 2 nerovna a ubehl timeout.
 */
Bool diffCheck_IsDiff(T_SHIELDS_TIMER *tShieldsTimer, U16 nCondition1, U16 nCondition2)
{
  Bool nRetVal = False;

  if (nCondition1 == nCondition2)
  {
    tShieldsTimer->nTimerOn_ctc = 0; //shodim casovac ktery nahazuje chyby

    //neni chyba - casovani
    if (tShieldsTimer->nTimerOff_ctc >= tShieldsTimer->nTimeout)
    {
      tShieldsTimer->nFlags &= ~0x01;
    }
    else
    {
      tShieldsTimer->nTimerOff_ctc++;
    }
  }
  else
  {
    tShieldsTimer->nTimerOff_ctc = 0; //shodim casovac ktery shazuje chyby

    if (tShieldsTimer->nTimerOn_ctc >= tShieldsTimer->nTimeout)
    {
      tShieldsTimer->nFlags |= 0x01;
    }
    else
    {
      tShieldsTimer->nTimerOn_ctc++;
    }
  }

  if (tShieldsTimer->nFlags & 0x01)
  {
    nRetVal = True;
  }

  return nRetVal;
}

/**
 * @brief Funkce vraci diferenci mezi promennymi
 * @param tShieldsTimer Struktura casovace.
 * @param nCondition1 Promenna pro porovnani.
 * @param nCondition2 Promenna pro porovnani.
 * @return True Pokud se promenna 1 a 2 nerovna a ubehl timeout - casovani na vzestupnou hranu
 *        tzn. pokud se signaly sobe nerovnaji bezi timeout. Po timeout je vracena hodnota 0
 * @return False Pokud se signaly rovnaji - ihned, neni zadny timeout
 */
Bool diffCheck_IsDiffOnTime(T_SHIELDS_TIMER *tShieldsTimer, U16 nCondition1, U16 nCondition2)
{
  Bool nRetVal = False;

  if (nCondition1 == nCondition2)
  {
    tShieldsTimer->nTimerOn_ctc = 0; //shodim casovac ktery nahazuje chyby
    //neni chyba - casovani
    tShieldsTimer->nFlags &= ~0x01;
  }
  else
  {
    tShieldsTimer->nTimerOff_ctc = 0; //shodim casovac ktery shazuje chyby

    if (tShieldsTimer->nTimerOn_ctc >= tShieldsTimer->nTimeout)
    {
      tShieldsTimer->nFlags |= 0x01;
    }
    else
    {
      tShieldsTimer->nTimerOn_ctc++;
    }
  }

  if (tShieldsTimer->nFlags & 0x01)
  {
    nRetVal = True;
  }

  return nRetVal;
}

