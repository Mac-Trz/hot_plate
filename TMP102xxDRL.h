/*s
 * TMP102xxDRL.h
 *
 *  Created on: Nov 7, 2024
 *      Author: mac
 */
#include "stm32f1xx_hal.h"

#ifndef INC_TMP102XXDRL_H_
#define INC_TMP102XXDRL_H_


#define TMP_102_ADDR 146// (addo is at vcc level so addres is 0x49)*2
#define INIT_REG_HIGH 0b01100000
#define INIT_REG_LOW  0b10110000

#define TEMP_REG 0
#define CONF_REG 1



float get_temp();
HAL_StatusTypeDef is_termom();
HAL_StatusTypeDef init_temp();
uint16_t temp_read_reg(uint8_t reg_addr);

#endif /* INC_TMP102XXDRL_H_ */
