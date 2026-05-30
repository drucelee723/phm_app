/*
 * trdpFwProcess.c
 *
 *  Created on: 13.6.2013
 *      Author: jiri.dobry
 */


//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined (POSIX)
#include <unistd.h>
#include <sys/select.h>
#elif (defined (WIN32) || defined (WIN64))
#include "getopt.h"
#endif

#include <sys/ioctl.h>
#include <net/if.h>

#include "trdp_if_light.h"
#include "vos_thread.h"
#include "vos_utils.h"

//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------

#include "vos_thread.h"
#include "vos_utils.h"
#include "trdp_if_light.h"
#include "trdp_private.h"
#include "trdp_cfg.h"
#if MD_SUPPORT
#include "trdp_cfg_md.h"
#endif	
#include "trdp_diag.h"

#include "trdp_proc.h"
#include "kwt_iniparse.h"
#include "comm_def.h"
#include "log.h"
#include "kwt_base.h"
//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------
#define IP_LEN  17
#define KEY_LEN 20
//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions / <<declarations>>
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------
#define rtos_kprintf                log_f_e
#define printf                      log_f_e

//---------------------------------------------------------------------------
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------
static en_trdp_chn enTrdpChn1 = TRDP_CHN_1;
TRDP_PD_CONFIG_T        pdConfiguration1 = {NULL, &enTrdpChn1, TRDP_PD_DEFAULT_SEND_PARAM, TRDP_FLAGS_CALLBACK|TRDP_FLAGS_FORCE_CB,TRDP_PD_DEFAULT_TIMEOUT, TRDP_TO_SET_TO_ZERO, TRDP_PD_UDP_PORT};
#if (TRDP_RX_MODE ==  SELECT_MODE)
TRDP_PROCESS_CONFIG_T   processConfig1   = {"kwt", "tcu", " ", 0, 0,TRDP_OPTION_BLOCK};
#elif (TRDP_RX_MODE ==  POLLING_MODE)
TRDP_PROCESS_CONFIG_T   processConfig1   = {"kwt", "tcu", " ", 0, 0,TRDP_OPTION_NONE};
#endif


static en_trdp_chn enTrdpChn2 = TRDP_CHN_2;
TRDP_PD_CONFIG_T        pdConfiguration2 = {NULL, &enTrdpChn2, TRDP_PD_DEFAULT_SEND_PARAM, TRDP_FLAGS_CALLBACK|TRDP_FLAGS_FORCE_CB,TRDP_PD_DEFAULT_TIMEOUT, TRDP_TO_SET_TO_ZERO, TRDP_PD_UDP_PORT};
#if (TRDP_RX_MODE ==  SELECT_MODE)
TRDP_PROCESS_CONFIG_T   processConfig2   = {"kwt", "tcu", " ", 0, 0,TRDP_OPTION_BLOCK};
#elif (TRDP_RX_MODE ==  POLLING_MODE)
TRDP_PROCESS_CONFIG_T   processConfig2   = {"kwt", "tcu", " ", 0, 0,TRDP_OPTION_NONE};
#endif

//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

T_TRDP_PROC tTrdpProc[TRDP_CHN_MAX];


int get_localip(const char * eth_name, uint32_t *local_ip_addr)
{
	int ret = -1;
    register int fd;
    struct ifreq ifr;
 
	if (local_ip_addr == NULL || eth_name == NULL)
	{
		return ret;
	}
	if ((fd=socket(AF_INET, SOCK_DGRAM, 0)) > 0)
	{
		strcpy(ifr.ifr_name, eth_name);
		if (!(ioctl(fd, SIOCGIFADDR, &ifr)))
		{
			ret = 0;
			*local_ip_addr = ((struct sockaddr_in *)&ifr.ifr_addr)->sin_addr.s_addr;
		}
	}
	if (fd > 0)
	{
		close(fd);
	}
    return ret;
}

U16 IsValidIp(U32 IpAddr)
{
  U16 ret = 1;
  U8 *p = (U8 *)&IpAddr;
  
 if((p[0] == 0u)||(p[3] == 0u))
  {
    ret = 0;
  }  
  return ret;
}

U16 trdpConfigCheck(ETH_TRDP_CFG_PARA *pstCfgInfo)
{
  U16 err = 0;
  U16 i;
  
  if(pstCfgInfo->nRxComIdNum <= COMID_RPD_MAX)  
  {
    for(i=0;i<pstCfgInfo->nRxComIdNum;i++)
    {
      if(pstCfgInfo->stRxComId[i].uiComId <= TRDP_TEST_COMID)
      {
        err = 11;
      }

      //[10ms ---- 10s]
      else if((pstCfgInfo->stRxComId[i].uiComIdCycle < 10u)||(pstCfgInfo->stRxComId[i].uiComIdCycle > 10000u))
      {
        err = 12;
      }

      else if(pstCfgInfo->stRxComId[i].uiComIdSize > COMID_SIZE_MAX)  //bytes
      {
        err = 13;
      }

      else if(IN_MULTICAST(pstCfgInfo->stRxComId[i].uiDestIpAddr) == 0)
      {
        err = 14;
      }

      else if((IsValidIp(pstCfgInfo->stRxComId[i].uiSrcIpAddr[0]) == 0)&&(pstCfgInfo->stRxComId[i].uiSrcIpAddr[0] != IP_ANY)) 
      {
        err = 15;
      }

      else if((IsValidIp(pstCfgInfo->stRxComId[i].uiSrcIpAddr[1]) == 0)&&(pstCfgInfo->stRxComId[i].uiSrcIpAddr[1] != IP_ANY)) 
      {
        err = 16;
      }
      /****************
      {IP1,    IP2   }  ---- Yes
      {IP_ANY, IP_INV}  ---- Yes
      Others            ---- Err
      ****************/
      else if(((pstCfgInfo->stRxComId[i].uiSrcIpAddr[0] == IP_ANY)&&(pstCfgInfo->stRxComId[i].uiSrcIpAddr[1] != IP_INV))||
              ((pstCfgInfo->stRxComId[i].uiSrcIpAddr[0] != IP_ANY)&&(pstCfgInfo->stRxComId[i].uiSrcIpAddr[1] == IP_ANY))||
               (pstCfgInfo->stRxComId[i].uiSrcIpAddr[0] == IP_INV))
      {
        err = 17;
      }
      else
      {

      }
    }
  }
  else
  {
    err = 10;
  }
  
  if(pstCfgInfo->nTxComIdNum <= COMID_TPD_MAX)
  {
    for(i=0;i<pstCfgInfo->nTxComIdNum;i++)
    {
      if(pstCfgInfo->stTxComId[i].uiComId <= TRDP_TEST_COMID)
      {
        err = 21;
      }

      //[10ms ---- 10s]
      if((pstCfgInfo->stTxComId[i].uiComIdCycle < 10)||(pstCfgInfo->stRxComId[i].uiComIdCycle > 10000u))
      {
        err = 22;
      }

      if(pstCfgInfo->stTxComId[i].uiComIdSize > COMID_SIZE_MAX)
      {
        err = 23;
      }

      if(IN_MULTICAST(pstCfgInfo->stTxComId[i].uiDestIpAddr) == 0)
      {
        err = 24;
      }      
    }
  }
  else
  {
    err = 20;
  }
 
  return err;
}

INT_X read_trdp_cfg(const char* entif, ETH_TRDP_CFG_PARA *pTrdpCfg)
{
  INT_X ret =  KWT_ERR;
  char ip[IP_LEN];
  char key_str[KEY_LEN];
  int val;
  
  memset((void*)pTrdpCfg, 0, sizeof(ETH_TRDP_CFG_PARA));
  
  //read ethx/ip
  ret = KWT_INIParse_GetString(INI_FILE_NAME, (const PCHAR_X)entif, "ip", ip);
  if(ret == KWT_OK)
  {
    pTrdpCfg->uiLocalIpAddr = vos_dottedIP(ip); 
    printf("read success: %s/ip [%s]-[0x%08x]!\n",entif,ip,pTrdpCfg->uiLocalIpAddr);
  }
  else
  {
    printf("read failed: %s/ip [%s]!\n",entif,ip);
  }
  
  //read ethx/mask
  ret = KWT_INIParse_GetString(INI_FILE_NAME, (const PCHAR_X)entif, "mask", ip);
  if(ret == KWT_OK)
  {
    pTrdpCfg->uiSubNetMask = vos_dottedIP(ip);
    printf("read success: %s/mask [%s]-[0x%08x]!\n",entif,ip,pTrdpCfg->uiSubNetMask);
  }
  else
  {
    printf("read failed: %s/mask [%s]!\n",entif,ip);
  }
  
  snprintf(key_str, KEY_LEN , "trdp-%s", entif);
  //read trdp-ethx/comid_rx_num
  ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "comid_rx_num", (PINT_X)&val);
  if(ret == KWT_OK)
  {
    pTrdpCfg->nRxComIdNum = val;
    printf("read success: trdp-%s/comid_rx_num [%d]!\n",entif, pTrdpCfg->nRxComIdNum);
  }
  else
  {
    printf("read failed: trdp-%s/comid_rx_num [%d]!\n",entif,pTrdpCfg->nRxComIdNum);
  }
  
  //read trdp-ethx/comid_tx_num
  ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "comid_tx_num", (PINT_X)&val);
  if(ret == KWT_OK)
  {
    pTrdpCfg->nTxComIdNum = val;
    printf("read success: trdp-%s/comid_tx_num [%d]!\n",entif, pTrdpCfg->nTxComIdNum);
  }
  else
  {
    printf("read failed: trdp-%s/comid_tx_num [%d]!\n",entif, pTrdpCfg->nTxComIdNum);
  }
  
  
  //read Rx COMID
  for(U8 i=0;i<pTrdpCfg->nRxComIdNum;i++)
  {
    snprintf(key_str, KEY_LEN , "trdp-%s-rx-%d", entif,i+1);

    ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "id", (PINT_X)&val);
    if(ret == KWT_OK)
    {
      pTrdpCfg->stRxComId[i].uiComId = val;
      printf("read success: %s/id [%d]!\n",key_str, pTrdpCfg->stRxComId[i].uiComId);
    }
    else
    {
      printf("read failed: %s/id [%d]!\n",key_str, pTrdpCfg->stRxComId[i].uiComId);
    }

    ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "size", (PINT_X)&val); 
    if(ret == KWT_OK)
    {
      pTrdpCfg->stRxComId[i].uiComIdSize = val;
      printf("read success: %s/size [%d]!\n",key_str, pTrdpCfg->stRxComId[i].uiComIdSize);
    }
    else
    {
      printf("read failed: %s/size [%d]!\n",key_str, pTrdpCfg->stRxComId[i].uiComIdSize);
    }

    ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "cyc", (PINT_X)&val);
    if(ret == KWT_OK)
    {
      pTrdpCfg->stRxComId[i].uiComIdCycle = val;
      printf("read success: %s/cyc [%d]!\n",key_str, pTrdpCfg->stRxComId[i].uiComIdCycle);
    }
    else
    {
      printf("read failed: %s/cyc [%d]!\n",key_str, pTrdpCfg->stRxComId[i].uiComIdCycle);
    }

    ret = KWT_INIParse_GetString(INI_FILE_NAME, key_str, "DestIp", ip);
    if(ret == KWT_OK)
    {
      pTrdpCfg->stRxComId[i].uiDestIpAddr = vos_dottedIP(ip); 
      printf("read success: %s/DestIp [%s]-[0x%08x]!\n",key_str, ip, pTrdpCfg->stRxComId[i].uiDestIpAddr);
    }
    else
    {
      printf("read failed: %s/DestIp [%s]!\n",key_str, ip);
    }

    ret = KWT_INIParse_GetString(INI_FILE_NAME, key_str, "SrcIp1", ip);
    if(ret == KWT_OK)
    {
      pTrdpCfg->stRxComId[i].uiSrcIpAddr[0] = vos_dottedIP(ip); 
      printf("read success: %s/SrcIp1 [%s]-[0x%08x]!\n",key_str, ip, pTrdpCfg->stRxComId[i].uiSrcIpAddr[0]);
    }
    else
    {
      printf("read faield: %s/SrcIp1 [%s]!\n",key_str, ip);
    }

    ret = KWT_INIParse_GetString(INI_FILE_NAME, key_str, "SrcIp2", ip);
    if(ret == KWT_OK)
    {
      pTrdpCfg->stRxComId[i].uiSrcIpAddr[1] = vos_dottedIP(ip); 
      printf("read success: %s/SrcIp2 [%s]-[0x%08x]!\n",key_str, ip, pTrdpCfg->stRxComId[i].uiSrcIpAddr[1]);
    }
    else
    {
      printf("read faield: %s/SrcIp2 [%s]!\n",key_str, ip);
    }

  }

//read Tx COMID
  for(U8 i=0;i<pTrdpCfg->nTxComIdNum;i++)
  {
    snprintf(key_str, KEY_LEN , "trdp-%s-tx-%d", entif,i+1);
    ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "id", (PINT_X)&val);
    if(ret == KWT_OK)
    {
      pTrdpCfg->stTxComId[i].uiComId = val;
      printf("read success: %s/id [%d]!\n",key_str, pTrdpCfg->stTxComId[i].uiComId);
    }
    else
    {
      printf("read failed: %s/id [%d]!\n",key_str, pTrdpCfg->stTxComId[i].uiComId);
    }

    ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "size", (PINT_X)&val);
    if(ret == KWT_OK)
    {
      pTrdpCfg->stTxComId[i].uiComIdSize = val;
      printf("read success: %s/size [%d]!\n",key_str, pTrdpCfg->stTxComId[i].uiComIdSize);
    }
    else
    {
      printf("read failed: %s/size [%d]!\n",key_str, pTrdpCfg->stTxComId[i].uiComIdSize);
    }

    ret = KWT_INIParse_GetInt(INI_FILE_NAME, key_str, "cyc", (PINT_X)&val);
    if(ret == KWT_OK)
    {
      pTrdpCfg->stTxComId[i].uiComIdCycle = val;
      printf("read success: %s/cyc [%d]!\n",key_str, pTrdpCfg->stTxComId[i].uiComIdCycle);
    }
    else
    {
      printf("read failed: %s/cyc [%d]!\n",key_str, pTrdpCfg->stTxComId[i].uiComIdCycle);
    }

    ret = KWT_INIParse_GetString(INI_FILE_NAME, key_str, "DestIp", ip);
    if(ret == KWT_OK)
    {
      pTrdpCfg->stTxComId[i].uiDestIpAddr = vos_dottedIP(ip); 
      printf("read success: %s/DestIp [%s]-[0x%08x]!\n",key_str, ip, pTrdpCfg->stTxComId[i].uiDestIpAddr);
    }
    else
    {
      printf("read failed: %s/DestIp [%s]!\n",key_str, ip);
    }

  }

  return ret;
}

INT_X trdp_cfg_read_process(const char* entif, ETH_TRDP_CFG_PARA *pTrdpCfg)
{
    INT_X ret = KWT_OK;
    uint32_t ownIP = 0;
    const char* ip = NULL;
    char ip_str[30] = {0};
    char mask_str[30] = {0};
    char buf_str[100] = {0};
    
    ret = read_trdp_cfg(entif, pTrdpCfg);
    if(ret == KWT_OK)
    {
      get_localip(entif, &ownIP);
      ownIP = SWAP_U32_BYTE(ownIP);
      if(pTrdpCfg->uiLocalIpAddr != ownIP)
      {
        ip   = vos_ipDotted(pTrdpCfg->uiLocalIpAddr);
        strcpy(ip_str,ip);
        
        ip   = vos_ipDotted(pTrdpCfg->uiSubNetMask);      
        strcpy(mask_str,ip);
        usleep(2 * 1000 * 1000);
        sprintf(buf_str,"ifconfig %s %s netmask %s up", entif, ip_str, mask_str);
        
        printf("%s",buf_str);
        #if 0
        if(KWT_BASE_System_CMD(buf_str) == KWT_OK)
        {          
          printf("success");
        }
        else
        {
           printf("failed");
        }
        #endif
        system(buf_str);
        
        printf("change default ip[0x%08x] to [0x%08x]\n", ownIP, pTrdpCfg->uiLocalIpAddr);
      }
    }
    return ret;
}

/**********************************************************************************************************************/
void trdpProcInit(en_trdp_chn chn)
{
  T_TRDP_PROC *pTrdpProc = &tTrdpProc[chn];

  memset(pTrdpProc, 0, sizeof(T_TRDP_PROC));

  switch (chn)
  {
    case TRDP_CHN_1:
      pTrdpProc->p_pdConfiguration = &pdConfiguration1;
      pTrdpProc->p_processConfig   = &processConfig1;
    break;
    case TRDP_CHN_2:
      pTrdpProc->p_pdConfiguration = &pdConfiguration2;
      pTrdpProc->p_processConfig   = &processConfig2;
    break;
    default:
    break;
  }
  
}

void trdpProcess(en_trdp_chn chn, const char* entif, ETH_TRDP_CFG_PARA *pTrdpCfg)
{
  U16 err = 0;
  T_TRDP_PROC       *pTrdpProc  = &tTrdpProc[chn];
  STRUCT_TRDP_FLAG  *pTrdpFlag  = &tTrdpChn[chn].stTrdpFlag;
  STRUCT_TRDP_COMID *pTrdpComId = &tTrdpChn[chn].stTrdpComId;
  
  switch(pTrdpProc->enTrdpProc)
  {
    case TRDP_INIT:
    {
      pTrdpProc->nTrdpInitCnt++;
      trdpProcInit(chn);
      trdp_cfg_init(chn);
      trdp_comid_diag_init(chn);
      err = trdp_cfg_read_process(entif, pTrdpCfg);
      if(err == KWT_OK)
      {
        pTrdpProc->enTrdpProc = TRDP_CFG_CHK;
        
      }
    }
    break;

    case TRDP_CFG_CHK:
    {
      pTrdpProc->nTrdpCfgChkCnt++;
      if(pTrdpFlag->bit.bDefCfg == 0)
      {
        err = trdpConfigCheck(pTrdpCfg);
        if(err == 0)
        {
          pTrdpProc->enTrdpProc = TRDP_CFG;
          rtos_kprintf("trdp Config Check Success \n");
        }
        else 
        {
          rtos_kprintf("trdp Config Check error: %d \n", err);
        }
      }
      else
      {
        pTrdpProc->enTrdpProc = TRDP_CFG;
        rtos_kprintf("trdp Use Default Configuration \n");
      }
    }
    break;
    case TRDP_CFG:
    {
      
      TRDP_MD_CONFIG_T  *pmdcfg;
      pTrdpProc->nTrdpCfgCnt++;
      
      if( trdp_cfg_app_init(chn,pTrdpCfg) == 0)
      {
        pTrdpFlag->bit.bCfgChkOK = 1;
      }

      if(pTrdpFlag->bit.bCfgChkOK == 1)
      {
#if  MD_SUPPORT
        pmdcfg = trdp_md_init();
#else
        pmdcfg = (TRDP_MD_CONFIG_T *)NULL;
#endif
        trdp_config_init(chn,entif,&pTrdpProc->appHandle,pTrdpProc->p_pdConfiguration,(TRDP_MD_CONFIG_T *)pmdcfg,pTrdpProc->p_processConfig);
  
        if(pTrdpFlag->bit.bConfigOK == 1)
        {
          pTrdpProc->enTrdpProc = TRDP_RUN;
          rtos_kprintf( "trdp Configuration success, Goto Process\n");
        }
      }
    }
    break;
    case TRDP_RUN:
    {
      pTrdpProc->nTrdpRunCnt++;
      
      err = tlc_process(pTrdpProc->appHandle, NULL, NULL);  
      trdp_comid_rx_process(chn, pTrdpProc->appHandle);      
      //trdp_comid_tx_process(chn, pTrdpProc->appHandle);
      trdp_diag_process(chn);


    }
    break;

    
  }
}




