/*
 * @Author: ljx
 * @Date: 2025-06-19 13:35:49
 * @LastEditors: ljx
 * @LastEditTime: 2025-06-24 10:17:38
 * @FilePath: \shenzhen_l16d2_phm_app\product\modules\kwt_phm\src\tcp_client.c
 * @Description: 
 * 
 * Copyright (c) 2025 by 10033607 , All Rights Reserved. 
 */
// #include "wtd_protocol.h"

// tcp_conn_t tcp_conn = {0};

// // 初始化TCP连接
// int tcp_init(const char *server_ip, int port) {
//     pthread_mutex_init(&tcp_conn.lock, NULL);
//     tcp_conn.server_addr.sin_family = AF_INET;
//     tcp_conn.server_addr.sin_port = htons(port);
//     if (inet_pton(AF_INET, server_ip, &tcp_conn.server_addr.sin_addr) <= 0) {
//         return -1;
//     }
//     return 0;
// }

// // 连接服务器（带重连）
// int tcp_connect() {
//     pthread_mutex_lock(&tcp_conn.lock);
//     if (tcp_conn.connected) {
//         pthread_mutex_unlock(&tcp_conn.lock);
//         return 0;
//     }
//     tcp_conn.sockfd = socket(AF_INET, SOCK_STREAM, 0);
//     if (tcp_conn.sockfd < 0) {
//         pthread_mutex_unlock(&tcp_conn.lock);
//         return -1;
//     }
//     struct timeval timeout = {20, 0}; // 20秒连接超时
//     setsockopt(tcp_conn.sockfd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
//     if (connect(tcp_conn.sockfd, (struct sockaddr*)&tcp_conn.server_addr, sizeof(tcp_conn.server_addr)) == 0) {
//         tcp_conn.connected = 1;
//         pthread_mutex_unlock(&tcp_conn.lock);
//         return 0;
//     }
//     close(tcp_conn.sockfd);
//     tcp_conn.connected = 0;
//     pthread_mutex_unlock(&tcp_conn.lock);
//     return -1;
// }

// // 发送报文（带CRC校验）
// int tcp_send(const unsigned char *data, int len) {
//     // pthread_mutex_lock(&tcp_conn.lock);
//     if (!tcp_conn.connected) {
//         // pthread_mutex_unlock(&tcp_conn.lock);
//         return -1;
//     }
//     int send_len = send(tcp_conn.sockfd, data, len, 0);
//     // pthread_mutex_unlock(&tcp_conn.lock);
//     return (send_len == len) ? 0 : -1;
// }

// // 接收报文（带超时）
// int tcp_recv(unsigned char *buf, int max_len, int timeout_sec) {
//     struct timeval tv = {timeout_sec, 0};
//     fd_set read_set;
//     FD_ZERO(&read_set);
//     FD_SET(tcp_conn.sockfd, &read_set);
    
//     pthread_mutex_lock(&tcp_conn.lock);
//     if (select(tcp_conn.sockfd + 1, &read_set, NULL, NULL, &tv) <= 0) {
//         pthread_mutex_unlock(&tcp_conn.lock);
//         return -1; // 超时
//     }
//     int recv_len = recv(tcp_conn.sockfd, buf, max_len, 0);
//     pthread_mutex_unlock(&tcp_conn.lock);
//     return (recv_len > 0) ? recv_len : -1;
// }