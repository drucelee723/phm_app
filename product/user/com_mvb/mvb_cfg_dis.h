#ifndef MVB_CFG_DIS_H
#define MVB_CFG_DIS_H

#include "ec1_lib_types_vrs00715.h"

#include "tcn_def.h"
#include "mvb_cfg.h"


#define CFG_CMD         0xA5A5
#define CFG_FNH         0x5A5A
#define CFG_CRC_PD      0xECDD
#define CFG_CRC_BA      0xECBA
#define CFG_PD_FMT      0xAAAA
#define CFG_FAIL        0x1234

typedef enum
{
  MVB_CFG_DIS_IDLE        = 0,
  MVB_CFG_DIS_ATTRCHK     = 1,
  MVB_CFG_DIS_CRCCHK      = 2,
  MVB_CFG_DIS_INIT        = 3,
  MVB_CFG_DIS_ADDR        = 4,
  MVB_CFG_DIS_BACFG       = 5,
  MVB_CFG_DIS_PDCFG       = 6,
  MVB_CFG_DIS_MVBRUN      = 7,
  MVB_CFG_DIS_STOP        = 8
} ENUM_MVB_CFG_DIS;


extern ENUM_MVB_CFG_DIS enMvbCfgDis;
extern ENUM_MVB_CFG_DIS enMvbCfgFailStep;

void tcn_cfg_dis_init(void);
void MvbCfgService(U16 pd_proc_cyc_ms);


#endif


