// #include "ftp_thread.h"
// #include "crc.h"
// #include <pthread.h>
// #include <errno.h>
// // T_TRDP_THREAD_PARAM trdpThreadParam;

// FTP_THREAD_PARAM_ST ftpThreadParam;


// // char file_name[100]={0};

// int tcpOpen(char *  serverName     /* name or IP address of server */,
//         int serverPort)
// {
//     struct sockaddr_in  serverAddr;    /* server's socket address */
//     int                 sockAddrSize;  /* size of socket address structure */
//     int                 sFd;           /* socket file descriptor */
//     int                 n;
//     int addr1, addr2, addr3, addr4;
//     unsigned int       ipaddr;

//     sscanf(serverName, "%d.%d.%d.%d", &addr1, &addr2, &addr3, &addr4);
//     ipaddr = ((addr1<<24) & 0xFF000000) |
//         ((addr2<<16) & 0x00FF0000) |
//         ((addr3<<8)  & 0x0000FF00) |
//         (addr4 & 0x000000FF);
//     printf("Server: ipaddr[0x%08x], port:[%d]\n", ipaddr, SERVER_PORT_NUM);

//     /* create client's socket */
//     if ((sFd = socket (AF_INET, SOCK_STREAM, 0)) == ERROR)
//     {
//         perror ("socket");
//         return (ERROR);
//     }

//     /* bind not required - port number is dynamic */
//     /* build server socket address */

//     sockAddrSize = sizeof (struct sockaddr_in);
//     bzero ((char *) &serverAddr, sockAddrSize);
//     serverAddr.sin_family = AF_INET;
//     serverAddr.sin_addr.s_addr = htonl(ipaddr);
//     serverAddr.sin_port = htons (SERVER_PORT_NUM);

//     /* connect to server */

//     if (connect (sFd, (struct sockaddr *) &serverAddr, sockAddrSize) == ERROR)
//     {
//         printf("connect error!\n");
//         close (sFd);
//         return (ERROR);
//     }
//     printf("Connect to Server successfully!\n");
//     return sFd;
// }
// // int tcpOpen(char *serverName, int serverPort) {
// //     struct sockaddr_in  serverAddr;    /* server's socket address */
// //     int                 sockAddrSize;  /* size of socket address structure */
// //     int                 sFd;           /* socket file descriptor */
// //     int                 n;
// //     int addr1, addr2, addr3, addr4;
// //     unsigned int       ipaddr;
// // 	int retryCount = 0;

// //     sscanf(serverName, "%d.%d.%d.%d", &addr1, &addr2, &addr3, &addr4);
// //     ipaddr = ((addr1<<24) & 0xFF000000) |
// //         ((addr2<<16) & 0x00FF0000) |
// //         ((addr3<<8)  & 0x0000FF00) |
// //         (addr4 & 0x000000FF);
// //     printf("Server: ipaddr[0x%08x], port:[%d]\n", ipaddr, SERVER_PORT_NUM);

// //     /* create client's socket */
// //     if ((sFd = socket (AF_INET, SOCK_STREAM, 0)) == ERROR)
// //     {
// //         perror ("socket");
// //         return (ERROR);
// //     }

// //     /* bind not required - port number is dynamic */
// //     /* build server socket address */
// //    	while (retryCount < 3) {
// // 		sFd = socket(AF_INET, SOCK_STREAM, 0);
// // 		if (sFd < 0) {
// // 			perror("socket failed");
// // 			return ERROR;
// // 		}

// // 			// 设置非阻塞
// // 		int flags = fcntl(sFd, F_GETFL, 0);
// // 		fcntl(sFd, F_SETFL, flags | O_NONBLOCK);
// // 		sockAddrSize = sizeof (struct sockaddr_in);

// // 		bzero ((char *) &serverAddr, sockAddrSize);
// // 		serverAddr.sin_family = AF_INET;
// // 		serverAddr.sin_addr.s_addr = htonl(ipaddr);
// // 		serverAddr.sin_port = htons (SERVER_PORT_NUM);
    



// // 		// 尝试连接
// // 		if (connect(sFd, (struct sockaddr *)&serverAddr, sockAddrSize) < 0) {
// // 			if (errno == EINPROGRESS) {
// // 				printf("Connection in progress...\n");
// // 				// 可以使用 select() 或 poll() 等机制等待连接完成
// // 				// 此处简化，不实现完整的连接验证
// // 				break; // 连接已在进行，跳出本次循环
// // 			} else {
// // 				perror("connect error");
// // 				close(sFd);
// // 				retryCount++;
// // 				usleep(100*1000); // 等待100毫秒后重试
// // 				continue;
// // 			}
// // 		}
// // 		printf("Connect to Server successfully!\n");
// // 		return sFd; // 成功连接
// // 	}

// // 	printf("Max retries reached, failed to connect.\n");
// // 	return ERROR; // 达到最大重试次数
// // }


// void tcpClose(int fd)
// {
//     close(fd);
// }


// void tcpWrite(int fd, const char* cmd, int len)
// {
//     if (write(fd, cmd, len) < 0 ||
//             (write(fd, "\n", 1) < 0))
//     {
//         printf("ERROR: tcpWrite() '%x'\n", cmd);
//     }
//     else
//     printf("tcp write successfully!\n");
// }

// // char* tcpRead(int fd)
// // {
// //     char *str = malloc(2000);
// //     char *pos;

// //     if (read(fd, str, 2000) <= 0)
// //     {
// //         printf("ERROR: tcpRead()\n");

// // 	}
// //     else
// // 	printf("tcp read: [%x] successfully\n", str);
// //     if ((pos = strstr(str, "\n")) != NULL)
// //     {
// //         *pos = '\0';
// //     }

// //     return str;
// // }
// char* tcpRead(int fd)
// {
//     char *str = malloc(2000);
//     if (str == NULL) 
//     {
//         perror("ERROR: malloc() failed");
//         return NULL; // 内存分配失败
//     }

//     ssize_t bytesRead = read(fd, str, 2000);
//     if (bytesRead <= 0) 
//     {
//         perror("ERROR: tcpRead() failed");
//         free(str); // 释放内存
//         return NULL; // 读取失败
//     }

//     // 确保字符串以空字符结尾
//     str[bytesRead] = '\0';

//     // 从读取的数据中查找换行符并替换为结束符
//     char *pos = strstr(str, "\n");
//     if (pos != NULL)
//     {
//         *pos = '\0';
//     }

//     printf("tcp read: [%s] successfully\n", str); // 使用%s来打印字符串
//     return str;
// }
// /**********************************************************************************************************************/
// pthread_mutex_t lock;

// void *wts_lifesign_thread(void *arg)
// {   
// 	printf("wts_lifesign_thread start\n");
// 	// printf("%d\n",*trdpThreadParam.upload);
// 	// printf("%d\n",*trdpThreadParam.SockFd);
//     ftpThreadParam.thread_lifesign1 = 0;
// 	while(1)
// 	{
// 		ftpThreadParam.thread_lifesign1++;
// 		printf("wts_lifesign_thread:%d\n",ftpThreadParam.thread_lifesign1);
// 		pthread_mutex_lock(&lock);
// 		if(ftpThreadParam.upload ==1 && ftpThreadParam.sockFd != -1)
// 		{
// 			char send_buf[512]={0};
// 			char *recv_buf = NULL;
// 			send_buf[0] = 0xAA;
// 			send_buf[1] = 0x55;
// 			send_buf[2] = 0x01;
// 			send_buf[3] = 0x02;
// 			send_buf[4] = 0x00;
// 			send_buf[5] = 0x00;
// 			send_buf[6] = 0xF1;
// 			send_buf[7] = 0x26;
// 			send_buf[8] = 0x00;
// 			send_buf[9] = 0x00;
// 			send_buf[10] = 0xA2;//TCU牵引系统
// 			send_buf[11] = 0x00;
// 			send_buf[12] = 4>>8;
// 			send_buf[13] = 4<<8>>8;
// 			send_buf[14] = 0x00;
// 			send_buf[17] = 0x00;
// 			send_buf[18] = 0x05;
// 			send_buf[19] = 0xA2;//TCU牵引系统
// 			send_buf[20] = 0x00;
// 			send_buf[21] = 0x02;
// 			send_buf[22] = crc16_ccitt(send_buf,22)>>8;  //高字节
// 			send_buf[23] = crc16_ccitt(send_buf,22)<<8>>8; //低字节

// 			U8 sockFd = ftpThreadParam.sockFd;
// 			//tcpClose(sockFd)
// 			tcpWrite(sockFd, send_buf, 24);
// 			recv_buf = tcpRead(sockFd);
// 			if(recv_buf!=NULL)
// 			{
// 				printf("recv_buf=%s\n",recv_buf);
// 			}else{
// 				break;
// 			}

// 			//printf("ping");
// 			// tcpClose(sockFd);//后加的关闭
// 			pthread_mutex_unlock(&lock);
// 		}
// 		printf("ftpThreadParam.sockFd:%d\n",ftpThreadParam.sockFd);
// 		//usleep(10000 * 1000);    // give time to other
// 		usleep(5*1000 * 1000);    // give time to other
// 	}
// 	//printf("trdpPutThread end\n");
// }

// void *wts_sendfile_thread(void *arg)
// {
// 	printf("wts_sendfile_thread start\n");
// 	// printf("%d\n",*trdpThreadParam.pldNode);
// 	// printf("%d\n",*trdpThreadParam.threadCancel);
//     // while(*trdpThreadParam.pldNode==0)
//     // {
//     //     if(*trdpThreadParam.threadCancel) break;
//     //     // usleep(10000 * 1000);    // give time to other
// 	// 	usleep(1000 * 1000);    // give time to other
//     // }
// 	//while(1){
//     // char* directory_path = "";


// 	ftpThreadParam.pldNode = 1;
//     switch(ftpThreadParam.pldNode){
//         case 1:
//             ftpThreadParam.filePath = PATH_MP1;
//             printf("current path: %s\n",ftpThreadParam.filePath);
//             break;
//         case 2:
//             ftpThreadParam.filePath = PATH_M1;
//             printf("current path: %s\n",ftpThreadParam.filePath);
//             break;
//         case 3:
//             ftpThreadParam.filePath = PATH_M2;
//             printf("current path: %s\n",ftpThreadParam.filePath);
//             break;
//         case 4:
//             ftpThreadParam.filePath = PATH_MP2;
//             printf("current path: %s\n",ftpThreadParam.filePath);
//             break;
//     }


//     while(1)
//     {
// 	  DIR *dir;
//       struct dirent *ent;
// 	  pthread_mutex_lock(&lock);

// 	  if(ftpThreadParam.upload==0){
// 		if ((dir = opendir(ftpThreadParam.filePath))!= NULL){ // opendir 
//          while ((ent = readdir(dir)) != NULL) { 
//             if (is_data_file(ent->d_name)) {
// 				printf("find the data file...\n");
// 				printf("1:%s/%s\n", ftpThreadParam.filePath, ent->d_name);

// 				memset(ftpThreadParam.fileName,0,sizeof(ftpThreadParam.fileName));

//                 strcpy(ftpThreadParam.fileName,ent->d_name);

// 				ftpThreadParam.upload = 1;
//                 printf("%s/%s\n", ftpThreadParam.filePath, ftpThreadParam.fileName);
// 				//findfile = 1;
// 				break;
//             }
//         }
// 		// rewinddir(dir);
// 		// while(((ent = readdir(dir)) != NULL)){
// 		// 	if(is_evhdr_file(ent->d_name)){
// 		// 		printf("find the evhdr file...\n");
// 		// 		memset(ftpThreadParam.fileName,0,sizeof(ftpThreadParam.fileName));
//         //         strcpy(ftpThreadParam.fileName,ent->d_name);
// 		// 		ftpThreadParam.upload = 1;
// 		// 		break;
// 		// 	}
// 		// }
//         closedir(dir);
//     	} else {
//         	perror("Unable to open directory\n");
//         	return 1;
//     	}
// 	  }
// 		if(ftpThreadParam.upload)
// 		{
// 			int ret = 0;
// 			// char  Name[100]={0}; 
// 			char*  Name = ftpThreadParam.fileName;
// 			// strcpy(Name,trdpThreadParam.fileName);
// 			// char* Path = trdpThreadParam.path;
// 			char* Path = ftpThreadParam.filePath;
// 			// printf("filename: %s\n",trdpThreadParam.fileName);
// 			printf("Current File: %s\n", Name);
// 			printf("Current Path: %s\n", Path);
// 			//A7_FTP_RUN_RESULT(0);

// 			char fileAbsPath[256] = {0};

// 			char send_buf[512]={0};
// 			char *recv_buf=NULL;
// 			send_buf[0] = 0xAA;
// 			send_buf[1] = 0x55;
// 			send_buf[2] = 0x01;
// 			send_buf[3] = 0x02;
// 			send_buf[4] = 0x00;
// 			send_buf[5] = 0x00;
// 			send_buf[6] = 0xF1;
// 			send_buf[7] = 0x26;
// 			send_buf[8] = 0x00;
// 			send_buf[9] = 0x00;
// 			send_buf[10] = 0xA2;//ǣ��
// 			send_buf[11] = 0x00;
// 			send_buf[12] = 260>>8;
// 			send_buf[13] = 260<<8>>8;
// 			send_buf[14] = 0x00;
// 			send_buf[15] = 0x00;
// 			send_buf[16] = 0x00;
// 			send_buf[17] = 0x00;
// 			send_buf[18] = 0x01;
// 			send_buf[19] = 0xA2;//ǣ��
// 			send_buf[20] = 0x00;
// 			send_buf[21] = 0x02;
// 			memset(&send_buf[22],0,sizeof(&send_buf[22]));
// 			memcpy(&send_buf[22], Name, strlen(Name));
// 			// strcpy(&send_buf[22],Name);
// 			printf("send_buf=%s\n",&send_buf[22]);
// 			send_buf[21+257] = crc16_ccitt(send_buf,21+256+1)>>8;
// 			send_buf[21+258] = crc16_ccitt(send_buf,21+256+1)<<8>>8;

// 			int sockFd = tcpOpen(SERVER_IP_ADDR, SERVER_PORT_NUM);
// 			ftpThreadParam.sockFd = sockFd;
// 			if(sockFd == -1)
// 			{
// 				close(sockFd);
// 				ftpThreadParam.upload = 0;
// 				continue;
// 				printf("TCP:connect failed!\n");
// 			}
// 			//tcpClose(sockFd);
// 			tcpWrite(sockFd, send_buf, 280);
// 			usleep(500);
// 			recv_buf = tcpRead(sockFd);
// 			printf("recv_buf=%s\n",recv_buf);
// 			//char url[]="procotol://username:password@servername/Directory/filename";
// 			char *url;
// 			char *str;
// 			url=&recv_buf[22];
// 			char sep[]=":/@";
// 			char usrname[20]={0};
// 			char password[20]={0};
// 			char servername[20]={0};
// 			char directory[20]={0};
// 			if(strlen(url)>10)
// 			{
// 				printf("protocol:%s\n",str=strtok(url,sep));
// 				printf("usrname:%s\n",strcpy(usrname, str=strtok(NULL,sep)));
// 				printf("password:%s\n",strcpy(password, str=strtok(NULL,sep)));
// 				printf("servername:%s\n",strcpy(servername, str=strtok(NULL,sep)));
// 				printf("directory:%s\n",strcpy(directory, str=strtok(NULL,sep)));
// 				// if(*trdpThreadParam.pldNode>=1 && *trdpThreadParam.pldNode<=4) strcpy(directory,"/ata0:1/TCU");
// 				// if(*trdpThreadParam.pldNode>=5 && *trdpThreadParam.pldNode<=8) strcpy(directory,"/ata0:1/SIV");
// 				strcpy(directory,"/TCU");
// 		//		printf("filename:%s\n",str=strtok(NULL,sep));
// 			}
// 			else
// 			{
// 				tcpClose(sockFd);
// 				sockFd = -1;
				
// 				// A7_FTP_RUN_RESULT(1);
// 				//m4RunControlManualInit();
// 				ftpThreadParam.upload = 0;
// 				continue;
// 			}

// 			usleep(500*1000);
// 			int ftp = ftp_connect(servername, 21, usrname, password);   //����
// 			if(ftp == -1)
// 			{
// 				printf("FTP:logging failed!\r\n");
// 				tcpClose(sockFd);
// 				sockFd = -1;
				
// 				// A7_FTP_RUN_RESULT(1);
// 				// m4RunControlManualInit();
// 				ftpThreadParam.upload = 0;
// 				continue;
// 			}

// 	//		get_file(ret, GET_FILE, GET_FILE);
// 			char srcFile[256] = {0};
// 			char tmpFile[256] = {0};
// 			char dstFile[256] = {0};
// 			strcat(srcFile,Path);strcat(srcFile,"/");strcat(srcFile,Name);
// 			strcat(tmpFile,directory);strcat(tmpFile,"/");strcat(tmpFile,Name);
// 			strcat(tmpFile,".ing");
// 			strcat(dstFile,directory);strcat(dstFile,"/");strcat(dstFile,Name);
// 			printf("TCP:%s->%s", srcFile, tmpFile);
// 			// free(recv_buf);//后加的释放
// 			ret = put_file(ftp, srcFile, tmpFile);
// 			if(ret == -1)
// 			{
// 				printf("FTP:uploading failed!\r\n");
// 				tcpClose(sockFd);
// 				ftp_quit(ftp);
// 				// m4RunControlManualInit();
// 				// A7_FTP_RUN_RESULT(1);
// 				// ftpThreadParam.upload = 0;
// 				//break;
// 				continue;
// 			}
// 			else
// 			{
// 				int re = ren_file(ftp, tmpFile, dstFile);
// 				if (re!=0){
// 					tcpClose(sockFd);
// 				    ftp_quit(ftp);
// 					continue;
// 				}
// 			}
// 			//ftp_quit(ret);
// 			ftp_quit(ftp);
             
			
// 			unsigned int  crc = 0x00000000;
// 			calc_file_crc(srcFile, &crc);
// 			printf("CRC32:%4x\n",crc);

// 			send_buf[12] = 9>>8;
// 			send_buf[13] = 9<<8>>8;
// 			send_buf[18] = 0x03;
// 			send_buf[20] = 0x00;
// 			send_buf[21] = 0x02;
// 			send_buf[22] = 0x00;
			
// 			send_buf[23] = crc>>24;
// 			send_buf[24] = crc<<8>>24;
// 			send_buf[25] = crc<<16>>24;
// 			send_buf[26] = crc<<24>>24;
// 			send_buf[27] = crc16_ccitt(send_buf,26+1)>>8;
// 			send_buf[28] = crc16_ccitt(send_buf,26+1)<<8>>8;
// 			tcpWrite(sockFd, send_buf, 29);
// 			// usleep(500);
// 			// memset(recv_buf,0,sizeof(recv_buf));
// 			recv_buf = tcpRead(sockFd);
// 			printf("TCP:%4x \n",&recv_buf[21]);

// 			printf("TCP[18]:%X\n", recv_buf[18]);
// 			printf("TCP[19]:%X\n", recv_buf[19]);
// 			printf("TCP[20]:%X\n", recv_buf[20]);
// 			printf("TCP[21]:%X\n", recv_buf[21]);
// 			printf("TCP[22]:%X\n", recv_buf[22]);
// 			printf("TCP[23]:%X\n", recv_buf[23]);

// 			static int upload_ok_cnt = 0;
// 			static int upload_fail_cnt = 0;

// 			sprintf(fileAbsPath,"%s/%s",Path,Name);

// 			if(recv_buf[18] != 0x00 && recv_buf[23] == 0x00){
// 				printf("TCP:uploading success!\r\n");
// 				upload_ok_cnt++;
// 				printf("upload_ok_cnt:%d\n",upload_ok_cnt);
// 				remove(fileAbsPath);
// 				printf("remove %s sucessfully!\n",fileAbsPath);
// 			}else if(recv_buf[23] == 0x01){
// 				printf("TCP:uploading failed!\r\n");
// 				upload_fail_cnt++;
// 				printf("upload_fail_cnt:%d\n",upload_fail_cnt);
// 			}



// 			free(recv_buf);
// 			tcpClose(sockFd);
// 			sockFd = -1;

// 			// printf("fileAbsPath:\n",fileAbsPath);


// 			// int res = remove(Name);//这里删除文件是否需要权限,如果文件被占用是不是就无法删除
// 			// if(res==0)
// 			// {
// 			// 	printf("remove the file sucessfully!\n");
// 			// }
// 			// else
// 			// {
// 			// 	printf("delete the file error!\n");
// 			// 	perror("remove");
// 			// }
// 			// int count = 1;
// 			// printf("count=%d\n",count++);
// 			// findfile = 0;
// 			// m4RunControlManualInit();
// 			ftpThreadParam.upload = 0;
// 		    pthread_mutex_unlock(&lock);

// 		}
// 		usleep(5*1000 * 1000);
//     }
//     usleep(1000 * 1000);
// 	//}
// }

// /**********************************************************************************************************************/

// int is_evhdr_file(const char *filename) {      //check format is evhdr
//     const char *ext = strrchr(filename, '.');
// 	if(ext!=NULL && strcmp(ext,".evhdr")==0)
// 	{
// 		//printf("scan the evhdr file...\n");
// 		return 1;
// 	}
// 	// else if (ext!= NULL && (strcmp(ext, ".olev")||strcmp(ext,".data"))== 0)
// 	// {
//     //     return 1;
//     // }
//     return 0;
// }

// int is_data_file(const char *filename) {      //check format is evhdr
//     const char *ext = strrchr(filename, '.');
// 	if(ext!=NULL && strcmp(ext,".evhdr")==0)
// 	{
// 		printf("scan the evhdr file...\n");
// 		return 1;
// 	}
// 	if (ext!= NULL && strcmp(ext, ".olev")== 0)
// 	{
// 		printf("scan the olev file...\n");
//         return 1;
//     }
// 	else if(ext!= NULL && strcmp(ext,".data")==0)
// 	{
// 		printf("scan the data file...\n");
// 		return 1;
// 	}
//     return 0;
// }

// // bool findfile = true;
// // void thread1()
// // {
// // 	whlie(	1)
// // 	{
// // 		if(findfile == true)
// // 		{
// // 			m4RunControlManualInit();
// // 		}
// // 		// usleep(100*1000);
// // 	}
// // }
// // int m4RunControlManualInit(void)  //手动初始化,实现自动化
// // {
// // 	int error = 0;
// // 	redisReply* reply;
    
// // 	*trdpThreadParam.upload = 0;
	

// // 	if(*trdpThreadParam.redisConnectOk == 0)
// // 	{
// // 		error = 1;
// // 		return error;
// // 	}
// // 	reply = redisCommand(trdpThreadParam.redisConn, "HMSET %s %s %d %s %s %s %s %s %d", "A7_FTP_CONTROL",
// // 			"upload", *trdpThreadParam.upload, "fileName", trdpThreadParam.fileName,
// // 			"path", "/usr/local/home/david/Mp1", "size", 0);

// // 	if (reply == NULL) {
// // 	 		printf("m4 run control init data HMGET redisCommand reply is NULL: %s\n", trdpThreadParam.redisConn->errstr);
// // 	        error = 2;
// // 			return error;
// // 	}
// // 	if (reply->type == REDIS_REPLY_ERROR) {
// // 		printf("m4 run control init data HMGET Command Error: %s\n", reply->str);
// // 		freeReplyObject(reply);
// // 		error = 3;
// // 		return error;
// // 	}
// // 	printf("redis ok\n");
// // 	freeReplyObject(reply);

// // 	return 0;
// // }

// // int A7_FTP_RUN_RESULT(int flag)
// // {
// // 	int error = 0;
// // 	redisReply* reply;

// // 	if(*trdpThreadParam.redisConnectOk == 0)
// // 	{
// // 		error = 1;
// // 		return error;
// // 	}

// // 	reply = redisCommand(trdpThreadParam.redisConn, "HMSET %s %s %d", "A7_FTP_CONTROL","size", flag);

// // 	if (reply == NULL) {
// // 	 		printf("m4 run control init data HMGET redisCommand reply is NULL: %s\n", trdpThreadParam.redisConn->errstr);
// // 	        error = 2;
// // 			return error;
// // 	}
// // 	if (reply->type == REDIS_REPLY_ERROR) {
// // 		printf("m4 run control init data HMGET Command Error: %s\n", reply->str);
// // 		freeReplyObject(reply);
// // 		error = 3;
// // 		return error;
// // 	}

// // 	freeReplyObject(reply);

// // 	return 0;
// // }

// // int A7FtpControl(void)
// // {
// //     int error = 0;
// //     redisReply* reply;

// //     if(*trdpThreadParam.redisConnectOk == 0)
// //     {
// //         printf("redisConnectOk fails\n");
// //         error = 1;
// //         return error;
// //     }
// //     if (reply == NULL) {
// //         printf("M4RunState HMGET redisCommand reply is NULL: %s\n", trdpThreadParam.redisConn->errstr);
// //         error = 2;
// //         return error;
// //     }
// //     if (reply->type == REDIS_REPLY_ERROR) {
// //         printf("M4RunState HMGET Command Error: %s\n", reply->str);
// //         freeReplyObject(reply);
// //         error = 3;
// //         return error;
// //     }
// //     if(reply->elements >= 4)
// //     {
// //         *trdpThreadParam.upload = atoi(reply->element[0]->str);
// //         memcpy(trdpThreadParam.fileName, reply->element[1]->str,strlen(reply->element[1]->str));
// //         memcpy(trdpThreadParam.path, reply->element[2]->str,strlen(reply->element[2]->str));
// //         *trdpThreadParam.size = atoi(reply->element[0]->str);
// //         // printf("Current Node: %d\n", *trdpThreadParam.upload);
// //         // printf("Current File: %s\n", trdpThreadParam.fileName);


// // 	printf("redis ok\n");
// //     }
// //     else{
// //         printf("M4RunState HMGET Command error-elements number wrong,elements: %d\n", reply->elements);
// //     }

// // 	freeReplyObject(reply);
// // 	return 0;
// // }