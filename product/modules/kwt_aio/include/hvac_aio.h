#include <unistd.h>
#include <stdio.h>
#include <comm_def.h>
#include "../../../hal/fpga_reg/include/fpga_reg.h"

typedef enum {
    SAMP_MODE_V,
    SAMP_MODE_C,
} AIO_SAMP_MODE_EN;

/**
 * @brief Get card online state
 * @param [in] card_online pointer to each card online
 * @return VOID_X 
 */
VOID_X KWT_AI_GetCardState(U8 *card_online);

/**
 * @brief Set AIO1 Voltage/Current mode
 * @return VOID_X 
 */
VOID_X KWT_AI_SetAio1SampModeSwitch(U8 mode_value);

/**
 * @brief Set AIO2 Voltage/Current mode
 * @return VOID_X 
 */
VOID_X KWT_AI_SetAio2SampModeSwitch(U8 mode_value);

/**
 * @brief Set AIO3 Voltage/Current mode
 * @return VOID_X 
 */
VOID_X KWT_AI_SetAio3SampModeSwitch(U8 mode_value);

/**
 * @brief Set AIO4 Voltage/Current mode
 * @return VOID_X 
 */
VOID_X KWT_AI_SetAio4SampModeSwitch(U8 mode_value);

/**
 * @brief Get temperature value for AIO1 each channel
 * @param [out] tmp_value pointer to AIO1 each channel(chn1 ~ 8)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio1Tmp(F32 *tmp_value);

/**
 * @brief Get temperature value for AIO2 each channel
 * @param [out] tmp_value pointer to AIO2 each channel(chn1 ~ 8)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio2Tmp(F32 *tmp_value);

/**
 * @brief Get temperature value for AIO3 each channel
 * @param [out] tmp_value pointer to AIO3 each channel(chn1 ~ 8)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio3Tmp(F32 *tmp_value);

/**
 * @brief Get temperature value for AIO4 each channel
 * @param [out] tmp_value pointer to AIO4 each channel(chn1 ~ 8)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio4Tmp(F32 *tmp_value);

/**
 * @brief Get voltage/current value for AIO1 each channel
 * @param [in] vc_mode voltage/current mode enable
 * @param [out] vc_value pointer to AIO1 each channel(chn9 ~ 16)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio1Vc(AIO_SAMP_MODE_EN vc_mode, F32 *vc_value);

/**
 * @brief Get voltage/current value for AIO2 each channel
 * @param [in] vc_mode voltage/current mode enable
 * @param [out] vc_value pointer to AIO2 each channel(chn9 ~ 16)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio2Vc(AIO_SAMP_MODE_EN vc_mode, F32 *vc_value);

/**
 * @brief Get voltage/current value for AIO3 each channel
 * @param [in] vc_mode voltage/current mode enable
 * @param [out] vc_value pointer to AIO3 each channel(chn9 ~ 16)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio3Vc(AIO_SAMP_MODE_EN vc_mode, F32 *vc_value);

/**
 * @brief Get voltage/current value for AIO4 each channel
 * @param [in] vc_mode voltage/current mode enable
 * @param [out] vc_value pointer to AIO4 each channel(chn9 ~ 16)
 * @return VOID_X 
 */
VOID_X KWT_AI_GetAio4Vc(AIO_SAMP_MODE_EN vc_mode, F32 *vc_value);

/**
 * @brief Get temperature value for core each channel
 * @param core_tmp pointer to core each channel
 * @return VOID_X 
 */
VOID_X KWT_AI_GetCoreTmp(F32 *core_temp);

/**
 * @brief Set core board PWM duty 
 * @param [in] pwmchn pwm channel enum
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return VOID_X
 */
VOID_X KWT_AO_SetCorePWMDuty(EN_AIO_PWM pwmchn, UINT8_X dutycycle);

/**
 * @brief Set AIO1 PWM
 * @param [in] pwmchn pwm channel enum
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return VOID_X 
 */
VOID_X KWT_AO_SetAIO1PWMDuty(EN_AIO_PWM pwmchn, UINT8_X dutycycle);

/**
 * @brief Set AIO2 PWM
 * @param [in] pwmchn pwm channel enum
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return VOID_X 
 */
VOID_X KWT_AO_SetAIO2PWMDuty(EN_AIO_PWM pwmchn, UINT8_X dutycycle);

/**
 * @brief Set AIO3 PWM
 * @param [in] pwmchn pwm channel enum
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return VOID_X 
 */
VOID_X KWT_AO_SetAIO3PWMDuty(EN_AIO_PWM pwmchn, UINT8_X dutycycle);

/**
 * @brief Set AIO4 PWM
 * @param [in] pwmchn pwm channel enum
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return VOID_X 
 */
VOID_X KWT_AO_SetAIO4PWMDuty(EN_AIO_PWM pwmchn, UINT8_X dutycycle);

/**
 * @brief AI voltage/current sample mode switch
 * @param [in] aio_chn each AIO board sample VC channel
 * @param [in] chn_vc_mode AIO_SAMP_MODE_EN enum
 * @return 0 if success; -1 if failed 
 */
INT_X KWT_AI_SwitchVc(UINT16_X aio_vc_chn, AIO_SAMP_MODE_EN chn_vc_mode);

/**
 * @brief AIO sample mode init for test
 * @return VOID_X 
 */
VOID_X KWT_AIO_Init();

VOID_X KWT_AIO_DeInit(VOID_X);

/**
 * @brief Get the tmp value for each cardC AIO or core board
 * @param [in] aio_chn each AIO or core board sample tmp channel
 * @param [out] tmp_value pointer to get the temp value
 * @return 0 if success; -1 if failed 
 */
INT_X KWT_AI_GetTmp(UINT16_X aio_chn, U16 *tmp_value);

/**
 * @brief Get the Voltage or Current values for PHM board
 * @param [in] aio_num SDIO_AIO_SAMP_GRP_EN enum
 * @param [in] chn_vc_mode AIO_SAMP_MODE_EN enum
 * @param [out] vc_value pointer to data buffer
 * @return 0 if success; -1 if failed
 */
INT_X PHM_AI_GetVc(SDIO_AIO_SAMP_GRP_EN aio_num, AIO_SAMP_MODE_EN chn_vc_mode, I16 *vc_value);

/**
 * @brief Set AO pwm value for each cardC AIO board
 * @param [in] pwmchn pointer to the channel pwm of each AIO board
 * @param [in] dutycycle pwm duty cycle, value[0~100]
 * @return 0 if success; -1 if failed
 */
INT_X KWT_AO_SetPWMDuty(UINT16_X pwm_chn, UINT8_X dutycycle);
