# sev2-decomp

A matching decompilation of *Sniper Elite V2*'s PC dedicated server, the Debug build of 2012-01-12: C++ source
that Visual C++ 2008 SP1, given each object file's original command line, compiles to object code identical to
the executable's, function by function.

## Target

| file | facts |
|---|---|
| `SniperV2_CLI_Debug.exe` | 16,711,168 bytes, PE32 x86, timestamp 0x4F0EFD47 (2012-01-12 15:33:27 UTC), image base 0x00400000 |
| `SniperV2_CLI_Debug.pdb` | MSF 7.00, 78,998,528 bytes, GUID 56db671a-a14b-4904-9da1-2fbffbd91f46, age 6 |

The full PDB names every function, type, member, parameter and local, and gives each function's object file,
command line and source lines. The executable and the PDB come from the archive
`[WIN] Sniper Elite V2 [2012-01-12] (PDB).7z` and are not part of the repository: never commit them.
`config/target.json` records their sizes, PE timestamp, section hashes and the PDB's GUID and age.

## Status

New. The tools (`contract.exe`, `pdbx.exe`, `match.exe`, `rules.exe`, `progress.exe`) are in place and two objects
match in full (`Asura_PC_PIX1.obj`, `Asura_Message_TimelineTrigger_SetTriggerTime.obj`); `match.exe --all` prints
the current state, and the byte gate (`match.exe --gate`) splices every matched function that passes the code rules
into a copy of the executable and checks its hashes against the contract. `pdbx.exe pick` suggests what to write
next and `pdbx.exe header` drafts the headers it needs. Progress can be tracked on [bytematch.dev](https://bytematch.dev)
([docs/progress.md](docs/progress.md)).

## Prerequisites

- Windows, CMake and Visual Studio 2026 (the generator of the tools' preset) to build the tools
  ([docs/building.md](docs/building.md)).
- The original toolchain: Visual C++ 2008 SP1 (x86), the Windows SDK v6.0A and the DirectX SDK (June 2010). The
  hotfix front end the game was built with (15.0.30729.4455) is not available; SP1's stands in for it.
- The target executable and its PDB.

## Setup

1. Copy `config/local.example.json` to `config/local.json` (untracked) and set `exe`, `pdb`, `vc9`, `winsdk` and
   `dxsdk` to this machine's paths.
2. Build the tools: `cmake --workflow --preset tools` in `tools/`. The executables land in `build/tools/`.
3. Check the target and the toolchain against the contract: `build/tools/contract.exe verify`.
4. Extract the PDB's tables into `build/pdb/`: `build/tools/pdbx.exe extract`.
5. Compile and compare a unit: `build/tools/match.exe src/<path>.cpp`, or every unit with `--all`.
6. Run the byte gate over every unit: `build/tools/match.exe --gate` (`--report build/report/report.json` also writes
   the progress report).

## Layout

| path | contents |
|---|---|
| `src/` | the reconstructed source, mirroring the original `C:\SourceCode\ASURA_ROOT\` tree: one `.cpp` or `.c` per original object file, headers at their original paths |
| `tools/` | the C tools and their CMake build |
| `config/` | tool inputs: the contract (`target.json`), path rewrites (`paths.tsv`), machine paths (`local.json`, untracked) |
| `docs/` | building, the PDB table formats and other contracts |
| `build/` | generated output (tools, PDB tables, objects, precompiled headers); ignored |

## Contributing

Read [AGENTS.md](AGENTS.md): the clean-room rules, the annotations, the code rules and the workflow. The source is
written from the target, its PDB and the evidence AGENTS.md allows; nothing comes from a leaked source tree.
