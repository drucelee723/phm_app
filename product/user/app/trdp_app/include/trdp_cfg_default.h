#ifndef __TRDP_CFG_DEFAULT_H__
#define __TRDP_CFG_DEFAULT_H__

#include "trdp_cfg_ip.h"

// ------------------  Configuration for TRDP ComId   ------------------------------//

/* Some sample comId definitions */
#define RPD_COMID_NUM              ((U16)2u)
#define TPD_COMID_NUM              ((U16)2u)

/* RX PD Comid1 */
#define RPD_COMID1               (U32)10000
#define RPD_SIZE_COMID1          (U16)60
#define RPD_CYCLE_COMID1         (U16)100
#define RPD_DES_IP_COMID1        DEST_IP1
#define RPD_SRC_IP_COMID1        {SRC_IP1,IP_INV}

/* RX PD Comid2 */
#define RPD_COMID2               (U32)10040
#define RPD_SIZE_COMID2          (U16)60
#define RPD_CYCLE_COMID2         (U16)20
#define RPD_DES_IP_COMID2        DEST_IP2
#define RPD_SRC_IP_COMID2        {SRC_IP1,IP_INV}

/* TX PD Comid1 */
#define TPD_COMID1               (U32)30040
#define TPD_SIZE_COMID1          (U16)100
#define TPD_CYCLE_COMID1         (U16)20
#define TPD_DES_IP_COMID1        DEST_IP3

/* TX PD Comid2 */
#define TPD_COMID2               (U32)30041
#define TPD_SIZE_COMID2          (U16)100
#define TPD_CYCLE_COMID2         (U16)20
#define TPD_DES_IP_COMID2        DEST_IP3

#define TRDP_COMID        {                             \
                            IP_ANY,                     \
                            IP_ANY,                     \
                            RPD_COMID_NUM,              \
                            TPD_COMID_NUM,              \
                            .bCtrl.all = 0,             \
                            0,                          \
                            {                           \
                              CFG_RX_COMID(1),          \
                              CFG_RX_COMID(2),          \
                              CFG_RX_DUMMY,             \
                              CFG_RX_DUMMY              \
                            },                          \
                            {                           \
                              CFG_TX_COMID(1),          \
                              CFG_TX_COMID(2),          \
                              CFG_TX_DUMMY,             \
                              CFG_TX_DUMMY              \
                            }                           \
                          }


#endif /* __TRDP_CFG_DEFAULT_H__ */

