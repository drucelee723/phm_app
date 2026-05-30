/*
 * @Author: ljx
 * @Date: 2025-06-19 13:41:44
 * @LastEditors: ljx
 * @LastEditTime: 2026-01-07 13:45:48
 * @FilePath: \shenzhen_l16d2_phm_app\product\modules\kwt_phm\src\ftp_transfer.c
 * @Description: 
 * 
 * Copyright (c) 2025 by 10033607 , All Rights Reserved. 
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include "crc.h"
#include "ftp_transfer.h"
#include "tcp_func.h"

#include "ftpClient.h"

// 全局变量
extern int data_flag;
extern tcp_conn_t tcp_conn;
pthread_t heartbeat_thread;
volatile bool stop_heartbeat = false;
uint16_t seq_num = 0;

typedef enum{
    STATE_MONITOR_DIR, // 监控目录
    STATE_TCP_INIT, // TCP初始化
    STATE_TCP_CONNECT, // TCP连接
    STATE_TCP_SEND_REQ, // TCP发送请求
    STATE_TCP_RECV_ACK, // TCP接收ACK
    STATE_FTP_UPLOAD, // FTP上传
    STATE_SEND_END, // 发送结束包
    STATE_TCP_ERROR, // TCP错误
}transfer_state_t;
static transfer_state_t transfer_state = STATE_MONITOR_DIR;

//文件请求包构建
unsigned char* build_request_packet(const char *filename, int *packet_len) {
#if 0
    int data_len = 1 + 1 + 2 + 256; // 消息类型+子系统+标识+文件名
    int total_len = 18 + data_len + 2; // 固定头(18字节)+数据+CRC
    
    unsigned char *packet = malloc(total_len);
    if (!packet) return NULL;
    
    // 固定头
    packet[0] = HEADER1;
    packet[1] = HEADER2;
    packet[2] = PROTOCOL_X;
    packet[3] = PROTOCOL_Y;
    // 帧号（大端）
    packet[4] = (seq_num  >> 8) & 0xFF;
    packet[5] = seq_num  & 0xFF;
    // 车号（假设0，实际需配置）
    packet[6] = 0xF1;
    // 目标主机ID（假设最后一位100，实际需解析IP）
    packet[7] = 0X26;
    // 源端口（保留0）
    packet[8] = 0;
    packet[9] = 0;
    // 源系统代号
    packet[10] = SUBSYS_CODE_TCU;
    
    // 数据长度（大端）
    packet[12] = (data_len >> 8) & 0xFF;
    packet[13] = data_len & 0xFF;
    
    // 数据内容
    int pos = 18;
    packet[pos++] = MSG_TYPE_REQUEST;
    packet[pos++] = SUBSYS_CODE_TCU;
    // 标识（大端）
    // packet[pos++] = (seq >> 8) & 0xFF;
    // packet[pos++] = seq & 0xFF;
    packet[pos++] = 0x00;
    packet[pos++] = 0x02;
    // 文件名（256字节，不足补0）
    strncpy((char*)&packet[pos], filename, 256);
    pos += 256;
    
    // 计算CRC（前total_len-2字节）
    unsigned short crc = crc16_ccitt(packet, total_len - 2);
    packet[pos++] = (crc >> 8) & 0xFF;
    packet[pos++] = crc & 0xFF;

    *packet_len = total_len;
    return packet;
#endif
    int data_len = 1 + 1 + 2 + 256; // 消息类型+子系统+标识+文件名
    unsigned char *packet = malloc(data_len);
    if (!packet) return NULL;
    int pos = 0;
    packet[pos++] = MSG_TYPE_REQUEST;
    packet[pos++] = SUBSYS_CODE_HMU;
    // 标识（大端）
    packet[pos++] = (seq_num >> 8) & 0xFF;
    packet[pos++] = seq_num & 0xFF;
    // packet[pos++] = 0x00;
    // packet[pos++] = 0x02;
    // 文件名（256字节，不足补0）
    strncpy((char*)&packet[pos], filename, 256);
    *packet_len = data_len;
    return packet;
}

unsigned char* build_transfer_end_packet(uint16_t seq, uint8_t result, uint32_t crc32, int *packet_len) {
    // 数据内容长度：消息类型(1) + 子系统(1) + 标识(2) + 结果(1) + CRC32(4) = 9字节
#if 0
    int data_len = 1 + 1 + 2 + 1 + 4;
    int total_len = 18 + data_len + 2; // 固定头(18字节) + 数据 + CRC(2字节)
    
    unsigned char *packet = (unsigned char*)malloc(total_len);
    if (!packet) return NULL;

    // 固定头部分（协议6.2）
    packet[0] = HEADER1;              // 0xAA
    packet[1] = HEADER2;              // 0x55
    packet[2] = PROTOCOL_X;           // 协议版本X（假设1）
    packet[3] = PROTOCOL_Y;           // 协议版本Y（假设0）
    packet[4] = (seq >> 8) & 0xFF;    // 帧号（大端）
    packet[5] = seq & 0xFF;
    packet[6] = 0xF1;                 // 车号（示例值，实际需配置）
    packet[7] = 0x26;                  // 目标主机ID（示例值，实际需解析IP）
    packet[8] = 0;                    // 源端口（保留）
    packet[9] = 0;
    packet[10] = SUBSYS_CODE_TCU;     // 源系统代号（牵引系统0xA2）
    packet[12] = (data_len >> 8) & 0xFF; // 数据长度（大端）
    packet[13] = data_len & 0xFF;

    // 数据内容（协议3）
    int pos = 18;
    packet[pos++] = MSG_TYPE_TRANSFER_END; // 消息类型0x03
    packet[pos++] = SUBSYS_CODE_TCU;       // 子系统代号
    packet[pos++] = 0x00;     // 标识（大端）
    packet[pos++] = 0x02;
    packet[pos++] = result;                // 结果（0/1/2）
    // CRC32校验码（大端）
    packet[pos++] = (crc32 >> 24) & 0xFF;
    packet[pos++] = (crc32 >> 16) & 0xFF;
    packet[pos++] = (crc32 >> 8) & 0xFF;
    packet[pos++] = crc32 & 0xFF;

    // 计算CRC16校验（覆盖除CRC字段外的所有字节）
    unsigned short crc = crc16_ccitt(packet, total_len - 2);
    packet[pos++] = (crc >> 8) & 0xFF;  // CRC高字节
    packet[pos++] = crc & 0xFF;         // CRC低字节

    *packet_len = total_len;
    return packet;
#endif
    // 数据内容（协议3）
    // 数据内容长度：消息类型(1) + 子系统(1) + 标识(2) + 结果(1) + CRC32(4) = 9字节
    int data_len = 1 + 1 + 2 + 1 + 4; 
    unsigned char *packet = (unsigned char*)malloc(data_len);
    if (!packet) return NULL;
    
    int pos = 0;
    packet[pos++] = MSG_TYPE_TRANSFER_END; // 消息类型0x03
    packet[pos++] = SUBSYS_CODE_HMU;       // 子系统代号
    packet[pos++] = (seq_num  >> 8) & 0xFF;     // 标识（大端）
    packet[pos++] = seq_num  & 0xFF;
    packet[pos++] = result;                // 结果（0/1/2）
    // CRC32校验码（大端）
    // packet[pos++] = (crc32 >> 24) & 0xFF;
    // packet[pos++] = (crc32 >> 16) & 0xFF;
    // packet[pos++] = (crc32 >> 8) & 0xFF;
    // packet[pos++] = crc32 & 0xFF;
    packet[pos++] = 0x00; //0不校验
    packet[pos++] = 0x00;
    packet[pos++] = 0x00;
    packet[pos++] = 0x00;

    // 计算CRC16校验（覆盖除CRC字段外的所有字节）
    // unsigned short crc = crc16_ccitt(packet, total_len - 2);
    // packet[pos++] = (crc >> 8) & 0xFF;  // CRC高字节
    // packet[pos++] = crc & 0xFF;         // CRC低字节

    *packet_len = data_len;
    return packet;

}

// 解析FTP应答报文（协议2）
int parse_ftp_params(unsigned char *data, int data_len, ftp_parse_params_t *params) {
    // if (data[0] != MSG_TYPE_ACK) return -1;
    // if (data[1] != SUBSYS_CODE_TCU) return -1; // 验证子系统代号
    
    char ftp_str[128] = {0};
    memcpy(ftp_str, &data[5], 128); // 提取FTP信息字符串
    
    // 解析ftp://username:pass@ip:port/dir格式
    int ret = sscanf(ftp_str, "ftp://%[^:]:%[^@]@%[^/]/%s", 
           params->username, params->password, params->server_ip, params->directory);
    
    printf("FTP params: %s\n", ftp_str);
    printf("username: %s, password: %s, server_ip: %s, directory: %s\n", params->username, params->password, params->server_ip, params->directory);

    if (ret < 4) {
        // 尝试解析不带端口的格式
        sscanf(ftp_str, "ftp://%[^:]:%[^@]@%s/%s", 
               params->username, params->password, params->server_ip, params->directory);
        params->port = 21;
    } else {
        // 提取端口
        char *port_str = strchr(params->server_ip, ':');
        if (port_str) {
            *port_str = '\0';
            params->port = atoi(port_str + 1);
        } else {
            params->port = 21;
        }
    }
    return 0;
}
// 发送心跳包
void send_heartbeat(uint16_t seq) {
    printf("sending heart beating\n");
    unsigned char send_buf[4] ={0}; // 协议5固定长度：1+1+2+18(固定头)+2(CRC)
    // send_buf[0] = 0xAA;
    // send_buf[1] = 0x55;
    // send_buf[2] = 0x01;
    // send_buf[3] = 0x02;
    // send_buf[4] = 0x00;
    // send_buf[5] = 0x00;
    // send_buf[6] = 0xF1;
    // send_buf[7] = 0x26;
    // send_buf[8] = 0x00;
    // send_buf[9] = 0x00;
    // send_buf[10] = 0xA2;//TCU牵引系统
    // send_buf[11] = 0x00;
    // send_buf[12] = 4>>8;
    // send_buf[13] = 4<<8>>8;
    // send_buf[14] = 0x00;
    // send_buf[17] = 0x00;
    // send_buf[18] = 0x05;
    // send_buf[19] = 0xA2;//TCU牵引系统
    // send_buf[20] = 0x00;
    // send_buf[21] = 0x02;
    // send_buf[22] = crc16_ccitt(send_buf,22)>>8;  //高字节
    // send_buf[23] = crc16_ccitt(send_buf,22)<<8>>8; //低字节
    send_buf[0] = MSG_TYPE_HEARTBEAT;
    send_buf[1] = SUBSYS_CODE_HMU;//TCU牵引系统
    // send_buf[2] = 0x00;
    // send_buf[3] = 0x02;
    send_buf[2] = (seq_num  >> 8) & 0xFF;
    send_buf[3] = seq_num  & 0xFF;
    // packet[0] = HEADER1;
    // packet[1] = HEADER2;
    // packet[2] = PROTOCOL_X;
    // packet[3] = PROTOCOL_Y;
    // packet[4] = (seq >> 8) & 0xFF;
    // packet[5] = seq & 0xFF;
    // packet[6] = 0xF1;
    // packet[7] = 0x26;
    // packet[8] = 0x00;
    // packet[9] = 0x00;
    // packet[10] = SUBSYS_CODE_TCU;
    // packet[12] = 0x04; // 数据长度3字节（消息类型+子系统+标识）
    // packet[12] = 4>>8;
    // packet[13] = 4<<8>>8;
    // packet[14] = 0x00;
    // packet[17] = 0x00;
    // packet[18] = MSG_TYPE_HEARTBEAT;
    // packet[19] = SUBSYS_CODE_TCU;
    // // packet[20] = (seq >> 8) & 0xFF;
    // // packet[21] = seq & 0xFF;
    // packet[20] = 0x00;
	// packet[21] = 0x02;
    
    // unsigned short crc = crc16_ccitt(packet, 22);
    // packet[22] = crc & 0xFF;
    // packet[23] = (crc >> 8) & 0xFF; // 注意大端序可能需要调整

    tcp_send(send_buf, 4);
}

// 心跳线程函数
void* heartbeat_thread_func(void *arg) {
    uint16_t seq = 0;
    while (!stop_heartbeat) {
        printf("heart beating\n");
        if (tcp_conn.connected) {
            // printf("111111111111111111\n");
            send_heartbeat(seq++);
            // 等待应答（10秒超时）
            unsigned char buf[1024];
            if (tcp_recv(buf, sizeof(buf), 5) < 0) {
                // 心跳超时，断开连接
                tcp_disconnect();
            }
        }
        usleep(10*1000*1000); // 5秒周期
    }
    return NULL;
}

// 启动心跳线程
int start_heartbeat() {
    return pthread_create(&heartbeat_thread, NULL, heartbeat_thread_func, NULL);
}

// ===== FTP文件传输 =====
// int ftp_upload_file(const char *filename, ftp_parse_params_t *params) {
    // 添加超时参数（单位：秒）

//     int ftp = ftp_connect(params->server_ip,21,params->username,params->password);
//     if(ftp == -1)
//     {
//         printf("FTP:connect failed!\r\n");
//         return -1;
//     }
    
//     // 设置socket超时选项
//     struct timeval timeout = {FTP_TIMEOUT, 0};
//     setsockopt(ftp, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
//     setsockopt(ftp, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));

//     // 添加带超时的目录切换
//     if(ftp_cwd(ftp,"/TCU") < 0) {
//         printf("FTP:change dir timeout!\r\n");
//         close(ftp);
//         return -2;
//     }
    
//     // 带超时的文件上传
//     int ret = put_file(ftp,filename,params->file_name);
//     if(ret < 0)
//     {
//         printf("FTP:put file failed or timeout!\r\n");
//         close(ftp);
//         return -3;  // 添加具体错误码
//     }
    
//     ftp_quit(ftp);
//     printf("FTP:QUIT!\n");
//     return 0;  // 补充缺失的返回值
// }

#if 1
static int ftp_connection = -1;

int ftp_upload_file(ftp_transfer_params_t *params) {
    #if 0
    int ftp = ftp_connect(params->server_ip,21,params->username,params->password);
    if(ftp == -1)
    {
        printf("FTP:connect failed!\r\n");
        return -1;
    }
    ftp_cwd(ftp,SERVER_PATH);
    int ret = put_file(ftp,params->file_full_path,params->file_name);
    if(ret < 0)
    {
        printf("FTP:put file failed!\r\n");
        close(ftp);
    }
    ftp_quit(ftp);
    printf("FTP:QUIT!\n");

    // remove(FileName);
    #endif
    // 检查 FTP 连接是否有效，若无效则重新连接
    if (ftp_connection == -1) {
        ftp_connection = ftp_connect(params->server_ip, 21, params->username, params->password);
        if (ftp_connection == -1) {
            printf("FTP:connect failed!\r\n");
            return -1;
        }
    }

    // 切换到指定目录
    if (ftp_cwd(ftp_connection, SERVER_PATH) < 0) {
        printf("FTP:change dir failed!\r\n");
        // 若切换目录失败，尝试重新连接
        close(ftp_connection);
        ftp_connection = ftp_connect(params->server_ip, 21, params->username, params->password);
        if (ftp_connection == -1) {
            printf("FTP:reconnect failed!\r\n");
            return -1;
        }
        if (ftp_cwd(ftp_connection, SERVER_PATH) < 0) {
            printf("FTP:change dir failed after reconnect!\r\n");
            close(ftp_connection);
            ftp_connection = -1;
            return -1;
        }
    }

    // 上传文件
    int ret = put_file(ftp_connection, params->file_full_path, params->file_name);
    if (ret < 0) {
        printf("FTP:put file failed!\r\n");
        // 若上传失败，尝试重新连接
        close(ftp_connection);
        ftp_connection = ftp_connect(params->server_ip, 21, params->username, params->password);
        if (ftp_connection == -1) {
            printf("FTP:reconnect failed after put file failed!\r\n");
            return -1;
        }
        ret = put_file(ftp_connection, params->file_full_path, params->file_name);
        if (ret < 0) {
            printf("FTP:put file failed after reconnect!\r\n");
            close(ftp_connection);
            ftp_connection = -1;
            return -1;
        }
    }

    printf("FTP:File uploaded successfully!\n");
    return 0;
}

#endif

int is_data_file(const char *filename) {      //check format is evhdr
    const char *ext = strrchr(filename, '.');
    printf("scan the data file...\n");
	if(ext!= NULL && strcmp(ext,".data")==0)
	{

		return 1;
	}
    return 0;
}
int ftp_cnt = 0;
void hmu_wtd_ftp_thread(void *arg)
{
    DIR *dir;
    struct dirent *ent;
    uint16_t seq = 0;
    int retry_cnt = 0;
    bool transfer_success = false;
    ftp_transfer_params_t ftp_params = {
        .username = USERNAME_TRAIN6,
        .password = PASSWORD,
        .server_ip = SERVER_IP,
        .server_port = SERVER_PORT,
        .file_path = FILE_PATH,
        .file_name = {0},
        .file_full_path = {0},
        .directory =SERVER_PATH,
    };
    #if 1
    start_heartbeat();
    while(1){
        ftp_cnt++;
        
        // tcp_disconnect();
        switch(transfer_state){
            //状态1:监控目录
            case STATE_MONITOR_DIR:{
                // 1.扫描目录
                if ((dir = opendir(ftp_params.file_path))!= NULL){ // opendir 
                    while ((ent = readdir(dir)) != NULL) { 
                        if (is_data_file(ent->d_name)) {
                            printf("find the data file...\n");
                            printf("1:%s/%s\n", ftp_params.file_path, ent->d_name);
                            strncpy(ftp_params.file_name,ent->d_name,sizeof(ftp_params.file_name));
                            //拼接
                            memset(ftp_params.file_full_path,0,sizeof(ftp_params.file_full_path));
                            snprintf(ftp_params.file_full_path, sizeof(ftp_params.file_full_path), "%s/%s",ftp_params.file_path,ent->d_name);
                            printf("2:%s\n", ftp_params.file_full_path);

                            // strncpy(ftp_params.file_name,ent->d_name,sizeof(ftp_params.file_name));

                            ftp_params.upload = 1;
                            printf("%s/%s\n", ftp_params.file_path, ftp_params.file_name);
                            usleep(60*1000*1000);
                            transfer_state = STATE_TCP_INIT;
                            break;
                        }
                    }
                    closedir(dir);
                }
                if(transfer_state == STATE_MONITOR_DIR){
                    printf("no data file found, wait for 60s...\n");
                    usleep(60*1000*1000); // 60秒周期
                }
            }break;

            //状态2:TCP初始化
            case STATE_TCP_INIT:{
                printf("tcp_initing...\n");
                if(tcp_init(ftp_params.server_ip, ftp_params.server_port)<0){
                    printf("tcp_init failed\n");
                    usleep(5*1000*1000);
                    retry_cnt++;
                }else{
                    // start_heartbeat();
                    transfer_state = STATE_TCP_CONNECT;
                    retry_cnt = 0;
                }
            }break;

            //状态3:TCP连接
            case STATE_TCP_CONNECT:{
                printf("tcp_connecting...\n");
                //1.连接服务器
                if(tcp_connect()<0){
                    printf("tcp_connect failed\n");
                    // retry_cnt++;
                    // if(retry_cnt >= 3){
                    //     transfer_state = STATE_TCP_ERROR;
                    //     retry_cnt = 0;
                    // }
                    transfer_state = STATE_TCP_ERROR;
                    tcp_disconnect();
                    // usleep(5*1000*1000);
                    continue;
                }
                //启动心跳线程
                
                // 2. 发送文件上传请求
                int req_len;
                printf("start sending requset...\n");
                unsigned char *req_packet = build_request_packet(ftp_params.file_name, &req_len);
                if (!req_packet) {
                    printf("Failed to build request packet\n");
                    continue;
                }

                printf("star tcp sending\n");
                if (tcp_send(req_packet, req_len) < 0) {
                    printf("Send request failed\n");
                    free(req_packet);
                    transfer_state = STATE_TCP_ERROR;
                    tcp_disconnect();
                    continue;
                }

                free(req_packet);
                
                printf("start recive ftp_resq\n");
                // 2. 等待FTP应答 (20秒超时)
                unsigned char resp_buf[MAX_PACKET_SIZE];
                int resp_len = tcp_recv(resp_buf, MAX_PACKET_SIZE, 10);
                printf("recv req ok!\n");
                if (resp_len <= 0) {
                    printf("Timeout waiting for FTP params\n");
                    transfer_state = STATE_TCP_ERROR;
                    tcp_disconnect();
                    continue;
                }
                
                // 3. 解析FTP参数
                // printf("start parsing the url\n");
                // if (parse_ftp_params(resp_buf + 18, resp_len - 18 - 2, &ftp_params) < 0) {
                //     printf("Failed to parse FTP params\n");
                //     transfer_state = STATE_TCP_ERROR;
                //     continue;
                // }

                printf("FTP params: user=%s, server=%s, dir=%s\n", 
                    ftp_params.username, ftp_params.server_ip, ftp_params.directory);
                
                // strncpy(ftp_parse.file_name, ftp_params.file_name, sizeof(ftp_parse.file_name));
                // send_heartbeat(seq_num);
                // 4. 上传文件
                printf("start ftp send files\n");
                if (ftp_upload_file(&ftp_params) < 0) {
                    printf("File upload failed\n");
                    transfer_state = STATE_TCP_ERROR;
                    tcp_disconnect();
                    continue;
                }
                
                // 5. 发送传输结束报文
                printf("start sending files over!\n");
                unsigned int  file_crc = 0x00000000;
                calc_file_crc(ftp_params.file_full_path,&file_crc);
                printf("CRC32:%4x\n",file_crc);

                int end_len;
                unsigned char *end_packet = build_transfer_end_packet(seq_num, 0, file_crc, &end_len);
                if (end_packet) {
                    tcp_send(end_packet, end_len);
                    free(end_packet);
                }
                
                // 6. 等待校验结果 (10秒超时)
                unsigned char check_buf[128];
                int check_len = tcp_recv(check_buf, sizeof(check_buf), 10);
                for(int i=0; i<check_len; i++){
                    printf("%02X ", check_buf[i]);
                }
                int pos = 0;
                //为避免心跳包粘包，最好多一层判断
                while(pos < check_buf){
                     uint8_t msg_type = check_buf[pos];

                         // 心跳响应处理
                    if(msg_type == MSG_TYPE_HEARTBEAT_ACK && (check_buf - pos) >= 4) {
                        printf("Heartbeat ACK\n");
                        pos += 4;
                        continue;
                    }
                    // 传输结束响应处理
                    if(msg_type == MSG_TYPE_CHECK && (check_buf - pos) >= 5) {
                        uint8_t result = check_buf[pos + 4];    
                        printf("Check result: %d\n", result);
                        pos += 5;
                        break;
                    }
                }
                //直接判断是否存在风险
                if (check_len > 0 && check_buf[0] == MSG_TYPE_CHECK) {
                    uint8_t result = check_buf[4];
                    if (result == 0) {
                        printf("File transfer successful!\n");
                        remove(ftp_params.file_full_path);
                        printf("remove the file:%ssuccessfully\n",ftp_params.file_full_path);
                        data_flag = 1;
                        transfer_success = true;
                        seq_num++;
                    } else {
                        printf("File check failed, result=%d\n", result);
                    }
                } else {
                    tcp_disconnect();
                    transfer_state = STATE_TCP_ERROR;
                    printf("Timeout waiting for check result\n");
                }
                tcp_disconnect();
                transfer_state = STATE_MONITOR_DIR;
            }break;
            case STATE_TCP_ERROR:{
                printf("tcp_error\n");
                tcp_disconnect();
                usleep(5*1000*1000);
                transfer_state = STATE_TCP_INIT;
            }break;
            default:break;
        }
    }
    #endif
    #if 0
    int retry_count = 0;
    while(1)
    {
        if ((dir = opendir(ftp_params.file_path))!= NULL){ // opendir 
            while ((ent = readdir(dir)) != NULL) { 
                if (is_data_file(ent->d_name)) {
                    printf("find the data file...\n");
                    printf("1:%s/%s\n", ftp_params.file_path, ent->d_name);
                    strncpy(ftp_params.file_name,ent->d_name,sizeof(ftp_params.file_name));
                    //拼接
                    memset(ftp_params.file_full_path,0,sizeof(ftp_params.file_full_path));
                    snprintf(ftp_params.file_full_path, sizeof(ftp_params.file_full_path), "%s/%s",ftp_params.file_path,ent->d_name);
                    printf("2:%s\n", ftp_params.file_full_path);

                    // strncpy(ftp_params.file_name,ent->d_name,sizeof(ftp_params.file_name));

                    ftp_params.upload = 1;
                    printf("%s/%s\n", ftp_params.file_path, ftp_params.file_name);
    				//findfile = 1;
    				break;
                }
            }
        }
        closedir(dir);

        printf("tcp_initing...\n");
        if(tcp_init(ftp_params.server_ip, ftp_params.server_port)<0)
        {
            printf("tcp_init failed\n");
            usleep(5*1000*1000);
            continue;
        }
        if (tcp_connect() < 0) {
            printf("TCP connect failed, retry %d\n", retry_count + 1);
            retry_count++;
            usleep(5*1000*1000);
            continue;
        }
        
        // 2. 发送文件上传请求
        int req_len;
        printf("start sending requset...\n");
        unsigned char *req_packet = build_request_packet(ftp_params.file_name, &req_len);
        if (!req_packet) {
            printf("Failed to build request packet\n");
            tcp_disconnect();
            sleep(5);
            continue;
        }

        printf("star tcp sending\n");
        if (tcp_send(req_packet, req_len) < 0) {
            printf("Send request failed\n");
            free(req_packet);
            tcp_disconnect();
            sleep(5);
            continue;
        }

        free(req_packet);

        printf("start recive ftp_resq\n");
        // 2. 等待FTP应答 (20秒超时)
        // unsigned char resp_buf[MAX_PACKET_SIZE];
        // int resp_len = tcp_recv(resp_buf, MAX_PACKET_SIZE, 20);
        // printf("recv req ok!\n");
        // if (resp_len <= 0) {
        //     printf("Timeout waiting for FTP params\n");
        //     tcp_disconnect();
        //     sleep(5);
        //     continue;
        // }
        
        // // 3. 解析FTP参数
        // ftp_parse_params_t ftp_parse = {0};
        // printf("start parsing the url\n");
        // if (parse_ftp_params(resp_buf + 18, resp_len - 18 - 2, &ftp_parse) < 0) {
        //     printf("Failed to parse FTP params\n");
        //     tcp_disconnect();
        //     sleep(5);
        //     continue;
        // }
        
    
        // printf("FTP params: user=%s, server=%s, dir=%s\n", 
        //     ftp_parse.username, ftp_parse.server_ip, ftp_parse.directory);
        
        //  4. 上传文件
        printf("start ftp send files\n");
        if (ftp_upload_file(ftp_params.file_full_path, &ftp_params) < 0) {
            printf("File upload failed\n");
            tcp_disconnect();
            sleep(5);
            continue;
        }
 
        // 5. 发送传输结束报文
        printf("start sending files over!\n");
        unsigned int  file_crc = 0x00000000;
        calc_file_crc(ftp_params.file_full_path,&file_crc);
        printf("CRC32:%4x\n",file_crc);

        int end_len;
        unsigned char *end_packet = build_transfer_end_packet(seq_num, 0, file_crc, &end_len);
        if (end_packet) {
            tcp_send(end_packet, end_len);
            free(end_packet);
        }
 
        // 6. 等待校验结果 (10秒超时)
        unsigned char check_buf[MAX_PACKET_SIZE];
        int check_len = tcp_recv(check_buf, MAX_PACKET_SIZE, 10);
        if (check_len > 0 && check_buf[0] == MSG_TYPE_CHECK) {
            uint8_t result = check_buf[4];
            if (result == 0) {
                printf("File transfer successful!\n");
                transfer_success = true;
            } else {
                printf("File check failed, result=%d\n", result);
            }
        } else {
            printf("Timeout waiting for check result\n");
        }
        
        tcp_disconnect();
        // sleep(5);
        // break; //
    }
#endif
}


