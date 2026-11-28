/*
 * as5600.c
 *
 *  Created on: Nov 28, 2026
 *      Author: dhruvilshukla
 */

#include "as5600.h"

#define AS5600_ADDR       (0x36 << 1)   // 7-bit address 0x36, shifted for HAL
#define AS5600_REG_RAW_HI 0x0C          // RAW ANGLE high byte (0x0D = low byte)

HAL_StatusTypeDef as5600_init(I2C_HandleTypeDef *hi2c)
{
    return HAL_I2C_IsDeviceReady(hi2c, AS5600_ADDR, 3, 10);
}

HAL_StatusTypeDef as5600_read_raw(I2C_HandleTypeDef *hi2c, uint16_t *raw)
{
    uint8_t buf[2];
    HAL_StatusTypeDef s = HAL_I2C_Mem_Read(hi2c, AS5600_ADDR, AS5600_REG_RAW_HI,
                                           I2C_MEMADD_SIZE_8BIT, buf, 2, 5);
    if (s == HAL_OK)
        *raw = ((uint16_t)(buf[0] & 0x0F) << 8) | buf[1];
    return s;
}

float as5600_read_deg(I2C_HandleTypeDef *hi2c, uint16_t zero_raw)
{
    uint16_t raw;
    if (as5600_read_raw(hi2c, &raw) != HAL_OK)
        return -999.0f;

    float deg = ((int32_t)raw - (int32_t)zero_raw) * (360.0f / 4096.0f);
    if (deg > 180.0f)  deg -= 360.0f;
    if (deg < -180.0f) deg += 360.0f;
    return deg;
}

