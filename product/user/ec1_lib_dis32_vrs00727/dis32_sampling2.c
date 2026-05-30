/**
 * @file
 * @brief               DIS32 sampling component - second sampling routine.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_sampling2.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @authors             jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 * @updated             12-13.5.11
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------

#include <limits.h>

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------

#include "dis32.h"
#include "dis32_sampling.h"

#if defined(Q_DIS_SAMPL2_RT_EN)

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

U32 __NEAR_DATA_MODEL__ nDisVz2IndexOld;

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

void dis32SamplingSlowSaveVal(U32 AnIndex);

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Samples variables to a circular buffer - second sampling routine.
 */
void dis32SamplingSlowFce(void)
{
#if Q_DIS_N_PM2_OFF < Q_DIS_N_PM

  // Sampling routine:
  if (!nDISSampleStat)                         //Povoleni vzorkovani
  {
    U16 nPeriod_u16 = DIS_Sampling.aPeriod[Q_DIS_N_PM2_OFF];

    // Kontrola minimalni periody:
    // Minimalni perioda vzorkovani je jiz dana periodou smycky kde se vola druha vzorkovaci rutina.
    // Pokud je zadana perioda mensi nez perioda volani druhe vzorkovaci rutiny, opravi se.
    // Druha vzorkovaci rutina zatim nepodporuje ruznou periodu vzorkovani. Vsechny promenne zpracovavane
    // v druhe vzorkovaci rutine se sjednoti na periodu podle prvni promenne.
    if (((nPeriod_u16 + 1) % Q_DIS_SAMPL2_INDEX_DIV) > 0)
    {
      U16 nI_u16;

      nPeriod_u16 = ((nPeriod_u16 + 1) / Q_DIS_SAMPL2_INDEX_DIV) * Q_DIS_SAMPL2_INDEX_DIV;

      if (nPeriod_u16 < Q_DIS_SAMPL2_INDEX_DIV)
      {
        nPeriod_u16 = Q_DIS_SAMPL2_INDEX_DIV;
      }

      nPeriod_u16--;

      for (nI_u16 = Q_DIS_N_PM2_OFF; nI_u16 < Q_DIS_N_PM; nI_u16++)
      {
#if (CHAR_BIT == 16)
        DIS_Sampling.aPeriod[nI_u16] = (U16) nPeriod_u16;
#else
        DIS_Sampling.aPeriod[nI_u16] = (U8) nPeriod_u16;
#endif
      }
    }

    // Obsluzna rutina pro "dlouhe" vzorky (1 velicina ma vice nez 16b hodnot):
    // ************************************************************************
    if (*((U16 *)&DIS_SamplingHead.nSamplesCount + 1) != 0)
    {
      //Pokud uplynula perioda vzorkovani
      if (DIS_PomPer[Q_DIS_N_PM2_OFF] >= nPeriod_u16)
      {
        U16 nJ_u16;
        U32 nI_u32;
        U32 nIndexNew_u32;

        DIS_PomPer[Q_DIS_N_PM2_OFF] = 0;

        nIndexNew_u32 = DIS_SamplingHead.nSamplesIndex / (nPeriod_u16 + 1);

        //Ulozeni hodnot - reset hlavniho indexu probehl:
        if (nDisVz2IndexOld > nIndexNew_u32)
        {
          //Ulozi se vsechny hodnoty do srovnani indexu VZ2 a hlavniho indexu, ale maximalne 5 - normalne by to mela
          //byt jen jedna hodnota ale je nutne vzit v uvahu moznost casovych hazardu, protoze obe samplovaci rutiny
          //bezi v jinych urovnich:
          //Ulozeni hodnot - od aktualniho indexu VZ2 do konce bufferu:
          for (nI_u32 = nDisVz2IndexOld + 1, nJ_u16 = 0; nI_u32 < DIS_SamplingHead.nSamplesCount / (nPeriod_u16 + 1) && nJ_u16 < 5; nI_u32++, nJ_u16++)
          {
            dis32SamplingSlowSaveVal(nI_u32);
          }

          //Ulozeni hodnot - od zacatku bufferu do hlavniho indexu:
          for (nI_u32 = 0, nJ_u16 = 0; nI_u32 <= nIndexNew_u32 && nJ_u16 < 5; nI_u32++, nJ_u16++)
          {
            dis32SamplingSlowSaveVal(nI_u32);
          }
        }
        //Ulozeni hodnot - reset hlavniho indexu jeste NEprobehl:
        else
        {
          //Ulozeni hodnot - od indexu VZ2 do hlavniho indexu:
          for (nI_u32 = nDisVz2IndexOld + 1, nJ_u16 = 0; nI_u32 <= nIndexNew_u32 && nJ_u16 < 5; nI_u32++, nJ_u16++)
          {
            dis32SamplingSlowSaveVal(nI_u32);
          }
        }

        nDisVz2IndexOld = nIndexNew_u32;
      }

      DIS_PomPer[Q_DIS_N_PM2_OFF] += Q_DIS_SAMPL2_INDEX_DIV;
    }

    // Obsluzna rutina pro "kratke" vzorky (1 velicina ma do 16b hodnot):
    // ******************************************************************
    else
    {
      if (DIS_PomPer[Q_DIS_N_PM2_OFF] >= nPeriod_u16)
      {
        U16 nJ_u16;
        U16 nI_u16;
        U16 nIndexNew_u16;

        DIS_PomPer[Q_DIS_N_PM2_OFF] = 0;

        nIndexNew_u16 = (U16)DIS_SamplingHead.nSamplesIndex / (nPeriod_u16 + 1);

        //Ulozeni hodnot - reset hlavniho indexu probehl:
        if ((U16)nDisVz2IndexOld > nIndexNew_u16)
        {
          //Ulozi se vsechny hodnoty do srovnani indexu VZ2 a hlavniho indexu, ale maximalne 5 - normalne by to mela
          //byt jen jedna hodnota ale je nutne vzit v uvahu moznost casovych hazardu, protoze obe samplovaci rutiny
          //bezi v jinych urovnich:
          //Ulozeni hodnot - od aktualniho indexu VZ2 do konce bufferu:
          for (nI_u16 = (U16)nDisVz2IndexOld + 1, nJ_u16 = 0; nI_u16 < (U16)DIS_SamplingHead.nSamplesCount / (nPeriod_u16 + 1) && nJ_u16 < 5; nI_u16++, nJ_u16++)
          {
            dis32SamplingSlowSaveVal(nI_u16);
          }

          //Ulozeni hodnot - od zacatku bufferu do hlavniho indexu:
          for (nI_u16 = 0, nJ_u16 = 0; nI_u16 <= nIndexNew_u16 && nJ_u16 < 5; nI_u16++, nJ_u16++)
          {
            dis32SamplingSlowSaveVal(nI_u16);
          }
        }
        //Ulozeni hodnot - reset hlavniho indexu jeste NEprobehl:
        else
        {
          //Ulozeni hodnot - od indexu VZ2 do hlavniho indexu:
          for (nI_u16 = (U16)nDisVz2IndexOld + 1, nJ_u16 = 0; nI_u16 <= nIndexNew_u16 && nJ_u16 < 5; nI_u16++, nJ_u16++)
          {
            dis32SamplingSlowSaveVal(nI_u16);
          }
        }

        *((U16*)&nDisVz2IndexOld) = nIndexNew_u16;
      }

      DIS_PomPer[Q_DIS_N_PM2_OFF] += Q_DIS_SAMPL2_INDEX_DIV;
    }
  }

#endif
}


/**
 * @brief Initialization of sampling-related variables.
 */
void dis32SamplingSlowFce_init(void)
{
  nDisVz2IndexOld = 0;
}


//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Sampling routine:
 */
void dis32SamplingSlowSaveVal(U32 AnIndex)
{
  U16 nI_u16;
  I32 nAddress_u32;

  // Druha vzorkovaci rutina zatim nepodporuje ruznou periodu vzorkovani - viz. popis na zacatku
  // 'dis32SamplingSlowFce'.

  // Loop over all sampled variables - fast version - different period not supported or (and) only 16b variables allowed:
  for (nI_u16 = Q_DIS_N_PM2_OFF; nI_u16 < Q_DIS_N_PM; nI_u16++)
  {
    // Zero address = variable not defined:
    if ((nAddress_u32 = DIS_Sampling.aAddress[nI_u16]) != 0)
    {
#if defined(Q_DIS_SAMPL_RT_FAST_16B)
      *((U16 *) (DIS_SamlingBuffStart + DIS_aSamplBuffStart[nI_u16] + (AnIndex * sizeof(U16)))) = *((U16 *) nAddress_u32);
#else

      // Test velikosti vzorkovane promenne:
      switch (DIS_Sampling.aLength[nI_u16])
      {
        // Poradi 4,2,1 je nejoptimalnejsi - prekladac prvni testuje case 2 => short
        case  4:                                 // 4 bytes (32 bits)
          *((U32 *) (DIS_SamlingBuffStart + DIS_aSamplBuffStart[nI_u16] + (AnIndex * sizeof(U32)))) = *((U32 *) nAddress_u32);
          break;

        case  2:                               // 2 bytes (16 bits)
#if (CHAR_BIT == 16)
        default:
#endif
          *((U16 *) (DIS_SamlingBuffStart + DIS_aSamplBuffStart[nI_u16] + (AnIndex * sizeof(U16)))) = *((U16 *) nAddress_u32);
          break;
#if (CHAR_BIT == 8)

        default:                               // 1 byte (8 bits)
          *((U8  *) (DIS_SamlingBuffStart + DIS_aSamplBuffStart[nI_u16] + (AnIndex * sizeof(U8)))) = *((U8  *) nAddress_u32);
          break;
#endif
      }

#endif
    }
  }
}

#endif

