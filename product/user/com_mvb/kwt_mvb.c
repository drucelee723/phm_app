#include <sys/prctl.h>
#include "../../third_party/tcn_drv/mue_sv.h"
#include "../../third_party/tcn_drv/mue_acc.h"
#include "../../third_party/tcn_drv/mue_pd.h"
#include "../../third_party/tcn_drv/tcn_bls.h"
#include "vcu_app_inf.h"
#include "kwt_base.h"
#include "mvb_cfg.h"
#include "kwt_mvb.h"
#include "mvb_cfg_dis.h"

extern STRUCT_PD_BUF   stPDBuf[MAX_PD_NUM];
extern STRUCT_PD_ATTR	stPDAttr[MAX_PD_NUM];
extern U16 mvb_state;
U16 pd_port_data_put[MUE_PD_PORT_SIZE_MAX];
U16 pd_port_data_get[MUE_PD_PORT_SIZE_MAX];
MVB_USR mvb_usr_d;


void KWT_MVB_MsgRecv(UINT16_X port_address, UINT16_X* p_port_data)
{
    UINT8_X port_size;
    for(int i =0; i<MVB_PORTNUM_MAX; i++)
    {
        if(stPDAttr[i].port_addr == port_address)
        {
            //printf("the rx loop i = %d...\n",i);
            port_size = stPDAttr[i].port_size;
            mvb_usr_d.recv_port_addr = port_address;
            for(int k = 0; k < port_size/2; k++)
            {
                p_port_data[k]= (((pd_port_data_get[k] & 0xff) << 8) | (pd_port_data_get[k] >> 8 & 0xff));
                //p_port_data[k]= pd_port_data_get[k];
                printf("The port_addr = 0x%x and port_size = %d and data = 0x%x ....\n", mvb_usr_d.recv_port_addr, port_size, p_port_data[k]);
            }
            break;
        }
    }
}

void KWT_MVB_MsgSend(UINT16_X port_address, UINT16_X* p_port_data)
{
    UINT8_X port_size;
    for(int i =0; i<MVB_PORTNUM_MAX; i++)
    {
        if(stPDAttr[i].port_addr == port_address)
        {
            //printf("the tx loop i = %d...\n",i);
            port_size = stPDAttr[i].port_size;
            mvb_usr_d.send_port_addr = port_address;
            for(int k = 0; k < port_size / 2; k++)
            {
                pd_port_data_put[k] = p_port_data[k];
                printf("The port_addr = 0x%x and port_size = %d and data = 0x%x ......\n",mvb_usr_d.send_port_addr, port_size,pd_port_data_put[k]);
            }
            break;
        }
    }

 
}

void mvb_service_thread(void)
{
    prctl(PR_SET_NAME, "mvb");
    while(1)
    {
        vcu_com_protocol_process(10); 
        threadDelay(10);	//delay 10ms
    }

}

void KWT_MVB_Init(void)
{
    vcu_com_Init();
    while(1)
    { 
        MvbCfgService(10);
        if(mvb_state == enMvbCfgDis)
            break;
        
    }

    Task_CreateThread(mvb_service_thread, NULL);
}

void KWT_MVB_DeInit(void)
{

}




