#include "iemd_dacq.h"
#include <stdio.h>
#include "BH1750.h"
#include "dma.h"
#include "gpio.h"
#include "i2c.h"
#include "main.h"
#include "usart.h"

BH1750_device_t *test_dev = NULL;

int IEMD_DACQ_Init(void) {
    test_dev = BH1750_create(&hi2c3, 0);

    HAL_StatusTypeDef err = BH1750_init(test_dev);
    printf("BH1750 init device: %d\r\n", err);
    return 0;
}

void IEMD_DACQ_Start(void) {
    while (1) {
        BH1750_get_lumen(test_dev);
        static uint32_t i = 0;
        int lux = test_dev->value;
        printf("N: %ld, Lux: %d\r\n", i++, lux);
        HAL_Delay(500);

        int period = 1000 / lux;
        if (period <= 0) period = 1;
        HAL_GPIO_TogglePin(LED_GPIO_Port, LED_Pin);
        HAL_Delay(period);
    }
}

int _write(int file, char *ptr, int len) {
    (void)file;  // hack for fix warning - unused int file.
    HAL_UART_Transmit(&huart2, (uint8_t *)ptr, len, 1000);
    return len;
}