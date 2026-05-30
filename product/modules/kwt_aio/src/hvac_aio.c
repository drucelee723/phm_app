#include "log.h"
#include "../include/hvac_aio.h"
#include "kwt_iniparse.h"
#include "kwt_gpio.h"
//#include "aiodef.h"

//volatile UINT16_X nCardCAi[ARRAY64];  //C1AI,C2AI,C3AI
//volatile UINT16_X nCardCAo[CAO_SIZE];  //C1AO,C2AO,C3AO

#define B1AI_TMP_IDX    0
#define B2AI_TMP_IDX    1
#define B3AI_TMP_IDX    2
#define B1AI_VC_IDX     3
#define B2AI_VC_IDX     4
#define B3AI_VC_IDX     5
#define COREAI_TMP_IDX  6

#define B1AO_PWM_IDX    0
#define B2AO_PWM_IDX    1
#define B3AO_PWM_IDX    2

U8 card_online_state[CARD_MAX_NUM] = {0};
/**
 * @brief Get card online state
 * @param [in] card_online pointer to each card online
 * @return VOID_X 
 */
VOID_X KWT_AIO_GetCardState(U8 *card_online)
{
    fpgagetcardonlinestate(card_online);
}

/**
 * @brief Set AIO1 Voltage/Current mode
 * @return VOID_X 
 */
VOID_X KWT_AI_SetAio1SampModeSwitch(U8 mode_value)
{
    INT_X vc_mode;
    INT_X mode_en = 0xff;
    UINT16_X set_mode;
    CHAR_X mode_buf[16] = {'\0'};
    INT_X ret;
    INT_X fpga_ok;

    (mode_value == 0xff) ? 0xff : 0x00;

    KWT_INIParse_GetInt(INI_FILE_NAME, "slave_aio_sample_mode", "aio1_samp_mode", &vc_mode);
    if (mode_value != vc_mode) {
        // vc_mode |= mode_value;
        sprintf(mode_buf, "%d", mode_value);
        //Set the actual sample mode value for kwt_config.ini
        ret = KWT_INIParse_SetKey(INI_FILE_NAME, "slave_aio_sample_mode", "aio1_samp_mode", mode_buf);
        if (ret < 0) {
            fprintf(stderr, "%s[%d]: Failed to set aio1_samp_mode\n", __func__, __LINE__);
        }
        else {
            fprintf(stdout, "%s[%d]: Set aio1_samp_mode = %s\n", __func__, __LINE__, mode_buf);
            vc_mode = mode_value;
            // Sync kwt_config.ini into flash
            system("sync");
            usleep(10000);
        }
    } else {
        fprintf(stdout, "aio1_samp_mode is matched with mode_value\n");
        vc_mode = mode_value;
    }

    // FPGA reset for PI3 enabled before Ai sample is changed mode
    KWT_GPIO_Set_Mult(8, 3, 1);
    ret = KWT_GPIO_Set_Val(8, 3, 0);
    threadDelay(100);
    ret = KWT_GPIO_Set_Val(8, 3, 1);
    if (ret < 0)
        fprintf(stderr, "Failed to reset FPGA\n");

    sleep(3);   //wait FPGA bootup normally
    // Check FPGA reset success or not
    KWT_GPIO_Set_Mult(8, 2, 0);
    KWT_GPIO_Get_Val(8, 2, &fpga_ok);
    if (fpga_ok != 1) {
        fprintf(stderr, "FPGA reloading failed\n");
    } else {
        fprintf(stdout, "FPGA reloading success\n");
    }

    //Get the final fpga register AIO1_SAMP_MODE
    set_mode = mode_en << 8 | vc_mode;
    printf("%s[%d] set_mode=%#x\n", __func__, __LINE__, set_mode);
    fpga_aio1_modeset(set_mode);
    //printf("Set AIO1 card sample mode done ..\n");
}

/**
 * @brief Set AIO2 Voltage/Current mode
 * @return VOID_X 
 */
VOID_X KWT_AI_SetAio2SampModeSwitch(U8 mode_value)
{
    INT_X vc_mode;
    INT_X mode_en = 0xff;
    UINT16_X set_mode;
    CHAR_X mode_buf[16] = {'\0'};
    INT_X ret;
    INT_X fpga_ok;

    (mode_value == 0xff) ? 0xff : 0x00;

    KWT_INIParse_GetInt(INI_FILE_NAME, "slave_aio_sample_mode", "aio2_samp_mode", &vc_mode);
    if (mode_value != vc_mode) {
        // vc_mode |= mode_value;
        sprintf(mode_buf, "%d", mode_value);
        //Set the actual sample mode value for kwt_config.ini
        ret = KWT_INIParse_SetKey(INI_FILE_NAME, "slave_aio_sample_mode", "aio2_samp_mode", mode_buf);
        if (ret < 0) 
            fprintf(stderr, "%s[%d]: Failed to set aio2_samp_mode\n", __func__, __LINE__);
        else {
            fprintf(stdout, "%s[%d]: Set aio2_samp_mode = %s\n", __func__, __LINE__, mode_buf);
            vc_mode = mode_value;
            // Sync kwt_config.ini into flash
            system("sync");
            usleep(10000);
        }
    } else {
        fprintf(stdout, "aio2_samp_mode is matched with mode_value\n");
        vc_mode = mode_value;
    }

    // FPGA reset for PI3 enabled before Ai sample is changed mode
    KWT_GPIO_Set_Mult(8, 3, 1);
    ret = KWT_GPIO_Set_Val(8, 3, 0);
    threadDelay(100);
    ret = KWT_GPIO_Set_Val(8, 3, 1);
    if (ret < 0)
        fprintf(stderr, "Failed to reset FPGA\n");

    sleep(3);
    // Check FPGA reset success or not
    KWT_GPIO_Set_Mult(8, 2, 0);
    KWT_GPIO_Get_Val(8, 2, &fpga_ok);
    if (fpga_ok != 1) {
        fprintf(stderr, "FPGA reloading failed\n");
    } else {
        fprintf(stdout, "FPGA reloading success\n");
    }
    
    set_mode = mode_en << 8 | vc_mode;
    printf("%s[%d] set_mode=%#x\n", __func__, __LINE__, set_mode);
    fpga_aio2_modeset(set_mode);
    //printf("Set AIO2 card sample mode done ..\n");
}

/**
 * @brief Set AIO3 Voltage/Current mode
 * @return VOID_X 
 */
VOID_X KWT_AI_SetAio3SampModeSwitch(U8 mode_value)
{
    INT_X vc_mode;
    INT_X mode_en = 0xff;
    UINT16_X set_mode;
    CHAR_X mode_buf[16] = {'\0'};
    INT_X ret;
    INT_X fpga_ok;

    (mode_value == 0xff) ? 0xff : 0x00;

    KWT_INIParse_GetInt(INI_FILE_NAME, "slave_aio_sample_mode", "aio3_samp_mode", &vc_mode);
    if (mode_value != vc_mode) {
        // vc_mode |= mode_value;
        sprintf(mode_buf, "%d", mode_value);
        //Set the actual sample mode value for kwt_config.ini
        ret = KWT_INIParse_SetKey(INI_FILE_NAME, "slave_aio_sample_mode", "aio3_samp_mode", mode_buf);
        if (ret < 0) 
            fprintf(stderr, "%s[%d]: Failed to set aio3_samp_mode\n", __func__, __LINE__);
        else {
            fprintf(stdout, "%s[%d]: Set aio3_samp_mode = %s\n", __func__, __LINE__, mode_buf);
            vc_mode = mode_value;
            // Sync kwt_config.ini into flash
            system("sync");
            usleep(10000);
        }
    } else {
        fprintf(stdout, "aio3_samp_mode is matched with mode_value\n");
        vc_mode = mode_value;
    }

    // FPGA reset for PI3 enabled before Ai sample is changed mode
    KWT_GPIO_Set_Mult(8, 3, 1);
    ret = KWT_GPIO_Set_Val(8, 3, 0);
    threadDelay(100);
    ret = KWT_GPIO_Set_Val(8, 3, 1);
    if (ret < 0)
        fprintf(stderr, "Failed to reset FPGA\n");

    sleep(3);
    // Check FPGA reset success or not
    KWT_GPIO_Set_Mult(8, 2, 0);
    KWT_GPIO_Get_Val(8, 2, &fpga_ok);
    if (fpga_ok != 1) {
        fprintf(stderr, "FPGA reloading failed\n");
    } else {
        fprintf(stdout, "FPGA reloading success\n");
    }

    set_mode = mode_en << 8 | vc_mode;
    printf("%s[%d] set_mode=%#x\n", __func__, __LINE__, set_mode);
    fpga_aio3_modeset(set_mode);
    //printf("Set AIO3 card sample mode done ..\n");
}

/**
 * @brief Set AIO4 Voltage/Current mode
 * @return VOID_X 
 */
VOID_X KWT_AI_SetAio4SampModeSwitch(U8 mode_value)
{
    INT_X vc_mode;
    INT_X mode_en = 0xff;
    UINT16_X set_mode;
    CHAR_X mode_buf[16] = {'\0'};
    INT_X ret;
    INT_X fpga_ok;

    (mode_value == 0xff) ? 0xff : 0x00;

    KWT_INIParse_GetInt(INI_FILE_NAME, "slave_aio_sample_mode", "aio4_samp_mode", &vc_mode);
    if (mode_value != vc_mode) {
        // vc_mode |= mode_value;
        sprintf(mode_buf, "%d", mode_value);
        //Set the actual sample mode value for kwt_config.ini
        ret = KWT_INIParse_SetKey(INI_FILE_NAME, "slave_aio_sample_mode", "aio4_samp_mode", mode_buf);
        if (ret < 0) 
            fprintf(stderr, "%s[%d]: Failed to set aio4_samp_mode\n", __func__, __LINE__);
        else {
            fprintf(stdout, "%s[%d]: Set aio4_samp_mode = %s\n", __func__, __LINE__, mode_buf);
            vc_mode = mode_value;
            // Sync kwt_config.ini into flash
            system("sync");
            usleep(10000);
        }
    } else {
        fprintf(stdout, "aio4_samp_mode is matched with mode_value\n");
        vc_mode = mode_value;
    }

    // FPGA reset for PI3 enabled before Ai sample is changed mode
    KWT_GPIO_Set_Mult(8, 3, 1);
    ret = KWT_GPIO_Set_Val(8, 3, 0);
    threadDelay(100);
    ret = KWT_GPIO_Set_Val(8, 3, 1);
    if (ret < 0)
        fprintf(stderr, "Failed to reset FPGA\n");

    sleep(3);
    // Check FPGA reset success or not for PI2
    KWT_GPIO_Set_Mult(8, 2, 0);
    KWT_GPIO_Get_Val(8, 2, &fpga_ok);
    if (fpga_ok != 1) {
        fprintf(stderr, "FPGA reloading failed\n");
    } else {
        fprintf(stdout, "FPGA reloading success\n");
    }

    set_mode = mode_en << 8 | vc_mode;
    printf("%s[%d] set_mode=%#x\n", __func__, __LINE__, set_mode);
    fpga_aio4_modeset(set_mode);
    //printf("Set AIO4 card sample mode done ..\n");
}

static VOID_X KWT_AI_SetAio1SampMode(void)
{
    UINT8_X vc_mode;
    UINT8_X mode_en = 0xff;
    UINT16_X set_mode;

    KWT_INIParse_GetInt(INI_FILE_NAME, "slave_aio_sample_mode", "aio1_samp_mode", &vc_mode);
    set_mode = mode_en << 8 | vc_mode;

    printf("kwt:%s[%d] set_mode=%#x\n", __func__, __LINE__, set_mode);
    fpga_aio1_modeset(set_mode);
    //printf("Set AIO1 card sample mode done ..\n");
}

static VOID_X KWT_AI_SetAio2SampMode(void)
{
    UINT8_X vc_mode;
    UINT8_X mode_en = 0xff;
    UINT16_X set_mode;

    KWT_INIParse_GetInt(INI_FILE_NAME, "slave_aio_sample_mode", "aio2_samp_mode", &vc_mode);
    set_mode = mode_en << 8 | vc_mode;
    printf("kwt:%s[%d] set_mode=%#x\n", __func__, __LINE__, set_mode);
    fpga_aio2_modeset(set_mode);
    //printf("Set AIO2 card sample mode done ..\n");
}

static VOID_X KWT_AI_SetAio3SampMode(void)
{
    UINT8_X vc_mode;
    UINT8_X mode_en = 0xff;
    UINT16_X set_mode;

    KWT_INIParse_GetInt(INI_FILE_NAME, "slave_aio_sample_mode", "aio3_samp_mode", &vc_mode);
    set_mode = mode_en << 8 | vc_mode;
    printf("kwt:%s[%d] set_mode=%#x\n", __func__, __LINE__, set_mode);
    fpga_aio3_modeset(set_mode);
    //printf("Set AIO3 card sample mode done ..\n");
}

static VOID_X KWT_AI_SetAio4SampMode(void)
{
    UINT8_X vc_mode;
    UINT8_X mode_en = 0xff;
    UINT16_X set_mode;

    KWT_INIParse_GetInt(INI_FILE_NAME, "slave_aio_sample_mode", "aio4_samp_mode", &vc_mode);
    set_mode = mode_en << 8 | vc_mode;
    printf("kwt:%s[%d] set_mode=%#x\n", __func__, __LINE__, set_mode);
    fpga_aio4_modeset(set_mode);
    //printf("Set AIO4 card sample mode done ..\n");
}

/**
 * @brief Get temperature value for AIO1 each channel
 * @param [out] tmp_value pointer to AIO1 each channel(chn1 ~ 8)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio1Tmp(F32 *tmp_value)
{
    U8 chn;
    U16 aio1_tmp_get_raw[8] = {0};
    F32 aio1_tmp_get[8] = {0};

    for (chn = 0; chn < 8; chn++) {
        fpga_aio1_gettmp(chn, &aio1_tmp_get_raw[chn]);      //AIO1(chn1 ~ 8)
        if ((aio1_tmp_get_raw[chn] >> 0xf) != 0) {
            aio1_tmp_get[chn] = -(((~aio1_tmp_get_raw[chn] & 0xfff)+1) * 0.1);
        } else {
            aio1_tmp_get[chn] = (aio1_tmp_get_raw[chn] & 0xfff) * 0.1;
        }

        tmp_value[chn] = aio1_tmp_get[chn];
    }
}

/**
 * @brief Get temperature value for AIO2 each channel
 * @param [out] tmp_value pointer to AIO2 each channel(chn1 ~ 8)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio2Tmp(F32 *tmp_value)
{
    U8 chn;
    U16 aio2_tmp_get_raw[8] = {0};
    F32 aio2_tmp_get[8] = {0};

    for (chn = 0; chn < 8; chn++) {
        fpga_aio2_gettmp(chn, &aio2_tmp_get_raw[chn]);      //AIO2(chn1 ~ 8)
        if ((aio2_tmp_get_raw[chn] >> 0xf) != 0) {
            aio2_tmp_get[chn] = -(((~aio2_tmp_get_raw[chn] & 0xfff)+1) * 0.1);
        } else {
            aio2_tmp_get[chn] = (aio2_tmp_get_raw[chn] & 0xfff) * 0.1;
        }

        tmp_value[chn] = aio2_tmp_get[chn];
    }
}

/**
 * @brief Get temperature value for AIO3 each channel
 * @param [out] tmp_value pointer to AIO3 each channel(chn1 ~ 8)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio3Tmp(F32 *tmp_value)
{
    U8 chn;
    U16 aio3_tmp_get_raw[8] = {0};
    F32 aio3_tmp_get[8] = {0};

    for (chn = 0; chn < 8; chn++) {
        fpga_aio3_gettmp(chn, &aio3_tmp_get_raw[chn]);      //AIO3(chn1 ~ 8)
        if ((aio3_tmp_get_raw[chn] >> 0xf) != 0) {
            aio3_tmp_get[chn] = -(((~aio3_tmp_get_raw[chn] & 0xfff)+1) * 0.1);
        } else {
            aio3_tmp_get[chn] = (aio3_tmp_get_raw[chn] & 0xfff) * 0.1;
        }

        tmp_value[chn] = aio3_tmp_get[chn];
    }
}

/**
 * @brief Get temperature value for AIO4 each channel
 * @param [out] tmp_value pointer to AIO4 each channel(chn1 ~ 8)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio4Tmp(F32 *tmp_value)
{
    U8 chn;
    U16 aio4_tmp_get_raw[8] = {0};
    F32 aio4_tmp_get[8] = {0};

    for (chn = 0; chn < 8; chn++) {
        fpga_aio4_gettmp(chn, &aio4_tmp_get_raw[chn]);      //AIO4(chn1 ~ 8)
        if ((aio4_tmp_get_raw[chn] >> 0xf) != 0) {
            aio4_tmp_get[chn] = -(((~aio4_tmp_get_raw[chn] & 0xfff)+1) * 0.1);
        } else {
            aio4_tmp_get[chn] = (aio4_tmp_get_raw[chn] & 0xfff) * 0.1;
        }

        tmp_value[chn] = aio4_tmp_get[chn];
    }
}

/**
 * @brief Get voltage/current value for AIO1 each channel
 * @param [in] vc_mode voltage/current mode enable
 * @param [out] vc_value pointer to AIO1 each channel(chn9 ~ 16)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio1Vc(AIO_SAMP_MODE_EN vc_mode, F32 *vc_value)
{
    U8 chn;
    U16 aio1_vc_get_raw[8] = {0};
    F32 aio1_vc_get[8] = {0};

    for (chn = 0; chn < 8; chn++) {
        fpga_aio1_getvc(chn + 8, &aio1_vc_get_raw[chn]); //AIO1(chn9 ~ 16) voltage(1)/current(0) sample
        if (vc_mode == SAMP_MODE_C)
            aio1_vc_get[chn] = (aio1_vc_get_raw[chn] / (4095 * 0.47 * 250)) * 2.5 * 1000;   //Unit(mA)
        else
            aio1_vc_get[chn] = (aio1_vc_get_raw[chn] / (4095 * 0.235)) * 2.5;      //Unit(V)

        vc_value[chn] = aio1_vc_get[chn];
    }
}

/**
 * @brief Get voltage/current value for AIO2 each channel
 * @param [in] vc_mode voltage/current mode enable
 * @param [out] vc_value pointer to AIO2 each channel(chn9 ~ 16)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio2Vc(AIO_SAMP_MODE_EN vc_mode, F32 *vc_value)
{
    U8 chn;
    U16 aio2_vc_get_raw[8] = {0};
    F32 aio2_vc_get[8] = {0};

    for (chn = 0; chn < 8; chn++) {
        fpga_aio2_getvc(chn + 8, &aio2_vc_get_raw[chn]); //AIO2(chn9 ~ 16) voltage(1)/current(0) sample
        if (vc_mode == SAMP_MODE_C)
            aio2_vc_get[chn] = (aio2_vc_get_raw[chn] / (4095 * 0.47 * 250)) * 2.5 * 1000;   //Unit(mA)
        else
            aio2_vc_get[chn] = (aio2_vc_get_raw[chn] / (4095 * 0.235)) * 2.5;      //Unit(V)

        vc_value[chn] = aio2_vc_get[chn];
    }
}

/**
 * @brief Get voltage/current value for AIO3 each channel
 * @param [in] vc_mode voltage/current mode enable
 * @param [out] vc_value pointer to AIO3 each channel(chn9 ~ 16)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio3Vc(AIO_SAMP_MODE_EN vc_mode, F32 *vc_value)
{
    U8 chn;
    U16 aio3_vc_get_raw[8] = {0};
    F32 aio3_vc_get[8] = {0};

    for (chn = 0; chn < 8; chn++) {
        fpga_aio3_getvc(chn + 8, &aio3_vc_get_raw[chn]); //AIO3(chn9 ~ 16) voltage(1)/current(0) sample
        if (vc_mode == SAMP_MODE_C)
            aio3_vc_get[chn] = (aio3_vc_get_raw[chn] / (4095 * 0.47 * 250)) * 2.5 * 1000;   //Unit(mA)
        else
            aio3_vc_get[chn] = (aio3_vc_get_raw[chn] / (4095 * 0.235)) * 2.5;      //Unit(V)

        vc_value[chn] = aio3_vc_get[chn];
    }
}

/**
 * @brief Get voltage/current value for AIO4 each channel
 * @param [in] vc_mode voltage/current mode enable
 * @param [out] vc_value pointer to AIO4 each channel(chn9 ~ 16)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio4Vc(AIO_SAMP_MODE_EN vc_mode, F32 *vc_value)
{
    U8 chn;
    U16 aio4_vc_get_raw[8] = {0};
    F32 aio4_vc_get[8] = {0};

    for (chn = 0; chn < 8; chn++) {
        fpga_aio4_getvc(chn + 8, &aio4_vc_get_raw[chn]); //AIO4(chn9 ~ 16) voltage(1)/current(0) sample
        if (vc_mode == SAMP_MODE_C)
            aio4_vc_get[chn] = (aio4_vc_get_raw[chn] / (4095 * 0.47 * 250)) * 2.5 * 1000;   //Unit(mA)
        else
            aio4_vc_get[chn] = (aio4_vc_get_raw[chn] / (4095 * 0.235)) * 2.5;      //Unit(V)

        vc_value[chn] = aio4_vc_get[chn];
    }
}

/**
 * @brief Get temperature value for core each channel
 * @param core_tmp pointer to core each channel
 * @return VOID_X 
 */
VOID_X KWT_AI_GetCoreTmp(F32 *core_tmp)
{
    U8 chn;
    U16 core_tmp_get_raw[4] = {0};
    F32 core_tmp_get[4] = {0};

    for (chn = 0; chn < 4; chn++)
    {
        fpga_aio_getcoreboardtmp(chn, &core_tmp_get_raw[chn]);
        if ((core_tmp_get_raw[chn] >> 0xf) != 0) {
            core_tmp_get[chn] = -(((~core_tmp_get_raw[chn] & 0xfff)+1) * 0.1);
        } else {
          core_tmp_get[chn] = (core_tmp_get_raw[chn] & 0xfff) * 0.1;
        }

        core_tmp[chn] = core_tmp_get[chn];
    }
}

/**
 * @brief Get core board power check
 * @return POWER_CHECK_EN
 */
UINT8_X KWT_AI_CorePowerCheck(VOID_X)
{
    U16 aio_power_sys;
    U8 power_range;

    fpga_aio_getcoreboardtmp(AIO_FPGA_CHN5, &aio_power_sys);
    power_range = aio_power_sys >> 8 & 0x3;

    return (CARD_DIO_PWR_CHK_EN)power_range;
}

/**
 * @brief Set AIO1 PWM
 * @param [in] pwmchn pwm channel enum
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return VOID_X 
 */
VOID_X KWT_AO_SetAIO1PWMDuty(EN_AIO_PWM pwmchn, UINT8_X dutycycle)
{
    fpga_aio_setaio1pwmduty(pwmchn,dutycycle);
}

/**
 * @brief Set AIO2 PWM
 * @param [in] pwmchn pwm channel enum
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return VOID_X 
 */
VOID_X KWT_AO_SetAIO2PWMDuty(EN_AIO_PWM pwmchn, UINT8_X dutycycle)
{
    fpga_aio_setaio2pwmduty(pwmchn,dutycycle);
}

/**
 * @brief Set AIO3 PWM
 * @param [in] pwmchn pwm channel enum
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return VOID_X 
 */
VOID_X KWT_AO_SetAIO3PWMDuty(EN_AIO_PWM pwmchn, UINT8_X dutycycle)
{
    fpga_aio_setaio3pwmduty(pwmchn,dutycycle);
}

/**
 * @brief Set AIO4 PWM
 * @param [in] pwmchn pwm channel enum
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return VOID_X 
 */
VOID_X KWT_AO_SetAIO4PWMDuty(EN_AIO_PWM pwmchn, UINT8_X dutycycle)
{
    fpga_aio_setaio4pwmduty(pwmchn,dutycycle);
}

/**
 * @brief Set core board PWM duty 
 * @param [in] pwmchn pwm channel enum
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return VOID_X
 */
VOID_X KWT_AO_SetCorePWMDuty(EN_AIO_PWM pwmchn, UINT8_X dutycycle)
{
    fpga_aio_setcorepwmduty(pwmchn, dutycycle);
}

static INT_X KWT_AI_SetChnSampMode(UINT16_X aio_chn, AIO_SAMP_MODE_EN chn_mode)
{
    UINT16_X offset, chn_val, card_num = 0; 
    UINT8_X mode_en = 0xff;
    UINT16_X set_mode;

    // offset = (U16 *)aio_chn - (U16 *)nCardCAi;
    offset = aio_chn;
    card_num = offset / 8;

    chn_val = (chn_mode << (offset % 8)) & 0xff;
    set_mode = mode_en << 8 | chn_val;

    // printf("kwt:%s[%d] set_mode=%#x\n", __func__, __LINE__, set_mode);
    if (card_online_state[CARD_C1] == 1)
    {
        fpga_aio1_modeset(set_mode);
    } 
    if (card_online_state[CARD_C3] == 1)
    {
        fpga_aio3_modeset(set_mode);
    } 
    if (card_online_state[CARD_C4] == 1)
    {
        fpga_aio4_modeset(set_mode);
    }

    return KWT_OK;
}

/**
 * @brief AI voltage/current sample mode switch
 * @param [in] aio_chn each AIO board sample VC channel
 * @param [in] chn_vc_mode AIO_SAMP_MODE_EN enum
 * @return 0 if success; -1 if failed 
 */
INT_X KWT_AI_SwitchVc(UINT16_X aio_vc_chn, AIO_SAMP_MODE_EN chn_vc_mode)
{
    INT_X ret = 0;

    ret = KWT_AI_SetChnSampMode(aio_vc_chn, chn_vc_mode);
    if (ret < 0) {
        fprintf(stderr, "%s[%d]: Failed to set AI VC sample mode\n", __func__, __LINE__);
        return KWT_ERR;
    }

    // printf("AIO module init done...\n");
    return KWT_OK;
}

/**
 * @brief AIO sample mode init for test
 * @return VOID_X 
 */
VOID_X KWT_AIO_Init()
{
    KWT_AI_SetAio1SampMode();   //default sample mode
    KWT_AI_SetAio2SampMode();   //default sample mode
    KWT_AI_SetAio3SampMode();   //default sample mode
    KWT_AI_SetAio4SampMode();   //default sample mode
    KWT_AIO_GetCardState(card_online_state);
    printf("AIO module init done...\n");
}

VOID_X KWT_AIO_DeInit(VOID_X)
{
    //printf("The AIO module deinit done...\n");
}

/**
 * @brief Get the tmp value for each cardC AIO or core board
 * @param [in] aio_chn each AIO or core board sample tmp channel
 * @param [out] tmp_value pointer to get the NTC Rt value
 * @return 0 if success; -1 if failed 
 */
U16 aio1_tmp_get_raw[8] = {0}, aio3_tmp_get_raw[8] = {0}, aio4_tmp_get_raw[8] = {0};

INT_X KWT_AI_GetTmp(UINT16_X aio_chn, U16 *tmp_value)
{
    UINT16_X offset, chn_tmp = 0, card_num = 0; 
    // U16 aio1_tmp_get_raw[8] = {0}, aio3_tmp_get_raw[8] = {0}, aio4_tmp_get_raw[8] = {0};
    F32 aio1_tmp_get[8] = {0}, aio3_tmp_get[8] = {0}, aio4_tmp_get[8] = {0};
    U16 core_tmp_get_raw[4] = {0};
    F32 core_tmp_get[4] = {0};
    F32 ntc_tmp = 0;
    U32 ntc_Rt = 0;
    F32 X_mid = 0;
    F32 PT100_Rt = 0;
    F32 PT100_tmp = 0;

    offset = aio_chn;
    card_num = offset / 8; 
    chn_tmp = offset % 8;

    if (tmp_value == NULL) {
        fprintf(stderr, "Failed to get temp pointer addr\n");
        return KWT_ERR;
    }

    if (card_num == COREAI_TMP_IDX) //coreboard tmp sample
    {    
        fpga_aio_getcoreboardtmp(chn_tmp, &core_tmp_get_raw[chn_tmp]);
        if (core_tmp_get_raw[chn_tmp] == 0xfff)
            *tmp_value = 0xfff * 1000;
        else
        { 
            float f = (float)core_tmp_get_raw[chn_tmp];
            ntc_tmp = ((f * 5.0 / 4095.0) + (3.04 / 14.577)) * 14.557 / 34.557;
            ntc_Rt = (U32)((90.0 * ntc_tmp * 1000.0) / (20 - (9.0 * ntc_tmp)));

            *tmp_value = ntc_Rt;
        }
    }
    // printf("card_online_state[CARD_C1]=%d,aio_chn=%d\n",card_online_state[CARD_C1],aio_chn);
    if (card_online_state[CARD_C1] == 1&& aio_chn<=7 )
    {
        fpga_aio1_gettmp(chn_tmp, &aio1_tmp_get_raw[chn_tmp]); // AIO1(chn1 ~ 8)
        if (aio1_tmp_get_raw[chn_tmp] == 0xfff)
            *tmp_value = 0xfff * 1000;
        else
        { 
            float f = (float)aio1_tmp_get_raw[chn_tmp];
            // ntc_tmp = ((f * 5.0 / 4095.0) + (3.04 / 14.577)) * 14.557 / 34.557;
            // ntc_Rt = (U32)((90.0 * ntc_tmp * 1000.0) / (20 - (9.0 * ntc_tmp)));
 
            // *tmp_value = ntc_Rt;
            // X_mid = ((f * 2.5 / 4095.0) + (2.16 / 1.5398)) * 1.5398 / 13.5398; //284.46948994815285307020783172573
            // // printf("X_mid = %f\n", X_mid);
            // PT100_Rt = ((28.6 * X_mid) / (60.0 - 15.2 * X_mid));
            // // printf("PT100_Rt = %d\n", PT100_Rt);
            // PT100_tmp = (2.55866 * PT100_Rt * 1000 - 255.86572);
            // // printf("PT100_tmp = %f\n", PT100_tmp);
            // *tmp_value = (U16)(PT100_tmp + 50);
            f = f/4095.0*5.0;
            PT100_tmp = 10.03*f*f + 145.53*f-52.075;
            *tmp_value = (U16)(PT100_tmp + 50);

        }
    }
    if (card_online_state[CARD_C3] == 1 && (aio_chn>7 && aio_chn<=15))
    {
        fpga_aio3_gettmp(chn_tmp, &aio3_tmp_get_raw[chn_tmp]); // AIO3(chn1 ~ 8)
        // printf("aio3_tmp_get_raw[%d] = %d\n", chn_tmp, aio3_tmp_get_raw[chn_tmp]);
        if (aio3_tmp_get_raw[chn_tmp] == 0xfff)
            *tmp_value = 0xfff * 10;
        else
        { 
            float f = (float)aio3_tmp_get_raw[chn_tmp];
            
            // ntc_tmp = ((f * 5.0 / 4095.0) + (3.04 / 14.577)) * 14.557 / 34.557;
            // ntc_Rt = (U32)((90.0 * ntc_tmp * 1000.0) / (20 - (9.0 * ntc_tmp)));

            // *tmp_value = ntc_Rt;
            // X_mid = ((f * 5 / 4095.0) + (2.16 / 1.5398)) * 1.5398 / 13.5398;
            // printf("X_mid = %f\n", X_mid);
            // PT100_Rt = ((28.6 * X_mid) / (60.0 - 15.2 * X_mid));
            // printf("PT100_Rt = %d\n", PT100_Rt);
            // PT100_tmp = (2.55866 * PT100_Rt * 1000 - 255.86572); //Unit(°C)
            // printf("PT100_tmp = %f\n", PT100_tmp); 
            // X_mid = f * 5.0/4095.0;
            // PT100_tmp = (1.5692f * X_mid * X_mid + 59.489f * X_mid - 47.995f);//0.358974358974359
            // *tmp_value = (U16)(PT100_tmp + 50);
            // X_mid = ((f * 2.5 / 4095.0) + (2.16 / 1.5398)) * 1.5398 / 13.5398;
            // PT100_Rt = ((28.6 * X_mid * 1000 ) / (60.0 - 15.2 * X_mid));
            // PT100_tmp = (2.55866 * PT100_Rt - 255.86572);
            // *tmp_value = PT100_tmp;
            // X_mid = ((f * 2.5 / 4095.0) + (2.16 / 1.5398)) * 1.5398 / 13.5398; //284.46948994815285307020783172573
            // // printf("X_mid = %f\n", X_mid);
            // PT100_Rt = ((28.6 * X_mid) / (60.0 - 15.2 * X_mid));
            // // printf("PT100_Rt = %d\n", PT100_Rt);
            // PT100_tmp = (2.55866 * PT100_Rt * 1000 - 255.86572);
            // // printf("PT100_tmp = %f\n", PT100_tmp);
            // *tmp_value = (U16)(PT100_tmp + 50);
            f = f/4095.0*5.0;
            PT100_tmp = 10.03*f*f + 145.53*f-52.075;
            *tmp_value = (U16)(PT100_tmp + 50);

        }
        
    }
    if (card_online_state[CARD_C4] == 1)
    {
        fpga_aio4_gettmp(chn_tmp, &aio4_tmp_get_raw[chn_tmp]); // AIO4(chn1 ~ 8)
        if (aio4_tmp_get_raw[chn_tmp] == 0xfff)
            *tmp_value = 0xfff * 1000;
        else
        {   
            float f = (float)aio4_tmp_get_raw[chn_tmp];
            // ntc_tmp = ((f * 5.0 / 4095.0) + (3.04 / 14.577)) * 14.557 / 34.557;
            // ntc_Rt = (U32)((90.0 * ntc_tmp * 1000.0) / (20 - (9.0 * ntc_tmp)));

            // *tmp_value = ntc_Rt;

            // X_mid = ((f * 2.5 / 4095.0) + (2.16 / 1.5398)) * 1.5398 / 13.5398;
            // // printf("X_mid = %f\n", X_mid);
            // PT100_Rt = ((28.6 * X_mid) / (60.0 - 15.2 * X_mid));
            // // printf("PT100_Rt = %d\n", PT100_Rt);
            // PT100_tmp = (2.55866 * PT100_Rt * 1000 - 255.86572);
            // // printf("PT100_tmp = %f\n", PT100_tmp);
            // *tmp_value = (U16)(PT100_tmp + 50);
            f = f/4095.0*5.0;
            PT100_tmp = 10.03*f*f + 145.53*f-52.075;
            *tmp_value = (U16)(PT100_tmp + 50);

        }
    }

    return KWT_OK;
}

/**
 * @brief Set AO pwm value for each cardC AIO board
 * @param [in] pwmchn each AIO board AO channel
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return 0 if success; -1 if failed 
 */
INT_X KWT_AO_SetPWMDuty(UINT16_X pwm_chn, UINT8_X dutycycle)
{
    UINT16_X offset, chn_pwm, card_num = 0;

    //offset = (UINT16_X *)pwm_chn - (UINT16_X *)nCardCAo;
    offset = pwm_chn;
    card_num =  offset / 2;
    chn_pwm = offset % 2;

    if (card_online_state[CARD_C1] == 1)
    {
        if (card_num == B1AO_PWM_IDX || card_num == B2AO_PWM_IDX || card_num == B3AO_PWM_IDX)
            fpga_aio_setaio1pwmduty(chn_pwm, dutycycle);
    }
    else if (card_online_state[CARD_C3] == 1)
    {
        if (card_num == B1AO_PWM_IDX || card_num == B2AO_PWM_IDX || card_num == B3AO_PWM_IDX)
            fpga_aio_setaio3pwmduty(chn_pwm, dutycycle);
    }
    else if (card_online_state[CARD_C4] == 1)
    {
        if (card_num == B1AO_PWM_IDX || card_num == B2AO_PWM_IDX || card_num == B3AO_PWM_IDX)
            fpga_aio_setaio4pwmduty(chn_pwm, dutycycle);
    }
    else 
    {
        fprintf(stderr, "[%s][%d]: there is no card AO online support\n", __func__, __LINE__);
        return KWT_ERR;
    }

    return KWT_OK;
}

/**
 * @brief Get the Voltage or Current values for PHM board
 * @param [in] aio_num SDIO_AIO_SAMP_GRP_EN enum
 * @param [in] chn_vc_mode AIO_SAMP_MODE_EN enum
 * @param [out] vc_value pointer to data buffer
 * @return 0 if success; -1 if failed
 */
U16 aio1_vc_get_raw[2000] = {0}, aio3_vc_get_raw[2000] = {0}, aio4_vc_get_raw[2000] = {0};

INT_X PHM_AI_GetVc(SDIO_AIO_SAMP_GRP_EN aio_num, AIO_SAMP_MODE_EN chn_vc_mode, I16 *vc_value)
{
    UINT16_X offset, chn_vc = 0, card_num = 0; 
    static I16 aio1_vc_get[2000] = {0}, aio3_vc_get[2000] = {0}, aio4_vc_get[2000] = {0};


    
    switch (aio_num)
    {
        case SDIO_AIO_SAMP_chn1:
            fpga_aio_getvc(aio_num, aio1_vc_get_raw);
            break;
        case SDIO_AIO_SAMP_chn2:
            fpga_aio_getvc(aio_num, aio1_vc_get_raw);
            break;
        case SDIO_AIO_SAMP_chn3:
            fpga_aio_getvc(aio_num, aio1_vc_get_raw);
            break;
        case SDIO_AIO_SAMP_chn4:
            fpga_aio_getvc(aio_num, aio1_vc_get_raw);
            break;
        case SDIO_AIO_SAMP_chn5:
            fpga_aio_getvc(aio_num, aio1_vc_get_raw);
            break;
        case SDIO_AIO_SAMP_chn6:
            fpga_aio_getvc(aio_num, aio1_vc_get_raw);
            break;
        case SDIO_AIO_SAMP_chn7:
            fpga_aio_getvc(aio_num, aio1_vc_get_raw);
            break;
        case SDIO_AIO_SAMP_chn8:
            fpga_aio_getvc(aio_num, aio1_vc_get_raw);
            break;
        default:
            break;
    }

    for (INT_X i = 0; i < 2000; i++) 
    {
        if (chn_vc_mode == SAMP_MODE_C){
            aio1_vc_get_raw[i] = (U16)((aio1_vc_get_raw[i]>> 8) | (aio1_vc_get_raw[i]  << 8));

            aio1_vc_get[i] = (U16)(((aio1_vc_get_raw[i] & 0xFFF)/ (4095 * 0.47 * 250)) * 2.5 * 1000 * 1000); // Unit(mA) //这个没有正负么？
        }else{
            aio1_vc_get[i] = ((aio1_vc_get_raw[i]<<8)|(aio1_vc_get_raw[i]>>8))&0x0FFF;
            // aio1_vc_get[i] = 0x356;
            aio1_vc_get[i] = ((aio1_vc_get[i] / (4096 * 0.235)) * 2.5 * 1000); 
            // printf("aio1_vc_get[%d] = %d\n", i, aio1_vc_get[i]);
            aio1_vc_get[i] = (aio1_vc_get[i] - 2500) / 0.2; //mA
            // printf("aio1_vc_get_NEW[%d] = %d\n", i, aio1_vc_get[i]);
            }// Unit(V)
    }

    
    memcpy((void *)vc_value, aio1_vc_get, sizeof(aio1_vc_get));
   
    // else
    // {
    //     fprintf(stderr, "[%s][%d]: there is no card AI online support\n", __func__, __LINE__);
    //     return KWT_ERR;
    // }

    return KWT_OK;
}