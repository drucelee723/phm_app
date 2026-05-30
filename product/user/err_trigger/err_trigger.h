/**
 * @file err_service.h
 * @author liuguangyu@inovance.com
 * @brief error serive header
 * @version 0.1
 * @date 2023-03-07
 */

#include "ec1_lib_types_vrs00715/ec1_lib_types_vrs00715.h"

//--------------------------------------------------------------------------------------------------
// defintion for offline trigger configuration
//--------------------------------------------------------------------------------------------------
#define TRIGGER_MOD_NUM 2u
#pragma pack (2)
typedef struct
{
  U32 nVar1Add;                  /**< Address of variable 1 */
  U16 nVar1Type;                 /**< Type of variable 1 */
  U32 nVar2Add;                  /**< Address of variable 2 */
  U16 nVar2Type;                 /**< Type of variable 2 */
  I32 nConstVar;                 /**< Constant value */
  U16 nVarCondition;             /**< Type of trigger-condition */
}ST_TRIGGER_VAR;

typedef struct
{
  ST_TRIGGER_VAR stTrigVar1;
  ST_TRIGGER_VAR stTrigVar2;
  U16 nModCondition;            /**< Type of trigger-condition */
}ST_TRIGGER_MOD;

typedef struct
{
  ST_TRIGGER_MOD stTrigModule[TRIGGER_MOD_NUM];
  U16            nCRC;
}ST_TRIGGER_CFG;
#pragma pack ( )