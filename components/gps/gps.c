#include "gps.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "driver/uart.h"

#define GPS_UART_PORT  UART_NUM_1
#define GPS_RX_PIN     16   // ESP32 RX  <-  GPS module TX
#define GPS_TX_PIN     17   // ESP32 TX  ->  GPS module RX
#define GPS_BAUD       38400   // NEO-M9N default baud

#define UART_BUF_SIZE      1024
#define NMEA_LINE_MAX_LEN  128

static char gps_line[NMEA_LINE_MAX_LEN];
static size_t gps_line_len = 0;

static gps_fix_t last_fix = { .lat = "", .lon = "", .time = "" };

// Converts NMEA raw coordinate (ddmm.mmmm) + hemisphere letter to decimal
// degrees, formatted into out (must hold at least 16 bytes).
static void to_decimal_degrees(const char *raw, char hemisphere, char *out, size_t out_len)
{
    if (raw[0] == '\0') {
        out[0] = '\0';
        return;
    }

    double raw_val = atof(raw);
    int degrees = (int)(raw_val / 100);
    double minutes = raw_val - (degrees * 100);
    double decimal = degrees + (minutes / 60.0);

    if (hemisphere == 'S' || hemisphere == 'W') {
        decimal = -decimal;
    }

    snprintf(out, out_len, "%.6f", decimal);
}

// Parses a single $GxGGA sentence, updates last_fix.
// Returns true if the sentence carried a valid fix.
static bool parse_gga(char *sentence)
{
    // Example: $GNGGA,123519.00,4807.038,N,01131.000,E,1,08,0.9,545.4,M,46.9,M,,*47
    char *fields[15] = {0};
    int field_count = 0;

    char *p = sentence;
    fields[field_count++] = p;
    for (; *p != '\0' && field_count < 15; p++) {
        if (*p == ',' || *p == '*') {
            *p = '\0';
            fields[field_count++] = p + 1;
        }
    }

    // fields[1] = UTC time (hhmmss.ss)
    // fields[2] = latitude, fields[3] = N/S
    // fields[4] = longitude, fields[5] = E/W
    // fields[6] = fix quality (0 = no fix)
    if (field_count < 7) {
        return false;
    }

    int fix_quality = atoi(fields[6]);
    if (fix_quality == 0 || fields[2][0] == '\0' || fields[4][0] == '\0') {
        return false;
    }

    to_decimal_degrees(fields[2], fields[3][0], last_fix.lat, sizeof(last_fix.lat));
    to_decimal_degrees(fields[4], fields[5][0], last_fix.lon, sizeof(last_fix.lon));

    // format raw hhmmss.ss -> HH:MM:SS
    const char *raw_time = fields[1];
    if (strlen(raw_time) >= 6) {
        snprintf(last_fix.time, sizeof(last_fix.time), "%.2s:%.2s:%.2s",
                 raw_time, raw_time + 2, raw_time + 4);
    }

    return true;
}

void gps_init(void)
{
    uart_config_t uart_config = {
        .baud_rate = GPS_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    ESP_ERROR_CHECK(uart_driver_install(GPS_UART_PORT, UART_BUF_SIZE, UART_BUF_SIZE, 0, NULL, 0));
    ESP_ERROR_CHECK(uart_param_config(GPS_UART_PORT, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(GPS_UART_PORT, GPS_TX_PIN, GPS_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE));
}

void gps_poll(void)
{
    uint8_t chunk[UART_BUF_SIZE];
    int len = uart_read_bytes(GPS_UART_PORT, chunk, sizeof(chunk), 0);

    for (int i = 0; i < len; i++) {
        char c = (char)chunk[i];

        if (c == '\n') {
            gps_line[gps_line_len] = '\0';
            if (strncmp(gps_line, "$GNGGA", 6) == 0 || strncmp(gps_line, "$GPGGA", 6) == 0) {
                parse_gga(gps_line);
            }
            gps_line_len = 0;
        } else if (c != '\r') {
            if (gps_line_len < sizeof(gps_line) - 1) {
                gps_line[gps_line_len++] = c;
            } else {
                // line too long (corrupt/garbage) -- drop it and resync
                gps_line_len = 0;
            }
        }
    }
}

void gps_get_fix(gps_fix_t *out)
{
    *out = last_fix;
}
