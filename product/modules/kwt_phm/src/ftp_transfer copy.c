// /*
//  * @Author: ljx
//  * @Date: 2025-06-19 13:41:44
//  * @LastEditors: ljx
//  * @LastEditTime: 2025-06-24 12:20:22
//  * @FilePath: \shenzhen_l16d2_phm_app\product\modules\kwt_phm\src\ftp_transfer copy.c
//  * @Description: 
//  * 
//  * Copyright (c) 2025 by 10033607 , All Rights Reserved. 
//  */
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <errno.h>
// #include <fcntl.h>
// #include "crc.h"
// #include "ftp_transfer.h"
// #include "ftpClient.h"
// #include "tcp_func.h"

// // 全局变量
// tcp_conn_t tcp_conn = {0};
// pthread_t heartbeat_thread;
// volatile bool stop_heartbeat = false;
// uint16_t seq_num = 0;


// // ===== TCP通信函数 =====
// int tcp_init(const char *server_ip, int port) {
//     // 初始化参数
//     pthread_mutex_init(&tcp_conn.lock, NULL);
//     tcp_conn.connected = false;
//     tcp_conn.sockfd = -1;
    
//     memset(&tcp_conn.server_addr, 0, sizeof(tcp_conn.server_addr));
//     tcp_conn.server_addr.sin_family = AF_INET;
//     tcp_conn.server_addr.sin_port = htons(port);
    
//     if (inet_pton(AF_INET, server_ip, &tcp_conn.server_addr.sin_addr) <= 0) {
//         perror("Invalid server IP");
//         return -1;
//     }
//     return 0;
// }
// int tcp_connect() {
//     pthread_mutex_lock(&tcp_conn.lock);
//     if (tcp_conn.connected) {
//         pthread_mutex_unlock(&tcp_conn.lock);
//         return 0;
//     }
    
//     // 关闭旧连接
//     if (tcp_conn.sockfd >= 0) {
//         close(tcp_conn.sockfd);
//     }
    
//     // 创建新socket
//     tcp_conn.sockfd = socket(AF_INET, SOCK_STREAM, 0);
//     if (tcp_conn.sockfd < 0) {
//         perror("socket create failed");
//         pthread_mutex_unlock(&tcp_conn.lock);
//         return -1;
//     }
    
//     // 设置连接超时
//     struct timeval timeout = {20, 0};
//     setsockopt(tcp_conn.sockfd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
    
//     // 连接服务器
//     if (connect(tcp_conn.sockfd, (struct sockaddr*)&tcp_conn.server_addr, 
//                 sizeof(tcp_conn.server_addr)) < 0) {
//         perror("connect failed");
//         close(tcp_conn.sockfd);
//         tcp_conn.sockfd = -1;
//         pthread_mutex_unlock(&tcp_conn.lock);
//         return -1;
//     }
    
//     // 清除超时设置
//     timeout.tv_sec = 0;
//     setsockopt(tcp_conn.sockfd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
//     setsockopt(tcp_conn.sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    
//     tcp_conn.connected = true;
//     pthread_mutex_unlock(&tcp_conn.lock);
//     printf("TCP connected to %s:%d\n", inet_ntoa(tcp_conn.server_addr.sin_addr), ntohs(tcp_conn.server_addr.sin_port));
//     return 0;
// }

// int tcp_send(const unsigned char *data, int len) {
//     pthread_mutex_lock(&tcp_conn.lock);
//     if (!tcp_conn.connected || tcp_conn.sockfd < 0) {
//         pthread_mutex_unlock(&tcp_conn.lock);
//         errno = ENOTCONN;
//         return -1;
//     }
    
//     int total_sent = 0;
//     while (total_sent < len) {
//         int sent = send(tcp_conn.sockfd, data + total_sent, len - total_sent, 0);
//         if (sent < 0) {
//             if (errno == EINTR) continue;
//             perror("send failed");
//             tcp_conn.connected = false;
//             pthread_mutex_unlock(&tcp_conn.lock);
//             return -1;
//         }
//         total_sent += sent;
//     }
    
//     pthread_mutex_unlock(&tcp_conn.lock);
//     return total_sent;
// }

// int tcp_recv(unsigned char *buf, int max_len, int timeout_sec) {
//     pthread_mutex_lock(&tcp_conn.lock);
//     if (!tcp_conn.connected || tcp_conn.sockfd < 0) {
//         pthread_mutex_unlock(&tcp_conn.lock);
//         errno = ENOTCONN;
//         return -1;
//     }
    
//     // 设置接收超时
//     struct timeval timeout = {timeout_sec, 0};
//     setsockopt(tcp_conn.sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    
//     int recv_len = recv(tcp_conn.sockfd, buf, max_len, 0);
//     if (recv_len < 0) {
//         if (errno == EAGAIN || errno == ETIMEDOUT) {
//             recv_len = 0; // 超时
//         } else {
//             perror("recv failed");
//             tcp_conn.connected = false;
//         }
//     }
    
//     pthread_mutex_unlock(&tcp_conn.lock);
//     return recv_len;
// }

// void tcp_disconnect() {
//     pthread_mutex_lock(&tcp_conn.lock);
//     if (tcp_conn.connected && tcp_conn.sockfd >= 0) {
//         close(tcp_conn.sockfd);
//         tcp_conn.sockfd = -1;
//         tcp_conn.connected = false;
//     }
//     pthread_mutex_unlock(&tcp_conn.lock);
// }

// unsigned char* build_request_packet(const char *filename, int *packet_len) {
//     int data_len = 1 + 1 + 2 + 256; // 消息类型+子系统+标识+文件名
//     int total_len = 18 + data_len + 2; // 固定头(18字节)+数据+CRC
    
//     unsigned char *packet = malloc(total_len);
//     if (!packet) return NULL;
    
//     // 固定头
//     packet[0] = HEADER1;
//     packet[1] = HEADER2;
//     packet[2] = PROTOCOL_X;
//     packet[3] = PROTOCOL_Y;
//     // 帧号（大端）
//     packet[4] = (seq_num  >> 8) & 0xFF;
//     packet[5] = seq_num  & 0xFF;
//     // 车号（假设0，实际需配置）
//     packet[6] = 0xF1;
//     // 目标主机ID（假设最后一位100，实际需解析IP）
//     packet[7] = 0X26;
//     // 源端口（保留0）
//     packet[8] = 0;
//     packet[9] = 0;
//     // 源系统代号
//     packet[10] = SUBSYS_CODE_TCU;
    
//     // 数据长度（大端）
//     packet[12] = (data_len >> 8) & 0xFF;
//     packet[13] = data_len & 0xFF;
    
//     // 数据内容
//     int pos = 18;
//     packet[pos++] = MSG_TYPE_REQUEST;
//     packet[pos++] = SUBSYS_CODE_TCU;
//     // 标识（大端）
//     // packet[pos++] = (seq >> 8) & 0xFF;
//     // packet[pos++] = seq & 0xFF;
//     packet[pos++] = 0x00;
//     packet[pos++] = 0x02;
//     // 文件名（256字节，不足补0）
//     strncpy((char*)&packet[pos], filename, 256);
//     pos += 256;
    
//     // 计算CRC（前total_len-2字节）
//     unsigned short crc = crc16_ccitt(packet, total_len - 2);
//     packet[pos++] = (crc >> 8) & 0xFF;
//     packet[pos++] = crc & 0xFF;

//     *packet_len = total_len;
//     return packet;
// }

// unsigned char* build_transfer_end_packet(uint16_t seq, uint8_t result, uint32_t crc32, int *packet_len) {
//     // 数据内容长度：消息类型(1) + 子系统(1) + 标识(2) + 结果(1) + CRC32(4) = 9字节
//     int data_len = 1 + 1 + 2 + 1 + 4;
//     int total_len = 18 + data_len + 2; // 固定头(18字节) + 数据 + CRC(2字节)
    
//     unsigned char *packet = (unsigned char*)malloc(total_len);
//     if (!packet) return NULL;

//     // 固定头部分（协议6.2）
//     packet[0] = HEADER1;              // 0xAA
//     packet[1] = HEADER2;              // 0x55
//     packet[2] = PROTOCOL_X;           // 协议版本X（假设1）
//     packet[3] = PROTOCOL_Y;           // 协议版本Y（假设0）
//     packet[4] = (seq >> 8) & 0xFF;    // 帧号（大端）
//     packet[5] = seq & 0xFF;
//     packet[6] = 0xF1;                 // 车号（示例值，实际需配置）
//     packet[7] = 0x26;                  // 目标主机ID（示例值，实际需解析IP）
//     packet[8] = 0;                    // 源端口（保留）
//     packet[9] = 0;
//     packet[10] = SUBSYS_CODE_TCU;     // 源系统代号（牵引系统0xA2）
//     packet[12] = (data_len >> 8) & 0xFF; // 数据长度（大端）
//     packet[13] = data_len & 0xFF;

//     // 数据内容（协议3）
//     int pos = 18;
//     packet[pos++] = MSG_TYPE_TRANSFER_END; // 消息类型0x03
//     packet[pos++] = SUBSYS_CODE_TCU;       // 子系统代号
//     packet[pos++] = 0x00;     // 标识（大端）
//     packet[pos++] = 0x02;
//     packet[pos++] = result;                // 结果（0/1/2）
//     // CRC32校验码（大端）
//     packet[pos++] = (crc32 >> 24) & 0xFF;
//     packet[pos++] = (crc32 >> 16) & 0xFF;
//     packet[pos++] = (crc32 >> 8) & 0xFF;
//     packet[pos++] = crc32 & 0xFF;

//     // 计算CRC16校验（覆盖除CRC字段外的所有字节）
//     unsigned short crc = crc16_ccitt(packet, total_len - 2);
//     packet[pos++] = (crc >> 8) & 0xFF;  // CRC高字节
//     packet[pos++] = crc & 0xFF;         // CRC低字节

//     *packet_len = total_len;
//     return packet;
// }

// // 解析FTP应答报文（协议2）
// int parse_ftp_params(unsigned char *data, int data_len, ftp_parse_params_t *params) {
//     // if (data[0] != MSG_TYPE_ACK) return -1;
//     // if (data[1] != SUBSYS_CODE_TCU) return -1; // 验证子系统代号
    
//     char ftp_str[128] = {0};
//     memcpy(ftp_str, &data[5], 128); // 提取FTP信息字符串
    
//     // 解析ftp://username:pass@ip:port/dir格式
//     int ret = sscanf(ftp_str, "ftp://%[^:]:%[^@]@%[^/]/%s", 
//            params->username, params->password, params->server_ip, params->directory);
    
//     printf("FTP params: %s\n", ftp_str);
//     printf("username: %s, password: %s, server_ip: %s, directory: %s\n", params->username, params->password, params->server_ip, params->directory);

//     if (ret < 4) {
//         // 尝试解析不带端口的格式
//         sscanf(ftp_str, "ftp://%[^:]:%[^@]@%s/%s", 
//                params->username, params->password, params->server_ip, params->directory);
//         params->port = 21;
//     } else {
//         // 提取端口
//         char *port_str = strchr(params->server_ip, ':');
//         if (port_str) {
//             *port_str = '\0';
//             params->port = atoi(port_str + 1);
//         } else {
//             params->port = 21;
//         }
//     }
//     return 0;
// }
// // 发送心跳包
// void send_heartbeat(uint16_t seq) {
//     printf("sending heart beating\n");
//     unsigned char packet[24] ={0}; // 协议5固定长度：1+1+2+18(固定头)+2(CRC)
//     packet[0] = HEADER1;
//     packet[1] = HEADER2;
//     packet[2] = PROTOCOL_X;
//     packet[3] = PROTOCOL_Y;
//     packet[4] = (seq >> 8) & 0xFF;
//     packet[5] = seq & 0xFF;
//     packet[6] = 0xF1;
//     packet[7] = 0x26;
//     packet[10] = SUBSYS_CODE_TCU;
//     packet[12] = 0x04; // 数据长度3字节（消息类型+子系统+标识）
//     packet[18] = MSG_TYPE_HEARTBEAT;
//     packet[19] = SUBSYS_CODE_TCU;
//     // packet[20] = (seq >> 8) & 0xFF;
//     // packet[21] = seq & 0xFF;
//     packet[20] = 0x00;
// 	packet[21] = 0x02;
    
//     unsigned short crc = crc16_ccitt(packet, 22);
//     packet[22] = crc & 0xFF;
//     packet[23] = (crc >> 8) & 0xFF; // 注意大端序可能需要调整

//     // packet[0] = MSG_TYPE_HEARTBEAT;
//     // packet[1] = SUBSYS_CODE_HMU;
//     // packet[2] = (seq >> 8) & 0xFF;
//     // packet[5] = seq & 0xFF;
//     // packet[10] = SUBSYS_CODE_TCU;
//     // packet[12] = 0x03; // 数据长度3字节（消息类型+子系统+标识）
//     // packet[19] = MSG_TYPE_HEARTBEAT;
//     // packet[20] = SUBSYS_CODE_TCU;
//     // packet[21] = (seq >> 8) & 0xFF;
//     // packet[22] = seq & 0xFF;
    
//     // unsigned short crc = crc16_ccitt(packet, 22);
//     // packet[23] = crc & 0xFF;
//     // packet[24] = (crc >> 8) & 0xFF; // 注意大端序可能需要调整
    
//     tcp_send(packet, 24);
// }

// // 心跳线程函数
// void* heartbeat_thread_func(void *arg) {
//     uint16_t seq = 0;
//     while (!stop_heartbeat) {
//         printf("heart beating\n");
//         if (tcp_conn.connected) {
//             // printf("111111111111111111\n");
//             send_heartbeat(seq++);
//             // 等待应答（10秒超时）
//             unsigned char buf[1024];
//             if (tcp_recv(buf, sizeof(buf), 10) < 0) {
//                 // 心跳超时，断开连接
//                 tcp_disconnect();
//             }
//         }
//         usleep(10*1000*1000); // 5秒周期
//     }
//     return NULL;
// }

// // 启动心跳线程
// int start_heartbeat() {
//     return pthread_create(&heartbeat_thread, NULL, heartbeat_thread_func, NULL);
// }

// // ===== FTP文件传输 =====
// int ftp_upload_file(const char *filename, ftp_parse_params_t *params) {
//     int ftp = ftp_connect(params->server_ip,21,params->username,params->password);
//     if(ftp == -1)
//     {
//         printf("FTP:connect failed!\r\n");
//         return -1;
//     }
//     ftp_cwd(ftp,"/TCU");
//     int ret = put_file(ftp,filename,filename);
//     if(ret < 0)
//     {
//         printf("FTP:put file failed!\r\n");
//         close(ftp);
//     }
//     ftp_quit(ftp);
//     printf("FTP:QUIT!\n");

//     // remove(FileName);


// }

// int is_data_file(const char *filename) {      //check format is evhdr
//     const char *ext = strrchr(filename, '.');
// 	if(ext!= NULL && strcmp(ext,".data")==0)
// 	{
// 		printf("scan the data file...\n");
// 		return 1;
// 	}
//     return 0;
// }
// void hmu_wtd_ftp_thread(void *arg)
// {
//     DIR *dir;
//     struct dirent *ent;
//     uint16_t seq = 0;
//     ftp_transfer_params_t ftp_params = {
//         .server_ip = SERVER_IP,
//         .server_port = SERVER_PORT,
//         .file_path = FILE_PATH,
//     };
//         //2.启动心跳线程
//     if(start_heartbeat()<0)
//     {
//         printf("start_heartbeat failed\n");
//     }

//     while(1){
//     if ((dir = opendir(ftp_params.file_path))!= NULL){ // opendir 
//         while ((ent = readdir(dir)) != NULL) { 
//             if (is_data_file(ent->d_name)) {
// 				printf("find the data file...\n");
// 				printf("1:%s/%s\n", ftp_params.file_path, ent->d_name);

// 				memset(ftp_params.file_name,0,sizeof(ftp_params.file_name));

//                 strcpy(ftp_params.file_name,ent->d_name);

// 				ftp_params.upload = 1;
//                 printf("%s/%s\n", ftp_params.file_path, ftp_params.file_name);
// 				//findfile = 1;
// 				break;
//             }
//         }
//     }
//     closedir(dir);
//     // if(ftp_params.upload == 1){
//         //1.建立tcp连接

//     printf("tcp_initing...\n");
//     if(tcp_init(ftp_params.server_ip, ftp_params.server_port)<0)
//     {
//         printf("tcp_init failed\n");
//         usleep(5*1000*1000);
//         continue;
//     }
//     printf("tcp_init ok!\n");
//     break;



//     //3.主流程：文件上传
//     bool transfer_success = false;
//     int retry_count = 0;
//     // const int max_retries = 3;
    
//     while(1)
//     {
//         // 1.连接服务器
//         if (tcp_connect() < 0) {
//             printf("TCP connect failed, retry %d\n", retry_count + 1);
//             retry_count++;
//             usleep(5*1000*1000);
//             continue;
//         }
        
//         // 2. 发送文件上传请求
//         int req_len;
//         printf("start sending requset...\n");
//         unsigned char *req_packet = build_request_packet(ftp_params.file_name, &req_len);
//         if (!req_packet) {
//             printf("Failed to build request packet\n");
//             tcp_disconnect();
//             retry_count++;
//             sleep(5);
//             continue;
//         }
//         printf("star tcp sending\n");
//         if (tcp_send(req_packet, req_len) < 0) {
//             printf("Send request failed\n");
//             free(req_packet);
//             tcp_disconnect();
//             retry_count++;
//             sleep(5);
//             continue;
//         }
//         free(req_packet);

//         printf("start recive ftp_resq\n");
//         // 2. 等待FTP应答 (20秒超时)
//         unsigned char resp_buf[MAX_PACKET_SIZE];
//         int resp_len = tcp_recv(resp_buf, MAX_PACKET_SIZE, 20);
//         printf("recv req ok!\n");
//         if (resp_len <= 0) {
//             printf("Timeout waiting for FTP params\n");
//             tcp_disconnect();
//             retry_count++;
//             sleep(5);
//             continue;
//         }
        
//         // 3. 解析FTP参数
//         ftp_parse_params_t ftp_parse = {0};
//         printf("start parsing the url\n");
//         if (parse_ftp_params(resp_buf + 18, resp_len - 18 - 2, &ftp_parse) < 0) {
//             printf("Failed to parse FTP params\n");
//             tcp_disconnect();
//             retry_count++;
//             sleep(5);
//             continue;
//         }
        
    
//         printf("FTP params: user=%s, server=%s, dir=%s\n", 
//             ftp_parse.username, ftp_parse.server_ip, ftp_parse.directory);
        
//         // send_heartbeat(seq_num);
//         // 4. 上传文件
//         printf("start ftp send files\n");
//         if (ftp_upload_file(ftp_params.file_name, &ftp_parse) < 0) {
//             printf("File upload failed\n");
//             tcp_disconnect();
//             retry_count++;
//             sleep(5);
//             continue;
//         }
        
//         // 5. 发送传输结束报文
//         printf("start sending files over!\n");
//         unsigned int  file_crc = 0x00000000;
//         calc_file_crc(ftp_params.file_name,&file_crc);
//         printf("CRC32:%4x\n",file_crc);

//         int end_len;
//         unsigned char *end_packet = build_transfer_end_packet(seq_num, 0, file_crc, &end_len);
//         if (end_packet) {
//             tcp_send(end_packet, end_len);
//             free(end_packet);
//         }
        
//         // 6. 等待校验结果 (10秒超时)
//         unsigned char check_buf[MAX_PACKET_SIZE];
//         int check_len = tcp_recv(check_buf, MAX_PACKET_SIZE, 10);
//         if (check_len > 0 && check_buf[18] == MSG_TYPE_CHECK) {
//             uint8_t result = check_buf[23];
//             if (result == 0) {
//                 printf("File transfer successful!\n");
//                 transfer_success = true;
//             } else {
//                 printf("File check failed, result=%d\n", result);
//             }
//         } else {
//             printf("Timeout waiting for check result\n");
//         }
        
//         tcp_disconnect();
//         sleep(5);
//         // break; //
//     }
// }
    
    
//     // 停止心跳线程
//     // stop_heartbeat = true;
//     // pthread_join(heartbeat_thread, NULL);
// // }


