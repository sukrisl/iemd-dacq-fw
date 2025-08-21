#include "BH1750.h"
#include <stdlib.h>

// Device address
#define BH1750_NO_GROUND_ADDR_WRITE (0x5C << 1)
#define BH1750_NO_GROUND_ADDR_READ (BH1750_NO_GROUND_ADDR_WRITE + 1)
#define BH1750_GROUND_ADDR_WRITE (0x23 << 1)
#define BH1750_GROUND_ADDR_READ (BH1750_GROUND_ADDR_WRITE + 1)

// Device registers
#define CMD_POWER_DOWN 0x00
#define CMD_POWER_ON 0x01
#define CMD_RESET 0x03
#define CMD_H_RES_MODE 0x10
#define CMD_H_RES_MODE2 0x11
#define CMD_L_RES_MODE 0x13
#define CMD_ONE_H_RES_MODE 0x20
#define CMD_ONE_H_RES_MODE2 0x21
#define CMD_ONE_L_RES_MODE 0x23
#define CMD_CNG_TIME_HIGH 0x30
#define CMD_CNG_TIME_LOW 0x60

#define CHECK_HAL(x)                 \
    do {                             \
        if ((x) != HAL_OK) return x; \
    } while (0)

static HAL_StatusTypeDef _BH1750_read(BH1750_device_t* dev) {
    CHECK_HAL(HAL_I2C_Master_Receive(dev->i2c_handle, dev->address_r, dev->buffer, 2, 10));
    return HAL_OK;
}

static HAL_StatusTypeDef _BH1750_send_command(BH1750_device_t* dev, uint8_t cmd) {
    CHECK_HAL(HAL_I2C_Master_Transmit(dev->i2c_handle, dev->address_w, &cmd, 1, 10));
    return HAL_OK;
}

BH1750_device_t* BH1750_create(I2C_HandleTypeDef* i2c_handle, uint8_t id) {
    BH1750_device_t* init = (BH1750_device_t*)calloc(1, sizeof(BH1750_device_t));
    if (init == NULL) return NULL;

    init->id = id;
    init->i2c_handle = i2c_handle;
    init->address_r = BH1750_GROUND_ADDR_READ;
    init->address_w = BH1750_GROUND_ADDR_WRITE;

    return init;
}

HAL_StatusTypeDef BH1750_init(BH1750_device_t* dev) {
    HAL_StatusTypeDef err = _BH1750_send_command(dev, CMD_POWER_ON);

    if (err != HAL_OK) {
        dev->address_r = BH1750_NO_GROUND_ADDR_WRITE;
        dev->address_w = BH1750_NO_GROUND_ADDR_READ;
        CHECK_HAL(_BH1750_send_command(dev, CMD_POWER_ON));
    }

    CHECK_HAL(_BH1750_send_command(dev, CMD_RESET));
    CHECK_HAL(_BH1750_send_command(dev, CMD_H_RES_MODE));
    return HAL_OK;
}

HAL_StatusTypeDef BH1750_convert(BH1750_device_t* dev) {
    dev->value = dev->buffer[0];
    dev->value = (dev->value << 8) | dev->buffer[1];
    dev->value /= 1.2;
    return HAL_OK;
}

HAL_StatusTypeDef BH1750_get_lumen(BH1750_device_t* dev) {
    CHECK_HAL(_BH1750_read(dev));
    CHECK_HAL(BH1750_convert(dev));
    return HAL_OK;
}