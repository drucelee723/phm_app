#ifndef __TRDP_CFG_IP_H__
#define __TRDP_CFG_IP_H__

#include "ec1_lib_types_vrs00715.h"
#include "trdp.h"

//-----------------------------  TRDP CONFIG FORMAT -----------------------------------

/*****************************************************************
               TRDP Config Information
*****************************************************************/
#define NODE_NUM 4
static const U16 ip_node_map[NODE_NUM] = {2, 3, 4, 5};
static const U16 ip_chnn_map[TRDP_CHN_MAX] = {0, 1};

//-----------------------------  TRDP CONFIG INFO -----------------------------------
/*    sub ip     */
#define IP_TCU (((U32)10u << 24u) + ((U32)ip_chnn_map[Chn] << 16u) + ((U32)ip_node_map[Box - 1u] << 8u) + (U32)40u)
/* sub netmask ip*/
#define SUB_NETMASK (((U32)255 << 24u) + ((U32)255 << 16u) + ((U32)192 << 8u) + (U32)0)

/* source ip*/
#define SRC_IP1 (((U32)192u << 24u) + ((U32)168u << 16u) + ((U32)64u << 8u) + (U32)221u)
#define SRC_IP2 (((U32)192u << 24u) + ((U32)168u << 16u) + ((U32)64u << 8u) + (U32)222u)
#define IP_ANY (((U32)0u << 24u) + ((U32)0u << 16u) + ((U32)0u << 8u) + (U32)0u)
#define IP_INV (((U32)255u << 24u) + ((U32)255u << 16u) + ((U32)255u << 8u) + (U32)255u)

/* multicast ip*/
#define DEST_IP1 (((U32)239u << 24u) + ((U32)255u << 16u) + ((U32)1u << 8u) + (U32)1u)
#define DEST_IP2 (((U32)239u << 24u) + ((U32)255u << 16u) + ((U32)1u << 8u) + (U32)40u)
#define DEST_IP3 (((U32)239u << 24u) + ((U32)255u << 16u) + ((U32)3u << 8u) + (U32)40u)

// smi
#define SMI_VCU1 (1011u)
#define SMI_TCU1 (1042u)
#define SMI_TCU2 (1043u)
#define SMI_TCU3 (1044u)
#define SMI_TCU4 (1045u)
#define SMI_VCU2 (1016u)

#endif
