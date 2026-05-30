#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <netdb.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include "../include/ftpClient.h"

/**
 * @description: 创建一个socket并返回
 * @param char *host:  服务器IP地址
 * @param int port:  服务器端口号
 * @return int :  如果连接异常返回-1，否则返回socket句柄
 */
int socket_connect(char *host,int port)
{
    struct sockaddr_in address;
    int s, opvalue;
    socklen_t slen;

    opvalue = 8;
    slen = sizeof(opvalue);
    memset(&address, 0, sizeof(address)); //清空

    if ((s = socket(AF_INET, SOCK_STREAM, 0)) < 0 ||
        setsockopt(s, IPPROTO_IP, IP_TOS, &opvalue, slen) < 0)
        return -1;

    //设置接收和发送超时
    struct timeval timeo = {3, 0};//超时时间3s
    setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, &timeo, sizeof(timeo));
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &timeo, sizeof(timeo));

    address.sin_family = AF_INET;
    address.sin_port = htons((unsigned short)port);

    struct hostent* server = gethostbyname(host);
    if (!server)
        return -1;

    memcpy(&address.sin_addr.s_addr, server->h_addr, server->h_length);

    if (connect(s, (struct sockaddr*) &address, sizeof(address)) == -1)
        return -1;

    return s;
}

/**
 * @description: 连接到一个ftp的服务器，返回socket
 * @param char *host:  服务器IP地址
 * @param int port:  服务器端口号
 * @return int :  如果连接异常返回-1，否则返回socket句柄
 */
// int connect_server( char *host, int port )
// {
//     int       ctrl_sock;
//     char      buf[512];
//     int       result;
//     ssize_t   len;

//     ctrl_sock = socket_connect(host, port);
//     if (ctrl_sock == -1) {
//         return -1;
//     }

//     len = recv( ctrl_sock, buf, 512, 0 );
//     buf[len] = 0;
//     sscanf( buf, "%d", &result );
//     if ( result != 220 ) {
//         close( ctrl_sock );
//         return -1;
//     }

//     return ctrl_sock;
// }
int connect_server( char *host, int port )
{
    int       ctrl_sock;
    char      buf[512];
    int       result;
    ssize_t   len;
    fd_set readfds;
    struct timeval timeout;

    ctrl_sock = socket_connect(host, port);
    if (ctrl_sock == -1) {
        return -1;
    }

    // 初始化文件描述符集
    FD_ZERO(&readfds);
    FD_SET(ctrl_sock, &readfds);

    // 设置超时时间，例如 5 秒
    timeout.tv_sec = 10;
    timeout.tv_usec = 0;

    // 使用 select 等待数据可读
    int activity = select(ctrl_sock + 1, &readfds, NULL, NULL, &timeout);
    if (activity == -1) {
        close(ctrl_sock);
        return -1;
    } else if (activity == 0) {
        // 超时
        close(ctrl_sock);
        return -1;
    }

    len = recv( ctrl_sock, buf, 512, 0 );
    if (len == -1) {
        close(ctrl_sock);
        return -1;
    }
    buf[len] = 0;
    sscanf( buf, "%d", &result );
    if ( result != 220 ) {
        close( ctrl_sock );
        return -1;
    }

    return ctrl_sock;
}
/**
 * @description: 发送命令,返回结果
 * @param int sock:  socket句柄
 * @param char *cmd:  发送的命令
 * @param void *re_buf:  接收数据的缓存区
 * @param ssize_t *len:  接收数据长度
 * @return int :  如果连接异常返回-1，否则返回0
 */
int ftp_sendcmd_re( int sock, char *cmd, void *re_buf, ssize_t *len)
{
    char        buf[512];
    ssize_t     r_len;

    printf("ftp> %s\n",cmd);

    if ( send( sock, cmd, strlen(cmd), 0 ) == -1 )
        return -1;

    r_len = recv( sock, buf, 512, 0 );
    if ( r_len < 1 ) return -1;
    buf[r_len] = 0;

    if (len != NULL) *len = r_len;
    if (re_buf != NULL) sprintf(re_buf, "%s", buf);

    printf("%s\n",re_buf);

    return 0;
}

/**
 * @description: 发送命令,返回编号
 * @param int sock:  socket句柄
 * @param char *cmd:  发送的命令
 * @return int :  返回ftp服务器发送编号
 */
int ftp_sendcmd( int sock, char *cmd )
{
    char     buf[512];
    int      result;
    ssize_t  len;

    result = ftp_sendcmd_re(sock, cmd, buf, &len);
    if (result == 0)
    {
        sscanf( buf, "%d", &result );
    }

    return result;
}

/**
 * @description: 登陆服务器
 * @param int sock:  socket句柄
 * @param char *user:  登陆用户名
 * @param char *pwd:  登录密码
 * @return int :  正常登陆返回0，异常返回-1
 */
int login_server( int sock, char *user, char *pwd )
{
    char    buf[128];
    int     result;

    sprintf( buf, "USER %s\r\n", user );
    result = ftp_sendcmd( sock, buf );
    if ( result == 230 ) return 0;
    else if ( result == 331 ) {
        sprintf( buf, "PASS %s\r\n", pwd );
        if ( ftp_sendcmd( sock, buf ) != 230 ) return -1;
        return 0;
    }
    else
        return -1;
}

/**
 * @description: 连接到PASV接口
 * @param int sock:  socket句柄
 * @return int :  返回socket句柄
 */
int ftp_pasv_connect( int c_sock )
{
    int     r_sock;
    int     send_re;
    ssize_t len;
    int     addr[6];
    char    buf[512];
    char    re_buf[512];

    //设置PASV被动模式
    bzero(buf, sizeof(buf));
    sprintf( buf, "PASV\r\n");
    send_re = ftp_sendcmd_re( c_sock, buf, re_buf, &len);
    if (send_re == 0) {
        sscanf(re_buf, "%*[^(](%d,%d,%d,%d,%d,%d)",&addr[0],&addr[1],&addr[2],&addr[3],&addr[4],&addr[5]);
    }

    //连接PASV端口
    bzero(buf, sizeof(buf));
    sprintf( buf, "%d.%d.%d.%d",addr[0],addr[1],addr[2],addr[3]);
    r_sock = socket_connect(buf,addr[4]*256+addr[5]);

    return r_sock;
}

/**
 * @description: 发送数据类型
 * @param int sock:  socket句柄
 * @param char mode:  模式类型
 * @return int :  发送成功返回0，否则位-1
 */
int ftp_type( int c_sock, char mode )
{
    char    buf[128];
    sprintf( buf, "TYPE %c\r\n", mode );
    if ( ftp_sendcmd( c_sock, buf ) != 200 )
        return -1;
    else
        return 0;
}

/**
 * @description: 从服务器下载文件
 * @param int sock:  socket句柄
 * @param char  *s:  服务器上的源文件
 * @param char  *d:  本地创建新文件
 * @param unsigned long long *stor_size:  文件大小
 * @return int :  发送成功返回0，否则位-1
 */
int ftp_retrfile( int c_sock, char *s, char *d ,unsigned long long *stor_size)
{
    int     d_sock;
    ssize_t     len,write_len;
    char    buf[512];
    int     handle;
    int     result;

    //打开本地文件
    handle = open( d,  O_WRONLY|O_CREAT|O_TRUNC, S_IRUSR|S_IWUSR);

    if ( handle == -1 ) return -1;

    //设置传输模式
    ftp_type(c_sock, 'I');

    //连接到PASV接口
    d_sock = ftp_pasv_connect(c_sock);
    if (d_sock == -1)
    {
        close(handle);
        return -1;
    }

    //发送STOR命令
    bzero(buf, sizeof(buf));
    sprintf( buf, "RETR %s\r\n", s );
    result = ftp_sendcmd( c_sock, buf );
    if (result >= 300 || result == 0)
    {
        close(handle);
        return result;
    }

    //开始向PASV读取数据
    bzero(buf, sizeof(buf));
    while ( (len = recv( d_sock, buf, 512, 0 )) > 0 ) {
        write_len = write( handle, buf, len );
        if (write_len != len)
        {
            close( d_sock );
            close( handle );
            return -1;
        }

        if (stor_size != NULL)
        {
            *stor_size += write_len;
        }
    }

    close( d_sock );
    close( handle );

    //向服务器接收返回值
    bzero(buf, sizeof(buf));
    len = recv( c_sock, buf, 512, 0 );
    buf[len] = 0;
    sscanf( buf, "%d", &result );
    if ( result >= 300 ) {
        return result;
    }

    return 0;
}

//切换工作目录
int ftp_cwd( int sock, char *path )
{
    char    buf[128];
    int     result;

    sprintf( buf, "CWD %s\r\n", path );
    result = ftp_sendcmd( sock, buf );
    if ( result == 250 ) return 0;
    else return -1;
}

/**
 * @description: 向服务器上传文件
 * @param int sock:  socket句柄
 * @param char  *s:  服务器上的源文件
 * @param char  *d:  本地创建新文件
 * @param unsigned long long *stor_size:  文件大小
 * @return int :  发送成功返回0，否则位-1
 */
int ftp_storfile( int c_sock, char *s, char *d ,unsigned long long *stor_size)
{
    int     d_sock;
    ssize_t     len,send_len;
    char    buf[512];
    int     handle;
    int send_re;
    int result;

    //打开本地文件
    handle = open( s,  O_RDONLY);
    if ( handle == -1 ) return -1;

    //设置传输模式
    ftp_type(c_sock, 'I');

    //连接到PASV接口
    d_sock = ftp_pasv_connect(c_sock);
    if (d_sock == -1)
    {
        close(handle);
        return -1;
    }

    //发送STOR命令
    bzero(buf, sizeof(buf));
    sprintf( buf, "STOR %s\r\n", d );
    send_re = ftp_sendcmd( c_sock, buf );
    if (send_re >= 300 || send_re == 0)
    {
        close(handle);
        return send_re;
    }

    //开始向PASV通道写数据
    bzero(buf, sizeof(buf));
    while ( (len = read( handle, buf, 512)) > 0)
    {
        send_len = send(d_sock, buf, len, 0);
        if (send_len != len)
        {
            close( d_sock );
            close( handle );
            return -1;
        }

        if (stor_size != NULL)
        {
            *stor_size += send_len;
        }
    }
    close( d_sock );
    close( handle );

    //向服务器接收返回值
    bzero(buf, sizeof(buf));
    len = recv( c_sock, buf, 512, 0 );
    buf[len] = 0;
    sscanf( buf, "%d", &result );
    if ( result >= 300 ) {
        return result;
    }
    return 0;
}

/**
 * @description: 链接服务器
 * @param char *host:  服务器IP
 * @param int port:  服务器端口
 * @param char *user:  登陆用户名
 * @param char *pwd:  登录密码
 * @return int :  发送成功返回socket句柄，否则位-1
 */
int ftp_connect( char *host, int port, char *user, char *pwd )
{
    int c_sock;
    c_sock = connect_server( host, port );
    if ( c_sock == -1 ) return -1;
    if ( login_server( c_sock, user, pwd ) == -1 ) {
        close( c_sock );
        return -1;
    }
    return c_sock;
}

/**
 * @description: 退出服务器
 * @param int c_sock:  socket句柄
 * @return int :  返回服务器发送编号
 */
int ftp_quit( int c_sock)
{
    int re = 0;
    re = ftp_sendcmd( c_sock, "QUIT\r\n" );
    close( c_sock );
    return re;
}

/**
 * @description: 下载文件
 * @param int c_sock:  socket句柄
 * @param char *s_file:  ftp服务器文件
 * @param char *d_file:  PI本地文件
 * @return int :  返回下载结果
 */
int get_file(int c_sock, char *s_file, char *d_file)
{
    char s[512] = {0};
    char d[512] = {0};

    long long unsigned int fileSize;

    bzero(s, sizeof(s));
    bzero(d, sizeof(d));
    memcpy(s,s_file,strlen(s_file)); //ftp上的源文件
    memcpy(d,d_file,strlen(d_file));  //下载下来的保存文件路径
    int down = ftp_retrfile(c_sock, s, d,  &fileSize);
    printf("down = %d,fileSize=%d\r\n\r\n",down,(int)fileSize);

    return down;
};

/**
 * @description: 上传文件
 * @param int c_sock:  socket句柄
 * @param char *s_file:  ftp服务器文件
 * @param char *d_file:  PI本地文件
 * @return int :  返回上传结果
 */
int put_file(int c_sock, char *s_file, char *d_file)
{
    char s[512] = {0};
    char d[512] = {0};

    long long unsigned int fileSize;

    bzero(s, sizeof(s));
    bzero(d, sizeof(d));
    memcpy(s,s_file,strlen(s_file)); //ftp上的源x文件
    memcpy(d,d_file,strlen(d_file));  //下载下来的保存文件路径
    int put = ftp_storfile(c_sock, s, d,  &fileSize);
    printf("put = %d,fileSize=%d\r\n\r\n",put,(int)fileSize);

    return put;
};

/**
 * @description: 文件重命名
 * @param int c_sock:  socket句柄
 * @param char *s_file:  文件名
 * @param char *d_file:  文件名
 * @return int :  返回上传结果
 */
int ren_file(int c_sock, char *s_file, char *d_file)
{
	int  re;
	char s[512] = {0};
	char d[512] = {0};
	bzero(s, sizeof(s));
	bzero(d, sizeof(d));

	sprintf(s, "RNFR %s\r\n", s_file);
	re = ftp_sendcmd(c_sock, s);
	if (re != 350)
	{
		printf("ftp sendcmd[%d] failed", re);
		return re;
	}
	sprintf(d, "RNTO %s\r\n", d_file);
	re = ftp_sendcmd(c_sock, d);
	if (re != 250)
	{
		printf("ftp sendcmd[%d] failed", re);
		return re;
	}
	return 0;
};
