#ifndef __TRDP_H__
#define __TRDP_H__


#include "ec1_lib_types_vrs00715.h"

typedef enum
{
  TRDP_CHN_1 = 0,
  TRDP_CHN_2,
  TRDP_CHN_MAX,
}en_trdp_chn;

#define COMID_SRCIP_MAX   2       // number of source ip corresponing to one comid
#define COMID_SIZE_MAX    256     // Bytes
#define COMID_RPD_MAX     4
#define COMID_TPD_MAX     4


#pragma pack (1)

typedef struct
{
	U32 			uiComId;
	U16 			uiComIdCycle;	//ms
	U16 			uiComIdSize;    //bytes
	U32  		    uiDestIpAddr;
	U32             uiSrcIpAddr[COMID_SRCIP_MAX];
}STRUCT_RX_COMID_CFG;

typedef struct
{
	U32 			uiComId;
	U16 			uiComIdCycle;   //ms
	U16 			uiComIdSize;    //bytes
	U32           	uiDestIpAddr;
}STRUCT_TX_COMID_CFG;

#pragma pack ( )

#endif /*  __TRDP_CFG_STRCUT_H__ */


