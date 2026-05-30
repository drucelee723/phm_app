#ifndef LOG_H
#define LOG_H

#include "kwt_log.h"

#define INI_LOG_SECTION                 "log"
#define INI_LOG_FILE_NAME_KEY           "name"
#define INI_LOG_FILE_MAX_SIZE_KEY       "maxSize"
#define INI_LOG_FILE_MAX_NUM_KEY        "maxNum"
#define INI_LOG_ENABLE                  "enable"

#define ELOG_FILE_FLUSH_CACHE_ENABLE 1
    #define log(mode, ...) \
            log_printf(mode, KWT_LOG_LEVEL_DEFAULT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_a(mode, ...) \
            log_printf(mode, KWT_LOG_LEVEL_ASSERT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_e(mode, ...) \
            log_printf(mode, KWT_LOG_LEVEL_ERROR, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_w(mode, ...) \
            log_printf(mode, KWT_LOG_LEVEL_WARNING, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_i(mode, ...) \
            log_printf(mode, KWT_LOG_LEVEL_INFO, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
    
    #define log_d(mode, ...) \
            log_printf(mode, KWT_LOG_LEVEL_DEBUG, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
  
    #define log_v(mode, ...) \
            log_printf(mode, KWT_LOG_LEVEL_VERBOSE, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_uart(...) \
            log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_DEFAULT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_uart_a(...) \
            log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_ASSERT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_uart_e(...) \
            log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_ERROR, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_uart_w(...) \
            log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_WARNING, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_uart_i(...) \
            log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_INFO, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
    
    #define log_uart_d(...) \
            log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_DEBUG, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
  
    #define log_uart_v(...) \
            log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_VERBOSE, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_f(...) \
            log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_DEFAULT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_f_a(...) \
            log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_ASSERT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_f_e(...) \
            log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_ERROR, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_f_w(...) \
            log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_WARNING, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_f_i(...) \
            log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_INFO, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
    
    #define log_f_d(...) \
            log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_DEBUG, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
  
    #define log_f_v(...) \
            log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_VERBOSE, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_t(...) \
            log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_DEFAULT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_t_a(...) \
            log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_ASSERT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_t_e(...) \
            log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_ERROR, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_t_w(...) \
            log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_WARNING, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define log_t_i(...) \
            log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_INFO, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
    
    #define log_t_d(...) \
            log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_DEBUG, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
  
    #define log_t_v(...) \
            log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_VERBOSE, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

void kwt_log_printf(UINT8_X mode,KWT_LOG_LEVEL_EN level, const PCHAR_X file, const PCHAR_X func,
        const LONG_X line, const PCHAR_X format, ...);
#endif