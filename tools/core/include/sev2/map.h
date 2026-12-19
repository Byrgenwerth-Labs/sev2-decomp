/* Hash maps with u64 values: StrMap (string keys, copied in) and U32Map (u32 keys, every value of the key
 * allowed). A value is typically an index into a VEC; a pointer fits through (u64)(uintptr_t)p. Open addressing with
 * linear probing; a zeroed map is empty and valid. There is no removal.
 *
 * Iteration visits every entry in table order (not insertion order):
 *     for (size_t i = 0; i < m.cap; i++) if (m.slots[i].key) ...           (StrMap)
 *     for (size_t i = 0; i < m.cap; i++) if (m.slots[i].used) ...          (U32Map) */
#pragma once
#include "base.h"

typedef struct {
    char *key; /* NULL: empty slot */
    u64 value;
    u32 hash;
} StrMapSlot;

typedef struct {
    StrMapSlot *slots;
    size_t cap, len;
} StrMap;

u64 *smap_get(const StrMap *m, const char *key);            /* the value, or NULL if absent */
u64 *smap_put(StrMap *m, const char *key, bool *inserted);  /* the value slot, added as 0 if absent */
void smap_set(StrMap *m, const char *key, u64 value);
void smap_free(StrMap *m);

typedef struct {
    u32 key;
    u32 used;
    u64 value;
} U32MapSlot;

typedef struct {
    U32MapSlot *slots;
    size_t cap, len;
} U32Map;

u64 *umap_get(const U32Map *m, u32 key);
u64 *umap_put(U32Map *m, u32 key, bool *inserted);
void umap_set(U32Map *m, u32 key, u64 value);
void umap_free(U32Map *m);
