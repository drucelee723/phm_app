/*
 * @Author: ljx
 * @Date: 2024-12-04 13:35:23
 * @LastEditors: ljx
 * @LastEditTime: 2025-06-23 15:50:52
 * @FilePath: \shenzhen_l16d2_phm_app\product\modules\kwt_phm\include\ftp_thread.h
 * @Description: 
 * 
 * Copyright (c) 2025 by 10033607 , All Rights Reserved. 
 */
/*
 * @Author: Jonathan
 * @Date: 2023-11-20 18:59:22
 * @LastEditors: ljx
 * @LastEditTime: 2025-06-17 11:49:06
 * @Description: wts
 */
#ifndef _TRDPTHREAD2_H_
#define _TRDPTHREAD2_H_

/***********************************************************************************************************************
 * INCLUDES
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <netinet/in.h>
#include <string.h>
#include <dirent.h>
#include <netinet/in.h>
#include <pthread.h>
#include "ftpClient.h"
#include "ec1_lib_types_vrs00715.h"

#if defined (POSIX)
#include <unistd.h>
#include <sys/select.h>
#elif (defined (WIN32) || defined (WIN64))
#include "getopt.h"
#endif


#define SERVER_PORT_NUM 5558
//#define SERVER_IP_ADDR "192.168.1.100"
//#define SERVER_IP_ADDR "10.22.1.33"
#define SERVER_IP_ADDR "10.1.6.38"
// #define SERVER_IP_ADDR "192.168.2.128"
#define ERROR -1
#define OK    0
//#define PATH "/usr/local/linux-phm-app"
// #define PATH "/usr/local/home/david/Mp1"
// #define DIRECTORY_PATH "/mnt/emmc/ftp/data"
#define USERNAME ""
#define PASSWD ""
#define SAVE_PATH "/TractionSys/HMU/"
#define PATH_MP1 "/mnt/emmc/data/Mp1"
#define PATH_M1 "/mnt/emmc/data/M1"
#define PATH_M2 "/mnt/emmc/data/M2"
#define PATH_MP2 "/mnt/emmc/data/Mp2"


// typedef struct
// {
//   uint8_t *threadCancel;
//   int *pldNode;
//   // int *redisConnectOk;
//   // redisContext *redisConn;
//   int *SockFd;
//   int *upload;
//   char *fileName;
//   char *path;
//   int *size;
// } T_TRDP_THREAD_PARAM;
// extern T_TRDP_THREAD_PARAM trdpThreadParam;

typedef struct
{
    int pldNode;
    int sockFd;
    int upload;
    char *fileName;
    char *filePath;
    int size;
    int thread_lifesign1;
    int thread_lifesign2;
}FTP_THREAD_PARAM_ST;

extern FTP_THREAD_PARAM_ST ftpThreadParam;

// void *wts_lifesign_thread(void *arg);
void *wts_sendfile_thread(void *arg);
// void *trdpPutThread (void *arg);
// void *trdpGetThread (void *arg);
//int M4RunStateRecvRedis(void);
//int A7FtpControl(void);
//int m4RunControlManualInit(void);
#endif