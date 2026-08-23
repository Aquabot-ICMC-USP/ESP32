#include "datalog.h"

#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "esp_log.h"
#include "esp_vfs_fat.h"

#define DATALOG_BASE_PATH "/spiflash"
#define DATALOG_PARTITION_LABEL "storage"
#define DATALOG_FILE_PATH DATALOG_BASE_PATH "/packets.log"

static const char *TAG = "datalog";

static wl_handle_t s_wl_handle = WL_INVALID_HANDLE;
static bool s_mounted = false;
static bool s_full = false;

void datalog_init(void)
{
    const esp_vfs_fat_mount_config_t mount_config = {
        .format_if_mount_failed = true,
        .max_files = 2,
        .allocation_unit_size = CONFIG_WL_SECTOR_SIZE,
        .use_one_fat = false,
    };

    esp_err_t err = esp_vfs_fat_spiflash_mount_rw_wl(DATALOG_BASE_PATH, DATALOG_PARTITION_LABEL,
                                                      &mount_config, &s_wl_handle);
    if (err != ESP_OK) {
        ESP_LOGE(TAG, "failed to mount storage partition (%s), logging disabled", esp_err_to_name(err));
        return;
    }

    s_mounted = true;
    ESP_LOGI(TAG, "storage partition mounted at " DATALOG_BASE_PATH);

    static const char boot_marker[] = "\n----- BOOT -----\n";
    datalog_append(boot_marker, strlen(boot_marker));
}

void datalog_append(const char *data, size_t len)
{
    if (!s_mounted || s_full) {
        return;
    }

    FILE *f = fopen(DATALOG_FILE_PATH, "a");
    if (f == NULL) {
        ESP_LOGW(TAG, "failed to open log file for append");
        return;
    }

    size_t written = fwrite(data, 1, len, f);
    fclose(f);

    if (written != len) {
        s_full = true;
        ESP_LOGW(TAG, "log partition full, disabling further logging");
    }
}

void datalog_dump(void)
{
    if (!s_mounted) {
        return;
    }

    FILE *f = fopen(DATALOG_FILE_PATH, "r");
    if (f == NULL) {
        ESP_LOGI(TAG, "no log file yet");
        return;
    }

    char chunk[256];
    size_t n;
    while ((n = fread(chunk, 1, sizeof(chunk), f)) > 0) {
        fwrite(chunk, 1, n, stdout);
    }
    fclose(f);
}
