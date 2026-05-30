/**
 * @file
 * @brief               DIS32 sampling component header file.
 * @par "Archive:"      EC1_LIB_DIS32_VRS00727
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         dis32_sampling.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Skoda Electric, a.s.
 * @authors             jan.narovec@skoda.cz, frantisek.kosta@skoda.cz
 * @updated             10.5.11-10.10.13
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#ifndef DIS32_SAMPLING_H
#define DIS32_SAMPLING_H

#include <limits.h>
#include "ec1_lib_types_vrs00715.h"
#include "dis32_def.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

/**
 * @brief Number of extra U32's for sampling buffer - for safety. Do not change!
 */
#define Q_EXTRA_SIZE    4

/**
 * @brief Number of U32's in a buffer for sampling.
 */
#define Q_DIS_SAMPL_BUFF_SIZE_U32 (Q_DIS_SAMPL_BUFF_SIZE / sizeof(U32) / (CHAR_BIT / 8) + Q_EXTRA_SIZE)

/**
 * @brief Default values of not defined symbolic constants definitions.
 */
#if !defined(Q_DIS_N_PM2_OFF)
#define Q_DIS_N_PM2_OFF          Q_DIS_N_PM
#endif

#if Q_DIS_N_PM2_OFF > Q_DIS_N_PM
#undef  Q_DIS_N_PM2_OFF
#define Q_DIS_N_PM2_OFF          Q_DIS_N_PM
#endif

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
#define Q_SC_SIGNED            0x10    /**< Signed value */
#define Q_SC_U8                0x01    /**< Value of a size of uint8_t */
#define Q_SC_U16               0x02    /**< Value of a size of uint16_t */
#define Q_SC_U32               0x04    /**< Value of a size of uint32_t */
#define Q_SC_F32               0x104   /**< Value of a size of float */

#define Q_SC_EQUAL                1    /**< Condition: equal */
#define Q_SC_NEQUAL               2    /**< Condition: not equal */
#define Q_SC_GREATER              3    /**< Condition: greater then */
#define Q_SC_GREATEREQ            4    /**< Condition: greater then or equal */
#define Q_SC_LESS                 5    /**< Condition: lesser then */
#define Q_SC_LESSEQ               6    /**< Condition: lesser then or equal */
#define Q_SC_BITSET              10    /**< Condition: a bit is set */
#define Q_SC_BITCLEAR            11    /**< Condition: a bit is cleared */

#define Q_MC_VOID              0    /**< unvalid  */
#define Q_MC_AND                 1    /**< Condition: AND */
#define Q_MC_OR                  2    /**< Condition: OR */


/**
 * @brief Addresses of sampling buffers will be rounded so that they
 * will be divisible by this constant.
 */
#define Q_ADDRESS_ROUNDING        (sizeof(U32) - 1)

#if (CHAR_BIT == 8)
#define Q_SC_U8RETYPE       U8
#else
#define Q_SC_U8RETYPE       U16
#endif

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

/**
 * @brief Information about sampled variables.
 */
typedef struct
{
  U32 aAddress[Q_DIS_N_PM];             /**< Array of addresses of sampled variables. */
  U32 aAddrBuff[Q_DIS_N_PM];            /**< Array of addresses of sampling buffers. */
#if   (CHAR_BIT == 8)
  U8  aLength[Q_DIS_N_PM];              /**< Array of variables' lengths (1 = U8/I8, 2 = U16/I16, 4 = U32/I32/F32). */
  U8  aPeriod[Q_DIS_N_PM];              /**< Array of sampling periods (0 = sample in each period, 1 = sample in every second period, ...). */
  U8  aType[Q_DIS_N_PM];                /**< Array of sampled variables' types (0 = U8, 1 = I16, 2 = U16, 3 = I8, 4 = I32, 5 = U32, 6 = F32, 7 = BIT) */
#elif (CHAR_BIT == 16)
  U16 aLength[Q_DIS_N_PM];              /**< Array of variables' lengths (1 = U8/I8, 2 = U16/I16, 4 = U32/I32/F32). */
  U16 aPeriod[Q_DIS_N_PM];              /**< Array of sampling periods (0 = sample in each period, 1 = sample in every second period, ...). */
  U16 aType[Q_DIS_N_PM];                /**< Array of sampled variables' types (0 = U8, 1 = I16, 2 = U16, 3 = I8, 4 = I32, 5 = U32, 6 = F32, 7 = BIT) */
#else
#error Unsupported byte size!
#endif
} T_DIS_SAMPLING;

/**
 * @brief Information about sampling.
 */
typedef struct
{
  U32 nSamplingBuffSize;               /**< Size of sampling buffer (as a number of 8-bit bytes) (Q_DIS_SAMPL_BUFF_SIZE). */
  U16 nMaxItems;                       /**< Max. number of sampled variables (Q_DIS_N_PM). */
  U16 nPeriod;                         /**< Base sampling period (Q_DIS_SAMPL_PER). */
  U16 nOptions;                        /**< Options */
  // bit  0 - recalculation constants are saved in control unit (_DIS_VZ_MEM_SCALE)
  // bit  1 - scale constants are saved in control unit (_DIS_VZ_MEM_SCALE)
  // bit  2 - offset constants are saved in control unit (_DIS_VZ_MEM_SCALE)
  // bit  4 - fast version of real-time sampling is used (U16 variables only, DIS_VZ_RT_FAST_WORD)
  // bit  5 - fast version of real-time sampling is used (single period, DIS_VZ_RT_FAST_PER)
  // bit  8 - two sampling routines are used (Q_DIS_SAMPL2_RT_EN)
  // bit  9 - fast version of real-time sampling - U16's only - second sampling routine (DIS_VZ2_RT_FAST_WORD)
  // bit 10 - fast version of real-time sampling - single period - second sampling routine (DIS_VZ2_RT_FAST_PER)
  // bit 11 - fast version of chart-recorder (U16's only)
  U16 nReserved1[1];
  U32 n2rdEventAddr;
  U32 nSamplesCount;                   /**< Number of samples. */
  U32 nSamplesIndex;                   /**< Actual sampling index. */
  U16 nOverLap;                        /**< Number of samples that will be saved after stop condition activation. */
  U32 nEventAddr;
  U16 nReserved2[1];
} T_DIS_SAMPLING_INFO;

/**
 * @brief Information about variables sampled by default.
 */
typedef struct
{
  U32 nAddress;                         /**< Address of sampled variable */
  U16 nPeriod;                          /**< Sampling period. */
  U16 nType;                            /**< Type of variable. */
} T_DIS_SAMPLING_INIT;

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------

extern U16 nDISSampleStop;                /**< Stops sampling with overlap. */
extern U16 nDISSampleStat;        /**< Is set to 1 when sampling is finished; enables sampling. */
extern U16 nDISSampleInitOK;            /**< Set to 1 after successfull check of length of sampling buffer. */
extern U16 nDISArchiveMemErr;       /**< Stop sampling if external error in memory occured*/

extern T_DIS_SAMPLING_INFO  DIS_SamplingHead;      /**< General sampling information */
extern T_DIS_SAMPLING       DIS_Sampling;          /**< Information about sampled variables */

extern U16 DIS_PomPer[Q_DIS_N_PM];            /**< ...for sampling at given period */
extern U32 DIS_aSamplBuffStart[Q_DIS_N_PM];   /**< Array for addresses of sampling buffers. */
extern U32 DIS_aIndexInternal[Q_DIS_N_PM];    /**< Array of sampling periods (0 = sample in each period, 1 = sample in every second period, ...). */

extern U32 DIS_SamlingBuffStart;          /**< Sampling buffer */
extern U8  bOverLapDlyToBufEnd;       /**< pro-long overlap duration untill sample whole buffer*/
extern U16 nSamplingOverlapOffset;    /**< compensation offset value for overlap display on dismon*/

//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------
// Second sampling routine:
void dis32SamplingSlowFce(void);
void dis32SamplingSlowFce_init(void);
void dis32SamplingFastReinit(void);

#endif

