#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<errno.h>
#include <stdbool.h>
#include "tcp_func.h"

tcp_conn_t tcp_conn = {0};
// ===== TCP通信函数 =====
int tcp_init(const char *server_ip, int port) 
{
    // 初始化参数
    pthread_mutex_init(&tcp_conn.lock, NULL);
    tcp_conn.connected = false;
    tcp_conn.sockfd = -1;
    
    memset(&tcp_conn.server_addr, 0, sizeof(tcp_conn.server_addr));
    tcp_conn.server_addr.sin_family = AF_INET;
    tcp_conn.server_addr.sin_port = htons(port);
    
    if (inet_pton(AF_INET, server_ip, &tcp_conn.server_addr.sin_addr) <= 0) {
        perror("Invalid server IP");
        return -1;
    }
    return 0;
}
int tcp_connect() {
    pthread_mutex_lock(&tcp_conn.lock);
    if (tcp_conn.connected) {
        pthread_mutex_unlock(&tcp_conn.lock);
        return 0;
    }
    
    // 关闭旧连接
    if (tcp_conn.sockfd >= 0) {
        close(tcp_conn.sockfd);
    }
    
    // 创建新socket
    tcp_conn.sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (tcp_conn.sockfd < 0) {
        perror("socket create failed");
        pthread_mutex_unlock(&tcp_conn.lock);
        return -1;
    }
    
    // 设置连接超时
    struct timeval timeout = {20, 0};
    setsockopt(tcp_conn.sockfd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
    
    // 连接服务器
    if (connect(tcp_conn.sockfd, (struct sockaddr*)&tcp_conn.server_addr, 
                sizeof(tcp_conn.server_addr)) < 0) {
        perror("connect failed");
        close(tcp_conn.sockfd);
        tcp_conn.sockfd = -1;
        pthread_mutex_unlock(&tcp_conn.lock);
        return -1;
    }
    
    // 清除超时设置
    timeout.tv_sec = 0;
    setsockopt(tcp_conn.sockfd, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
    setsockopt(tcp_conn.sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    
    tcp_conn.connected = true;
    pthread_mutex_unlock(&tcp_conn.lock);
    printf("TCP connected to %s:%d\n", inet_ntoa(tcp_conn.server_addr.sin_addr), ntohs(tcp_conn.server_addr.sin_port));
    return 0;
}

int tcp_send(const unsigned char *data, int len) {
    pthread_mutex_lock(&tcp_conn.lock);
    if (!tcp_conn.connected || tcp_conn.sockfd < 0) {
        pthread_mutex_unlock(&tcp_conn.lock);
        errno = ENOTCONN;
        return -1;
    }
    
    int total_sent = 0;
    while (total_sent < len) {
        int sent = send(tcp_conn.sockfd, data + total_sent, len - total_sent, 0);
        if (sent < 0) {
            if (errno == EINTR) continue;
            perror("send failed");
            tcp_conn.connected = false;
            pthread_mutex_unlock(&tcp_conn.lock);
            return -1;
        }
        total_sent += sent;
    }
    
    pthread_mutex_unlock(&tcp_conn.lock);
    return total_sent;
}

int tcp_recv(unsigned char *buf, int max_len, int timeout_sec) {
    pthread_mutex_lock(&tcp_conn.lock);
    if (!tcp_conn.connected || tcp_conn.sockfd < 0) {
        pthread_mutex_unlock(&tcp_conn.lock);
        errno = ENOTCONN;
        return -1;
    }
    
    // 设置接收超时
    struct timeval timeout = {timeout_sec, 0};
    setsockopt(tcp_conn.sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    
    int recv_len = recv(tcp_conn.sockfd, buf, max_len, 0);
    if (recv_len < 0) {
        if (errno == EAGAIN || errno == ETIMEDOUT) {
            recv_len = 0; // 超时
        } else {
            perror("recv failed");
            tcp_conn.connected = false;
        }
    }
    
    pthread_mutex_unlock(&tcp_conn.lock);
    return recv_len;
}

void tcp_disconnect() {
    pthread_mutex_lock(&tcp_conn.lock);
    if (tcp_conn.connected && tcp_conn.sockfd >= 0) {
        close(tcp_conn.sockfd);
        tcp_conn.sockfd = -1;
        tcp_conn.connected = false;
    }
    pthread_mutex_unlock(&tcp_conn.lock);
}
