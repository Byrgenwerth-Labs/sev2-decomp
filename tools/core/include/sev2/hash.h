/* SHA-256 (FIPS 180-4) and CRC-32.
 *
 * CRC-32 is the reflected (LSB-first) form: a table built from a reflected polynomial, an initial value and a final
 * XOR. crc32_iso is the common variant (zlib, PNG, Ethernet: polynomial 0xEDB88320, init and final XOR
 * 0xFFFFFFFF; check value of "123456789": 0xCBF43926). Other variants, such as the one the incremental linker
 * keeps per section contribution in the PDB, are a Crc32 set up with their own parameters. */
#pragma once
#include "base.h"

typedef struct {
    u32 h[8];
    u64 total;
    u8 block[64];
    size_t used;
} Sha256;

void sha256_init(Sha256 *s);
void sha256_update(Sha256 *s, const void *data, size_t n);
void sha256_final(Sha256 *s, u8 digest[32]);
void sha256(const void *data, size_t n, u8 digest[32]);
void sha256_hex(const void *data, size_t n, char out[65]); /* lower-case hex digest */

typedef struct {
    u32 h[4];
    u64 total;
    u8 block[64];
    size_t used;
} Md5;

void md5_init(Md5 *m);
void md5_update(Md5 *m, const void *data, size_t n);
void md5_final(Md5 *m, u8 digest[16]);
void md5(const void *data, size_t n, u8 digest[16]);
void md5_hex(const void *data, size_t n, char out[33]); /* lower-case hex digest */

typedef struct {
    u32 table[256];
    u32 init, xorout;
} Crc32;

void crc32_setup(Crc32 *c, u32 poly_reflected, u32 init, u32 xorout);
u32 crc32_update(const Crc32 *c, u32 state, const void *data, size_t n); /* start with state = c->init */
u32 crc32_final(const Crc32 *c, u32 state);                             /* state ^ xorout */
u32 crc32_calc(const Crc32 *c, const void *data, size_t n);
u32 crc32_iso(const void *data, size_t n);
