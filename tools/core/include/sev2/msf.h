/* MSF 7.00 multi-stream files (PDBs): the superblock, the stream directory, whole streams read into memory; and the
 * PDB info stream (stream 1), which holds the GUID and age an image's CodeView record must match.
 *
 * The file is read into memory whole (the target's PDB is 79 MB). Stream numbers: 0 old directory, 1 PDB info,
 * 2 TPI, 3 DBI, 4 IPI; the rest are named in the info stream's map ("/names", "/LinkInfo") or by the DBI. */
#pragma once
#include "base.h"

#define MSF_NIL_STREAM 0xFFFFFFFFu /* the size of a stream that does not exist */

typedef struct {
    char *path;
    u8 *data;
    size_t size;
    u32 block_size, nblocks;
    u32 directory_size; /* bytes */
    u32 nstreams;
    u32 *stream_sizes;   /* MSF_NIL_STREAM for a nil stream */
    u32 **stream_blocks; /* each stream's block numbers (pointers into one array) */
    u32 *blocks;
} Msf;

bool msf_open(Msf *m, const char *path);
void msf_close(Msf *m);
u32 msf_stream_size(const Msf *m, u32 stream); /* 0 for a nil or missing stream */
/* The stream's bytes, allocated, followed by a NUL; a nil stream reads as 0 bytes. Fails past nstreams. */
bool msf_read_stream(const Msf *m, u32 stream, u8 **data, u32 *size);

typedef struct {
    char *name;
    u32 stream;
} PdbNamedStream;

typedef struct {
    u32 version;   /* 20000404 (VC70) */
    u32 signature; /* a time stamp */
    u32 age;
    u8 guid[16];
    PdbNamedStream *names; /* the named stream map */
    u32 nnames;
} PdbInfo;

bool pdb_info_read(const Msf *m, PdbInfo *info);
u32 pdb_named_stream(const PdbInfo *info, const char *name); /* the stream number, or MSF_NIL_STREAM */
void pdb_info_free(PdbInfo *info);
