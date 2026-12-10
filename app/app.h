/* SPDX-License-Identifier: MPL-2.0
 * Copyright (C) 2026 the FMM-O))) contributors (from the fm1-base template,
 * Copyright (C) 2026 Charles Vestal) */
/* FMM-O))): a drone instrument for the M-VAVE FM-1 recreating the Sunn O)))
 * sound world: an always-on ultra-low chord stack into a saturated, sagging
 * amp, with slow tremolo and room feedback. This header is the app's half of
 * the contract with the platform (device/unity.c, host/plat_host.c). */
#pragma once
#include <stdint.h>
#include "plat.h"

#define APP_NAME "FMM-O)))"
#define APP_SPLASH_RGB RGB(24, 22, 20)      /* loader flash ink on its paper ground (app splash is ours) */
#define APP_SPLASH                        /* own opening page: app_splash() in app.c */
#define APP_BLOCK 256u                   /* frames per audio block: 5.8 ms at 44.1 kHz */
#define APP_BLE_AT_BOOT 0                /* no Bluetooth in this firmware (fm1.toml ble = false) */

/* the store: the app's objects, the panel calibration (the platform's) and Bluetooth's
 * address among them (kept at the template's places even with no radio), and their
 * flash offsets */
enum { OBJ_SETTINGS, OBJ_PANEL, OBJ_BLE, OBJ_NOBJ };
#define APP_STORE_MAP {0xFC000u, 0xDC000u, 0xDE000u}

/* USB backup/restore of the saved settings (fm1.toml backup = true):
 * the backup page (site backup/) and tools/fm1_backup.py stream OBJ_SETTINGS. */
#define APP_BACKUP_OBJS {OBJ_SETTINGS}
#define APP_BACKUP_MAGIC 0x424F4D46u            /* "FMOB" */
#define APP_BACKUP_VERSION 1u
#define APP_BACKUP_WHAT "replaces all saved settings and panels"
int app_backup_playing(void);
void app_backup_flush(void);
void app_backup_hold(int on);
void app_backup_restored(void);

/* the objects a computer may keep as files (fm1.toml companion = true) */
#define APP_FILE_OBJS {{OBJ_SETTINGS, PLAT_FK_SETTINGS, PLAT_FF_READ | PLAT_FF_WRITE, "settings"}}
int app_file_busy(void);
void app_file_changed(uint32_t obj);

/* the engine (app/engine/drone.c, compiled -O2)) */
#include "engine/drone.h"

/* the contract: the platform calls these */
void app_splash(void);                     /* opening page (APP_SPLASH): logo + figures on black */
void app_init(void);
void app_render(int32_t *lr, uint32_t n, uint32_t master_q12);
void app_panic(void);
void app_ui_init(void);
void app_frame(void);
void app_input_only(void);
void app_say(const char *a, const char *b);

#define APP_HOST_EXPECT
int app_expect(const char *what, int *got);
