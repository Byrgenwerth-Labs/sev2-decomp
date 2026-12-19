/* The repository root and the config files (config.h). */
#include <stdlib.h>
#include <string.h>
#include <windows.h>

#include "sev2/config.h"
#include "sev2/fs.h"
#include "sev2/win.h"

static bool is_root(const char *dir) {
    char *tools = path_join(dir, "tools\\CMakeLists.txt"), *config = path_join(dir, "config");
    bool yes = fs_is_file(tools) && fs_is_dir(config);
    free(tools);
    free(config);
    return yes;
}

static char *find_root(void) {
    wchar_t buf[4096];
    DWORD n = GetEnvironmentVariableW(L"SEV2_ROOT", buf, (DWORD)COUNTOF(buf));
    if (n && n < COUNTOF(buf)) {
        char *env = wide_to_utf8(buf);
        char *root = fs_abspath(env);
        free(env);
        if (is_root(root)) return root;
        err_set("SEV2_ROOT=%s does not hold tools\\CMakeLists.txt and config\\", root);
        free(root);
        return NULL;
    }
    char *cwd = fs_cwd();
    char *dir = fs_abspath(cwd);
    for (;;) {
        if (is_root(dir)) {
            free(cwd);
            return dir;
        }
        char *parent = path_dirname(dir);
        bool top = !*parent || strcmp(parent, dir) == 0;
        free(dir);
        dir = parent;
        if (top) break;
    }
    free(dir);
    err_set("no repository root at or above %s (set SEV2_ROOT)", cwd);
    free(cwd);
    return NULL;
}

static char *g_root;
static char *g_root_error;

static BOOL CALLBACK init_root(PINIT_ONCE once, PVOID param, PVOID *context) {
    (void)once;
    (void)param;
    (void)context;
    g_root = find_root();
    if (!g_root) g_root_error = xstrdup(err_msg());
    return TRUE;
}

const char *sev2_root(void) {
    static INIT_ONCE once = INIT_ONCE_STATIC_INIT;
    InitOnceExecuteOnce(&once, init_root, NULL, NULL);
    if (!g_root) err_set("%s", g_root_error);
    return g_root;
}

char *sev2_path(const char *relative) {
    const char *root = sev2_root();
    return root ? path_join(root, relative) : NULL;
}

bool config_load(Config *cfg, const char *name) {
    memset(cfg, 0, sizeof *cfg);
    char *rel = xprintf("config\\%s", name);
    cfg->path = sev2_path(rel);
    free(rel);
    if (!cfg->path) return false;
    cfg->json = json_load(cfg->path);
    if (cfg->json && cfg->json->type != JSON_OBJECT) {
        err_set("%s: not a JSON object", cfg->path);
        json_free(cfg->json);
        cfg->json = NULL;
    }
    if (!cfg->json) {
        free(cfg->path);
        cfg->path = NULL;
        return false;
    }
    return true;
}

const char *config_str(const Config *cfg, const char *key) {
    const char *s = json_get_str(cfg->json, key);
    if (!s) err_set("%s: no string \"%s\"", cfg->path, key);
    return s;
}

void config_free(Config *cfg) {
    json_free(cfg->json);
    free(cfg->path);
    memset(cfg, 0, sizeof *cfg);
}
