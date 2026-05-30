/**
 * @file kwt_can.h
 * @author liuguangyu@inovance.com
 * @brief CAN process header
 * @version 0.1
 * @date 2022-11-29
 * 
 */

#ifndef __KWT_CAN_H__
#define __KWT_CAN_H__

#include "comm_def.h"

#define CAN0_INF "can0"
#define CAN1_INF "can1"


typedef enum {
    CAN0_DEV = 0,
    CAN1_DEV,
    CAN_DEV_MAX,
} CAN_DEV_EN;

typedef struct {
    BOOL_X bUsed;
    UINT_X can_id;
    CHAR_X can_recv_data[20];
} KWT_CAN_RECV_ST;

/**
 * @brief CAN device send message
 * @param [in] can_dev      can device enum
 * @param [in] can_id       can identifier
 * @param [out] rx_buf      can send buffer
 * @return 0 if success, -1 if failed
 */
INT_X KWT_CAN_MsgSend(CAN_DEV_EN can_dev, UINT_X can_id, CHAR_X *tx_buf);

/**
 * @brief CAN device receive message
 * @param [in] can_dev          can device enum
 * @param [out] can_recv_msg    can receive message struct array(KWT_CAN_RECV_ST)
 * @return 0 if success, -1 if failed
 */
INT_X KWT_CAN_MsgRecv(CAN_DEV_EN can_dev, KWT_CAN_RECV_ST *can_recv_msg);

/**
 * @brief CAN device init
 * @param [in] can_inf    can device interface name
 * @param [in] can_id     can identifier 
 * @param [in] mask       can mask
 * @param [in] bitrate    can bitrate
 * @return 0 if success, -1 if failed
 */
INT_X KWT_CAN_canProcess_Init(const CHAR_X *can_inf, INT_X can_id, UINT_X mask, INT_X bitrate);

/**
 * @brief CAN device deinit
 * @return none
 */
VOID_X KWT_CAN_canProcess_DeInit();

#endif  /* __KWT_CAN_H__ */