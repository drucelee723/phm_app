/**
 * @file
 * @brief               BBOX sampling component header file.
 * @par "Archive:"      BBOX
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         bbox.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    kingway
 * @updated             2021-03-07
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#ifndef __BBOX_H__
#define __BBOX_H__

#include "kwt_dismon.h"
#include "fat_app.h"
#include "bbox_def.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------
#define BBOX_SD_LOG       null_kprintf//rtos_kprintf
#define BBOX_SD_ERR       rtos_kprintf

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
#define BBOX_BUF_NUM  (8u)  //number of buffers
#define BBOX_BUF_SEC  (8u)  //number of sectors for each buffers
#define BBOX_BUF_LEN  (SD_SECTOR_SZ*BBOX_BUF_SEC) //number of bytes for each buffers

/**
 * @brief Information about variables sampled by default.
 */
#pragma pack (2)
typedef struct
{
  U32 nAddress;                         /**< Address of sampled variable */
  U16 nType;                            /**< Type of variable. */
} T_BBOX_VAR;

typedef struct
{
  T_BBOX_VAR tBBOXVar[Q_BBOX_N_VAR];
  U16        nSamplePeriod;
  U16        nCRC;
} T_BBOX_VAR_CRC;

typedef struct
{
  T_BBOX_VAR tBBOXVar[Q_BBOX_N_VAR];
  U16        nSamplePeriod;
  U16        nVarMapCrc;
  U16        nCRC;
} T_BBOX_VAR_MRAM;

typedef struct
{
  U32 RealTime_TD48;
  U32 start_sector;   //begin sector index
  U32 size_sector;    //number of sector
} T_BBOX;
#pragma pack ( )

#define BBOX_NUM_MAX 50u
#define BBOX_SECTOR_SD_START  617100ul
#define BBOX_SECTOR_CNT_MAX   (50u*1024u*1024u/SD_SECTOR_SZ) //50Mbytes

#pragma pack (2)
typedef struct
{
  char   unit_name[N_SW_IDENT_STRING];
  U16    EntriesCount;         //total bbox number 1 - BBOX_NUM_MAX, not rollback
  U16    ActualEntry;          //index bbox number 0 - (BBOX_NUM_MAX-1u)
  U32    ActualSector;
  T_BBOX tBBOX[BBOX_NUM_MAX];
  U16    nVarSetCRC;
  U16    nCRC;
} T_BBOX_INFO;
extern T_BBOX_INFO stBBoxInfo;
#pragma pack ( )


typedef struct
{
  U8  nBboxData[BBOX_BUF_LEN-2];
  U16 nCRC;
}ST_BBOX_BUF;
extern ST_BBOX_BUF stBboxBuf[BBOX_BUF_NUM];



extern U16 nBBoxArrayClearCmd;
extern U16 nBBoxArrayClearFlag;
extern U16 bBBoxInitOk;
extern U32 nBBoxSamplePeriod;

extern U8  bBboxBuffStat;
extern U8  nBboxOutBufIdx;
extern U8  nBboxBuffRdyMax;

extern const U16 nBboxHeadLength;
extern U16 nBBoxVarSizeSum;
extern U16 nBBoxChartEnable;
extern U16 nBBoxOnePointSZ;    //size of bytes

extern  T_BBOX_VAR_CRC stBBoxVarSram;


void BBoxChartRecInit(void);
void BBoxChartRec(U16 nPeriod);
void BBoxClear(void);
void BBoxChartReConfig(void);
void BBoxSDWriteProcess(void);
void BBoxSDReadProcess(void);
void BBoxMramArrayClear(void);
void BBoxAnalyze(void);
void fat_BBoxSDReadProcess(void);

#endif

