#ifndef APP_FTP_H
#define APP_FTP_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

//调试程序过程中使用的标识符
#define __printf__ printf("\n--%s---%s----%s---%s--%d---\n",__FILE__,__DATE__,__TIME__,__FUNCTION__,__LINE__);

//链接服务器
int ftp_connect( char *host, int port, char *user, char *pwd );
//断开服务器
int ftp_quit( int c_sock);
//下载文件
int ftp_retrfile( int c_sock, char *s, char *d ,unsigned long long *stor_size);
//上传文件
int ftp_storfile( int c_sock, char *s, char *d ,unsigned long long *stor_size);
//下载文件
int get_file(int c_sock, char *s_file, char *d_file);
//上传文件
int put_file(int c_sock, char *s_file, char *d_file);
//重命名文件
int ren_file(int c_sock, char *s_file, char *d_file);

int ftp_cwd( int sock, char *path );

#endif