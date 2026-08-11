#include <stdio.h>
#include "driver/uart.h"

#define UART_PORT UART_NUM_0
#define BUF_SIZE 1024

uint8_t buffer[BUF_SIZE];

void app_main(void)
{
    uart_config_t uart_config = {
    .baud_rate = 115200,
    .data_bits = UART_DATA_8_BITS,
    .parity = UART_PARITY_DISABLE,
    .stop_bits = UART_STOP_BITS_1,
    .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    };
    ESP_ERROR_CHECK(uart_param_config(UART_PORT, &uart_config));
    
    ESP_ERROR_CHECK(uart_driver_install(
        UART_PORT,
        BUF_SIZE * 2,
        0,
        0,
        NULL,
        0
        ));

    while (1)
    {
        int len = uart_read_bytes(
            UART_PORT,
            buffer,
            BUF_SIZE,
            pdMS_TO_TICKS(1000)
        );

        if (len > 0)
        {
            printf("Received %d bytes\n", len);

            uart_write_bytes(UART_PORT, buffer, len);
        }
    }

}