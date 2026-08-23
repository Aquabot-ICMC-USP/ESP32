#pragma once

// NEO-M9N GPS module driver: owns UART1, parses $GxGGA NMEA sentences,
// and exposes the last known fix.
//
// Wiring:
//   GPS NEO-M9N   TX  -> ESP32 GPIO16 (UART1 RX)
//   GPS NEO-M9N   RX  -> ESP32 GPIO17 (UART1 TX)
//   GPS NEO-M9N   VCC -> 3.3V
//   GPS NEO-M9N   GND -> GND

typedef struct {
    char lat[16];
    char lon[16];
    char time[16];
} gps_fix_t;

// Configures UART1 for the GPS module. Call once at startup.
void gps_init(void);

// Reads whatever GPS bytes are available and feeds complete NMEA lines to
// the parser, updating the last known fix. Non-blocking; call frequently
// from the main loop.
void gps_poll(void);

// Copies the last known fix into *out. Fields are empty strings until the
// first valid fix is parsed.
void gps_get_fix(gps_fix_t *out);
