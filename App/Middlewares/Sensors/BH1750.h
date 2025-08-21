#ifndef __BH1750_H__
#define __BH1750_H__

#include <stdbool.h>
#include <stdint.h>
#include "stm32f4xx_hal.h"
#include "stm32f4xx_hal_i2c.h"

typedef struct {
    uint8_t id;

    I2C_HandleTypeDef* i2c_handle;
    uint8_t address_r;
    uint8_t address_w;

    uint16_t value;
    uint8_t buffer[2];
} BH1750_device_t;

BH1750_device_t* BH1750_create(I2C_HandleTypeDef* i2c_handle, uint8_t id);
HAL_StatusTypeDef BH1750_init(BH1750_device_t* dev);
HAL_StatusTypeDef BH1750_get_lumen(BH1750_device_t* dev);

#endif /* __BH1750_H__ */