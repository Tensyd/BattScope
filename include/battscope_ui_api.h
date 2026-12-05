#ifndef BATTSCOPE_UI_API_H
#define BATTSCOPE_UI_API_H

#include <stddef.h>
#include <stdint.h>
#include <wchar.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @file battscope_ui_api.h
 * @brief Stable C ABI contract between BattScope C11 backend (core/engine) and Route A UI.
 *
 * Threading & Ownership Rules:
 * - All strings inside battscope_device_view_t are NUL-terminated fixed buffers owned by value.
 * - Backend -> UI calls (battscope_ui_*) run on or safely marshal to the UI Win32 thread.
 * - UI -> Backend callbacks (battscope_backend_ops_t) must return quickly without blocking
 *   the UI render/message thread on HID I/O; backend dispatches async work internally.
 */
#define BATTSCOPE_UI_API_VERSION 1

/** Peripheral category used by UI to render device vector glyphs. */
typedef enum battscope_device_kind {
    BATTSCOPE_DEV_UNKNOWN = 0,
    BATTSCOPE_DEV_MOUSE,
    BATTSCOPE_DEV_KEYBOARD,
    BATTSCOPE_DEV_HEADSET,
    BATTSCOPE_DEV_EARBUDS,
    BATTSCOPE_DEV_GAMEPAD,
    BATTSCOPE_DEV_STYLUS,
    BATTSCOPE_DEV_SPEAKER,
    BATTSCOPE_DEV_OTHER
} battscope_device_kind_t;

/** Active transport link for the merged device view. */
typedef enum battscope_conn_kind {
    BATTSCOPE_CONN_UNKNOWN = 0,
    BATTSCOPE_CONN_DONGLE_24G,
    BATTSCOPE_CONN_BLUETOOTH,
    BATTSCOPE_CONN_WIRED,
    BATTSCOPE_CONN_NEARLINK
} battscope_conn_kind_t;

/** Power & connectivity state of the peripheral. */
typedef enum battscope_power_state {
    BATTSCOPE_PWR_UNKNOWN = 0,
    BATTSCOPE_PWR_DISCHARGING,
    BATTSCOPE_PWR_CHARGING,
    BATTSCOPE_PWR_FULL,
    BATTSCOPE_PWR_SLEEPING,
    BATTSCOPE_PWR_OFFLINE
} battscope_power_state_t;

/** Immutable snapshot of one merged peripheral for UI display. */
typedef struct battscope_device_view {
    char id[64];                       /**< Stable cross-channel ID (e.g. unitid/serial/vidpid). */
    wchar_t name[64];                  /**< Display name or user alias. */
    wchar_t brand[32];                 /**< Manufacturer / brand display label. */
    uint16_t vid;                      /**< USB/BT Vendor ID (0 if unavailable). */
    uint16_t pid;                      /**< USB/BT Product ID (0 if unavailable). */
    battscope_device_kind_t kind;         /**< Peripheral form factor for glyph selection. */
    battscope_conn_kind_t conn;           /**< Current active transport channel. */
    battscope_power_state_t power_state;  /**< Charging / discharging / sleep / offline state. */
    int8_t battery_percent;            /**< 0..100, or -1 if unknown/unavailable. */
    uint16_t voltage_mv;               /**< Millivolts, or 0 if unavailable. */
    int8_t signal_percent;             /**< 0..100 RF signal quality, or -1 if unavailable. */
    uint8_t is_low_battery;            /**< 1 if battery_percent >= 0 && <= 10, else 0. */
    uint8_t is_estimated;              /**< 1 if derived from voltage curve or coarse step. */
    uint64_t updated_ms;               /**< GetTickCount64() timestamp of last valid sample. */
} battscope_device_view_t;

/** Callbacks provided by the backend for UI-initiated actions. */
typedef struct battscope_backend_ops {
    void (*request_refresh)(void *ctx);
    int (*set_pinned_device)(void *ctx, const char *device_id);
    int (*set_device_alias)(void *ctx, const char *device_id, const wchar_t *alias);
    int (*set_autostart)(void *ctx, int enabled);
    int (*get_autostart)(void *ctx);
    void (*request_quit)(void *ctx);
} battscope_backend_ops_t;

/** Initialize UI subsystem and tray integration. Returns 0 on success, non-zero on error. */
int battscope_ui_init(const battscope_backend_ops_t *ops, void *backend_ctx);

/** Tear down UI windows, D2D/DComp resources, and tray icon cleanly. */
void battscope_ui_shutdown(void);

/** Push latest merged device list snapshot to the UI. */
void battscope_ui_on_devices_changed(const battscope_device_view_t *devices, size_t count);

/** Show or toggle the floating battery panel anchored near (anchor_x, anchor_y) in screen px. */
void battscope_ui_show_panel(int anchor_x, int anchor_y);

/** Hide the floating battery panel with exit transition. */
void battscope_ui_hide_panel(void);

/** Notify UI when system light/dark theme changes (1 = dark, 0 = light). */
void battscope_ui_on_theme_changed(int is_dark_mode);

#ifdef __cplusplus
}
#endif

#endif /* BATTSCOPE_UI_API_H */
