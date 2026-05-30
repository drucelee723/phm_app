#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/prctl.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include "kwt_base.h"
#include "kwt_eeprom.h"
#include "kwt_led.h"
#include "kwt_dismon.h"
#include "trdp_thread.h"
#include "aiodef.h"
#include "hvac_aio.h"
#include "kwt_log.h"
#include "kwt_can.h"
#include "diag_df.h"
#include "data_packet.h"
#include "trdp_data.h"
#include "trdp.h"
#include "kwt_iniparse.h"
#include "ftp_transfer.h"
#include "kwt_gpio.h"

#define SMALL_BUF_SIZE 32
#define DIRECTORY "/mnt/emmc/ftp"

#define Q_SC_SIGNED            0x10    /**< Signed value */
#define Q_SC_U8                0x01    /**< Value of a size of uint8_t */
#define Q_SC_U16               0x02    /**< Value of a size of uint16_t */
#define Q_SC_U32               0x04    /**< Value of a size of uint32_t */
#define Q_SC_F32               0x104   /**< Value of a size of float */

#define SAMPLE_PERIOD3 (100u)//unit:us

extern int flag;
int var1_test = 0;
int var2_test = 0;
int var3_test = 0;

U16 hmuAlive = 0;



U8 trdp_chn = 0;


UINT_X aio_ntc_rt_enable = 1;
UINT_X aio_vc_enable = 0;
CHAR_X card_online[CARD_MAX_NUM] = {0};


U16 aio1_ntc_rt[8] = {0}; 
U16 aio3_ntc_rt[8] = {0};
U16 aio4_ntc_rt[8] = {0};

// U16 aio1_ntc_rt[8] = {0}; 

U16 aio3_vc[800] = {0}; 
// U16 aio4_vc[800] = {0}; 

U16 aio3_vc_chn1[100] = {0};
U16 aio3_vc_chn2[100] = {0};
U16 aio3_vc_chn3[100] = {0};
U16 aio3_vc_chn4[100] = {0};
U16 aio3_vc_chn5[100] = {0};
U16 aio3_vc_chn6[100] = {0};
U16 aio3_vc_chn7[100] = {0};
U16 aio3_vc_chn8[100] = {0};




U32 aio_cnt = 0;
U32 aio_vc = 0;
U16 spare1[8]={0};
U16 spare2[8]={0};
U16 spare3[8]={0};
U16 spare4[8]={0};
U16 spare5[8]={0};
U16 spare6[8]={0};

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

int sample_per_len_data = 5000; //need calculate
int data_length_total = 30000; //数据包总大小 字节

U16 sample_arr1[5000]={0}; //后期命名成变量名
U16 sample_arr2[5000]={0};
U16 sample_arr3[5000]={0};
U16 sample_arr4[5000]={0};
U16 sample_arr5[5000]={0};
U16 sample_arr6[5000]={0};
// C1AI-tmp 	0-7	
// C3AI-tmp		8-15
// C4AI-tmp 	16-23
// C1AI-vc		24-31
// C3AI-vc		32-39
// C4AI-vc		40-47

U32 nComID1 = 41054;
U32 nComID6 = 46054;
U8 nComid_size = 60;

// UINT_X can0_id_1 = 0xFFFA1A | 0x80000000;
// UINT_X can0_id_2 = 0xFFFA1B | 0x80000000;


// UINT_X can1_id_1 = 0xFFFA1A | 0x80000000;
// UINT_X can1_id_2 = 0xFFFA1B | 0x80000000;
// UINT_X can0_id_1 = 0xFF8200 | 0x80000000;
// UINT_X can0_id_2 = 0xFF8200 | 0x80000000;


// UINT_X can1_id_1 = 0xFF8200 | 0x80000000;
// UINT_X can1_id_2 = 0xFF8200 | 0x80000000;

UINT_X can0_id_1 = 0x18FF8200 | 0x80000000;
UINT_X can0_id_2 = 0x18FF8200 | 0x80000000;


UINT_X can1_id_1 = 0x18FF8200 | 0x80000000;
UINT_X can1_id_2 = 0x18FF8200 | 0x80000000;

KWT_CAN_RECV_ST can0_buf[100]= {0};
KWT_CAN_RECV_ST can1_buf[100]= {0};
KWT_CAN_RECV_ST can2_buf[100]= {0};
KWT_CAN_RECV_ST can3_buf[100]= {0};


int pldnode = -1;
U16 sivAlive = 0;

TRDP_HMU_DATA_T hmu_trdp_data;

pthread_mutex_t lock;
int chn_error = 0;
int sdio_send = 0;
CHAR_X eepBuf_Read[256] = {0};
U16 combined_temp[11] = {0};
//ipconfig

void kwtSetLocalIP(int pldnode)
{
  // while(1){
    printf("reading the pldnode:%d\n");
    if(pldnode == 1 || pldnode == 2)
      KWT_INIParse_SetKey(INI_FILE_NAME,(const PCHAR_X)"eth1","ip","10.22.1.50");
    else if(pldnode == 3 || pldnode == 4)
      KWT_INIParse_SetKey(INI_FILE_NAME,(const PCHAR_X)"eth1","ip","10.22.6.50");
    // break;
  // }
  // system("sync");
     KWT_BASE_System_CMD("sync");
     threadDelay(10);

}


int timestampToDateTime(U32 hexTime)
{
  struct timeval tv;
  
  time_t decimalTime = (time_t)hexTime;
  struct tm *timeStruct = gmtime(&decimalTime); //转换为可读的时间格式

  // printf("phm:The time is: %d-%d-%d %d:%d:%d\n",
  //         timeStruct->tm_year + 1900, timeStruct->tm_mon + 1, timeStruct->tm_mday,
  //         timeStruct->tm_hour, timeStruct->tm_min, timeStruct->tm_sec);
  
  // printf("phm:The readable time is: %s", asctime(timeStruct));


  tv.tv_sec = decimalTime-28800; //转换为UTC时间
  tv.tv_usec = 0;
  
  // setenv("TZ","Asia/Shanghai",1);
  // tzset();
  // char cmd[256];
  // strcpy(cmd,"date");
  // system(cmd);

  if(settimeofday(&tv,NULL) < 0){
    // printf("phm:set sysTime failed\n");
  }

}

//can rx thread
void canrx_thread(void)
{
  // char tx_buf[20] = {11,12,13,14,15,16,17,18,19,20};
  while(1){
    if(KWT_CAN_MsgRecv(CAN0_DEV, &can0_buf)<0){
      // printf("can0 recv error\n");
    }
    if(KWT_CAN_MsgRecv(CAN1_DEV, &can1_buf)<0){
      // printf("can1 recv error\n");
    }
    // KWT_CAN_MsgRecv(CAN1_DEV, &can2_buf);
    // KWT_CAN_MsgRecv(CAN1_DEV, &can3_buf);


    // KWT_CAN_MsgSend(CAN1_DEV,0x7FFFA1A | 0x80000000,tx_buf);
    // threadDelay(500);
  }
}

int trdp_send_cnt=0;

void trdp_send_thread(void)
{
  while(1){

    trdp_write(TRDP_CHN_2,nComID6,(U8 *)&hmu_trdp_data,&nComid_size);
    // trdp_write(TRDP_CHN_2,nComID6,(U8 *)&hmu_trdp_data,&nComid_size);
    trdp_send_cnt++;
    threadDelay(500); //500ms
  }
}

extern can_msg_data_t can_msg_data;

int can_recv_cnt=0;
/*can data handle*/
void kwt_handle_can_msg()
{
  // printf("handle can msg\n");
  while(1){
    can_recv_cnt++;
    printf("can0_buf[0].can_id = %x\n",can0_buf[0].can_id);
    printf("can0_buf[0].can_recv_data[0] = %d\n",can0_buf[0].can_recv_data[0]);

    printf("can1_buf[0].can_id = %x\n",can1_buf[0].can_id);
    printf("can1_buf[0].can_recv_data[0] = %d\n",can1_buf[0].can_recv_data[0]);

    // printf("can2_buf[0].can_id = %x\n",can2_buf[0].can_id);
    // printf("can2_buf[0].can_recv_data[0] = %d\n",can2_buf[0].can_recv_data[0]);

    // printf("can3_buf[0].can_id = %x\n",can3_buf[0].can_id);
    // printf("can3_buf[0].can_recv_data[0] = %d\n",can3_buf[0].can_recv_data[0]);
    // while((can0_buf->can_id | 0x80000000)== can0_id_1 && can0_buf->can_recv_data != NULL){
    

      // printf("can0_buf->can_id = %x\n",can0_buf->can_id);
      // printf("can0_buf->can_recv_data[1] = %d\n",can0_buf->can_recv_data[0]);
      //1.handle lifesignal
    if(can0_buf[0].can_id | 0x80000000 == 0x88FFFA1A){
      U8 lifesign_high = can0_buf[0].can_recv_data[6];
      U8 lifesign_low = can0_buf[0].can_recv_data[7];
      sivAlive = (lifesign_high << 8) | lifesign_low;
      // printf("sivAlive = %d\n",sivAlive);

      //2.handle time
      U16 time_high = (can0_buf[0].can_recv_data[2]<<8)|can0_buf[0].can_recv_data[3];
      can_msg_data.time_high = time_high;

      U16 time_low = (can0_buf[0].can_recv_data[4]<<8)|can0_buf[0].can_recv_data[5];
      // U32 time = (time_high << 16) | time_low;
      can_msg_data.time_low = time_low;
      U32 time = (can_msg_data.time_high << 16) | can_msg_data.time_low;
      can0_buf[0].can_recv_data[6];
      timestampToDateTime(time);
      //3.handle pldnode
      // pldnode = (can0_buf->can_recv_data[1]&0x0E)>>1; // bit: U16:12~14 U8:4~6
      pldnode = ((can0_buf[0].can_recv_data[1]>>4))&0x07; // bit: U16:12~14 U8:4~6
      can_msg_data.pldnode_A = pldnode;
      can_msg_data.trainNum = can0_buf[0].can_recv_data[0];

      can_msg_data.fbK105_A = (can0_buf[0].can_recv_data[1] & 0x01) == 0x01;
      
      // printf("test_data:%x\n",can0_buf[0].can_recv_data[0]);
      // printf("pldnode = %d\n",pldnode);
      if(pldnode< 1 ||  pldnode > 4){
        fprintf(stderr,"KWT:get wrong pldnode!\n");
        pldnode = -1;
        // threadDelay(1000);
        usleep(1000*1000);
        continue;
      }
      //get pldnode_b
      if(can0_buf[1].can_id | 0x80000000 == 0x88FFFA1B){
        pldnode = ((can0_buf[1].can_recv_data[1]>>4))&0x07; // bit: U16:12~14 U8:4~6
        can_msg_data.pldnode_B = pldnode;
        printf("pldnode_B = %d\n",pldnode);
        can_msg_data.fbK105_B = (can0_buf[1].can_recv_data[1] & 0x01) == 0x01;
      }
    }

    if(can1_buf[0].can_id | 0x80000000 == 0x88FFFA1A){
      U8 lifesign_high = can1_buf[0].can_recv_data[6];
      U8 lifesign_low = can1_buf[0].can_recv_data[7];
      sivAlive = (lifesign_high << 8) | lifesign_low;
      // printf("sivAlive = %d\n",sivAlive);

      //2.handle time
      U16 time_high = (can1_buf[0].can_recv_data[3]<<8)|can1_buf[0].can_recv_data[2];
      can_msg_data.time_high = time_high;

      U16 time_low = (can1_buf[0].can_recv_data[5]<<8)|can1_buf[0].can_recv_data[4];
      // U32 time = (time_high << 16) | time_low;
      can_msg_data.time_low = time_low;
      U32 time = (can_msg_data.time_high << 16) | can_msg_data.time_low;
      can1_buf[0].can_recv_data[6];
      timestampToDateTime(time);
      //3.handle pldnode
      // pldnode = (can0_buf->can_recv_data[1]&0x0E)>>1; // bit: U16:12~14 U8:4~6
      pldnode = ((can1_buf[0].can_recv_data[1]>>4))&0x07; // bit: U16:12~14 U8:4~6
      can_msg_data.pldnode_A = pldnode;
      can_msg_data.trainNum = can1_buf[0].can_recv_data[0];

      can_msg_data.fbK105_A = (can1_buf[0].can_recv_data[1] & 0x01) == 0x01;
      
      // printf("test_data:%x\n",can1_buf[0].can_recv_data[0]);
      // printf("pldnode = %d\n",pldnode);
      if(pldnode< 1 ||  pldnode > 4){
        fprintf(stderr,"KWT:get wrong pldnode!\n");
        pldnode = -1;
        // threadDelay(1000);
        usleep(1000*1000);
        continue;
      }
      if(can1_buf[1].can_id | 0x80000000 == 0x88FFFA1B){
        pldnode = ((can1_buf[1].can_recv_data[1]>>4))&0x07; // bit: U16:12~14 U8:4~6
        can_msg_data.pldnode_B = pldnode;
        // printf("pldnode_B = %d\n",pldnode);
        can_msg_data.fbK105_B = (can1_buf[1].can_recv_data[1] & 0x01) == 0x01;
      }
    }
      // setLocalIP(pldnode);

    // }
    
    usleep(1000*1000);
  }
  

}


void aio_thread(void)
{
  printf("aio_thread start\n");
   
  while(1)
    {
      aio_cnt++;

      //get the temperature 
      
      if (aio_ntc_rt_enable == 1) {
        if (card_online[CARD_C1] == 1) {
          for(INT_X i = 0; i <= 7; i++)
            KWT_AI_GetTmp(i, &aio1_ntc_rt[i]); //AIO2板卡
        }

        if (card_online[CARD_C3] == 1) {
          for(INT_X i = 8; i <= 15; i++)
            
            KWT_AI_GetTmp(i, &aio3_ntc_rt[i%8]); //AIO1板卡
        }

        // if (card_online[CARD_C4] == 1) {
        //   for(INT_X i = 16; i <= 23; i++)
        //     KWT_AI_GetTmp(i, &aio4_ntc_rt[i%8]); //AIO1板卡
        // }
      }
   }

}

//get_trdp_data_thread
U16 write_flag = 0;
void get_trdp_data_thread(void)
{

  memset(&hmu_trdp_data,0,sizeof(hmu_trdp_data));
  while(1){
  
    if(write_flag == 0){
      hmu_trdp_data.LifeSign = hmuAlive++;//心跳
      // printf("hmuAlive=%d\n",hmuAlive);
      //根据AIO板卡卡槽位置，AIO1_NTC_RT对应AIO2板卡，AIO3_NTC_RT对应AIO1板卡，AIO4_NTC_RT对应AIO1板卡
      hmu_trdp_data.Trans202Temperature = aio3_ntc_rt[0];       //18-19
      hmu_trdp_data.EnvTemperature      = aio3_ntc_rt[1];         //20-21
      hmu_trdp_data.DCDC1CapTemperature = aio3_ntc_rt[2];
      hmu_trdp_data.DCDC2CapTemperature = aio3_ntc_rt[3];       //4-5
      hmu_trdp_data.Cap105Temperature   = aio3_ntc_rt[4];        //10-11
      hmu_trdp_data.Cap205Temperature   = aio3_ntc_rt[5];        //12-13
      hmu_trdp_data.L103WDTemperature   = aio3_ntc_rt[6];        //6-7
      hmu_trdp_data.L203WDTemperature   = aio3_ntc_rt[7];        //8-9


      hmu_trdp_data.Trans101Temperature = aio1_ntc_rt[5];        //14-15
      hmu_trdp_data.Trans102Temperature = aio1_ntc_rt[6];        //16-17
      hmu_trdp_data.Trans201Temperature = aio1_ntc_rt[7];       //17-18
    }



    // // 1.get realtime data
    // memcpy(combined_temp, aio1_ntc_rt, sizeof(aio1_ntc_rt));
    // memcpy(combined_temp+sizeof(aio1_ntc_rt)/sizeof(aio1_ntc_rt[0]), aio3_ntc_rt, 3*sizeof(aio3_ntc_rt[0]));

    // //2.fill the trdp data
    // memcpy(&hmu_trdp_data.IxDCDC1CapTemperature, combined_temp, sizeof(combined_temp));//从第二个成员变量 温度按照地址整体赋值
   
    usleep(200*1000);
  }
}

U16 fault_var = 0;
U16 task_count = 0;
U16 fault_flag = 0;
void kwt_handle_can_msgAAA()
{
  KWT_Core_SetWDO(1); 
  // printf("handle can msg\n");
  while(1){
    can_recv_cnt++;
    printf("can0_buf[0].can_id = %x\n",can0_buf[0].can_id);
    printf("can0_buf[1].can_id = %x\n",can0_buf[1].can_id);

    printf("can0_buf[0].can_recv_data[0] = %d\n",can0_buf[0].can_recv_data[0]);
    printf("can0_buf[1].can_recv_data[0] = %d\n",can0_buf[1].can_recv_data[0]);


    printf("can1_buf[0].can_id = %x\n",can1_buf[0].can_id);
    printf("can1_buf[1].can_id = %x\n",can1_buf[1].can_id);

    printf("can1_buf[0].can_recv_data[0] = %d\n",can1_buf[0].can_recv_data[0]);
    printf("can1_buf[1].can_recv_data[0] = %d\n",can1_buf[1].can_recv_data[0]);

    printf("can1_buf[1].can_recv_data[6] = %d\n",can1_buf[1].can_recv_data[6]);
    printf("can1_buf[1].can_recv_data[7] = %d\n",can1_buf[1].can_recv_data[7]);

    // printf("can1_buf[1].can_recv_data[0] = %d\n",can1_buf[1].can_recv_data[0]);



    // printf("can2_buf[0].can_id = %x\n",can2_buf[0].can_id);
    // printf("can2_buf[0].can_recv_data[0] = %d\n",can2_buf[0].can_recv_data[0]);

    // printf("can3_buf[0].can_id = %x\n",can3_buf[0].can_id);
    // printf("can3_buf[0].can_recv_data[0] = %d\n",can3_buf[0].can_recv_data[0]);
    // while((can0_buf->can_id | 0x80000000)== can0_id_1 && can0_buf->can_recv_data != NULL){
    

      // printf("can0_buf->can_id = %x\n",can0_buf->can_id);
      // printf("can0_buf->can_recv_data[1] = %d\n",can0_buf->can_recv_data[0]);
      //1.handle lifesignal
    if(can1_buf[0].can_id | 0x80000000 == 0x88FF8200){
      printf("can1_id[0] recv !!!!\n");
      // printf("sivAlive = %d\n",sivAlive);
      fault_var = (can1_buf[0].can_recv_data[6] << 8) | can1_buf[0].can_recv_data[7];

    }
      
      // printf("test_data:%x\n",can0_buf[0].can_recv_data[0]);
      // printf("pldnode = %d\n",pldnode);
      //get pldnode_b
    if(can1_buf[1].can_id | 0x80000000 == 0x88FF8200){
      printf("can1_id[1] recv !!!!\n");
      fault_var = (can1_buf[1].can_recv_data[6] << 8) | can1_buf[0].can_recv_data[7];
      
    }

    printf("fault_var=0x%04x\n", fault_var);
    if(fault_var == 0xAFE2){
      KWT_Core_SetWDO(0); //低--》下电
      threadDelay(100*1000); // delay 30s   //B1DO
      KWT_Core_SetWDO(1); //高--》上电
      threadDelay(100*1000); // delay 20s
    }
    if(fault_var == 0xAFEA){
      // KWT_Core_SetWDO(True); //高--》上电
      fault_flag = 1;
      threadDelay(100*1000);

      break; // delay 20s
    }

      // setLocalIP(pldnode);

    // }
    
    usleep(1000*1000);
    task_count++;
  }

}


void demo_thread(void)
{
  KWT_Core_SetWDO(1); 
  while (1)
  {
    
    
    // RS485 uart3 Rx
    // if(rs485_chn3_tx_en == 1) {
      // KWT_UART_RS485_MsgRecv(RS485_DEV_3, rs485_chn3_rx_buf, strlen(rs485_chn4_tx_buf));
      
      // printf("rs485 chn3 tx data=%s\n", rs485_chn3_tx_buf);
      // KWT_UART_RS485_MsgSend(RS485_DEV_3, rs485_chn3_tx_buf, sizeof(rs485_chn3_tx_buf));
      // KWT_UART_RS485_MsgRecv(RS485_DEV_3, rs485_chn3_rx_buf, 10);
      // printf("rs485 chn3 recv data=%s\n", rs485_chn3_rx_buf);
      // threadDelay(1000); // delay 10ms
    // }
    // if(rs485_chn4_tx_en == 1) {
    //   // KWT_UART_RS485_MsgRecv(RS485_DEV_3, rs485_chn3_rx_buf, strlen(rs485_chn4_tx_buf));
      
    //   printf("rs485 chn4 tx data=%s\n", rs485_chn4_tx_buf);
    //   KWT_UART_RS485_MsgSend(RS485_DEV_4, rs485_chn4_tx_buf, sizeof(rs485_chn4_tx_buf));
    //   KWT_UART_RS485_MsgRecv(RS485_DEV_4, rs485_chn4_rx_buf, 10);
    //   printf("rs485 chn4 recv data=%s\n", rs485_chn4_rx_buf);
    //   threadDelay(1000); // delay 10ms
    // }
    // if(rs485_chn7_tx_en == 1) {
    //   printf("rs485 chn7 tx data=%s\n", rs485_chn7_tx_buf);
    //   KWT_UART_RS485_MsgSend(RS485_DEV_7, rs485_chn7_tx_buf, sizeof(rs485_chn7_tx_buf));
    //   KWT_UART_RS485_MsgRecv(RS485_DEV_7, rs485_chn7_rx_buf, 10);
    //   printf("rs485 chn7 recv data=%s\n", rs485_chn7_rx_buf);
    //   threadDelay(1000); // delay 10ms
    // }
    

    // KWT_UART_RS485_MsgRecv(RS485_DEV_7, rs485_chn7_rx_buf, 10);
    // printf("rs485 chn7 recv data=%s\n", rs485_chn7_rx_buf);
    // threadDelay(1000); // delay 10ms

    // RS485 uart7 Rx
    // const char *pattern = "@R2U";
    // static int detec_cnt = 0;
    // size_t pattern_length = strlen(pattern);
    // if(KWT_Core_SetWDO(1) < 0)
    // {
    //     printf("KWT_Core_SetWDO failed\n");
    // }
    
    printf("fault_var=0x%04x\n", fault_var);
    if(fault_var == 0xAFE2){
      KWT_Core_SetWDO(0); //低--》下电
      threadDelay(100*1000); // delay 30s   //B1DO
      KWT_Core_SetWDO(1); //高--》上电
      threadDelay(100*1000); // delay 20s
    }
    if(fault_var == 0xAFEA){
      // KWT_Core_SetWDO(True); //高--》上电
      threadDelay(100*1000);
      break; // delay 20s
    }
    // if(rs485_chn7_rx_en == 1) {
    //   memset(rs485_chn7_rx_buf, 0, sizeof(rs485_chn7_rx_buf));
    //   printf("rs485 chn7 recv data init=%s\n", rs485_chn7_rx_buf);
    //   KWT_UART_RS485_MsgRecv(RS485_DEV_7, rs485_chn7_rx_buf, 10);
    //   printf("rs485 chn7 recv data=%s\n", rs485_chn7_rx_buf);
    //   if(strncmp((char*)rs485_chn7_rx_buf,"@R2U",pattern_length)==0)
    //   {
    //     detec_cnt++;
    //     //触发DIO输出高低电平   高电平15s 低电平30s
    //     KWT_Core_SetWDO(0); //低--》下电
    //     threadDelay(100*1000); // delay 30s   //B1DO
    //     KWT_Core_SetWDO(1); //高--》上电
    //     threadDelay(100*1000); // delay 20s
    //   }
      // printf("detec_cnt=%d\n", detec_cnt);
      // rs485_chn7_rx_en = 0;
    // }

    // RS485 uart4 Rx
    // if(rs485_chn4_rx_en == 1) {
    //   KWT_UART_RS485_MsgRecv(RS485_DEV_4, rs485_chn4_rx_buf, 8);
    //   //printf("rs485 chn4 recv data=%s\n", rs485_chn4_rx_buf);
    //   // rs485_chn4_rx_en = 0;
    // }

    // if ((strncasecmp(rs485_chn4_rx_buf, rs485_chn3_tx_buf, 8)) != 0)
    // {
    //     rs485_chn4_rx_err_cnt++;
    // }

    threadDelay(100); // delay 10ms
  }
}
int main(int arg, char *argv[])
{

  INT_X ret;

  // // load kwt_config.ini
  ret = KWT_INIParse_Load(INI_FILE_NAME);
  if (ret == KWT_OK)
  {
    kwt_log_f_i("ini file[%s] success!", INI_FILE_NAME);
  }

  //setLocalIP: 10.1.1.36/10.1.6.36
  KWT_CAN_canProcess_Init(CAN0_INF, can0_id_1, 0x1FFFFFFF, 250000); // can1 initial
  KWT_CAN_canProcess_Init(CAN0_INF, can0_id_2, 0x1FFFFFFF, 250000); // can1 initial

  KWT_CAN_canProcess_Init(CAN1_INF, can0_id_1, 0x1FFFFFFF, 250000); // can1 initial
  KWT_CAN_canProcess_Init(CAN1_INF, can0_id_2, 0x1FFFFFFF, 250000); // can1 initial


  Task_CreateThread(canrx_thread,NULL);
  threadDelay(1*1000);
 
  // kwt_handle_can_msg(&can0_buf);//handle can msg  
  
  kwtSetLocalIP(pldnode); //set local ip
  kwt_log_init();
  kwt_log_start();

  char cmd[100] = {0};
    // command to add gateway ip
  sprintf((char *)cmd,(const char *)"route add default gw 10.22.1.254 eth1");
  system((const char *)cmd);
  usleep(500);
  
  TDismonInfo info = {
      DF_SW_IDENT_STRING,    // SwIdentString
      DF_SW_ALLAPP_STRING,   // SwAllAppString
      DF_SW_UNIT,            // SwUnit
      DF_SW_DEVICE,          // SwDevice
                             // Dulezite identifikace aplikace:
      0,                     // SwApp
      0,                     // SwLocalApp
      0,                     // SwVerDef
                             // Identifikace softwaru aplikace:
      DF_SW_IDENT,           // SwIdent
      DF_SW_IDENT2,          // SwIdent2
      DF_SW_IDENT_HELP,      // SwIdentHelp
      DF_SW_DATE_POZ,        // SwDatePoz
                             // Verze softwaru aplikace 1:
      DF_SW_VER_TXT,         // SwVer
      DF_SW_VER_LOCAL,       // SwVerLocal
      DF_SW_VER_GLOBAL_DATE, // SwVerDate
      DF_SW_VER_LOCAL_DATE,  // SwVerLocalDate
                             // Informace o poslednich zmenach nebo nahravani software:
      DF_SW_DATE,            // SwDate
      DF_SW_PERSON,          // SwPerson
                             // Verze softwaru aplikace 2:
      DF_SW_VER_GLOBAL,      // SwVerGlobal
      DF_SW_VER_BUILD,       // SwVerBuild
                             // Dulezite identifikace aplikace 2:
      DF_SW2_APP,            // Sw2App
      DF_SW2_LOCAL_APP,      // Sw2LocalApp
      DF_SW2_DATE_TIME       // Sw2DateTime
  };

 
  KWT_DIS_dismonProcess_Init(info);

  KWT_Trdp_Thread_Init();
  KWT_App_Sample_Thread();
  KWT_Fat_Thread_Init();

  KWT_GPIO_Init();
  KWT_FPGA_SpiDev_Init();
  KWT_FPGA_SdioDev_Init();
  // KWT_BASE_TimeInit();

  KWT_AIO_Init();
  // KWT_Core_SetWDO();
  KWT_AIO_GetCardState(card_online);

  Task_CreateThread(aio_thread, NULL);

  printf("kwt phm: app init staring...\n");
 Task_CreateThread(kwt_handle_can_msg,NULL);

  // U8 net_ret = -1;
  // // net_ret = KWT_BASE_System_CMD("ethtool -s eth1 speed 100 duplex full autoneg off");
  // // if (net_ret != 0) {
  // //     printf("Command execution failed\n");
  // //     return 1;
  // // }
  Task_CreateThread(get_trdp_data_thread, NULL);
  Task_CreateThread(trdp_send_thread, NULL);
  hmu_packet_init();

  // printf("aio4_ntc_rt[0]= %d,aio4_ntc_rt[1] = %d,aio4_ntc_rt[2] = %d\n",aio4_ntc_rt[0],aio4_ntc_rt[1],aio4_ntc_rt[2]);
  while (1){
  }
  KWT_LED_DeInit();
  KWT_EEPROM_DeInit();
  kwt_log_stop();
  kwt_log_deinit();
  return 0;
}
