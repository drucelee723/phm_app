/**
 * @file err_service.c
 * @author liuguangyu@inovance.com
 * @brief error service
 * @version 0.1
 * @date 2023-03-07
 */

#include "ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"
#include "ec1_lib_dis32_vrs00727/dis32_sampling.h"
#include "ec1_lib_glib_vrs00736/crc16/crc16.h"
#include "err_trigger.h"
#include "dis32_err.h"


//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------
// error registers

U16 nErrTriggerInit;
U16 nErrTriggerInitSucc;
U16 nErrTriggerInitFail;
U16 bErrTriggerInitCmd;

ST_TRIGGER_MOD stTrigModule[TRIGGER_MOD_NUM];
ST_TRIGGER_CFG stTrigCfg;

U16 errTrigger(ST_TRIGGER_VAR *pTrigVar)
{
    U16 ret = 0;
    I32 nValue1_i32;
    I32 nValue2_i32;

    // Value of the first variable:
    switch (pTrigVar->nVar1Type & (Q_SC_SIGNED | Q_SC_U8 | Q_SC_U16 | Q_SC_U32 | Q_SC_F32))
    {
#if(CHAR_BIT == 8)

      case Q_SC_SIGNED | Q_SC_U8:
        nValue1_i32 = *((I8  *) pTrigVar->nVar1Add);
        break;

      case               Q_SC_U8:
        nValue1_i32 = *((U8  *) pTrigVar->nVar1Add);
        break;
#endif

      case Q_SC_SIGNED | Q_SC_U16:
        nValue1_i32 = *((I16 *) pTrigVar->nVar1Add);
        break;

      case               Q_SC_U16:
        nValue1_i32 = *((U16 *) pTrigVar->nVar1Add);
        break;

      case Q_SC_SIGNED | Q_SC_U32:
        nValue1_i32 = *((I32 *) pTrigVar->nVar1Add);
        break;

      case               Q_SC_U32:
        nValue1_i32 = (I32)(*((U32 *) pTrigVar->nVar1Add));
        break;

      case               Q_SC_F32:
        nValue1_i32 = (I32)(*((F32 *) pTrigVar->nVar1Add));
        break;
        
      default:
        nValue1_i32 = 0;
        break;
    }

    // Value of the second variable:
    if (pTrigVar->nVar2Add)
    {
      switch (pTrigVar->nVar2Type & (Q_SC_SIGNED | Q_SC_U8 | Q_SC_U16 | Q_SC_U32 | Q_SC_F32))
      {
#if(CHAR_BIT == 8)

        case Q_SC_SIGNED | Q_SC_U8:
          nValue2_i32 = *((I8  *) pTrigVar->nVar2Add);
          break;

        case Q_SC_U8:
          nValue2_i32 = *((U8  *) pTrigVar->nVar2Add);
          break;
#endif

        case Q_SC_SIGNED | Q_SC_U16:
          nValue2_i32 = *((I16 *) pTrigVar->nVar2Add);
          break;

        case Q_SC_U16:
          nValue2_i32 = *((U16 *) pTrigVar->nVar2Add);
          break;

        case Q_SC_SIGNED | Q_SC_U32:
          nValue2_i32 = *((I32 *) pTrigVar->nVar2Add);
          break;

        case Q_SC_U32:
          nValue2_i32 = (I32)(*((U32 *) pTrigVar->nVar2Add));
          break;

        case Q_SC_F32:
          nValue2_i32 = (I32)(*((F32 *) pTrigVar->nVar2Add));
          break;

        default:
          nValue2_i32 = 0;
          break;
      }
    }
    else
    {
      nValue2_i32 = pTrigVar->nConstVar;
    }

    //Test podle typu zadane podminky:
    switch (pTrigVar->nVarCondition)
    {
      case Q_SC_EQUAL:
        if (nValue1_i32 == nValue2_i32)
        {
          ret = 1;
        }

        break;

      case Q_SC_NEQUAL:
        if (nValue1_i32 != nValue2_i32)
        {
          ret = 1;
        }

        break;

      case Q_SC_GREATER:
        if (nValue1_i32 >  nValue2_i32)
        {
          ret = 1;
        }

        break;

      case Q_SC_GREATEREQ:
        if (nValue1_i32 >= nValue2_i32)
        {
          ret = 1;
        }

        break;

      case Q_SC_LESS:
        if (nValue1_i32 <  nValue2_i32)
        {
          ret = 1;
        }

        break;

      case Q_SC_LESSEQ:
        if (nValue1_i32 <= nValue2_i32)
        {
          ret = 1;
        }

        break;

      case Q_SC_BITSET:
        if (nValue1_i32 & nValue2_i32)
        {
          ret = 1;
        }

        break;

      case Q_SC_BITCLEAR:
        if ((nValue1_i32 & nValue2_i32) == 0)
        {
          ret = 1;
        }

        break;

      default:
        /* intentionally left empty */
        break;
    }
    return ret;    
}

U16 errTriggerLogic(ST_TRIGGER_MOD *pTrigMod)
{
  U16 ret = 0;
  U16 var_ret1 = 0;
  U16 var_ret2 = 0;

  var_ret1 = errTrigger(&pTrigMod->stTrigVar1);
  if(pTrigMod->nModCondition != Q_MC_VOID)
  {
        var_ret2 = errTrigger(&pTrigMod->stTrigVar2);
  }
  
  switch (pTrigMod->nModCondition)
  {
    case Q_MC_AND:
      ret = var_ret1 && var_ret2;
    break;
  
    case Q_MC_OR:
      ret = var_ret1 || var_ret2;
    break;

    case Q_MC_VOID:
      ret = var_ret1;
    break;

    default:

    break;
  }
  return ret;
  
}

void errTriggerInit(void)
{
   U16 nCRC;
   nErrTriggerInit += 1;
   nCRC = crc16ArrayByte((const U8 *)&stTrigCfg, sizeof(ST_TRIGGER_CFG) - 2u);

   if(stTrigCfg.nCRC == nCRC)
   {
      memcpy((U16 *)&stTrigModule, (U16 *)&stTrigCfg, sizeof(ST_TRIGGER_MOD) * TRIGGER_MOD_NUM);
      nErrTriggerInitSucc += 1;
   }
   else
   {
     memset((U16 *)&stTrigModule, 0, sizeof(ST_TRIGGER_MOD) * TRIGGER_MOD_NUM);
     nErrTriggerInitFail += 1;
   }
}

void errTriggerService(void)
{
  if(bErrTriggerInitCmd == 1)
  {
    errTriggerInit();
    fErrF1_0 = 0;
    fErrF1_1 = 0;
    bErrTriggerInitCmd = 0;
  }
  else
  {
    fErrF1_0 |= errTriggerLogic(&stTrigModule[0]);
    fErrF1_1 |= errTriggerLogic(&stTrigModule[1]);
  }
}