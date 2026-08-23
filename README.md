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
LoRa DX-LR02  GND -> GND (common wisource $HOME/.espressif/v6.1-beta1/esp-idf/export.sh
th ESP32)

GPS NEO-M9N   TX  -> ESP32 GPIO16 (UART1 RX)
GPS NEO-M9N   RX  -> ESP32 GPIO17 (UART1 TX)
GPS NEO-M9N   VCC -> 3.3V
GPS NEO-M9N   GND -> GND
```

UART0 is left free for USB/console output.

OBS: PORT has the form /dev/ttyUSB0 or COM3.

## Build and Flash

```
. $HOME/.espressif/v6.1-beta1/esp-idf/export.sh
idf.py set-target esp32
idf.py -p PORT flash monitor
```

(To exit the serial monitor, type `Ctrl-]`.)

## On-Flash Packet Logging

Every sent LoRa packet is also appended to `packets.log` on a dedicated
flash partition (`storage`, FAT + wear-leveling, 2MB — see `partitions.csv`
and `components/datalog`), so the data survives power loss.

### Reading the log

The full log is dumped to the serial console on every boot, before normal
GPS/LoRa operation starts:

```
source $HOME/.espressif/v6.1-beta1/esp-idf/export.sh
idf.py -p PORT monitor
```

Reset/power-cycle the board while the monitor is open to see it. Each
boot's entries are separated by a `----- BOOT -----` marker. To save the
dump to a file instead of just watching it scroll by:

```
idf.py -p PORT monitor | tee ~/aquabot_log.txt
```

### Resetting the log

Logging stops (with a one-time warning) once the `storage` partition fills
(~2-3 days of continuous logging). To wipe just the log between missions,
without reflashing the app:

```
source $HOME/.espressif/v6.1-beta1/esp-idf/export.sh
python $IDF_PATH/components/partition_table/parttool.py -p PORT erase_partition --partition-name=storage
```

(`idf.py -p PORT erase-flash` wipes the whole chip, app included — only use
that if you're reflashing anyway.)

### Taking a memory snapshot

```
source $HOME/.espressif/v6.1-beta1/esp-idf/export.sh
esptool.py -p PORT read_flash 0x110000 0x200000 storage_dump.bin
```
Open the .bin file using VSCode "HEX" extension
