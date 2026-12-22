<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/banner-dark.svg">
  <img src="docs/readme/banner-light.svg" alt="sev2-decomp. Sniper Elite V2, 2012. It left its own map behind. With the share of its functions and code matched so far." width="100%">
</picture>

<div align="center">

*A matching decompilation of Sniper Elite V2's PC dedicated server (2012, Rebellion),*<br>
*the Debug build of 2012-01-12: C++ that Visual C++ 2008 SP1, given each object file's*<br>
*original command line, compiles to the executable's own bytes, function by function.*

</div>

<div align="center">

<sub>[status](docs/status.md) &nbsp;·&nbsp; [building](docs/building.md) &nbsp;·&nbsp; [matching](docs/match.md) &nbsp;·&nbsp; [the way in](AGENTS.md)</sub>

</div>

<br>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-how-it-works-dark.svg">
  <img src="docs/readme/heading-how-it-works-light.svg" alt="How it works" width="100%">
</picture>

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/how-it-works-dark.svg">
  <img src="docs/readme/how-it-works-light.svg" alt="The source in src/ is compiled again with VC++ 2008 SP1, with each object file's original command line, and gives the same bytes as SniperV2_CLI_Debug.exe. The gate splices it into a copy of the executable and compares." width="100%">
</picture>

The executable came with its full PDB, which names every function, type, member, parameter and local, and gives
each function's object file, command line and source lines. `src/` mirrors the original `ASURA_ROOT` tree, one
`.cpp` or `.c` per object file. `match.exe` compiles a unit and compares it with the executable; the byte gate
(`match.exe --gate`) splices every claimed function into a copy of it, and a function counts as matched only then.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/readme/heading-quick-start-dark.svg">
  <img src="docs/readme/heading-quick-start-light.svg" alt="Quick start" width="100%">
</picture>

Requires Windows, Visual Studio 2026 (it brings CMake), the original toolchain (Visual C++ 2008 SP1 x86, the
Windows SDK v6.0A, the DirectX SDK of June 2010), and your own copy of `SniperV2_CLI_Debug.exe` and its PDB
([details](docs/building.md)). Copy `config/local.example.json` to `config/local.json` and set their paths.

```bash
cd tools && cmake --workflow --preset tools && cd ..   # the tools, in build/tools
build/tools/contract.exe verify                        # the target and the toolchain
build/tools/pdbx.exe extract                           # the PDB's tables, in build/pdb
build/tools/match.exe src/<path>.cpp                   # compile and compare a unit (--all: every unit)
build/tools/match.exe --gate                           # the byte gate
```

<table>
<tr>
<td>
<details>
<summary><b>The progress map</b></summary>

<!-- status:begin -->
![Progress map](docs/status.svg)

<sub>Left: every function of `SniperV2_CLI_Debug.exe` in address order; green is matched (the byte gate's claimed set), yellow-green is in progress (compiled, not counted), grey is not started. Right: every started unit sized by its functions, in one column per category, filled from the bottom with its matched and in-progress shares; hatched blocks hold the units not started yet.</sub>

60526 of 60942 functions matched (99.3%), 10338 of 10916 KB of code.
<!-- status:end -->

</details>
<details>
<summary><b>All the notes</b></summary>

- **[Status](docs/status.md)**: every figure by category, and how each is counted
- **[Progress tracking](docs/progress.md)**: the report, the map and this README's banner
- **[Building](docs/building.md)**: the tools and the original toolchain
- **[Matching](docs/match.md)**: compiling a unit and the byte gate
- **[Code rules](docs/rules.md)**: what a matched function must also be
- **[The PDB's tables](docs/pdb-tables.md)** and **[pdbx](docs/pdbx.md)**: what the PDB tells
- **[AGENTS.md](AGENTS.md)**: the clean-room rules, the annotations and the workflow

| path | contents |
|---|---|
| `src/` | the reconstructed source, mirroring the original `C:\SourceCode\ASURA_ROOT\` tree |
| `tools/` | the C tools and their CMake build |
| `config/` | the contract (`target.json`), path rewrites (`paths.tsv`), machine paths (`local.json`, untracked) |
| `docs/` | building, matching, the PDB's formats and the other contracts |

</details>
<details>
<summary><b>Disclaimer and licence</b></summary>

This is an unofficial fan project for research, preservation and interoperability. It is not affiliated with, endorsed
by or sponsored by Rebellion or 505 Games. *Sniper Elite* and the related names are trademarks of their owners.

- The repository holds no game executable, debug database, asset or data, no compiler or SDK, and no original source
  code: the source is written from the target, its PDB and the evidence AGENTS.md allows, and nothing comes from a
  leaked source tree.
- The code is provided as is, without any warranty; use it at your own risk.
- You are responsible for complying with the laws of your country and with the terms of the game.
- Rights holders who have a concern about this repository can write to the e-mail address on
  [the organization's GitHub profile](https://github.com/Byrgenwerth-Labs).

**Licence.** No licence is granted ([LICENSE](LICENSE)): neither in the game, its code, assets or trademarks, which belong
to their owners, nor in the contributors' own work. You may view and fork this repository as GitHub's Terms of Service
allow.

</details>
</td>
</tr>
</table>
