/**
 * @file kwt_can.c
 * @author liuguangyu@inovance.com
 * @brief CAN SPI interface data read/write
 * @version 0.1
 * @date 2022-11-29
 */

#include <stdio.h>
#include <stdbool.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/socket.h>
#include <net/if.h>
#include <sys/time.h>
#include <time.h>
#include <pthread.h>
#include <limits.h>
#include <linux/can.h>
#include <linux/can/raw.h>
#include <linux/can/error.h>
#include <fcntl.h>

#include "kwt_base.h"
#include "kwt_log.h"
#include "comm_error_code.h"
#include "comm_def.h"
#include "libsocketcan.h"
#include "kwt_can.h"

#define TAG "kwt_can"

#define CAN_NUM 2
#define BUF_SIZ (255)
#define CAN_COM_NUM 100

#define CAN_FAMILY  PF_CAN
#define CAN_TYPE    SOCK_RAW
#define CAN_PROTO   CAN_RAW

static struct can_filter *filter = NULL;
static INT_X filter_count = 0;
static INT_X can0_init_cnt = 0;
static INT_X can1_init_cnt = 0;

const char *can_states[CAN_STATE_MAX] = {
	"ERROR-ACTIVE",
	"ERROR-WARNING",
	"ERROR-PASSIVE",
	"BUS-OFF",
	"STOPPED",
	"SLEEPING"
};

typedef struct {
    INT_X bitrate;
    INT_X sample_point;
    INT_X bittiming;
    const CHAR_X *ctrl_mode;
} CAN_CONFIG_ST;

typedef struct {
    const CHAR_X *can_intf;
    INT_X can_id;
    BOOL_X can_ext_en;
    BOOL_X can_rtr_en;
} CAN_MSG_PARAM_ST;

typedef struct {
    BOOL_X bInit;
    pthread_t threadId;
    OSI_MUTEX mutex;
    CAN_DEV_EN can_dev;
    INT_X can_fd[CAN_COM_NUM];
    CAN_MSG_PARAM_ST param[CAN_COM_NUM];
    CAN_CONFIG_ST config;
    KWT_CAN_RECV_ST can_recv[CAN_COM_NUM];
    struct can_frame cframe[CAN_COM_NUM];
} KWT_CAN_ATTR_ST;

KWT_CAN_ATTR_ST g_canAttr[CAN_NUM] = {
    {
        .bInit = KWT_FALSE,
        .mutex = PTHREAD_MUTEX_INITIALIZER,
        .can_dev = CAN0_DEV,
        .can_fd = {0},
        .param = {0},
        .config = {
            .bitrate = 250000,   /* 10000, 20000, 50000, 125000, 250000, 500000, 800000, 1000000*/
            .sample_point = 500, /* 0 ~ 999 */
        },
        .can_recv = {0},
        .cframe = {0},
    },
    {
        .bInit = KWT_FALSE,
        .mutex = PTHREAD_MUTEX_INITIALIZER,
        .can_dev = CAN1_DEV,
        .can_fd = {0},
        .param = {0},
        .config = {
            .bitrate = 250000,   /* 10000, 20000, 50000, 125000, 250000, 500000, 800000, 1000000*/
            .sample_point = 500, /* 0 ~ 999 */
        },
        .can_recv = {0},
        .cframe = {0},
    },
};

/**
 * @brief CAN device send message
 * @param [in] can_dev      can device enum
 * @param [in] can_id       can identifier
 * @param [out] rx_buf      can send buffer
 * @return 0 if success, -1 if failed
 */
INT_X KWT_CAN_MsgSend(CAN_DEV_EN can_dev, UINT_X can_id, CHAR_X *tx_buf)
{
    INT_X ret, i, j;
    // printf("kwt:%s[%d] id=%#x tx_buf=%s\n", __func__, __LINE__, can_id, tx_buf);
    if (can_dev == CAN0_DEV)
    {
        for (i = 0; i < CAN_COM_NUM; i++) {
            if ((g_canAttr[CAN0_DEV].param[i].can_id == can_id) && (g_canAttr[CAN0_DEV].can_recv[i].bUsed)) {
                can0_init_cnt = i;
                break;
            }
        }
        // printf("can0_fd[%d]=%d\n", i, g_canAttr[CAN0_DEV].can_fd[i]);
        // printf("kwt:%s[%d] cframe_size=%d(%d) can0_init_cnt=%d\n", __func__, __LINE__, 
        //         sizeof(g_canAttr[CAN0_DEV].cframe[can0_init_cnt]), 
        //         sizeof(struct can_frame),
        //         can0_init_cnt);

        //memset(&g_canAttr[CAN0_DEV].cframe, 0 , sizeof(g_canAttr[CAN0_DEV].cframe));
        g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_id = can_id;
        // if (strlen(tx_buf) < CAN_MAX_DLEN)
        //     g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_dlc = strlen(tx_buf);
        // else
        //     g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_dlc = CAN_MAX_DLEN;
        memcpy(g_canAttr[CAN0_DEV].cframe[can0_init_cnt].data, tx_buf, g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_dlc);

        if (g_canAttr[CAN0_DEV].param[can0_init_cnt].can_ext_en)
        {
            g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_id &= CAN_EFF_MASK;
            g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_id |= CAN_EFF_FLAG;
        }
        else
        {
            g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_id &= CAN_SFF_MASK;
        }

        if ((g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_id & CAN_ERR_FLAG) >> 29 == 1)
        {
            g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_id &= CAN_ERR_MASK;
        }

        if (g_canAttr[CAN0_DEV].param[can0_init_cnt].can_rtr_en)
            g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_id |= CAN_RTR_FLAG;

        //  printf("kwt:%s[%d] can0_fd=%d\n", __func__, __LINE__, g_canAttr[CAN0_DEV].can_fd[can0_init_cnt]);
        //  printf("kwt:%s[%d] cf.id=%#x can0.cframe[%d].wdata=%s dlc=%d\n", __func__, __LINE__, 
                // g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_id, 
                // can0_init_cnt,
                // g_canAttr[CAN0_DEV].cframe[can0_init_cnt].data, 
                // g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_dlc);
        ret = write(g_canAttr[CAN0_DEV].can_fd[can0_init_cnt], &g_canAttr[CAN0_DEV].cframe[can0_init_cnt], 
                    sizeof(g_canAttr[CAN0_DEV].cframe[can0_init_cnt]));
        if (ret < 0)
        {
            // fprintf(stderr, "%s: failed to send %d size\n", CAN0_INF, ret);
            return KWT_ERR;
        }
    }
    else if (can_dev == CAN1_DEV)
    {
        for (j = 0; j < CAN_COM_NUM; j++) {
            if ((g_canAttr[CAN1_DEV].param[j].can_id == can_id) && (g_canAttr[CAN1_DEV].can_recv[j].bUsed)) {
                can1_init_cnt = j;
                break;
            }
        }
        // memset(&g_canAttr[CAN1_DEV].cframe, 0 , sizeof(g_canAttr[CAN0_DEV].cframe));
        g_canAttr[CAN1_DEV].cframe[can1_init_cnt].can_id = can_id;
        // if (strlen(tx_buf) < CAN_MAX_DLEN)
        //     g_canAttr[CAN1_DEV].cframe[can1_init_cnt].can_dlc = strlen(tx_buf);
        // else
        //     g_canAttr[CAN1_DEV].cframe[can1_init_cnt].can_dlc = CAN_MAX_DLEN;
        memcpy(g_canAttr[CAN1_DEV].cframe[can1_init_cnt].data, tx_buf, sizeof(g_canAttr[CAN1_DEV].cframe[can1_init_cnt].data));

        if (g_canAttr[CAN1_DEV].param[can1_init_cnt].can_ext_en)
        {
            g_canAttr[CAN1_DEV].cframe[can1_init_cnt].can_id &= CAN_EFF_MASK;
            g_canAttr[CAN1_DEV].cframe[can1_init_cnt].can_id |= CAN_EFF_FLAG;
        }
        else
        {
            g_canAttr[CAN1_DEV].cframe[can1_init_cnt].can_id &= CAN_SFF_MASK;
        }

        if ((g_canAttr[CAN1_DEV].cframe[can1_init_cnt].can_id & CAN_ERR_FLAG) >> 29 == 1)
        {
            g_canAttr[CAN1_DEV].cframe[can1_init_cnt].can_id &= CAN_ERR_MASK;
        }

        if (g_canAttr[CAN1_DEV].param[can1_init_cnt].can_rtr_en)
            g_canAttr[CAN1_DEV].cframe[can1_init_cnt].can_id |= CAN_RTR_FLAG;
            
        // printf("kwt:%s[%d] can1_fd=%d\n", __func__, __LINE__, g_canAttr[CAN1_DEV].can_fd[can1_init_cnt]);
        // printf("kwt:%s[%d] cf.id=%#x can1.cframe[%d].wdata=%s\n", __func__, __LINE__, 
        //         g_canAttr[CAN1_DEV].cframe[can1_init_cnt].can_id, can1_init_cnt,    
        //         g_canAttr[CAN1_DEV].cframe[can1_init_cnt].data);
        ret = write(g_canAttr[CAN1_DEV].can_fd[can1_init_cnt], &g_canAttr[CAN1_DEV].cframe[can1_init_cnt], 
                    sizeof(g_canAttr[CAN1_DEV].cframe[can1_init_cnt]));
        if (ret < 0)
        {
            // fprintf(stderr, "%s: failed to send %d size\n", CAN1_INF, ret);
            return KWT_ERR;
        }        
    }

    return ret;
}

/**
 * @brief CAN device receive message
 * @param [in] can_dev          can device enum
 * @param [out] can_recv_msg    can receive message struct array(KWT_CAN_RECV_ST)
 * @return 0 if success, -1 if failed
 */
INT_X KWT_CAN_MsgRecv(CAN_DEV_EN can_dev, KWT_CAN_RECV_ST *can_recv_msg)
{
    INT_X ret, i = 0, j = 0;
    // KWT_CAN_RECV_ST can0_buf[CAN_COM_NUM] = {0};
    // KWT_CAN_RECV_ST can1_buf[CAN_COM_NUM] = {0};

    if (can_recv_msg == NULL) {
        fprintf(stderr, "%s[%d]: failed to get KWT_CAN_RECV_ST pointer\n", __func__, __LINE__);
        return KWT_ERR;
    }

    //memset(can_recv_msg, 0, sizeof(KWT_CAN_RECV_ST));
    if (can_dev == CAN0_DEV)
    {

        while (g_canAttr[CAN0_DEV].can_recv[i].bUsed == KWT_TRUE) // ensure to use the suitable can0_fd index
        {
            ret = read(g_canAttr[CAN0_DEV].can_fd[i], &g_canAttr[CAN0_DEV].cframe[i],
                       sizeof(g_canAttr[CAN0_DEV].cframe[i]));
            // printf("kwt:%s[%d] i=%d cf.id=%#x can0.cframe[%d].rdata=%s can0.cframe.dlc=%d\n", __func__, __LINE__,
            //        i,
            //        g_canAttr[CAN0_DEV].cframe[i].can_id,
            //        i,
            //        g_canAttr[CAN0_DEV].cframe[i].data,
            //        g_canAttr[CAN0_DEV].cframe[i].can_dlc);

            if (ret < 0)
            {
                // fprintf(stderr, "%s[%d]: failed to recv %d size\n", CAN0_INF, i, ret);
                return KWT_ERR;
            }
            else
            {
                // printf("%s[%d]: can0_fdIdx[%d] can_id=%#x\n", __func__, __LINE__, i, g_canAttr[CAN0_DEV].cframe[i].can_id);
                if ((g_canAttr[CAN0_DEV].cframe[i].can_id) == g_canAttr[CAN0_DEV].param[i].can_id)
                {
                    if (g_canAttr[CAN0_DEV].cframe[i].can_id & CAN_EFF_FLAG)
                        //*can_id = g_canAttr[CAN0_DEV].cframe[i].can_id & CAN_EFF_MASK;
                        // can0_buf[i].can_id = g_canAttr[CAN0_DEV].cframe[i].can_id & CAN_EFF_MASK;
                        g_canAttr[CAN0_DEV].can_recv[i].can_id = g_canAttr[CAN0_DEV].cframe[i].can_id & CAN_EFF_MASK;
                    else
                        //*can_id = g_canAttr[CAN0_DEV].cframe[i].can_id & CAN_SFF_MASK;
                        // can0_buf[i].can_id = g_canAttr[CAN0_DEV].cframe[i].can_id & CAN_SFF_MASK;
                        g_canAttr[CAN0_DEV].can_recv[i].can_id = g_canAttr[CAN0_DEV].cframe[i].can_id & CAN_SFF_MASK;

                    if (g_canAttr[CAN0_DEV].cframe[i].can_id & CAN_RTR_FLAG)
                        // strcpy(rx_buf, "remote request");
                        // strcpy(can0_buf[i].can_recv_data, "remote request");
                        strcpy(g_canAttr[CAN0_DEV].can_recv[i].can_recv_data, "remote request");
                    else
                    {
                        // memcpy(rx_buf, g_canAttr[CAN0_DEV].cframe[i].data, g_canAttr[CAN0_DEV].cframe[i].can_dlc);
                        // fprintf(stdout, "%s[%d]: %s\n", __func__, __LINE__, rx_buf);
                        // memcpy(can0_buf[i].can_recv_data, g_canAttr[CAN0_DEV].cframe[i].data, g_canAttr[CAN0_DEV].cframe[i].can_dlc);
                        memcpy(g_canAttr[CAN0_DEV].can_recv[i].can_recv_data, g_canAttr[CAN0_DEV].cframe[i].data, g_canAttr[CAN0_DEV].cframe[i].can_dlc);
                        memset(g_canAttr[CAN0_DEV].cframe[i].data, 0 , g_canAttr[CAN0_DEV].cframe[i].can_dlc);
                    }
                    can_recv_msg[i].bUsed = g_canAttr[CAN0_DEV].can_recv[i].bUsed;
                    can_recv_msg[i].can_id = g_canAttr[CAN0_DEV].can_recv[i].can_id;
                    memcpy(can_recv_msg[i].can_recv_data, g_canAttr[CAN0_DEV].can_recv[i].can_recv_data, g_canAttr[CAN0_DEV].cframe[i].can_dlc);
                    // memcpy(&can_recv_msg[i], &can0_buf[i], sizeof(can0_buf[i]));

                    // printf("%s[%d]: can_recv_msg[%d].can_id=%#x can_recv_msg[%d].can_recv_data=%s\n", __func__, __LINE__,
                    //        i, can_recv_msg[i].can_id,
                    //        i, can_recv_msg[i].can_recv_data);
                }
            }
            i++;
        }
    }
    else if (can_dev == CAN1_DEV)
    {
        while (g_canAttr[CAN1_DEV].can_recv[j].bUsed == KWT_TRUE)
        {
            ret = read(g_canAttr[CAN1_DEV].can_fd[j], &g_canAttr[CAN1_DEV].cframe[j],
                       sizeof(g_canAttr[CAN1_DEV].cframe[j]));
            if (ret < 0)
            {
                // fprintf(stderr, "%s[index%d]: failed to recv %d size\n", CAN1_INF, i, ret);
                return KWT_ERR;
            }
            else
            {
                if (g_canAttr[CAN1_DEV].cframe[j].can_id == g_canAttr[CAN1_DEV].param[j].can_id)
                {
                    if (g_canAttr[CAN1_DEV].cframe[j].can_id & CAN_EFF_FLAG)
                        g_canAttr[CAN1_DEV].can_recv[j].can_id = g_canAttr[CAN1_DEV].cframe[j].can_id & CAN_EFF_MASK;
                    else
                        g_canAttr[CAN1_DEV].can_recv[j].can_id = g_canAttr[CAN1_DEV].cframe[j].can_id & CAN_SFF_MASK;

                    if (g_canAttr[CAN1_DEV].cframe[j].can_id & CAN_RTR_FLAG)
                        strcpy(g_canAttr[CAN1_DEV].can_recv[j].can_recv_data, "remote request");
                    else
                    {
                        // memcpy(rx_buf, g_canAttr[CAN1_DEV].cframe[j].data, g_canAttr[CAN1_DEV].cframe[j].can_dlc);
                        // fprintf(stdout, "%s[%d]: %s\n", __func__, __LINE__, rx_buf);
                        memcpy(g_canAttr[CAN1_DEV].can_recv[j].can_recv_data, g_canAttr[CAN1_DEV].cframe[j].data, g_canAttr[CAN1_DEV].cframe[j].can_dlc);
                        memset(g_canAttr[CAN1_DEV].cframe[j].data, 0, sizeof(g_canAttr[CAN1_DEV].cframe[j].can_dlc));
                        //  break;
                    }
                    can_recv_msg[j].bUsed = g_canAttr[CAN1_DEV].can_recv[j].bUsed;
                    can_recv_msg[j].can_id = g_canAttr[CAN1_DEV].can_recv[j].can_id;
                    memcpy(can_recv_msg[j].can_recv_data, g_canAttr[CAN1_DEV].can_recv[j].can_recv_data, g_canAttr[CAN1_DEV].cframe[j].can_dlc);
                }
            }
            j++;
        }
    }

    return KWT_OK;
}

/**
 * @brief Get samplepoint option of CAN
 * @param [in] name     can device interface name
 * @return 0 success, else failure
 */
static INT_X KWT_CAN_get_samplepoint(const CHAR_X *name)
{
    struct can_bittiming bt;

    memset(&bt, 0, sizeof(struct can_bittiming));
    if (g_canAttr[CAN0_DEV].can_dev == CAN0_DEV)
    {
        if (can_get_bittiming(name, &bt) < 0)
        {
            fprintf(stderr, "%s: failed to get sample-point\n", name);
            return KWT_ERR;
        }
        else
            fprintf(stdout, "%s sample-point: %0.3f\n",
                    name, (float)((float)bt.sample_point / 1000));
    }
    else if (g_canAttr[CAN1_DEV].can_dev == CAN1_DEV)
    {
        if (can_get_bittiming(name, &bt) < 0)
        {
            fprintf(stderr, "%s: failed to get sample-point\n", name);
            return KWT_ERR;
        }
        else
            fprintf(stdout, "%s sample-point: %0.3f\n",
                    name, (float)((float)bt.sample_point / 1000));
    }

    return KWT_OK;
}

/**
 * @brief Set bitrate and samplepoint options of CAN
 * @param [in] name     can device interface name
 * @return 0 success, else failure
 */
static INT_X KWT_CAN_set_bitrate_samplepoint(const CHAR_X *name)
{
    int ret;

    if (g_canAttr[CAN0_DEV].can_dev== CAN0_DEV)
    {
        ret = can_set_bitrate_samplepoint(name, g_canAttr[CAN0_DEV].config.bitrate, g_canAttr[CAN0_DEV].config.sample_point);
        if (ret < 0)
        {
            fprintf(stderr, "%s: failed to set bitrate and samplepoint\n", name);
            return KWT_ERR;
        }
    }
    else if (g_canAttr[CAN1_DEV].can_dev == CAN1_DEV)
    {
        ret = can_set_bitrate_samplepoint(name, g_canAttr[CAN1_DEV].config.bitrate, g_canAttr[CAN1_DEV].config.sample_point);
        if (ret < 0)
        {
            fprintf(stderr, "%s: failed to set bitrate and samplepoint\n", name);
            return KWT_ERR;
        }
    }

    return KWT_OK;
}

/**
 * @brief Get bitrate option of CAN
 * @param [in] name     can device interface name
 * @return 0 if success, -1 if failed
 */
static INT_X KWT_CAN_get_bitrate(const CHAR_X *name)
{
    struct can_bittiming bt;

    memset(&bt, 0, sizeof(struct can_bittiming));
    if (g_canAttr[CAN0_DEV].can_dev == CAN0_DEV)
    {
        if (can_get_bittiming(name, &bt) < 0)
        {
            fprintf(stderr, "%s: failed to get bitrate\n", name);
            return KWT_ERR;
        }
        else
            fprintf(stdout, "%s bitrate: %u\n", name, bt.bitrate);
    }
    else if (g_canAttr[CAN1_DEV].can_dev == CAN1_DEV)
    {
        if (can_get_bittiming(name, &bt) < 0)
        {
            fprintf(stderr, "%s: failed to get bitrate\n", name);
            return KWT_ERR;
        }
        else
            fprintf(stdout, "%s bitrate: %u\n", name, bt.bitrate);
    }

    return KWT_OK;
}

/**
 * @brief Set bitrate option of CAN
 * @param [in] can_dev  can device enum
 * @param [in] bitrate  can bitrate value
 * @return 0 success, else failure
 */
static INT_X KWT_CAN_set_bitrate(CAN_DEV_EN can_dev, INT_X bitrate)
{
    int ret;

    if (can_dev == CAN0_DEV)
    {
        g_canAttr[CAN0_DEV].config.bitrate = bitrate;
        ret = can_set_bitrate(CAN0_INF, g_canAttr[CAN0_DEV].config.bitrate);
        if (ret < 0)
        {
            fprintf(stderr, "%s: failed to set bitrate\n", CAN0_INF);
            return KWT_ERR;
        }
    }
    else if (can_dev == CAN1_DEV)
    {
        g_canAttr[CAN1_DEV].config.bitrate = bitrate;
        ret = can_set_bitrate(CAN1_INF, g_canAttr[CAN1_DEV].config.bitrate);
        if (ret < 0)
        {
            fprintf(stderr, "%s: failed to set bitrate\n", CAN1_INF);
            return KWT_ERR;
        } 
    }

    return KWT_OK;
}

/**
 * @brief Get can device state 
 * @param [in] name     can device interface name
 * @return 0 success, else failure
 */
static INT_X can_show_state(const CHAR_X *name)
{
    int state;

    if (can_get_state(name, &state) < 0) {
        fprintf(stderr, "%s: failed to get state\n", name);
        return KWT_ERR;
    }

    if (state >=0 && state < CAN_STATE_MAX)
        fprintf(stdout, "%s: state: %s\n", name, can_states[state]);
    else
        fprintf(stdout, "%s: unknown state\n", name);

    return KWT_OK;
}

/**
 * @brief CAN device stop
 * @param [in] name     can device interface
 * @return INT_X 
 */
static INT_X KWT_CAN_Stop(const CHAR_X *name) 
{
    int ret;

    ret = can_do_stop(name);
    if (ret < 0) {
        fprintf(stderr, "%s: failed to stop\n", name);
        return KWT_ERR;
    } else {
        can_show_state(name);
    }

    return KWT_OK;
}

/**
 * @brief CAN device restart
 * @param [in] name     can device interface
 * @return 0 if success, -1 if failed
 */
static INT_X KWT_CAN_Restart(const CHAR_X *name)
{
    int ret;

    ret = can_do_restart(name);
    if (ret < 0) {
        fprintf(stderr, "%s: failed to resart\n", name);
        return KWT_ERR;
    }
    else
        fprintf(stdout, "%s restarted\n", name);

    return KWT_OK;
}

/**
 * @brief CAN device start
 * @param [in] name     can device interface
 * @return 0 success; else failure
 */
static INT_X KWT_CAN_Start(const CHAR_X *name)
{
    int ret;

    ret = can_do_start(name);
    if (ret < 0) {
        fprintf(stderr, "%s: failed to start\n", name);
        return KWT_ERR;
    } else {
        can_show_state(name);
    }

    return KWT_OK;
}

static INT_X KWT_CAN_Add_Filter(UINT_X id, UINT_X mask)
{
    if (g_canAttr[CAN0_DEV].can_dev == CAN0_DEV)
    {
        filter = realloc(filter, sizeof(struct can_filter) * (filter_count + 1));
        if (!filter)
            return KWT_ERR;

        filter[filter_count].can_id = id;
        filter[filter_count].can_mask = mask;
        filter_count++;

        fprintf(stdout, "id: 0x%08x mask: 0x%08x\n", id, mask);
    }
    else if (g_canAttr[CAN1_DEV].can_dev == CAN1_DEV)
    {
        filter = realloc(filter, sizeof(struct can_filter) * (filter_count + 1));
        if (!filter)
            return KWT_ERR;

        filter[filter_count].can_id = id;
        filter[filter_count].can_mask = mask;
        filter_count++;

        fprintf(stdout, "id: 0x%08x mask: 0x%08x\n", id, mask);
    }
    return KWT_OK;
}

/**
 * @brief CAN device node create
 * @param [in] can_inf     can device interface
 * @param [in] cid         can identifier 
 * @param [in] mask        can mask
 * @return 0 if success, -1 if failed
 */
static INT_X KWT_CAN_Create(const CHAR_X *can_inf, const INT_X cid, const UINT_X mask)
{
    struct ifreq ifr;
    struct sockaddr_can addr;
    INT_X ret;

    if (!strncasecmp(can_inf, CAN0_INF, sizeof(CAN0_INF)))      //CAN0
    {
        Thread_Mutex_Lock(&g_canAttr[CAN0_DEV].mutex);

        //memset(&ifr, 0, sizeof(struct ifreq));
        //memset(&addr, 0, sizeof(struct sockaddr_can));
        g_canAttr[CAN0_DEV].can_fd[can0_init_cnt] = socket(CAN_FAMILY, CAN_TYPE, CAN_PROTO);
        if (g_canAttr[CAN0_DEV].can_fd[can0_init_cnt] < 0)
        {
            fprintf(stderr, "Failed to create CAN0 socket\n");
            return KWT_ERR;
        }
        
        // fprintf(stdout, "can0_fd=%d\n", g_canAttr[CAN0_DEV].can_fd[can0_init_cnt]);
        fcntl(g_canAttr[CAN0_DEV].can_fd[can0_init_cnt], F_SETFL, O_NONBLOCK);
        addr.can_family = CAN_FAMILY;

        g_canAttr[CAN0_DEV].can_dev = CAN0_DEV;
        g_canAttr[CAN0_DEV].param[can0_init_cnt].can_intf = CAN0_INF;
        strncpy(ifr.ifr_name, can_inf, sizeof(ifr.ifr_name));

        g_canAttr[CAN0_DEV].param[can0_init_cnt].can_id = cid;           /* CAN Identifier (default = 1) */
        g_canAttr[CAN0_DEV].param[can0_init_cnt].can_ext_en = KWT_TRUE; /* send extended frame (default = 0) */
        g_canAttr[CAN0_DEV].param[can0_init_cnt].can_rtr_en = KWT_FALSE; /* remote transmition request (default = 0) */
        g_canAttr[CAN0_DEV].cframe[can0_init_cnt].can_dlc = CAN_MAX_DLC; /* can data length(default = 8) */
        KWT_CAN_Add_Filter(cid, mask);
        ret = ioctl(g_canAttr[CAN0_DEV].can_fd[can0_init_cnt], SIOCGIFINDEX, &ifr);
        if (ret < 0)
        {
            fprintf(stderr, "%s: failed to get interface\n", g_canAttr[CAN0_DEV].param[can0_init_cnt].can_intf);
            return KWT_ERR;
        }

        addr.can_ifindex = ifr.ifr_ifindex;

        ret = bind(g_canAttr[CAN0_DEV].can_fd[can0_init_cnt], (struct sockaddr *)&addr, sizeof(addr));
        if (ret < 0)
        {
            fprintf(stderr, "%s: failed to bind interface\n", g_canAttr[CAN0_DEV].param[can0_init_cnt].can_intf);
            return KWT_ERR;
        }

        if (filter) {
            if (setsockopt(g_canAttr[CAN0_DEV].can_fd[can0_init_cnt], SOL_CAN_RAW, CAN_RAW_FILTER, filter,
                        filter_count * sizeof(struct can_filter)) !=0 ) {
                fprintf("%s: setsockopt failed\n", g_canAttr[CAN0_DEV].param[can0_init_cnt].can_intf);
                return KWT_ERR;
            }
        }
        g_canAttr[CAN0_DEV].can_recv[can0_init_cnt].bUsed = KWT_TRUE;
        printf("kwt:%s[%d] can0_fd=%d\n", __func__, __LINE__, g_canAttr[CAN0_DEV].can_fd[can0_init_cnt]);
        Thread_Mutex_UnLock(&g_canAttr[CAN0_DEV].mutex);
    }
    else if (!strncasecmp(can_inf, CAN1_INF, sizeof(CAN1_INF)))     //CAN1
    {
        Thread_Mutex_Lock(&g_canAttr[CAN1_DEV].mutex);

        //memset(&ifr, 0, sizeof(struct ifreq));
        //memset(&addr, 0, sizeof(struct sockaddr_can));
        g_canAttr[CAN1_DEV].can_fd[can1_init_cnt] = socket(CAN_FAMILY, CAN_TYPE, CAN_PROTO);
        if (g_canAttr[CAN1_DEV].can_fd[can1_init_cnt] < 0)
        {
            fprintf(stderr, "Failed to create CAN1 socket\n");
            return KWT_ERR;
        }
        
        fcntl(g_canAttr[CAN1_DEV].can_fd[can1_init_cnt], F_SETFL, O_NONBLOCK);
        addr.can_family = CAN_FAMILY;

        g_canAttr[CAN1_DEV].can_dev = CAN1_DEV;
        g_canAttr[CAN1_DEV].param[can1_init_cnt].can_intf = CAN1_INF;
        strncpy(ifr.ifr_name, can_inf, sizeof(ifr.ifr_name));

        g_canAttr[CAN1_DEV].param[can1_init_cnt].can_id = cid;           /* CAN Identifier (default = 1) */
        g_canAttr[CAN1_DEV].param[can1_init_cnt].can_ext_en = KWT_TRUE; /* send extended frame (default = 0) */
        g_canAttr[CAN1_DEV].param[can1_init_cnt].can_rtr_en = KWT_FALSE; /* remote transmition request (default = 0) */
        g_canAttr[CAN1_DEV].cframe[can1_init_cnt].can_dlc = CAN_MAX_DLC; /* can data length (default = 8) */
        KWT_CAN_Add_Filter(cid, mask);
        ret = ioctl(g_canAttr[CAN1_DEV].can_fd[can1_init_cnt], SIOCGIFINDEX, &ifr);
        if (ret < 0)
        {
            fprintf(stderr, "%s: failed to get interface\n", g_canAttr[CAN1_DEV].param[can1_init_cnt].can_intf);
            return KWT_ERR;
        }

        addr.can_ifindex = ifr.ifr_ifindex;

        ret = bind(g_canAttr[CAN1_DEV].can_fd[can1_init_cnt], (struct sockaddr *)&addr, sizeof(addr));
        if (ret < 0)
        {
            fprintf(stderr, "%s: failed to bind interface\n", g_canAttr[CAN1_DEV].param[can1_init_cnt].can_intf);
            return KWT_ERR;
        }

        if (filter) {
            if (setsockopt(g_canAttr[CAN1_DEV].can_fd[can1_init_cnt], SOL_CAN_RAW, CAN_RAW_FILTER, filter,
                        filter_count * sizeof(struct can_filter)) !=0 ) {
                fprintf("%s: setsockopt failed\n", g_canAttr[CAN1_DEV].param[can1_init_cnt].can_intf);
                return KWT_ERR;
            }
        }
        g_canAttr[CAN1_DEV].can_recv[can1_init_cnt].bUsed = KWT_TRUE;
        printf("kwt:%s[%d] can1_fd=%d\n", __func__, __LINE__, g_canAttr[CAN1_DEV].can_fd[can1_init_cnt]);
        Thread_Mutex_UnLock(&g_canAttr[CAN1_DEV].mutex);
    }
    else 
    {
        fprintf(stderr, "%s[%d]: Failed to select the CAN inf(%s)\n", __func__, __LINE__, can_inf);
        return KWT_ERR;
    }

    return KWT_OK;
}

/**
 * @brief CAN device init
 * @param [in] can_inf    can device interface name
 * @param [in] can_id     can identifier 
 * @param [in] mask       can mask
 * @param [in] bitrate    can bitrate
 * @return 0 if success, -1 if failed
 */
INT_X KWT_CAN_canProcess_Init(const CHAR_X *can_inf, INT_X can_id, UINT_X mask, INT_X bitrate)
{
    if (!strncasecmp(can_inf, CAN0_INF, sizeof(CAN0_INF)))      //CAN0
    {
        if (g_canAttr[CAN0_DEV].bInit)
        {
            // printf("%s has been initialized, exit !\n", __func__);
            // return KWT_ERR;
            can0_init_cnt++;
        }

        if (can0_init_cnt == 0) {
            KWT_CAN_Stop(can_inf);
            KWT_CAN_set_bitrate(CAN0_DEV, bitrate);
            KWT_CAN_get_bitrate(can_inf);
            KWT_CAN_Start(can_inf);
        }
        KWT_CAN_Create(can_inf, can_id, mask);
        
        Thread_Mutex_Create(&g_canAttr[CAN0_DEV].mutex);
        g_canAttr[CAN0_DEV].bInit = KWT_TRUE;
    }
    else if (!strncasecmp(can_inf, CAN1_INF, sizeof(CAN1_INF)))     //CAN1
    {
        if (g_canAttr[CAN1_DEV].bInit)
        {
            // printf("%s has been initialized, exit !\n", __func__);
            // return KWT_ERR;
            can1_init_cnt++;
        }

        if (can1_init_cnt == 0) {
            KWT_CAN_Stop(can_inf);
            KWT_CAN_set_bitrate(CAN1_DEV, bitrate);
            KWT_CAN_get_bitrate(can_inf);
            KWT_CAN_Start(can_inf);
        }
        KWT_CAN_Create(can_inf, can_id, mask);

        Thread_Mutex_Create(&g_canAttr[CAN1_DEV].mutex);
        g_canAttr[CAN1_DEV].bInit = KWT_TRUE;
    }

    return KWT_OK;
}

/**
 * @brief CAN device deinit
 * @return none
 */
VOID_X KWT_CAN_canProcess_DeInit()
{
    int i, j;

    for (i = 0; i < CAN_NUM; i++)
    {
        Thread_Mutex_Destroy(&g_canAttr[i].mutex);
        g_canAttr[i].bInit = KWT_FALSE;
        for (j = 0; j <= CAN_COM_NUM; j++) {
            if (g_canAttr[i].can_fd[j])
                close(g_canAttr[i].can_fd[j]);
            else
                break;
        }            
    }
}