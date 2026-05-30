/**
 * @file
 * @brief               Funkce pro vyhodnoceni zmeny hodnoty promenne
 *                      casovou prodlevou (timeoutem)
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"
 * @par "File:"         life_check.c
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
#include "life_check.h"

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------
#define Q_LIFETIME_NUM (1) //Pocet zmen lifetimu pro vyhodnoceni komunikace OK
//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------
const U32 huge N_GLIB_LIFE_CHECK_VERSION = Q_GLIB_GLOBAL_VERSION;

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
 * @brief Inicializace struktury pro vyhodnoceni lifetimu.
 * @param tCheckLifetime Struktura pro porovnavani lifetimu.
 * @param nTimeout Timeout pro vyhodnoceni zmeny. Znamena to pocet volani procedury lifeCheck_IsErr
 *                 nez dojde k vyhodnoceni poruchy.
 */
void lifeCheck_Init(T_CHECK_LIFETIME *tCheckLifetime, U16 nTimeout)
{
  tCheckLifetime->nState = 0;
  tCheckLifetime->nLifetimeOld = 0;
  tCheckLifetime->nCheckCtc = 0;
  tCheckLifetime->nTimeout  = nTimeout;
  tCheckLifetime->nLifetimeCnt = 0;
}

/**
 * @brief Funkce vyhodnocuje zmenu promenne.
 * @param tCheckLifetime Struktura pro porovnavani lifetimu.
 * @param nEnable Povoleni vyhodnoceni.
 * @param nLifetimeAct Promenna u ktere ma byt vyhodnocena zmena.
 * @return True Pokud se promenna nezmenila N pruchody (nastaveno dle timeout) nebo je nEnable = 0
 */
Bool lifeCheck_IsErr(T_CHECK_LIFETIME *tCheckLifetime, U16 nEnable, U16 nLifetimeAct)
{
  Bool nRetVal = True;

  if (nEnable)
  {
    //kontrola obcerstvovani lifetime - v prenasenych datech - musi byt pomaleji nez perioda zpravy!:
    if (tCheckLifetime->nLifetimeOld != nLifetimeAct)
    {
      tCheckLifetime->nCheckCtc = 0;

      if (tCheckLifetime->nLifetimeCnt >= Q_LIFETIME_NUM)
      {
        tCheckLifetime->nState  = 1;
      }
      else
      {
        tCheckLifetime->nLifetimeCnt++;
      }
    }
    else
    {
      if (tCheckLifetime->nCheckCtc++ >= tCheckLifetime->nTimeout)
      {
        tCheckLifetime->nCheckCtc = 0;
        tCheckLifetime->nState = 0;
        tCheckLifetime->nLifetimeCnt = 0;
      }
    }

    tCheckLifetime->nLifetimeOld = nLifetimeAct;
  }
  else
  {
    tCheckLifetime->nCheckCtc = 0;
    tCheckLifetime->nState = 0;
    tCheckLifetime->nLifetimeCnt = 0;
  }

  if (tCheckLifetime->nState & 0x01)
  {
    nRetVal = False;
  }

  return nRetVal;
}
