#include "iemd_dacq.h"

#include "main.h"
#include "dma.h"
#include "i2c.h"
#include "usart.h"
#include "gpio.h"
#include <stdio.h>

int IEMD_DACQ_Init(void) {
    return 0;
}


void IEMD_DACQ_Start(void) {
    while (1) {
        static uint32_t i = 0;
        printf("N: %ld\r\n", i++);
        HAL_Delay(500);
    }
}

int _write(int file, char *ptr, int len) {
    (void)file; // hack for fix warning - unused int file.
    HAL_UART_Transmit(&huart2, (uint8_t *)ptr, len, 1000);
    return len;
}