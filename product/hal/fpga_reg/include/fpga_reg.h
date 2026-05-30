/**
 * @file
 * @brief               Header file for fpga reg
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         fpga_reg.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd
 */

#ifndef FPGA_REG_H
#define FPGA_REG_H

#include <stddef.h>
#include <stdio.h>
#include "ec1_lib_types_vrs00715.h"
#include "../../fpga/include/kwt_fpga.h"

// #define CARD_A_NUM    2
#define CARD_A_DO_NUM 2
#define CARD_A_DI_NUM 3

// #define CARD_B_NUM 3
#define CARD_B_DO_NUM 1
#define CARD_B_DI_NUM 2

// #define CARD_C_NUM              3   //up to support 3 boards for AIO

#define CARD_C_AIO_NTC_NUM      8   //AIO board NTC with 8 channels
#define CARD_C_AIO_VC_NUM       8   //AIO board ADC sampling with 16 channels
#define CARD_C_AIO_PWMOUT_NUM   2   //AIO board PWM output with 2 channels
#define CARD_C_SAMP_MODE_NUM    8   //AIO sampling mode setup
#define MAS_ADC_NTC_NUM         4   //ARM host board control NTC with 4 channels

#define CARD_D_NUM        1

typedef struct
{
#if BYTE_ORDER == BIG_ENDIAN
  U16 b15               : 1;
  U16 b14               : 1;
  U16 b13               : 1;
  U16 b12               : 1;
  U16 b11               : 1;
  U16 b10               : 1;
  U16 b09               : 1;
  U16 b08               : 1;
  U16 b07               : 1;
  U16 b06               : 1;
  U16 b05               : 1;
  U16 b04               : 1;
  U16 b03               : 1;
  U16 b02               : 1;
  U16 b01               : 1;
  U16 b00               : 1;
#else
  U16 b00               : 1;
  U16 b01               : 1;
  U16 b02               : 1;
  U16 b03               : 1;
  U16 b04               : 1;
  U16 b05               : 1;
  U16 b06               : 1;
  U16 b07               : 1;
  U16 b08               : 1;
  U16 b09               : 1;
  U16 b10               : 1;
  U16 b11               : 1;
  U16 b12               : 1;
  U16 b13               : 1;
  U16 b14               : 1;
  U16 b15               : 1;
#endif
} T_BITS;

typedef union
{
  U16               all;
  T_BITS            bit;
}T_BIN;

typedef union
{
  U16              all;
  T_BIN            bit;
} T_INO_INT;



typedef struct
{
#if BYTE_ORDER == BIG_ENDIAN
  U16                       : 8;
  U16 b_version             : 8;
#else
  U16 b_version             : 8;
  U16                       : 8;
#endif
} T_FPGA_VERSION_BITS;

typedef union
{
  U16                        all;
  T_FPGA_VERSION_BITS        bit;
} T_FPGA_VERSION;

typedef struct
{
#if BYTE_ORDER == BIG_ENDIAN
  U16                         : 15;
  U16 b_Enable                : 1;
#else
  U16 b_Enable                : 1;
  U16                         : 15;
#endif
} T_ENABLE_CTRL_BITS;

typedef union
{
  U16                         all;
  T_ENABLE_CTRL_BITS          bit;
}  T_ENABLE_CTRL;

typedef struct
{
#if BYTE_ORDER == BIG_ENDIAN
  U16                          : 10;
  U16                          : 1;
  U16 b_int_wdt                : 1;
  U16                          : 1;
  U16                          : 1;
  U16 b_int_mvb                : 1;
  U16 b_int_pfo                : 1;
#else
  U16 b_int_pfo                : 1;
  U16 b_int_mvb                : 1;
  U16                          : 1;
  U16                          : 1;
  U16 b_int_wdt                : 1;
  U16                          : 1;
  U16                          : 10;
#endif
}  T_INT_BITS;

typedef union
{
  U16                          all;
  T_INT_BITS                   bit;
} T_INT;

typedef struct 
{
#if BYTE_ORDER == BIG_ENDIAN
  U16                          : 15;
  U16 b_int_out                : 1;
#else
  U16 b_int_out                : 1;
  U16                          : 15;
#endif
} T_INT_OUT_BITS;

typedef union 
{
  U16                         all;
  T_INT_OUT_BITS              bit;
} T_INT_OUT;


typedef struct
{
  U16 nENBL        :1;
  U16 nSLEEP	     :1;
  U16 STEP	       :1;
  U16 DIR	         :1;
  U16 MODE0	       :1;
  U16 MODE1	       :1;
  U16 MODE2	       :1;
  U16 DECAY	       :1;
  U16 nRESET	     :1;
  U16 AVREF	       :1;
  U16 BVREF	       :1; 
  U16              :5;
} T_D_IN_BITS;

typedef union 
{
  U16                       all;
  T_D_IN_BITS               bit;
} T_D_INPUT;

typedef struct
{
  U16 nHOME	       :1; 
  U16 nFAULT	     :1;
  U16              :5;
} T_D_STAT_BITS;

typedef union 
{
  U16                       all;
  T_D_STAT_BITS             bit;
} T_D_STAT;

typedef struct
{
#if BYTE_ORDER == BIG_ENDIAN
  U16                        : 7;
  U16 b_D                    : 1;
  U16 b_C3                   : 1;
  U16 b_C2                   : 1;
  U16 b_C1                   : 1;
  U16 b_B3                   : 1;
  U16 b_B2                   : 1;
  U16 b_B1                   : 1;
  U16 b_A2                   : 1;
  U16 b_A1                   : 1;
#else
  U16 b_A1                   : 1;
  U16 b_A2                   : 1;
  U16 b_B1                   : 1;
  U16 b_B2                   : 1;
  U16 b_B3                   : 1;
  U16 b_C1                   : 1;
  U16 b_C2                   : 1;
  U16 b_C3                   : 1;
  U16 b_D                    : 1;
  U16                        : 7;
#endif
} T_CARD_STAT_BITS;

typedef union
{
  U16                          all;
  T_CARD_STAT_BITS             bit;
} T_CARD_STAT;

typedef struct
{
#if BYTE_ORDER == BIG_ENDIAN
  U16                        : 14;
  U16 in_en                  : 1;
  U16 out_en                 : 1;
#else
  U16 out_en                 : 1;
  U16 in_en                  : 1;
  U16                        : 14;
#endif
} T_CARD_CTRL_BITS;

typedef union
{
  U16                          all;
  T_CARD_CTRL_BITS             bit;
} T_CARD_CTRL;

typedef enum {
  CARD_A1,    //DIO-A1
  CARD_A2,    //DIO-A2
  CARD_B1,    //DIO-B1
  CARD_B2,    //DIO-B2
  CARD_B3,    //DIO-B3
  CARD_B4,    //DIO-B4
  CARD_C1,    //AIO-C1
  CARD_C2,    //AIO-C2
  CARD_C3,    //AIO-C3  
  CARD_C4,    //AIO-C4
  CARD_D1,    //EEV-D1
  CARD_MAX_NUM,
} CARD_ONLINE_EN;

typedef enum {
  CARD_DIO_PWR_UNPLUGIN = 0x00,
  CARD_DIO_PWR_V110 = 0x01,
  CARD_DIO_PWR_V24 = 0x10,
  CARD_DIO_PWR_ERR = 0x11,
} CARD_DIO_PWR_CHK_EN;

typedef enum {
  CARD_DIO_UNPLUGIN = 0x00,
  CARD_DIO_SELFCHKING = 0x01,
  CARD_DIO_SELFCHK_ERR = 0x10,
  CARD_DIO_SELFCHK_OK = 0x11,
} CARD_DIO_SELFCHK_STAT_EN;

typedef enum
{
  AIO_FPGA_CHN1,
  AIO_FPGA_CHN2,
  AIO_FPGA_CHN3,
  AIO_FPGA_CHN4,
  AIO_FPGA_CHN5,
  AIO_FPGA_CHN6,
  AIO_FPGA_CHN7,
  AIO_FPGA_CHN8,
  AIO_FPGA_CHN9,
  AIO_FPGA_CHN10,
  AIO_FPGA_CHN11,
  AIO_FPGA_CHN12,
  AIO_FPGA_CHN13,
  AIO_FPGA_CHN14,
  AIO_FPGA_CHN15,
  AIO_FPGA_CHN16,
  AIO_FPGA_CARD_NUMS
}EN_AIO_FPGA_CHN;

typedef enum
{
  AIO_PWM1,
  AIO_PWM2,
  AIO_PWM_NUM
}EN_AIO_PWM;

typedef enum
{
  CARD_A_0,
  CARD_A_1,
  CARD_A_NUM
}EN_CARD_A;


typedef enum
{
  CARD_DIOA_0,
  CARD_DIOA_1,
  CARD_DIOB_0,
  CARD_DIOB_1,
  CARD_DIOB_2,
  CARD_DIOB_3,
  CARD_DIOT_NUM
}EN_CARD_DIONUM;

typedef enum
{
  CARD_AO1_0,
  CARD_AO1_1,
  CARD_AO2_0,
  CARD_AO2_1,
  CARD_AO_NUMS
}EN_CARDA_DO;

typedef enum
{
  CARD_AI1_0,
  CARD_AI1_1,
  CARD_AI1_2,
  CARD_AI1_3,
  CARD_AI1_4,
  CARD_AI2_0,
  CARD_AI2_1,
  CARD_AI2_2,
  CARD_AI2_3,
  CARD_AI2_4,
  CARD_AI_NUMS
}EN_CARDA_DI;


typedef enum
{
  CARD_BO1_0,   //CardB1 DO-16 
  CARD_BO2_0,   //CardB2 DO-16 
  CARD_BO3_0,   //CardB3 DO-16 
  CARD_BO4_0,   //CardB4 DO-16
  CARD_BO_NUMS
}EN_CARDB_DO;

typedef enum
{
  CARD_BI1_0,   //CardB1 DI-16 
  CARD_BI1_1,   //CardB1 DI-16 FD 
  CARD_BI2_0,   //CardB2 DI-16 
  CARD_BI2_1,   //CardB2 DI-16 FD
  CARD_BI3_0,   //CardB3 DI-16
  CARD_BI3_1,   //CardB3 DI-16 FD  
  CARD_BI4_0,   //CardB4 DI-16 
  CARD_BI4_1,   //CardB4 DI-16 FD  
  CARD_BI_NUMS
}EN_CARDB_DI;

typedef enum
{
  EEV_MOTOR1,
  EEV_MOTOR2,
  EEV_MOTOR3,
  EEV_MOTOR4,
  EEV_MOTOR_NUMS
}EN_EEV_MOTOR;

typedef enum
{
  EEV_CLOSE_GATE,
  EEV_OPEN_GATE,
  EEV_DIR_NUMS
}EN_EEV_DIR;

typedef enum
{
  EEV_RUNDISABLE,
  EEV_RUNENABLE,
  EEV_RUN_NUMS
}EN_EEV_RUNABLE;

typedef enum
{
  CARD_B_0,
  CARD_B_1,
  CARD_B_2,
  CARD_B_NUM
}EN_CARD_B;

typedef enum
{
  CARD_C_0,
  CARD_C_1,
  CARD_C_2,
  CARD_C_NUM,
}EN_CARD_C;

typedef enum
{
  CARD_D_MOTOR_1,
  CARD_D_MOTOR_2,
  CARD_D_MOTOR_3,
  CARD_D_MOTOR_4,
  CARD_D_MOTOR_NUM,
} EN_CARD_D;

typedef struct
{
  T_CARD_CTRL bCtrl;
  T_BIN       bOut[CARD_A_DO_NUM];  //2 DO
  T_BIN       bIn [CARD_A_DI_NUM];  //3 DI
} T_CARD_A;

typedef struct
{
  T_CARD_CTRL bCtrl;
  T_BIN       bOut[CARD_B_DO_NUM]; //1 DO
  T_BIN       bIn [CARD_B_DI_NUM]; //1 DO
} T_CARD_B;

typedef struct
{
  U16         aio_ntc[CARD_C_AIO_NTC_NUM];   
  U16         aio_vc[CARD_C_AIO_VC_NUM];
  U16         aio_pwmout[CARD_C_AIO_PWMOUT_NUM];
  T_BIN       aio_samp_mode[CARD_C_SAMP_MODE_NUM];
} T_CARD_C;

typedef struct
{
  T_D_INPUT      bInput[CARD_D_MOTOR_NUM];
  T_D_STAT       bStat[CARD_D_MOTOR_NUM];
} T_CARD_D;

/////////////////////////////////////////////////////////////////////////////
// base_address = 0x6402_8000,
typedef struct
{
  T_FPGA_VERSION             t_sw_ver[3];             
  T_FPGA_VERSION             t_hw_ver[3];  
  
  T_ENABLE_CTRL              t_global_enable;
  
  U16                        n_wdt_rst;            
  U16                        n_wdt_prd;              
  U16                        n_rst_periph;   
  U16                        n_rst_active;   
  
  T_INT                      t_int_state;           
  T_INT                      t_int_mask;            
  T_INT                      t_int_quit;           
  T_INT                      t_int_latch;           
  T_INT                      t_int_out_mask;        
  T_INT_OUT                  t_int_out;         
  T_CARD_STAT                t_card_stat;
  
  T_CARD_A                   t_card_a[CARD_AO_NUMS];  //A board for DIO1
  T_CARD_B                   t_card_b[CARD_BO_NUMS];  //B board for DIO2
  T_CARD_D                   t_card_d[CARD_D_NUM];  //D borad for EEV
  
  U16                        mas_ntc[MAS_ADC_NTC_NUM]; //ARM host board control NTC
  T_CARD_C                   t_card_c[CARD_C_NUM];  //C board for AIO

  U16                        mvb_stat;
  U16                        mvb_data;
} T_FPGA_REG;

typedef enum {
  SDIO_AIO_SAMP_chn1,
  SDIO_AIO_SAMP_chn2,
  SDIO_AIO_SAMP_chn3,
  SDIO_AIO_SAMP_chn4,
  SDIO_AIO_SAMP_chn5,
  SDIO_AIO_SAMP_chn6,
  SDIO_AIO_SAMP_chn7,
  SDIO_AIO_SAMP_chn8,
  SDIO_AIO_SAMP_MAX,
} SDIO_AIO_SAMP_GRP_EN;

#define	Q_OFFSET_sw_ver_0              0x000    //sw high version 
#define	Q_OFFSET_sw_ver_1              0x002    //sw mid version
#define	Q_OFFSET_sw_ver_2              0x004    //sw low version
#define	Q_OFFSET_hw_ver_0              0x006    //hw high version
#define	Q_OFFSET_hw_ver_1              0x008    //hw mid version
#define	Q_OFFSET_hw_ver_2              0x00A    //hw low version
#define	Q_OFFSET_global_enable         0x00C    //global enable
#define Q_OFFSET_enable_write          0x00E    //write enable  
#define	Q_OFFSET_wdt_rst	             0x010    //ARM watchdog enable
#define	Q_OFFSET_wdt_prd	             0x012    //ARM watchdog monitor period
#define	Q_OFFSET_rst_active	           0x014    //peripheral pulse reset
#define	Q_OFFSET_nint_state	           0x016    //interrupt real-time state
#define	Q_OFFSET_int_mask	             0x018    //interrupt enable
#define	Q_OFFSET_heart_beat	           0x01A    //FPGA heart beat
#define	Q_OFFSET_nint_latch	           0x01C    //interrupt latch state
#define	Q_OFFSET_DIO_POS_POWER	       0x01E    //DIO board positive power
#define	Q_OFFSET_DIO_NEG_POWER	       0x020    //DIO board negative power
#define	Q_OFFSET_CARD_STAT	           0x022    //check if card online or offline
#define	Q_OFFSET_CARD_STAT_ERR	       0x024    //check if card state error
#define	Q_OFFSET_DIN_CTRL	             0x026    //start or stop DI self-check control
#define	Q_OFFSET_DIN_STATE	           0x028    //DI self-check state
#define	Q_OFFSET_A1_CTRL	             0x02A    //DIO1 A1 in/out control
#define	Q_OFFSET_A1_DO1	               0x02C    //A1 DO1 channel 16-1,  able to configure as DI4
#define	Q_OFFSET_A1_DO2	               0x02E    //A1 DO2 channel 32-17, able to configure as DI5 
#define	Q_OFFSET_A1_DI1	               0x030    //A1 DI1 channel 16-1
#define	Q_OFFSET_A1_DI2	               0x032    //A1 DI2 channel 32-17
#define	Q_OFFSET_A1_DI3	               0x034    //A1 DI3 channel 48-33  
#define	Q_OFFSET_A1_DI4	               0x036    //A1 DI4 channel 64-49  
#define	Q_OFFSET_A1_DI5	               0x038    //A1 DI5 channel 80-65  
#define	Q_OFFSET_A2_CTRL	             0x03A    //DIO1 A2 in/out control
#define	Q_OFFSET_A2_DO1	               0x03C    //A2 DO1 channel 16-1,  able to configure as DI4
#define	Q_OFFSET_A2_DO2                0x03E    //A2 DO2 channel 32-17, able to configure as DI5
#define	Q_OFFSET_A2_DI1                0x040    //A2 DI1 channel 16-1
#define	Q_OFFSET_A2_DI2                0x042    //A2 DI2 channel 32-17
#define	Q_OFFSET_A2_DI3                0x044    //A2 DI3 channel 48-33
#define	Q_OFFSET_A2_DI4                0x046    //A2 DI4 channel 64-49
#define	Q_OFFSET_A2_DI5                0x048    //A2 DI5 channel 80-65  

#define	Q_OFFSET_B1_CTRL	             0x04A    //DIO2 B1 in/out control
#define	Q_OFFSET_B1_DO                 0x04C    //B1 DO channel 16-1, able to configure as DI2
#define	Q_OFFSET_B1_DI1                0x04E    //B1 DI1 channel 16-1
#define	Q_OFFSET_B1_DI2                0x050    //B1 DI2 channel 32-17
#define	Q_OFFSET_B2_CTRL               0x052    //DIO2 B2 in/out control
#define	Q_OFFSET_B2_DO                 0x054    //B2 DO channel 16-1, able to configure as DI2
#define	Q_OFFSET_B2_DI1                0x056    //B2 DI1 channel 16-1
#define	Q_OFFSET_B2_DI2                0x058    //B2 DI2 channel 32-17
#define	Q_OFFSET_B3_CTRL               0x05A    //DIO2 B3 in/out control
#define	Q_OFFSET_B3_DO                 0x05C    //B3 DO channel 16-1, able to configure as DI2
#define	Q_OFFSET_B3_DI1                0x05E    //B3 DI1 channel 16-1
#define	Q_OFFSET_B3_DI2                0x060    //B3 DI2 channel 32-17
#define	Q_OFFSET_B4_CTRL               0x062    //DIO2 B4 in/out control
#define	Q_OFFSET_B4_DO                 0x064    //B4 DO channel 16-1, able to configure as DI2 
#define	Q_OFFSET_B4_DI1                0x066    //B4 DI1 channel 16-1  
#define	Q_OFFSET_B4_DI2                0x068    //B4 DI2 channel 32-17

#define	Q_OFFSET_D1_INPUT1             0x06A    //EEV motor1 input1
#define	Q_OFFSET_D1_INPUT2             0x06C    //EEV motor1 input2
#define	Q_OFFSET_D1_STAT               0x06E    //EEV motor1 state
#define	Q_OFFSET_D2_INPUT1            0x070    //EEV motor2 input1
#define	Q_OFFSET_D2_INPUT2            0x072    //EEV motor2 input2
#define	Q_OFFSET_D2_STAT               0x074    //EEV motor2 state
#define	Q_OFFSET_D3_INPUT1            0x076    //EEV motor3 input1
#define	Q_OFFSET_D3_INPUT2            0x078    //EEV motor3 input2
#define	Q_OFFSET_D3_STAT               0x07A    //EEV motor3 state
#define	Q_OFFSET_D4_INPUT1            0x07C    //EEV motor4 input1
#define	Q_OFFSET_D4_INPUT2            0x07E    //EEV motor4 input2
#define	Q_OFFSET_D4_STAT               0x080    //EEV motor4 state

#define	Q_OFFSET_C1_Ain_1              0x082    //X6 NTC temperature channel 1
#define	Q_OFFSET_C1_Ain_2              0x084    //X6 NTC temperature channel 2
#define	Q_OFFSET_C1_Ain_3              0x086    //X6 NTC temperature channel 3
#define	Q_OFFSET_C1_Ain_4              0x088    //X6 NTC temperature channel 4
#define	Q_OFFSET_C1_Ain_5              0x08A    //X6 NTC temperature channel 5
#define	Q_OFFSET_C1_Ain_6              0x08C    //X6 NTC temperature channel 6
#define	Q_OFFSET_C1_Ain_7              0x08E    //X6 NTC temperature channel 7
#define	Q_OFFSET_C1_Ain_8              0x090    //X6 NTC temperature channel 8
#define	Q_OFFSET_C1_Ain_9              0x092    //Reserve
#define	Q_OFFSET_C1_Ain_10             0x094    //Reserve
#define	Q_OFFSET_C1_Ain_11             0x096    //Reserve
#define	Q_OFFSET_C1_Ain_12             0x098    //Reserve
#define	Q_OFFSET_C1_Ain_13             0x09A    //Reserve  
#define	Q_OFFSET_C1_Ain_14             0x09C    //Reserve
#define	Q_OFFSET_C1_Ain_15             0x09E    //Reserve
#define	Q_OFFSET_C1_Ain_16             0x0A0    //Reserve
#define	Q_OFFSET_C1_PWM_1              0x0A2    //Reserve
#define	Q_OFFSET_C1_PWM_2              0x0A4    //Reserve

#define	Q_OFFSET_AIO1_Ain_1            0x0A6    //J1 AI temperature channel 1
#define	Q_OFFSET_AIO1_Ain_2            0x0A8    //J1 AI temperature channel 2
#define	Q_OFFSET_AIO1_Ain_3            0x0AA    //J1 AI temperature channel 3
#define	Q_OFFSET_AIO1_Ain_4            0x0AC    //J1 AI temperature channel 4
#define	Q_OFFSET_AIO1_Ain_5            0x0AE    //J1 AI temperature channel 5
#define	Q_OFFSET_AIO1_Ain_6            0x0B0    //J1 AI temperature channel 6
#define	Q_OFFSET_AIO1_Ain_7            0x0B2    //J1 AI temperature channel 7
#define	Q_OFFSET_AIO1_Ain_8            0x0B4    //J1 AI temperature channel 8
#define	Q_OFFSET_AIO1_Ain_9            0x0B6    //J1 AI Voltage or Current channel 1
#define	Q_OFFSET_AIO1_Ain_10           0x0B8    //J1 AI Voltage or Current channel 2
#define	Q_OFFSET_AIO1_Ain_11           0x0BA    //J1 AI Voltage or Current channel 3
#define	Q_OFFSET_AIO1_Ain_12           0x0BC    //J1 AI Voltage or Current channel 4
#define	Q_OFFSET_AIO1_Ain_13           0x0BE    //J1 AI Voltage or Current channel 5
#define	Q_OFFSET_AIO1_Ain_14           0x0C0    //J1 AI Voltage or Current channel 6
#define	Q_OFFSET_AIO1_Ain_15           0x0C2    //J1 AI Voltage or Current channel 7
#define	Q_OFFSET_AIO1_Ain_16           0x0C4    //J1 AI Voltage or Current channel 8
#define	Q_OFFSET_AIO1_PWM1             0x0C6    //J1 AO PWM1 
#define	Q_OFFSET_AIO1_PWM2             0x0C8    //J1 AO PWM2

#define	Q_OFFSET_AIO2_Ain_1            0x0CA    //J2 AI temperature channel 1
#define	Q_OFFSET_AIO2_Ain_2            0x0CC    //J2 AI temperature channel 2
#define	Q_OFFSET_AIO2_Ain_3            0x0CE    //J2 AI temperature channel 3
#define	Q_OFFSET_AIO2_Ain_4            0x0D0    //J2 AI temperature channel 4
#define	Q_OFFSET_AIO2_Ain_5            0x0D2    //J2 AI temperature channel 5
#define	Q_OFFSET_AIO2_Ain_6            0x0D4    //J2 AI temperature channel 6
#define	Q_OFFSET_AIO2_Ain_7            0x0D6    //J2 AI temperature channel 7
#define	Q_OFFSET_AIO2_Ain_8            0x0D8    //J2 AI temperature channel 8
#define	Q_OFFSET_AIO2_Ain_9            0x0DA    //J2 AI Voltage or Current channel 1
#define	Q_OFFSET_AIO2_Ain_10           0x0DC    //J2 AI Voltage or Current channel 2
#define	Q_OFFSET_AIO2_Ain_11           0x0DE    //J2 AI Voltage or Current channel 3
#define	Q_OFFSET_AIO2_Ain_12           0x0E0    //J2 AI Voltage or Current channel 4
#define	Q_OFFSET_AIO2_Ain_13           0x0E2    //J2 AI Voltage or Current channel 5
#define	Q_OFFSET_AIO2_Ain_14           0x0E4    //J2 AI Voltage or Current channel 6
#define	Q_OFFSET_AIO2_Ain_15           0x0E6    //J2 AI Voltage or Current channel 7
#define	Q_OFFSET_AIO2_Ain_16           0x0E8    //J2 AI Voltage or Current channel 8 
#define	Q_OFFSET_AIO2_PWM1             0x0EA    //J2 AO PWM1
#define	Q_OFFSET_AIO2_PWM2             0x0EC    //J2 AO PWM2

#define	Q_OFFSET_AIO3_Ain_1            0x0EE    //J6 AI temperature channel 1
#define	Q_OFFSET_AIO3_Ain_2            0x0F0    //J6 AI temperature channel 2
#define	Q_OFFSET_AIO3_Ain_3            0x0F2    //J6 AI temperature channel 3
#define	Q_OFFSET_AIO3_Ain_4            0x0F4    //J6 AI temperature channel 4
#define	Q_OFFSET_AIO3_Ain_5            0x0F6    //J6 AI temperature channel 5
#define	Q_OFFSET_AIO3_Ain_6            0x0F8    //J6 AI temperature channel 6
#define	Q_OFFSET_AIO3_Ain_7            0x0FA    //J6 AI temperature channel 7
#define	Q_OFFSET_AIO3_Ain_8            0x0FC    //J6 AI temperature channel 8
#define	Q_OFFSET_AIO3_Ain_9            0x0FE    //J6 AI Voltage or Current channel 1
#define	Q_OFFSET_AIO3_Ain_10           0x100    //J6 AI Voltage or Current channel 2
#define	Q_OFFSET_AIO3_Ain_11           0x102    //J6 AI Voltage or Current channel 3
#define	Q_OFFSET_AIO3_Ain_12           0x104    //J6 AI Voltage or Current channel 4
#define	Q_OFFSET_AIO3_Ain_13           0x106    //J6 AI Voltage or Current channel 5
#define	Q_OFFSET_AIO3_Ain_14           0x108    //J6 AI Voltage or Current channel 6
#define	Q_OFFSET_AIO3_Ain_15           0x10A    //J6 AI Voltage or Current channel 7
#define	Q_OFFSET_AIO3_Ain_16           0x10C    //J6 AI Voltage or Current channel 8
#define	Q_OFFSET_AIO3_PWM1             0x10E    //J6 AO PWM1
#define	Q_OFFSET_AIO3_PWM2             0x110    //J6 AO PWM2

#define	Q_OFFSET_AIO4_Ain_1            0x112    //J7 AI temperature channel 1
#define	Q_OFFSET_AIO4_Ain_2            0x114    //J7 AI temperature channel 2
#define	Q_OFFSET_AIO4_Ain_3            0x116    //J7 AI temperature channel 3
#define	Q_OFFSET_AIO4_Ain_4            0x118    //J7 AI temperature channel 4
#define	Q_OFFSET_AIO4_Ain_5            0x11A    //J7 AI temperature channel 5
#define	Q_OFFSET_AIO4_Ain_6            0x11C    //J7 AI temperature channel 6
#define	Q_OFFSET_AIO4_Ain_7            0x11E    //J7 AI temperature channel 7
#define	Q_OFFSET_AIO4_Ain_8            0x120    //J7 AI temperature channel 8
#define	Q_OFFSET_AIO4_Ain_9            0x122    //J7 AI Voltage or Current channel 1
#define	Q_OFFSET_AIO4_Ain_10           0x124    //J7 AI Voltage or Current channel 2
#define	Q_OFFSET_AIO4_Ain_11           0x126    //J7 AI Voltage or Current channel 3
#define	Q_OFFSET_AIO4_Ain_12           0x128    //J7 AI Voltage or Current channel 4
#define	Q_OFFSET_AIO4_Ain_13           0x12A    //J7 AI Voltage or Current channel 5
#define	Q_OFFSET_AIO4_Ain_14           0x12C    //J7 AI Voltage or Current channel 6
#define	Q_OFFSET_AIO4_Ain_15           0x12E    //J7 AI Voltage or Current channel 7
#define	Q_OFFSET_AIO4_Ain_16           0x130    //J7 AI Voltage or Current channel 8
#define	Q_OFFSET_AIO4_PWM1             0x132    //J7 AO PWM1
#define	Q_OFFSET_AIO4_PWM2             0x134    //J7 AO PWM2

#define	Q_OFFSET_AIO1_SAMP_MODE        0x136    //AIO J1 sampling mode
#define	Q_OFFSET_AIO2_SAMP_MODE        0x138    //AIO J2 sampling mode
#define	Q_OFFSET_AIO3_SAMP_MODE        0x13A    //AIO J6 sampling mode
#define	Q_OFFSET_AIO4_SAMP_MODE        0x13C    //AIO J7 sampling mode
#define	Q_OFFSET_MVB_STAT              0x13E    //MVB state
#define	Q_OFFSET_MVB_DATA              0x140    //MVB data
#define Q_OFFSET_Spare1                0x142
#define Q_OFFSET_Spare2                0x144
#define Q_OFFSET_Spare3                0X146
#define Q_OFFSET_Spare4                0x148
#define Q_OFFSET_Spare5                0x14A
#define Q_OFFSET_Spare6                0x14C

#define SDIO_AIO_SAMP1_BASE            0x200    //sampling current size 512Byte
#define SDIO_AIO_SAMP2_BASE            0x400    //sampling current size 512Byte
#define SDIO_AIO_SAMP3_BASE            0x600    //sampling current size 512Byte
#define SDIO_AIO_SAMP4_BASE            0x800    //sampling current size 64Byte

#define  REG_WRT        0x00
#define  BIT_CLR        0x01
#define  BIT_SET        0x02

#define  CARDNAME       7
#define  CARDNUM        11
#define  FPGA_WTENABLE  0x55AA  

#define  NOPOWERSUP     0x0
#define  POWER110V      0x1
#define  POWER24V       0x2
#define  ERRORPOWERSUP  0x3

#define  NOCARDINSERT     0x0
#define  SELFCHECKING     0x1
#define  SELFCHECKFAILED  0x2
#define  SELFCHECKSUCC    0x3

#define fpga_spi_rd(ofs, sz, buf)      KWT_FPGA_SpiDev_Read(ofs, sz, buf)
#define fpga_spi_wt(ofs, sz, op, buf)  KWT_FPGA_SpiDev_Write(ofs, sz, op, buf)
#define fpga_sdio_rd(ofs, sz, buf)     KWT_FPGA_SdioDev_Read(ofs, sz, buf)
#define fpga_sdio_wt(ofs, sz, buf)     KWT_FPGA_SdioDev_Write(ofs, sz, buf)

void fpgaIdentSwHighVer(U16 *high_ver);
void fpgaIdentSwMidVer(U16 *mid_ver);
void fpgaIdentSwLowVer(U16 *low_ver);

void fpgaSpare1(U16 *spare1);
void fpgaSpare2(U16 *spare2);
void fpgaSpare3(U16 *spare3);
void fpgaSpare4(U16 *spare4);
void fpgaSpare5(U16 *spare5);
void fpgaSpare6(U16 *spare6);


extern U8 card_online_state[CARD_MAX_NUM];

void fpgaPeriphResetPeriph(U16 Peripheral);
void fpgaPeriphResetActive(void);

// Common AIO DIO API
void fpgaWtEnable(void);
void fpgaWtDisable(void);
void fpgagetcardonlinestate(U8 *card_online);
void fpgadiocardoutputenable(EN_CARD_DIONUM cardnum, U16 able);

//AIO API
void fpga_aio1_modeset(U16 mode);
void fpga_aio2_modeset(U16 mode);
void fpga_aio3_modeset(U16 mode);
void fpga_aio4_modeset(U16 mode);

void fpga_aio1_gettmp(EN_AIO_FPGA_CHN fpgachn, U16 *tmp_value);
void fpga_aio2_gettmp(EN_AIO_FPGA_CHN fpgachn, U16 *tmp_value);
void fpga_aio3_gettmp(EN_AIO_FPGA_CHN fpgachn, U16 *tmp_value);
void fpga_aio4_gettmp(EN_AIO_FPGA_CHN fpgachn, U16 *tmp_value);

void fpga_aio1_getvc(EN_AIO_FPGA_CHN fpgachn, U16 *vc_value);
void fpga_aio2_getvc(EN_AIO_FPGA_CHN fpgachn, U16 *vc_value);
void fpga_aio3_getvc(EN_AIO_FPGA_CHN fpgachn, U16 *vc_value);
void fpga_aio4_getvc(EN_AIO_FPGA_CHN fpgachn, U16 *vc_value);

void fpga_aio_getcoreboardtmp(EN_AIO_FPGA_CHN fpgachn, U16 *core_tmp);
void fpga_aio_setcorepwmduty(EN_AIO_PWM pwmchn,U8 dutycycle);
INT_X KWT_DIO_SetCoreWdg();

void fpga_aio_setaio1pwmduty(EN_AIO_PWM pwmchn,U8 dutycycle);
void fpga_aio_setaio2pwmduty(EN_AIO_PWM pwmchn,U8 dutycycle);
void fpga_aio_setaio3pwmduty(EN_AIO_PWM pwmchn,U8 dutycycle);
void fpga_aio_setaio4pwmduty(EN_AIO_PWM pwmchn,U8 dutycycle);
void fpga_aio_getvc(SDIO_AIO_SAMP_GRP_EN fpgachn, U16 *vc_value);

#endif








