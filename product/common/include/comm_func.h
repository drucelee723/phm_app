/**
 * @file comm_func.h
 * @brief common function
 * @version 0.1
 * @date 2022-09-06
 * 
 */

#ifndef __COMM_FUNC_H__
#define __COMM_FUNC_H__

#include "comm_def.h"
#include "kwt_log.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"{
#endif
#endif /* __cplusplus */


/**
 * @description: parse string of buffer
 * @param [in] str  string of buffer
 * @param [in] key  key
 * @param [out] value  value of key
 * @return 0 success, else failure
 */
int KWT_COMM_ParseStr(char *str, char *key, int *value);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __COMM_FUNC_H__ */
