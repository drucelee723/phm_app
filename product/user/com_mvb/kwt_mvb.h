#ifndef KWT_MVB_H
#define KWT_MVB_H

#include "comm_def.h"

#define MVBDATAMAXNUM 16
#define MVB_PORTNUM_MAX 64
#define MUE_PD_PORT_SIZE_MAX 16

void KWT_MVB_MsgRecv( UINT16_X port_address, UINT16_X* p_port_data);
void KWT_MVB_MsgSend( UINT16_X port_address, UINT16_X* p_port_data);
void KWT_MVB_Init(void);
void KWT_MVB_DeInit(void);

typedef struct 
{
    UINT16_X send_port_addr;
    UINT16_X recv_port_addr;
    UINT16_X mvb_usr_data[MVBDATAMAXNUM];
}MVB_USR;

extern MVB_USR mvb_usr_d;

extern U16 pd_port_data_put[MUE_PD_PORT_SIZE_MAX];
extern U16 pd_port_data_get[MUE_PD_PORT_SIZE_MAX];

#endif
