/* SHA-256 (FIPS 180-4) and table-driven reflected CRC-32 (hash.h). */
#include <string.h>
#include <windows.h>

#include "sev2/hash.h"
#include "sev2/str.h"

static const u32 K[64] = {
    0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4, 0xab1c5ed5,
    0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174,
    0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
    0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967,
    0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85,
    0xa2bfe8a1, 0xa81a664b, 0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
    0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
    0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2,
};

static u32 rotr(u32 x, int n) { return x >> n | x << (32 - n); }

static void compress(u32 h[8], const u8 block[64]) {
    u32 w[64];
    for (int i = 0; i < 16; i++)
        w[i] = (u32)block[4 * i] << 24 | (u32)block[4 * i + 1] << 16 | (u32)block[4 * i + 2] << 8 | block[4 * i + 3];
    for (int i = 16; i < 64; i++) {
        u32 s0 = rotr(w[i - 15], 7) ^ rotr(w[i - 15], 18) ^ w[i - 15] >> 3;
        u32 s1 = rotr(w[i - 2], 17) ^ rotr(w[i - 2], 19) ^ w[i - 2] >> 10;
        w[i] = w[i - 16] + s0 + w[i - 7] + s1;
    }
    u32 a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], hh = h[7];
    for (int i = 0; i < 64; i++) {
        u32 t1 = hh + (rotr(e, 6) ^ rotr(e, 11) ^ rotr(e, 25)) + ((e & f) ^ (~e & g)) + K[i] + w[i];
        u32 t2 = (rotr(a, 2) ^ rotr(a, 13) ^ rotr(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
        hh = g;
        g = f;
        f = e;
        e = d + t1;
        d = c;
        c = b;
        b = a;
        a = t1 + t2;
    }
    h[0] += a;
    h[1] += b;
    h[2] += c;
    h[3] += d;
    h[4] += e;
    h[5] += f;
    h[6] += g;
    h[7] += hh;
}

void sha256_init(Sha256 *s) {
    static const u32 iv[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                              0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    memcpy(s->h, iv, sizeof iv);
    s->total = 0;
    s->used = 0;
}

void sha256_update(Sha256 *s, const void *data, size_t n) {
    const u8 *p = data;
    s->total += n;
    if (s->used) {
        size_t take = 64 - s->used < n ? 64 - s->used : n;
        memcpy(s->block + s->used, p, take);
        s->used += take;
        p += take;
        n -= take;
        if (s->used < 64) return;
        compress(s->h, s->block);
        s->used = 0;
    }
    for (; n >= 64; p += 64, n -= 64) compress(s->h, p);
    memcpy(s->block, p, n);
    s->used = n;
}

void sha256_final(Sha256 *s, u8 digest[32]) {
    u64 bits = s->total * 8;
    u8 pad[72] = {0x80};
    size_t padlen = (s->used < 56 ? 56 : 120) - s->used;
    for (int i = 0; i < 8; i++) pad[padlen + i] = (u8)(bits >> (56 - 8 * i));
    sha256_update(s, pad, padlen + 8);
    for (int i = 0; i < 8; i++) {
        digest[4 * i] = (u8)(s->h[i] >> 24);
        digest[4 * i + 1] = (u8)(s->h[i] >> 16);
        digest[4 * i + 2] = (u8)(s->h[i] >> 8);
        digest[4 * i + 3] = (u8)s->h[i];
    }
}

void sha256(const void *data, size_t n, u8 digest[32]) {
    Sha256 s;
    sha256_init(&s);
    sha256_update(&s, data, n);
    sha256_final(&s, digest);
}

void sha256_hex(const void *data, size_t n, char out[65]) {
    u8 digest[32];
    sha256(data, n, digest);
    hex_encode(digest, 32, out);
}

/* ---- CRC-32 ---------------------------------------------------------------------------------------------------- */

void crc32_setup(Crc32 *c, u32 poly_reflected, u32 init, u32 xorout) {
    for (u32 i = 0; i < 256; i++) {
        u32 r = i;
        for (int k = 0; k < 8; k++) r = r & 1 ? r >> 1 ^ poly_reflected : r >> 1;
        c->table[i] = r;
    }
    c->init = init;
    c->xorout = xorout;
}

u32 crc32_update(const Crc32 *c, u32 state, const void *data, size_t n) {
    const u8 *p = data;
    for (size_t i = 0; i < n; i++) state = c->table[(state ^ p[i]) & 0xFF] ^ state >> 8;
    return state;
}

u32 crc32_final(const Crc32 *c, u32 state) { return state ^ c->xorout; }

u32 crc32_calc(const Crc32 *c, const void *data, size_t n) {
    return crc32_final(c, crc32_update(c, c->init, data, n));
}

static BOOL CALLBACK setup_iso(PINIT_ONCE once, PVOID crc, PVOID *context) {
    (void)once;
    (void)context;
    crc32_setup(crc, 0xEDB88320u, 0xFFFFFFFFu, 0xFFFFFFFFu);
    return TRUE;
}

u32 crc32_iso(const void *data, size_t n) {
    static Crc32 iso;
    static INIT_ONCE once = INIT_ONCE_STATIC_INIT;
    InitOnceExecuteOnce(&once, setup_iso, &iso, NULL);
    return crc32_calc(&iso, data, n);
}
