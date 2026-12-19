/* MSF 7.00 reader and the PDB info stream (msf.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sev2/fs.h"
#include "sev2/msf.h"

static u32 rd32(const u8 *p) { return (u32)p[0] | (u32)p[1] << 8 | (u32)p[2] << 16 | (u32)p[3] << 24; }

static const char MSF7_MAGIC[] = "Microsoft C/C++ MSF 7.00\r\n\x1a" "DS\0\0\0";

/* Copies n bytes of the given blocks (a stream's or the directory's) to out. */
static bool gather(const Msf *m, const u32 *blocks, u32 n, u8 *out, const char *what) {
    for (u32 done = 0, i = 0; done < n; i++) {
        u32 take = n - done < m->block_size ? n - done : m->block_size;
        u64 at = (u64)blocks[i] * m->block_size;
        if (blocks[i] >= m->nblocks || at + take > m->size)
            return err_set("%s: %s: block %u is past the end of the file", m->path, what, blocks[i]);
        memcpy(out + done, m->data + at, take);
        done += take;
    }
    return true;
}

static u32 nblocks_for(const Msf *m, u32 bytes) {
    return bytes == MSF_NIL_STREAM ? 0 : (u32)(((u64)bytes + m->block_size - 1) / m->block_size);
}

static bool parse(Msf *m) {
    if (m->size < 56 || memcmp(m->data, MSF7_MAGIC, 32) != 0) return err_set("%s: not an MSF 7.00 file", m->path);
    m->block_size = rd32(m->data + 32);
    m->nblocks = rd32(m->data + 40);
    m->directory_size = rd32(m->data + 44);
    u32 map_block = rd32(m->data + 52);
    u32 bs = m->block_size;
    if (bs < 512 || bs > 65536 || (bs & (bs - 1)))
        return err_set("%s: offset 0x20: block size %u is not a power of two in 512..65536", m->path, bs);
    if ((u64)m->nblocks * bs > m->size)
        return err_set("%s: offset 0x28: %u blocks of %u bytes, but the file has %zu bytes", m->path, m->nblocks, bs,
                       m->size);
    /* the directory's block numbers, contiguous from map_block */
    u32 dir_blocks = nblocks_for(m, m->directory_size);
    u64 map_at = (u64)map_block * bs;
    if (map_block >= m->nblocks || map_at + (u64)dir_blocks * 4 > m->size)
        return err_set("%s: offset 0x34: directory block map at block %u is past the end of the file", m->path,
                       map_block);
    u32 *dir_list = xmalloc((size_t)dir_blocks * 4 + 4);
    for (u32 i = 0; i < dir_blocks; i++) dir_list[i] = rd32(m->data + map_at + 4 * i);
    u8 *dir = xmalloc((size_t)m->directory_size + 4);
    bool ok = gather(m, dir_list, m->directory_size, dir, "stream directory");
    free(dir_list);
    if (!ok) {
        free(dir);
        return false;
    }
    /* num_streams, sizes[num_streams], then each stream's block numbers */
    u32 words = m->directory_size / 4;
    m->nstreams = words ? rd32(dir) : 0;
    if (!words || m->nstreams > words - 1) {
        free(dir);
        return err_set("%s: stream directory of %u bytes cannot hold %u streams", m->path, m->directory_size,
                       m->nstreams);
    }
    m->stream_sizes = xmalloc((size_t)m->nstreams * 4 + 4);
    m->stream_blocks = xmalloc((size_t)m->nstreams * sizeof *m->stream_blocks + sizeof *m->stream_blocks);
    u64 total = 0;
    for (u32 s = 0; s < m->nstreams; s++) {
        m->stream_sizes[s] = rd32(dir + 4 + 4 * s);
        total += nblocks_for(m, m->stream_sizes[s]);
    }
    if (total > words - 1 - m->nstreams) {
        free(dir);
        return err_set("%s: stream directory of %u bytes cannot hold the block lists of %u streams", m->path,
                       m->directory_size, m->nstreams);
    }
    m->blocks = xmalloc((size_t)total * 4 + 4);
    const u8 *p = dir + 4 + 4 * (size_t)m->nstreams;
    u32 next = 0;
    for (u32 s = 0; s < m->nstreams; s++) {
        m->stream_blocks[s] = m->blocks + next;
        for (u32 b = 0, n = nblocks_for(m, m->stream_sizes[s]); b < n; b++, p += 4) m->blocks[next++] = rd32(p);
    }
    free(dir);
    return true;
}

bool msf_open(Msf *m, const char *path) {
    memset(m, 0, sizeof *m);
    if (!fs_read(path, &m->data, &m->size)) return false;
    m->path = xstrdup(path);
    if (parse(m)) return true;
    msf_close(m);
    return false;
}

void msf_close(Msf *m) {
    free(m->data);
    free(m->path);
    free(m->stream_sizes);
    free(m->stream_blocks);
    free(m->blocks);
    memset(m, 0, sizeof *m);
}

u32 msf_stream_size(const Msf *m, u32 stream) {
    if (stream >= m->nstreams || m->stream_sizes[stream] == MSF_NIL_STREAM) return 0;
    return m->stream_sizes[stream];
}

bool msf_read_stream(const Msf *m, u32 stream, u8 **data, u32 *size) {
    if (stream >= m->nstreams) return err_set("%s: stream %u of %u", m->path, stream, m->nstreams);
    u32 n = msf_stream_size(m, stream);
    u8 *buf = xmalloc((size_t)n + 1);
    char what[32];
    snprintf(what, sizeof what, "stream %u", stream);
    if (!gather(m, m->stream_blocks[stream], n, buf, what)) {
        free(buf);
        return false;
    }
    buf[n] = 0;
    *data = buf;
    *size = n;
    return true;
}

/* ---- the PDB info stream --------------------------------------------------------------------------------------- */

typedef struct {
    const u8 *p;
    u32 size, at;
} Reader;

static bool take32(Reader *r, u32 *out) {
    if (r->size - r->at < 4) return false;
    *out = rd32(r->p + r->at);
    r->at += 4;
    return true;
}

/* The named stream map: the strings, then a hash table of (string offset, stream) with present/deleted bit sets. */
static bool read_names(PdbInfo *info, Reader *r) {
    u32 strings_size, count, capacity, words;
    if (!take32(r, &strings_size) || strings_size > r->size - r->at) return false;
    const char *strings = (const char *)r->p + r->at;
    r->at += strings_size;
    if (!take32(r, &count) || !take32(r, &capacity) || !take32(r, &words) || words > (r->size - r->at) / 4)
        return false;
    const u8 *present = r->p + r->at;
    r->at += words * 4;
    u32 deleted_words;
    if (!take32(r, &deleted_words) || deleted_words > (r->size - r->at) / 4) return false;
    r->at += deleted_words * 4;
    if (count > capacity || count > (r->size - r->at) / 8) return false;
    info->names = xcalloc(count ? count : 1, sizeof *info->names);
    for (u32 bit = 0; bit < capacity && bit / 32 < words && info->nnames < count; bit++) {
        if (!(rd32(present + bit / 32 * 4) >> (bit % 32) & 1)) continue;
        u32 key, value;
        take32(r, &key);
        take32(r, &value);
        if (key >= strings_size || !memchr(strings + key, 0, strings_size - key)) return false;
        info->names[info->nnames].name = xstrdup(strings + key);
        info->names[info->nnames].stream = value;
        info->nnames++;
    }
    return info->nnames == count;
}

bool pdb_info_read(const Msf *m, PdbInfo *info) {
    memset(info, 0, sizeof *info);
    u8 *data;
    u32 size;
    if (!msf_read_stream(m, 1, &data, &size)) return false;
    Reader r = {data, size, 0};
    bool ok = take32(&r, &info->version) && take32(&r, &info->signature) && take32(&r, &info->age) &&
              size - r.at >= 16;
    if (ok) {
        memcpy(info->guid, data + r.at, 16);
        r.at += 16;
        ok = read_names(info, &r);
    }
    free(data);
    if (!ok) {
        pdb_info_free(info);
        return err_set("%s: stream 1 (PDB info, %u bytes) is malformed", m->path, size);
    }
    return true;
}

u32 pdb_named_stream(const PdbInfo *info, const char *name) {
    for (u32 i = 0; i < info->nnames; i++)
        if (strcmp(info->names[i].name, name) == 0) return info->names[i].stream;
    return MSF_NIL_STREAM;
}

void pdb_info_free(PdbInfo *info) {
    for (u32 i = 0; i < info->nnames; i++) free(info->names[i].name);
    free(info->names);
    memset(info, 0, sizeof *info);
}
