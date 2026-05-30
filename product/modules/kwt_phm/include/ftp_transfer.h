/*
 * @Author: ljx
 * @Date: 2025-06-19 11:28:32
 * @LastEditors: ljx
 * @LastEditTime: 2025-08-19 15:00:25
 * @FilePath: \shenzhen_l16d2_phm_app\product\modules\kwt_phm\include\ftp_transfer.h
 * @Description: 
 * 
 * Copyright (c) 2025 by 10033607 , All Rights Reserved. 
 */
#ifndef _WTD_PROTOCOL_H_
#define _WTD_PROTOCOL_H_

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <netinet/in.h>
#include <string.h>
#include <dirent.h>
#include <netinet/in.h>
#include <pthread.h>

// 子系统代号（牵引系统）
#define SUBSYS_CODE_HMU 0xFD
#define SUBSYS_CODE_TCU 0xA2


// 协议版本（假设1.0）
#define PROTOCOL_X 1
#define PROTOCOL_Y 0

// 报文固定头
#define HEADER1 0xAA
#define HEADER2 0x55

#define MAX_PACKET_SIZE 8192      // 最大报文大小

// 消息类型
#define MSG_TYPE_REQUEST 0x01    // 协议1
#define MSG_TYPE_ACK 0x02         // 协议2
#define MSG_TYPE_TRANSFER_END 0x03 // 协议3
#define MSG_TYPE_CHECK 0x04      // 协议4
#define MSG_TYPE_HEARTBEAT 0x05  // 协议5
#define MSG_TYPE_HEARTBEAT_ACK 0x06 // 协议6

#define FTP_TIMEOUT 30

#define USERNAME_TRAIN1 "HMU"
// #define USERNAME_TRAIN1 "cftc"

#define USERNAME_TRAIN6 "HMU1"

// #define PASSWORD "123456"
#define PASSWORD "cx125"


#define SERVER_IP "10.1.1.38"
// #define SERVER_IP "192.168.1.134"

#define SERVER_PORT 5559
// #define SERVER_PATH "/TractionSys/HMU/"
#define SERVER_PATH "/"


#define FILE_PATH "/mnt/emmc/ftp/data"



// 连接状态
// typedef struct {
//     int sockfd;
//     struct sockaddr_in server_addr;
//     pthread_mutex_t lock;
//     bool connected;
// } tcp_conn_t;

// FTP参数解析结果
typedef struct {
    char username[32];
    char password[32];
    char server_ip[16];
    int port;
    char directory[128];
    char file_name[128];
} ftp_parse_params_t;


typedef struct{
    char username[32];
    char password[32];
    const char server_ip[16];
    const int server_port;
    char *directory;
    int pldNode;
    int upload;
    char file_name[100];
    char file_full_path[100];
    char *file_path;
} ftp_transfer_params_t;


unsigned char* build_request_packet(const char *filename, int *packet_len);
unsigned char* build_transfer_end_packet(uint16_t seq, uint8_t result, uint32_t crc32, int *packet_len);
int parse_ftp_params(unsigned char *data, int data_len, ftp_parse_params_t *params);
void send_heartbeat(uint16_t seq);
void* heartbeat_thread_func(void *arg);
int start_heartbeat();
int ftp_upload_file(ftp_transfer_params_t *params);

void hmu_wtd_ftp_thread(void *arg);


#endif // _WTD_PROTOCOL_H_