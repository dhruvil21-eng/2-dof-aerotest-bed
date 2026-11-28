/*
 * as5600.h
 *
 *  Created on: Nov 28, 2026
 *      Author: dhruvilshukla
 */

#ifndef INC_AS5600_H_
#define INC_AS5600_H_

#include <stdint.h>
#include "i2c.h"

HAL_StatusTypeDef as5600_init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef as5600_read_raw(I2C_HandleTypeDef *hi2c, uint16_t *raw);
float as5600_read_deg(I2C_HandleTypeDef *hi2c, uint16_t zero_raw);

#endif /* INC_AS5600_H_ */

