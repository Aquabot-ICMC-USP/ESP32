#pragma once

#include <stddef.h>

// On-flash packet logger: mounts the wear-leveled FAT "storage" partition
// and appends every sent LoRa packet to a single log file, so packets
// survive power loss. Once the partition fills, logging stops (one-time
// warning) rather than overwriting old data -- wipe the partition between
// missions with parttool.py if a fresh log is wanted.

// Mounts /spiflash. Call once at startup, after gps_init()/lora_init().
// Auto-formats the partition on first boot. On mount failure, logs the
// error and leaves logging disabled (datalog_append/datalog_dump become
// no-ops) rather than aborting the GPS/LoRa mission.
void datalog_init(void);

// Appends len bytes of already-formatted packet data (the same buffer
// passed to lora_send) to the log file. No-op if unmounted or full.
void datalog_append(const char *data, size_t len);

// Dumps the entire log file to stdout (USB console). Call once at
// startup after datalog_init(), so power-cycling and reopening a serial
// monitor is the whole "retrieval" workflow.
void datalog_dump(void);
