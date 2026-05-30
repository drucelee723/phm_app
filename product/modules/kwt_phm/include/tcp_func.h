#ifndef TCP_FUNC_H
#define TCP_FUNC_H

#include <stdio.h>
#include <pthread.h>
#include <netinet/in.h>


typedef struct {
    int sockfd;
    struct sockaddr_in server_addr;
    pthread_mutex_t lock;
    bool connected;
}tcp_conn_t;


int tcp_init(const char *server_ip, int port);
int tcp_connect();
int tcp_send(const unsigned char *data, int len);
int tcp_recv(unsigned char *buf, int max_len, int timeout_sec);
void tcp_disconnect();


#endif // TCP_FUNC_H