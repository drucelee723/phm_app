/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus_err.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------

#ifndef __INOBUS_ERR_H__
#define __INOBUS_ERR_H__




//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

/*************Definition for RX error code(status)**************/
#define ERR_NONE            0x0000
#define ERR_MSG_NOINIT      0x0001
#define ERR_CHANNEL         0x0002
#define ERR_MSGNUM          0x0003
#define ERR_MSGID           0x0004
#define ERR_MSGLEN          0x0005
#define ERR_FSHNESS         0x0006
#define ERR_MBOX_FULL       0x0007
#define ERR_MSGID_CFG       0x0008
#define ERR_CHECKSUM        0x0009
#define ERR_MBOX_NOT_FOUND  0x000A
#define ERR_DATA_NOFRESH    0x000B
#define ERR_OFFLINE         0x000C
#define ERR_CRC             0x000D
#define ERR_DATA_NONEW      0x000E
#define ERR_MSG_ATTR        0x000F
#define ERR_MSG_SUBID       0x0010
#define ERR_LIFE_ACTIVE     0x0011
#define ERR_DATA_BUFFER     0x0012
#define ERR_MSGDIR          0x0013
#define ERR_MD_TIMEOUT      0x0014
#define ERR_REG_ACCESS      0x0015
#define ERR_SEQ_DESCEND     0x0016
#define ERR_UNKNOW          0xFFFF


#endif

