# Progress tracking (bytematch.dev)

The progress report itself (objdiff's `report.json`, version 2) is written by `match.exe --gate --report`; this file
describes only how it is sent to [bytematch.dev](https://bytematch.dev).

## Upload (progress.exe)

```
build\tools\progress.exe upload [<report.json>] [--version <id>] [--dry-run] [--allow-dirty]
```

`<report.json>` defaults to `build\report\report.json`. The report must be non-empty, start with `{` (objdiff reads
anything else as protobuf) and parse as JSON with a top-level `"version": 2`.

**Settings**, in `config/local.json` (all optional keys, never committed):

| key | value |
|---|---|
| `bytematch_project` | `"owner/repo"` of the project on bytematch.dev (required) |
| `bytematch_version` | the version id to upload, when `--version` is not given (one of the two is required) |
| `bytematch_url` | the server, default `https://bytematch.dev`; a self-hosted instance or a local test server (`http://127.0.0.1:8765`) |
| `bytematch_token` | the project's upload token (`bm_...`, made once on bytematch.dev's manage page) |

The token comes from the environment variable `BYTEMATCH_TOKEN` first, else `bytematch_token`. It is never printed
beyond its first three characters.

**What is sent:** `POST {bytematch_url}/api/v1/projects/{owner}/{repo}/reports` with the query `version`, `commit`
(`git rev-parse HEAD`), `commit_message` (the commit's subject) and `commit_timestamp` (the committer date, ISO 8601),
each URL-encoded; the header `Authorization: Bearer <token>`; `Content-Type: application/json`; the report's bytes as
the body. The server answers `{"stored": [...], "url": "..."}`; the status and the response are printed, and the
`url` when there is one.

`--dry-run` does everything but the request: it prints the method, the full URL, the headers (token redacted) and
the body size. `--allow-dirty` sends although `src`, `config` or `tools` have uncommitted changes.

**The repository must be committed and clean** (`git status --porcelain -- src config tools` prints nothing): the
report is stored against the commit, so it must describe that commit's sources.

**Exit codes:** 0 sent and accepted (2xx); 1 the server refused (any other status) or the network failed; 2 usage or
setup error (a missing setting, a dirty tree, a missing or invalid report).
