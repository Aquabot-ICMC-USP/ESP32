#include "lora.h"

#include <stdio.h>

#include "driver/uart.h"
#include "esp_log.h"

static const char *TAG = "lora";

#define LORA_UART_PORT UART_NUM_2
#define LORA_RX_PIN    12   // ESP32 RX  <-  LoRa module TXD
#define LORA_TX_PIN    13   // ESP32 TX  ->  LoRa module RXD
#define LORA_BAUD      9600

#define UART_BUF_SIZE  1024

void lora_init(void)
{
    uart_config_t uart_config = {
        .baud_rate = LORA_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_driver_install(LORA_UART_PORT, UART_BUF_SIZE, UART_BUF_SIZE, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(LORA_UART_PORT, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(LORA_UART_PORT, LORA_TX_PIN, LORA_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
}

void lora_send(const char *data, size_t len)
{
    int written = uart_write_bytes(LORA_UART_PORT, data, len);
    if (written != (int)len) {
        ESP_LOGW(TAG, "wrote %d/%d bytes", written, (int)len);
    }
}

void lora_poll_echo(void)
{
    uint8_t chunk[UART_BUF_SIZE];
    int len = uart_read_bytes(LORA_UART_PORT, chunk, sizeof(chunk), 0);
    if (len > 0) {
        fwrite(chunk, 1, len, stdout);
    }
}
