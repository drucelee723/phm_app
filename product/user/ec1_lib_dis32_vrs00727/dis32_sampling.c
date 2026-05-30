/**
 * @file
 * @brief               DIS32 sampling component.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_sampling.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @authors             jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 *
 * @updated             10.5.11-11.10.13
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
#include "dis32_archive.h"
#include "dis32_sampling.h"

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
/*lint --e{528} not in the RAM*/

Q_DIS_SAMPLING_INIT

const I16 nDISSampleNum         = Q_DIS_N_PM;                   /**< Maximal number of sampled variables */
const U32 nDISSampleBuffSize    = (U32) Q_DIS_SAMPL_BUFF_SIZE;  /**< Sampling buffer size [B] */
const U16 nDISSampleBasicTime   = Q_DIS_SAMPL_PER;              /**< Sampling period */
const U16 nDisSampleOverLap     = (U16)((100L * Q_DIS_SAMPL_OVERLAP) / Q_DIS_SAMPL_PER);        /**< Sampling overlap */

U16 nDISEnableSampling;          /**< Enables sampling */
U16 nDISSampleStat;              /**< Is set to 1 when sampling is finished; enables sampling. */
U16 nDISSampleStop;              /**< Stops sampling with overlap. */
U16 nDISSampleInitOK;            /**< Set to 1 after successfull check of length of sampling buffer. */
U16 nDisSampleMaxCnt;            /**< Number of samples for overlap. */
U16 nDisSampleCnt;               /**< Counter of overlapping samples. */
U16 nDISArchiveMemErr;           /**< Stop sampling if external error in memory occured*/

U16 nDISStopCondition;            /**< Stop-condition is set */
U16 nDISStopConditionType;        /**< Type of stop-condition */
U16 nDISVar1Type;                 /**< Type of variable 1 */
U16 nDISVar2Type;                 /**< Type of variable 2 */
U32 nDISVar1Add;                  /**< Address of variable 1 */
U32 nDISVar2Add;                  /**< Address of variable 2 */
I32 nDISConstVar;                 /**< Constant value */

T_DIS_SAMPLING_INFO DIS_SamplingHead;  /**< General sampling information */
T_DIS_SAMPLING      DIS_Sampling;      /**< Information about sampled variables */

U16 DIS_PomPer[Q_DIS_N_PM];            /**< ...for sampling at given period */
U32 DIS_aSamplBuffStart[Q_DIS_N_PM];   /**< Array for addresses of sampling buffers. */
#if !defined(Q_DIS_SAMPL_RT_FAST_16B) && !defined(Q_DIS_SAMPL_RT_FAST_PER)
U32 DIS_aIndexInternal[Q_DIS_N_PM];    /**< Array of sampling periods (0 = sample in each period, 1 = sample in every second period, ...). */
//U32 DIS_aIndexInternalStart[Q_DIS_N_PM];    /**< Array of sampling periods (0 = sample in each period, 1 = sample in every second period, ...). */
// U32  DIS_aIndexInternalMax[Q_DIS_N_PM];    /**< Array of sampling periods (0 = sample in each period, 1 = sample in every second period, ...). */
#endif

U16 nDISSampleOption;
U8  bOverLapDlyToBufEnd;       /**< pro-long overlap duration untill sample whole buffer*/
U16 nSamplingOverlapOffset;    /**< compensation offset value for overlap display on dismon*/

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

/**
 * @brief Internal variable. Copy of sampling-enable signal. It is used for detection
 *        of situation that sampling information has been changed by DISShow.
 */
static U16  fDisSamplingEnable;

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

static U32  dis32InitSamplingBuffers(void);
static U16  dis32AvgBytesPerCycle(F32 *pBytesPerCycle);
static U32  dis32RoundUp(F32 nNumber);
static U16  dis32ConvertType(U16 AnType1);

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------

/**
 * Samples variables to a circular buffer.
 */
void dis32SamplingFast(void)
{
  // Sampling:
  // *********
  /* following if-else condition stops sampling when given
   * time from DIS_Stop activation is reached: */
  if (!nDISSampleStop)
  {
    nDisSampleCnt  = nDisSampleMaxCnt;
    nDISSampleStat = (!fDisSamplingEnable || !nDISEnableSampling);
  }
  else
  {
    if (nDisSampleCnt > 0)
    {
      nDisSampleCnt--;
      nDISSampleStat = (!fDisSamplingEnable || !nDISEnableSampling);
    }
    else
    {
      if(bOverLapDlyToBufEnd == 0)
      {
        dis32EventServiceFinish();
      }
      else
      {
        nSamplingOverlapOffset++;
      }
    }
  }

  /* Sampling routine: */
  if (!nDISSampleStat)
  {
    U16 nI_u16;
    U32 nAddress_u32;

#if defined(Q_DIS_SAMPL_RT_FAST_16B) || defined(Q_DIS_SAMPL_RT_FAST_PER)

    // Loop over all sampled variables - fast version - different period not supported or (and) only 16b variables allowed:
    for (nI_u16 = 0; nI_u16 < Q_DIS_N_PM2_OFF; nI_u16++)
    {
      // Zero address = variable not defined:
      if ((nAddress_u32 = DIS_Sampling.aAddress[nI_u16]) != 0)
      {
#if defined(Q_DIS_SAMPL_RT_FAST_16B)
        *((U16 *) (DIS_SamlingBuffStart + DIS_aSamplBuffStart[nI_u16] + (DIS_SamplingHead.nSamplesIndex * sizeof(U16)))) = *((U16 *) nAddress_u32);
#else

        // Check for size of the variable:
        switch (DIS_Sampling.aLength[nI_u16])
        {
          // Sequence 4, 2, 1 is optimal - the compiler tests case 2 (short) as the first
          case  4:                               // 4 bytes (32 bits)
            *((U32 *) (DIS_SamlingBuffStart + DIS_aSamplBuffStart[nI_u16] + (DIS_SamplingHead.nSamplesIndex) * sizeof(U32))) = *((U32 *) nAddress_u32);
            break;

          case  2:                               // 2 bytes (16 bits)
#if (CHAR_BIT == 16)
          default:
#endif
            *((U16 *) (DIS_SamlingBuffStart + DIS_aSamplBuffStart[nI_u16] + ((DIS_SamplingHead.nSamplesIndex) * sizeof(U16)))) = *((U16 *) nAddress_u32);
            break;
#if (CHAR_BIT == 8)

          default:                               // 1 byte (8 bits)
            *((U8  *) (DIS_SamlingBuffStart + DIS_aSamplBuffStart[nI_u16] + ((DIS_SamplingHead.nSamplesIndex) * sizeof(U8)))) = *((U8  *) nAddress_u32);
            break;
#endif
        }

#endif
      }
    }

#else

    // Loop over all sampled variables - standard version - different period supported and 8b,16b,32b variables allowed:
    for (nI_u16 = 0; nI_u16 < Q_DIS_N_PM; nI_u16++)
    {
      // Zero address = variable not defined:
      nAddress_u32 = DIS_Sampling.aAddress[nI_u16];

      if (nAddress_u32 != 0)
      {
        if (DIS_PomPer[nI_u16] >= DIS_Sampling.aPeriod[nI_u16])
        {
          DIS_PomPer[nI_u16] = 0;

          // Check for size of the variable:
          switch (DIS_Sampling.aLength[nI_u16])
          {
            // Sequence 4, 2, 1 is optimal - the compiler tests case 2 (short) as the first
            case  4:                             // 4 bytes (32 bits)
              *((U32 *) (DIS_SamlingBuffStart + DIS_aSamplBuffStart[nI_u16]) + DIS_aIndexInternal[nI_u16]) = *((U32 *) nAddress_u32);
              break;

            case  2:                             // 2 bytes (16 bits)
#if (CHAR_BIT == 16)
            default:
#endif
              *((U16 *) (DIS_SamlingBuffStart + DIS_aSamplBuffStart[nI_u16]) + DIS_aIndexInternal[nI_u16]) = *((U16 *) nAddress_u32);
              break;
#if (CHAR_BIT == 8)

            default:                             // 1 byte (8 bits)
              *((U8  *) (DIS_SamlingBuffStart + DIS_aSamplBuffStart[nI_u16]) + DIS_aIndexInternal[nI_u16]) = *((U8  *) nAddress_u32);
              break;
#endif
          }

          DIS_aIndexInternal[nI_u16] ++;
        }
        else
        {
          DIS_PomPer[nI_u16]++;
        }
      }
    }

#endif

    // Jump to the beginning of sampling buffer:
    DIS_SamplingHead.nSamplesIndex++;
    if (DIS_SamplingHead.nSamplesIndex >= DIS_SamplingHead.nSamplesCount)
    {
#if !defined(Q_DIS_SAMPL_RT_FAST_16B) && !defined(Q_DIS_SAMPL_RT_FAST_PER)
      U16 nI1_u16;

      for (nI1_u16 = 0; nI1_u16 < Q_DIS_N_PM; nI1_u16++)
      {
        DIS_aIndexInternal[nI1_u16] = 0;
      }

#endif
      DIS_SamplingHead.nSamplesIndex = 0;
      bOverLapDlyToBufEnd = 0;
    }
  }

  // Test for meeting the stop-condition:
  //*************************************
  if (nDISStopCondition)
  {
    I32 nValue1_i32;
    I32 nValue2_i32;

    // Value of the first variable:
    switch (nDISVar1Type & (Q_SC_SIGNED | Q_SC_U8 | Q_SC_U16 | Q_SC_U32))
    {
#if(CHAR_BIT == 8)

      case Q_SC_SIGNED | Q_SC_U8:
        nValue1_i32 = *((I8  *) nDISVar1Add);
        break;

      case               Q_SC_U8:
        nValue1_i32 = *((U8  *) nDISVar1Add);
        break;
#endif

      case Q_SC_SIGNED | Q_SC_U16:
        nValue1_i32 = *((I16 *) nDISVar1Add);
        break;

      case               Q_SC_U16:
        nValue1_i32 = *((U16 *) nDISVar1Add);
        break;

      case Q_SC_SIGNED | Q_SC_U32:
        nValue1_i32 = *((I32 *) nDISVar1Add);
        break;

      case               Q_SC_U32:
        nValue1_i32 = (I32)(*((U32 *) nDISVar1Add));
        break;

      default:
        nValue1_i32 = 0;
        break;
    }

    // Value of the second variable:
    if (nDISVar2Add)
    {
      switch (nDISVar2Type & (Q_SC_SIGNED | Q_SC_U8 | Q_SC_U16 | Q_SC_U32))
      {
#if(CHAR_BIT == 8)

        case Q_SC_SIGNED | Q_SC_U8:
          nValue2_i32 = *((I8  *) nDISVar2Add);
          break;

        case               Q_SC_U8:
          nValue2_i32 = *((U8  *) nDISVar2Add);
          break;
#endif

        case Q_SC_SIGNED | Q_SC_U16:
          nValue2_i32 = *((I16 *) nDISVar2Add);
          break;

        case               Q_SC_U16:
          nValue2_i32 = *((U16 *) nDISVar2Add);
          break;

        case Q_SC_SIGNED | Q_SC_U32:
          nValue2_i32 = *((I32 *) nDISVar2Add);
          break;

        case               Q_SC_U32:
          nValue2_i32 = (I32)(*((U32 *) nDISVar2Add));
          break;

        default:
          nValue2_i32 = 0;
          break;
      }
    }
    else
    {
      nValue2_i32 = nDISConstVar;
    }

    //Test podle typu zadane podminky:
    switch (nDISStopConditionType)
    {
      case Q_SC_EQUAL:
        if (nValue1_i32 == nValue2_i32)
        {
          nDISSampleStop = 1;
        }

        break;

      case Q_SC_NEQUAL:
        if (nValue1_i32 != nValue2_i32)
        {
          nDISSampleStop = 1;
        }

        break;

      case Q_SC_GREATER:
        if (nValue1_i32 >  nValue2_i32)
        {
          nDISSampleStop = 1;
        }

        break;

      case Q_SC_GREATEREQ:
        if (nValue1_i32 >= nValue2_i32)
        {
          nDISSampleStop = 1;
        }

        break;

      case Q_SC_LESS:
        if (nValue1_i32 <  nValue2_i32)
        {
          nDISSampleStop = 1;
        }

        break;

      case Q_SC_LESSEQ:
        if (nValue1_i32 <= nValue2_i32)
        {
          nDISSampleStop = 1;
        }

        break;

      case Q_SC_BITSET:
        if (nValue1_i32 & nValue2_i32)
        {
          nDISSampleStop = 1;
        }

        break;

      case Q_SC_BITCLEAR:
        if ((nValue1_i32 & nValue2_i32) == 0)
        {
          nDISSampleStop = 1;
        }

        break;

      default:
        /* intentionally left empty */
        break;
    }
  }
}

/**
 * Samples variables to a circular buffer - second sampling routine and sampling enable process.
 */
void dis32SamplingSlow(void)
{
  // Check whether the sampling has been started from PC:
  // ****************************************************
  if (!fDisSamplingEnable && nDISEnableSampling)
  {
    dis32SamplingFastReinit();
  }

  fDisSamplingEnable = nDISEnableSampling;

  //Call second sampling routine (when enabled):
#if defined(Q_DIS_SAMPL2_RT_EN)
  dis32SamplingSlowFce();
#endif
}

/**
 * @brief Initialization of sampling-related variables.
 */
void dis32SamplingInit(void)
{
  printf("%s[%d]\n", __func__, __LINE__);
#if 1
  //Sampling head:
  DIS_SamplingHead.nSamplingBuffSize = (U32) Q_DIS_SAMPL_BUFF_SIZE;
  DIS_SamplingHead.nMaxItems         = Q_DIS_N_PM;
  DIS_SamplingHead.nPeriod           = Q_DIS_SAMPL_PER;
  DIS_SamplingHead.nOptions          = 0;
#if defined(Q_DIS_SAMPL_RT_FAST_16B)
  DIS_SamplingHead.nOptions |= 0x10;
#endif
#if defined(Q_DIS_SAMPL_RT_FAST_PER)
  DIS_SamplingHead.nOptions |= 0x20;
#endif
#if defined(Q_DIS_SAMPL2_RT_EN)
  DIS_SamplingHead.nOptions |= 0x100;
#endif
  DIS_SamplingHead.nSamplesCount = dis32InitSamplingBuffers();
  DIS_SamplingHead.nSamplesIndex = 0;
  DIS_SamplingHead.nOverLap      = (U16)((100UL * Q_DIS_SAMPL_OVERLAP) / Q_DIS_SAMPL_PER);

  //Control variables:
  nDISEnableSampling      = nDISSampleInitOK;
  fDisSamplingEnable      = 0;
  nDISSampleStat          = 0;
  nDISSampleStop          = 0;
  nDisSampleMaxCnt        = DIS_SamplingHead.nOverLap;
  nDisSampleCnt           = 0;
  nDISArchiveMemErr       = 0;
  nDISSampleOption        = DIS_SamplingHead.nOptions;
  //Stop-condition function:
  nDISStopCondition       = 0;
  nDISStopConditionType   = 0;
#if(CHAR_BIT == 16)
  nDISVar1Type    = Q_SC_U16;
  nDISVar2Type    = Q_SC_U16;
#else
  nDISVar1Type    = Q_SC_U8;
  nDISVar2Type    = Q_SC_U8;
#endif
  nDISVar1Add    = 0;
  nDISVar2Add    = 0;
  nDISConstVar   = 0;

#if defined(Q_DIS_SAMPL2_RT_EN)
  dis32SamplingSlowFce_init();
#endif
#endif
}


//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Fast reinit of sampling buffers.
 */
void dis32SamplingFastReinit(void)
{
  U16 nI_u16;
  
  bOverLapDlyToBufEnd = 1;
  nSamplingOverlapOffset = 0;
  nDISSampleStop = 0;
  nDISSampleStat = 0;
  nDisSampleCopyInProgress = 0;
  DIS_SamplingHead.nSamplesIndex = 0;

  for (nI_u16 = 0; nI_u16 < Q_DIS_N_PM; nI_u16++)
  {
#if !defined(Q_DIS_SAMPL_RT_FAST_16B) && !defined(Q_DIS_SAMPL_RT_FAST_PER)
    DIS_aIndexInternal[nI_u16] = 0;
#endif
#if (CHAR_BIT == 8)
    DIS_aSamplBuffStart[nI_u16] = DIS_Sampling.aAddrBuff[nI_u16];  //!!!! finish control
#else
// to be finished @hrx
#error not support right now
    // DIS_aSamplBuffStart[nI_u16] = (U32)DIS_VzBuff + (DIS_Sampling.aAddrBuff[nI_u16] - (U32)DIS_VzBuff) / (CHAR_BIT / 8);
#endif
  }
}

/**
 * @brief Counts beginnings of sampling subbuffers.
 * @return Number of samples per variable and sampling period equal to one.
 */
static U32 dis32InitSamplingBuffers(void)
{
  U16 nI_u16;
  U32 nAdr_u32;
  U32 nTmp_u32;
  static F32 nFloatTmp_f32;                      // must be static because of C166!
#if defined(Q_DIS_SAMPL_RT_FAST_16B)
  Bool fSanityOK = True;
#endif
  // average number of bytes per sampling period:
  nTmp_u32   = dis32AvgBytesPerCycle(&nFloatTmp_f32);
  // number of bytes needed for sampling period (average) and one variable:
  nFloatTmp_f32 = nFloatTmp_f32 / nTmp_u32;
  // samples per variable:
  nTmp_u32   = (U32)((F32)(Q_DIS_SAMPL_BUFF_SIZE - nTmp_u32 * Q_ADDRESS_ROUNDING) / nFloatTmp_f32 / nTmp_u32);

  nAdr_u32 = 0;//(U32)DIS_VzBuff;

  for (nI_u16 = 0; nI_u16 < Q_DIS_N_PM; nI_u16++)
  {
    if (nI_u16 < SIZEOF_ARRAY(aDISSampleInit))
    {
      U16 nLength = (aDISSampleInit[nI_u16].nType & 0xF);

#if defined(Q_DIS_SAMPL_RT_FAST_16B)

      // check whether all variables are of type U16/I16 when the Q_DIS_SAMPL_RT_FAST_16B option is requested
      if (nLength != (CHAR_BIT / 8) * sizeof(U16))
      {
        fSanityOK = False;
      }

#endif
      DIS_Sampling.aAddress[nI_u16]  = aDISSampleInit[nI_u16].nAddress;
      DIS_Sampling.aLength[nI_u16]   = (Q_SC_U8RETYPE) nLength;
#if (CHAR_BIT == 16)

      if (DIS_Sampling.aLength[nI_u16] == 1)
      {
        DIS_Sampling.aLength[nI_u16] = (CHAR_BIT / 8);
      }

#endif
      DIS_Sampling.aPeriod[nI_u16]   = (Q_SC_U8RETYPE) aDISSampleInit[nI_u16].nPeriod;
      DIS_Sampling.aType[nI_u16]     = (Q_SC_U8RETYPE) dis32ConvertType(aDISSampleInit[nI_u16].nType);
      DIS_Sampling.aAddrBuff[nI_u16] = nAdr_u32;

      if (DIS_Sampling.aAddress[nI_u16] != 0)
      {
        //Get the Address of Mutli-4Bytes(U32)
        nAdr_u32 += dis32RoundUp((F32)nTmp_u32 * nLength / (aDISSampleInit[nI_u16].nPeriod + 1.0f) / (CHAR_BIT / 8));
      }

      DIS_aSamplBuffStart[nI_u16]    = DIS_Sampling.aAddrBuff[nI_u16];
      DIS_PomPer[nI_u16]             = 0;     //nPeriod Counter
#if !defined(Q_DIS_SAMPL_RT_FAST_16B) && !defined(Q_DIS_SAMPL_RT_FAST_PER)
      DIS_aIndexInternal[nI_u16]     = aDISSampleInit[nI_u16].nPeriod + 1;
#endif
    }
    else
    {
      DIS_Sampling.aAddress[nI_u16]  = 0;
      DIS_Sampling.aAddrBuff[nI_u16] = 0;
      DIS_Sampling.aLength[nI_u16]   = 0;
      DIS_Sampling.aPeriod[nI_u16]   = 0;
      DIS_Sampling.aType[nI_u16]     = 0;
      
      DIS_aSamplBuffStart[nI_u16]    = 0;
      DIS_PomPer[nI_u16]             = 0;
#if !defined(Q_DIS_SAMPL_RT_FAST_16B) && !defined(Q_DIS_SAMPL_RT_FAST_PER)
      DIS_aIndexInternal[nI_u16]     = 0;
#endif
    }
  }

  //!!!! if(nAdr_u32 - (U32)DIS_VzBuff < sizeof(DIS_VzBuff))
  {
    nDISSampleInitOK = 1;
  }

  return (nTmp_u32);
}

/**
 * @brief Returns number of sampled variables and counts average number of
 *        bytes (8-bit) per one sampling period.
 * @param[out] pBytesPerCycle Average number of bytes per one sampling period.
 * @return Number of sampled variables.
 */
static U16 dis32AvgBytesPerCycle(F32 *pBytesPerCycle)
{
  U16 nI_u16;
  U16 nTmp_u16 = 0;
  *pBytesPerCycle = 0.0;

  // average number of bytes per sampling cycle:
  for (nI_u16 = 0; nI_u16 < SIZEOF_ARRAY(aDISSampleInit); nI_u16++)
  {
    if (aDISSampleInit[nI_u16].nAddress != 0)
    {
      U16 nLength = (aDISSampleInit[nI_u16].nType & 0xF);
#if (CHAR_BIT == 16)

      if (nLength == 1)
      {
        nLength = (CHAR_BIT / 8);
      }

#endif
      nTmp_u16++;
      *pBytesPerCycle += nLength / (aDISSampleInit[nI_u16].nPeriod + 1.0f);
    }
  }

  return (nTmp_u16);
}

/**
 * @brief Function returns the nearest higher address of U32 (higher then nNumber).
 * @param nNumber Floating-point number representing a virtual position in memory.
 * @return The nearest higher address of U32 is returned.
 */
static U32 dis32RoundUp(F32 nNumber)
{
  U32 nRetVal_u32 = (U32)(nNumber);

#if   (CHAR_BIT == 8)

  if (nRetVal_u32 & 3)
  {
    nRetVal_u32 = (nRetVal_u32 & ~3) + 4;
  }

#elif (CHAR_BIT == 16)

  if (nRetVal_u32 & 1)
  {
    nRetVal_u32 = (nRetVal_u32 & ~1) + 2;
  }

#endif
  return (nRetVal_u32);
}

/**
 * @brief Function converted standard DIS type to type used for sampling
 * @param[in] AnType1 = Standard DIS type
 * @return    Type used for sampling
 *
 * Type used for sampling:
 * 0     , 1      , 2     , 3     , 4     , 5      , 6      , 7
 * "Byte", "Short", "Word", "Char", "Long", "DWord", "Float", "Bit"
 */
static U16 dis32ConvertType(U16 AnType1)
{
  U16 nRet = 0;

  switch (AnType1 & 0x91F)
  {
    case  0x11:
      nRet = 3;
      break;

    case  0x02:
      nRet = 2;
      break;

    case  0x12:
      nRet = 1;
      break;

    case  0x04:
      nRet = 5;
      break;

    case  0x14:
      nRet = 4;
      break;

    case 0x104:
      nRet = 6;
      break;

    case 0x802:
      nRet = 7 | ((AnType1 & 0xF000) >> 8);
      break;

    default:
      nRet = 0;
      break;
  }

  return (nRet);
}

