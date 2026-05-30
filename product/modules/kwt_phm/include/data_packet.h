/*
 * @Author: ljx
 * @Date: 2024-06-23 21:05:40
 * @LastEditors: ljx
 * @LastEditTime: 2025-08-19 14:16:34
 * @FilePath: \shenzhen_l16d2_phm_app\product\modules\kwt_phm\include\data_packet.h
 * @Description: 
 * 
 * Copyright (c) 2025 by 10033607 , All Rights Reserved. 
 */
#include<stdio.h>
#include<stdlib.h>
#include<stdint.h>
#include<string.h>
#include<unistd.h>
#include<time.h>
#include<signal.h>
#include<sys/time.h>
#include<pthread.h>
#include"ec1_lib_types_vrs00715.h"

#define PACKET_NUM      1   // 最大支持1000个数据包
#define MAX_CHANNELS    8       // 最大支持8个通道
#define BUFFER_POINTS   2000    // 每个通道缓冲区长度（采样点数）
#define DATA_PATH       "/mnt/emmc/ftp/sdio_data/"



typedef struct {
    I16 data[PACKET_NUM][MAX_CHANNELS][BUFFER_POINTS];  // 多通道数据存储
    int write_idx;                             // 写指针（采集线程用）
    int read_idx;                              // 读指针（打包线程用）
    int count;                                 // 当前有效数据包数
    pthread_mutex_t lock;                      // 保护缓冲区的互斥锁
    pthread_cond_t cond_producer;              // 生产者（采集）通知条件
    pthread_cond_t cond_consumer;              // 消费者（打包）通知条件
} CircularBuffer;
// typedef struct {
//     U16 data[BUFFER_POINTS];  // 多通道数据存储
//     int write_idx;                             // 写指针（采集线程用）
//     int read_idx;                              // 读指针（打包线程用）
//     int count;                                 // 当前有效数据包数
// } CircularBuffer;

typedef struct 
{
    U32    nVarAddr;   //variable address
    U16    nSamplePrd; //sample period unit:100us  10khz
    U16    nType;      //sample data type:I8 U8 I16, U16, I32, U32, F32
    U16    offset;     //offset in data(byte)
}T_SAMPLE_VAR;

#define SAMPLE_VAR_NUM 8U

typedef struct
{
    U16             ActVarNum; // 
    U16             nSampleGap; // unit: 1ms
    U16             nSampleTim; // unit: 100us
    T_SAMPLE_VAR    tSampVar[SAMPLE_VAR_NUM];
    U16             length;
}T_PACKET;

// T_PACKET packet;
// T_PACKET *pPacket=&packet;

// extern T_PACKET *pPacket;

typedef struct {
    void (*timer_handler_task)(char *, char *, char *, char *);
    char *filename;
    char *username;
    char *password;
    char *serverIpAddr;
    int   time_interval;
} TimerConfig;

typedef struct{
  U16 sivAlive;
  U16 time_high;
  U16 time_low;
  int trainNum;
  int pldnode_A;
  int pldnode_B;
  bool fbK105_A;
  bool fbK105_B;
}can_msg_data_t;

can_msg_data_t can_msg_data;

U16 sample_var_register(U32 nSamplePrd, U16 nType, U32 pSampleVar,T_PACKET *pPacket);
// void set_timer_init(void (*timer_handler_task)(void),int time_interval);
void ftp_send_thread(void *arg);
//int ftp_send_task(char *filename, int socketFd, char username, char password, char serverIpAddr);
// void ftp_send_task(int signum);
// char *setPackName(char *packetFileName, char *pName);
char *set_pack_name(char *packetFileName, char *deviceName, T_PACKET *pPacket,char *carrNo,char *fanType);
void save_head_buffer(T_PACKET *pPacket);
// void testData_thread();
void timer_task();
void sdio_read_thread(void *arg);
// void sdio_send_thread(void *arg);

void write_to_file_thread(void *arg);
void init_sample_var_struct();
void TimerTask_init(void (*timer_handler_task)(void), int time_interval);
U16 swap_endian(U16 val);
void swapAndStore(U16 *buf, U16 *data, int len);
void hmu_packet_init();
// void *varTest(void *arg);