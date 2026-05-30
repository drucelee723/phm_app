/*
 * @Author: LJX
 * @Date: 2024-05-26 16:53:47
 * @LastEditors: ljx
 * @LastEditTime: 2025-10-15 16:15:42
 * @Description: data_packet&ftp_send
 */

#define _XOPEN_SOURCE
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<time.h>
#include<signal.h>
#include<sys/time.h>
#include<pthread.h>
#include"ec1_lib_types_vrs00715.h"
#include"data_packet.h"
#include"ftpClient.h"
#include "ftp_transfer.h"
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include<errno.h>
#include "hvac_aio.h"
#include "kwt_base.h"

#define BUFFER_SIZE 1024*1024
#define HEAD_LENGTH 256


#define DIRECTORY_PATH "/mnt/emmc/ftp/data"
#define SAVE_PATH "/TractionSys/HMU/"

#define Q_SC_SIGNED            0x10    /**< Signed value */
#define Q_SC_U8                0x01    /**< Value of a size of uint8_t */
#define Q_SC_U16               0x02    /**< Value of a size of uint16_t */
#define Q_SC_U32               0x04    /**< Value of a size of uint32_t */
#define Q_SC_F32               0x104   /**< Value of a size of float */

#define SAMPLE_GAP        (1000u * 120)      //ms
#define SAMPLE_TIME       (200u*1000u)      //us
#define SAMPLE_PERIOD1    (100u)            //us
#define SAMPLE_PERIOD2    (10u*1000u)       //us
#define SAMPLE_PERIOD3    ( 4u*1000u)       // 4ms
#define SAMPLE_PERIOD4    ( 100u*1000u)     // 100ms

#define TIMEOUT_SEC 2
#define D_EPWM_ISR_CLCYE 100   //100us
#define SAMPLE_POINT_NUM 2000  //其实就是nSamplePointNum

// extern can_msg_data_t can_msg_data;


int read_flag = 0;
int data_flag = 1;

char aPacketFileName[100]={0};

U16 offset; 

U16 DATA_HEAD[256]={0};


char username[20] = "shzl3tcu";
char password[20] = "shzl3tcu";
// char serverIpAddr[20] = "192.168.2.188";
// char serverIpAddr[20] = "10.0.1.29";
char serverIpAddr[20] = "10.1.1.29";
char filename[50]={0};
char directory[50]={0};

char pName[4] ="Mp1"; //设备名获取？

CircularBuffer data_buffer;  // 初始化多通道环形缓冲区

pthread_mutex_t ftp_lock;

int package_ready = 0;

U16 sdio_read_thread_cnt = 0;
U16 ftp_send_thread_cnt = 0;

void TimerTask_init(void (*timer_handler_task)(void), int time_interval)
{
    struct sigaction sa;
    struct itimerval timer;

    //configuare signal handler
    sa.sa_handler  = timer_handler_task;  
    sa.sa_flags = 0;
    sigemptyset(&sa.sa_mask);
    sigaction(SIGALRM,&sa, NULL);

    //500ms timer
    timer.it_value.tv_sec = time_interval;
    timer.it_value.tv_usec = 0; //500ms
    timer.it_interval.tv_sec = time_interval;
    timer.it_interval.tv_usec = 0; //重复定时器间隔为500ms

    //启动定时器
    int res = setitimer(ITIMER_REAL,&timer,NULL);
    if(res!=0){
        perror("set_timer error!\n");
    }
}
void hmu_packet_init()
{
    U16 offset_Var1=0;
    U16 offset_Var2=0;
    U16 offset_Var3=0;
    U16 offset_Var4=0;
    U16 offset_Var5=0;
    U16 offset_Var6=0;
    I16 tSampleVar_Value1 = 0;
    I16 tSampleVar_Value2 = 0;
    I16 tSampleVar_Value3 = 0;
    I16 tSampleVar_Value4 = 0;
    I16 tSampleVar_Value5 = 0;
    I16 tSampleVar_Value6 = 0;
    //初始化环形缓冲区
    pthread_mutex_init(&data_buffer.lock, NULL);
    pthread_cond_init(&data_buffer.cond_consumer, NULL);
    pthread_cond_init(&data_buffer.cond_producer, NULL);
    // data_buffer.buffer = (U16*)malloc(BUFFER_SIZE*PACKET_NUM*sizeof(U16));
    data_buffer.write_idx = 0;
    data_buffer.read_idx = 0;
    data_buffer.count = 0;

    //初始化FTP标志锁
    pthread_mutex_init(&ftp_lock, NULL);

    //初始化T_PACKET
    T_PACKET *pPacket = (T_PACKET*)malloc(sizeof(T_PACKET));
    if(pPacket == NULL){
        printf("malloc T_PACKET failed\n");
        return;
    }
    memset(pPacket, 0, sizeof(T_PACKET));

    offset_Var1 = sample_var_register(SAMPLE_PERIOD1, Q_SC_SIGNED | Q_SC_U16, (U32)&tSampleVar_Value1, pPacket);
    offset_Var2 = sample_var_register(SAMPLE_PERIOD1, Q_SC_SIGNED | Q_SC_U16, (U32)&tSampleVar_Value2, pPacket);
    offset_Var3 = sample_var_register(SAMPLE_PERIOD1, Q_SC_SIGNED | Q_SC_U16, (U32)&tSampleVar_Value3, pPacket);
    // offset_Var4 = sample_var_register(SAMPLE_PERIOD3, Q_SC_SIGNED | Q_SC_U16, (U32)&tSampleVar_Value4, pPacket);
    // offset_Var5 = sample_var_register(SAMPLE_PERIOD3, Q_SC_SIGNED | Q_SC_U16, (U32)&tSampleVar_Value5, pPacket);
    // offset_Var6 = sample_var_register(SAMPLE_PERIOD3, Q_SC_SIGNED | Q_SC_U16, (U32)&tSampleVar_Value6, pPacket);

    //启动线程
    Task_CreateThread(sdio_read_thread, NULL);    // SDIO采集线程
    Task_CreateThread(write_to_file_thread, (void *)pPacket); // 打包线程
    // Task_CreateThread(ftp_send_thread, NULL);     // FTP发送线程
    // TimerTask_init(ftp_send_thread, 10); //120s定时器
    Task_CreateThread(hmu_wtd_ftp_thread, NULL);    

}


void sdio_read_thread(void *arg) {
    printf("sdio_read_thread starting...\n");
    fpgaWtEnable();  // 假设fpgaWtEnable()已在其他头文件声明
    const U16 freg_write_enable = 1;
    const U16 freg_write_reset = 0;
    U16 freg_buf = 0;
    
    while(1) {
        if(can_msg_data.fbK105_A == 1 ||can_msg_data.fbK105_B == 1){ //什么时候采集数据取决于什么时候置1
            // 1. 触发FPGA采样（调用用户提供的kwt_fpga_spi.c中的函数）
            KWT_FPGA_SpiDev_Write(Q_OFFSET_Spare2, 2, OP_REG_WRT, &freg_write_enable);
            usleep(200 * 1000);  // 等待采样完成

            // 2. 读取FPGA完成标志
            do {
                KWT_FPGA_SpiDev_Read(Q_OFFSET_Spare2, 2, (U16*)&freg_buf);
                // printf("freg_buf = %x\n", freg_buf);
            } while(freg_buf != 0x03 && freg_buf != 0x02);

            // 3. 多通道数据采集（存入环形缓冲区）
            pthread_mutex_lock(&data_buffer.lock);
            //等待缓冲区有空间（若满则阻塞）
            // while(data_buffer.count >= BUFFER_SIZE*PACKET_NUM)
            while(data_buffer.count == PACKET_NUM){ //假设缓冲区仅存1包（可扩展）后期可以使用点*通道数缓存多包数据
                printf("Buffer full, waiting...\n");
                pthread_cond_wait(&data_buffer.cond_producer, &data_buffer.lock);
            }
            
            // printf("sdio_starting_read\n");
            // 获取当前写入包索引
            int current_write_idx = data_buffer.write_idx;
            // 写入各通道数据到环形缓冲区
            for (int chn = 0; chn < MAX_CHANNELS; chn++) {
                SDIO_AIO_SAMP_GRP_EN samp_chn = SDIO_AIO_SAMP_chn1 + chn;
                PHM_AI_GetVc(samp_chn, SAMP_MODE_V, data_buffer.data[current_write_idx][chn]);
                
            }
            for(int i=0;i<SAMPLE_POINT_NUM;i++)
            {
                printf("data_buffer=%d\n",data_buffer.data[current_write_idx][3][i]);
            }


            // 更新缓冲区指针和计数
            data_buffer.write_idx = (data_buffer.write_idx + 1) % PACKET_NUM;
            data_buffer.count++;
            printf("数据已存入缓冲区，当前包数: %d\n", data_buffer.count);
            
            // 通知消费者有新数据
            pthread_cond_signal(&data_buffer.cond_consumer);
            pthread_mutex_unlock(&data_buffer.lock);
            
            // 复位FPGA寄存器
            KWT_FPGA_SpiDev_Write(Q_OFFSET_Spare2, 2, OP_REG_WRT, &freg_write_reset);
            // data_flag = 0; // 采集完成，
            sdio_read_thread_cnt++;
        }
    }
}

U8 GetSizeofByte(U16 type)
{
  U8 len = 0;
  switch(type&0x000f)
  {
    case Q_SC_U8:
      len = sizeof(U8);
    break;
    case Q_SC_U16:
      len = sizeof(U16);
    break;
    case Q_SC_U32:
      len = sizeof(U32);
    break;    
  }
  return len;
}

U16 sample_var_register(U32 nSamplePrd, U16 nType, U32 pSampleVar,T_PACKET *pPacket)
{

    U16 nSamplePointNum;

    U8 var = pPacket->ActVarNum;
    pPacket->nSampleGap = nSamplePrd;
    pPacket->tSampVar[var].nVarAddr = pSampleVar;
    pPacket->tSampVar[var].nSamplePrd= nSamplePrd/D_EPWM_ISR_CLCYE;// 采样间隔  1ms 
    pPacket->tSampVar[var].nType = nType;
    pPacket->tSampVar[var].offset = pPacket->length;  //偏移(字节) 其实就等于长度
    // printf("offset = %d\n", pPacket->tSampVar[var].offset);    //nSamplePrd=100us  1000
    int sampleTim = SAMPLE_TIME/1000;    //200ms
    pPacket->nSampleTim = SAMPLE_TIME/100;    //100us (为了包头统一协议us) 
    nSamplePointNum = sampleTim/nSamplePrd*1000; //2000点
    // printf("nSampleTim=%d\n", pPacket->nSampleTim);
    // printf("pointNum = %d\n", nSamplePointNum);
    pPacket->length += nSamplePointNum*GetSizeofByte(nType);
    // printf("length=%d\n", pPacket->length);
    pPacket->ActVarNum++;
    // printf("ActVarNum=%d\n", pPacket->ActVarNum);

    return pPacket->tSampVar[var].offset;
}

/*大小端转换*/
void swapAndStore(U16 *buf, U16 *data, int len)
{
    for(int i=0;i<len;i++)
    {
        buf[i] =(data[i]>>8) | (data[i]<<8); 
    }
}


//写入文件
void write_to_file_thread(void *arg)
{
    U16 offset = 500/0.1;
    FILE * fp; 
    T_PACKET *pPacket = (T_PACKET *)arg;
    char *fanType="Unknown";
    char *carrNo = "Unknown";  
    while (1)
    {
        // read the sampleVar buf
        pthread_mutex_lock(&data_buffer.lock);

        //等待缓冲区有数据（若空则阻塞）T *)malloc(sizeof(T_PACKET));
        while(data_buffer.count == 0){
            printf("waiting data...\n");
            pthread_cond_wait(&data_buffer.cond_consumer, &data_buffer.lock);
        }

       // 获取当前读取包索引
        int current_read_idx = data_buffer.read_idx;
        I16 temp_data[MAX_CHANNELS][SAMPLE_POINT_NUM];

        // 从环形缓冲区读取数据
        for (int chn = 0; chn < MAX_CHANNELS; chn++) {
            memcpy(temp_data[chn], data_buffer.data[current_read_idx][chn], 
                   SAMPLE_POINT_NUM * sizeof(I16));
        }
        // 更新缓冲区指针和计数
        data_buffer.read_idx = (data_buffer.read_idx + 1) % PACKET_NUM;
        data_buffer.count--;
        printf("从缓冲区取出数据，剩余包数: %d\n", data_buffer.count);
        
        // 通知生产者有空间
        pthread_cond_signal(&data_buffer.cond_producer);
        pthread_mutex_unlock(&data_buffer.lock);

        
        printf("write to packet...\n");
        save_head_buffer(pPacket); // handle head
        // name the data file
        char *directory_path = DIRECTORY_PATH;
        if (access(directory_path, F_OK) != 0) {
            if (mkdir(directory_path, 0777) != 0) {
                printf("Failed to create directory: %s, error: %s\n", directory_path, strerror(errno));
                continue;
            }
        }
        if(can_msg_data.pldnode_A == 1 || can_msg_data.pldnode_B == 2){
            carrNo = "Tc1";
        }
        if(can_msg_data.pldnode_A == 3 || can_msg_data.pldnode_B == 4){
            carrNo = "Tc2";
        }

        if(can_msg_data.pldnode_A == 1 || can_msg_data.pldnode_A == 3){
            fanType = "M101";
            char *FileName = set_pack_name(aPacketFileName, pName, pPacket,carrNo, fanType);
            char file_path[100];
            // create the data file
            memset(file_path, 0, sizeof(file_path));
            strcat(file_path, directory_path);
            strcat(file_path, "/");
            strcat(file_path, FileName);
            // printf("file_path=%s\n", file_path);

            if ((fp = fopen(file_path, "wb+")) == NULL)
            {
                printf("cant open the file\n");
                //exit(0);
                continue;
            }
            
            fwrite(DATA_HEAD, sizeof(U16) , HEAD_LENGTH, fp);

        // 可以写多个连续的数据

            for (int chn = 0; chn < MAX_CHANNELS; chn++) {
                if(chn == 3 || chn == 4 || chn == 5){
                    fwrite(temp_data[chn], sizeof(I16), BUFFER_POINTS, fp);
                }
            }

            fflush(fp);
            fclose(fp);
            // printf("1111111write sucessfully!\n");
            // printf("can_msg_data.pldnode_B = %d\n", can_msg_data.pldnode_B);
        }
        if(can_msg_data.pldnode_B == 2 || can_msg_data.pldnode_B == 4){

            fanType = "M201";
            // printf("M201....packeting.....\n");
            char *FileName = set_pack_name(aPacketFileName, pName, pPacket,carrNo,fanType);
            char file_path[100];

            // create the data file
            memset(file_path, 0, sizeof(file_path));
            strcat(file_path, directory_path);
            strcat(file_path, "/");
            strcat(file_path, FileName);
            printf("file_path=%s\n", file_path);

            if ((fp = fopen(file_path, "wb+")) == NULL)
            {
                printf("cant open the file");
                //exit(0);
                continue;
            }
            
            fwrite(DATA_HEAD, sizeof(U16) , HEAD_LENGTH, fp);

            for (int chn = 0; chn < MAX_CHANNELS; chn++) {
                if(chn == 2 || chn == 1 || chn == 6){
                    fwrite(temp_data[chn], sizeof(I16), BUFFER_POINTS, fp);
                }
            }

            fflush(fp);
            fclose(fp);
        }
        // read_flag = 0;
        usleep(10*60*1000*1000);
        // usleep(10*1000*1000);


    }
    free(pPacket);

}


char *set_pack_name(char *packetFileName, char *deviceName, T_PACKET *pPacket,char *carrNo,char *fanType)
{
  struct tm *timeinfo;//获取当前时间
  time_t rawtime;//获取当前时间戳
  

  time(&rawtime);
  timeinfo = localtime(&rawtime);

//   //printf("%d, %d, %d\n",packet->ActVarNum, packet->nSampleTim/10, packet->length);
  static int packet_scan_send = 1;
//   if(can_msg_data.pldnode_A == 1 || can_msg_data.pldnode_A == 3){
//     fanType = "M101";
//   }else if(can_msg_data.pldnode_B == 2 || can_msg_data.pldnode_B == 4){
//     fanType = "M201";
//   }
  snprintf(packetFileName, 100,"16%d_%s_HMU_%s_%04d%02d%02d%02d%02d.data",
        can_msg_data.trainNum, carrNo,fanType,
        timeinfo->tm_year + 1900, timeinfo->tm_mon + 1, timeinfo->tm_mday,
        timeinfo->tm_hour, timeinfo->tm_min);
  printf("%s\n",packetFileName);
  return packetFileName;
}

void save_head_buffer(T_PACKET *pPacket)
{
    U16 offset = 0;
    U16 head_length = HEAD_LENGTH;

    memset(DATA_HEAD,0,sizeof(DATA_HEAD));
    
    swapAndStore(DATA_HEAD + offset, &pPacket->ActVarNum, sizeof(pPacket->ActVarNum));
    //memcpy(HEAD_BUFFER + offset, &pPacket->ActVarNum, sizeof(pPacket->ActVarNum));
    offset += sizeof(pPacket->ActVarNum);
    printf("offset1=%d\n",offset);
    swapAndStore(DATA_HEAD + offset/2, &pPacket->nSampleGap, sizeof(pPacket->nSampleGap));
    //memcpy(HEAD_BUFFER + offset/2, &pPacket->nSampleGap, sizeof(pPacket->nSampleGap));
    offset += sizeof(pPacket->nSampleGap);
    printf("offset2=%d\n",offset);
    swapAndStore(DATA_HEAD + offset/2, &pPacket->nSampleTim, sizeof(pPacket->nSampleTim));
    //memcpy(HEAD_BUFFER + offset/2, &pPacket->nSampleTim, sizeof(pPacket->nSampleTim));
    offset += sizeof(pPacket->nSampleTim);
    printf("offset3=%d\n",offset);
    swapAndStore(DATA_HEAD + offset/2, pPacket->tSampVar, sizeof(pPacket->tSampVar));
    //memcpy(HEAD_BUFFER + offset/2, pPacket->tSampVar, sizeof(pPacket->tSampVar));
    offset += sizeof(pPacket->tSampVar);
    printf("offset4=%d\n",offset);
    swapAndStore(DATA_HEAD + offset/2, &pPacket->length, sizeof(pPacket->length));
   // memcpy(HEAD_BUFFER + offset/2, &pPacket->length, sizeof(pPacket->length));
    offset += sizeof(pPacket->length);
    printf("offset5=%d\n",offset);
    memset(DATA_HEAD + offset/2, 0, (HEAD_LENGTH-sizeof(offset/2)+1));//补齐512字节
    
    
    printf("head:ActVarNum=%d\n", pPacket->ActVarNum);
    printf("head:nSampleGap=%d\n", pPacket->nSampleGap);
    printf("head:nSampleTim=%d\n", pPacket->nSampleTim);
}
