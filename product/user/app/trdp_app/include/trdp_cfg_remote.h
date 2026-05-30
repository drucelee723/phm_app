#ifndef __TRDP_CFG_REMOTE_H__
#define __TRDP_CFG_REMOTE_H__


#include "ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "trdp_cfg_ip.h"
#include "trdp_types.h"


//-------------------------------------------------------------------------
//data structure defination for remote config
//-------------------------------------------------------------------------

#pragma pack (1)

typedef struct
{
  U16           :15;  
  U16 bComReset :1;
}ST_CTRL_BIT;
typedef union
{
  ST_CTRL_BIT bits;
  U16         all;
}T_CTRL_BIT;


typedef struct
{
  U32                 uiLocalIpAddr;
  U32                 uiSubNetMask;
  U16                 nRxComIdNum;
  U16                 nTxComIdNum;
  T_CTRL_BIT          bCtrl;
  U16                 spare;
  STRUCT_RX_COMID_CFG stRxComId[COMID_RPD_MAX];
  STRUCT_TX_COMID_CFG stTxComId[COMID_TPD_MAX];
}ETH_TRDP_CFG_PARA;

#pragma pack ( )

#define CFG_RX_COMID(n)	{												\
												  RPD_COMID##n,         \
												  RPD_CYCLE_COMID##n,   \
	                        RPD_SIZE_COMID##n,    \
	                        RPD_DES_IP_COMID##n,  \
	                        RPD_SRC_IP_COMID##n   \
	                      }

#define CFG_TX_COMID(n) {											  \
												  TPD_COMID##n,         \
												  TPD_CYCLE_COMID##n,   \
												  TPD_SIZE_COMID##n,    \
												  TPD_DES_IP_COMID##n   \
												}

#define CFG_RX_DUMMY      { 0,0,0,0,{0,0} }
#define CFG_TX_DUMMY      { 0,0,0,0 }

#endif

