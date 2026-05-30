/**
 * @file trdp_thread.h
 * @author mahongwei@inovance.com
 * @brief trdp thread header
 * @version 0.1
 * @date 2022-09-28
 * 
 */

#ifndef __TRDP_THREAD_H__
#define __TRDP_THREAD_H__

#include "comm_def.h"
#include "trdp_types.h"

/**
 * @brief Trdp_Thread init
 * @return 0 success; else fail
 */
INT_X KWT_Trdp_Thread_Init();

TRDP_ERR_T trdp_read(U8 chn, U32 nComID, U8 *pBuf, U8 *p_numofbytes, U32 *psrcIP);
TRDP_ERR_T trdp_write(U8 chn, U32 nComID, U8 *pBuf, U8 *p_numofbytes);
#endif /* __TRDP_THREAD_H__ */
