/*
 * @Author: ljx
 * @Date: 2025-06-19 13:37:14
 * @LastEditors: ljx
 * @LastEditTime: 2025-06-19 13:39:50
 * @FilePath: \shenzhen_l16d2_phm_app\product\modules\kwt_phm\src\packet_codec.c
 * @Description: 
 * 
 * Copyright (c) 2025 by 10033607 , All Rights Reserved. 
 */
#include "wtd_protocol.h"

// 构造文件上传请求报文（协议1）
unsigned char* build_request_packet(uint16_t seq, const char *filename) {
    int data_len = 1 + 1 + 2 + 256; // 消息类型+子系统+标识+文件名
    int total_len = 19 + data_len + 2; // 固定头(18字节)+数据+CRC
    
    unsigned char *packet = malloc(total_len);
    if (!packet) return NULL;
    
    // 固定头
    packet[0] = HEADER1;
    packet[1] = HEADER2;
    packet[2] = PROTOCOL_X;
    packet[3] = PROTOCOL_Y;
    // 帧号（大端）
    packet[4] = (seq >> 8) & 0xFF;
    packet[5] = seq & 0xFF;
    // 车号（假设0，实际需配置）
    packet[6] = 0;
    // 目标主机ID（假设最后一位100，实际需解析IP）
    packet[7] = 100;
    // 源端口（保留0）
    packet[8] = 0;
    packet[9] = 0;
    // 源系统代号
    packet[10] = SUBSYS_CODE_TCU;
    // 数据长度（大端）
    packet[12] = (data_len >> 8) & 0xFF;
    packet[13] = data_len & 0xFF;
    
    // 数据内容
    int pos = 19;
    packet[pos++] = MSG_TYPE_REQUEST;
    packet[pos++] = SUBSYS_CODE_TCU;
    // 标识（大端）
    packet[pos++] = (seq >> 8) & 0xFF;
    packet[pos++] = seq & 0xFF;
    // 文件名（256字节，不足补0）
    strncpy((char*)&packet[pos], filename, 256);
    pos += 256;
    
    // 计算CRC（前total_len-2字节）
    unsigned short crc = crc16_ccitt(packet, total_len - 2);
    packet[pos++] = (crc >> 8) & 0xFF;
    packet[pos++] = crc & 0xFF;
    
    return packet;
}

// 解析FTP应答报文（协议2）
int parse_ftp_params(unsigned char *data, int data_len, ftp_params_t *params) {
    if (data[0] != MSG_TYPE_ACK) return -1;
    if (data[1] != SUBSYS_CODE_TCU) return -1; // 验证子系统代号
    
    uint16_t seq = (data[2] << 8) | data[3];
    char ftp_str[128] = {0};
    memcpy(ftp_str, &data[5], 128); // 提取FTP信息字符串
    
    // 解析ftp://username:pass@ip:port/dir格式
    sscanf(ftp_str, "ftp://%[^:]:%[^@]@%[^/]/%s", 
           params->username, params->password, params->server_ip, params->directory);
    return 0;
}