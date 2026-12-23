# Sniper Elite V2 matching decompilation: agent guide

Reconstruct the original source of *Sniper Elite V2*'s PC dedicated server, the Debug build of 2012-01-12
(`SniperV2_CLI_Debug.exe`), so that the original compiler, given each object file's original command line, emits
object code that matches the executable byte for byte, function by function. Correct structure outranks any
score: classes, types, ownership, storage, control flow, calling conventions and referents.

Use Opus 5.5 agents for work requiring reasoning, Sonnet 5.5 for well-bounded tasks, and Haiku 5.5 for mechanical
work such as reading large files. The orchestrating session reads large files through Haiku subagents and keeps
agent contexts below 100k tokens (Haiku) and 200k (the others). Scratch folders and worktrees go under
`E:\sev2-decomp-wt`, never on C:.

The skills `matcher`, `wall-identifier`, `helper-recovery`, `permute` and `decomp-code-rules` use the verbs of the
project adapter below; this file takes precedence over them. A rule changes only by the owner's ruling, and this
file states each rule in its current form.

## Clean room

The project is written from the target, its PDB and the evidence below. **Nothing may come from a leaked source
tree.**

**Forbidden** (carried over from the AvP3 project unless the owner rules otherwise). Never open, read, search,
copy or paraphrase anything under `D:\SteamLibrary\steamapps\common\Aliens vs Predator\Full Source Code`,
`...\Aliens vs Predator\disasm`, `E:\AvP_Retail_Recon`, `E:\AvP_VT`, `E:\AvP_VT2005`, `E:\AsuraBSim`,
`E:\Alien Versus Predator (E3 Beta, May 26 2009)` and the other 2008/2009 AvP prototype folders, or any leaked
source tree or work derived from one. A name, layout or body you cannot justify from the allowed evidence does
not belong here.

**Allowed evidence:**

- **The target:** the executable, its PDB and the tables `pdbx.exe` extracts from them.
- **`E:\Asura Retail`** (owner's ruling): everything in it is a permitted source of names, types and code, which
  may enter the repository directly. It includes `Rogue Warrior PC\RW_unwrapped.exe`, the one file excepted from
  `E:\AsuraBSim`. The target's bytes still decide every match, and the target's PDB outranks every other source.
- **Public SDKs:** the VC9 SP1 CRT and headers, the Windows SDK v6.0A and the DirectX SDK (June 2010).
- **The owner's AvP3 projects** `E:\avp3-decomp` and its sibling `E:\avp-ps3-decomp`: read-only leads for the
  shared Asura engine code. Never edit them; where they disagree with this PDB or these bytes, the PDB and the
  bytes win.

## Target and contract

| file | facts |
|---|---|
| `SniperV2_CLI_Debug.exe` | 16,711,168 bytes, PE32 x86, timestamp 0x4F0EFD47 (2012-01-12 15:33:27 UTC), image base 0x00400000 |
| `SniperV2_CLI_Debug.pdb` | MSF 7.00, 78,998,528 bytes, GUID 56db671a-a14b-4904-9da1-2fbffbd91f46, age 6 |

Both live in `E:\Asura Retail\_analysis\extracted\[WIN] Sniper Elite V2 [2012-01-12] (PDB)\`, extracted from
`E:\Asura Retail\[WIN] Sniper Elite V2 [2012-01-12] (PDB).7z`. Their paths go in the untracked
`config/local.json` (from `config/local.example.json`; keys `exe`, `pdb`, `vc9`, `winsdk`, `dxsdk`). They are
never committed, copied into the repository or modified. `config/target.json` (tracked, written by
`contract.exe write`) is the contract: sizes, PE timestamp, section hashes, PDB GUID and age.
`contract.exe verify` checks the files and the toolchain against it.

## Toolchain

The PDB's module records give the toolchain and every object's command line (`pdbx.exe module <object>`).

- **Compiler:** Visual C++ 2008 SP1, x86. Front end 15.0.30729.4455 (SP1 with hotfix KB976656, a fix for the
  precompiled-header error C1859), back end 15.0.30729.1; resources by CVTRES 9.0.21022.8. Of the 1,439 modules,
  1,397 carry their full `cl` command line.
- **Options** of the game's objects: `-Od -RTC1 -TP -ZI -arch:SSE2 -MD -W4 -GR- -WX -fp:fast -FD -Oy- -MP -X`,
  the precompiled header forced in with `-FISniper2_PC_PCH.h -YuSniper2_PC_PCH.h` (made by
  `Project\SniperV2\Game\PC-CLI\Sniper2_PC_PCH.cpp` with `-Yc`). Defines: `_DEBUG SNIPER2_NEXTGEN
  ASURA_PLATFORM_PCCLI WIN32 _WINDOWS ASURA_USE_PRAGMA_ONCE SNIPER2_PCCLI PROGRAMMER_INITIALS="NY" _MBCS`.
  Include paths: the VS 9.0 `VC\include` and `VC\atlmfc\include`, the Windows SDK v6.0A, the DirectX SDK
  (June 2010), and these roots under `C:\SourceCode\ASURA_ROOT\`: `Project\SniperV2\Workspaces\SniperV2_PC-CLI`,
  `Asura\Independent`, `Asura\PC-CLI`, `Project\SniperV2\Game\Independent`, `Project\SniperV2\Game\PC-CLI`,
  `Middleware`, `Project\Axon`, `Project\SniperV2\Axon`. zlib (`Middleware\zlib\*.c`) is compiled as C, without
  the precompiled header.
- **What the options mean for matching:**
  - `-Od`: nothing is inlined. Every inline function of a header is an out-of-line COMDAT, and every helper is a
    call the PDB names: the call set is known, never guessed.
  - `-ZI`: an incremental link. Calls go through the incremental-link thunks (the ILT: 57,730 S_TRAMPOLINE
    records).
  - `-RTC1`: the runtime checks: the frame filled with 0xCC, `_RTC_CheckEsp` checks of the stack pointer,
    `_RTC_CheckStackVars` with the function's frame descriptor.
  - `-W4 -WX`: a reconstruction compiles with no level-4 warning, as the original did.
- **This machine:** a private, uninstalled VS2008 SP1 x86 toolchain at `E:\sev2-toolchain\vc9sp1\VC` (cl
  15.00.30729.01, c2 15.0.30729.1, link 9.00.30729.01) and `E:\sev2-toolchain\winsdk-v6.0a`, assembled from
  Microsoft's official SP1 ISO over the RTM install; the DirectX SDK (June 2010) at its standard path. The hotfix
  front end (4455) is not available: SP1's c1xx 15.00.30729.01 stands in for it, and `contract.exe verify` warns
  about that. A difference traced to the front end's version is evidence for a `// stop:` reason, never a reason
  to bend the source.

## The PDB is the map

The PDB holds 61,006 procedures (54,382 global, 6,624 static) with their names, sizes and modules; about 91,000
publics (decorated names); 2,235 named vtables; a type stream (TPI) with 8,421 complete class, struct and union
definitions and 1,312 enums; 145,875 S_BPREL32 and 8,042 S_REGREL32 records, which name the parameters and locals
of 89% of the procedures; and 396,449 C13 line entries over 3,122 source files. It has no embedded source and no
IPI stream. So the names, the types and their layouts, every function's signature, parameter and local names,
source file and lines are known (`pdbx.exe`; tables: [docs/pdb-tables.md](docs/pdb-tables.md)).

- **Use them exactly.** Inventing a name where the PDB has one is wrong; so is a type, member, offset, signature
  or calling convention that differs from it. The PDB outranks every other source, AvP3's names included.
- **Locals.** A procedure's S_BPREL32/S_REGREL32 records are the original's parameters and locals, with their
  names, types and frame offsets; its S_BLOCK32 records are the scopes that declare them. Declare exactly those,
  in those scopes, in the order the frame offsets show. A single-use local the PDB lists is the original's: keep
  it. A named local the PDB does not list is not the original's.
- **Lines.** The function order within a unit is the original line order. Each function sits at its original
  line (its opening brace on the line of its first line entry), and its statements on theirs where practical;
  the gaps hold the declarations, comments and blank lines between. This costs nothing in the bytes and keeps
  `__LINE__` (asserts) right. A function card's line table maps each code range to its line: read it before the
  disassembly.
- **Ownership.** The module records and section contributions give the object file of every procedure and
  global. The line records name the header that holds each inline function, and so the header that defines its
  class.

## Project adapter

Every tool is a C program (tooling is written in C, not Python) built with `cmake --workflow --preset tools` in
`tools/`; the executables land in `build/tools/`. Flags and outputs: [docs/building.md](docs/building.md).

| verb | command (in `build/tools/`) |
|---|---|
| `contract`: the target and the toolchain against the contract | `contract.exe verify` (`write`: record `config/target.json`) |
| `extract`: the PDB's tables into `build/pdb/` | `pdbx.exe extract` (`--force`: rebuild them) |
| `func`: function card(s) (module, signature, frame, locals, line table) | `pdbx.exe func <0xVA\|name> [...]` |
| `module`: module card (source, command line, functions, globals, files read; `--cards` appends every function card in line order) | `pdbx.exe module <object\|index\|path> [--cards]` |
| `class`: a class or enum as a C++ declaration with offsets (`--module` selects one module's layout) | `pdbx.exe type <name\|0xTI> [--module <object>]` |
| `data`: value of a global or constant from the target image (typed from the PDB, or raw with `--as`) | `pdbx.exe data <0xVA\|name> [--count N] [--as float\|double\|int\|uint\|str\|wstr\|bytes]` |
| `skeleton`: a starting unit (functions in line order, `// match:` lines, signatures, parameter and local names; `--lift` fills bodies with lifted drafts) | `pdbx.exe skeleton <object> [--lift]` |
| `lift`: C++ body drafts lifted from VC9 `-Od` machine code (`--all-trivial`, `--stats`) | `pdbx.exe lift [<0xVA\|name\|object\|path> ...] [--all-trivial] [--stats]` |
| `header`: a starting header (its classes with the PDB's layout, its inline functions on their lines with `// match:` lines), or a compile-ready declaration header bank (`--bank`) | `pdbx.exe header <path>` (`--list`: the headers by inline functions; `--bank [--top N \| --all \| <path>...] [--out <folder>] [--dry-run] [--verify]`: declaration bank) |
| `place`: insert one or all missing inline functions into a header on their PDB lines without moving occupied lines | `pdbx.exe place <header> <0xVA> [--from <file>] [--write]`, `pdbx.exe place --missing <header> [--object <obj>] [--write]` |
| `linecheck`: find `// match:` functions whose first line (the opening brace, or the name of an in-class constructor or of a member template of a class template) or header range drifted from the PDB | `pdbx.exe linecheck [<file\|dir>...]` |
| `linealign`: align `// match:` functions to their PDB lines in blank gaps and report off-table statements; `--statements` also moves each body's statements onto their PDB lines (blank lines inside the body only, `__LINE__` users never moved) | `pdbx.exe linealign <file\|dir>... [--write] [--statements \| --no-statements]` |
| `stop`: insert or lift a `// stop:` annotation without shifting any function's lines | `pdbx.exe stop <file> <0xVA\|name> "<reason>" [--write]`, `pdbx.exe stop --lift <file> <0xVA\|name> [--write]` |
| `pick`: the modules to reconstruct next (small, their headers written), lanes for parallel workers, the headers to write first | `pdbx.exe pick [--top N] [--lanes K] [--busy <running lanes>]`, `pdbx.exe pick --missing-headers` |
| `xref`: who calls or refers to a procedure or global, or what one refers to | `pdbx.exe xref <0xVA\|name>`, `pdbx.exe xref --from <0xVA\|name>` |
| `rules`: the code rules checked mechanically ([docs/rules.md](docs/rules.md)) | `rules.exe [<path>...]` (`--warnings`: the style tier too) |
| `match <unit>`: the inner loop | `match.exe src/<path>.cpp` (`--summary`: the functions not `MATCH`, and the totals) |
| `diff <function>`: ours against the target's, side by side, referents named (repeatable) | `match.exe src/<path>.cpp --diff <name> [--diff <name> ...]` (a short name will do: `ReadFromChunkStream`; `--diff-all` for every non-`MATCH` function) |
| `lines`: compare our `.debug$S` C13 line table against the PDB's `lines.tsv` per function | `match.exe src/<path>.cpp --lines [--summary] [--verbose]` |
| `temp-offset`: measure the VC9 `-ZI` `$T` counter offset (mod 1024) for temporary-layout `DIFF`s | `match.exe src/<path>.cpp --temp-offset` (measurement only, in scratch) |
| `temp-stops`: stop claimed temp-layout `DIFF`s and lift temp-layout stops that `MATCH` again without moving lines | `match.exe --temp-stops [<unit>...] [--write] [--jobs N]` |
| `claim`: the MATCH functions of a unit (its own, its header inlines and template members) that no `// match:` line claims, and the MATCH vtables of its module that no `// vtable:` line claims, with the file and line of their definitions (a vtable's: its class's one definition in the files the unit read, else `NOCLASS`); `--write` puts each annotation on the blank line above its definition without moving a line (a vtable's `// vtable:` line in place of its class's `// pdbx: ..., vtable 0x...` line, else on the blank lines above the class head's annotation lines, a class's vtables in address order); a function whose parameter or local names are not the PDB's (rules.exe `R7`, `R17`, checked on the planned text) is refused as `NAMES`, one with a code-rule error as `RULES`; `--make-room` inserts it above a definition with code above it and takes out the nearest blank line below in its scope (or just after its class body) or above it (or just before its class head; the definition stays on its line), whichever moves fewer lines (no `__LINE__`-sensitive line moves, and no function moves off its PDB line or further from it), and after `--write` compiles every unit that read a changed file again, writing back a file whose edit changed a `MATCH` function; a trailing `// match: 0x...` comment is taken off when its function's annotation is written, else listed as `TRAILING` | `match.exe src/<path>.cpp --claim [--make-room] [--write]` (`match.exe --claim`: every unit) |
| `missing-inlines`: the unit's `MISSING` inline functions of headers under `src\`: the header, the PDB's line range, the signature, and whether our header declares, defines or lacks each | `match.exe src/<path>.cpp --missing-inlines` |
| `includes`: original PDB headers and MD5 checksums against our compile's deps record | `match.exe src/<path>.cpp --includes` |
| `merge-check`: post-merge check on changed files under `src\` for duplicate header definitions, duplicate annotations and linecheck shifts | `match.exe --merge-check [<git-rev>]` |
| `build`: every unit | `match.exe --all` (in parallel, `--jobs N`; unchanged objects are reused, `--rebuild` compiles all) |
| the unit's command line as compiled here | `match.exe src/<path>.cpp --cmd` |
| `disasm`: the target's code, referents and float constants named | `match.exe --disasm <0xVA\|name> [...] [--size N]` |
| `gate`: every unit, its counted functions, globals and `.rtc` sections spliced into a copy of the image, hashed against the contract | `match.exe --gate` |
| `report`: the progress report (objdiff's `report.json`) from the gate | `match.exe --gate --report build/report/report.json`; sent to bytematch.dev by `progress.exe upload` ([docs/progress.md](docs/progress.md)) |
| `status`: the progress map (`docs/status.svg`), status page (`docs/status.md`) and README's status block and banner figures | `progress.exe status [--report <report.json>] [--out docs]` |

`match.exe` compiles a unit with its module's own command line from the PDB, its paths rewritten by
`config/paths.tsv` (the precompiled header built first when the line has `-Yu`), and compares every function the
PDB places in that module, then the module's globals and the object's `.rtc` sections. One line per function (and per
global and `.rtc` section):

| status | meaning |
|---|---|
| `MATCH` | identical bytes and referents |
| `MATCH?` | identical bytes, a relocation nobody resolved: name its target |
| `REFERENT` | identical bytes, a call or an address of the wrong target: a defect |
| `CRC` | identical bytes and referents, but the PDB's CRC of the original object's section differs: an addend or a relocation's symbol differs |
| `DIFF` | the bytes differ |
| `SIZE` | the sizes differ |
| `MISSING` | the PDB places the function in this module and the unit does not compile it |
| `EXTRA` | the unit compiles a function the PDB does not place in this module |

A header's inline functions are compared in every unit that compiles them, and reported as shared where the PDB
attributes the linker's copy to another module (`SHARED` lines; [docs/match.md](docs/match.md)). The skills'
`permute` verb has no tool yet.

## Units

`src/` mirrors `C:\SourceCode\ASURA_ROOT\`: one `.cpp` (or `.c`) per original object file, at its original path,
with the folder and file case the PDB's module records give (`src/Asura/Independent/...`,
`src/Project/SniperV2/Game/PC-CLI/Sniper2_PC_PCH.cpp`). Headers sit at their original paths in the same tree; the
line records name them in lower case, so keep the folder case the include paths and module records give. Every
C++ unit is compiled with `Sniper2_PC_PCH.h` forced in. Library objects (the CRT objects built from
`f:\dd\vctools\crt_bld`, MASM objects, the `.res`) are not units.

**Annotations** (a comment on the line before what it describes; one hex virtual address):

```cpp
// match: 0x00401000                 a function compiled from this source (or at the end of its line: below)
// data: 0x...                       a global this source defines (or at the end of its line: below)
// addr: 0x...                       a function or global the target has and this source only declares
// vtable: 0x...                     a vtable of the class defined next (consecutive lines for multiple vtables)
// stop: <reason>                    (after a match: or data: line) complete but bounded below exact
// stop: incomplete: <what is missing>  (after a match: line) an unfinished draft
// stop: ORIGINAL-ASM: <evidence>    (after a match: line) the original was written in assembly
// pending: <rule> <reason>          (after a match: line) bytes exact, a [match] rule fails (a fakematch)
```

A method is annotated with its qualified name on the next line (`Asura_Volume::Update`); overloads are told apart
by their parameter count. A header's inline function carries its annotation in the header. The PDB already gives
every address, so an annotation is a claim checked against the PDB, not a lookup.

A function defined whole on one line, with no blank line above it for its annotation, carries it at the end of that
line instead (owner's ruling), its mark after it: `int Get() const { return m_i; } // match: 0x00401000`, and
`... // match: 0x00401000 // stop: <reason>`. A `// match:` at the end of any other line claims nothing.

A variable defined whole on one line may carry its `// data:` at the end of that line in the same way (owner's
ruling): `static float dbg_fRate = 1.0f; // data: 0x01A3A0A4`. A `// data:` at the end of any other line is an error.

A template's static member and a class template's vtable have one address per instance: one `// data:` or `// vtable:`
takes them all, separated by commas (`// data: 0x01A3D880, 0x01A3D888`); each must be an instance of that definition.
Several addresses on anything but a template are an error.

A UnitTest macro line (`ASURA_UNITTEST_TEST(Group, Name)`) takes the addresses of what it defines at its end:
`// vtable: 0x... // data: 0x<instance> // match: 0x<constructor>`; PerformTest's `// match:` stands above it
([docs/match.md](docs/match.md), "Annotations").

### Stop and pending

No `stop:` or `pending:` function counts as matched.

- `// stop: <reason>`: complete but bounded below exact; one line of evidence.
- `// stop: incomplete: ...`: an unfinished draft; it may live on main.
- `// stop: ORIGINAL-ASM: <evidence>`: counted neither matched nor stopped; listed apart.
- `// pending: <rule> <reason>`: bytes exact while a [match] rule fails. Fix the rule, drop the line, and the
  function counts. Never on a function that also carries `// stop:`.
- `// stop: <reason>` after a `// data:` line: the global is bounded below exact.

### Referents

Relocated words (addresses of globals, call targets) are not compared byte for byte: each is resolved to its
referent through the PDB's publics and globals, the unit's statics, the incremental-link thunks (a call lands on
an ILT `jmp` to the function) and, for compiler-generated data (literals, floating constants, RTC frame
descriptors), by comparing what the target points at. Same bytes with a call to the wrong function or the wrong
global is a defect (`REFERENT`); a relocation nobody resolved makes the function `MATCH?`, not a match.

## Objective and scores

- The goal is an exact match for every function: identical instructions, constants and *ordered relocation
  targets*. Percentages are navigation only.
- **The byte gate** (`match.exe --gate`; [docs/match.md](docs/match.md)): every counted function and global and the
  claiming units' `.rtc` sections spliced into a copy of the image at their addresses, their relocations resolved to
  the target's addresses from our referents, and the copy hashed against `config/target.json`. A function or global
  counts when the gate splices it exactly and it passes the code rules.
- **What counts** (owner's ruling): a function or global that is `MATCH` and claimed (its annotation has no `stop:`
  or `pending:`), or one that no source can annotate, which counts when `MATCH` without an annotation: a
  compiler-generated function (a name with a backquote, such as `` `scalar deleting destructor' `` or
  `` `dynamic initializer for 'x'' ``, or no line entries in the PDB: implicit members), an
  inline function that a compiler or Windows SDK header defines (its file in the PDB lies in the Visual C++ 9.0 or SDK
  v6.0A `include` folder), a constant that a header gives
  every object including it (an internal-linkage global whose name the PDB records in several modules, such as
  `LargeFloat`), and the compiler's `$initializer$` pointers. A template's other instantiations count with the one
  its `// match:` line names, and a header `static` function's copies in other modules with the claimed one: an
  `INSTANCE` (a `MATCH` instantiation of a claimed template definition, or a `MATCH` copy of a claimed header static)
  counts, under the code rules of that definition's body.
- Write "matched" only from the tool's printed result, never from memory, a score or an agent's verdict.

## Workflow

1. **Pick work:** a small module, or one close to complete (`pdbx.exe pick`). Check existing notes first (source
   comments, history).
2. **Start from the PDB:** `pdbx.exe module <object>` for the module's functions, globals, command line and the
   files it read; `pdbx.exe skeleton <object>` for a starting unit; `pdbx.exe header <path>` for each header it
   needs that `src/` lacks, and `pdbx.exe type` for each class it touches, written once into its header.
3. **Reconstruct** with `matcher`; classify a wall with `wall-identifier` before spending effort on it. Write
   C++03 as the authors wrote it: member functions, the PDB's types, the same operand order (`if (end > frame)`
   and `if (frame < end)` differ).
4. **Iterate** with `match.exe src/<path>.cpp`; `match.exe --all` when a change reaches a shared header.
5. **Commit** each function the moment it is `MATCH` and passes the code rules; a `MATCH` that fails a [match]
   rule is committed with `// pending:`.
6. **Stop** when the remaining difference is bounded by evidence, with the marks of "Stop and pending", or commit
   an unfinished draft.

**Debug-build walls are mostly structure, rarely registers.** At `-Od` every statement is compiled on its own and
every local lives in its frame slot. What differs is statement order, a temporary (an expression written in one
statement or split across two), the order locals are declared (the frame offsets show it), the type of an
expression (signedness, width, `float` against `double`), or which overload or conversion is called.

## Code rules

The catalogue is the `decomp-code-rules` skill. Two laws apply always:

1. **The bytes win.** A change made for style must not change what the compiler emits. When a rule and the bytes
   disagree, keep the bytes and write `// RULE-EXCEPTION: <rule>, <reason the bytes give>` at the code.
2. **Identical bytes alone are not a match.** A function counts only when its bytes match *and* it passes every
   [match] rule: each type defined once, in its header (R1); each global declared once and defined in its owner
   (R2); no fixed-offset casts and no casts of `this` (R4); real vtables, no dummy virtuals (R13); no fake code
   (R17); no assembly bodies (R18); no `__declspec(noinline)`. A byte-identical function that fails one is
   `// pending:`. `rules.exe` checks what can be checked mechanically ([docs/rules.md](docs/rules.md)), and the
   gate refuses a claimed function with a rule error in its body; the author and the reviewer check the rest by
   reading.

### Project profile

- **Compiler and dialect:** C++03 as VC9 SP1 accepts it, with no C++11 (`nullptr`, `auto` deduction,
  `enum class`, `override`, `static_assert`); zlib's units are C. `bool` is one byte, `wchar_t` is native, `long`
  is 32 bits. Methods are `__thiscall`; any other calling convention is the one the PDB's procedure type gives.
  Every unit compiles cleanly under its own `-W4 -WX`.
- **Names:** types, members, methods, free functions, parameters, locals, globals, enums and enum values exactly
  as the PDB spells them, and the engine's own typedefs where the PDB's types use them. Where the PDB gives no
  name, a placeholder: `sub_<address>`, `g_unk_<address>`, `field<offset>` (hex: `field1C`); an invented name is
  marked once at its declaration with `// guess: <what the evidence shows>`. Never Ghidra's `FUN_`, `DAT_`,
  `local_`, `param_`, `iVar`.
- **Types and layouts:** every class, struct, union and enum as `pdbx.exe type` gives it: bases, members, their
  types and offsets, methods. A value the PDB types as an enum takes the enum and its values, not raw literals.
- **Casts:** no `reinterpret_cast` and no C-style cast doing the same pun where the PDB's types remove it; a
  `void*` boundary takes `static_cast`. A pun the original needed keeps `// RULE-EXCEPTION: <rule>, <reason>`.
- **Inline assembly:** none, except an `__asm` helper the evidence shows the original had (R18); a function the
  original wrote in assembly is `ORIGINAL-ASM`.
- **Empty blocks of compiled-out code** (owner's ruling): an `if` or `else` whose body was compiled out (a log, a debug
  draw) stands empty in the source, and its function counts, only when all the evidence agrees: the PDB's labels or
  scope numbers (or a jump in the bytes) count the block, the line table leaves a gap for it, the checksum is exact with
  it and not without it, and its place and condition are clear. It takes `// RULE-EXCEPTION: R17, <that evidence>` on its
  brace's line. If any of these is missing the function keeps its `// stop:`; an empty block is never a way to reach a
  checksum.
- **No steering:** a unit compiles with its module's own command line, unchanged. No option, `#pragma`,
  `__forceinline` or `__declspec(noinline)` is added to change code generation.
- **Layout:** follows the line table where it shows (function and statement lines); otherwise 4-space indent,
  end-of-line braces for control statements and types, no banners or unit header comments, no UTF-8 BOM.
- **Comments** are operational only: annotations, ABI or codegen constraints, `guess:`, `RULE-EXCEPTION`, `stop:`
  reasons. No history, scores or banners.

## Source rules

- **One class, one definition**, in its original header: no unit-local copies, layout views or placeholder
  shells. Each function and global lives in the module the PDB gives it, declared once in its header: no
  scattered `extern`s.
- **Access goes through typed members.** The PDB gives every member: a cast or a fixed offset is a symptom of a
  wrong type. Aggregates are modelled as the PDB defines them; an interior address is never separate storage.
- **Vtables are real:** each virtual method declared in the class that introduces it, in slot order (the PDB's
  method list and `vtoff`); inherited slots are not redeclared. The server has no RTTI (`-GR-`).
- **Use the era's real headers** through the original include paths (VC9 CRT, ATL/MFC, Windows SDK v6.0A,
  DirectX SDK June 2010), not hand-rolled declarations.
- **Unclear identity: chase the evidence** (PDB records, callers, storage, decorated names). If it stays unclear,
  leave an identity-TODO comment. Never fabricate.
- **No fake code**, storage, labels, aliases or padding to improve a score.

## Data

- A global gets a real definition, with the PDB's name and type and its `// data:` annotation, in the unit of its
  module, and an `extern` in its header. A function-local static stays in its function.
- Compiler-generated data (literals, floating constants, RTC frame descriptors, ILT thunks) is never given an
  invented owner: it is verified by content.
- A constant defined in a header has a copy, at its own address, in every object that includes it: it takes no
  `// data:` line and counts when `MATCH` ("Objective and scores").
- Never fake storage, padding or order.

## Verification

- Matching work never runs the server or the game: the comparison with the target is the verification.
- A tooling change runs the touched tool on a matched unit and `match.exe --all` before its commit.

## Repository hygiene

- Tool inputs go in `config/` (`local.json` untracked; `target.json` and `paths.tsv` tracked), generated output
  in `build/` (ignored), history in version control. Docs describe current usage and contracts only: no diaries
  or campaign logs.
- Never commit the executable, the PDB, objects, precompiled headers or other build state. Stage only your own
  unit of work (`git add <files>`).
- Commit messages: `match: <unit>: <functions>`, `tools: ...`, `docs: ...`.
- The repository has no remote: nothing is added or pushed without the owner.
