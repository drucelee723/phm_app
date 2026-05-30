/**
 * @file kwt_eth.c
 * @author liuguangyu@inovance.com
 * @brief HVAC ethernet data interface
 * @version 0.1
 * @date 2022-09-28
 * 
 */

#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/prctl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/time.h>
#include "kwt_eth.h"
#include "kwt_base.h"
#include "log.h"
#include "comm_error_code.h"
#include "kwt_iniparse.h"
#include "kwt_dismon.h"

#define TAG "kwt_eth"

INT_X sock_fd;
struct sockaddr_in serv_addr;
INT_X addr_len = sizeof(struct sockaddr_in);

volatile INT_X sendSize;
volatile INT_X recvSize;
CHAR_X recv_buf[BUF_SIZE];
CHAR_X tx_buf[BUF_SIZE];


typedef struct {
    BOOL_X bInit;
    OSI_MUTEX mutex;

} KWT_ETH_ATTR_ST;

KWT_ETH_ATTR_ST g_ethAttr;

/**
 * @brief socket create
 * @return 0 success, else failure
 */
static INT_X ethSocketCreate()
{
    INT_X on = 1;

    if ((sock_fd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        log_e(KWT_LOG_OUT_FILE | KWT_LOG_OUT_TERMINAL, "Failed to create UDP socket\n");
        return KWT_ERR;
    }

    setsockopt(sock_fd, SOL_SOCKET, SO_BROADCAST, (void *)&on, sizeof(on));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(1065);

    if (bind(sock_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        log_e(KWT_LOG_OUT_FILE | KWT_LOG_OUT_TERMINAL, "Failed to bind socket\n");
        return KWT_ERR;
    }
    log_i(KWT_LOG_OUT_FILE | KWT_LOG_OUT_TERMINAL,"ethSocket  Create  success!\n");
    return KWT_OK;
}

/**
 * @brief socket send 
 * @brief [in] arg  socket send callback function
 * @return 0 success, else failure
 */
INT_X ethSockSend(void *arg)
{
    prctl(PR_SET_NAME, "eth_tx");
    INT_X ret;
    sendSize = 0;
    memset(tx_buf,0,sizeof(tx_buf));
    while(KWT_TRUE)
    {
        if(sendSize > 0)
        {
            ret = sendto(sock_fd, (void *)tx_buf, sendSize, 0, (struct sockaddr *)&serv_addr, addr_len);
            sendSize = 0;
            if (ret < 0) 
            {
                log_e(KWT_LOG_OUT_FILE | KWT_LOG_OUT_TERMINAL, "Failed to send data packets\n");
                perror("sendto");
            }  
            else
            {
                //do something 
                if(arg != NULL)
                {
                    ((void (*)())arg)();
                }
            }
        }  
    }
    return KWT_OK;
}

/**
 * @brief socket receive
 * @brief [in] arg  socket recv callback function
 * @return 0 success, else failure
 */
INT_X ethSockRecv(void *arg)
{
    prctl(PR_SET_NAME, "eth_rx");
    recvSize = 0;
    memset(recv_buf,0,sizeof(recv_buf));
    while(KWT_TRUE)
    {
        recvSize = recvfrom(sock_fd, (void *)recv_buf, BUF_SIZE, MSG_WAITALL, /* block operation until it requires to get all packets */
            (struct sockaddr *)&serv_addr, &addr_len);

        if (recvSize > 0) 
        {
            while(sendSize);
            //do something 
            if(arg != NULL)
            {
                ((void (*)())arg)();
            }
        }
    }
    
}

/**
 * @brief ethernet data packet process init
 * @brief [in] funSend  send thread input callback
 * @brief [in] funRecv  recv thread input callback
 * @return 0 success; else fail
 */
INT_X KWT_ETH_ethProcess_Init(void *funSend,void *funRecv)
{
    do
    {
        Thread_Mutex_Create(&g_ethAttr.mutex);
        
        Thread_Mutex_Lock(&g_ethAttr.mutex);
        ethSocketCreate();
        Thread_Mutex_UnLock(&g_ethAttr.mutex);

        //Task_CreateThread(ethSockRecv, 90, funRecv); //ethernet data packet receive thread
        //Task_CreateThread(ethSockSend, 90, funSend); //ethernet data packet send thread
        Task_CreateThread(ethSockRecv, funRecv); //ethernet data packet receive thread
        Task_CreateThread(ethSockSend, funSend); //ethernet data packet send thread
    } while (0);
    
    return KWT_OK;
}

/**
 * @brief ethernet data packet process deinit
 * @return 0 success; else fail
 */
INT_X KWT_ETH_ethProcesss_DeInit()
{
    Thread_Mutex_Destroy(&g_ethAttr.mutex);

    close(sock_fd);

    return KWT_OK;
}