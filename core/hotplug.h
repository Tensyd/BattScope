#ifndef BATTSCOPE_HOTPLUG_H
#define BATTSCOPE_HOTPLUG_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct battscope_hotplug_snapshot {
    uint64_t hash;
    uint32_t iface_count;
    int initialized;
} battscope_hotplug_snapshot_t;

/**
 * Compute zero-open HID device interface list signature via cfgmgr32.
 * Returns 1 if the present HID path set changed (or snapshot wasn't initialized), 0 otherwise.
 */
int battscope_hotplug_changed(battscope_hotplug_snapshot_t *prev);

#ifdef __cplusplus
}
#endif

#endif /* BATTSCOPE_HOTPLUG_H */
