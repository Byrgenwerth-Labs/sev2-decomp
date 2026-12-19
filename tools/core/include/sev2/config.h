/* The repository root and its config files (docs/building.md).
 *
 * The root is SEV2_ROOT when that is set, else the nearest folder at or above the current directory that holds
 * both tools\CMakeLists.txt and config\. config/local.json (machine-specific paths: exe, pdb, vc9, winsdk, dxsdk)
 * and config/target.json (the contract that `contract.exe write` records) are read as JSON. */
#pragma once
#include "base.h"
#include "json.h"

const char *sev2_root(void);              /* NULL (err_msg set) when there is none; found once per process */
char *sev2_path(const char *relative);    /* root\relative, normalised, allocated; NULL without a root */

typedef struct {
    char *path; /* the file read */
    Json *json;
} Config;

bool config_load(Config *cfg, const char *name);             /* config/<name>, e.g. "local.json" */
const char *config_str(const Config *cfg, const char *key);  /* a string member; NULL + err naming file and key */
void config_free(Config *cfg);
