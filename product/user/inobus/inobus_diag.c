/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus_dismon.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#include <limits.h>     // CHAR_BIT
#include <stddef.h>     // NULL
#include <string.h>     // memset()


#include "inobus_cfg.h"
#include "inobus_pdmsg.h"
#include "inobus_msg_def.h"
#include "inobus_diag.h"
#include "inobus.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------
//Bool bIno_Online;
//Bool bIno_RxOk;

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------
U32 InobusGetTimeStamp(void)
{
  U32 result = 0;
  
  result = getTime_getMs();

  return result;
}

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------
void InobusRxPdStatistics(U16 chn, ST_INOBUS_RX_MSG  *pInoRxMsg)
{
  if (chn < INOBUS_CHN_MAX)
  {
    if (stInoChn[chn].DiagDly > 0)
    {
      return;
    }
  }

  //Diagnostic for pd Seqence Counter
  pInoRxMsg->nTimeStampNow = InobusGetTimeStamp();

  if (pInoRxMsg->nSeqCnt != pInoRxMsg->nSeqCntOld)
  {
    if (pInoRxMsg->stMsgSt.bits.diag_start == True)
    {
      //period calcaulatin
      if (pInoRxMsg->stMsgCtrl.prd_calc_dis == False)
      {
        pInoRxMsg->diagPeriod = pInoRxMsg->nTimeStampNow - pInoRxMsg->nSeqTimePrev;

        pInoRxMsg->nSeqTimePrev = pInoRxMsg->nTimeStampNow;

        if (pInoRxMsg->diagPeriod < pInoRxMsg->diagPeriodMin)
        {
          pInoRxMsg->diagPeriodMin = pInoRxMsg->diagPeriod;
        }

        if (pInoRxMsg->diagPeriod > pInoRxMsg->diagPeriodMax)
        {
          pInoRxMsg->diagPeriodMax = pInoRxMsg->diagPeriod;
        }
      }


      //Sequence Continuity Diagnostic
      if (pInoRxMsg->stMsgCtrl.seq_dis == False)
      {
        if (pInoRxMsg->nSeqCnt == pInoRxMsg->nSeqCntOld + 1U)
        {
          pInoRxMsg->stMsgSt.bits.seq_ok = True;
        }
        else
        {
          if (pInoRxMsg->stMsgSt.bits.seq_ok == True)
          {
            pInoRxMsg->nSeqLostCtc++;
          }

          pInoRxMsg->stMsgSt.bits.seq_ok = False;
          pInoRxMsg->nSeqLost = (U16)(pInoRxMsg->nSeqCnt - pInoRxMsg->nSeqCntOld - 1U);

          if (pInoRxMsg->nSeqLost > pInoRxMsg->nSeqLostMax)
          {
            pInoRxMsg->nSeqLostMax = pInoRxMsg->nSeqLost;
          }
        }
      }
    }
    else
    {
      pInoRxMsg->stMsgSt.bits.diag_start = True;
      pInoRxMsg->nSeqTimePrev = pInoRxMsg->nTimeStampNow;
    }
  }
  else if (pInoRxMsg->stMsgSt.bits.diag_start == True)
  {
    if (pInoRxMsg->stMsgCtrl.prd_calc_dis == False)
    {
      if (pInoRxMsg->diagPeriod > pInoRxMsg->diagPeriodMax)
      {
        pInoRxMsg->diagPeriodMax = pInoRxMsg->diagPeriod;
      }
    }
  }
  else
  {
 
  }

  pInoRxMsg->nSeqCntOld    = pInoRxMsg->nSeqCnt;
}

void InobusTxPdStatistics(U16 chn, ST_INOBUS_TX_MSG  *pInoTxMsg)
{
  if (chn < INOBUS_CHN_MAX)
  {
    if (stInoChn[chn].DiagDly > 0)
    {
      return;
    }
  }

  //Diagnostic for pd Seqence Counter
  pInoTxMsg->nTimeStampNow = InobusGetTimeStamp();

  if (pInoTxMsg->stMsgCtrl.prd_calc_dis == False)
  {
    if (pInoTxMsg->nSeqCnt != pInoTxMsg->nSeqCntOld)
    {
      if (pInoTxMsg->stMsgSt.bits.com_start == True)
      {
        pInoTxMsg->diagPeriod = pInoTxMsg->nTimeStampNow - pInoTxMsg->nSeqTimePrev;

        if (pInoTxMsg->diagPeriod > pInoTxMsg->diagPeriodMax)
        {
          pInoTxMsg->diagPeriodMax = pInoTxMsg->diagPeriod;
        }

        if (pInoTxMsg->diagPeriod < pInoTxMsg->diagPeriodMin)
        {
          pInoTxMsg->diagPeriodMin = pInoTxMsg->diagPeriod;
        }
      }
      else
      {
        pInoTxMsg->stMsgSt.bits.com_start = True;
      }

      pInoTxMsg->nSeqTimePrev = pInoTxMsg->nTimeStampNow;
      pInoTxMsg->nSeqCntOld = pInoTxMsg->nSeqCnt;
    }
  }
}


void InobusHandShakeOnlineDiagnostic(U16 period)
{
  U16 chn, msg;
  ST_INOBUS_RX_MSG  *pInoRxMsg;
  ST_INOBUS_TX_MSG  *pInoTxMsg;

//	bIno_Online = True;
//	bIno_RxOk   = True;

  for (chn = 0; chn < INOBUS_CHN_MAX; chn++)
  {
    if (stInoChn[chn].stChnStat.Used == True)
    {
      if (stInoChn[chn].stChnStat.ReInitReq == True)
      {
        (void)InobusChnCfgInit(chn, stInoChn[chn].enRole, stInoChn[chn].nBaudRate, stInoChn[chn].nSyncPeriod);

        for (msg = 0; msg < stInoChn[chn].nPdRxNum; msg++)
        {
          (void)InobusPdCfgInit(chn, stInoChn[chn].stRxMsg[chn].pMsgAttr, stInoChn[chn].stRxMsg[chn].stMsgCtrl.swap_u16, stInoChn[chn].stTxMsg[chn].stMsgCtrl.swap_u16);
        }

        for (msg = 0; msg < stInoChn[chn].nPdTxNum; msg++)
        {
          (void)InobusPdCfgInit(chn, stInoChn[chn].stTxMsg[chn].pMsgAttr, stInoChn[chn].stRxMsg[chn].stMsgCtrl.swap_u16, stInoChn[chn].stTxMsg[chn].stMsgCtrl.swap_u16);
        }
      }

      stInoChn[chn].stChnStat.Online = InobusGetOnlineStatus(chn);

      if (stInoChn[chn].stChnStat.Online == True)
      {
        stInoChn[chn].nCrcErrCtc     = InobusGetCrcErrCount(chn);
        stInoChn[chn].nMsgIdErrCtc   = InobusGetUnExpectedMsgCount(chn);

        if (stInoChn[chn].DiagDly >= period)
        {
          stInoChn[chn].DiagDly = stInoChn[chn].DiagDly - period;
        }
        else
        {
          stInoChn[chn].DiagDly = 0;
        }
      }

      if ((stInoChn[chn].stChnStat.Online == True) && (stInoChn[chn].stChnStat.OnlineOld == False))
      {
        stInoChn[chn].OnlineCnt++;
        stInoChn[chn].DiagDly = INOBUS_DIAG_DLY;

        if (stInoChn[chn].enRole == en_Master)
        {
          InobusGetHandShakeInfo(chn, &stInoChn[chn].stHandShakeInfo.nSlaveType, &stInoChn[chn].stHandShakeInfo.nSlaveVer);
        }
        else
        {
          InobusGetHandShakeInfo(chn, &stInoChn[chn].stHandShakeInfo.nDevSerial, &stInoChn[chn].stHandShakeInfo.nProdType);
        }

        if (stInoChn[chn].OnlineCnt > 1U)
        {
          for (msg = 0; msg < stInoChn[chn].nPdRxNum; msg++)
          {
            pInoRxMsg = &(stInoChn[chn].stRxMsg[msg]);
            pInoRxMsg->diagPeriodMax	    = 0;
            pInoRxMsg->diagPeriodMin	    = U32_MAX;
            pInoRxMsg->nRxLifeActive      = 0;
            pInoRxMsg->nLifeDeadTimr	    = 0;

            pInoRxMsg->nCrcSumErrCnt		  = 0;
            pInoRxMsg->nMsgLenErrCnt		  = 0;
            pInoRxMsg->nMsgIdErrCnt		    = 0;
            pInoRxMsg->nSeqLostCtc		    = 0;
            pInoRxMsg->nLifeErrCtc		    = 0;
            pInoRxMsg->nFrshErrCtc		    = 0;
            pInoRxMsg->nRxErrCtc		      = 0;
            pInoRxMsg->nOthErrCtc		      = 0;
            pInoRxMsg->nSeqLostMax        = 0;
            pInoRxMsg->nFreshnessMax      = 0;

            pInoRxMsg->stMsgSt.bits.com_start  = False;
            pInoRxMsg->stMsgSt.bits.diag_start = False;
            pInoRxMsg->stMsgSt.bits.life_ok		= False;
            pInoRxMsg->stMsgSt.bits.life_ok_o	= False;
            pInoRxMsg->stMsgSt.bits.fsh_ok 		= False;
            pInoRxMsg->stMsgSt.bits.fsh_ok_o 	= False;
            pInoRxMsg->stMsgSt.bits.com_ok			= False;
            pInoRxMsg->stMsgSt.bits.com_ok_o		= False;
            pInoRxMsg->stMsgSt.bits.seq_ok 		= False;
            pInoRxMsg->nTimeStampNow			= InobusGetTimeStamp();
            pInoRxMsg->nSeqTimePrev 			= pInoRxMsg->nTimeStampNow;
          }

          for (msg = 0; msg < stInoChn[chn].nPdTxNum; msg++)
          {
            pInoTxMsg = &(stInoChn[chn].stTxMsg[msg]);
            pInoTxMsg->stMsgSt.bits.com_start  = False;
            pInoTxMsg->stMsgSt.bits.diag_start = False;
            pInoTxMsg->nTimeStampNow			= InobusGetTimeStamp();
            pInoTxMsg->nSeqTimePrev 			= pInoTxMsg->nTimeStampNow;
            pInoTxMsg->diagPeriod 				= 0;
            pInoTxMsg->diagPeriodMax			= 0;
            pInoTxMsg->diagPeriodMin			= U32_MAX;
          }
        }
      }

      stInoChn[chn].stChnStat.OnlineOld = stInoChn[chn].stChnStat.Online;
    }
  }
}

