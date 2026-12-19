/* Hash maps (map.h): open addressing, linear probing, capacity a power of two, at most 3/4 full. */
#include <stdlib.h>
#include <string.h>

#include "sev2/map.h"

/* FNV-1a */
static u32 hash_str(const char *s) {
    u32 h = 2166136261u;
    for (; *s; s++) h = (h ^ (u8)*s) * 16777619u;
    return h;
}

/* a 32-bit mix (lowbias32), so that consecutive keys spread */
static u32 hash_u32(u32 x) {
    x ^= x >> 16;
    x *= 0x7FEB352Du;
    x ^= x >> 15;
    x *= 0x846CA68Bu;
    x ^= x >> 16;
    return x;
}

static bool needs_growth(size_t len, size_t cap) { return cap == 0 || (len + 1) * 4 > cap * 3; }

/* ---- string keys ----------------------------------------------------------------------------------------------- */

static StrMapSlot *smap_find(const StrMap *m, const char *key, u32 h) {
    size_t mask = m->cap - 1;
    for (size_t i = h & mask;; i = (i + 1) & mask) {
        StrMapSlot *s = &m->slots[i];
        if (!s->key || (s->hash == h && strcmp(s->key, key) == 0)) return s;
    }
}

static void smap_grow(StrMap *m) {
    StrMap bigger = {xcalloc(m->cap ? m->cap * 2 : 16, sizeof(StrMapSlot)), m->cap ? m->cap * 2 : 16, m->len};
    for (size_t i = 0; i < m->cap; i++)
        if (m->slots[i].key) *smap_find(&bigger, m->slots[i].key, m->slots[i].hash) = m->slots[i];
    free(m->slots);
    *m = bigger;
}

u64 *smap_get(const StrMap *m, const char *key) {
    if (!m->len) return NULL;
    StrMapSlot *s = smap_find(m, key, hash_str(key));
    return s->key ? &s->value : NULL;
}

u64 *smap_put(StrMap *m, const char *key, bool *inserted) {
    if (needs_growth(m->len, m->cap)) smap_grow(m);
    u32 h = hash_str(key);
    StrMapSlot *s = smap_find(m, key, h);
    if (inserted) *inserted = !s->key;
    if (!s->key) {
        s->key = xstrdup(key);
        s->hash = h;
        s->value = 0;
        m->len++;
    }
    return &s->value;
}

void smap_set(StrMap *m, const char *key, u64 value) { *smap_put(m, key, NULL) = value; }

void smap_free(StrMap *m) {
    for (size_t i = 0; i < m->cap; i++) free(m->slots[i].key);
    free(m->slots);
    memset(m, 0, sizeof *m);
}

/* ---- u32 keys -------------------------------------------------------------------------------------------------- */

static U32MapSlot *umap_find(const U32Map *m, u32 key) {
    size_t mask = m->cap - 1;
    for (size_t i = hash_u32(key) & mask;; i = (i + 1) & mask) {
        U32MapSlot *s = &m->slots[i];
        if (!s->used || s->key == key) return s;
    }
}

static void umap_grow(U32Map *m) {
    U32Map bigger = {xcalloc(m->cap ? m->cap * 2 : 16, sizeof(U32MapSlot)), m->cap ? m->cap * 2 : 16, m->len};
    for (size_t i = 0; i < m->cap; i++)
        if (m->slots[i].used) *umap_find(&bigger, m->slots[i].key) = m->slots[i];
    free(m->slots);
    *m = bigger;
}

u64 *umap_get(const U32Map *m, u32 key) {
    if (!m->len) return NULL;
    U32MapSlot *s = umap_find(m, key);
    return s->used ? &s->value : NULL;
}

u64 *umap_put(U32Map *m, u32 key, bool *inserted) {
    if (needs_growth(m->len, m->cap)) umap_grow(m);
    U32MapSlot *s = umap_find(m, key);
    if (inserted) *inserted = !s->used;
    if (!s->used) {
        s->used = 1;
        s->key = key;
        s->value = 0;
        m->len++;
    }
    return &s->value;
}

void umap_set(U32Map *m, u32 key, u64 value) { *umap_put(m, key, NULL) = value; }

void umap_free(U32Map *m) {
    free(m->slots);
    memset(m, 0, sizeof *m);
}
