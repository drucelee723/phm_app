/**
 * @file
 * @brief               Header file for fpga reg
 * @par "Archive:"      EC1_LIB_GLIB_VRS00736
 * @par "Standard:"     SM-TU-07P, rev. 1
 * @par "File:"         fpga_reg.h
 * @par "Charset:"      US-ASCII
 * @par "Copyright:"    Kingway Railway Ltd
 */

//---------------------------------------------------------------------------
// EC1 C0 System headers inclusions
//---------------------------------------------------------------------------
#include <assert.h>
#include "fpga_reg.h"
#include "log.h"
//---------------------------------------------------------------------------
// EC1 C1 User headers inclusions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C2 Private symbolic constants definitions
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// EC1 C3 Private parametrized macros definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C4 Private types definitions
//---------------------------------------------------------------------------


//---------------------------------------------------------------------------
// EC1 C5A Global variables definitions
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C5B Private variables definitions
//---------------------------------------------------------------------------
T_FPGA_REG tFPGAReg;
//---------------------------------------------------------------------------
T_FPGA_REG * const pfpgaRegBase = &tFPGAReg;
// EC1 C6 Private inline functions definitions
//---------------------------------------------------------------------------
char cardname[CARDNUM][CARDNAME] = {
  "CardA1","CardA2",
  "CardB1","CardB2","CardB3","CardB4",
  "CardC1","CardC2","CardC3","CardC4",
  "CardD1"
  };
  
//---------------------------------------------------------------------------
// EC1 C7 Private functions prototypes
//---------------------------------------------------------------------------

//---------------------------------------------------------------------------
// EC1 C8A Global functions definitions
//---------------------------------------------------------------------------


// void fpgaBasicRegUpdate(void)
// {
//   fpga_spi_rd(Q_OFFSET_sw_ver_0,sizeof(T_FPGA_REG),&tFPGAReg);
// }

void fpgaIdentSwHighVer(U16 *high_ver)
{
  fpga_spi_rd(Q_OFFSET_sw_ver_0, 4, high_ver);
}

void fpgaIdentSwMidVer(U16 *mid_ver)
{
  fpga_spi_rd(Q_OFFSET_sw_ver_1, 4, mid_ver);
}

void fpgaIdentSwLowVer(U16 *low_ver)
{
  fpga_spi_rd(Q_OFFSET_sw_ver_2, 4, low_ver);
}

//test spare 
void fpgaSpare1(U16 *spare1){
  fpga_spi_rd(Q_OFFSET_Spare1, 4, spare1);
}

void fpgaSpare2(U16 *spare2){
  fpga_spi_rd(Q_OFFSET_Spare2, 4, spare2);
}

void fpgaSpare3(U16 *spare3){
  fpga_spi_rd(Q_OFFSET_Spare3, 4, spare3);
}

void fpgaSpare4(U16 *spare4){
  fpga_spi_rd(Q_OFFSET_Spare4, 4, spare4);
}

void fpgaSpare5(U16 *spare5){
  fpga_spi_rd(Q_OFFSET_Spare5, 4, spare5);
}

void fpgaSpare6(U16 *spare6){
  fpga_spi_rd(Q_OFFSET_Spare6, 4, spare6);
}

/**
 * @brief check fpga global enable status
 * @return U16 bEnable
 */
U16 fpgaCheckGlobalEnable(void)
{
  U16 bEnable;

  if (pfpgaRegBase->t_global_enable.bit.b_Enable == 1)
  {
    bEnable = 1;
  }
  else
  {
    bEnable = 0;
  }

  return bEnable;
}

void fpgaGlobalEnable(void)
{
  pfpgaRegBase->t_global_enable.bit.b_Enable = 1;
  fpga_spi_wt(Q_OFFSET_global_enable, 2, REG_WRT, &tFPGAReg.t_global_enable.all);
}


void fpgaGlobalDisable(void)
{
  tFPGAReg.t_global_enable.bit.b_Enable = 0;
  fpga_spi_wt(Q_OFFSET_global_enable, 2, REG_WRT, &tFPGAReg.t_global_enable.all);
}
/**
 * @brief WatchDog reset with writing 0x55AA
 */
void fpgaWdtReset(void)
{
  pfpgaRegBase->n_wdt_rst = 0x55AA;
  fpga_spi_wt(Q_OFFSET_wdt_rst, 2, REG_WRT, &pfpgaRegBase->n_wdt_rst);
}

/**
 * @brief set ARM WatchDog period
 * @param[in] wdtPeriod: WDT period, unit: 1 us, max value is 1.024 ms
 * @return void
 */
void fpgaWdtPeriodSet(U16 wdtPeriod)
{
  pfpgaRegBase->n_wdt_prd = wdtPeriod & 0x03FF;
  fpga_spi_wt(Q_OFFSET_wdt_prd, 2, REG_WRT, &pfpgaRegBase->n_wdt_prd);
}

/**
 * @brief write 5AA5, FPGA will automatically generate a pulse reset signal
 */
void fpgaPeriphResetPeriph(U16 Peripheral)
{
//   pfpgaRegBase->n_rst_periph = Peripheral;
//   fpga_spi_wt(Q_OFFSET_rst_periph, 2, REG_WRT, &pfpgaRegBase->n_rst_periph);
}

/**
 * @brief write 5AA5, FPGA will automatically generate a pulse reset signal
 */
void fpgaPeriphResetActive(void)
{
  pfpgaRegBase->n_rst_active = 0x5AA5;
  fpga_spi_wt(Q_OFFSET_rst_active, 2, REG_WRT, &pfpgaRegBase->n_rst_active);
}

/**
 * @brief Check FPGA work or not
 * @return fpga heart beat number
 */
U16 fpgaHeartBeat()
{
  U16 fpga_heart_num = 0;

  fpga_spi_rd(Q_OFFSET_heart_beat, 4, &fpga_heart_num);
  return fpga_heart_num;
}

void fpgaWtEnable(void)
{
  UINT16_X globalenable,writenable;
  globalenable=1;
  writenable=FPGA_WTENABLE;
  fpga_spi_wt(Q_OFFSET_global_enable, 2, OP_REG_WRT, &globalenable);
  fpga_spi_wt(Q_OFFSET_enable_write, 2, OP_REG_WRT, &writenable);
}

void fpgaWtDisable(void)
{
  UINT16_X globalenable,writenable;
  globalenable=0;
  writenable=0;
  fpga_spi_wt(Q_OFFSET_enable_write, 2, OP_REG_WRT, &writenable);
  fpga_spi_wt(Q_OFFSET_global_enable, 2, OP_REG_WRT, &globalenable);
}

void fpga_aio1_modeset(U16 mode)
{
  fpgaWtEnable();
  fpga_spi_wt(Q_OFFSET_AIO1_SAMP_MODE, 2, OP_REG_WRT, &mode);
  fpgaWtDisable();
}

void fpga_aio2_modeset(U16 mode)
{
  fpgaWtEnable();
  fpga_spi_wt(Q_OFFSET_AIO2_SAMP_MODE, 2, OP_REG_WRT, &mode);
  fpgaWtDisable();
}

void fpga_aio3_modeset(U16 mode)
{
  fpgaWtEnable();
  fpga_spi_wt(Q_OFFSET_AIO3_SAMP_MODE, 2, OP_REG_WRT, &mode);
  fpgaWtDisable();
}

void fpga_aio4_modeset(U16 mode)
{
  fpgaWtEnable();
  fpga_spi_wt(Q_OFFSET_AIO4_SAMP_MODE, 2, OP_REG_WRT, &mode);
  fpgaWtDisable();
}

void fpga_aio1_getvc(EN_AIO_FPGA_CHN fpgachn, U16 *vc_value)
{
  U16 TEMPVAL=0;
  switch (fpgachn)
  {
    case AIO_FPGA_CHN9:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_9,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN10:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_10,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN11:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_11,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN12:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_12,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN13:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_13,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN14:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_14,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN15:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_15,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN16:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_16,  2, &TEMPVAL);
      break;
    default:
      //printf("No channel selected....\n");
      break; 
  }
    //printf("The Voltage of AI1 channel %d = %x \n",fpgachn,TEMPVAL);
    *vc_value = TEMPVAL;
}

void fpga_aio2_getvc(EN_AIO_FPGA_CHN fpgachn, U16 *vc_value)
{
  U16 TEMPVAL=0;
  switch (fpgachn)
  {
    case AIO_FPGA_CHN9:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_9,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN10:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_10,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN11:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_11,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN12:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_12,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN13:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_13,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN14:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_14,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN15:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_15,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN16:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_16,  2, &TEMPVAL);
      break;
    default:
      //printf("No channel selected....\n");
      break; 
  }
    //printf("The Voltage of AI2 channel %d = %x \n",fpgachn,TEMPVAL);
    *vc_value = TEMPVAL;
}

void fpga_aio3_getvc(EN_AIO_FPGA_CHN fpgachn, U16 *vc_value)
{
  U16 TEMPVAL=0;
  switch (fpgachn)
  {
    case AIO_FPGA_CHN9:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_9,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN10:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_10,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN11:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_11,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN12:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_12,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN13:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_13,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN14:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_14,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN15:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_15,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN16:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_16,  2, &TEMPVAL);
      break;
    default:
      //printf("No channel selected....\n");
      break; 
  }
    //printf("The Temperature of AI3 channel %d = %x \n",fpgachn,TEMPVAL);
    *vc_value = TEMPVAL;
}

void fpga_aio4_getvc(EN_AIO_FPGA_CHN fpgachn, U16 *vc_value)
{
  U16 TEMPVAL=0;
  switch (fpgachn)
  {
    case AIO_FPGA_CHN9:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_9,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN10:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_10,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN11:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_11,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN12:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_12,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN13:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_13,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN14:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_14,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN15:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_15,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN16:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_16,  2, &TEMPVAL);
      break;
    default:
      //printf("No channel selected....\n");
      break; 
  }
    //printf("The Voltage of AI4 channel %d = %x \n",fpgachn,TEMPVAL);
    *vc_value = TEMPVAL;
}

void fpga_aio1_gettmp(EN_AIO_FPGA_CHN fpgachn, U16 *tmp_value)
{
  U16 TEMPVAL=0;
  switch (fpgachn)
  {
    case AIO_FPGA_CHN1:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_1,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN2:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_2,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN3:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_3,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN4:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_4,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN5:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_5,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN6:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_6,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN7:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_7,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN8:
      fpga_spi_rd(Q_OFFSET_AIO1_Ain_8,  2, &TEMPVAL);
      break;
    default:
      printf("No channel selected...\n");
      break; 
  }
    //printf("The Temperature of AI1 channel %d = %x \n",fpgachn,TEMPVAL);
    *tmp_value = TEMPVAL;
}

void fpga_aio2_gettmp(EN_AIO_FPGA_CHN fpgachn, U16 *tmp_value)
{
  U16 TEMPVAL=0;
  switch (fpgachn)
  {
    case AIO_FPGA_CHN1:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_1,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN2:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_2,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN3:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_3,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN4:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_4,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN5:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_5,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN6:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_6,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN7:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_7,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN8:
      fpga_spi_rd(Q_OFFSET_AIO2_Ain_8,  2, &TEMPVAL);
      break;
    default:
      //printf("No channel selected....\n");
      break; 
  }
    //printf("The Temperature of AI2 channel %d = %x \n",fpgachn,TEMPVAL);
    *tmp_value = TEMPVAL;
}

void fpga_aio3_gettmp(EN_AIO_FPGA_CHN fpgachn, U16 *tmp_value)
{
  U16 TEMPVAL=0;
  switch (fpgachn)
  {
    case AIO_FPGA_CHN1:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_1,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN2:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_2,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN3:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_3,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN4:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_4,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN5:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_5,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN6:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_6,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN7:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_7,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN8:
      fpga_spi_rd(Q_OFFSET_AIO3_Ain_8,  2, &TEMPVAL);
      break;
    default:
      //printf("No channel selected....\n");
      break; 
  }
    //printf("The Temperature of AI3 channel %d = %x \n",fpgachn,TEMPVAL);
    *tmp_value = TEMPVAL;
}

void fpga_aio4_gettmp(EN_AIO_FPGA_CHN fpgachn, U16 *tmp_value)
{
  U16 TEMPVAL=0;
  switch (fpgachn)
  {
    case AIO_FPGA_CHN1:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_1,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN2:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_2,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN3:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_3,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN4:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_4,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN5:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_5,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN6:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_6,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN7:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_7,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN8:
      fpga_spi_rd(Q_OFFSET_AIO4_Ain_8,  2, &TEMPVAL);
      break;
    default:
      //printf("No channel selected....\n");
      break; 
  }
    //printf("The Temperature of AI4 channel %d = %x \n",fpgachn,TEMPVAL);
    *tmp_value = TEMPVAL;
}

void fpgagetcardonlinestate(U8 *card_online)
{
  U16 i, ret, cardstate = 0;
  fpga_spi_rd(Q_OFFSET_CARD_STAT, 2, &cardstate); //CARD_STAT 0x22
  if (cardstate != 0)
  {
      for (i = 0; i < CARDNUM; i++)
      {
        ret = (cardstate >> i) & 0x1;
        if (ret == 1)
        {
          card_online[i] = ret;
          printf("The %s is online\n", cardname[i]);
        }
        else
        {
          card_online[i] = ret;
        }
      }
  }
  else
  {
      printf("There is no card online...\n");
  }
}

void fpga_aio_getcoreboardtmp(EN_AIO_FPGA_CHN fpgachn, U16 *core_tmp)
{
  U16 TEMPVAL=0;
  switch (fpgachn)
  {
    case AIO_FPGA_CHN1:
      fpga_spi_rd(Q_OFFSET_C1_Ain_1,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN2:
      fpga_spi_rd(Q_OFFSET_C1_Ain_2,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN3:
      fpga_spi_rd(Q_OFFSET_C1_Ain_3,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN4:
      fpga_spi_rd(Q_OFFSET_C1_Ain_4,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN5:
      fpga_spi_rd(Q_OFFSET_C1_Ain_5,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN6:
      fpga_spi_rd(Q_OFFSET_C1_Ain_6,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN7:
      fpga_spi_rd(Q_OFFSET_C1_Ain_7,  2, &TEMPVAL);
      break;
    case AIO_FPGA_CHN8:
      fpga_spi_rd(Q_OFFSET_C1_Ain_8,  2, &TEMPVAL);
      break;
    default:
      //printf("No channel selected....\n");
      break; 
  }
    //printf("The Temperature of core board channel %d = %x \n",fpgachn,TEMPVAL);
    *core_tmp = TEMPVAL;
}

void fpga_aio_setaio1pwmduty(EN_AIO_PWM pwmchn,U8 dutycycle)
{
  U16 gain = 0;
  gain = dutycycle * 100;

  fpgaWtEnable();
  if(pwmchn == AIO_PWM1)
  {
    fpga_spi_wt(Q_OFFSET_AIO1_PWM1, 2, OP_REG_WRT, &gain);
  }
  else
  {
    fpga_spi_wt(Q_OFFSET_AIO1_PWM2, 2, OP_REG_WRT, &gain);
  }

  fpgaWtDisable();
}

void fpga_aio_setaio2pwmduty(EN_AIO_PWM pwmchn,U8 dutycycle)
{
  U16 gain = 0;
  gain = dutycycle * 100;

  fpgaWtEnable();
  if(pwmchn == AIO_PWM1)
  {
    fpga_spi_wt(Q_OFFSET_AIO2_PWM1, 2, OP_REG_WRT, &gain);
  }
  else
  {
    fpga_spi_wt(Q_OFFSET_AIO2_PWM2, 2, OP_REG_WRT, &gain);
  }

  fpgaWtDisable();
}

void fpga_aio_setaio3pwmduty(EN_AIO_PWM pwmchn,U8 dutycycle)
{
  U16 gain = 0;
  gain = dutycycle * 100;

  fpgaWtEnable();
  if(pwmchn == AIO_PWM1)
  {
    fpga_spi_wt(Q_OFFSET_AIO3_PWM1, 2, OP_REG_WRT, &gain);
  }
  else
  {
    fpga_spi_wt(Q_OFFSET_AIO3_PWM2, 2, OP_REG_WRT, &gain);
  }

  fpgaWtDisable();
}

void fpga_aio_setaio4pwmduty(EN_AIO_PWM pwmchn,U8 dutycycle)
{
  U16 gain = 0;
  gain = dutycycle * 100;

  fpgaWtEnable();
  if(pwmchn == AIO_PWM1)
  {
    fpga_spi_wt(Q_OFFSET_AIO4_PWM1, 2, OP_REG_WRT, &gain);
  }
  else
  {
    fpga_spi_wt(Q_OFFSET_AIO4_PWM2, 2, OP_REG_WRT, &gain);
  }

  fpgaWtDisable();
}

void fpga_aio_setcorepwmduty(EN_AIO_PWM pwmchn,U8 dutycycle)
{
  U16 gain = 0;
  gain = dutycycle * 100;

  fpgaWtEnable();
  if(pwmchn == AIO_PWM1)
  {
    fpga_spi_wt(Q_OFFSET_C1_PWM_1, 2, OP_REG_WRT, &gain);
  }
  else
  {
    fpga_spi_wt(Q_OFFSET_C1_PWM_2, 2, OP_REG_WRT, &gain);
  }

  fpgaWtDisable();
}

U16 tmp_val[2000] = {0};
#define SDIO_RDNUMS 10
void fpga_aio_getvc(SDIO_AIO_SAMP_GRP_EN fpgachn, U16 *vc_value)
{

  // memset(tmp_val, 0, sizeof(tmp_val));
  // U16 tmp_val[2000] = {0};
  assert(vc_value != NULL);

  switch (fpgachn)
  {
    case SDIO_AIO_SAMP_chn1:
        for (int i = 0; i < SDIO_RDNUMS; i++) {
          fpga_sdio_rd(0x100+i, 400, tmp_val+i*200); 
        } 
        break;
    case SDIO_AIO_SAMP_chn2:
        for (int i = 0; i < SDIO_RDNUMS; i++) {
          fpga_sdio_rd(0x200+i, 400, tmp_val+i*200); 
        } 
        break;
    case SDIO_AIO_SAMP_chn3:
        for (int i = 0; i < SDIO_RDNUMS; i++) {
          fpga_sdio_rd(0x300+i, 400, tmp_val+i*200); 
        } 
        break;
    case SDIO_AIO_SAMP_chn4:
        for (int i = 0; i < SDIO_RDNUMS; i++) {
          fpga_sdio_rd(0x400+i, 400, tmp_val+i*200); 
        } 
        break;
    case SDIO_AIO_SAMP_chn5:
        for (int i = 0; i < SDIO_RDNUMS; i++) {
          fpga_sdio_rd(0x500+i, 400, tmp_val+i*200); 
        } 
        break;
    case SDIO_AIO_SAMP_chn6:
        for (int i = 0; i < SDIO_RDNUMS; i++) {
          fpga_sdio_rd(0x600+i, 400, tmp_val+i*200); 
        } 
        break;
    case SDIO_AIO_SAMP_chn7:
        for (int i = 0; i < SDIO_RDNUMS; i++) {
          fpga_sdio_rd(0x700+i, 400, tmp_val+i*200); 
        } 
        break;
    case SDIO_AIO_SAMP_chn8:
        for (int i = 0; i < SDIO_RDNUMS; i++) {
          fpga_sdio_rd(0x800+i, 400, tmp_val+i*200); 
        } 
        break;
    default:
        break;
  }
  memcpy((void *)vc_value, tmp_val, sizeof(tmp_val));
}