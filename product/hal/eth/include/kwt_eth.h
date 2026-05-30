/**
 * @file kwt_eth.h
 * @author liuguangyu@inovance.com
 * @brief ethernet process header
 * @version 0.1
 * @date 2022-09-28
 * 
 */

#ifndef __KWT_ETH_H__
#define __KWT_ETH_H__

#include "comm_def.h"

#define BUF_SIZE 1472   // UDP packet max length

/**
 * @brief ethernet data packet process init
 * @return 0 success; else fail
 */
INT_X KWT_ETH_ethProcess_Init(void *funSend,void *funRecv);

/**
 * @brief ethernet data packet process deinit
 * @return 0 success; else fail
 */
INT_X KWT_ETH_ethProcesss_DeInit();

INT_X ethSockRecv();
INT_X ethSockSend();

#endif /* __KWT_ETH_H__ */