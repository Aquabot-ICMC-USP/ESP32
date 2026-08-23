# ESP-IDF VSCode Setup Tutorial
https://www.youtube.com/watch?v=y2pIqbZa-iA

# LoraGPSSender

ESP-IDF port of the original Arduino sketch: reads a NEO-M9N GPS over UART,
parses `$GxGGA` NMEA sentences by hand (no GPS library), and sends the
latest latitude/longitude/timestamp over a DX-LR02 LoRa module once a second.

## Wiring

```
LoRa DX-LR02  TXD -> ESP32 GPIO12 (UART2 RX)
LoRa DX-LR02  RXD -> ESP32 GPIO13 (UART2 TX)
LoRa DX-LR02  VCC -> separate 3.3V/5V supply (or cap across VCC/GND)
LoRa DX-LR02  GND -> GND (common with ESP32)

GPS NEO-M9N   TX  -> ESP32 GPIO16 (UART1 RX)
GPS NEO-M9N   RX  -> ESP32 GPIO17 (UART1 TX)
GPS NEO-M9N   VCC -> 3.3V
GPS NEO-M9N   GND -> GND
```

UART0 is left free for USB/console output.

## Build and Flash

```
. $HOME/.espressif/v6.1-beta1/esp-idf/export.sh
idf.py set-target esp32
idf.py -p PORT flash monitor
```

(To exit the serial monitor, type `Ctrl-]`.)
