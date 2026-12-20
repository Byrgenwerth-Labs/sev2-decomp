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

/* ---- MD5 (RFC 1321) -------------------------------------------------------------------------------------------- */

static u32 rotl32(u32 x, int n) { return (x << n) | (x >> (32 - n)); }

static void md5_compress(u32 h[4], const u8 block[64]) {
    static const u32 T[64] = {
        0xd76aa478u, 0xe8c7b756u, 0x242070dbu, 0xc1bdceeeu, 0xf57c0fafu, 0x4787c62au, 0xa8304613u, 0xfd469501u,
        0x698098d8u, 0x8b44f7afu, 0xffff5bb1u, 0x895cd7beu, 0x6b901122u, 0xfd987193u, 0xa679438eu, 0x49b40821u,
        0xf61e2562u, 0xc040b340u, 0x265e5a51u, 0xe9b6c7aau, 0xd62f105du, 0x02441453u, 0xd8a1e681u, 0xe7d3fbc8u,
        0x21e1cde6u, 0xc33707d6u, 0xf4d50d87u, 0x455a14edu, 0xa9e3e905u, 0xfcefa3f8u, 0x676f02d9u, 0x8d2a4c8au,
        0xfffa3942u, 0x8771f681u, 0x6d9d6122u, 0xfde5380cu, 0xa4beea44u, 0x4bdecfa9u, 0xf6bb4b60u, 0xbebfbc70u,
        0x289b7ec6u, 0xeaa127fau, 0xd4ef3085u, 0x04881d05u, 0xd9d4d039u, 0xe6db99e5u, 0x1fa27cf8u, 0xc4ac5665u,
        0xf4292244u, 0x432aff97u, 0xab9423a7u, 0xfc93a039u, 0x655b59c3u, 0x8f0ccc92u, 0xffeff47du, 0x85845dd1u,
        0x6fa87e4fu, 0xfe2ce6e0u, 0xa3014314u, 0x4e0811a1u, 0xf7537e82u, 0xbd3af235u, 0x2ad7d2bbu, 0xeb86d391u,
    };
    static const int S[64] = {
        7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
        5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20, 5,  9, 14, 20,
        4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
        6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21,
    };
    u32 m[16];
    for (int i = 0; i < 16; i++) {
        m[i] = (u32)block[4 * i] | ((u32)block[4 * i + 1] << 8) | ((u32)block[4 * i + 2] << 16) |
               ((u32)block[4 * i + 3] << 24);
    }
    u32 a = h[0], b = h[1], c = h[2], d = h[3];
    for (int i = 0; i < 64; i++) {
        u32 f, g;
        if (i < 16) {
            f = (b & c) | ((~b) & d);
            g = (u32)i;
        } else if (i < 32) {
            f = (d & b) | ((~d) & c);
            g = (u32)((5 * i + 1) & 15);
        } else if (i < 48) {
            f = b ^ c ^ d;
            g = (u32)((3 * i + 5) & 15);
        } else {
            f = c ^ (b | (~d));
            g = (u32)((7 * i) & 15);
        }
        u32 tmp = d;
        d = c;
        c = b;
        b = b + rotl32(a + f + T[i] + m[g], S[i]);
        a = tmp;
    }
    h[0] += a;
    h[1] += b;
    h[2] += c;
    h[3] += d;
}

void md5_init(Md5 *m) {
    m->h[0] = 0x67452301u;
    m->h[1] = 0xefcdab89u;
    m->h[2] = 0x98badcfeu;
    m->h[3] = 0x10325476u;
    m->total = 0;
    m->used = 0;
}

void md5_update(Md5 *m, const void *data, size_t n) {
    const u8 *p = data;
    m->total += n;
    if (m->used) {
        size_t take = 64 - m->used < n ? 64 - m->used : n;
        memcpy(m->block + m->used, p, take);
        m->used += take;
        p += take;
        n -= take;
        if (m->used < 64) return;
        md5_compress(m->h, m->block);
        m->used = 0;
    }
    for (; n >= 64; p += 64, n -= 64) md5_compress(m->h, p);
    memcpy(m->block, p, n);
    m->used = n;
}

void md5_final(Md5 *m, u8 digest[16]) {
    u64 bits = m->total * 8;
    u8 pad[72] = {0x80};
    size_t padlen = (m->used < 56 ? 56 : 120) - m->used;
    for (int i = 0; i < 8; i++) pad[padlen + i] = (u8)(bits >> (8 * i));
    md5_update(m, pad, padlen + 8);
    for (int i = 0; i < 4; i++) {
        digest[4 * i] = (u8)m->h[i];
        digest[4 * i + 1] = (u8)(m->h[i] >> 8);
        digest[4 * i + 2] = (u8)(m->h[i] >> 16);
        digest[4 * i + 3] = (u8)(m->h[i] >> 24);
    }
}

void md5(const void *data, size_t n, u8 digest[16]) {
    Md5 m;
    md5_init(&m);
    md5_update(&m, data, n);
    md5_final(&m, digest);
}

void md5_hex(const void *data, size_t n, char out[33]) {
    u8 digest[16];
    md5(data, n, digest);
    hex_encode(digest, 16, out);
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
