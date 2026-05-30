/**
 * @file kwt_canopen.c
 * @author liuguangyu@inovance.com
 * @brief Canopen messages send/recv
 * @version 0.1
 * @date 2023-01-10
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

#include "kwt_base.h"
#include "kwt_log.h"
#include "comm_error_code.h"
#include "comm_def.h"
#include "canfestival.h"
#include "CAN0SlaveOD.h"
#include "CAN1SlaveOD.h"

#define TAG "kwt_canopen"

#define CAN_NUM 2
#define BUF_SIZ (255)

const char *can_states[CAN_STATE_MAX] = {
	"ERROR-ACTIVE",
	"ERROR-WARNING",
	"ERROR-PASSIVE",
	"BUS-OFF",
	"STOPPED",
	"SLEEPING"
};

/*
s_BOARD SlaveBoard[CAN_NUM] = {
    {"0", "125K"},
    {"1", "125K"},
};
*/

typedef enum {
    CAN0_DEV = 0,
    CAN1_DEV,
    CAN_DEV_MAX,
} CAN_DEV_EN;

typedef struct {
    BOOL_X bUsed;
    OSI_MUTEX mutex;
    CAN_DEV_EN can_dev;
    s_BOARD board_cfg;
    CO_Data *co_slave_data;
} KWT_CANOPEN_ATTR_ST;

KWT_CANOPEN_ATTR_ST g_coSlaveAttr[CAN_NUM] = {
    {
        .bUsed = KWT_FALSE,
        .mutex = PTHREAD_MUTEX_INITIALIZER, 
        .board_cfg = {
            .busname = "0",
            .baudrate = "125000",
        },   
        .co_slave_data = &CAN0SlaveOD_Data,  
    },
    {
        .bUsed = KWT_FALSE,
        .mutex = PTHREAD_MUTEX_INITIALIZER, 
        .board_cfg = {
            .busname = "1",
            .baudrate = "125000",
        },
        .co_slave_data = &CAN1SlaveOD_Data,
    },
};

/* Callback function that check the read SDO demand */
void CheckReadSDO(CO_Data* d, UNS8 nodeid)
{
	UNS32 abortCode;
	UNS32 data=0;
	UNS32 size=64;

	if(getReadResultNetworkDict(CANOpenShellOD_Data, nodeid, &data, &size, &abortCode) != SDO_FINISHED)
		printf("\nResult : Failed in getting information for slave %2.2x, AbortCode :%4.4x \n", nodeid, abortCode);
	else
		printf("\nResult : %x\n", data);

	/* Finalize last SDO transfer with this node */
	closeSDOtransfer(CANOpenShellOD_Data, nodeid, SDO_CLIENT);
}

/* Read a slave node object dictionary entry */
void ReadDeviceEntry(char* sdo)
{
	int ret=0;
	int nodeid;
	int index;
	int subindex;
	int datatype = 0;

	ret = sscanf(sdo, "rsdo#%2x,%4x,%2x", &nodeid, &index, &subindex);
	if (ret == 3)
	{

		printf("##################################\n");
		printf("#### Read SDO                 ####\n");
		printf("##################################\n");
		printf("NodeId   : %2.2x\n", nodeid);
		printf("Index    : %4.4x\n", index);
		printf("SubIndex : %2.2x\n", subindex);

		readNetworkDictCallback(CANOpenShellOD_Data, (UNS8)nodeid, (UNS16)index, (UNS8)subindex, (UNS8)datatype, CheckReadSDO, 0);
	}
	else
		printf("Wrong command  : %s\n", sdo);
}

/* Callback function that check the write SDO demand */
void CheckWriteSDO(CO_Data* d, UNS8 nodeid)
{
	UNS32 abortCode;

	if(getWriteResultNetworkDict(CANOpenShellOD_Data, nodeid, &abortCode) != SDO_FINISHED)
		printf("\nResult : Failed in getting information for slave %2.2x, AbortCode :%4.4x \n", nodeid, abortCode);
	else
		printf("\nSend data OK\n");

	/* Finalize last SDO transfer with this node */
	closeSDOtransfer(CANOpenShellOD_Data, nodeid, SDO_CLIENT);
}

/* Write a slave node object dictionnary entry */
void WriteDeviceEntry(char* sdo)
{
	int ret=0;
	int nodeid;
	int index;
	int subindex;
	int size;
	int data;

	ret = sscanf(sdo, "wsdo#%2x,%4x,%2x,%2x,%x", &nodeid , &index, &subindex, &size, &data);
	if (ret == 5)
	{
		printf("##################################\n");
		printf("#### Write SDO                ####\n");
		printf("##################################\n");
		printf("NodeId   : %2.2x\n", nodeid);
		printf("Index    : %4.4x\n", index);
		printf("SubIndex : %2.2x\n", subindex);
		printf("Size     : %2.2x\n", size);
		printf("Data     : %x\n", data);

		writeNetworkDictCallBack(CANOpenShellOD_Data, nodeid, index, subindex, size, 0, &data, CheckWriteSDO, 0);
	}
	else
		printf("Wrong command  : %s\n", sdo);
}

/***************************  CALLBACK FUNCTIONS  *****************************************/
void CANOpenOD_initialisation(CO_Data* d)
{
	printf("Node_initialisation\n");
}

void CANOpenOD_preOperational(CO_Data* d)
{
	printf("Node_preOperational\n");
}

void CANOpenOD_operational(CO_Data* d)
{
	printf("Node_operational\n");
}

void CANOpenOD_stopped(CO_Data* d)
{
	printf("Node_stopped\n");
}

void CANOpenOD_post_sync(CO_Data* d)
{
	//printf("Master_post_sync\n");
}

void CANOpenOD_post_TPDO(CO_Data* d)
{
	//printf("Master_post_TPDO\n");
}

void CANOpenOD_post_SlaveBootup(CO_Data* d, UNS8 nodeid)
{
	printf("Slave %x boot up\n", nodeid);
}

void Init(CO_Data* d, UNS32 id)
{
    INT_X i;

	if(Board.baudrate)
	{
        for(i = 0; i < CAN_DEV_MAX; i++) {
		    /* Init node state*/
		    setState(g_coSlaveAttr[i].co_slave_data, Initialisation);
        }
	}
}

INT_X NodeInit(CAN_DEV_EN can_dev, INT_X NodeID)
{
    INT_X i = 0;

    /* Load can library */
    //LoadCanDriver(LibraryPath);
#if 0
    switch (can_dev)
    {
    case CAN0_DEV:
        g_coSlaveAttr[CAN0_DEV].co_slave_data = &CAN0SlaveOD_Data;
        /* Define CAN0 callbackg_coSlaveAttr functions */
        g_coSlaveAttr[CAN0_DEV].co_slave_data->initialisation = CANOpenOD_initialisation;
        g_coSlaveAttr[CAN0_DEV].co_slave_data->preOperational = CANOpenOD_preOperational;
        g_coSlaveAttr[CAN0_DEV].co_slave_data->operational = CANOpenOD_operational;
        g_coSlaveAttr[CAN0_DEV].co_slave_data->stopped = CANOpenOD_stopped;
        g_coSlaveAttr[CAN0_DEV].co_slave_data->post_sync = CANOpenOD_post_sync;
        g_coSlaveAttr[CAN0_DEV].co_slave_data->post_TPDO = CANOpenOD_post_TPDO;
        g_coSlaveAttr[CAN0_DEV].co_slave_data->post_SlaveBootup = CANOpenOD_post_SlaveBootup;

        /* Open the Peak CANOpen device */
        if (!canOpen(&g_coSlaveAttr[CAN0_DEV].board_cfg, g_coSlaveAttr[CAN0_DEV].co_slave_data))
            return INIT_ERR;

        /* Defining the node Id */
        setNodeId(g_coSlaveAttr[CAN0_DEV].co_slave_data, NodeID);
        /* Start Timer thread */
        // StartTimerLoop(&Init);
        g_coSlaveAttr[CAN0_DEV].bUsed = 1;
        break;

    case CAN1_DEV:
        g_coSlaveAttr[CAN1_DEV].co_slave_data = &CAN1SlaveOD_Data;
        /* Define CAN1 callback functions */
        g_coSlaveAttr[CAN1_DEV].co_slave_data->initialisation = CANOpenOD_initialisation;
        g_coSlaveAttr[CAN1_DEV].co_slave_data->preOperational = CANOpenOD_preOperational;
        g_coSlaveAttr[CAN1_DEV].co_slave_data->operational = CANOpenOD_operational;
        g_coSlaveAttr[CAN1_DEV].co_slave_data->stopped = CANOpenOD_stopped;
        g_coSlaveAttr[CAN1_DEV].co_slave_data->post_sync = CANOpenOD_post_sync;
        g_coSlaveAttr[CAN1_DEV].co_slave_data->post_TPDO = CANOpenOD_post_TPDO;
        g_coSlaveAttr[CAN1_DEV].co_slave_data->post_SlaveBootup = CANOpenOD_post_SlaveBootup;

        /* Open the Peak CANOpen device */
        if (!canOpen(&g_coSlaveAttr[CAN1_DEV].board_cfg, g_coSlaveAttr[CAN1_DEV].co_slave_data))
            return INIT_ERR;

        /* Defining the node Id */
        setNodeId(g_coSlaveAttr[CAN1_DEV].co_slave_data, NodeID);
        /* Start Timer thread */
        //StartTimerLoop(&Init);
        g_coSlaveAttr[CAN1_DEV].bUsed = 1;
        break;

   default:
        fprintf(stderr, "%s: CAN device does not support !\n", __func__);
        return KWT_ERR;
    }
#endif

    for (i = 0; i < CAN_DEV_MAX; i++) {
        /* Define CAN1 callback functions */
        g_coSlaveAttr[i].co_slave_data->initialisation = CANOpenOD_initialisation;
        g_coSlaveAttr[i].co_slave_data->preOperational = CANOpenOD_preOperational;
        g_coSlaveAttr[i].co_slave_data->operational = CANOpenOD_operational;
        g_coSlaveAttr[i].co_slave_data->stopped = CANOpenOD_stopped;
        g_coSlaveAttr[i].co_slave_data->post_sync = CANOpenOD_post_sync;
        g_coSlaveAttr[i].co_slave_data->post_TPDO = CANOpenOD_post_TPDO;
        g_coSlaveAttr[i].co_slave_data->post_SlaveBootup = CANOpenOD_post_SlaveBootup;

        /* Open the Peak CANOpen device */
        if (!canOpen(&g_coSlaveAttr[i].board_cfg, g_coSlaveAttr[i].co_slave_data))
            return INIT_ERR;

        /* Defining the node Id */
        setNodeId(g_coSlaveAttr[i].co_slave_data, NodeID);
        /* Start Timer thread */
        StartTimerLoop(&Init);
        g_coSlaveAttr[i].bUsed = 1;
    }

    return 0;
}

/**
 * @brief CAN device send message
 * @param [in] name         can device interface name 
 * @param [in] can_id       can identifier
 * @param [out] rx_buf      can send buffer
 * @return 0 success, else failure
 */
INT_X KWT_CANOPEN_MsgSend(const CHAR_X *name, const INT_X can_id, const CHAR_X *tx_buf)
{
    INT_X ret;

    
    
    return KWT_OK;
}

/**
 * @brief CAN device receive message
 * @param [in] name         can device interface name 
 * @param [in] can_id       can identifier
 * @param [out] rx_buf      can receive buffer
 * @return 0 success, else failure
 */
INT_X KWT_CANOPEN_MsgRecv(const CHAR_X *name, const INT_X can_id, CHAR_X *rx_buf)
{
    INT_X i, ret;
    INT_X n = 0;

    

    return KWT_OK;
}

/**
 * @brief Get bitrate option of CAN
 * @param [in] name     can device interface name
 * @return 0 success, else failure
 */
INT_X KWT_CAN_get_bitrate(const CHAR_X *name)
{
    

    return KWT_OK;
}

/**
 * @brief Set bitrate option of CAN
 * @param [in] name     can device interface name
 * @return 0 success, else failure
 */
INT_X KWT_CAN_set_bitrate(const CHAR_X *name)
{
    int ret;


    return KWT_OK;
}

/**
 * @brief CAN device stop
 * @param [in] name     can device interface name
 * @return INT_X 
 */
INT_X KWT_CANOPEN_Stop(const CHAR_X *name) 
{

}

/**
 * @brief CAN device restart
 * @param [in] name     can device interface name
 * @return 0 success, else failure
 */
INT_X KWT_CANOPEN_Restart(const CHAR_X *name)
{

}

/**
 * @brief CAN device start
 * @param [in] name     can device interface name
 * @return 0 success; else failure
 */
INT_X KWT_CANOPEN_Start(const CHAR_X *name)
{

}

/**
 * @brief CAN device node create
 * @param [in] can_intf     can device interface name
 * @param [in] cid          can identifier   
 * @return 0 success, else failure
 */
INT_X KWT_CANOPEN_Create(const CHAR_X *can_intf, const INT_X cid)
{

}

/**
 * @brief CAN device init
 * @param [in] can_interface    can device interface name
 * @param [in] can_id           can identifier 
 * @return 0 success, else failure
 */
INT_X KWT_CANOPEN_Init(const CHAR_X *can_interface, INT_X can_id)
{
    if (g_canAttr.bInit) {
        printf("%s has been initialized, exit !\n", __func__);
        return KWT_ERR;
    }

    Thread_Mutex_Create(&g_canAttr.mutex);



    g_canAttr.bInit = KWT_TRUE;
    
    return KWT_OK;
}

/**
 * @brief CAN device deinit
 * @return none
 */
VOID_X KWT_CAN_DeInit()
{
    int i;

    Thread_Mutex_Destroy(&g_canAttr.mutex);

    for (i = 0; i < CAN_NUM; i++)
        

    g_canAttr.bInit = KWT_FALSE;
}