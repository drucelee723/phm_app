/*
 * @Author: ljx
 * @Date: 2024-11-13 15:30:12
 * @LastEditors: ljx
 * @LastEditTime: 2025-08-19 13:45:11
 * @FilePath: \shenzhen_l16d2_phm_app\product\modules\kwt_log\src\kwt_log.c
 * @Description: 
 * 
 * Copyright (c) 2025 by 10033607 , All Rights Reserved. 
 */
#include "log.h"
#include "elog.h"
#include "kwt_iniparse.h"

bool bPrintEnable = false;
/**
 * @brief init log module,get pars from ini file
 * @return none
 */
EKWT_ERR_CODE kwt_log_init(void)
{
    KWT_INIParse_GetBool(INI_FILE_NAME, INI_LOG_SECTION, INI_LOG_ENABLE, &bPrintEnable);
    elog_init();
    kwt_log_set_fmt(KWT_LOG_LEVEL_ASSERT, KWT_LOG_FMT_ALL);
    kwt_log_set_fmt(KWT_LOG_LEVEL_ERROR, KWT_LOG_FMT_LVL | KWT_LOG_FMT_TAG | KWT_LOG_FMT_TIME);
    kwt_log_set_fmt(KWT_LOG_LEVEL_WARNING, KWT_LOG_FMT_LVL | KWT_LOG_FMT_TAG | KWT_LOG_FMT_TIME);
    kwt_log_set_fmt(KWT_LOG_LEVEL_INFO, KWT_LOG_FMT_LVL | KWT_LOG_FMT_TAG | KWT_LOG_FMT_TIME);
    kwt_log_set_fmt(KWT_LOG_LEVEL_DEBUG, KWT_LOG_FMT_ALL & ~KWT_LOG_FMT_FUNC);
    kwt_log_set_fmt(KWT_LOG_LEVEL_VERBOSE, KWT_LOG_FMT_ALL & ~KWT_LOG_FMT_FUNC);
    
}

/**
 * @brief deinit log module
 * @return none
 */
void kwt_log_deinit(void)
{
    elog_deinit();
}

/**
 * @brief set log level and log fmt
 * @param [in] level KWT_LOG_LEVEL_EN
 * @param [in] fmt KWT_LOG_FMT
 * @return none
 */
void kwt_log_set_fmt(KWT_LOG_LEVEL_EN level, UINT8_X fmt)
{
    elog_set_fmt((UINT8_X)level,fmt);
}

void kwt_log_printf(UINT8_X mode,KWT_LOG_LEVEL_EN level, const PCHAR_X file, const PCHAR_X func,
        const LONG_X line, const PCHAR_X format, ...)
{
    va_list args;
    va_start(args, format);
    va_end(args);
    elog_output(mode,(UINT8_X)level,"",file,func,line,format, args);
}

void log_printf(UINT8_X mode,KWT_LOG_LEVEL_EN level, const PCHAR_X file, const PCHAR_X func,
        const LONG_X line, const PCHAR_X format, ...)
{
    if(bPrintEnable)
    {
        va_list args;
        va_start(args, format);
        va_end(args);
        elog_output(mode,(UINT8_X)level,"",file,func,line,format, args);
    }
}

void kwt_log_start()
{
    elog_start();
}

void kwt_log_stop()
{
    elog_stop();
}