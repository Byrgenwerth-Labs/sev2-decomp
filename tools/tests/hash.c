/* SHA-256 (FIPS 180-4 examples) and CRC-32 check values. */
#include <stdlib.h>

#include "sev2/hash.h"
#include "sev2/str.h"
#include "test.h"

static void check_sha(const char *text, const char *expected) {
    char hex[65];
    sha256_hex(text, strlen(text), hex);
    CHECK_STR(hex, expected);
}

static void check_md5(const char *text, const char *expected) {
    char hex[33];
    md5_hex(text, strlen(text), hex);
    CHECK_STR(hex, expected);
}

static int run(int argc, char **argv) {
    (void)argc;
    (void)argv;
    check_sha("", "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855");
    check_sha("abc", "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
    check_sha("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq",
              "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1");
    check_sha("abcdefghbcdefghicdefghijdefghijkefghijklfghijklmghijklmnhijklmnoijklmnopjklmnopqklmnopqrlmnopqrsmnopqrst"
              "nopqrstu",
              "cf5b16a778af8380036ce59e7b0492370b249b11e8f07a51afac45037afee9d1");

    /* one million 'a', fed in uneven pieces: exercises the partial-block path */
    char *a = malloc(1000000);
    memset(a, 'a', 1000000);
    Sha256 s;
    sha256_init(&s);
    for (size_t at = 0, step = 1; at < 1000000; at += step, step = step % 97 + 1)
        sha256_update(&s, a + at, at + step <= 1000000 ? step : 1000000 - at);
    u8 digest[32];
    char hex[65];
    sha256_final(&s, digest);
    hex_encode(digest, 32, hex);
    CHECK_STR(hex, "cdc76e5c9914fb9281a1c7e284d73e67f1809a48a497200e046d39ccc7112cd0");
    free(a);

    const char *check = "123456789";
    CHECK_U64(crc32_iso(check, 9), 0xCBF43926u);
    CHECK_U64(crc32_iso("", 0), 0);
    Crc32 jam; /* JAMCRC: the ISO table, no final inversion */
    crc32_setup(&jam, 0xEDB88320u, 0xFFFFFFFFu, 0);
    CHECK_U64(crc32_calc(&jam, check, 9), 0x340BC6D9u);
    Crc32 iso;
    crc32_setup(&iso, 0xEDB88320u, 0xFFFFFFFFu, 0xFFFFFFFFu);
    u32 state = crc32_update(&iso, iso.init, check, 4);
    state = crc32_update(&iso, state, check + 4, 5);
    CHECK_U64(crc32_final(&iso, state), 0xCBF43926u);
    Crc32 castagnoli; /* CRC-32C */
    crc32_setup(&castagnoli, 0x82F63B78u, 0xFFFFFFFFu, 0xFFFFFFFFu);
    CHECK_U64(crc32_calc(&castagnoli, check, 9), 0xE3069283u);

    /* RFC 1321 MD5 test vectors */
    check_md5("", "d41d8cd98f00b204e9800998ecf8427e");
    check_md5("a", "0cc175b9c0f1b6a831c399e269772661");
    check_md5("abc", "900150983cd24fb0d6963f7d28e17f72");
    check_md5("message digest", "f96b697d7cb7938d525a2f31aaf161d0");
    check_md5("abcdefghijklmnopqrstuvwxyz", "c3fcd3d76192e4007dfb496cca67e13b");
    check_md5("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789", "d174ab98d277d9f5a5611c2c9f419d9f");
    check_md5("12345678901234567890123456789012345678901234567890123456789012345678901234567890",
              "57edf4a22be3c955ac49da2e2107b67a");
    return 0;
}

TEST_MAIN(run)
