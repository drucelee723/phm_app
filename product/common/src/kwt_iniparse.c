/**
 * @file kwt_iniparse.c
 * @author liuguangyu@inovance.com
 * @brief INI file config parser interface
 * @version 0.1
 * @date 2022-09-06
 * 
 */
#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include "kwt_log.h"
#include "iniparser.h"
#include "kwt_iniparse.h"

#define     INI_FILES_MAX   16
#define     INI_NAME_LEN    64
#define     TAG             "kwt_iniparse"

#define KWT_LOG_ERR(tag,...) printf(__VA_ARGS__)

typedef struct 
{
    BOOL_X  bUsed;
    CHAR_X  name[INI_NAME_LEN];
    dictionary  *ini;

}KWT_INIPARSE_ATTR_ST;

KWT_INIPARSE_ATTR_ST stIniAttr[INI_FILES_MAX];

/**
 * @description: Get ini file attribute
 * @param [in]	pFileName	ini file
 * @return return KWT_INIPARSE_ATTR_ST pointer if success, NULL if failed
 */
static KWT_INIPARSE_ATTR_ST *KWT_INIParse_GetDicAttr(const CHAR_X *pFileName)
{
    if(NULL == pFileName)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_GetDicAttr failed!\n");
		return NULL;
    }

    INT_X i = 0;

    for(i = 0; i < INI_FILES_MAX; i++)
    {
        if(stIniAttr[i].bUsed)
        {
           if(!strcmp(stIniAttr[i].name, pFileName))
           {
               return &stIniAttr[i];
           }
        }
    }

    /* no found index */
    if(INI_FILES_MAX == i)
    {
        KWT_LOG_ERR(TAG, "Not found %s, Please load it before used!\n", pFileName);
    }

    return NULL;
}


/**
 * @description: Load ini file initial
 * @param [in]	pFileName INI file name
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_Load(const CHAR_X *pFileName)
{
    if(NULL == pFileName)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_Load failed.\n");
		return KWT_PARM_NULL_PTR;
    }

    INT_X i = 0;
    CHAR_X tmpPath[64] = {0};

    sprintf(tmpPath, "%s/%s", INI_FILE_PATH, pFileName);
 
    for(i = 0; i < INI_FILES_MAX; i++)
    {
        if(!stIniAttr[i].bUsed)
        {
            stIniAttr[i].ini = iniparser_load(tmpPath);
            if(NULL == stIniAttr[i].ini)
            {
                KWT_LOG_ERR(TAG, "iniparser_load failed!\n");
                return KWT_PARM_NULL_PTR;
            }
            strcpy(stIniAttr[i].name, pFileName);
            stIniAttr[i].bUsed = KWT_TRUE;
            break;
        }
    }

    if(INI_FILES_MAX == i)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_Load failed, load files full!\n");
        return KWT_INI_LOAD_FILE_FULL;
    }

    return KWT_OK;
}


/**
 * @description: Get boolean
 * @param [in]	pFileName	ini file
 * @param [in]	pTitle   	section
 * @param [in]	pKey	    key
 * @param [out] value       get result
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_GetBool(const PCHAR_X pFilename, const PCHAR_X pTitle, const PCHAR_X pKey, BOOL_X *value)
{
    if(NULL == pFilename || NULL == pTitle || NULL == pKey || NULL == value)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_GetBool failed.\n");
		return KWT_PARM_NULL_PTR;
    }

    KWT_INIPARSE_ATTR_ST *pAttr = NULL;
    CHAR_X tmpStr[128] = {0};
    INT_X ret = KWT_ERR;

    pAttr= KWT_INIParse_GetDicAttr(pFilename);
    if(NULL == pAttr)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_GetDicAttr failed, flie name : [%s]\n", pFilename);
        return KWT_INI_GET_DIC_ATTR_FAILED;
    }

    sprintf(tmpStr, "%s:%s", pTitle, pKey);

    /*error return -1*/
    ret = iniparser_getboolean(pAttr->ini, tmpStr, KWT_ERR);
    if(KWT_ERR == ret)
    {
        KWT_LOG_ERR(TAG, "iniparser_getboolean failed!,file[%s], title[%s], key[%s]\n", pFilename, pTitle, pKey);
        return KWT_INI_GET_PARAM_FAILED;
    }

    *value = (BOOL_X)ret;

    return KWT_OK;  
}


/**
 * @description: Get integer
 * @param[in]	pFileName	ini file
 * @param[in]	pTitle   	section
 * @param[in]	pKey	    key
 * @param[out] value        get result
 * @return 0 success， -1 failed
 * @attention -2^31 is used for no found, return error
 */
INT_X KWT_INIParse_GetInt(const PCHAR_X pFilename, const PCHAR_X pTitle, const PCHAR_X pKey, PINT_X value)
{
    if(NULL == pFilename || NULL == pTitle || NULL == pKey || NULL == value)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_GetInt failed.\n");
		return KWT_PARM_NULL_PTR;
    }

    KWT_INIPARSE_ATTR_ST *pAttr = NULL;
    CHAR_X tmpStr[128] = {0};
    INT_X err = (INT_X)1 << 31;
    INT_X ret = err;

    pAttr= KWT_INIParse_GetDicAttr(pFilename);
    if(NULL == pAttr)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_GetDicAttr failed, flie name : [%s]\n", pFilename);
        return KWT_INI_GET_DIC_ATTR_FAILED;
    }

    sprintf(tmpStr, "%s:%s", pTitle, pKey);

    /*error return -1*/
    ret = iniparser_getint(pAttr->ini, tmpStr, err);
    if(err == ret)
    {
        KWT_LOG_ERR(TAG, "iniparser_getint failed!,file[%s], title[%s], key[%s]\n", pFilename, pTitle, pKey);
        return KWT_INI_GET_PARAM_FAILED;
    }

    *value = ret;

    return KWT_OK;  
}

/**
 * @description: Get double
 * @param [in]	pFileName	ini file
 * @param [in]	pTitle   	section
 * @param [in]	pKey	    key
 * @param [out] value       get result
 * @return 0 success， -1 failed
 * @attention DBL_MAX is used for no found, return error
 */
INT_X KWT_INIParse_GetDouble(const PCHAR_X pFilename, const PCHAR_X pTitle, const PCHAR_X pKey, PDOUBLE_X value)
{
    if(NULL == pFilename || NULL == pTitle || NULL == pKey || NULL == value)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_GetDouble failed.\n");
		return KWT_PARM_NULL_PTR;
    }

    KWT_INIPARSE_ATTR_ST *pAttr = NULL;
    CHAR_X tmpStr[128] = {0};
    DOUBLE_X err = DBL_MAX;
    DOUBLE_X ret = err;

    pAttr= KWT_INIParse_GetDicAttr(pFilename);
    if(NULL == pAttr)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_GetDicAttr failed, flie name : [%s]\n", pFilename);
        return KWT_INI_GET_DIC_ATTR_FAILED;
    }

    sprintf(tmpStr, "%s:%s", pTitle, pKey);

    /* error return -1 */
    ret = iniparser_getdouble(pAttr->ini, tmpStr, err);
    if(err == ret)
    {
        KWT_LOG_ERR(TAG, "iniparser_getdouble failed!,file[%s], title[%s], key[%s]\n", pFilename, pTitle, pKey);
        return KWT_INI_GET_PARAM_FAILED;
    }

    *value = ret;

    return KWT_OK;  
}

/**
 * @description: Get string
 * @param [in]	pFileName   ini file
 * @param [in]	pTitle   	section
 * @param [in]	pKey	    key
 * @param [out] pOutStr     get result
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_GetString(const PCHAR_X pFilename, const PCHAR_X pTitle, const PCHAR_X pKey, PCHAR_X pOutStr)
{
    if(NULL == pFilename || NULL == pTitle || NULL == pKey || NULL == pOutStr)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_GetString failed.\n");
		return KWT_PARM_NULL_PTR;
    }

    KWT_INIPARSE_ATTR_ST *pAttr = NULL;
    CHAR_X tmpStr[128] = {0};
    PCHAR_X pTemGetStr = NULL;

    pAttr= KWT_INIParse_GetDicAttr(pFilename);
    if(NULL == pAttr)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_GetDicAttr failed, flie name : [%s]\n", pFilename);
        return KWT_INI_GET_DIC_ATTR_FAILED;
    }

    sprintf(tmpStr, "%s:%s", pTitle, pKey);
 
    /* error return NULL */
    pTemGetStr = iniparser_getstring(pAttr->ini, tmpStr, NULL);
    if(NULL == pTemGetStr)
    {
        KWT_LOG_ERR(TAG, "iniparser_getstring failed!,file[%s], title[%s], key[%s]\n", pFilename, pTitle, pKey);
        return KWT_INI_GET_PARAM_FAILED;
    }

    strcpy(pOutStr, pTemGetStr);

    return KWT_OK;
}

/**
 * @description: set key-value
 * @param [in]	 pFileName	ini file
 * @param [in]	 pTitle   	section
 * @param [in]	 pKey	    key
 * @param [in]  pinStr      set value
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_SetKey(const PCHAR_X pFilename, const PCHAR_X pTitle, const PCHAR_X pKey, PCHAR_X pValue)
{

    if(NULL == pFilename || NULL == pTitle || NULL == pKey || NULL == pValue )
    {
        KWT_LOG_ERR(TAG, "failed, empty point.\n");
		return KWT_PARM_NULL_PTR;
    }

    KWT_INIPARSE_ATTR_ST *pAttr = NULL;
    CHAR_X tmpStr[128] = {0};
    INT_X ret = KWT_ERR;
    CHAR_X tmpPath[64] = {0};
    FILE* fp;

    sprintf(tmpPath, "%s/%s", INI_FILE_PATH, pFilename);

    pAttr = KWT_INIParse_GetDicAttr(pFilename);
    if (NULL == pAttr)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_GetDicAttr failed, flie name : [%s]\n", pFilename);
        return KWT_INI_GET_DIC_ATTR_FAILED;
    }

    sprintf(tmpStr, "%s:%s", pTitle, pKey);

    ret = iniparser_set(pAttr->ini, tmpStr, pValue);
    if(KWT_OK != ret)
    {
        KWT_LOG_ERR(TAG, "iniparser_set failed!, title[%s], key[%s]\n", pTitle, pKey);
        return KWT_INI_SET_PARAM_FAILED;
    }

    fp = fopen(tmpPath, "wt+");
    if(NULL == fp)
    {
        KWT_LOG_ERR(TAG, "fopen failed!\n");
        return KWT_INI_OPEN_FILE_FAILED;
    }

    /* put dictionary's value save into ini file */
    iniparser_dump_ini(pAttr->ini, fp);

    fclose(fp);

    return KWT_OK;
}

/**
 * @description: Free dictionary resource
 * @param [in]	 pFileName  ini file
 * @return 0 success， -1 failed
 */
INT_X KWT_INIParse_FreeDict(const PCHAR_X pFilename)
{
    if(NULL == pFilename)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_FreeDict failed.\n");
		return KWT_PARM_NULL_PTR;
    }

    KWT_INIPARSE_ATTR_ST *pAttr = NULL;

    pAttr = KWT_INIParse_GetDicAttr(pFilename);
    if(NULL == pAttr)
    {
        KWT_LOG_ERR(TAG, "KWT_INIParse_GetDicAttr failed!\n");
        return KWT_INI_GET_DIC_ATTR_FAILED;
    }

    iniparser_freedict(pAttr->ini);
    memset(pAttr, 0, sizeof(KWT_INIPARSE_ATTR_ST));

    return KWT_OK;

}

 


