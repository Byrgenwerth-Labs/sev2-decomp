# Progress tracking (bytematch.dev)

[bytematch.dev](https://bytematch.dev) tracks matching-decompilation projects from objdiff's progress report
(`report.json`). The gate writes one (`match.exe --gate --report`) and `progress.exe upload` sends it.

```
build\tools\match.exe --gate --report build\report\report.json
build\tools\progress.exe upload --version <id>
```

## The report (match.exe --gate --report)

objdiff's `report.json`, **version 2** (`objdiff-core/protos/report.proto`), written as compact JSON that starts with
`{`: snake_case members, 64-bit integers as strings (protobuf's JSON mapping, as objdiff writes them),
percentages from 0 to 100. It is made from what the gate spliced, so a function or global counts in it exactly when
it counts for the gate ([match.md](match.md), "The byte gate"), and only on a gate run.

- **Units:** one per module of the project: a module compiled from a `.c` or `.cpp` under
  `C:\SourceCode\ASURA_ROOT\` with a command line (1,368 here; library objects such as the CRT's are not units).
  `name` is the unit's path under `src/` without its extension, with `/` (`Asura/PC-CLI/Debugging/Asura_PC_PIX`);
  `metadata.source_path` the file (`src/Asura/PC-CLI/Debugging/Asura_PC_PIX.cpp`); `metadata.progress_categories`
  one category; `metadata.complete` as below.
- **Functions:** every procedure the PDB places in the module (`gproc`, `lproc`): `name` the decorated name (the
  PDB's name for a static), `size` the contribution's size (the code and the RTC descriptors after it),
  `metadata.demangled_name` the PDB's name, `metadata.virtual_address` the address, `address` the offset in
  `.text`. `fuzzy_match_percent` is 100 only for a function that counts, else the best instruction similarity of any
  compile of it capped below 100 (0 when no unit compiles it): navigation only.
- **Measures:** `total_code`/`matched_code` sum the functions' sizes, `total_data`/`matched_data` the module's
  globals' and kept vtables' sizes, `total_functions`/`matched_functions` count them; `fuzzy_match_percent` is the code-weighted mean.
  A unit is **complete** when every function and global of its module counts and its unit compiled with no `EXTRA`
  item, no failed claim or `.rtc` section and no annotation error. A `MERGED` item is left out of this: an initializer
  pointer of a template's static that the linker dropped from this module because it kept another module's copy, which
  the tool shows from the object, the PDB and the image ([match.md](match.md#merged-initializer-pointers)); it counts
  in no total. When a unit is complete, `complete_code` and `complete_data` are its
  totals and `complete_units` 1. The report's measures and each category's sum the units'.
- **Sections:** `.text` (the code) and, when the module has globals, `.data` (all its data).
- **Categories:** `asura` (Asura engine: `Asura/`), `game` (Sniper Elite V2: `Project/SniperV2/`), `axon`
  (`Project/Axon/`), `middleware` (`Middleware/`: zlib).

## Setting up the project on bytematch.dev

The owner registers the project on bytematch.dev (it is named `owner/repo` after the project's repository on a forge;
this repository has no remote yet), makes an upload token on the project's manage page, and chooses a version id
for this build (one id per build the site tracks, for example `pc-cli-debug`). The token, the project and the
version go in `config/local.json` (below); nothing about them is committed. Uploads are by hand: `progress.exe`
sends the report of the commit that is checked out.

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

## Status page (progress.exe status)

```
build\tools\progress.exe status [--report <report.json>] [--out <dir>] [--readme <path>] [--no-readme]
```

Reads the gate's objdiff version-2 report (`--report`, default `build\report\report.json`, no network needed) and
writes three deterministic outputs:

- `<dir>/status.svg` (default `docs/status.svg`): the progress map. On the left, every function of the game's
  modules in virtual-address order, one cell each: green for matched (counted by the gate, `fuzzy_match_percent`
  100), yellow-green for in progress (compiled with non-zero similarity, below 100), grey for not started (0), with
  runs of equal cells merged horizontally and vertically. On the right, a squarified treemap with one column per
  category (`asura`, `game`, `axon`, `middleware`), every started unit as a block sized by its functions and filled
  from the bottom with its matched and in-progress shares (the rest grey), and the unstarted units grouped into one
  hatched block per category.
- `<dir>/status.md` (default `docs/status.md`): the map, a table per category and in total (matched functions,
  matched code KB, matched data KB with percentages, and complete units), and the counting rules.
- `README.md` (`--readme`, default the repository root's `README.md`; skip with `--no-readme`): rewrites the span
  between `<!-- status:begin -->` and `<!-- status:end -->` with the map image, a one-line caption, and the headline
  `N of M functions matched (P%), X of Y KB of code.`.
- `docs/readme/banner-dark.svg` and `banner-light.svg`, beside that README, when they exist: the figures of the README's
  banner, matched functions (`36 090 / 60 942`) and the matched share of the code (`53.1 %`). The banner keeps its
  drawing; its figures are slots (`<g data-figure>`, `<rect data-bar>`) with the digits' glyphs in its `<defs>`, filled
  by `status_fill_banner`. A banner whose figures did not change is not rewritten.

**Exit codes:** 0 written; 2 usage or setup error (missing or invalid report, missing README markers, I/O error).
