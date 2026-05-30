/**
 * @file
 * @brief               Header file for pseudo-random number generator
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         inobus_msg_cfg.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd
 */

//---------------------------------------------------------------------------
// EC1 H1 Protection against multiple header inclusion
//---------------------------------------------------------------------------
#include <stddef.h>     // NULL

#include "inobus.h"
#include "inobus_msg_cfg.h"
#include "inobus_err.h"

//---------------------------------------------------------------------------
// EC1 H2 Global symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H3 Global parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H4 Global types definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H5 Global variables declarations
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// EC1 H6 Global inline functions definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 H7 Global functions prototypes
//---------------------------------------------------------------------------

//const STRUCT_INO_CHN_INFO stInoChnCfgInf[INOBUS_CHN_MAX] = INOBUS_CFG_INFO;
STRUCT_INO_CHN_INFO stInoChnCfgApp[INOBUS_CHN_MAX];

/*******************************************************************************
 * @brief     InobusPdRegister
 * @param[in] nChn    - Message Belongs To Which Channel
 * @param[in] nMsgId  - Message Identifer
 * @param[in] nDir    - Message Direction
 * @param[in] nCycle  - Message Period (us)
 * @param[in] nMsgLen - Message Length (word)
 * @param[in] pBuffer - Message Buffer
 * @return 0-Register Success, 1-Register Failed
**********************************************************************************/
U16 InobusPdRegister(U16 nChn, U16 nMsgId, ENUM_INOBUS_DIR nDir, U32 nCycle_us, U16 nMsgLen, U16 *pBuffer, U16 rx_swap, U16 tx_swap)
{
  U16 ret = ERR_NONE;
  U16 i;
  U16 nMsgNumUsed;

  if (nChn >= INOBUS_CHN_MAX)
  {
    ret = ERR_CHANNEL;		//Channel OverRange
  }

  nMsgNumUsed = stInoChnCfgApp[nChn].nMsgNum;

  if (nMsgNumUsed >= PDMSG_NUM_MAX)
  {
    ret = ERR_MBOX_FULL;		//Message OverFlow
  }

  if ((nMsgNumUsed > 0U) && (nChn < INOBUS_CHN_MAX))
  {
    for (i = 0; i < nMsgNumUsed; i++)
    {
      if ((stInoChnCfgApp[nChn].stMsgAttr[i].nMsgId == nMsgId)&&(stInoChnCfgApp[nChn].stMsgAttr[i].nDir == nDir))
      {
        ret = ERR_MSGID_CFG;//Message Repeated
      }
    }
  }

  if ((nMsgId > USER_MSG_ID_MAX) || (nMsgId == INVALID_MSGID))
  {
    ret = ERR_MSGID;//Message Id error
  }

  if (nMsgLen > USER_DATA_MAX)
  {
    ret = ERR_MSGLEN;//Message len error
  }

  if (pBuffer == NULL)
  {
    ret = ERR_DATA_BUFFER;//puffer error
  }

  if ((ret == 0) && (nChn < INOBUS_CHN_MAX) && (nMsgNumUsed < PDMSG_NUM_MAX)) //Message Success
  {
    stInoChnCfgApp[nChn].stMsgAttr[nMsgNumUsed].nMsgId     = nMsgId;
    stInoChnCfgApp[nChn].stMsgAttr[nMsgNumUsed].nDir 	     = nDir;
    stInoChnCfgApp[nChn].stMsgAttr[nMsgNumUsed].nCycle_us  = nCycle_us;
    stInoChnCfgApp[nChn].stMsgAttr[nMsgNumUsed].nMsgLen    = nMsgLen;
    stInoChnCfgApp[nChn].stMsgAttr[nMsgNumUsed].pBuffer    = pBuffer;
    stInoChnCfgApp[nChn].nMsgNum++;
    ret = InobusPdCfgInit(nChn, &(stInoChnCfgApp[nChn].stMsgAttr[nMsgNumUsed]), rx_swap, tx_swap);
  }

  return ret;
}

U16 InobusChnRegister(U16 Chn, ENUM_INOBUS_ROLE   enRole, U32 nBaudRate, U32 nSyncPeriod)
{
  U16 ret = ERR_NONE;

  if (Chn < INOBUS_CHN_MAX)
  {
    stInoChnCfgApp[Chn].enRole = enRole;
    ret = InobusChnCfgInit(Chn, stInoChnCfgApp[Chn].enRole, nBaudRate, nSyncPeriod);
    if(ret == ERR_NONE)
    {
      inobus_printf("[Inobus-%d]:Channel Initial Success \n", Chn);
    }
    else
    {
      inobus_printf("[Inobus-%d]:Channel Initial Failed \n", Chn);
    }
  }
  else
  {
    inobus_printf("[Inobus-%d]:Channel Initial Failed \n", Chn);
    ret = ERR_CHANNEL;		//Channel OverRange
  }

  return ret;
}

