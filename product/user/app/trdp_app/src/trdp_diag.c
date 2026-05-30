#include <stdio.h>
#include <string.h>

#include "../../common/include/comm_func.h"
#include "vos_sock.h"
#include "vos_utils.h"

#include "trdp_diag.h"
#include "log.h"

#define TAG               "TRDP_DIAG"
#define rtos_kprintf       log_f_e

#define MAX_UNEXP_IP_NUM    16

typedef struct
{
  U8               b_diag_rst;
  U8               n_diag_rst_cnt;
  T_FRAME_SEQ_DIAG stFrameSeqDiag[COMID_SRCIP_MAX][COMID_RPD_MAX];
  UINT32           unExpectIpRecord[MAX_UNEXP_IP_NUM];
  UINT8            unExpectIpNum;
}T_TRDP_DIAG_CHN;
T_TRDP_DIAG_CHN tTrdpDiagChn[TRDP_CHN_MAX];

void trdp_comid_diag_init(en_trdp_chn chn)
{  
  //initialise for common diag of trdp
  T_TRDP_DIAG_CHN *pTrdpDiag = &tTrdpDiagChn[chn];
	memset(pTrdpDiag,  0,sizeof(T_TRDP_DIAG_CHN)); 
}

void trdp_unexpect_ip_record(en_trdp_chn chn, UINT32 srcIpAddr)
{
  T_TRDP_DIAG_CHN *pTrdpDiag = &tTrdpDiagChn[chn];
  
  pTrdpDiag->unExpectIpRecord[pTrdpDiag->unExpectIpNum-1u] = srcIpAddr;
  if(pTrdpDiag->unExpectIpNum < MAX_UNEXP_IP_NUM)
  {
    pTrdpDiag->unExpectIpNum++;
  }
}
  
void trdp_frame_counter(en_trdp_chn chn, UINT8 pd,UINT8 ip,UINT32 seqCount)
{
   T_TRDP_DIAG_CHN   *pTrdpDiag = &tTrdpDiagChn[chn];
   T_FRAME_SEQ_DIAG  *pSeqDiag  = &pTrdpDiag->stFrameSeqDiag[ip][pd];
   
   T_TRDP_CHN        *pTrdpChn  = &tTrdpChn[chn];
   STRUCT_TRDP_FLAG  *pTrdpFlag = &pTrdpChn->stTrdpFlag;
   
   if(pTrdpFlag->bit.bFrameCntEn == FALSE)
	 {
			return;
	 }

   if(pSeqDiag->nSeqCounter != seqCount)
   {
     if((pSeqDiag->nFrameCounter == 0)||(pSeqDiag->nSeqCounter > seqCount))
     {
       pSeqDiag->nStartSeq = seqCount;
       pSeqDiag->nFrameCounter = 0;
     }
     pSeqDiag->nSeqCounter = seqCount;
     pSeqDiag->nFrameCounter++;
     pSeqDiag->nSeqLostGap = pSeqDiag->nSeqCounter - pSeqDiag->nStartSeq + 1 - pSeqDiag->nFrameCounter;
     if(pSeqDiag->nSeqLostGap != pSeqDiag->nSeqLostGapOld)
     {
       pSeqDiag->nLostSeqRecord[pSeqDiag->nSeqLostCnt] = pSeqDiag->nSeqCounter - 1;
       pSeqDiag->nSeqLostCnt++;
       if(pSeqDiag->nSeqLostCnt >= 4u)
       {
         pSeqDiag->nSeqLostCnt = 0;
       }
     }
     pSeqDiag->nSeqLostGapOld = pSeqDiag->nSeqLostGap;
   }
   else
   {
     pSeqDiag->nRepeatSeqCounter++;
   }
}

void trdp_comid_statistics(en_trdp_chn chn)
{
	UINT8  pd,ip;
	UINT32 msec;
	UINT32 heartbeat;

  T_TRDP_CHN        *pTrdpChn   = &tTrdpChn[chn];
  STRUCT_TRDP_COMID *pTrdpComId = &pTrdpChn->stTrdpComId;

	STRUCT_SEQ_STAT      *pSeqStat     = NULL;
	STRUCT_HB_STAT       *pHbStat      = NULL;
	STRUCT_RX_COMID_INFO *pRxComIdInfo = NULL;
	STRUCT_RX_STAT 			 *pRxStat      = NULL;

	msec = OSMsecGet();
	
	for(pd=0;pd<pTrdpComId->nRxComIdNum;pd++)
	{
		pRxComIdInfo = &pTrdpComId->stRxComId[pd].stRxComIdInfo;
		
		for(ip=0;ip<pRxComIdInfo->uiSrcIpNum;ip++)
		{
			pRxStat    = &pTrdpComId->stRxComId[pd].stRxStat[ip];
			pSeqStat	 = &pRxStat->stSeqStat;
			pHbStat 	 = &pRxStat->stHBStat;

      
			if(((pSeqStat->FirstSeqCounter < 0)&&(pSeqStat->SeqCounter >= 0))||(pSeqStat->SeqCounter < pSeqStat->LastSeqCounter))
			{
				pSeqStat->LastestTime     = msec;
				pSeqStat->Freshness 	    = 0;
				pSeqStat->FirstSeqCounter = pSeqStat->SeqCounter;
				pSeqStat->LastSeqCounter  = pSeqStat->SeqCounter;
				pSeqStat->SeqCounterCnt   = 1;
				rtos_kprintf( "%s SQ_NEW(SrcIp:%s ComId:%d Seq:%d)\n",vos_getTimeStamp(),vos_ipDotted(pRxStat->SrcIpAddr),pRxComIdInfo->uiComId,pSeqStat->SeqCounter);
#if 0
				if(pRxComIdInfo->ConsumeHbOrSeq != CONSUME_NONE)
				{
					if(pRxComIdInfo->ConsumeHbOrSeq == CONSUME_HB)
					{
						heartbeat = GetU32FromBuf(pRxStat->pDataBuf,0,TRDP_BYTE_ORDER);
					}
					else//CONSUME_SEQ
					{
						heartbeat = pSeqStat->SeqCounter;
					}
					
					pHbStat->HeartBeat 			   = heartbeat;
					pHbStat->LastestTime 	     = msec;
					pHbStat->Freshness			 = 0;
					rtos_kprintf( "%s HB_NEW(SrcIp:%s ComId:%d Seq:%d)\n",vos_getTimeStamp(),vos_ipDotted(pRxStat->SrcIpAddr),pRxComIdInfo->uiComId,pHbStat->HeartBeat);
          
				}
#endif                
			}
			else if(pSeqStat->SeqCounterCnt >= 1)
			{
				if(pSeqStat->SeqCounter != pSeqStat->LastSeqCounter)
				{
					pSeqStat->LastSeqCounter	 = pSeqStat->SeqCounter;
					pSeqStat->SeqCounterCnt++;
					pSeqStat->SeqLostCnt         = pSeqStat->SeqCounter - pSeqStat->FirstSeqCounter - pSeqStat->SeqCounterCnt + 1;
					pSeqStat->Freshness 	     = 0;
					pSeqStat->Interval		     = msec - pSeqStat->LastestTime;
					pSeqStat->LastestTime        = msec;
					if(pSeqStat->Interval > pSeqStat->Interval_M)
					{
						pSeqStat->Interval_M = pSeqStat->Interval;
					} 				
					rtos_kprintf( "%s SQ_REFRESH(SrcIp:%s ComId:%d Seq:%d)\n",vos_getTimeStamp(),vos_ipDotted(pRxStat->SrcIpAddr),pRxComIdInfo->uiComId,pSeqStat->SeqCounter);
				}
#if 0		
				if(pRxComIdInfo->ConsumeHbOrSeq != CONSUME_NONE)
				{
					if(pRxComIdInfo->ConsumeHbOrSeq == CONSUME_HB)
					{
						heartbeat = GetU32FromBuf(pRxStat->pDataBuf,0,TRDP_BYTE_ORDER);
					}
					else// CONSUME_SEQ
					{
						heartbeat = pSeqStat->SeqCounter;
					}
					 
					if(pHbStat->HeartBeat != heartbeat)
					{
						pHbStat->HeartBeat 		= heartbeat;
						pHbStat->Freshness		= 0;
						pHbStat->Interval		= msec - pHbStat->LastestTime;
						pHbStat->LastestTime	= msec;
						if(pHbStat->Interval > pHbStat->Interval_M)
						{
							pHbStat->Interval_M = pHbStat->Interval;
						}						
						rtos_kprintf( "%s HB_REFRESH(SrcIp:%s ComId:%d HB:%d)\n",vos_getTimeStamp(),vos_ipDotted(pRxStat->SrcIpAddr),pRxComIdInfo->uiComId,pHbStat->HeartBeat);
					}
				}
#endif
			}
		}
	}
}

void trdp_diag_seqcounter(en_trdp_chn chn)
{
	U8 pd,ip;

    T_TRDP_CHN        *pTrdpChn   = &tTrdpChn[chn];
    STRUCT_TRDP_COMID *pTrdpComId = &pTrdpChn->stTrdpComId;
	
	STRUCT_SEQ_STAT      *pSeqStat     = NULL;
	STRUCT_RX_COMID_INFO *pRxComIdInfo = NULL;
	STRUCT_RX_STAT 		 *pRxStat	   = NULL;
	UINT32 msec;

	msec = OSMsecGet();

	//scan each rx comid
	for(pd=0;pd<pTrdpComId->nRxComIdNum;pd++)
	{
		pRxComIdInfo = &pTrdpComId->stRxComId[pd].stRxComIdInfo;
		for(ip=0;ip<pRxComIdInfo->uiSrcIpNum;ip++)
		{
			pRxStat 	 = &pTrdpComId->stRxComId[pd].stRxStat[ip];
			pSeqStat	 = &pRxStat->stSeqStat;

			//check the frame is timeout
			pSeqStat->Freshness = msec - pSeqStat->LastestTime;
            if(pSeqStat->Freshness > pTrdpComId->stRxComId[pd].stRxComIdInfo.uiComIdTimeOut)
            {
                pRxStat->Err = TRDP_TIMEOUT_ERR;
            }

			//TRDP_TIMEOUT_ERR
			if(pRxStat->Err == TRDP_TIMEOUT_ERR)
			{
				if(pRxStat->OldErr != pRxStat->Err)
				{
					rtos_kprintf( "%s Seq_Stat: TimeOut(ComID %d, SrcIP: %s)\n",vos_getTimeStamp(),pRxComIdInfo->uiComId,vos_ipDotted(pRxStat->SrcIpAddr));
				}
			}
			
			//TRDP_NO_ERR
			else if(pRxStat->Err == TRDP_NO_ERR)
			{

			}
			//TRDP_NODATA_ERR
			else if(pRxStat->Err == TRDP_NODATA_ERR)
			{
				if(pRxStat->OldErr != pRxStat->Err)
				{
					rtos_kprintf( "%s Seq_Stat: No Data Send to (ComID %d, SrcIP: %s)\n",vos_getTimeStamp(),pRxComIdInfo->uiComId,vos_ipDotted(pRxStat->SrcIpAddr));
				}
			}
			//other error
			else 
			{
				if(pRxStat->OldErr != pRxStat->Err)
				{
					rtos_kprintf( "%s Error on packet received (ComID %d, SrcIP: %s), err = %d\n",vos_getTimeStamp(),pRxComIdInfo->uiComId,vos_ipDotted(pRxStat->SrcIpAddr),pRxStat->Err);
				}
			}
			
			pRxStat->OldErr = pRxStat->Err;
		}
	}
}

void trdp_comid_stat_update(en_trdp_chn chn)
{
	UINT8 pd,ip;
	UINT8 bOk   = 1;
  
  T_TRDP_CHN        *pTrdpChn   = &tTrdpChn[chn];
  STRUCT_TRDP_COMID *pTrdpComId = &pTrdpChn->stTrdpComId;
  STRUCT_TRDP_FLAG  *pTrdpFlag  = &pTrdpChn->stTrdpFlag;
  
	for(pd=0;pd<pTrdpComId->nRxComIdNum;pd++)
	{
		UINT8 bFlag = 0;
		//any of src ip ok is ok
		for(ip=0;ip<pTrdpComId->stRxComId[pd].stRxComIdInfo.uiSrcIpNum;ip++)
		{
  		    if(pTrdpComId->stRxComId[pd].stRxStat[ip].Err == TRDP_NO_ERR)
  		    {
  			    bFlag = 1;
  			    break;
  		    }
		}
    
		if(bFlag == 0)
		{
  		    bOk = 0;
  		    break;
		}
	}
  pTrdpFlag->bit.bComIdRxOK = bOk;

  bOk = 1;
	for(pd=0;pd<pTrdpComId->nTxComIdNum;pd++)
	{		
    if(pTrdpComId->stTxComId[pd].Err != TRDP_NO_ERR)
    {
      bOk = 0;
      break;
    }
	}
  
  pTrdpFlag->bit.bComIdTxOK = bOk;
}

void trdp_diag_process(en_trdp_chn chn)
{
  T_TRDP_DIAG_CHN   *pTrdpDiag  = &tTrdpDiagChn[chn];
  T_TRDP_CHN        *pTrdpChn   = &tTrdpChn[chn];
  STRUCT_TRDP_FLAG  *pTrdpFlag  = &pTrdpChn->stTrdpFlag;
  
	if(pTrdpFlag->bit.bConfigOK == False)	
	{
		return;
	}
	trdp_comid_stat_update(chn);
	trdp_comid_statistics(chn);
	trdp_diag_seqcounter(chn);
  
	if(pTrdpDiag->b_diag_rst == 1)
	{
		pTrdpDiag->b_diag_rst = 0;
		pTrdpDiag->n_diag_rst_cnt++; 
		trdp_diag_reset(chn);
	}
}

void trdp_diag_reset(en_trdp_chn chn)
{
	U8 pd,ip;
  T_TRDP_DIAG_CHN   *pTrdpDiag  = &tTrdpDiagChn[chn];
  T_TRDP_CHN        *pTrdpChn   = &tTrdpChn[chn];
  
  STRUCT_TRDP_COMID *pTrdpComId = &pTrdpChn->stTrdpComId;
  
	memset(pTrdpDiag->stFrameSeqDiag,  0,sizeof(pTrdpDiag->stFrameSeqDiag[0][0])*COMID_SRCIP_MAX*COMID_RPD_MAX);
	memset(pTrdpDiag->unExpectIpRecord,0,sizeof(pTrdpDiag->unExpectIpRecord[0])*MAX_UNEXP_IP_NUM);
	pTrdpDiag->unExpectIpNum = 0;

      
	for(pd=0;pd<pTrdpComId->nRxComIdNum;pd++)
	{
		for(ip=0;ip<COMID_SRCIP_MAX;ip++)
		{
  		pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.Interval        = 0;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.Interval_M      = 0;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.Freshness       = 0;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.LastestTime     = 0;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.SeqCounter      = -1;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.LastSeqCounter  = -1;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.FirstSeqCounter = -1;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.SeqCounterCnt   = 0;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stSeqStat.SeqLostCnt      = 0;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stHBStat.HeartBeat        = 0;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stHBStat.LastestTime      = 0;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stHBStat.Freshness        = 0;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stHBStat.Interval         = 0;
			pTrdpComId->stRxComId[pd].stRxStat[ip].stHBStat.Interval_M       = 0;
		}
	}
	
	pTrdpChn->nStartTime = OSMsecGet();
}

