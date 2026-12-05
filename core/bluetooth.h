#ifndef BATTSCOPE_BLUETOOTH_H
#define BATTSCOPE_BLUETOOTH_H

#include <stddef.h>
#include <stdint.h>

#include "battscope_core.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BATTSCOPE_MAX_BT_DEVICES 32

typedef struct battscope_bt_battery {
    wchar_t name[64];
    wchar_t instance_id[128];
    char mac[16];             /**< Normalized 12-hex lowercase BT/BLE address if parsed */
    int8_t battery_percent;   /**< 0..100, or -1 if absent/zero */
    int has_property;
    int is_handsfree;
    int is_connected;         /**< 1=connected, 0=disconnected, -1=unknown */
    int is_ble;               /**< 1 if BTHLE/BTHLEDEVICE node */
    int has_audio_service;    /**< 1 if A2DP/HFP/HSP audio profile UUID seen */
    uint32_t class_of_device; /**< Classic BT 24-bit Class of Device if known */
} battscope_bt_battery_t;

/** Extract normalized 12-hex Bluetooth MAC address from a Windows PnP instance ID. */
int battscope_bt_extract_mac(const wchar_t *inst_id, char out_mac[16]);

/**
 * Pure decision helper: whether a Bluetooth battery reading belongs to a live
 * connected device (filters stale Windows-cached battery on disconnected BLE/BT devices).
 * winrt_conn / classic_conn / pnp_conn: 1=connected, 0=disconnected, -1=unknown.
 */
int battscope_bt_is_live_connected(int winrt_conn,
                                int classic_conn,
                                int pnp_conn,
                                int battery_val);

/**
 * Infer peripheral category (gamepad / mouse / keyboard / earbuds / headset / speaker / stylus)
 * from Bluetooth Class of Device, audio profile flags, and device name.
 */
battscope_device_kind_t battscope_bt_infer_kind(const wchar_t *name,
                                          uint32_t class_of_device,
                                          int is_handsfree,
                                          int has_audio_service);

/**
 * Enumerate currently connected Windows Bluetooth devices with DEVPKEY_Bluetooth_Battery
 * ({104EA319-6EE2-4701-BD47-8DDBF425BBE5}, pid=2). Zero-write read-only.
 */
size_t battscope_bt_enumerate(battscope_bt_battery_t *out, size_t max_count);

#ifdef __cplusplus
}
#endif

#endif /* BATTSCOPE_BLUETOOTH_H */
