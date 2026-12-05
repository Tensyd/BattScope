#ifndef BATTSCOPE_MERGE_H
#define BATTSCOPE_MERGE_H

#include <stddef.h>
#include <stdint.h>

#include "frame.h"
#include "battscope_core.h"

#ifdef __cplusplus
extern "C" {
#endif

#define BATTSCOPE_ASLEEP_KEEP_MS 300000ULL

typedef struct battscope_device_slot {
    int in_use;
    int drop_when_missing;
    battscope_device_view_t view;
    uint64_t last_seen_ms;
    uint64_t last_valid_ms;
    wchar_t raw_name[64];
    wchar_t alias[64];
} battscope_device_slot_t;

typedef struct battscope_saved_alias {
    char id[64];
    wchar_t alias[64];
} battscope_saved_alias_t;

typedef struct battscope_merge_state {
    battscope_device_slot_t slots[BATTSCOPE_MAX_DEVICES];
    char pinned_id[64];
    battscope_saved_alias_t saved_aliases[BATTSCOPE_MAX_DEVICES];
    size_t saved_alias_count;
} battscope_merge_state_t;

/** Initialize merge state. */
void battscope_merge_init(battscope_merge_state_t *m);

/** Set/clear pinned device ID (shown first). */
void battscope_merge_set_pin(battscope_merge_state_t *m, const char *device_id);

/** Set user display alias for a device ID. */
int battscope_merge_set_alias(battscope_merge_state_t *m, const char *device_id, const wchar_t *alias);

/** Apply a batch of raw protocol readings at `now_ms`, deduplicating and retaining sleeping devices. */
void battscope_merge_apply(battscope_merge_state_t *m,
                        const battscope_proto_reading_t *readings,
                        size_t count,
                        uint64_t now_ms);

/** Copy sorted merged snapshots into caller buffer; returns total active count. */
size_t battscope_merge_export(const battscope_merge_state_t *m,
                           battscope_device_view_t *out,
                           size_t max_count);

#ifdef __cplusplus
}
#endif

#endif /* BATTSCOPE_MERGE_H */
