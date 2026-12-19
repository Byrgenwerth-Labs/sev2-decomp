/* Files: mkdir -p, atomic write and read back, size, mtime, recursive listing, removal; config root discovery. */
#include <stdlib.h>
#include <windows.h>

#include "sev2/config.h"
#include "sev2/fs.h"
#include "test.h"

static void write_text(const char *dir, const char *name, const char *text) {
    char *path = path_join(dir, name);
    CHECK(fs_write_atomic(path, text, strlen(text)));
    free(path);
}

static int run(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: test_fs <scratch folder>\n");
        return 1;
    }
    char *root = fs_abspath(argv[1]);
    char *sub = path_join(root, "a\\b\\c");
    REQUIRE(fs_mkdirs(sub));
    REQUIRE(fs_mkdirs(sub)); /* again: already there */
    CHECK(fs_is_dir(sub) && !fs_is_file(sub));

    write_text(sub, "deep.txt", "deep");
    write_text(root, "top.txt", "top");
    write_text(root, "top.txt", "top, rewritten"); /* replaces the file */
    char *top = path_join(root, "top.txt");
    u8 *data;
    size_t size;
    REQUIRE(fs_read(top, &data, &size));
    CHECK(size == 14 && strcmp((char *)data, "top, rewritten") == 0);
    free(data);
    u64 n, mtime;
    CHECK(fs_size(top, &n) && n == 14);
    CHECK(fs_mtime(top, &mtime) && mtime > 0);
    CHECK(fs_exists(top) && fs_is_file(top));

    /* a UTF-8 name goes through the wide calls */
    write_text(root, "\xC3\xA9t\xC3\xA9.txt", "utf8");

    StrList files;
    REQUIRE(fs_list_files(root, &files));
    CHECK(files.len == 3);
    if (files.len == 3) {
        CHECK(str_suffix(files.data[0], "a\\b\\c\\deep.txt"));
        CHECK(str_suffix(files.data[1], "top.txt"));
        CHECK(str_suffix(files.data[2], "\xC3\xA9t\xC3\xA9.txt"));
    }
    for (size_t i = 0; i < files.len; i++) CHECK(fs_remove(files.data[i]));
    strlist_free(&files);
    CHECK(!fs_exists(top));
    CHECK(fs_remove(top)); /* a missing file is fine */

    char *missing = path_join(root, "missing.bin");
    CHECK(!fs_read(missing, &data, &size));
    CHECK(strstr(err_msg(), "missing.bin: cannot open") != NULL);

    /* the tests run from the repository root (CTest's working directory) */
    const char *repo = sev2_root();
    REQUIRE(repo != NULL);
    char *cmake = path_join(repo, "tools\\CMakeLists.txt");
    CHECK(fs_is_file(cmake));
    free(cmake);

    free(missing);
    free(top);
    free(sub);
    free(root);
    return 0;
}

TEST_MAIN(run)
