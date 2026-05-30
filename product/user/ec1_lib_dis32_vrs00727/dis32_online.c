/**
 * @file
 * @brief               DIS32 chart recorder.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_online.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @authors             jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 * @updated             10.5.11
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------
#include <string.h>
#include <limits.h>

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------
#include "dis32.h"
#include "dis32_online.h"

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

#define Q_DIS_FAST_CHR          1      ///< Flag: fast version of chart-recorder is enabled

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

Q_DIS_CHARTREC_INIT

const U16 nDISChartMaxNum = Q_DIS_N_CHR;      /**< Maximal number of variables in an on-line chart. */

U32 nDISChartTimeBase;               /**< Time stamp for chart recorder */
U16 nDISChartEnable;                 /**< Enables or disables sampling */
U32 aDISChrAdr[Q_DIS_N_CHR];       /**< Array of pointers to data for recording (0 - do not sample) */
U32 aDISChrTyp[Q_DIS_N_CHR];       /**< Array of types information of recorded data */
T_DIS_CHART_REC_INFO aDISChrHead;  /**< Chart recorder information */
T_DIS_CHART_REC      aDISChartRec;  /**< Chart recorder data */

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
 * @brief Samples data for chart recorder.
 * @param[in] nPeriod Period (ms) in which this function is being called.
 */
void dis32ChartRec(U16 nPeriod)
{
  U16 nIndex;

  nDISChartTimeBase += nPeriod;
  //printf("%s[%d] nDISChartTimeBase=%d\n", __func__, __LINE__, nDISChartTimeBase);
  if (nDISChartEnable)
  {
    // Timestamp:
    aDISChartRec.nTStamp = nDISChartTimeBase;
    //printf("%s[%d] nActItems=%d\n", __func__, __LINE__, aDISChrHead.nActItems);
    // Loop over all active variables:
    for (nIndex = 0; nIndex < aDISChrHead.nActItems; nIndex++)    //67
    {
#if defined(Q_DIS_CHR_DATA_16B)
#if (CHAR_BIT == 8)

      if (aDISChrTyp[nIndex] & 1)
      {
        aDISChartRec.aData[nIndex] = (I16) * ((U8 *) aDISChrAdr[nIndex]);
      }
      else
#endif
      {
        aDISChartRec.aData[nIndex] = (I16) * ((U16 *) aDISChrAdr[nIndex]);
      }

#else
      //printf("%s[%d] aDISChrTyp[%d]=%d\n", __func__, __LINE__, nIndex, aDISChrTyp[nIndex]);
      //printf("[%d]%#x\n",nIndex, aDISChrAdr[nIndex]);
      // Test for the size of sampled variable:
      switch ((U16)aDISChrTyp[nIndex] & 0x0F)
      {
        case 2:
          aDISChartRec.aData[nIndex] = (I32) * ((U16 *) aDISChrAdr[nIndex]);
          break;

        case 4:
          aDISChartRec.aData[nIndex] = (I32) * ((U32 *) aDISChrAdr[nIndex]);
          break;
#if   (CHAR_BIT == 8)

        default:
          aDISChartRec.aData[nIndex] = (I32) * ((U8 *) aDISChrAdr[nIndex]);
          //printf("%s[%d]\n", __func__, __LINE__);
          break;
#elif (CHAR_BIT == 16)

        default:
          aDISChartRec.aData[nIndex] = (I32) * ((U16 *) aDISChrAdr[nIndex]);
          break;
#else
#error Unsupported byte size!
#endif
      }

#endif
    }
  }
}

/**
 * @brief Initializes variables of chart recorder.
 */
void dis32ChartRecInit(void)
{
  U16 nI;
  printf("%s[%d]\n", __func__, __LINE__);
  nDISChartTimeBase = 0;
  nDISChartEnable   = 1;
  memset(&aDISChrHead, 0, sizeof(aDISChrHead));
  aDISChrHead.nMaxItems = Q_DIS_N_CHR;
  aDISChrHead.nOptions  = 0;
#if defined(Q_DIS_CHR_DATA_16B)
  aDISChrHead.nOptions |= Q_DIS_FAST_CHR;
#endif

  for (nI = 0; nI < SIZEOF_ARRAY(aDISChartRecInit); nI++)
  {
    if((aDISChartRecInit[nI].nAddress != 0)&&
       ((aDISChartRecInit[nI].nSize == 1)||(aDISChartRecInit[nI].nSize == 2)||(aDISChartRecInit[nI].nSize == 4)))
       {
          aDISChrAdr[nI] = aDISChartRecInit[nI].nAddress;
          aDISChrTyp[nI] = aDISChartRecInit[nI].nSize;
          aDISChrHead.nActItems++;
       }
       else
       {
          aDISChrAdr[nI] = 0;
          aDISChrTyp[nI] = CHAR_BIT / 8;
       }
    
  }


  


  memset(&aDISChartRec, 0, sizeof(aDISChartRec));
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

