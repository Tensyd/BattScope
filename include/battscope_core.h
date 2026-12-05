#ifndef BATTSCOPE_CORE_H
#define BATTSCOPE_CORE_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "battscope_ui_api.h"

#ifdef __cplusplus
extern "C" {
#endif

/** Maximum number of simultaneous merged devices managed by the backend. */
#define BATTSCOPE_MAX_DEVICES 32

/** Standard backend error codes (0 = success, negative = failure). */
enum {
    BATTSCOPE_OK = 0,
    BATTSCOPE_ERR_INVALID_ARG = -1,
    BATTSCOPE_ERR_NOMEM = -2,
    BATTSCOPE_ERR_IO = -3,
    BATTSCOPE_ERR_TIMEOUT = -4,
    BATTSCOPE_ERR_NOT_FOUND = -5,
    BATTSCOPE_ERR_BUFFER_TOO_SMALL = -6
};

typedef struct battscope_engine battscope_engine_t;

/** Probe CLI / diagnostic options. */
typedef struct battscope_probe_opts {
    int dump_caps;         /**< Dump HidP value capabilities per interface. */
    int raw_feature_dump;  /**< Safely read Feature reports + brief passive read-only listen. */
    int include_bluetooth; /**< Include SetupDi Bluetooth battery scan. */
    int redact_instance_ids; /**< Omit Bluetooth instance IDs from shareable output. */
} battscope_probe_opts_t;

/** Optional callback signature matching battscope_ui_on_devices_changed(). */
typedef void (*battscope_ui_notify_fn)(const battscope_device_view_t *devices, size_t count);

/** Engine creation configuration. Pass NULL for defaults. */
typedef struct battscope_config {
    uint32_t poll_interval_ms;    /**< Default poll interval (0 = 15000 ms). */
    uint32_t passive_listen_ms;   /**< Passive listen budget per silent device (0 = 250 ms). */
    int debug_log;                /**< Non-zero to log diagnostics to stderr. */
    battscope_ui_notify_fn ui_notify; /**< Optional UI push hook (NULL for headless CLI). */
} battscope_config_t;

/** Create and initialize an BattScope backend engine instance. */
battscope_engine_t *battscope_engine_create(const battscope_config_t *cfg);

/** Destroy engine instance and release internal resources. */
void battscope_engine_destroy(battscope_engine_t *eng);

/**
 * Run one discovery + telemetry poll cycle.
 * Uses cfgmgr32 zero-open path diffing unless force_rescan != 0.
 * Returns BATTSCOPE_OK or negative error code.
 */
int battscope_engine_poll(battscope_engine_t *eng, int force_rescan);

/** Reload external user rules (`devices.ini`) and reset broad-scan negative cache. */
void battscope_engine_reload_rules(battscope_engine_t *eng);

/** Copy current merged device snapshot into caller buffer; returns total device count. */
size_t battscope_engine_get_devices(const battscope_engine_t *eng,
                                 battscope_device_view_t *out,
                                 size_t max_count);

/** Serialize current device snapshot into UTF-8 JSON. Returns bytes written or negative error. */
int battscope_engine_format_json(const battscope_engine_t *eng, char *buf, size_t buf_cap);

/** Populate battscope_backend_ops_t callbacks bound to this engine instance. */
void battscope_engine_bind_ui(battscope_engine_t *eng, battscope_backend_ops_t *out_ops);

/** Check whether UI/user requested quit via battscope_backend_ops_t.request_quit. */
int battscope_engine_quit_requested(const battscope_engine_t *eng);

/** Run full probe dump (raw_feature_dump != 0 enables read-only Feature/passive inspection). */
int battscope_probe_dump(int raw_feature_dump, FILE *out);

/** Run probe with explicit options struct. */
int battscope_probe_run(const battscope_probe_opts_t *opts, FILE *out);

#ifdef __cplusplus
}
#endif

#endif /* BATTSCOPE_CORE_H */
