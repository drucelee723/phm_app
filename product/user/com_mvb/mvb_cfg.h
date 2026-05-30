#ifndef MVB_CFG_H
#define MVB_CFG_H


#include "ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "tcn_def.h"
#include "tcn_ap.h"
#include "tcn_pd.h"

//for ini file parse
#include "kwt_iniparse.h"
#include "comm_def.h"

#define rtos_aprintf log_f_i

#define TCN_CFG_MAX 3
#define MAX_MVB_ADDR 0x0FFF

#define MAX_PD_SIZE	32	//BYTES
#define MAX_PD_ADDR 0xFFFF

#define MAX_PD_NUM	 64

typedef enum
{
  PD_UNUSED = 0,
  PD_SINK   = 1,
  PD_SOURCE = 2
} ENUM_PD_TYPE;

typedef enum
{
  PD_SIZE_02B = 2,
  PD_SIZE_04B = 4,
  PD_SIZE_08B = 8,
  PD_SIZE_16B = 16,
  PD_SIZE_32B = 32
} ENUM_PD_SIZE;


//PD_ATTR struct
typedef struct
{
  U16 		     port_addr;
  ENUM_PD_TYPE port_type;
  ENUM_PD_SIZE port_size;
  U16          port_period;		//ms
  U8          *pData;
} STRUCT_PD_ATTR;

//Port Status
typedef struct
{
  U16           : 8;
  U16 Port_Ok  	: 1;
  U16 SnkDev_Ok	: 1;
  U16 SrcDev_Ok	: 1;
  U16 Crc_Ok	: 1;
  U16 Frsh_Ok   : 1;
  U16 ChkStart  : 1;
  U16 LineA_Ok  : 1;
  U16 LineB_Ok  : 1;
} STRUCT_PORT_STATUS;


typedef struct
{
  STRUCT_PD_ATTR     *pPdAttr;
  STRUCT_PORT_STATUS stPdStat;
  U16                priority_lvl;
  U16                NumOfCycleMax;
  U16                NumOfCycleCnt;
  U16 				 freshness;
  U16 				 freshness_M;
  U32				 freshness_err;
  U32                line_A_err;
  U32                line_B_err;
  U32                nPdOkCnt;
  U32                nPdNokCnt;
} STRUCT_PD_BUF;



extern U16 g_MvbInitCfgCnt;
extern U16 g_MvbInitCfgDly;
extern U16 g_MvbInitCfgDlyMax;
extern U16 g_MvbDevAddr;
extern U16 g_MvbPdSrvRslt;
extern Bool g_MvbPdSrvEn;
extern U16 g_MvbPeriodLostCnt;//how many times of port period for diagnostic of port status

extern STRUCT_PD_BUF	stPDBuf[MAX_PD_NUM];
extern STRUCT_PD_ATTR	stPDAttr[MAX_PD_NUM];

void tcn_reset(void);
void tcn_init(void);
void pd_service(void);
UNSIGNED16 tcn_config (void);
UNSIGNED16 mvb_config (UNSIGNED16 MVBDevAddr);
UNSIGNED16 mvb_ba_config(UNSIGNED16 MVBDevAddr);
U16 PdAttrCheck(UNSIGNED16 port_addr, ENUM_PD_SIZE port_size, ENUM_PD_TYPE port_type, U16 port_period);
AP_RESULT Pd_config(UNSIGNED16 port_addr, ENUM_PD_SIZE port_size, ENUM_PD_TYPE port_type, ENUM16 command);
void MvbCfgCtrlProcess(U16 pd_proc_cyc_ms);
INT_X read_mvb_config(void);

#endif /* #ifndef TCN_CFG_H */


