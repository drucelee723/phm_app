/**--------------------------------------------------------------------------
 * @file
 * @brief               GLIB atan.
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @author              frantisek.kosta@skoda.cz
 * @updated             2.5.11
-----------------------------------------------------------------------------*/

//---------------------------------------------------------------------------
// EC1 C0,1 Headers inclusions
//---------------------------------------------------------------------------
#include "../glib_global.h"
#include "math_sqrt.h"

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

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------
const U32 huge N_GLIB_SQRT_VERSION = Q_GLIB_GLOBAL_VERSION;

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Odmocnina - puleni intervalu
 * @param[in] AfQrt_i32
 * @param[in] AnSteps = maxi malni pocet kroku vypoctu odmocniny (bezne staci 14)
 * @param[in] AnMaxSqrt = odhad omezeni vysledku (bezne 20000)
 * @return = vraci odmocninu z AfQrt_i32
 */
I16 msqrt(I32 AfQrt_i32, I16 AnSteps, I16 AnMaxSqrt)
{
  register U16 nTmp1_u16, nTmp2_u16, nTmp3_u16, nTmp4_u16;

  if (AfQrt_i32 < 0)
  {
    AfQrt_i32 = -AfQrt_i32;
  }

  nTmp2_u16 = (U16)AfQrt_i32;

  if (AfQrt_i32 > 1)
  {
    nTmp3_u16 = 1;

    if (AfQrt_i32 > AnMaxSqrt)                   //Normovani prilis velkeho cisla
    {
      nTmp4_u16 = AnMaxSqrt;  //Sqrt nesmi byt vetsi nez AnMaxSqrt
    }
    else
    {
      nTmp4_u16 = (U16)AfQrt_i32;
    }

    for (nTmp1_u16 = 1; nTmp1_u16 < AnSteps; nTmp1_u16++)    //Pocet kroku konvergence
    {
      nTmp2_u16 = (nTmp3_u16 + nTmp4_u16) / 2;

      if (((U32)nTmp2_u16 * nTmp2_u16) > (U32)AfQrt_i32)
      {
        nTmp4_u16 = nTmp2_u16;
      }
      else
      {
        nTmp3_u16 = nTmp2_u16;
      }
    }
  }

  return ((I16)nTmp2_u16);
}

/**
 * @brief Odmocnina - newtonova metoda
 * @param[in] AfQrt_i32
 * @return = vraci odmocninu z AfQrt_i32
 */
/*
I16 msqrt_kunes(I32 AfQrt_i32)
{
  register U16 nTmp1 = 0, nTmp2 = 0, nTmp3;
  register U16 wBit = 0x8000;

  while(wBit > 0)
  {
    nTmp3 = nTmp1 + (wBit >> 1);

    if(*((U16 sdata*)&AfQrt_i32 + 1) >= nTmp3)
    {
      *((U16 sdata*)&AfQrt_i32 + 1) -= nTmp3;
      nTmp1 |= wBit;
    }

    if(nTmp2)
    {
      nTmp2--;
      *((U16 sdata*)&AfQrt_i32 + 1) -= nTmp3;
      nTmp1 |= wBit;
    }

    nTmp2 <<= 1;

    if(*((U16 sdata*)&AfQrt_i32 + 1) & 0x8000)
    { nTmp2 |= 1; }

    AfQrt_i32 <<= 1;
    wBit >>= 1;

    if(nTmp2 || AfQrt_i32 >= ((U32)nTmp1 << 16) + 0x8000LU)
    { nTmp1 |= 1; }
  }

  return(nTmp1);
}
*/

/**
 * @brief Odmocnina - puleni intervalu (optimalizovano pro ST10 MAC)
 * @param[in] AfQrt_i32
 * @param[in] AnSteps = maxi malni pocet kroku vypoctu odmocniny (bezne staci 14)
 * @param[in] AnMaxSqrt = odhad omezeni vysledku (bezne 20000)
 * @return = vraci odmocninu z AfQrt_i32
 */
#if defined(CPUTYPE_ST10)
#pragma MAC
I16 msqrt_mac(I32 AfQrt_i32, I16 AnSteps, I16 AnMaxSqrt)
{
  register U16 nTmp1_u16, nTmp2_u16, nTmp3_u16, nTmp4_u16;

  if (AfQrt_i32 < 0)
  {
    AfQrt_i32 = -AfQrt_i32;
  }

  nTmp2_u16 = (U16)AfQrt_i32;

  if (AfQrt_i32 > 1)
  {
    nTmp3_u16 = 1;

    if (AfQrt_i32 > AnMaxSqrt)                   //Normovani prilis velkeho cisla
    {
      nTmp4_u16 = AnMaxSqrt;  //Sqrt nesmi byt vetsi nez AnMaxSqrt
    }
    else
    {
      nTmp4_u16 = (U16)AfQrt_i32;
    }

    for (nTmp1_u16 = 1; nTmp1_u16 < AnSteps; nTmp1_u16++)    //Pocet kroku konvergence
    {
      nTmp2_u16 = (nTmp3_u16 + nTmp4_u16) / 2;

      if (((U32)nTmp2_u16 * nTmp2_u16) > (U32)AfQrt_i32)
      {
        nTmp4_u16 = nTmp2_u16;
      }
      else
      {
        nTmp3_u16 = nTmp2_u16;
      }
    }
  }

  return ((I16)nTmp2_u16);
}
#pragma MAC()
#endif

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

