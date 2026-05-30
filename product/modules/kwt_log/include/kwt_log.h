#ifndef KWT_LOG_H
#define KWT_LOG_H

#include "comm_def.h"
#include "comm_error_code.h"

#ifdef __cplusplus
#if __cplusplus
extern "C"
{
#endif
#endif /* __cplusplus */

#define KWT_LOG_OUTPUT_ENABLE 1

#if KWT_LOG_OUTPUT_ENABLE
    #define kwt_log(mode, ...) \
            kwt_log_printf(mode, KWT_LOG_LEVEL_DEFAULT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_a(mode, ...) \
            kwt_log_printf(mode, KWT_LOG_LEVEL_ASSERT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_e(mode, ...) \
            kwt_log_printf(mode, KWT_LOG_LEVEL_ERROR, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_w(mode, ...) \
            kwt_log_printf(mode, KWT_LOG_LEVEL_WARNING, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_i(mode, ...) \
            kwt_log_printf(mode, KWT_LOG_LEVEL_INFO, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
    
    #define kwt_log_d(mode, ...) \
            kwt_log_printf(mode, KWT_LOG_LEVEL_DEBUG, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
  
    #define kwt_log_v(mode, ...) \
            kwt_log_printf(mode, KWT_LOG_LEVEL_VERBOSE, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_uart(...) \
            kwt_log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_DEFAULT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_uart_a(...) \
            kwt_log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_ASSERT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_uart_e(...) \
            kwt_log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_ERROR, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_uart_w(...) \
            kwt_log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_WARNING, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_uart_i(...) \
            kwt_log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_INFO, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
    
    #define kwt_log_uart_d(...) \
            kwt_log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_DEBUG, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
  
    #define kwt_log_uart_v(...) \
            kwt_log_printf(KWT_LOG_OUT_UART, KWT_LOG_LEVEL_VERBOSE, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_f(...) \
            kwt_log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_DEFAULT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_f_a(...) \
            kwt_log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_ASSERT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_f_e(...) \
            kwt_log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_ERROR, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_f_w(...) \
            kwt_log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_WARNING, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_f_i(...) \
            kwt_log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_INFO, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
    
    #define kwt_log_f_d(...) \
            kwt_log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_DEBUG, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
  
    #define kwt_log_f_v(...) \
            kwt_log_printf(KWT_LOG_OUT_FILE, KWT_LOG_LEVEL_VERBOSE, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_t(...) \
            kwt_log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_DEFAULT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_t_a(...) \
            kwt_log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_ASSERT, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_t_e(...) \
            kwt_log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_ERROR, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_t_w(...) \
            kwt_log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_WARNING, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)

    #define kwt_log_t_i(...) \
            kwt_log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_INFO, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
    
    #define kwt_log_t_d(...) \
            kwt_log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_DEBUG, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
  
    #define kwt_log_t_v(...) \
            kwt_log_printf(KWT_LOG_OUT_TERMINAL, KWT_LOG_LEVEL_VERBOSE, __FILE__, __FUNCTION__, __LINE__, __VA_ARGS__)
       
#else 
    #define kwt_log(mode, ...)
    #define kwt_log_a(mode, ...)
    #define kwt_log_e(mode, ...)
    #define kwt_log_w(mode, ...)
    #define kwt_log_i(mode, ...)
    #define kwt_log_d(mode, ...)
    #define kwt_log_v(mode, ...)
    #define kwt_log_uart(...)
    #define kwt_log_uart_a(...)
    #define kwt_log_uart_e(...)
    #define kwt_log_uart_w(...)
    #define kwt_log_uart_i(...)
    #define kwt_log_uart_d(...)
    #define kwt_log_uart_v(...) 
    #define kwt_log_f(...)
    #define kwt_log_f_a(...)
    #define kwt_log_f_e(...) 
    #define kwt_log_f_w(...) 
    #define kwt_log_f_i(...) 
    #define kwt_log_f_d(...) 
    #define kwt_log_f_v(...) 
    #define kwt_log_t(...) 
    #define kwt_log_t_a(...) 
    #define kwt_log_t_e(...)
    #define kwt_log_t_w(...)
    #define kwt_log_t_i(...)
    #define kwt_log_t_d(...) 
    #define kwt_log_t_v(...)
     #define kwt_log_t_v(...)
    
#endif /* KWT_LOG_OUTPUT_ENABLE */

#define KWT_LOG_LEVEL_DEFAULT KWT_LOG_LEVEL_DEBUG

/**
 * define log out mode
 */
typedef enum {
    KWT_LOG_OUT_NONE        = 0,
	KWT_LOG_OUT_TERMINAL    = 1 << 0,
	KWT_LOG_OUT_FILE        = 1 << 1,
	KWT_LOG_OUT_UART        = 1 << 2,
	KWT_LOG_OUT_MAX,
} KWT_LOG_OUT_MODE;

#define KWT_LOG_OUT_DEFAULT KWT_LOG_OUT_TERMINAL

/**
 * define log level
 */
typedef enum {
	KWT_LOG_LEVEL_ASSERT	= 0,
	KWT_LOG_LEVEL_ERROR,
	KWT_LOG_LEVEL_WARNING,
	KWT_LOG_LEVEL_INFO,
	KWT_LOG_LEVEL_DEBUG,
	KWT_LOG_LEVEL_VERBOSE,
	KWT_LOG_LEVEL_MAX,
} KWT_LOG_LEVEL_EN;

/**
 * define log option
 */
typedef enum {
	KWT_LOG_FMT_NONE   = 0,
    KWT_LOG_FMT_LVL    = 1 << 0, /**< level */
    KWT_LOG_FMT_TAG    = 1 << 1, /**< tag */
    KWT_LOG_FMT_TIME   = 1 << 2, /**< current time */
    KWT_LOG_FMT_P_INFO = 1 << 3, /**< process info */
    KWT_LOG_FMT_T_INFO = 1 << 4, /**< thread info */
    KWT_LOG_FMT_DIR    = 1 << 5, /**< file directory and name */
    KWT_LOG_FMT_FUNC   = 1 << 6, /**< function name */
    KWT_LOG_FMT_LINE   = 1 << 7, /**< line number */
    KWT_LOG_FMT_DEFAULT = KWT_LOG_FMT_LINE | KWT_LOG_FMT_FUNC | KWT_LOG_FMT_TIME,
    KWT_LOG_FMT_ALL    = 0xFF
} KWT_LOG_FMT;


EKWT_ERR_CODE kwt_log_init(void);

void kwt_log_deinit(void);

void kwt_log_set_fmt(KWT_LOG_LEVEL_EN level,UINT8_X fmt);

void kwt_log_printf(UINT8_X mode,KWT_LOG_LEVEL_EN level, const PCHAR_X file, const PCHAR_X func,
        const LONG_X line, const PCHAR_X format, ...);

void kwt_log_start();

void kwt_log_stop();



#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif /* __cplusplus */


#endif