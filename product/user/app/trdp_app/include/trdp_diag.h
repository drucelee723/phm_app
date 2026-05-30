
#ifndef __TRDP_DIAG_H__
#define __TRDP_DIAG_H__

#include "vos_types.h"
#include "trdp_cfg.h"

typedef struct
{
  UINT32 nFrameCounter;
  UINT32 nSeqCounter;
  UINT32 nStartSeq;
  UINT32 nRepeatSeqCounter;
  UINT32 nSeqLostGap;
  UINT32 nSeqLostGapOld;
  UINT32 nSeqLostCnt;
  UINT32 nLostSeqRecord[4];
}T_FRAME_SEQ_DIAG;


void trdp_comid_diag_init(en_trdp_chn chn);
void trdp_diag_process(en_trdp_chn chn);
void trdp_diag_reset(en_trdp_chn chn);
void trdp_frame_counter(en_trdp_chn chn,UINT8 pd,UINT8 ip,UINT32 seqCount);
void trdp_unexpect_ip_record(en_trdp_chn chn,UINT32 srcIpAddr);

#endif





