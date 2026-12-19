/* contract.exe: the matching contract of config/target.json.
 *
 *   contract.exe write    records the target exe and PDB of config/local.json (sizes, hashes, headers, the
 *                         CodeView/PDB pairing) and the expected toolchain in config/target.json
 *   contract.exe verify   checks the local exe, PDB, toolchain and SDK folders against config/target.json: one line
 *                         per check (OK, WARN or FAIL), exit code 0 only when nothing failed
 *
 * In target.json, addresses, file offsets, time stamps and flags are "0x%08X" strings; sizes and counts are
 * numbers. */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sev2/config.h"
#include "sev2/fs.h"
#include "sev2/hash.h"
#include "sev2/json.h"
#include "sev2/msf.h"
#include "sev2/pe.h"
#include "sev2/str.h"

/* The sections whose bytes the matching reproduces. */
static const char *const CONTRACT_SECTIONS[] = {".text", ".rdata", ".data", ".reloc"};

/* ---- the expected toolchain (written into target.json, read back by verify) ----------------------------------- */

typedef struct {
    const char *file;     /* under local.json "vc9" */
    const char *version;  /* NULL: presence only */
    const char *warn_ok;  /* a version accepted with a warning, or NULL */
    const char *note;
} ToolFile;

static const ToolFile TOOL_FILES[] = {
    {"bin\\cl.exe", "15.0.30729.1", NULL, "VS2008 SP1 compiler driver (15.00.30729.01)"},
    {"bin\\c1xx.dll", "15.0.30729.4455", "15.0.30729.1",
     "C++ front end of VS2008 SP1 + hotfix KB976656, as the PDB's S_COMPILE3 records give it; SP1's own front end "
     "is accepted with a warning"},
    {"bin\\c2.dll", "15.0.30729.1", NULL, "VS2008 SP1 back end"},
    {"bin\\link.exe", "9.0.30729.1", NULL, "VS2008 SP1 linker (9.00.30729.01)"},
    {"bin\\mspdb80.dll", NULL, NULL, "PDB writer used by cl /Zi and link"},
};

typedef struct {
    const char *key; /* local.json key of the SDK folder */
    const char *name;
} Sdk;

static const Sdk SDKS[] = {
    {"winsdk", "Windows SDK v6.0A"},
    {"dxsdk", "DirectX SDK (June 2010)"},
};

/* ---- helpers --------------------------------------------------------------------------------------------------- */

static Json *hex32(u32 v) {
    char buf[16];
    snprintf(buf, sizeof buf, "0x%08X", v);
    return json_str(buf);
}

static void version_text(const u16 v[4], char out[32]) { snprintf(out, 32, "%u.%u.%u.%u", v[0], v[1], v[2], v[3]); }

static bool parse_version(const char *s, u16 out[4]) {
    StrList parts = str_split(s, '.');
    bool ok = parts.len == 4;
    for (size_t i = 0; ok && i < 4; i++) {
        u64 v;
        ok = str_parse_u64(parts.data[i], &v) && v <= 0xFFFF;
        if (ok) out[i] = (u16)v;
    }
    strlist_free(&parts);
    return ok;
}

static Json *codeview_json(const PeCodeView *cv) {
    char guid[39];
    guid_format(cv->guid, guid);
    Json *o = json_object();
    json_set(o, "guid", json_str(guid));
    json_set(o, "age", json_uint(cv->age));
    json_set(o, "pdb_path", json_str(cv->pdb_path));
    return o;
}

static Json *pdb_info_json(const PdbInfo *info) {
    char guid[39];
    guid_format(info->guid, guid);
    Json *o = json_object();
    json_set(o, "version", json_uint(info->version));
    json_set(o, "signature", hex32(info->signature));
    json_set(o, "age", json_uint(info->age));
    json_set(o, "guid", json_str(guid));
    return o;
}

/* The local exe and PDB of local.json, opened and hashed. */
typedef struct {
    Config local;
    const char *exe_path, *pdb_path;
    Pe pe;
    PeCodeView cv;
    Msf msf;
    PdbInfo info;
    char exe_sha[65], pdb_sha[65];
} Inputs;

static void inputs_free(Inputs *in) {
    pdb_info_free(&in->info);
    msf_close(&in->msf);
    pe_codeview_free(&in->cv);
    pe_free(&in->pe);
    config_free(&in->local);
}

/* ---- write ----------------------------------------------------------------------------------------------------- */

static int cmd_write(void) {
    Inputs in = {0};
    if (!config_load(&in.local, "local.json") || !(in.exe_path = config_str(&in.local, "exe")) ||
        !(in.pdb_path = config_str(&in.local, "pdb")) || !pe_load(&in.pe, in.exe_path) ||
        !pe_codeview(&in.pe, &in.cv) || !msf_open(&in.msf, in.pdb_path) || !pdb_info_read(&in.msf, &in.info))
        fatal("%s", err_msg());

    Json *root = json_object();
    Json *exe = json_set(root, "exe", json_object());
    sha256_hex(in.pe.data, in.pe.size, in.exe_sha);
    json_set(exe, "file", json_str(path_basename(in.exe_path)));
    json_set(exe, "size", json_uint(in.pe.size));
    json_set(exe, "sha256", json_str(in.exe_sha));
    json_set(exe, "timestamp", hex32(in.pe.timestamp));
    char linker[16];
    snprintf(linker, sizeof linker, "%u.%02u", in.pe.linker_major, in.pe.linker_minor);
    json_set(exe, "linker_version", json_str(linker));
    json_set(exe, "image_base", hex32(in.pe.image_base));
    json_set(exe, "entry_point", hex32(in.pe.image_base + in.pe.entry_rva));
    json_set(exe, "size_of_image", json_uint(in.pe.size_of_image));
    Json *sections = json_set(exe, "sections", json_array());
    for (u16 i = 0; i < in.pe.nsections; i++) {
        const PeSection *s = &in.pe.sections[i];
        Json *o = json_push(sections, json_object());
        json_set(o, "name", json_str(s->name));
        json_set(o, "va", hex32(in.pe.image_base + s->rva));
        json_set(o, "vsize", json_uint(s->vsize));
        json_set(o, "raw_offset", hex32(s->raw_offset));
        json_set(o, "raw_size", json_uint(s->raw_size));
        json_set(o, "characteristics", hex32(s->characteristics));
        if (s->raw_size) {
            char sha[65];
            sha256_hex(in.pe.data + s->raw_offset, s->raw_size, sha);
            json_set(o, "sha256", json_str(sha));
        } else {
            json_set(o, "sha256", json_null());
        }
    }
    Json *contract = json_set(exe, "contract_sections", json_array());
    for (size_t i = 0; i < COUNTOF(CONTRACT_SECTIONS); i++) json_push(contract, json_str(CONTRACT_SECTIONS[i]));
    json_set(exe, "codeview", codeview_json(&in.cv));

    Json *pdb = json_set(root, "pdb", json_object());
    sha256_hex(in.msf.data, in.msf.size, in.pdb_sha);
    json_set(pdb, "file", json_str(path_basename(in.pdb_path)));
    json_set(pdb, "size", json_uint(in.msf.size));
    json_set(pdb, "sha256", json_str(in.pdb_sha));
    json_set(pdb, "block_size", json_uint(in.msf.block_size));
    json_set(pdb, "block_count", json_uint(in.msf.nblocks));
    json_set(pdb, "info", pdb_info_json(&in.info));

    Json *tc = json_set(root, "toolchain", json_object());
    json_set(tc, "name", json_str("Visual C++ 2008 SP1 (cl 15.00.30729.01) with hotfix KB976656 (front end "
                                  "15.0.30729.4455)"));
    Json *files = json_set(tc, "vc9_files", json_array());
    for (size_t i = 0; i < COUNTOF(TOOL_FILES); i++) {
        const ToolFile *f = &TOOL_FILES[i];
        Json *o = json_push(files, json_object());
        json_set(o, "file", json_str(f->file));
        if (f->version) json_set(o, "version", json_str(f->version));
        if (f->warn_ok) json_set(o, "accepted_with_warning", json_str(f->warn_ok));
        json_set(o, "note", json_str(f->note));
    }
    Json *sdks = json_set(tc, "sdks", json_array());
    for (size_t i = 0; i < COUNTOF(SDKS); i++) {
        Json *o = json_push(sdks, json_object());
        json_set(o, "key", json_str(SDKS[i].key));
        json_set(o, "name", json_str(SDKS[i].name));
        json_set(o, "include", json_str("Include"));
    }

    char *out = sev2_path("config\\target.json");
    if (!json_save(out, root)) fatal("%s", err_msg());
    printf("wrote %s\n", out);
    if (memcmp(in.cv.guid, in.info.guid, 16) != 0 || in.cv.age != in.info.age)
        printf("note: the exe's CodeView GUID/age (%s) and the PDB info stream's differ\n",
               json_get_str(json_get(exe, "codeview"), "guid"));
    free(out);
    json_free(root);
    inputs_free(&in);
    return 0;
}

/* ---- verify ---------------------------------------------------------------------------------------------------- */

static int g_failures, g_warnings;

static void report(const char *status, const char *fmt, ...) {
    if (strcmp(status, "FAIL") == 0) g_failures++;
    if (strcmp(status, "WARN") == 0) g_warnings++;
    va_list ap;
    va_start(ap, fmt);
    printf("%-4s ", status);
    vprintf(fmt, ap);
    va_end(ap);
    putchar('\n');
}

static void check_str(const char *what, const char *expected, const char *actual) {
    if (expected && actual && strcmp(expected, actual) == 0) report("OK", "%s %s", what, actual);
    else report("FAIL", "%s %s, expected %s", what, actual ? actual : "(none)", expected ? expected : "(none)");
}

static void check_u64(const char *what, const Json *obj, const char *key, u64 actual) {
    u64 expected;
    if (!json_get_u64(obj, key, &expected)) report("FAIL", "%s: target.json has no %s", what, key);
    else if (expected == actual) report("OK", "%s %llu", what, (unsigned long long)actual);
    else report("FAIL", "%s %llu, expected %llu", what, (unsigned long long)actual, (unsigned long long)expected);
}

static void verify_exe(const Json *target, const char *path) {
    const Json *exe = json_get(target, "exe");
    Pe pe;
    if (!pe_load(&pe, path)) {
        report("FAIL", "exe: %s", err_msg());
        return;
    }
    check_u64("exe size", exe, "size", pe.size);
    char sha[65];
    sha256_hex(pe.data, pe.size, sha);
    check_str("exe sha256", json_get_str(exe, "sha256"), sha);
    char ts[16];
    snprintf(ts, sizeof ts, "0x%08X", pe.timestamp);
    check_str("exe timestamp", json_get_str(exe, "timestamp"), ts);
    const Json *sections = json_get(exe, "sections");
    for (size_t i = 0; i < json_len(sections); i++) {
        const Json *s = json_at(sections, i);
        const char *name = json_get_str(s, "name");
        const char *want = json_get_str(s, "sha256");
        const PeSection *sec = name ? pe_section(&pe, name) : NULL;
        char what[64];
        snprintf(what, sizeof what, "section %s sha256", name ? name : "?");
        if (!sec) {
            report("FAIL", "section %s: missing from the exe", name ? name : "?");
        } else if (!want) {
            if (sec->raw_size) report("FAIL", "section %s: has raw data, expected none", name);
            else report("OK", "section %s: no raw data", name);
        } else if (!sec->raw_size) {
            report("FAIL", "section %s: no raw data, expected sha256 %s", name, want);
        } else {
            sha256_hex(pe.data + sec->raw_offset, sec->raw_size, sha);
            check_str(what, want, sha);
        }
    }
    PeCodeView cv;
    const Json *want_cv = json_get(exe, "codeview");
    if (!pe_codeview(&pe, &cv)) {
        report("FAIL", "exe CodeView: %s", err_msg());
    } else {
        char guid[39];
        guid_format(cv.guid, guid);
        check_str("exe CodeView GUID", json_get_str(want_cv, "guid"), guid);
        check_u64("exe CodeView age", want_cv, "age", cv.age);
        pe_codeview_free(&cv);
    }
    pe_free(&pe);
}

static void verify_pdb(const Json *target, const char *path) {
    const Json *pdb = json_get(target, "pdb");
    const Json *exe_cv = json_get(json_get(target, "exe"), "codeview");
    Msf msf;
    if (!msf_open(&msf, path)) {
        report("FAIL", "pdb: %s", err_msg());
        return;
    }
    check_u64("pdb size", pdb, "size", msf.size);
    char sha[65];
    sha256_hex(msf.data, msf.size, sha);
    check_str("pdb sha256", json_get_str(pdb, "sha256"), sha);
    check_u64("pdb block size", pdb, "block_size", msf.block_size);
    check_u64("pdb block count", pdb, "block_count", msf.nblocks);
    PdbInfo info;
    if (!pdb_info_read(&msf, &info)) {
        report("FAIL", "pdb info stream: %s", err_msg());
    } else {
        char guid[39];
        guid_format(info.guid, guid);
        const char *exe_guid = json_get_str(exe_cv, "guid");
        u64 exe_age = 0;
        json_get_u64(exe_cv, "age", &exe_age);
        if (exe_guid && strcmp(exe_guid, guid) == 0 && exe_age == info.age)
            report("OK", "pdb pairs with the exe: GUID %s, age %u", guid, info.age);
        else
            report("FAIL", "pdb GUID %s age %u, the exe's CodeView record names %s age %llu", guid, info.age,
                   exe_guid ? exe_guid : "(none)", (unsigned long long)exe_age);
        pdb_info_free(&info);
    }
    msf_close(&msf);
}

/* One toolchain file: present, and of the expected file version (or the one accepted with a warning). */
static void check_tool_file(const char *path, const char *want, const char *warn_ok) {
    u16 have[4], expected[4], acceptable[4];
    char text[32];
    if (!fs_is_file(path)) {
        report("FAIL", "%s: missing", path);
        return;
    }
    if (!want) {
        report("OK", "%s: present", path);
        return;
    }
    if (!pe_file_version(path, have)) {
        report("FAIL", "%s", err_msg());
        return;
    }
    if (!parse_version(want, expected)) {
        report("FAIL", "%s: target.json version \"%s\" is not a.b.c.d", path, want);
        return;
    }
    version_text(have, text);
    if (memcmp(have, expected, sizeof have) == 0)
        report("OK", "%s %s", path, text);
    else if (warn_ok && parse_version(warn_ok, acceptable) && memcmp(have, acceptable, sizeof have) == 0)
        report("WARN", "%s %s, expected %s (accepted)", path, text, want);
    else
        report("FAIL", "%s %s, expected %s", path, text, want);
}

static void verify_toolchain(const Json *target, const Config *local) {
    const Json *tc = json_get(target, "toolchain");
    const char *vc9 = json_get_str(local->json, "vc9");
    const Json *files = json_get(tc, "vc9_files");
    if (!vc9) {
        report("FAIL", "toolchain: %s has no \"vc9\"", local->path);
    } else if (!fs_is_dir(vc9)) {
        report("FAIL", "toolchain: vc9 folder %s is missing", vc9);
    } else {
        for (size_t i = 0; i < json_len(files); i++) {
            const Json *f = json_at(files, i);
            const char *rel = json_get_str(f, "file");
            const char *want = json_get_str(f, "version");
            const char *warn_ok = json_get_str(f, "accepted_with_warning");
            if (!rel) continue;
            char *path = path_join(vc9, rel);
            check_tool_file(path, want, warn_ok);
            free(path);
        }
    }
    const Json *sdks = json_get(tc, "sdks");
    for (size_t i = 0; i < json_len(sdks); i++) {
        const Json *s = json_at(sdks, i);
        const char *key = json_get_str(s, "key"), *name = json_get_str(s, "name");
        const char *sub = json_get_str(s, "include");
        const char *dir = key ? json_get_str(local->json, key) : NULL;
        if (!dir) {
            report("FAIL", "%s: %s has no \"%s\"", name ? name : "sdk", local->path, key ? key : "?");
            continue;
        }
        char *inc = path_join(dir, sub ? sub : "Include");
        if (fs_is_dir(inc)) report("OK", "%s: %s", name ? name : key, inc);
        else report("FAIL", "%s: %s is missing", name ? name : key, inc);
        free(inc);
    }
}

static int cmd_verify(void) {
    Config target, local;
    if (!config_load(&target, "target.json")) fatal("%s", err_msg());
    if (!config_load(&local, "local.json")) fatal("%s", err_msg());
    const char *exe = config_str(&local, "exe");
    if (exe) verify_exe(target.json, exe);
    else report("FAIL", "%s", err_msg());
    const char *pdb = config_str(&local, "pdb");
    if (pdb) verify_pdb(target.json, pdb);
    else report("FAIL", "%s", err_msg());
    verify_toolchain(target.json, &local);
    printf("%d failed, %d warnings\n", g_failures, g_warnings);
    config_free(&target);
    config_free(&local);
    return g_failures ? 1 : 0;
}

static int run(int argc, char **argv) {
    if (argc == 2 && strcmp(argv[1], "write") == 0) return cmd_write();
    if (argc == 2 && strcmp(argv[1], "verify") == 0) return cmd_verify();
    fprintf(stderr, "usage: contract.exe write | verify\n"
                    "  write   record the exe, PDB and expected toolchain in config/target.json\n"
                    "  verify  check the local exe, PDB, toolchain and SDKs against config/target.json\n");
    return 2;
}

SEV2_MAIN(run)
