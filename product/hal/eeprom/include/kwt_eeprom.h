/**
 * @file kwt_eeprom.h
 * @author liuguangyu@inovance.com
 * @brief EEPROM interface header
 * @version 0.1
 * @date 2023-01-16
 */

#include "comm_def.h"

/**
 * @brief Eeprom messages read
 * @param [in] offset eeprom register address
 * @param [out] rx_buf user recv messages buffer
 * @param [in] size data len (max 256)
 * @return 0 if messages read success, else -1
 */
INT_X KWT_EEPROM_ReadData(const UINT_X offset, CHAR_X *rx_buf, INT_X size);

/**
 * @brief Eeprom messages write
 * @param [in] offset eeprom register address
 * @param [in] tx_buf user send messages buffer
 * @param [in] size data len (max 256)
 * @return 0 if messages write success, else -1
 */
INT_X KWT_EEPROM_WriteData(const UINT_X offset, CHAR_X *tx_buf, INT_X size);

/**
 * @brief Eeprom init
 * @return 0 if eeprom device open success, else -1 
 */
INT_X KWT_EEPROM_Init();

/**
 * @brief Eeprom deinit
 * @return none
 */
VOID_X KWT_EEPROM_DeInit();