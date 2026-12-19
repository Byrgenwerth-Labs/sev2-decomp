# match.exe

`match.exe` is the inner loop of the matching work: it compiles one unit with its original object's exact command
line (from the PDB's module record), then compares every function of the object with the target
`SniperV2_CLI_Debug.exe`: the bytes, the size of each section contribution, every relocation's referent and the
incremental linker's CRCs. Sources: `tools/match/` (`main.c` over the library `sev2match`, shared with the tests)
and the core helpers `cmdline.h`, `pathmap.h` and `pdbtab.h`.

```
match.exe src/<path>.cpp [--summary] [--keep] [--verbose]   compile and compare one unit
match.exe src/<path>.cpp --diff <name|0xVA>                  ours against the target's, side by side
match.exe src/<path>.cpp --cmd                               the command lines and the environment, no compile
match.exe --all [--summary]                                  every unit under src/: one line per unit, then totals
match.exe --disasm 0x<va> [--size N]                         the target's code, referents named
```

It needs `config/local.json` (`exe`, `vc9`, the SDK keys), `config/paths.tsv` and the PDB tables in `build/pdb/`
(`pdbx.exe extract`; `SEV2_PDB_DIR` points elsewhere). Exit codes: **0** every claimed function is `MATCH`;
**1** a claimed function is not `MATCH`, or an annotation is wrong; **2** usage, setup or compile error.

## Output

One header line per unit (its path under `src\`, the module's object, the module index), one line per function
`STATUS  0xVA  size  name  [detail]`, the annotation errors (`ERROR  file:line: ...`), then a totals line. The size
is the target's contribution. `--summary` leaves out the `MATCH` lines; a claimed function that fails ends its
detail with `[claimed]`.

| status | meaning |
|---|---|
| `MATCH` | identical bytes, every referent right, the contribution's CRCs agree |
| `MATCH?` | identical bytes, a relocation nobody resolved (the detail names it): give it a referent |
| `REFERENT` | identical bytes, a relocation points at the wrong referent, or the target has an address where ours has a constant |
| `CRC` | identical bytes and referents, but the contribution's data CRC differs (an addend or other relocated field differs from the original object's), or its relocation CRC does (a relocation's symbol name, offset or type differs) |
| `DIFF` | the bytes differ: count, first offset, instruction-level similarity |
| `SIZE` | our section and the target's contribution differ in size (similarity as for `DIFF`) |
| `MISSING` | a procedure (`gproc`, `lproc`) the PDB places in the module that the object does not hold |
| `EXTRA` | a function of the object that the PDB has nowhere (or not unambiguously) |
| `SHARED` | a function of the object whose kept copy the PDB places in another module (header inline functions, template instances, a function defined in the wrong unit): compared against that copy, the detail gives its status; it does not count for the unit |

Example (`src/Asura/PC/Debugging/Asura_PlatformLogfile.cpp` while only one function is written):

```
Asura\PC\Debugging\Asura_PlatformLogfile.cpp  Asura_PlatformLogfile1.obj  mod 644
MISSING  0x013F0A80    243  Asura_Logfile_Manager::Platform_OpenFile  ?Platform_OpenFile@Asura_Logfile_Manager@@AAEPAXPBDW4LOGFILE_TYPE@1@@Z
...
MATCH    0x013F1640    229  __Asura_OutputToDebugger
total: 19 functions: 1 MATCH, 18 MISSING; claimed 1
```

## Unit, module and command line

- **Unit to module.** The unit is a file under `src\` (relative or absolute path). Its module is the one whose
  `source`, rewritten through `config/paths.tsv`, is that file, compared case-insensitively. None or several: an
  error naming the original path or the candidates. `--all` lists every `.c`/`.cpp` under `src\` that maps to a
  module (others are listed as `NOMODULE`).
- **Splitting.** The module's `cmd` is split as the VC9 C runtime splits cl's arguments (`cmdline.h`):
  `-DPROGRAMMER_INITIALS=\"NY\"` is `-DPROGRAMMER_INITIALS="NY"`, `-I"c:\Program Files (x86)\..."` one argument.
- **Rewriting.** The values of the path options (`-I`, `-FI`, `-AI`, `-FU`, `-Fe`, `-Fa`, `-FR`, `-Fr`, `-Fm`,
  `-Tp`, `-Tc`; also `-I <dir>`), the source and the working directory go through `config/paths.tsv` (prefixes
  compared case-insensitively, the longest first; `${root}` and the `config/local.json` keys in the replacement).
  `-Fo` points at the scratch folder, `-Fd` and `-Fp` as below; every other option stays as it is, in its order.
  Two things are appended: `-showIncludes` (it records the files the compile reads; it changes no code), then the
  source path.
- **Running cl.** `<vc9>\bin\cl.exe`, in the rewritten working directory (created when missing), with this whole
  environment: `PATH=<vc9>\bin;%SystemRoot%\System32`, empty `INCLUDE`, `LIB`, `LIBPATH`, `CL`, `_CL_`,
  `TMP`/`TEMP` = `build\tmp`, `SystemRoot`, and `_MSPDBSRV_ENDPOINT_=sev2-vc9sp1` (VC9's mspdb80.dll honours it:
  our compiles get a PDB server of their own, never another toolchain's `mspdbsrv.exe`). The compiler's output
  is printed as it is (without the `-showIncludes` notes) when the compile fails; `--verbose` prints it always.
- **Files.** The compile runs in `build\tmp\match-<pid>-<n>\` (object, `-Fd` PDB and IDB); the object then moves to
  `build\obj\<unit path>.obj` and the scratch folder is removed (`--keep` keeps it). Parallel `match.exe` runs do
  not share scratch folders; two runs of the same unit at once race only on `build\obj\`.
- `--cmd` prints the precompiled header's line, the unit's line, both working directories and the environment.

## The precompiled header

A line with `-Yu<header>` needs the precompiled header of the module whose line has `-Yc<header>` and the same
`-Fp` (here `Sniper2_PC_PCH1.obj`, source `Project\SniperV2\Game\PC-CLI\Sniper2_PC_PCH.cpp`). It is built with that
module's own rewritten line into `build\pch\<object stem>\` (`.pch`, `.obj`, the `-Fd` PDB and its IDB, keeping
the original file names), and `pch.deps` records the full command line and every file the build read
(`-showIncludes`). It is rebuilt when it is missing, when its command line changed, or when a recorded file is
newer than the `.pch`. The check, the build and the copies below happen under an exclusive lock
(`build\pch\<object stem>.lock`, a file opened without sharing: the system releases it if a process dies), so
parallel runs never build it twice. The PCH module as a unit compares the PCH build's own object.

**The PDB pairing.** With `-ZI`, cl requires the unit's `-Fd` PDB to be the one the PCH was built with:
- a different file name fails with C2858 ("command-line option 'program database name' inconsistent with
  precompiled header");
- the same name in another folder, but a fresh PDB, fails with C2859 ("... is not the pdb file that was used when
  this precompiled header was created"), for the `.pdb` and for the `.idb`.

So before each compile the PCH's `vc90.pdb` and `vc90.idb` are copied (under the lock) into the unit's scratch
folder, and the unit's `-Fd` names that copy: same base name as the PCH's `-Fd`, its own folder, so parallel
compiles never share a PDB. cl accepts that (the base name is what C2858 compares). The original build's units
used `vc90_ib_<n>.pdb` names; the file name of the PDB changes nothing in the object's code or data sections.

## The comparison

- **Functions.** Every function symbol of a code section (`IMAGE_SCN_CNT_CODE`; with `-ZI` each function is its
  own COMDAT) is matched to the PDB: an external by its decorated name (`publics.tsv`, then `functions.tsv`
  `mangled`), a static by its undecorated name among the module's procedures (overloads by size). Then every
  `gproc`/`lproc` of the module that no symbol matched is `MISSING`.
- **Bytes.** The object section's whole raw data is compared with the target's bytes at the function's address
  over the section's length, which must equal the contribution's size (`contrib_size`, else the procedure size):
  the RTC frame descriptors that follow the code are part of it. The 4 bytes of each relocated field are left out
  of the byte comparison: the relocations are checked one by one.
- **Relocations.** For a `REL32` field, the target's referent is `place + 4 + field - addend` (the addend is the
  object's stored value), followed through the incremental-link thunks (`thunks.tsv`) when it lands on one. For a
  `DIR32` field the target must carry a base relocation at exactly that place, and its referent is
  `field - addend`. Every base relocation of the target inside the function must sit on one of our `DIR32` fields.
  Our referent's address comes from:
  - an undefined or external symbol: its public (`publics.tsv`); an `__imp_` symbol without one: the target's
    import table (the IAT slot's DLL and name, compared with the name without `__imp_` and its decoration);
  - a symbol of the same section (a label such as the RTC descriptor's `$LN`, or the section itself, as for jump
    tables): the same offset from the function's address;
  - a function of another section of the object: as for the functions above; a static datum: its public, else the
    module's globals by undecorated name, function-local statics (`?x@?1??Func...`) by name and enclosing
    procedure;
  - anything else (string literals, `$SG`, `__real@` constants, data without a PDB name): its **content**, the
    object section's bytes from the symbol to the next symbol or the section's end (relocated fields left out),
    against the target's bytes at the referent. A string that holds a path (`__FILE__`) is equal when the target's,
    rewritten by `config/paths.tsv`, equals ours (case-insensitively).
  - Other relocation types in code are reported (`MATCH?`).
  - **`__LINE__Var` and the path hash.** Under `-ZI`, `__LINE__` inside a function is `__LINE__Var + n`, where
    `__LINE__Var` is a function-local static holding the function's first line, decorated
    `?__LINE__Var@?1??<function>@4JA@<hash>`: the hash is CRC-32 (0xEDB88320, init 0xFFFFFFFF, no final XOR) of
    the lower-case path of the compiled source, so ours (`e:\sev2-decomp\src\...`) differs from the original's
    (`c:\sourcecode\asura_root\...`). A name that ends in `@<our hash>` is looked up with the hash of the module's
    original `source` (for a `SHARED` function, of the kept copy's module), in the publics and in the relocation
    CRC. A function-local static with initialised data that resolves by name is also compared by content: a
    function whose `__LINE__Var` differs is `REFERENT`, "not at its original line".
- **Similarity** (`DIFF`, `SIZE`): the longest common subsequence of the two instruction lists (relocated fields
  masked), as `2 * LCS / (n + m)` in percent. Navigation only.

## The contribution CRCs

`contribs.tsv` keeps the incremental linker's two CRCs of each section contribution. Both are **CRC-32 with the
reflected polynomial 0xEDB88320, initial value 0, no final XOR** (`crc32_setup(&c, 0xEDB88320, 0, 0)`):

- **`data_crc`**: over the object section's raw data, relocated fields as the object stores them (their addends).
  It equals the checksum cl writes in the COMDAT's section-definition record. Equal data CRCs prove the object
  section identical to the original object's, addends included.
- **`reloc_crc`**: over the name of the section's COMDAT symbol (no terminating NUL), then for each relocation
  **in reverse order**: the target symbol's name (no NUL), the offset (4 bytes, little-endian), the type
  (2 bytes). A section without relocations has the CRC of its name alone. Checked over the target's own data: the
  model holds for 40,193 of the 43,343 procedures whose relocations all name publics.

How a relocation to a **static** symbol (the `$LN` labels of the RTC descriptors, `$SG` strings) enters
`reloc_crc` is not known: its name, an empty name, the section's name, the COMDAT's name, `$LN<n>@<function>`
forms, the symbol's value or section number in place of or beside the offset, statics first or last, and label
numbers shifted by -6..20000 were all tried on a matching function (`__Asura_OutputToDebugger`) without a hit.
`match.exe` therefore checks `reloc_crc` only for sections whose relocations all name external symbols (string
literals excluded: a `__FILE__` path changes the literal's name); `data_crc` is checked for every byte-equal
function. `--diff` prints both CRCs, ours and the target's.

## Annotations

The unit and every header under `src\` that its compile read (the PCH's recorded files included) are scanned for
`// match: 0x<va>` lines (AGENTS.md, "Units"), with the `// stop:` and `// pending:` lines that follow, then the
name of the function defined next (the qualified name before its parameter list: `Class::Method`,
`Class::operator==`, `Class::~Class`). Errors: an address where no PDB procedure starts, a name that is not the
PDB's (an unqualified name may stand for the PDB's qualified one), a function annotated twice, both `stop:` and
`pending:`, an annotation in the unit of a procedure that the PDB places in another module, no definition after
the annotation. A **claimed** function (`match:` without `stop:` or `pending:`) that is compared and not `MATCH`
makes the exit code 1; a header's annotation of a function this compile did not emit is ignored.

## --diff and --disasm

`--diff <name>` (the PDB name, the decorated name or `0x<va>`) prints the status, both contribution CRCs, then
our code and the target's side by side, aligned on the masked instruction bytes; calls name their callee (the
target's through the ILT), relocated fields their referent, rel32 branches inside the function their offset; a
line is marked `*` when it differs and `?` when only a referent of ours is wrong or unresolved. The data after the
code (RTC descriptors, jump tables: from the lowest address in the function that the function's own fields point
at) is shown as rows of bytes. Then every relocation that is not right, with its reason.

`--disasm 0x<va>` prints the target's code of the procedure that starts there (or `--size N` bytes), with the
same naming: functions, publics, globals, imports (`[KERNEL32.dll!Sleep]`), strings (`"..."`), `name+0x10`.

## Limitations

- Function-local statics with the same name in one procedure (in different scopes) are told apart only by name:
  such a referent is resolved by content or stays `MATCH?`.
- Two statics of the module with the same undecorated name and size are `EXTRA` (ambiguous) until they differ.
- A SHARED function compares our copy with the kept one; a header inline function's annotation lives in its header
  and is checked in every unit that compiles it.
- `--all` compiles the units one after the other.
