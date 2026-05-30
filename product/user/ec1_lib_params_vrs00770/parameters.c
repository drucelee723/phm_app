/**
 * @file
 * @brief               Parameters library
 * @par "Archive:"      EC1_LIB_PARAMS_VRS00770
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         parameters.c
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"     KWT
 * @par "data:"        20190910
 * @par "version:"        v1.0
 * @author              luyangang@jskwt.com
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------

#include <limits.h>
#include <string.h>
#include <stdio.h>
//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------

#include "ec1_lib_types_vrs00715.h"
#include "versions/versions.h"
#include "crc16/crc16.h"
#include "rtc/rtc.h"
#include "par/par_def.h"
#include "par/par_srv.h"
#include "event_cfg/event_cfg.h"
//#include "dismonCfg.h"
#include "log.h"

#include "parameters.h"
#include "dismonCfg.h"

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------
#define rtos_aprintf log_t_e
//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

/**
 * @brief Versions
 */

const U32 N_PARAMS_VERSION = 0x10301;  /**< Version of this driver = 1.3.1 */


U16 nAppChoose;                             /**Application choose(0 -parameter;1-event configure) */
U16 nDISParCmd;                             /**< DISMon command to handle parameters */
U16 nDISParFlag;                            /**< DISMon status flag from handle parameters */

//dismon - par interface
const U16 nDISParHeaderVer = Q_HEADER_VERSION;
U16 *aDISParAddr;                           /**< Address of parameters area */
U16 nDISParMemSize;                         /**< Size of parameters area */
U16 nDISParVer;                             /**< Actual version of parameters */
T_PAR_HEADER  tDISParHeader;                /**< Parameters' header */

//dismon - evecfg interface
U16 nDISEveVer;                             /**< eventcfg' version */
U16 nDISEveMemSize;                         /**< eventcfg' memsize */
U16 *aDISEveAddr;                           /**< eventcfg' addr */
U16 nEveNum;                                /**< event number */
T_PAR_HEADER  tDISEveCfgHeader;             /**< eventcfg' header */


#define DIS_CFG_NUM 2
T_PAR_CFG tDISCfg[DIS_CFG_NUM];             /**< value information */
//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------

static U32 nSoftwareID;

static U16 nDefaultParCRC;
static U16 nDefaultEveCRC;

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------
char  cParPath[] = "/mnt/emmc/par";
char  cEvePath[] = "/mnt/emmc/eve";

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

static U16 parLoad(U16);
static U16 parSave(U16);
static U16 parDefault(U16);
static U16 parReinitial(U16);
static void fillHeader(T_PAR_CFG *);

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------
void paramemterInit(void)
{
//  nvmemInit();
  memset(&tDISCfg, 0, sizeof(tDISCfg));
  nSoftwareID = versionCAPack(lcfg.swIdent);
  nAppChoose  = Q_PAR_CFG_INDEX;    
  nDISParCmd  = Q_PAR_IELE_CMD;
  nDISParFlag = Q_PAR_IDLE;
}
/**
 * @brief Initialization of parameters array.
 * @ index is ID,1 -parameter configure  ;2 - event configure 
 * @ aDISAddr is value address 
 * @ tDISHeader is value header 
 * @ nDISMemSize is value length 
 * @ nDISVer is value version 
 * @ tDISCfg is value array
 */
U16 ParRegister(U16 id, U16 *aDISAddr, T_PAR_HEADER *tDISHeader, U16 nDISMemSize, U16 nDISVer)
{
  U16 ret = 0;
  
  U16 nNvMemId;
  switch(id)
  {
    case Q_PAR_CFG_INDEX:
      nNvMemId = NVMEM_SE_PARAM;
    break;
    case Q_EVE_CFG_INDEX:
      nNvMemId = NVMEM_SE_EVECFG;
    break;
    default:
      return Q_PAR_NO_DEFINE;
    break;
    
  }
  
  if(id < DIS_CFG_NUM)
  {
    tDISCfg[id].addr     = aDISAddr;
    tDISCfg[id].header   = tDISHeader;
    tDISCfg[id].nLen     = nDISMemSize; 
    tDISCfg[id].nSwVer   = nDISVer;
    tDISCfg[id].nNvMemId = nNvMemId;
    
    memset((void*)aDISAddr,      0, nDISMemSize);
    memset((void*)tDISHeader,    0, sizeof(T_PAR_HEADER));
  }
  else
  {
    ret = 1;
  }

  return ret;
}
/**
 * @brief Initialization of parameters - loads parameters or sets default values.
 * @param[in] tParSet        Pointer to a structure with settings for the parameters module.
 * @return 0 when the reading was completed successfully, -1 otherwise.
 */
I16 parInit()
{
  I16 nRetVal = Q_INIT_LOAD_NOT_DEFAULT;
  
  U16 id = Q_PAR_CFG_INDEX;

  //par
  nDISParVer              = Q_PARAM_VERSION;
  aDISParAddr             = (U16 *)&tPar;
  nDISParMemSize          = sizeof(tPar);

  U16 ret = ParRegister(id, aDISParAddr, &tDISParHeader, nDISParMemSize, nDISParVer);
  if(ret != 0)
  {
    return Q_INIT_LOAD_REG;
  }
  
  
  parRefresh();  //Load default values of parameters

#if (CHAR_BIT == 16)
  nDefaultParCRC = crc16Array(aDISParAddr, nDISParMemSize);
#elif (CHAR_BIT == 8)
  nDefaultParCRC = crc16ArrayByte((U8*)aDISParAddr, nDISParMemSize);
#else
  #error Unsupported bit length!
#endif


  
  nDISParFlag = parLoad(id);
  if (nDISParFlag != Q_PAR_LOAD_OK)
  {
    if (parDefault(id) == Q_PAR_SET_DEFAULT)
    {
      parSave(id);
      nRetVal = Q_INIT_LOAD_DEFAULT;
    }
  }
  else if(nDefaultParCRC == tDISParHeader.nParamCRC)
  {
    nRetVal = Q_INIT_LOAD_OK;
  }
  else
  {
    rtos_aprintf("[par Log]:Default Par CRC: 0x%04x, Current Par CRC:0x%04x \n",nDefaultParCRC,tDISParHeader.nParamCRC);        
    nRetVal = Q_INIT_LOAD_NOT_DEFAULT;
  }

  if (nRetVal != Q_INIT_LOAD_OK)                               // Initial Parameter result diagnose
  {
    if(nRetVal == Q_INIT_LOAD_NOT_DEFAULT)
    {
//      bDiagOnce.bits.bParaNotDef  = 1;            // Parameter load Ok but not default parameter
      log_t_e("Parameter load Ok but not default parameter \n");
    }  
    if(nRetVal == Q_INIT_LOAD_DEFAULT)
    {
//      bDiagOnce.bits.bParaLoad  = 1;              // Parameter in flash load failed and default Parameter used flash
      log_t_e("Parameter in flash load failed and default Parameter used flash \n");
    }
  }
  else
  {
    log_t_e("Parameter load Ok : default parameter\n");
  }

  return nRetVal;
}


/**
 * @brief Initialization of event configure - loads from MRAM or sets default values.
 * @return 0 when the reading was completed successfully, -1 otherwise.
 */

I16 evecfgInit(void)
{
    I16 nRetVal = Q_INIT_LOAD_NOT_DEFAULT;

    U16 id = Q_EVE_CFG_INDEX;
    
    //evecfg
    nDISEveVer     = Q_EVE_CFG_VERSION;
    nDISEveMemSize = sizeof(stEveCfg);
    aDISEveAddr    = (U16*)&stEveCfg; 
    nEveNum        = EVE_GRP_NUM;

    U16 ret = ParRegister(id, aDISEveAddr, &tDISEveCfgHeader, nDISEveMemSize, nDISEveVer);
    if(ret != 0)
    {
      return Q_INIT_LOAD_REG;
    }
    
    eventDefaultInit();  //Load default values of parameters
#if (CHAR_BIT == 16)
    nDefaultEveCRC = crc16Array(aDISEveAddr, nDISEveMemSize);
#elif (CHAR_BIT == 8)
    nDefaultEveCRC = crc16ArrayByte((U8*)aDISEveAddr, nDISEveMemSize);
#else
    #error Unsupported bit length!
#endif
    nDISParFlag = parLoad(id);
    if (nDISParFlag != Q_PAR_LOAD_OK)
    {
      if (parDefault(id) == Q_PAR_SET_DEFAULT)
      {
        parSave(id);
        nRetVal = Q_INIT_LOAD_DEFAULT;
      }
    }
    else if(nDefaultEveCRC == tDISEveCfgHeader.nParamCRC)
    {
      nRetVal = Q_INIT_LOAD_OK;
    }
    else
    {
      rtos_aprintf("[par Log]:Default Eve CRC: 0x%04x, Current Eve CRC:0x%04x \n",nDefaultEveCRC,tDISEveCfgHeader.nParamCRC);        
      nRetVal = Q_INIT_LOAD_NOT_DEFAULT;
    }

    return nRetVal;
}


/**
 * @brief Handle of parameters (according to DisShow command).
 * @return 0 -when the service was completed successfully, -1-error.
 */
I16 parService(void)
{
  I16 nRetVal = Q_RUN_FAILED;

  if(nDISParCmd != Q_PAR_IELE_CMD)
  {
    rtos_aprintf("[par Log]:parService[%d] for [%d]",nDISParCmd, nAppChoose);
  }
  
  switch (nDISParCmd)
  {
    case Q_PAR_IELE_CMD:                              // No command
      nRetVal = Q_RUN_OK;
      break;

    case Q_PAR_LOAD_CMD:
      nDISParFlag = parLoad(nAppChoose);           // Load parameters from a non-volatile memory

      if (nDISParFlag == Q_PAR_LOAD_OK)
      {
        nRetVal = Q_RUN_OK;
      }
      else
      {
        nRetVal = Q_RUN_FAILED;
      }

      break;

    case Q_PAR_SAVE_CMD:
      nDISParFlag = parSave(nAppChoose);           // Save parameters to a non-volatile memory

      if (nDISParFlag == Q_PAR_SAVE_OK)
      {
        nRetVal = Q_RUN_OK;
      }
      else
      {
        nRetVal = Q_RUN_FAILED;
      }

      break;

    case Q_PAR_REINIT_CMD:
      nDISParFlag = parReinitial(nAppChoose);         // Recount of parameters

      if (nDISParFlag == Q_PAR_REINIT_OK)
      {
        nRetVal = Q_RUN_OK;
      }
      else
      {
        nRetVal = Q_RUN_FAILED;
      }

      break;

    case Q_PAR_DEFAULT_CMD:
      nDISParFlag = parDefault(nAppChoose);        //Set default values of parameters

      if (nDISParFlag == Q_PAR_SET_DEFAULT)
      {
        nRetVal = Q_RUN_OK;
      }
      else
      {
        nRetVal = Q_RUN_FAILED;
      }

      break;

    default:
      nRetVal = Q_RUN_FAILED;
      break;
  }
  nDISParCmd = Q_PAR_IELE_CMD ;
  if (nRetVal == Q_RUN_FAILED)
  {
    rtos_aprintf("[par Log]:parService failed  :0x%04x \n", nDISParFlag);
  }

  return nRetVal;
}

//---------------------------------------------------------------------------
// EC1 C8B Private functions definitions
//---------------------------------------------------------------------------

/**
 * @brief Loads parameters from non-volatile memory.
 * @return 1 when the reading was completed successfully, error code otherwise.
 */
static U16 parLoad(U16 id)
{
  U32 nResult;
  U16 nRetVal = Q_PAR_IDLE;
  char *path= NULL;
  FILE *pFIL;
  
  T_PAR_CFG *pDISCfg;
  switch(id)
  {
    case Q_PAR_CFG_INDEX:
      pDISCfg = &tDISCfg[Q_PAR_CFG_INDEX];
      path    = cParPath;
    break;
    case Q_EVE_CFG_INDEX:
      pDISCfg = &tDISCfg[Q_EVE_CFG_INDEX];
      path    = cEvePath;
    break;
    default:
      return Q_PAR_NO_DEFINE;
    break;
  }

    
  pFIL = fopen(path, "r");
  if(pFIL != NULL)
  {
    nResult = fread((void*)pDISCfg->header, sizeof(T_PAR_HEADER),1,pFIL);
    if (nResult != 1)
    {
      nRetVal = Q_PAR_ERR_READ_HEADER;
      rtos_aprintf("[par Log]:Head read error \n");        
    }
    else
    {
      if (pDISCfg->header->nSWID != nSoftwareID)
      {
        nRetVal = Q_PAR_WRONG_SWID;
        rtos_aprintf("[par Log]:SWID read error \n");        
      }
      else
      {
#if (CHAR_BIT == 16)
        if (pDISCfg->header->nHeaderCRC != crc16Array((U16 *)pDISCfg->header, sizeof(T_PAR_HEADER) - sizeof(pDISCfg->header->nHeaderCRC)))
#elif (CHAR_BIT == 8)
        if (pDISCfg->header->nHeaderCRC != crc16ArrayByte((U8 *) pDISCfg->header, sizeof(T_PAR_HEADER) - sizeof(pDISCfg->header->nHeaderCRC)))
#else
#error Unsupported bit length!
#endif
        {
          nRetVal = Q_PAR_WRONG_HEADER_CRC;
          rtos_aprintf("[par Log]:Head crc read error \n");                            
        }
        else
        {
          if (pDISCfg->header->nParamVersion != pDISCfg->nSwVer)
          {
            nRetVal = Q_PAR_WRONG_VER;
            rtos_aprintf("[par Log]:Version read error[%d]:[%d] \n",pDISCfg->header->nParamVersion,pDISCfg->nSwVer);                                                  
          }
          else
          {
            if (pDISCfg->header->nParamLength != pDISCfg->nLen)
            {
              nRetVal = Q_PAR_WRONG_LEN;
              rtos_aprintf("[par Log]:Len read error[%d]:[%d] \n", pDISCfg->header->nParamLength, pDISCfg->nLen);                            
            }
          }
        }              
      }
    }

    if (nRetVal == Q_PAR_IDLE)
    {
      nResult = fread((void*)pDISCfg->addr, pDISCfg->nLen,1,pFIL);
      if (nResult != 1)
      {
        nRetVal = Q_PAR_ERR_READ_PAR;
        rtos_aprintf("[par Log]:data read error \n");                                            
      }
      else
      {
#if (CHAR_BIT == 16)
        if (pDISCfg->header->nParamCRC != crc16Array((U16 *) pDISCfg->addr, pDISCfg->nLen))
#elif (CHAR_BIT == 8)
        if (pDISCfg->header->nParamCRC != crc16ArrayByte((U8 *) pDISCfg->addr, pDISCfg->nLen))
#else
#error Unsupported bit length!
#endif
        {
          nRetVal = Q_PAR_WRONG_PAR_CRC;
          rtos_aprintf("[par Log]:data crc read error \n");                            
        }
        else
        {
          nRetVal = Q_PAR_LOAD_OK;
        }
      }       
    }
  }

  if(pFIL != NULL)
  {
    fclose(pFIL);
  }
  
  return nRetVal;
}

/**
 * @brief Save parameters to a non-volatile memory.
 * @return 2 when the reading was completed successfully, error code otherwise.
 */
static U16 parSave(U16 id)
{
  U16 nRetVal = Q_PAR_IDLE;
  char *path= NULL;
  FILE *pFIL;
  
  T_PAR_CFG *pDISCfg;
  switch(id)
  {
    case Q_PAR_CFG_INDEX:
      pDISCfg = &tDISCfg[Q_PAR_CFG_INDEX];
      path    = cParPath;
    break;
    case Q_EVE_CFG_INDEX:
      pDISCfg = &tDISCfg[Q_EVE_CFG_INDEX];
      path    = cEvePath;
    break;
    default:
      return Q_PAR_NO_DEFINE;
    break;
  }
  
  fillHeader(pDISCfg);

  
  pFIL = fopen(path, "wb+");
  if(pFIL != NULL)
  {
    U32 byteswritten = 0; 
    byteswritten = fwrite((void *)pDISCfg->header, sizeof(T_PAR_HEADER),1,pFIL);
    if (byteswritten != 1)
    {
      nRetVal = Q_PAR_ERR_WRITE_HEADER;
      rtos_aprintf("[par Log]:Save header failed  :0x%04x \n", nRetVal);
    }
    else
    {
      byteswritten = fwrite((void *)pDISCfg->addr, pDISCfg->nLen,1,pFIL);
      if (byteswritten != 1)
      {
        nRetVal = Q_PAR_ERR_WRITE_PAR;
        rtos_aprintf("[par Log]:Save failed  :0x%04x \n", nRetVal);
      }
      else
      {
        nRetVal = Q_PAR_SAVE_OK;
        rtos_aprintf("[par Log]:Save OK !\n");
      }
    }
  }
  else
  {
    nRetVal = Q_PAR_ERR_WRITE_HEADER;
    rtos_aprintf("[par Log]:Save header failed  :0x%04x \n", nRetVal);
  }

  if(pFIL != NULL)
  {
    fclose(pFIL);
  }

  return nRetVal;
}

/**
 * @brief Set default values to parameters.
 * @return 4 when completed successfully, error code otherwise.
 */
static U16 parDefault(U16 id)
{
    U16 nRetVal = Q_PAR_IDLE;

    T_PAR_CFG *pDISCfg;
    switch(id)
    {
      case Q_PAR_CFG_INDEX:
      {
        pDISCfg = &tDISCfg[Q_PAR_CFG_INDEX];
        memset(pDISCfg->header,  0, sizeof(T_PAR_HEADER));
        memset(pDISCfg->addr,    0, pDISCfg->nLen);
        parRefresh();  //Load default values of parameters
        fillHeader(pDISCfg);
        nRetVal = Q_PAR_SET_DEFAULT;
      }
      break;
      
      case Q_EVE_CFG_INDEX:
      {
        pDISCfg = &tDISCfg[Q_EVE_CFG_INDEX];
        memset(pDISCfg->header,  0, sizeof(T_PAR_HEADER));
        memset(pDISCfg->addr,    0, pDISCfg->nLen);
        eventDefaultInit();
        fillHeader(pDISCfg);
        nRetVal = Q_PAR_SET_DEFAULT;   
      }
      break;
      
      default:
        return Q_PAR_NO_DEFINE;
      break;
        
    }

    
    return nRetVal;
}

/**
 * @brief Recount of parameters.
 * @return 8 when completed successfully, error code otherwise.
 */
static U16 parReinitial(U16 id)
{
  U16 nRetVal = Q_PAR_IDLE;

  switch(id)
  {
    case Q_PAR_CFG_INDEX:
      nRetVal = parReinit();
    break;
    case Q_EVE_CFG_INDEX:

    break;
    default:
      return Q_PAR_NO_DEFINE;
    break;
  }
  
  return nRetVal;
}

/**
 * @brief Setting of parameters header
 */
static void fillHeader(T_PAR_CFG *pDISCfg)
{
  pDISCfg->header->nSWID           = nSoftwareID;
  pDISCfg->header->nParamVersion   = pDISCfg->nSwVer;
  pDISCfg->header->nLastChangeDate = RealTimeAct_DW;
  pDISCfg->header->nParamLength    = pDISCfg->nLen;
#if (CHAR_BIT == 16)
  pDISCfg->header->nParamCRC  = crc16Array((U16 *)pDISCfg->addr,   pDISCfg->nLen);
  pDISCfg->header->nHeaderCRC = crc16Array((U16 *)pDISCfg->header, sizeof(T_PAR_HEADER) - sizeof(pDISCfg->header->nHeaderCRC));
#elif (CHAR_BIT == 8)
  pDISCfg->header->nParamCRC  = crc16ArrayByte((U8 *)pDISCfg->addr,   pDISCfg->nLen);
  pDISCfg->header->nHeaderCRC = crc16ArrayByte((U8 *)pDISCfg->header, sizeof(T_PAR_HEADER) - sizeof(pDISCfg->header->nHeaderCRC));
#else
#error Unsupported bit length!
#endif
}

