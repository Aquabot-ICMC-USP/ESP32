#pragma once

#include <stddef.h>

// DX-LR02 LoRa module driver: owns UART2, sends payloads, and echoes back
// anything the module reports for debugging.
//
// Wiring:
//   LoRa DX-LR02  TXD -> ESP32 GPIO12 (UART2 RX)
//   LoRa DX-LR02  RXD -> ESP32 GPIO13 (UART2 TX)
//   LoRa DX-LR02  VCC -> separate 3.3V/5V supply (or cap across VCC/GND)
//   LoRa DX-LR02  GND -> GND (common with ESP32)

// Configures UART2 for the LoRa module. Call once at startup.
void lora_init(void);

// Transmits len bytes of data over the LoRa link.
void lora_send(const char *data, size_t len);

// Reads whatever bytes the LoRa module has sent back and echoes them to
// stdout, for debugging. Non-blocking; call frequently from the main loop.
void lora_poll_echo(void);
