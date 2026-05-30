/**
 * @file kwt_iniparse.h
 * @author liuguangyu@inovance.com
 * @brief ini file parser header
 * @version 0.1
 * @date 2022-09-06
 * 
 */

#ifndef __KWT_INIPARSE_H__
#define __KWT_INIPARSE_H__

#ifdef __cplusplus
#if __cplusplus
extern "C"
{
#endif
#endif /* __cplusplus */

#include "comm_error_code.h"
#include <comm_def.h>
#include <kwt_base.h>

/**
 * @description: Load ini file initial
 * @param [in]	pFileName INI file name
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_Load(const CHAR_X *pFileName);

/**
 * @description: Get boolean
 * @param [in]	pFileName	ini file
 * @param [in]	pTitle   	section
 * @param [in]	pKey	    key
 * @param [out] value       get result
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_GetBool(const PCHAR_X pFilename, const PCHAR_X pTitle, const PCHAR_X pKey, BOOL_X *value);

/**
 * @description: Get string
 * @param [in]	pFileName   ini file
 * @param [in]	pTitle   	section
 * @param [in]	pKey	    key
 * @param [out] pOutStr     get result
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_GetString(const PCHAR_X pFilename, const PCHAR_X pTitle, const PCHAR_X pKey, PCHAR_X pOutStr);

/**
 * @description: Get integer
 * @param[in]	pFileName	ini file
 * @param[in]	pTitle   	section
 * @param[in]	pKey	    key
 * @param[out]  value       get result
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_GetInt(const PCHAR_X pFilename, const PCHAR_X pTitle, const PCHAR_X pKey, PINT_X value);

/**
 * @description: Get double
 * @param [in]	pFileName	ini file
 * @param [in]	pTitle   	section
 * @param [in]	pKey	    key
 * @param [out] value       get result
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_GetDouble(const PCHAR_X pFilename, const PCHAR_X pTitle, const PCHAR_X pKey, PDOUBLE_X value);

/**
 * @description: set key-value
 * @param [in]	 pFileName	ini file
 * @param [in]	 pTitle   	section
 * @param [in]	 pKey	    key
 * @param [in]  pValue      set value
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_SetKey(const PCHAR_X pFilename, const PCHAR_X pTitle, const PCHAR_X pKey, PCHAR_X pValue);


/**
 * @description: Free dictionary resource
 * @param [in]	 pFileName  ini file
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_FreeDict(const PCHAR_X pFilename);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */

#endif /* __KWT_INIPARSE_H__ */
