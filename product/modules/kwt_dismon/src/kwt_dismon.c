#include <unistd.h>
#include <sys/ioctl.h>
#include <sys/prctl.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdint.h>
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/stat.h> 

#include "kwt_eth.h"
#include "kwt_base.h"
#include "comm_error_code.h"
#include "kwt_iniparse.h"
#include "kwt_dismon.h"
#include "crc16/crc16.h"
#include "dismonCfg.h"
#include "log.h"

extern volatile INT_X sendSize;
extern volatile INT_X recvSize;
extern CHAR_X recv_buf[BUF_SIZE];
extern CHAR_X tx_buf[BUF_SIZE];

typedef enum
{
    Recv, 							//recv eth data package
    Reply 							//reply to dismon
} EthStatus;

typedef struct {
  UINT8_X *data;     /* data content */
  UINT_X id; /* message ID */
//  struct udp_pcb *pcb; /* IP stack PCB pointer */
//  U32 addr;      /* IPv4 address */
//  U16 dstPort;    /* destination UDP port */
//  U16 srcPort;    /* source UDP port */
  INT16_X dataLen;   /* Length of data */

}T_MSG_IPV4_UDP;

T_MSG_IPV4_UDP ethTx;
T_MSG_IPV4_UDP ethRx; 

const UINT16_X FlagA = FA_EXT_CONFIG | FA_269_FLAG;
const UINT16_X FlagA2 = FA2_IDENT_MESSAGE | FA2_RECORD_NODES | FA2_FLAG_A3 | FA2_IDENT_EX;

UINT8_X LEN, DATA,m_comm_buff[DELKA_COMM_BUFF];
INT16_X rxOffset,monCrc;

UINT_X varStartAddress = 0x26b48;
UINT_X varEndAddress = 0x26ee8 + 0x1b2c;
const char* appPath = "/home/ino/product/bin/k_app";
const char* varPath = "/home/ino/product/bin/k_app.ar";

static UINT_X MSBtoLSB32(UINT_X AnVal)
{
  UINT_X nRet;

  ((UINT8_X *)&nRet)[0] = ((UINT8_X *)&AnVal)[3];
  ((UINT8_X *)&nRet)[1] = ((UINT8_X *)&AnVal)[2];
  ((UINT8_X *)&nRet)[2] = ((UINT8_X *)&AnVal)[1];
  ((UINT8_X *)&nRet)[3] = ((UINT8_X *)&AnVal)[0];

  return(nRet);
}

static VOID_X DisValInit()
{
    ethTx.data = tx_buf;
    ethRx.data = recv_buf;
    LEN = DATA=0;
    rxOffset = monCrc = 0;
    memset(m_comm_buff,0,sizeof(m_comm_buff));
    FILE* appF = fopen(appPath,"rb");
    if(appF != NULL)
    {
        fseek(appF,-8,SEEK_END);
        if(fread(&varStartAddress,1,4,appF))
        {
            varStartAddress = MSBtoLSB32(varStartAddress);
        }
        
        if(fread(&varEndAddress,1,4,appF))
        {
            varEndAddress = MSBtoLSB32(varEndAddress);
        }
    }
    log_i(KWT_LOG_OUT_FILE | KWT_LOG_OUT_TERMINAL,"start address %04x end address %04x\n",varStartAddress,varEndAddress);
    if(appF != NULL)
    {
        fclose(appF);
    }
}

static VOID_X monStreamCrcRestart(VOID_X)
{
     monCrc = 0xffff;
}

static UINT8_X monStreamInU8Crc(VOID_X)
{
    INT16_X chr=0;
    if (ethRx.dataLen > (INT16_X)rxOffset)
    {
        chr = (INT16_X)ethRx.data[rxOffset];
        rxOffset++;
        monCrc = crc16Byte(monCrc, (UINT8_X)chr);
    }
    else
    {
        chr=0;
    } 
    return (UINT8_X)chr;
}

static UINT16_X monStreamInU16Crc(VOID_X)
{
    UINT16_X ret = 0;
    *((UINT8_X *)&ret)     = monStreamInU8Crc();
    *((UINT8_X *)&ret + 1) = monStreamInU8Crc();
    return ret;
}

static UINT_X monStreamInU32Crc(VOID_X)
{
    UINT_X ret = 0 ;
    *((UINT8_X *)&ret)     = monStreamInU8Crc();
    *((UINT8_X *)&ret + 1) = monStreamInU8Crc();
    *((UINT8_X *)&ret + 2) = monStreamInU8Crc();
    *((UINT8_X *)&ret + 3) = monStreamInU8Crc();
    return ret;
}

static VOID_X monStreamOutU8(const UINT8_X data) // PRQA S 3209 // returned value not used
{
    ethTx.data[ethTx.dataLen] = data;
    ethTx.dataLen++;
}

static INT_X monStreamOutU8Crc(const UINT8_X data)
{
    INT16_X ret = 0;
    monCrc = crc16Byte(monCrc, data);
    ethTx.data[ethTx.dataLen] = data;
    ethTx.dataLen++;

    DATA = data;
    LEN = ethTx.dataLen;
    return ret;
}

static INT_X monStreamOutU32Crc(UINT_X data)
{
    INT16_X ret = monStreamOutU8Crc((UINT8_X)(data & 0xff));
    if (ret == 0)
    {
        data >>= 8;
        ret = monStreamOutU8Crc((UINT8_X)(data & 0xff));
    }
    if (ret == 0)
    {
        data >>= 8;
        ret = monStreamOutU8Crc((UINT8_X)(data & 0xff));
    }
    if (ret == 0)
    {
        data >>= 8;
        ret = monStreamOutU8Crc((UINT8_X)data);
    }
    return ret;
}

static VOID_X monConfirmCommand(UINT8_X command)
{
    monStreamCrcRestart();
    monStreamOutU8Crc(command);
}

static VOID_X monStreamCrcSend(VOID_X)
{
    UINT16_X const crc = monCrc;
    monStreamOutU8((UINT8_X)crc & (UINT8_X)0xff);   // Prenos LB vypocteneho crc
    monStreamOutU8((UINT8_X)(crc >> 8));            // Prenos HB vypocteneho crc
    sendSize = ethTx.dataLen;                         // trigger the ethSend thread
}

static VOID_X monStreamSend(VOID_X)
{
    sendSize = ethTx.dataLen;                         // trigger the ethSend thread
}

// CC_IDENT: Identifikace loops a aplikace: //Identification of loops and applications:
static VOID_X Mon_Ident_cmd(UINT8_X reply)
{
    UINT16_X m_auxb;
    UINT8_X *m_aux_ptr;
    monConfirmCommand(reply - CC_OK);
    monStreamOutU8Crc((UINT8_X) FlagA);
    monStreamOutU8Crc((UINT8_X) FlagA2);
    monStreamOutU8Crc(0);
    m_aux_ptr = (UINT8_X *)lcfg.swIdentString;// fw
    m_auxb = CC_LEN_IDENT - 3;
 
    while (m_auxb--)
    {
        monStreamOutU8Crc( *((UINT8_X *) (m_aux_ptr++)));
    }
    m_aux_ptr = (UINT8_X*)lcfg.sw2App;
    m_auxb = CC_LEN_IDENT_EX - (CC_LEN_IDENT + 4 + 4 + 4);
    while (m_auxb--)
    {
        monStreamOutU8Crc( *((UINT8_X  *) (m_aux_ptr++)));
    }
 
    monStreamOutU8Crc(lcfg.flagA3);//0x4Fu--->0x4Du
    monStreamOutU8Crc(lcfg.flagA4 | (1 << 2));
    monStreamOutU8Crc(lcfg.flagA5);
    monStreamOutU8Crc(lcfg.flagA6);
    monStreamOutU32Crc(lcfg.mapAddress);
    monStreamOutU32Crc(0);
    monStreamCrcSend();
}


static UINT64_X dbgReadU8 (UINT8_X* addr)
{
    UINT64_X* p = (UINT64_X*)addr;
    return (UINT64_X)*p;
}

/*read value,called by Mon_Read_cmd*/
static BOOL_X Memory_read_varValue(UINT8_X *ApDest,UINT8_X *ApSource, UINT_X AnLen)
{
    BOOL_X retval = KWT_TRUE;
    // default memory read
    
    if(ApSource == NULL || ApSource < varStartAddress || ApSource > varEndAddress)
    {
        retval = KWT_FALSE;
    }
    else
    {
        memcpy(ApDest, ApSource, AnLen);
    }
    return retval;
}

/*read var table from ar file,called by Mon_Read_cmd*/
static BOOL_X Memory_read_varTable(UINT8_X *ApDest, UINT_X AnAdr, UINT_X AnLen)//ApSource:0X00280000(flash addr),AnLen:0X0200(512bytes)
{
    FILE *fp;
    UINT_X seeksize = 0;
    BOOL_X retval = KWT_TRUE;

    fp = fopen(varPath,"rb");
    if(fp == NULL)
    {
        log_t_w("Open ar File error\n");
        return KWT_FALSE;
    }

    seeksize = AnAdr - lcfg.mapAddress;

    if(AnLen > 0) 
    {
        fseek(fp, seeksize, SEEK_SET);
        UINT16_X readS = fread(ApDest,sizeof(UINT8_X), AnLen, fp);
        if(readS != AnLen)
        { 
            log_t_w("Read ar file error need len:%d,real len:%d\n", AnLen, readS);
            retval =  KWT_FALSE;
        }
    }

    fclose(fp);
    return retval;
}

static VOID_X Mon_Read_cmd(VOID_X)
{
    UINT8_X *m_aux_ptr=NULL;
    UINT_X m_adr,i;
    UINT16_X m_len;
    BOOL_X ret_test = KWT_FALSE;
    memset(m_comm_buff,0,DELKA_COMM_BUFF);

    m_len = monStreamInU16Crc();//Len low &Len high 0X0200(512bytes)(dxl)

    m_adr = monStreamInU32Crc(); //0x00280000(dxl)
    if (m_len <= DELKA_COMM_BUFF && m_len)
    {
        monStreamCrcRestart();
        if(m_adr < lcfg.mapAddress)
        {
           ret_test = Memory_read_varValue(m_comm_buff,(UINT8_X*)m_adr, m_len);
        }
        else
        {
            ret_test = Memory_read_varTable(m_comm_buff, m_adr,m_len);
        }
     
        if(ret_test)
        {
            monConfirmCommand(CC_READ - CC_OK);
            m_aux_ptr = (UINT8_X*)m_comm_buff;
            while (m_len--)
            {
                monStreamOutU8Crc( *((UINT8_X *) (m_aux_ptr++)));
            }
            monStreamCrcSend();
        }
        else
        {
            monConfirmCommand(CC_READ - CC_ERR); 
            monStreamSend();    
        }
    }
    else
    {
        monConfirmCommand(CC_READ - CC_ERR); 
        monStreamSend();         
    }
}

static INT64_X dbgWriteU8(UINT8_X* ApDest, UINT8_X ApSource)
{
    INT64_X* p = ApDest;
    *(UINT8_X*)p = ApSource;
    return 1;
}



static BOOL_X Memory_write(UINT8_X *ApDest, UINT8_X *ApSource, UINT_X AnLen) // PRQA S 776 // improves readability
{
     BOOL_X retval = KWT_TRUE;
    // default memory read
    if(ApSource == NULL || ApSource < varStartAddress || ApSource > varEndAddress)
    {
        retval = KWT_FALSE;
    }
    else
    {
        memcpy(ApDest, ApSource, AnLen);
    }
    return retval;
}

static VOID_X Mon_Write_cmd(VOID_X)
{
    UINT8_X *m_aux_ptr;
    UINT_X m_adr;
    UINT16_X m_len;
    UINT16_X m_auxb;
    BOOL_X  crcCheck;

    m_len = monStreamInU16Crc();
    m_adr = monStreamInU32Crc();

    if (m_len > DELKA_COMM_BUFF || !m_len)
    {
        monConfirmCommand(CC_WRITE - CC_ERR);
        monStreamSend();    
        return;                  
    }

    m_aux_ptr = (UINT8_X *) m_comm_buff;
    m_auxb = m_len;
    while (m_auxb--)
    {
        *((UINT8_X *) (m_aux_ptr++)) = monStreamInU8Crc();
    }
    if (Memory_write((UINT8_X *) m_adr, m_comm_buff, m_len))
    {
        monConfirmCommand(CC_WRITE - CC_OK);
    }
    else
    {
        monConfirmCommand(CC_WRITE - CC_ERR);
         
    }
    monStreamSend(); 
}


static VOID_X Mon_DistributeCommand(VOID_X)
{
    size_t  stLen;
    UINT8_X command;
    ethRx.dataLen = 0;
    ethTx.dataLen = 0;
    rxOffset  = 0;
        
    ethRx.dataLen = recvSize;
    monCrc = 0xffff;

    command = monStreamInU8Crc();
    switch(command)
    {
        case CC_IDENT:
            Mon_Ident_cmd(CC_IDENT); 
            break;
        case CC_READ:
            Mon_Read_cmd();
            break;
        case CC_WRITE:
            Mon_Write_cmd();
            break;
        default:
            break;
    } 
}


VOID_X KWT_DIS_dismonProcess_Init(const TDismonInfo info)
{
    lcfgInfoInit(info);
    DisValInit();
    KWT_ETH_ethProcess_Init(NULL,Mon_DistributeCommand);
}

VOID_X KWT_DIS_dismonProcess_DeInit(VOID_X)
{
    
}
