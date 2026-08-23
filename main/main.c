/* ESP32 USV comms subsystem: reads GPS fixes and sends them over LoRa.
 *
 * GPS and LoRa are separate components (components/gps, components/lora);
 * this file just wires them together. Other USV subsystems (motor control,
 * additional sensors) are expected to land as sibling components later.
 */
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_timer.h"

#include "datalog.h"
#include "gps.h"
#include "lora.h"

static const char *TAG = "lora_gps_sender";

#define SEND_INTERVAL_MS 5000

static inline int64_t millis(void)
{
    return esp_timer_get_time() / 1000;
}

void app_main(void)
{
    gps_init();
    lora_init();
    datalog_init();
    datalog_dump();

    vTaskDelay(pdMS_TO_TICKS(500));
    ESP_LOGI(TAG, "GPS + LoRa TX test started");

    int64_t last_send = 0;
    uint32_t packet_num = 0;

    while (1) {
        gps_poll();

        if (millis() - last_send >= SEND_INTERVAL_MS) {
            last_send = millis();

            gps_fix_t fix;
            gps_get_fix(&fix);

            char payload[80];
            int payload_len = snprintf(payload, sizeof(payload), "SN:%" PRIu32 ",LAT:%s,LON:%s\r\n",
                                        packet_num++, fix.lat, fix.lon);

            lora_send(payload, payload_len);
            datalog_append(payload, payload_len);
            ESP_LOGI(TAG, "Sent: %s", payload);
        }

        lora_poll_echo();

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
