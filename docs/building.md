# Building the tools

## Prerequisites

- Visual Studio 2026 (Community is enough) with the C++ desktop workload, including the x86 tools (`bin\Hostx64\x86`:
  the tests build a small x86 fixture with them, and skip it without them).
- CMake 3.25 or later on the PATH.
- The target, never committed or modified: `SniperV2_CLI_Debug.exe` (2012-01-12 Debug dedicated server) and its
  `SniperV2_CLI_Debug.pdb`.
- The original toolchain: Visual C++ 2008 SP1 (`cl` 15.00.30729.01, `link` 9.00.30729.01) with the C++ front end of
  hotfix KB976656 (`c1xx.dll` 15.0.30729.4455), the Windows SDK v6.0A and the DirectX SDK (June 2010).
  `config/target.json` lists the exact file versions.

## config/local.json

Machine-specific paths, not versioned. Copy `config/local.example.json` and fill it in:

| key | value |
|---|---|
| `exe` | the target exe |
| `pdb` | the target PDB |
| `vc9` | the VC9 SP1 `VC` folder (holds `bin\cl.exe`, `bin\c1xx.dll`, `bin\c2.dll`, `bin\link.exe`, `bin\mspdb80.dll`, `include`, `lib`) |
| `winsdk` | the Windows SDK v6.0A folder (holds `Include`, `Lib`) |
| `dxsdk` | the DirectX SDK (June 2010) folder (holds `Include`, `Lib`) |
| `bytematch_project`, `bytematch_version`, `bytematch_url`, `bytematch_token` | optional: progress upload settings ([progress.md](progress.md)) |

The tools find the repository root from `SEV2_ROOT` when it is set, else from the nearest folder at or above the
current directory that holds `tools\CMakeLists.txt` and `config\`.

## Build and test

From `tools/`:

```
cmake --workflow --preset tools          # configure, build and run the unit tests (Release)
cmake --workflow --preset tools-build    # configure and build only
cmake --workflow --preset tools-debug    # Debug build in build/tools/debug/
```

The executables land in `build/tools/` (tests in `build/tools/tests/`), the CMake tree in `build/tools-cmake/`.
A new tool is a folder `tools/<name>/` whose `CMakeLists.txt` says `sev2_tool(<name>)`: every `.c` file of the folder
becomes `<name>.exe`, linked with the core library. `tools/pdbx/` builds its own way: its sources but `main.c` are the library
`pdbxlib`, which `pdbx.exe` and the test `test_pdbx` link ([pdbx.md](pdbx.md)). Tests are `tools/tests/<name>.c`, added with `sev2_test`.

## The contract

`config/target.json` records the target (sizes, SHA-256 of the files and of every section, PE header fields, the
CodeView record and the PDB info stream it pairs with) and the expected toolchain. The hashes of `.text`, `.rdata`,
`.data` and `.reloc` are the matching contract.

```
build\tools\contract.exe verify   # one line per check (OK, WARN, FAIL); exit code 0 when nothing failed
build\tools\contract.exe write    # rewrite config/target.json from the files of config/local.json
```

## The core library (`tools/core/include/sev2/`)

| header | contents |
|---|---|
| `base.h` | integer types, checked allocation (`xmalloc`, `xprintf`), the per-thread error message (`err_set`, `err_msg`), `fatal`, the `SEV2_MAIN` entry point (UTF-8 arguments) |
| `vec.h` | growable arrays (`VEC(T)`, `vec_push`), `StrList`, `U32Vec` |
| `str.h` | string builder (`StrBuf`), case-insensitive compare and prefix replacement, split, trim, number and hex parsing, `guid_format` |
| `map.h` | hash maps with u64 values: `StrMap` (string keys), `U32Map` (u32 keys) |
| `fs.h` | read a whole file, atomic write, mkdir -p, exists, size, mtime, the time now, recursive listing; path normalise, join, basename, dirname |
| `win.h` | UTF-8 to UTF-16 and back, long-path names, Win32 error texts |
| `json.h` | JSON tree, reader (with line:column errors), builders, pretty writer; 64-bit integers exact |
| `tsv.h` | TSV writer and reader (`# ` header, columns by name, `\\`, `\t`, `\n`, `\r` escapes) |
| `hash.h` | SHA-256, CRC-32 with selectable parameters (`crc32_iso` for the common one) |
| `proc.h` | run a process: command line, working directory, explicit environment, captured output, exit code, time limit |
| `pool.h` | work on a pool of threads with the results taken in order on the calling thread; the number of logical processors |
| `config.h` | repository root, `config/local.json` and `config/target.json` |
| `pe.h` | PE32 reader: headers, sections, RVA/VA/offset mapping, base relocations, imports, CodeView record, file version |
| `coff.h` | COFF object reader: sections with long names, relocations, symbols with decoded aux records |
| `msf.h` | MSF 7.00 reader (streams into memory) and the PDB info stream (GUID, age, named streams) |
| `disasm.h` | x86-32 disassembly over capstone, with displacement and immediate offsets |
| `cmdline.h` | splitting a command line as the VC9 C runtime splits cl's arguments |
| `pathmap.h` | the path rewrites of `config/paths.tsv` (original prefix to this machine's, and back) |
| `pdbtab.h` | readers of the `build/pdb` tables (`modules`, `functions`, `publics`, `globals`, `contribs`, `thunks`) with lookups by address and name |
