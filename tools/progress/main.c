/* progress.exe: progress tracking (bytematch.dev upload and local status page, docs/progress.md).
 *
 *   progress.exe upload [<report.json>] [--version <id>] [--dry-run] [--allow-dirty]
 *   progress.exe status [--report <report.json>] [--out <dir>] [--readme <path>] [--no-readme]
 *
 * Exit codes: 0 ok, 1 server refused or network failed (upload), 2 usage or setup error. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <winhttp.h>

#include "sev2/config.h"
#include "sev2/fs.h"
#include "sev2/proc.h"
#include "sev2/win.h"
#include "status.h"
#include "upload.h"

#define EXIT_REFUSED 1
#define EXIT_SETUP 2
#define DEFAULT_URL "https://bytematch.dev"

/* stdout of `git <args>` in the repository root, trimmed; NULL (err_msg set) when git fails. */
static char *git(const char *root, const char *args) {
    StrBuf cmd = {0};
    sb_puts(&cmd, "git ");
    sb_puts(&cmd, args);
    ProcSpec spec = {.cmdline = sb_cstr(&cmd), .cwd = root, .timeout_ms = 60000};
    ProcResult r;
    char *out = NULL;
    if (!proc_run(&spec, &r)) {
        err_prefix("git %s", args);
    } else {
        if (r.timed_out || r.exit_code != 0) {
            err_set("git %s failed (exit code %u): %s", args, r.exit_code, r.output);
        } else {
            out = xstrdup(str_trim(r.output));
        }
        proc_result_free(&r);
    }
    sb_free(&cmd);
    return out;
}

static char *env_token(void) {
    wchar_t buf[512];
    DWORD n = GetEnvironmentVariableW(L"BYTEMATCH_TOKEN", buf, (DWORD)COUNTOF(buf));
    if (!n || n >= COUNTOF(buf)) return NULL;
    return wide_to_utf8(buf);
}

typedef struct {
    int status;     /* HTTP status */
    char *body;
} Response;

static bool http_post(const char *url, const char *token, const u8 *body, size_t size, Response *resp) {
    bool ok = false;
    HINTERNET session = NULL, conn = NULL, req = NULL;
    wchar_t *wurl = utf8_to_wide(url), *whead = NULL;
    wchar_t host[256], path[4096], extra[8192], target[4096 + 8192];
    URL_COMPONENTS uc = {.dwStructSize = sizeof uc};
    uc.lpszHostName = host;
    uc.dwHostNameLength = (DWORD)COUNTOF(host);
    uc.lpszUrlPath = path;
    uc.dwUrlPathLength = (DWORD)COUNTOF(path);
    uc.lpszExtraInfo = extra;
    uc.dwExtraInfoLength = (DWORD)COUNTOF(extra);
    DWORD flags = 0;
    if (!WinHttpCrackUrl(wurl, 0, 0, &uc)) {
        err_set("%s: not a valid URL (%s)", url, win_error_text(GetLastError()));
        goto done;
    }
    /* WinHttpOpenRequest takes the path and the query as one string */
    swprintf(target, COUNTOF(target), L"%ls%ls", path, extra);
    if (uc.nScheme == INTERNET_SCHEME_HTTPS) flags |= WINHTTP_FLAG_SECURE;
    else if (uc.nScheme != INTERNET_SCHEME_HTTP) {
        err_set("%s: only http and https are supported", url);
        goto done;
    }
    session = WinHttpOpen(L"sev2-progress/1.0", WINHTTP_ACCESS_TYPE_AUTOMATIC_PROXY, NULL, NULL, 0);
    if (!session) {
        err_set("WinHttpOpen: %s", win_error_text(GetLastError()));
        goto done;
    }
    WinHttpSetTimeouts(session, 60000, 60000, 60000, 60000);
    conn = WinHttpConnect(session, host, uc.nPort, 0);
    if (!conn) {
        err_set("cannot connect to %ls: %s", host, win_error_text(GetLastError()));
        goto done;
    }
    req = WinHttpOpenRequest(conn, L"POST", target, NULL, WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES, flags);
    if (!req) {
        err_set("WinHttpOpenRequest: %s", win_error_text(GetLastError()));
        goto done;
    }
    char *head = xprintf("Authorization: Bearer %s\r\nContent-Type: application/json\r\n", token);
    whead = utf8_to_wide(head);
    free(head);
    if (!WinHttpSendRequest(req, whead, (DWORD)-1, (LPVOID)body, (DWORD)size, (DWORD)size, 0)) {
        err_set("sending the request: %s", win_error_text(GetLastError()));
        goto done;
    }
    if (!WinHttpReceiveResponse(req, NULL)) {
        err_set("receiving the response: %s", win_error_text(GetLastError()));
        goto done;
    }
    DWORD status = 0, len = sizeof status;
    if (!WinHttpQueryHeaders(req, WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER, WINHTTP_HEADER_NAME_BY_INDEX,
                             &status, &len, WINHTTP_NO_HEADER_INDEX)) {
        err_set("reading the status: %s", win_error_text(GetLastError()));
        goto done;
    }
    StrBuf sb = {0};
    for (;;) {
        DWORD avail = 0, got = 0;
        if (!WinHttpQueryDataAvailable(req, &avail) || !avail) break;
        char *chunk = xmalloc(avail);
        if (!WinHttpReadData(req, chunk, avail, &got)) got = 0;
        sb_append(&sb, chunk, got);
        free(chunk);
        if (!got) break;
    }
    resp->status = (int)status;
    resp->body = sb_detach(&sb);
    ok = true;
done:
    if (req) WinHttpCloseHandle(req);
    if (conn) WinHttpCloseHandle(conn);
    if (session) WinHttpCloseHandle(session);
    free(wurl);
    free(whead);
    return ok;
}

static int usage(void) {
    fprintf(stderr, "usage:\n"
                    "  progress.exe upload [<report.json>] [--version <id>] [--dry-run] [--allow-dirty]\n"
                    "    send the objdiff report (default build\\report\\report.json) of the current commit to\n"
                    "    bytematch.dev; settings: config/local.json bytematch_project, bytematch_version,\n"
                    "    bytematch_url, bytematch_token (or the environment variable BYTEMATCH_TOKEN)\n"
                    "  progress.exe status [--report <report.json>] [--out <dir>] [--readme <path>] [--no-readme]\n"
                    "    write <dir>/status.svg and <dir>/status.md (default docs) from the gate report and\n"
                    "    update the <!-- status:begin --> .. <!-- status:end --> block in README.md\n");
    return EXIT_SETUP;
}

static int setup_error(const char *fmt, const char *what) {
    fprintf(stderr, "error: ");
    fprintf(stderr, fmt, what);
    fputc('\n', stderr);
    return EXIT_SETUP;
}

static int cmd_upload(int argc, char **argv) {
    const char *report_arg = NULL, *version_arg = NULL;
    bool dry = false, allow_dirty = false;
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--dry-run") == 0) dry = true;
        else if (strcmp(argv[i], "--allow-dirty") == 0) allow_dirty = true;
        else if (strcmp(argv[i], "--version") == 0 && i + 1 < argc) version_arg = argv[++i];
        else if (argv[i][0] != '-' && !report_arg) report_arg = argv[i];
        else return usage();
    }

    const char *root = sev2_root();
    if (!root) return setup_error("%s", err_msg());
    Config local;
    if (!config_load(&local, "local.json")) return setup_error("%s", err_msg());
    const char *project = json_get_str(local.json, "bytematch_project");
    const char *version = version_arg ? version_arg : json_get_str(local.json, "bytematch_version");
    const char *base = json_get_str(local.json, "bytematch_url");
    if (!base || !*base) base = DEFAULT_URL;
    char *token = env_token();
    if (!token) {
        const char *t = json_get_str(local.json, "bytematch_token");
        if (t) token = xstrdup(t);
    }
    if (!project || !strchr(project, '/'))
        return setup_error("%s: set \"bytematch_project\": \"owner/repo\"", local.path);
    if (!version || !*version)
        return setup_error("%s", "no version: pass --version <id> or set \"bytematch_version\" in config/local.json");
    if ((!token || !*token) && !dry)
        return setup_error("%s", "no token: set the environment variable BYTEMATCH_TOKEN or \"bytematch_token\" in "
                                 "config/local.json (made on bytematch.dev's manage page)");

    char *report_path = report_arg ? fs_abspath(report_arg) : sev2_path("build\\report\\report.json");
    u8 *body;
    size_t size;
    if (!fs_is_file(report_path))
        return setup_error("%s: no such report (write it with match.exe --gate --report)", report_path);
    if (!fs_read(report_path, &body, &size) || !report_check(report_path, body, size))
        return setup_error("%s", err_msg());

    char *sha = git(root, "rev-parse HEAD");
    if (!sha) return setup_error("%s", err_msg());
    char *subject = git(root, "log -1 --format=%s");
    char *stamp = subject ? git(root, "log -1 --format=%cI") : NULL;
    if (!subject || !stamp) return setup_error("%s", err_msg());
    char *dirty = git(root, "status --porcelain -- src config tools");
    if (!dirty) return setup_error("%s", err_msg());
    if (*dirty && !allow_dirty) {
        fprintf(stderr, "error: uncommitted changes in src, config or tools: the report would not describe commit "
                        "%.12s (commit them, or pass --allow-dirty)\n%s\n", sha, dirty);
        return EXIT_SETUP;
    }

    StrBuf url = {0};
    size_t blen = strlen(base);
    while (blen && base[blen - 1] == '/') blen--;
    sb_append(&url, base, blen);
    sb_printf(&url, "/api/v1/projects/%s/reports?version=", project);
    url_encode(&url, version);
    sb_puts(&url, "&commit=");
    url_encode(&url, sha);
    sb_puts(&url, "&commit_message=");
    url_encode(&url, subject);
    sb_puts(&url, "&commit_timestamp=");
    url_encode(&url, stamp);

    if (dry) {
        StrBuf red = {0};
        if (token && *token) token_redact(&red, token);
        else sb_puts(&red, "(none)");
        printf("POST %s\nAuthorization: Bearer %s\nContent-Type: application/json\nbody: %zu bytes (%s)\n"
               "dry run: nothing sent\n", sb_cstr(&url), sb_cstr(&red), size, report_path);
        sb_free(&red);
        return 0;
    }

    printf("uploading %s (%zu bytes) for commit %.12s, version %s\n", report_path, size, sha, version);
    Response resp = {0};
    if (!http_post(sb_cstr(&url), token, body, size, &resp)) {
        fprintf(stderr, "error: %s\n", err_msg());
        return EXIT_REFUSED;
    }
    printf("HTTP %d\n%s\n", resp.status, resp.body);
    if (resp.status < 200 || resp.status > 299) return EXIT_REFUSED;
    Json *j = json_parse(resp.body, strlen(resp.body), "response");
    const char *page = j ? json_get_str(j, "url") : NULL;
    if (page) printf("uploaded: %s\n", page);
    json_free(j);
    return 0;
}

static char *readme_image_rel(const char *readme_path, const char *svg_path) {
    char *rdir = path_dirname(readme_path);
    char *prefix = xprintf("%s\\", rdir);
    StrBuf sb = {0};
    const char *rel = svg_path;
    if (*rdir && str_iprefix(svg_path, prefix)) rel = svg_path + strlen(prefix);
    for (const char *p = rel; *p; p++) sb_putc(&sb, *p == '\\' ? '/' : *p);
    free(prefix);
    free(rdir);
    return sb_detach(&sb);
}

static int cmd_status(int argc, char **argv) {
    const char *report_arg = NULL, *out_arg = NULL, *readme_arg = NULL;
    bool no_readme = false;
    for (int i = 2; i < argc; i++) {
        if (strcmp(argv[i], "--report") == 0 && i + 1 < argc) report_arg = argv[++i];
        else if (strcmp(argv[i], "--out") == 0 && i + 1 < argc) out_arg = argv[++i];
        else if (strcmp(argv[i], "--readme") == 0 && i + 1 < argc) readme_arg = argv[++i];
        else if (strcmp(argv[i], "--no-readme") == 0) no_readme = true;
        else return usage();
    }

    char *report_path = report_arg ? fs_abspath(report_arg) : sev2_path("build\\report\\report.json");
    if (!report_path) return setup_error("%s", err_msg());
    char *out_dir = out_arg ? fs_abspath(out_arg) : sev2_path("docs");
    if (!out_dir) {
        free(report_path);
        return setup_error("%s", err_msg());
    }
    char *readme_path = NULL;
    if (!no_readme) {
        readme_path = readme_arg ? fs_abspath(readme_arg) : sev2_path("README.md");
        if (!readme_path) {
            free(report_path);
            free(out_dir);
            return setup_error("%s", err_msg());
        }
    }

    u8 *data = NULL;
    size_t size = 0;
    if (!fs_is_file(report_path)) {
        int rc = setup_error("%s: no such report (write it with match.exe --gate --report)", report_path);
        free(report_path);
        free(out_dir);
        free(readme_path);
        return rc;
    }
    if (!fs_read(report_path, &data, &size)) {
        int rc = setup_error("%s", err_msg());
        free(report_path);
        free(out_dir);
        free(readme_path);
        return rc;
    }

    StatusReport rep;
    bool ok = status_parse_report(report_path, data, size, &rep);
    free(data);
    if (!ok) {
        int rc = setup_error("%s", err_msg());
        free(report_path);
        free(out_dir);
        free(readme_path);
        return rc;
    }

    StrBuf svg = {0}, md = {0};
    status_render_svg(&rep, &svg);
    status_render_markdown(&rep, "status.svg", &md);

    char *svg_path = path_join(out_dir, "status.svg");
    char *md_path = path_join(out_dir, "status.md");
    if (!fs_mkdirs(out_dir) || !fs_write_atomic(svg_path, svg.data, svg.len) ||
        !fs_write_atomic(md_path, md.data, md.len)) {
        int rc = setup_error("%s", err_msg());
        sb_free(&svg);
        sb_free(&md);
        free(svg_path);
        free(md_path);
        status_report_free(&rep);
        free(report_path);
        free(out_dir);
        free(readme_path);
        return rc;
    }

    if (readme_path) {
        u8 *rdata = NULL;
        size_t rsize = 0;
        if (!fs_read(readme_path, &rdata, &rsize)) {
            int rc = setup_error("%s", err_msg());
            sb_free(&svg);
            sb_free(&md);
            free(svg_path);
            free(md_path);
            status_report_free(&rep);
            free(report_path);
            free(out_dir);
            free(readme_path);
            return rc;
        }
        char *img_rel = readme_image_rel(readme_path, svg_path);
        StrBuf updated = {0};
        bool rok = status_rewrite_readme_text(readme_path, (const char *)rdata, &rep, img_rel, &updated) &&
                   fs_write_atomic(readme_path, updated.data, updated.len);
        free(img_rel);
        free(rdata);
        sb_free(&updated);
        if (!rok) {
            int rc = setup_error("%s", err_msg());
            sb_free(&svg);
            sb_free(&md);
            free(svg_path);
            free(md_path);
            status_report_free(&rep);
            free(report_path);
            free(out_dir);
            free(readme_path);
            return rc;
        }
    }

    /* The README's banner (docs/readme/banner-*.svg, beside the README): its figures, when it has them. */
    if (readme_path) {
        StatusBannerFigure figures[2];
        status_banner_figures(&rep, figures);
        char *rdir = path_dirname(readme_path);
        const char *themes[2] = {"dark", "light"};
        for (int t = 0; t < 2; t++) {
            char *name = xprintf("banner-%s.svg", themes[t]);
            char *readme_dir = path_join(rdir, "docs\\readme");
            char *path = path_join(readme_dir, name);
            u8 *bdata = NULL;
            size_t bsize = 0;
            if (fs_is_file(path) && fs_read(path, &bdata, &bsize)) {
                char *before = xprintf("%.*s", (int)bsize, (const char *)bdata);
                StrBuf after = {0};
                status_fill_banner(before, figures, 2, &after);
                if (strcmp(before, sb_cstr(&after)) != 0) {
                    if (!fs_write_atomic(path, after.data, after.len)) fprintf(stderr, "status: %s\n", err_msg());
                    else printf("status: %s: %s functions, %s of the code matched\n", path, figures[0].text, figures[1].text);
                }
                sb_free(&after);
                free(before);
                free(bdata);
            }
            free(path);
            free(readme_dir);
            free(name);
        }
        free(rdir);
    }

    double fpct = rep.total.total_functions
                      ? 100.0 * (double)rep.total.matched_functions / (double)rep.total.total_functions
                      : 0.0;
    double cpct = rep.total.total_code ? 100.0 * (double)rep.total.matched_code / (double)rep.total.total_code : 0.0;
    printf("status: wrote %s (%zu bytes), %s%s%s\n", svg_path, svg.len, md_path, readme_path ? ", " : "",
           readme_path ? readme_path : "");
    printf("status: %u of %u functions matched (%.1f%%), %u in progress; %llu of %llu KB of code (%.1f%%); "
           "%u of %u complete units\n",
           rep.total.matched_functions, rep.total.total_functions, fpct, rep.total.in_progress_functions,
           (unsigned long long)((rep.total.matched_code + 512) / 1024),
           (unsigned long long)((rep.total.total_code + 512) / 1024), cpct, rep.total.complete_units,
           rep.total.total_units);

    sb_free(&svg);
    sb_free(&md);
    free(svg_path);
    free(md_path);
    status_report_free(&rep);
    free(report_path);
    free(out_dir);
    free(readme_path);
    return 0;
}

static int run(int argc, char **argv) {
    if (argc >= 2 && strcmp(argv[1], "upload") == 0) return cmd_upload(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "status") == 0) return cmd_status(argc, argv);
    return usage();
}

SEV2_MAIN(run)
