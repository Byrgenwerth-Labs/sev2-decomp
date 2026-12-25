# match.exe

`match.exe` is the inner loop of the matching work: it compiles one unit with its original object's exact command
line (from the PDB's module record), then compares every function of the object with the target
`SniperV2_CLI_Debug.exe`: the bytes, the size of each section contribution, every relocation's referent and the
incremental linker's CRCs; then the module's globals and the object's `.rtc` sections. `--gate` does that for every
unit and splices what counts into a copy of the target (the byte gate). Sources: `tools/match/` (`main.c` over the
library `sev2match`, shared with the tests; `gate.c` the gate and the progress report; `deps.c` the deps records) and
the core helpers `cmdline.h`, `pathmap.h`, `pdbtab.h` and `pool.h`.

```
match.exe src/<path>.cpp [--summary] [--keep] [--verbose]   compile and compare one unit
match.exe src/<path>.cpp --diff <name|0xVA> [--diff ...]    ours against the target's, side by side (repeatable)
match.exe src/<path>.cpp --diff-all                          the --diff view of every function that is not MATCH
match.exe src/<path>.cpp --lines [--summary] [--verbose]     compare C13 line tables (.debug$S) against lines.tsv
match.exe src/<path>.cpp --temp-offset                       measure the VC9 -ZI $T counter offset (mod 1024)
match.exe src/<path>.cpp --includes                          original PDB headers + MD5s against our deps record
match.exe src/<path>.cpp --cmd                               the command lines and the environment, no compile
match.exe --all [--summary] [--jobs N]                       every unit under src/: one line per unit, then totals
match.exe --gate [--report <report.json>] [--jobs N]         every unit, then the byte gate (and the progress report)
match.exe --temp-stops [<unit>...] [--write] [--jobs N]      stop temp-layout DIFFs, lift temp stops that MATCH again
match.exe [<unit>...] --claim [--make-room] [--write] [--verbose] [--jobs N]
                                                             the MATCH functions and vtables no annotation claims (and where)
match.exe src/<path>.cpp --missing-inlines                   the MISSING inline functions of headers under src/ and ours
match.exe --merge-check [<git-rev>]                          check changed files for duplicate defs/annots and line shifts
match.exe --disasm <0xVA|name> [<0xVA|name> ...] [--size N]  the target's code, referents and float constants named
```

A unit's object is reused while nothing its compile read has changed; `--rebuild` compiles anyway (any mode that
compiles). `--jobs N` (1 to 64; default: one per logical processor, at most 32) is the number of compiles `--all` and
`--gate` run at once ([Reuse and parallel compiles](#reuse-and-parallel-compiles)).

It needs `config/local.json` (`exe`, `vc9`, the SDK keys), `config/paths.tsv` and the PDB tables in `build/pdb/`
(`pdbx.exe extract`; `SEV2_PDB_DIR` points elsewhere). Exit codes: **0** every claimed function and global is
`MATCH` (`--gate`: the gate passes); **1** a claimed function or global is not `MATCH`, or an annotation is wrong
(`--gate`: the gate fails); **2** usage, setup or compile error.

## Output

One header line per unit (its path under `src\`, the module's object, the module index), one line per function
`STATUS  0xVA  size  name  [detail]`, then one per global and one per `.rtc` section in the same form, the
annotation errors (`ERROR  file:line: ...`), then a totals line (functions, globals, `.rtc` sections, `SHARED`
lines, claims). The size is the target's contribution (a global's: its type's size). `--summary` leaves out the
`MATCH` lines; a claimed function or global that fails ends its detail with `[claimed]`. The statuses below apply to
globals and `.rtc` sections too (`MISSING`: the module has it, the object does not; `EXTRA`: the object has it, the
PDB nowhere).

| status | meaning |
|---|---|
| `MATCH` | identical bytes, every referent right, the contribution's CRCs agree |
| `MATCH?` | identical bytes, a relocation nobody resolved (the detail names it): give it a referent |
| `REFERENT` | identical bytes, a relocation points at the wrong referent, or the target has an address where ours has a constant |
| `CRC` | identical bytes and referents, but the contribution's data CRC differs (an addend or other relocated field differs from the original object's), or its relocation CRC does (a relocation's symbol name, offset or type differs) |
| `DIFF` | the bytes differ: count, first offset, instruction-level similarity; when only unnamed temporary frame slots differ under `-ZI`, also `temp layout: $T wrap (N slots[, frame ±0x10])` |
| `SIZE` | our section and the target's contribution differ in size (similarity as for `DIFF`) |
| `MISSING` | a procedure (`gproc`, `lproc`) the PDB places in the module that the object does not hold |
| `EXTRA` | a function of the object that the PDB has nowhere (or not unambiguously) |
| `MERGED` | an `$initializer$` pointer the PDB does not have in the module, shown to be merged into another module's copy ([below](#merged-initializer-pointers)); the detail names that copy. It is not a `MATCH`: it counts nowhere and is not spliced, but it does not keep the unit from being complete |
| `SHARED` | a function of the object whose kept copy the PDB places in another module (header inline functions, template instances, a function defined in the wrong unit): compared against that copy, the detail gives its status; it does not count for the unit |
| `INSTANCE` | another `MATCH` instantiation of a claimed template definition, or another module's `MATCH` copy of a claimed header `static` (not the address its `// match:` names): reported separately, and it counts (`--gate` splices it, under the code rules of the definition's body) |

Example (`src/Asura/PC/Debugging/Asura_PlatformLogfile.cpp` while only one function is written):

```
Asura\PC\Debugging\Asura_PlatformLogfile.cpp  Asura_PlatformLogfile1.obj  mod 644
MISSING  0x013F0A80    243  Asura_Logfile_Manager::Platform_OpenFile  ?Platform_OpenFile@Asura_Logfile_Manager@@AAEPAXPBDW4LOGFILE_TYPE@1@@Z
...
MATCH    0x013F1640    229  __Asura_OutputToDebugger  lines: exact
total: 19 functions: 1 MATCH, 18 MISSING; claimed 1; lines 1/1 exact
```

## Line-table comparison (`--lines`)

For every compared function, `match.exe` reads the compiled object's C13 `.debug$S` line records (`DEBUG_S_LINES`
`0xF2`, resolved via `SECREL`/`SECTION` relocations or associative COMDAT section) as `(offset, line)` pairs and
compares them against the procedure's entries in `lines.tsv`. Bytes and exit codes are unaffected: this is a
structural and placement quality signal for matching and review.

- **Normal output:** every byte-equal function (`MATCH`, `CRC`, `REFERENT`, `MATCH?`, including `INSTANCE` and
  `SHARED` copies) with line entries carries `lines: exact` or the counts and first differences (`N extra (+0xOFF Lx)`,
  `M missing (+0xOFF Lx)`, `K shifted (+0xOFF Lx vs Ly)`). Single-unit and `--all` totals include
  `lines X/Y exact (S structural, P placement)` over own `MATCH` functions with line entries.
- **`--lines` (`match.exe src/<path>.cpp --lines [--summary] [--verbose]`):** lists the aligned `(offset, line)`
  entries side by side for each compared function of the unit (` ` exact, `*` same offset on a different line, `+`
  only in ours, `-` only in target). `--summary` prints only functions whose line tables are not exact; exact
  `SHARED` functions print their one-line header unless `--verbose` is given.
- **Reading the differences:** an **extra or missing entry** at the same byte offset set is a **structural tell**:
  under VC9 `-Od`, nested `if`s emit different line entries than `&&`, and `else { if (...) }` emits a line entry
  on the jump over the `else` (the closing brace) that `else if (...)` does not. A **same-offset, different-line**
  entry (`shifted`) is line placement.

## Globals and the .rtc sections

**Globals.** The module's globals are the PDB's data records that are not function-local and are named, whose
module is the unit's, or, for a record of the global stream only (static members, most `gdata`), whose contribution
is the module's; data inside a procedure (RTC descriptors, switch tables) is not one. The object's data symbols are
the external and static symbols of its data sections (`.data`, `.rdata`, `.bss`, `.CRT$XCU`, data COMDATs), except
the data the compiler makes for the code that uses it, which the functions' referent checks cover: labels (`$SG`,
`$LN`), string literals (`??_C@`), floating constants (`__real@`, `__xmm@`), SEH/EH tables (`__sehtable$`,
`__ehfuncinfo$`, `__unwindtable$`, ...), function-local statics (`__LINE__Var` included; their module-scope
`$S<n>` guard words are matched as globals; those of a dropped function: below) and vtables (`??_7`, `??_8`). An
external symbol finds its global by its public, a static one by its name among the module's globals (a guard symbol `?$S<n>@?...` by `$S<n>`). Each
global is compared over its type's size (`globals.tsv` `size`):

- the section kind: the characteristics of our section and of the target's contribution that holds the global,
  alignment aside (`.data` against `.rdata` is a missing `const`; `.data` against `.bss` an initialiser that is zero
  or not): `DIFF`;
- the bytes outside relocated fields (uninitialised data: the target's bytes must be zero or not file-backed);
- each relocated field's referent, as for functions (a pointer to a string is resolved by the string's content);
- a global in a COMDAT of its own (selectany, a template's static member): the contribution's CRCs.

A global's place inside its section is not compared, so one global can match before its neighbours are written.
A global that has a copy in every object that includes a header (an internal-linkage constant, such as
`LargeFloat`, whose name the PDB records in several modules), a function-local static's `$S<n>` guard word, and
the compiler's `$initializer$` pointers cannot carry a `// data:` line (no definition in the unit names them, or
the address differs per object): they count when they are `MATCH`, without one.

<a id="merged-initializer-pointers"></a>
**Merged initializer pointers.** cl puts the pointer to the dynamic initializer of a template's static
(`X$initializer$`, in `.CRT$XCU`) in a COMDAT associated with the static's own, so the linker drops it with every copy
of the static but the one it keeps; the initializer function stays in every module. The PDB then has the pointer in
one module only, and every other object that has it shows an item without a counterpart. Such a pointer is `MERGED`
when each step is shown, and stays `EXTRA`, with the step that fails in its detail, when one is not:

- in the object, it is one address in a COMDAT associated with that of the static it is named after, a template's
  static that the linker keeps any one copy of, and its relocation names that static's dynamic initializer;
- that initializer is a function of this module and a `MATCH` in this unit;
- the PDB has exactly one pointer of that name, a 4-byte contribution of another module, the one that also kept the
  static, with the same characteristics, data CRC and relocation CRC as ours (the relocation CRC covers the symbol the
  pointer names);
- in the image, that address holds a relocated pointer to the keeping module's own initializer of the same static.

A `$S<n>` guard word has no such proof and stays `EXTRA`.

**Statics of a dropped function.** VC9 drops an unused static function but keeps those of its local statics that have
an explicit initialiser (`static unsigned char ucIgnore = 0;`), and the PDB records them at module scope, without a
procedure. In our object such a symbol is a function-local static whose function the object does not define; only
those are paired this way (not guard words). They are taken by bare name, together with the module's local data
records of that name that belong to no function and that no other symbol has taken:

- when both sides have the same number of that name, they pair in address order. Each pair is compared by type (a
  difference is `DIFF`), then as any global: size, section kind, bytes, referents. A record that no contribution of
  the target holds is `DIFF`;
- when the numbers differ, none is paired: ours are `EXTRA`, the PDB's `MISSING`.

The limit: the PDB does not name the dropped function, so statics of the same name, type, size and value (the two
`ucIgnore` of `Asura_Maths::Lerp`) are told apart by their address order only. `MATCH` says that the module has as
many of them, alike, not which statement each came from.

**The .rtc sections.** Every `-RTC1` object with code has two 4-byte sections, `.rtc$IMZ` and `.rtc$TMZ`, pointers
to `_RTC_InitBase` and `_RTC_Shutdown`, each its own contribution in `.rdata`. Ours are found among the module's
4-byte contributions by characteristics and by referent, then compared by bytes, referent and both CRCs. They are
COMDATs associated with the object's first function: when that function is `SHARED`, the linker may have dropped
them with it (module 376, for one: no matching contribution in the module, so ours are skipped without reporting
`EXTRA`), or kept them in the module (as when a file-scope object array emits `` `vector constructor iterator' ``
first: matched and compared normally). A module's `.rtc` contribution that the object lacks is `MISSING`. A unit
that claims anything claims its `.rtc` sections.

In single-unit mode, when an `.rtc` section is not `MATCH` (or with `--verbose`), `match.exe` prints an `.rtc`
association diagnostic (`rtc:` lines): each `.rtc$*` section's COFF COMDAT selection and associated section (with
its symbol and ownership: module-owned, `SHARED` kept in another module, or `EXTRA`), whether the target module has
any `.rtc` contribution, and when it has none, the three VC9 mechanisms that cause an `-RTC1` object's `.rtc`
sections to attach to a discarded COMDAT: (1) an early header COMDAT (an `extern inline` function emitted before
unit code, detected as the first `.text` contribution of another module, such as
`Asura_PlatformHierarchy_NeedIndependentSkinData` in `Asura_PlatformHierarchy.h`), (2) an immediate synthetic
helper (`??_I` vector destructor iterator, `??_E` vector deleting destructor, or `??__G` vector copy constructor
iterator) triggered by a header inline or destructible array, and (3) for `-Yu` PCH units, the VC9 `c2.dll`
`ex`-stream offset race with `??_H` (`` `vector constructor iterator' ``): `c2.dll` (`0x51107F73..0x51107FC4`)
sorts functions by their `ex` IL byte offset without checking whether the function came from the PCH's `ex` stream
or the unit's own `ex` stream, so whenever a unit references `??_H` in a header (e.g. `Asura_Frustum_Planes.h` or
`Asura_ClassFactory.h` via `Asura_Iterator_BinaryTreeData.h`) and its parsed header inline IL before the first
`.cpp` function reaches the PCH's `??_H` offset, `c2.dll` compiles `??_H` first and `link.exe` discards it and its
associative `.rtc` sections against the earlier-linked winner (`Asura_Affector_System.obj`, mod 1367). For header
writers: preserve `extern inline` on headers whose functions are emitted uncalled, keep inline constructors,
destructors, and `delete[]`/`new[]` bodies in the headers that own them (especially `Asura_Frustum_Planes.h`,
`Asura_Iterator_BinaryTreeData.h`, and heavily shared non-PCH headers), and include the unit's real original
headers from `files.tsv` so the header inline IL reaches the PCH threshold naturally rather than adding fake code.

**Vtables.** Each vtable (`??_7Class@@6B@`, a secondary one `??_7Class@@6BBase@@@`) is a COMDAT of its own in
`.rdata`, one 4-byte address per slot, and the linker keeps one module's copy (`contribs.tsv`). The object's vtables
are found by their publics and compared by size (slots), bytes and slot referents (a function, through its
incremental-link thunk) and both CRCs; a vtable whose kept copy is another module's is `SHARED`. The module's
vtables (the `??_7` publics whose contribution is the module's) that the object lacks are `MISSING`. A
`// vtable:` annotation claims one in every unit that emits it (like a header's inline function).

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
  is printed as it is (without the `-showIncludes` notes), just before the unit's results, when the compile fails;
  `--verbose` prints it always.
- **Files.** The compile runs in `build\tmp\match-<pid>-<n>\` (object, `-Fd` PDB and IDB); the object then moves to
  `build\obj\<unit path>.obj`, its deps record is written beside it (`build\obj\<unit path>.deps`, below), and the
  scratch folder is removed (`--keep` keeps it). Parallel `match.exe` runs, and the compiles of one run, do not share
  scratch folders; two runs of the same unit at once race only on `build\obj\`.
- `--cmd` prints the precompiled header's line, the unit's line, both working directories and the environment. The
  unit's line is the one its deps record keeps: the scratch folder shows as `build\tmp\match-<pid>-<n>`.
- **`--includes`** (`match.exe src/<path>.cpp --includes`) compares the headers the original object read
  (`files.tsv` and its MD5 checksums for the module) against the headers our compile read (its deps record,
  reusing the cached object or compiling when needed): original headers our compile did not include (noting whether
  each exists on disk and its MD5 comparison), our unit headers the original did not read (separating extra headers
  pulled in by the precompiled header for `-Yu` units), and headers included in both with MD5 match/mismatch hints.
- **`--merge-check [<git-rev>]`** runs a fast post-merge check without compiling on every `.c`/`.cpp`/`.h`/`.hpp`/`.inl`
  file under `src\` changed since `<git-rev>` (default: `git merge-base HEAD main`): duplicate inline or template
  function definitions within one header (ignoring distinct overloads and mutually exclusive `#if`/`#else` branches),
  duplicate annotations (`// match:`, `// data:`, `// vtable:` within a file or across `src\`, and duplicate
  `// addr:` in one file), and `linecheck` first-line ([pdbx.md](pdbx.md#the-first-line-of-a-definition)) and
  header-range shifts against the PDB. Shifts are separated into pre-existing `SHIFT` lines and newly introduced
  `NEWSHIFT` lines (functions whose first line — or header
  range — matched the PDB at `<git-rev>` or in either parent of the merge, `HEAD`/`MERGE_HEAD` or `HEAD^1`/`HEAD^2`,
  and does not now). Exits `1` on any duplicate definition or annotation, `0` when none are found, and `2` on git
  or setup errors.

## The precompiled header

A line with `-Yu<header>` needs the precompiled header of the module whose line has `-Yc<header>` and the same
`-Fp` (here `Sniper2_PC_PCH1.obj`, source `Project\SniperV2\Game\PC-CLI\Sniper2_PC_PCH.cpp`). It is built with that
module's own rewritten line into `build\pch\<object stem>\` (`.pch`, `.obj`, the `-Fd` PDB and its IDB, keeping
the original file names), and `pch.deps`, a deps record (below), keeps its command line, its working directory and
every file the build read (its source, `-showIncludes`, the compiler's own files) with their sizes and times. It is
rebuilt when it is missing, or when its record is not current: another command line, or a recorded file changed.
The check, the build and the copies below happen under an exclusive lock (`build\pch\<object stem>.lock`, a file
opened without sharing: the system releases it if a process dies), so parallel runs never build it twice; the
compiles of one run queue for it inside the process. A run checks the precompiled header once, before its
compiles start (in unit order, so the note "building the precompiled header" comes with the first unit that uses
it); after that a compile only checks that the `.pch` is still the one seen (its size and time: another run may
have built it again). A precompiled header that fails to build fails every unit that uses it, with one compiler
output. `--rebuild` builds it once per run. The PCH module as a unit compares the PCH build's own object.

**The PDB pairing.** With `-ZI`, cl requires the unit's `-Fd` PDB to be the one the PCH was built with:
- a different file name fails with C2858 ("command-line option 'program database name' inconsistent with
  precompiled header");
- the same name in another folder, but a fresh PDB, fails with C2859 ("... is not the pdb file that was used when
  this precompiled header was created"), for the `.pdb` and for the `.idb`.

So before each compile the PCH's `vc90.pdb` and `vc90.idb` are copied (under the lock) into the unit's scratch
folder, and the unit's `-Fd` names that copy: same base name as the PCH's `-Fd`, its own folder, so parallel
compiles never share a PDB. cl accepts that (the base name is what C2858 compares). The original build's units
used `vc90_ib_<n>.pdb` names; the file name of the PDB changes nothing in the object's code or data sections.

## Reuse and parallel compiles

**Deps records.** A successful compile writes `build\obj\<unit path>.deps` (text, one record per line):

```
cmd<TAB><the command line, as --cmd shows it: the scratch folder as build\tmp\match-<pid>-<n>>
cwd<TAB><the working directory>
file<TAB><path, lower case><TAB><size><TAB><last write time, FILETIME units>
```

The `file` lines are every file the compile read: the precompiled header's recorded files, the unit's
`-showIncludes` list, the unit, the `.pch` itself, and the compiler's own files (`<vc9>\bin\cl.exe`, `c1.dll`,
`c1xx.dll`, `c2.dll`: another front end compiles everything again). A file whose time is at or after the compile's
start is recorded with time 0, so an edit made during the compile is seen by the next run. A later run reuses the
object without compiling when the object exists, the record's command line and working directory are the unit's
now, and every recorded file is there with its recorded size and time (any difference counts, older included). The
files the annotation scan reads come from the record then. The `.pch` in the record ties the unit to the
precompiled header: a rebuilt one compiles every unit that uses it again. A compile removes the record first, so a
failed compile leaves none and its unit compiles again next time. `--rebuild` compiles whatever the records say
(the precompiled header once per run); `--keep` compiles too (it asks for the scratch folder); `--verbose` says
`reused` for a reused object, or why the unit compiles. Single-unit runs reuse objects too: an edit to the unit or
to any header it read compiles it again. A file that would now shadow one the compile read (a new header earlier on
the include path) is not seen: `--rebuild`.

**Parallel compiles.** `--all` and `--gate` resolve every unit and prepare the precompiled header first, in unit
order, on the main thread; then up to `--jobs` compiles (or reuse checks) run at once, each a `cl.exe` of its own in a
scratch folder of its own, while the main thread takes the units in unit order as their compiles finish: it
compares, scans the annotations, splices (`--gate`) and prints, all on the main thread. What a compile prints (its
notes, the compiler's output) is kept and printed with its unit's results, so the output is the same for any
`--jobs` (`--jobs 1` compiles and compares one unit after the other). At most `4 x --jobs` units wait compiled
ahead of the one the main thread is on.

## The comparison

- **Functions.** Every function symbol of a code section (`IMAGE_SCN_CNT_CODE`; with `-ZI` each function is its
  own COMDAT) is matched to the PDB: an external by its decorated name (`publics.tsv`, then `functions.tsv`
  `mangled`), a static by its undecorated name among the module's procedures (overloads by size, then by parameter types). Then every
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
    tables): the same offset from the function's address; a self-recursive call (or address-of) to the section's
    own function symbol follows the target's incremental-link thunk;
  - a function of another section of the object: as for the functions above; in a `SHARED` function, a call to a
    module-local static helper (`lproc`, e.g. a `static inline` function in a header) resolves to the kept module's
    copy of the same static (same name, same defining header file and line), keeping `REFERENT` when the callee
    differs in name or origin; a static datum: its public, else function-local statics (`?x@?N??Func...`) resolved
    against the enclosing procedure (undecorated so shifted MSVC back-references match) by pairing our symbols in
    MSVC lexical-scope order against the PDB's `S_LDATA32` records in `locals.tsv` declaration order (when the PDB
    omits an `S_LDATA32` record while code has more statics than the PDB, a strict 1-to-1 bijection covering every
    PDB record plus unnamed slots in the same module contribution is accepted and verified by the CRCs; any other
    count or pairing mismatch is `REFERENT`), else a function-local static's `$S<n>` guard word or the module's
    globals by undecorated name;
  - anything else (string literals, `$SG`, `__real@` constants, data without a PDB name): its **content**, the
    object section's bytes from the symbol to the next symbol or the section's end (relocated fields left out),
    against the target's bytes at the referent. A string that holds a path (`__FILE__`) is equal when the target's,
    rewritten by `config/paths.tsv`, equals ours (case-insensitively).
    Uninitialised data without a PDB record (a function-local static of an `extern "C"` function, or one the PDB leaves
    out) has no content: it is resolved by its place. The target's address must be the same offset of the `.bss`
    contribution of the function's own module, and that contribution must have our section's size (else `MATCH?`);
    another offset, or a record of another datum at that address, is `REFERENT`.
  - Other relocation types in code are reported (`MATCH?`).
  - **`__LINE__Var` and the path hash.** Under `-ZI`, `__LINE__` inside a function is `__LINE__Var + n`, where
    `__LINE__Var` is a function-local static holding the function's first line, decorated
    `?__LINE__Var@?1??<function>@4JA@<hash>`: the hash is CRC-32 (0xEDB88320, init 0xFFFFFFFF, no final XOR) of
    the lower-case path of the compiled source (or, for an inline function parsed inside the precompiled header, of
    the `-Yc` precompiled-header source path `Sniper2_PC_PCH.cpp`), so ours (`e:\sev2-decomp\src\...`) differs from
    the original's (`c:\sourcecode\asura_root\...`). A name that ends in `@<our hash>` (either the unit's or its
    PCH's) is looked up with the hash of the module's (or its PCH's) original `source` (for a `SHARED` function, of
    the kept copy's module), in the publics and in the relocation CRC. A function-local static with initialised data
    that resolves by name is also compared by content: a function whose `__LINE__Var` differs is `REFERENT`,
    printing `ours line L1, the target's line L2 (delta D)`.
- **Similarity** (`DIFF`, `SIZE`): the longest common subsequence of the two instruction lists (relocated fields
  masked), as `2 * LCS / (n + m)` in percent. Navigation only.

## The contribution CRCs

`contribs.tsv` keeps the incremental linker's two CRCs of each section contribution. Both are **CRC-32 with the
reflected polynomial 0xEDB88320, initial value 0, no final XOR** (`crc32_setup(&c, 0xEDB88320, 0, 0)`):

- **`data_crc`**: over the object section's raw data, relocated fields as the object stores them (their addends).
  It equals the checksum cl writes in the COMDAT's section-definition record. Equal data CRCs prove the object
  section identical to the original object's, addends included.
- **`reloc_crc`**: computed by the compiler, not the linker. cl -ZI stores it in a second aux record of each
  section's symbol (its first 4 bytes; VS 2026's `dumpbin -symbols` prints it as "Relocation CRC"), and the linker
  copies it. It runs over:
  1. the section's COMDAT symbol name (no terminating NUL) for a **code** COMDAT; nothing for a data COMDAT, an
     associative one (the `.rtc` sections, `.debug$S`) or a section that is not a COMDAT;
  2. the relocations in **runs of 10, 20, 40, 80, ...** in the order of the relocation table (cl's fixup list grows
     by chunks of doubling size), the runs in order and each run **from its last relocation to its first** (so a
     section of up to 10 relocations is in plain reverse order): the target symbol's name, the offset (4 bytes,
     little-endian), the type (2 bytes);
  3. a name of **up to 8 characters** as the symbol record's 8-byte name field, padded with NULs (`$LN5`,
     `__chkstk`, `_s_a`, `_puts2`); a longer one as the string-table string without its NUL. Static and external
     symbols are alike: the `$LN` labels of the RTC descriptors and jump tables, function-local and file statics.

  A section without relocations has the CRC of its name alone (0 for a data section).

Evidence: the model gives the stored CRC of every section (502: code, data, `.rtc`, `.debug$S`) of a set of VC9
objects compiled for the purpose (locals with RTC descriptors, `/GS` cookies, `__chkstk`, switch jump tables, local
and file statics, C and C++, imports, data COMDATs, 1 to 125 relocations). Rebuilt from the target (relocations from
the base relocations and the calls through the thunks, names from the publics), it gives the PDB's CRC for every one
of the 43,311 procedures of the game's modules whose relocations all name publics, 3,014 of them with more than 10
relocations; 16 of them name the old names that oldnames.lib aliases (`__imp__stricmp`, where the PDB's public is
`__imp___stricmp`). The 32 misses are procedures of the CRT's objects, built without -ZI and so without a stored CRC.
It also gives the PDB's CRC for the 3,697 data COMDATs whose relocations all name publics (no name first), and 0 for
the 23,984 data COMDATs without relocations; with `$LN` labels numbered upward from a guessed base in descending
address order, for 177 of the 210 procedures with labels. Of our compiles, `__Asura_OutputToDebugger` (13
relocations, `$LN` labels) and `Asura_Windows::SetWindowTitle` (12, a `__LINE__Var`, a `__FILE__` literal and a
local static) give the PDB's CRC.

`match.exe` checks `reloc_crc` of a byte-equal section that is the whole contribution when the object stores cl's
CRC of it and the model gives that value from our names (`contrib_reloc_crc_comparable`; else the check is skipped,
and `--diff` says so). It then computes the CRC with the names the original object had where ours differ honestly:
a `__LINE__Var`'s path hash (above), and a string literal holding a path, whose name encodes its content: the
target's public at the field's referent. A `$SG` string's number counts across the unit, so a `$SG` name can differ
for a function whose bytes are exact (-ZI pools strings as `??_C@` literals: none was seen). `data_crc` is checked
for every byte-equal function. `--diff` prints both CRCs, ours (with the original's names) and the target's.

**VC9 lexical scope and static-guard numbering (affecting `reloc_crc`).** Function-local statics carry a lexical
scope ordinal in their decorated name (`?<local>@?<scope>??<enclosing>...`), encoded as `'0'..'9'` for scopes
`1..10` and hex digits `'A'..'P'` terminated by `'@'` for scopes `>= 11` (`?L@` = 11, `?BE@` = 20, `?GJ@` = 105,
`?HG@` = 118). VC9 (`c1xx`) maintains a monotonic per-function scope counter starting at **2** (`?1`) for the
function body `{`:

- each compound block `{ ... }` (even empty): **+1** (closing `}` adds 0);
- `if (cond) stmt`: **+2** (+1 for the `if`, +1 for the `then` statement; **+3** with `{ ... }`);
- `else stmt`: **+1** (**+2** with `{ ... }`), so `if (...) { } else { }` adds **+5**;
- `for`, `while`, `do`, `switch`: **+1** each (**+2** with `{ ... }`; `case`/`default` labels add 0 unless braced);
- `try { }` / `catch (...) { }`: **+1** each; expressions (`?:`, `&&`, `||`) add **0**.

Static-initialisation guard words (`?$S<n>@?<scope>??...`) take their `$S<n>` number from a **per-translation-unit**
counter starting at 1 in order of first dynamically-initialised function-local static parsed in the unit (including
header inline functions), packing up to 32 statics per guard word within a function.

## Annotations

A `// match:` line stands above its definition. A function defined whole on one line (its signature, body and closing
brace, nothing else) may carry it at the end of that line instead: `int Get() const { return m_i; } // match: 0x<va>`,
with its mark after the address (`// match: 0x<va> // stop: <reason>`, `// pending: <rule> <reason>`; the mark runs to
the end of the line; another comment may stand between). Every reader takes both forms (`match.exe`, `rules.exe`,
`pdbx.exe` `linecheck`, `linealign`, `stop`, `place`), and `--temp-stops` and `pdbx.exe stop` write and lift a stop at
the end of such a line. A `// match:` comment at the end of any other line (a declaration, the last line of a longer
definition, a line that holds more than the definition) is not an annotation.

A variable's definition may carry its `// data:` at the end of its line, with a `// stop: <reason>` after the address:
`static float dbg_fRate = 1.0f; // data: 0x<va>`. The line holds the whole definition of one variable, from its type to
its `;`; only a `template <...>` header may stand on the line above. The comment is the first one after the code. Every
reader takes it (`srcdef_line_data` in `sev2/srcdef.h`: `match.exe`, `--merge-check`, `rules.exe`, `pdbx.exe stop`);
`--claim` writes no `// data:`. A `// data:` at the end of any other line is an error, never ignored: an assignment, an
`extern`, two definitions, one line of a longer definition, an address with other words after it.

A template has one global or vtable per instance. `// data:` (above the definition or at its end) and `// vtable:` take
their addresses separated by commas:

```cpp
template <class T>
void *(__cdecl *Asura_LinkList<T>::s_pMemSupplyFuncPtr)() = 0; // data: 0x<va>, 0x<va>
// vtable: 0x<va>, 0x<va>
template <class T> class Asura_StaticMessageDesc : public Asura_StaticMessageNode {
```

Each address is checked and claimed on its own: the PDB's name there must be an instance of that definition (the same
name once template arguments are set aside), and an instance the list leaves out does not count. The list is an error on
a definition that is not a template's, an explicit specialization (`template <>`) included; a specialization's name is
compared with its arguments. A stop below or after a list bounds every address in it, so `pdbx.exe stop` refuses there.

A UnitTest macro line, `ASURA_UNITTEST_TEST(Group, Name)` or `ASURA_UNITTEST_TEST_DERIVED(Base, Group, Name)` alone on
its line, defines four things at once: the class `<Group><Name>Test` (its vtable), its constructor, the global
`<Group><Name>Instance`, and the head of `<Group><Name>Test::PerformTest`, whose body follows from the next line. The
first three take their addresses at the end of that line, in this order, each at most once and each optional:

```cpp
// match: 0x<PerformTest>
ASURA_UNITTEST_TEST(Asura_Foo, Equality) // vtable: 0x<va> // data: 0x<instance> // match: 0x<constructor>
{
```

A mark at the end (`// stop: <reason>`, `// pending: <rule> <reason>`) is the constructor's. PerformTest's own `// match:`
stands above the line, its marks below it as usual. Every reader takes the same meaning from it (`srcdef_test_addrs` in
`sev2/srcdef.h`), checks the names built from the macro's arguments against the PDB, and never moves the macro line away
from the `{` below it; `--claim` does not write these addresses. Errors: another order, two of a kind, an `addr:`, a mark
without the constructor's `// match:`, and several addresses at the end of any line that is not such a macro line.

The unit and every header under `src\` that its compile read (the PCH's recorded files included) are scanned for
`// match: 0x<va>`, `// data: 0x<va>`, `// vtable: 0x<va>` and `// addr: 0x<va>` lines (AGENTS.md, "Units"), treating
LF, CRLF, bare CR, UTF-8 BOM and UTF-16LE/BE alike, accepting flexible horizontal spacing after `//`, and skipping
intervening `// stop:`, `// pending:`, qualified-name (`// Class::Method`) and `/* ... */` comments before single-
or multi-line signatures. Then the name of the function defined next (the qualified name
before its parameter list, including every C++03 operator: `Class::Method`, `Class::~Class`, `operator new[]`,
`operator delete[]`, `Class::operator==`, `Class::operator()`, conversion operators such as `operator const void *`,
function-pointer return types, and template operators) or of the variable defined next (the qualified name before
its initialiser, array bounds, constructor arguments or `;`: `Class::s_pxInstance`, `g_afTable`; for a pointer to a
function, the name in the parentheses), of the class defined next (`class`/`struct` and its name), or of the
declaration that follows (a function's or a variable's). A `// match:` line before a template definition (a function
template or a member of a class template, written with its generic template parameters) claims the instance whose
address it names: the name check accepts the generic name against the PDB instance once template arguments are set
aside, and checks the parameter count against the PDB's `nparams`; other `MATCH` instantiations of the same
annotated template definition (same generic name, parameter count, and defining file and line), and other modules'
`MATCH` copies of an annotated header `static` (same name, signature, and defining file and line), are reported as
`INSTANCE`, and count when the annotation is claimed (no `stop:` or `pending:`). A `// data:` address must be a global of the PDB
(`globals.tsv`), its name the definition's, and a `// data:` line of the unit must name a global of the unit's
module; a `// vtable:` address must be a vtable's public, of the class defined next (a class with multiple vtables
carries consecutive `// vtable:` lines, one per vtable, before the class definition); a claimed global or vtable (no
`stop:` or `pending:`) that is not `MATCH` makes the exit code 1, as a claimed function does. A `// addr:` line
claims nothing: its address must be a procedure, global or public of the PDB, of the name the declaration gives. It
may share an address with the `// match:` or `// data:` line of the unit that defines what it declares. Errors: an address where no PDB procedure starts, a name that is not the
PDB's (an unqualified name may stand for the PDB's qualified one), a function annotated twice, both `stop:` and
`pending:`, an annotation in the unit of a procedure that the PDB places in another module, a `;`-terminated
declaration after `// match:`, no definition after the annotation. A unit's own `// match:`, `// data:` or
`// vtable:` annotation that could not be attached to any compared item in that unit prints a `WARN` line instead of
being dropped silently. A **claimed** function (`match:` without `stop:` or `pending:`) that is compared and not `MATCH`
makes the exit code 1; a header's annotation of a function this compile did not emit is ignored.

**Unclaimed matches (`--claim`).** `match.exe [<unit>...] --claim [--make-room] [--write] [--verbose] [--jobs N]` compiles and
compares the named units (`match.exe src/<path>.cpp --claim` for one; every unit under `src\` when none is named) and
lists the functions they compile that are `MATCH` and that nothing counts yet: not claimed, not an `INSTANCE`, not
compiler-generated (a backquoted name or no line entries), and named by no `// match:` line anywhere under `src\` (with
or without `stop:`/`pending:`). The unit's own functions, the header inline functions and template members it emits,
and `SHARED` copies follow the linker's rule: the owning module's copy decides when that module is a unit under
`src\` (a run without that unit reports the function `OWNER`; its own copy not `MATCH`, or missing, drops it), else a
`MATCH` copy in any unit does. A function compiled from a definition that another annotated address shares (another
instantiation of the same template definition, another module's copy of the same header `static`) is dropped: it is, or would
be, an `INSTANCE` of that address. Of the rest, one address per definition is chosen (a unit's own copy
first, then the lowest address); the others are its instances (listed with `--verbose`). Each chosen function's
definition is found from our object's line table (the file and line of its first line entry): the lines above that
line that continue the definition (return type, template header, declarator, an initializer list before a blank line
and the `{`; not a line that holds a `{` or ends with an access specifier) are its first lines, and the annotation
takes the blank line directly above them, or above the `//` comment lines directly above them (`// Class::Method`).
Where code stands there instead, a function defined whole on one line takes it at the end of that line, before any
comment already there; no line moves.

It lists the vtables too: each vtable of a run's unit's own module (not a `SHARED` copy) that is `MATCH` and that no
`// vtable:` line anywhere under `src\` names (with or without `stop:`/`pending:`). Its class is the vtable's
(`??_7Class@@6B@`; a secondary vtable `??_7Class@@6BBase@@@` is the same class's), and its definition is the one
definition of that class, by its qualified name (`rules_scan_types`, [rules.md](rules.md)), in the files under `src\`
that the unit's compile read: for a template's instance (`Foo<int>`), an explicit specialization spelled so, else
the template's definition (a class template's instances each take a line before it); none, several, or only
specializations spelled otherwise: `NOCLASS`. The class head's first line is its class key's line and the lines above
it that continue it (a `template <...>` line); the `//` comment lines directly above it, and `#pragma` lines among
them (not `#pragma warning(pop)`: the annotation scan reads a class across `#pragma warning(push)` and
`#pragma warning(disable : N)`), are its annotation lines. They may hold other `// vtable:` lines of the class (and
their `stop:`/`pending:` lines); any other annotation, an orphan `// stop:`/`// pending:`, or a `// pdbx:` line that
names the vtable with more text after the address (`// pdbx: vtable 0x... (stopped for ...)`: a person decides) is
`NOSLOT` (`NOROOM`). A class's vtables are placed together, in address order: a header generator's
`// pdbx: <type index>, <N> bytes, vtable 0x<va>` line among the annotation lines that names the vtable is replaced in
place by `// vtable: 0x<va>` (the line keeps its place: no line moves); the others take the blank lines directly above
the annotation lines, the lowest address the highest line; a vtable left without one is `NOSLOT`, or with
`--make-room` gets room made above the annotation lines (below). A vtable whose `// vtable:` line would fail a unit is
held: `RTC` (a unit that emits it claims nothing yet and its `.rtc` sections are not `MATCH`) or `COPY` (a `// vtable:`
line claims the copy of every unit that emits it, and another unit's `SHARED` copy is not `MATCH`). Only the run's
units are seen: run it without naming units to see every unit that emits a vtable.

Before anything is written, the planned texts are checked by the code-rule checker (`rules_check` with the planned
texts as its overlay, [rules.md](rules.md)): a function whose definition (from its new `// match:` line to its closing
brace) holds a name finding (`R7`: a parameter the PDB does not name, a decompiler's or a malformed placeholder name;
`R17`: a local the PDB does not list) is refused as `NAMES`, one with any other code-rule error (which the gate would
refuse claimed) as `RULES`; the files that held one are planned again without them. One line per function, then one
per vtable (named ``vtable Class::`vftable'`` or ``vtable Class::`vftable'{for `Base'}``), sorted by file and line:

| line | meaning |
|---|---|
| `CLAIM    0xVA  file:line  name  (line N)` | the annotation goes on line N, or, `(the end of line N)`, at the end of the definition's own line (`[SHARED]`: the owner is not a unit; `; the trailing // match: on line M taken off`: below; `, the // pdbx: line it held`: a vtable's, in place of a `// pdbx:` line) |
| `ROOM     0xVA  file:line  name  (took blank line N above\|below: K lines moved up\|down)` | `--make-room`: the annotation is inserted above the definition and blank line N above or below it is taken out, K lines moving by one (`took the end of the file`: nothing below it needed to stay) |
| `NOSLOT   0xVA  file:line  name  (why)` | no blank line to take above a definition of several lines (the line above is code, an access specifier, an annotation for another address, or an orphan `// stop:`/`// pending:`; a vtable: no blank line left for it), or the file is not plain UTF-8 |
| `NOROOM   0xVA  file:line  name  (why)` | `--make-room`: no room can be made either way (`below: ...; above: ...`, below), or one of the `NOSLOT` reasons other than code above |
| `VERIFY   0xVA  file:line  name  (why)` | the edited text does not read back as this function's (or vtable's) annotation |
| `REVERTED 0xVA  file:line  name  (why)` | `--make-room --write`: its file was written back as it was, because an edit there changed a function (`REGRESS` below) |
| `NAMES    0xVA  file:line  name  (R7 line L: ...)` | a function: its definition holds a name that is not the PDB's (`R7`, or `R17` for a local), at line L: fix the name, then claim it |
| `RULES    0xVA  file:line  name  (Rn line L: ...)` | a function: its definition holds a code-rule error: fix it, or claim it with `// pending:` by hand |
| `INSTANCE 0xVA  name  (counts with 0x...)` | `--verbose`: another instantiation or static copy of a chosen definition |
| `OWNER    0xVA  name  (...)` | `SHARED`, and the owning module's unit was not in the run |
| `OUTSIDE  0xVA  name  (why)` | defined outside `src\` (a CRT or SDK header) or without a line entry in our object |
| `MODULE   0xVA  file:line  name  (...)` | defined in the unit, while the PDB places this copy in another module |
| `RTC      0xVA  name  (...)` | a unit that emits it claims nothing yet and its `.rtc` sections are not `MATCH`: a first claim there would claim them and fail the unit |
| `NOCLASS  0xVA  vtable name  (why)` | a vtable: no single definition of its class in the files under `src\` that its unit read (none, several: `defined in N places: ...`, or specializations spelled otherwise) |
| `COPY     0xVA  vtable name  (...)` | a vtable: another unit's `SHARED` copy is not `MATCH`, and a `// vtable:` line would claim it there and fail that unit |
| `TRAILING file:line  0xVA  (why)` | a `// match: 0x<va>` comment at the end of a line of code that is not a one-line definition (so not an annotation) that no edit of the run takes off, in a file the run's units read: a person decides. `why`: it is on a declaration, names a function annotated elsewhere, or defined elsewhere, or one the run left without its annotation (`NOROOM`, ...) |

Then `claim: N units: U unclaimed MATCH functions: W to annotate (E at the end of their line), ..., S refused for their names, E for a code-rule
error, ...; trailing // match: comments: T to take off, L left; V unclaimed MATCH vtables: A to annotate (P in place of
a // pdbx: line), ..., C without one definition of their class, R held by a unit's .rtc sections, H by a SHARED copy`.
Without `--write` nothing is written. With `--write`, each `CLAIM` line's blank line becomes `<the definition's
indentation>// match: 0x<va>` (a vtable's, and its `// pdbx:` line, `<the class head's indentation>// vtable: 0x<va>`),
and a trailing `// match: 0x<va>` comment of the same address at the end of the
definition's lines (its first line to its first line entry) is taken off with the blanks before it; every other byte of
the file is unchanged (line endings included), so no line moves and the bytes of every unit stay the same. A trailing
`// match:` comment is never deleted otherwise: one that no annotation replaces is listed as `TRAILING`. Each edit is
checked first by scanning the edited text as the annotation check does: the new annotation must read the definition
at its first line (a vtable's: the class head, or the first `#pragma` line above it), with the PDB's name (template
arguments set aside for a template; a vtable's: its class) and parameter count, with no `stop:` or `pending:`, and
every annotation the file already had must read as before; an edit that fails is dropped and listed as `VERIFY`. The
tool writes `// match:` and `// vtable:` lines only: a `stop:` or `pending:` the function needs is the author's to
write, and the next `match.exe` run says whether each claim holds. Exit codes: 0, 1 when a function or vtable is left
without its annotation (`NOSLOT`, `NOROOM`, `VERIFY`, `REVERTED`, `NAMES`, `RULES`, `NOCLASS`, `COPY`), 2 on a usage,
setup, compile or write error.

**Making room (`--make-room`).** Where code stands directly above a definition of several lines,
`--make-room` inserts `// match: 0x<va>` above it (above its `// Class::Method` comment lines) and takes out one blank
line, below or above it; a vtable left without a blank line gets `// vtable: 0x<va>` inserted the same way above its
class's annotation lines (several vtables of one class: one after the other, in address order, each taking a blank
line of its own), the class head being the definition:

- **below**: the nearest blank line below it in its own scope (in a class body that has none, the one just after the
  body), so that only the lines between move, each down by one (the definition with them), and every line below that
  blank line stays where it is. Where nothing below needs to stay (the end of the file at file scope), the end of the
  file takes the line;
- **above**: the nearest blank line above it in its own scope (in a class body that has none, the one just before the
  body's head, its `template <...>` line included), so that only the lines between move, each up by one, and the
  definition stays on its line.

Both are tried, below first; of the two that have room, the one that moves fewer lines is taken (below on a tie). The
definitions of a file are planned bottom-up, each one against the text as the edits below it left it. A direction has
no room (the reason, `below: ...; above: ...`, is given when neither has, as `NOROOM`) when:

- no blank line follows (precedes) it in its scope: the same brace scope (the same class body, namespace body or file
  scope; a blank line inside a function body or a nested class is never taken) and the same preprocessor branch
  (`#if`/`#elif`/`#else`/`#endif`; a whole conditional block between them moves with the rest), nor, for a definition
  in a class, struct or union body, just outside that body: below, the nearest blank line in the enclosing scope after
  the body's closing `};`, before any `#include` line or class head there; above, the nearest one before the body's
  head, after any `#include` line or class head there (a blank line inside another class, a function body or another
  branch is never taken; the enclosing scope's own end, or start, stops the search) — the reason names the line where
  the search stopped. Above, the search never passes an `#include` line, even in the definition's own scope, and never
  takes a blank line among an annotation's lines (below a `// match:`, `// data:`, `// vtable:`, `// addr:`,
  `// stop:` or `// pending:` line, with only blank and `//` comment lines between) or inside a definition's head
  (between its declarator and a `{` or an initializer list's `:` below it): it looks further up;
- a line that would move holds `__LINE__`-sensitive code: `__LINE__`, `__FILE__`, `new` (the debug `operator new`
  takes `__LINE__`), or an upper-case name called like a macro (`ASURA_ASSERT(`), unless the file declares that name a
  type (a `typedef`'s name or a template's type parameter, such as `PARENT(x)` in an initializer list);
- a function that would move would move off its PDB first line, or further from it: below, one on or below its PDB
  line (the definition itself among them); above, one on or above it. Checked are the definition itself, every
  `// match:` function of the file (its first line by `pdbx linecheck`'s measure,
  [pdbx.md](pdbx.md#the-first-line-of-a-definition)), and every function the run compiled whose first line entry in our
  object is in the file (when the PDB names a file of that name). A function above its PDB line may move down by one,
  and one below it may move up by one.

A trailing `// match: 0x<va>` comment of the same function on one of its lines (or on the line above), where the
annotation scan does not read it, is taken off when the annotation is written above it. Each file's edits are read back
as `--claim`'s are, every other annotation at its moved line. With `--write`, every unit of the run that read a
changed file (the unit itself, or a header of its compile, the precompiled header's included) is compiled and
compared again, and each function or global that was `MATCH` in the first pass must still be; a file whose edit
changed one (the function's definition is there; otherwise every changed file the unit read), or that left an
annotation error in it, is written back as it was, its edits listed as `REVERTED`, and the units that read it and
another changed file are compiled again. Then:

| line | meaning |
|---|---|
| `REGRESS  0xVA  unit  name: MATCH, now STATUS` | a function or global that the edits changed (its file was written back); `name: claimed, STATUS`: a new `// vtable:` line claims a copy (another unit's `SHARED` one) that is not `MATCH` |
| `make-room: F files written, W written back; U units compiled again: M MATCH functions (each unit's copy) compared, R no longer MATCH; A of the B new annotations claim a MATCH function or vtable, I more instances count with them` | the comparison |

Only the units of the run are compared: run it without naming units to compile every unit that reads a changed
header.

**MISSING inline functions (`--missing-inlines`).** `match.exe src/<path>.cpp --missing-inlines` compiles and compares
the unit, then lists each `MISSING` function whose PDB file is a header under `src\` (through `config/paths.tsv`),
sorted by header and line:

```
MISSING  0xVA  header:L..E  signature  (defined on lines N..M, not emitted by this unit | declared on line N, no body |
                                        lacks it; its class is on lines A..B | lacks it; no class X in the header)
```

`L..E` is the PDB's line range (`functions.tsv` `line`, `end_line`), the signature the PDB's. Our header is searched
for the function's name followed by its parameter list: a member in its class's (or namespace's) body, directly (not a
call inside a member's body), or qualified by its class's name anywhere; an overload must have the PDB's parameter
count; a body after the parameter list (past qualifiers and an initializer list) makes it a definition, `;` or `= 0` a
declaration. The last line counts the unit's `MISSING` functions: in headers under `src\` (declared, defined, lacking),
in headers `src\` does not have, and in source files. Exit codes as for the unit's comparison.

## --diff and --disasm

`--diff <name>` takes `0x<va>`, the PDB name or the decorated name, or a short form of the name: its last
components (`ReadFromChunkStream`, `SetTriggerTime::ReadFromChunkStream`), then the same case-insensitively, then a
case-insensitive substring. Passing `--diff` several times (`--diff A --diff B ...`) diffs each named function in
order, separated by a blank line. The first of these rules that finds anything must find one function of the unit: when
it finds several, they are listed with their addresses. It prints the status, both contribution CRCs, then
our code and the target's side by side, aligned on the masked instruction bytes; calls name their callee (the
target's through the ILT), relocated fields their referent, rel32 branches inside the function their offset; a
line is marked `*` when it differs and `?` when only a referent of ours is wrong or unresolved. The data after the
code (RTC descriptors, jump tables: from the lowest address in the function that the function's own fields point
at) is shown as rows of bytes. Then every relocation that is not right, with its reason. When the status is `CRC` (or a byte-equal function has a
contribution CRC mismatch), `--diff` also prints CRC diagnostics: stored addends on a `data_crc` mismatch, and on a
`reloc_crc` mismatch the relocations whose offset, type or symbol name differs between ours and the target (as
reconstructed from the image's base relocations, branches and publics — including `oldnames.lib` aliases at the
same IAT slot — plus function-local static scope ordinals, `$S<n>` guard numbers and `$LN` internal labels). For
non-public function-local statics (`ucIgnore`, `$S<n>`, etc.) and `$LN` labels, `--diff` runs a bounded solver over
cl's `reloc_crc` model (`crcsolve.c`): searching `$LN` uniform base shifts and single split-point shifts, single-
and multi-static scope shifts (with `$S<n>` guard substitution), and joint local-static + `$LN` assignments. On a
hit it prints each differing relocation's target symbol, cross-references `locals.tsv` (`S_BLOCK32`) and `lines.tsv`
for each static's ordinal, block range, depth, source line and VC9 scope-delta hint (e.g. `+2: 2 more scopes (e.g.
unbraced if, braced else { }, or braced loop/switch)`), and prints the `$LN` base or split-point shift; otherwise
it prints `no solution in the window` and lists the non-public relocations. When a `__LINE__Var`
relocation or an `add reg, imm` line offset after a `__LINE__Var` load differs, `--diff` prints
`ours line L1, the target's line L2 (delta D)`.

`--diff-all` compiles the unit once and prints the `--diff` view of every function of the unit whose status is not
`MATCH` (separated by a blank line; an `EXTRA` function has no PDB target and prints a single line instead; when
every function matches, it says so).

`--disasm <0xVA|name> [<0xVA|name> ...] [--size N]` prints the target's code of one or more procedures (by address,
decorated name, exact name, `::last` component, or substring; or `--size N` bytes at a raw address), separated by a
blank line, with the same naming: functions, publics, globals, imports (`[KERNEL32.dll!Sleep]`), narrow (`"..."`)
and wide UTF-16LE (`L"..."`) string literals printed in full, `__real@`/`__xmm@` (and unnamed `.rdata`) floating
constants with their decoded float/double values (`__real@3f800000 (1.0f)`), `name+0x10`.

## Compiler temporaries (`$T<n>`) and the precompiled header

Under VC9 SP1 (`-Od -RTC1 -ZI`), a long function with several compiler temporaries (`Asura_String` /
`Asura_UnitTest_Failure` in `ASURA_UNITTEST_CHECK`, `__m128` vector temporaries) can change between `MATCH` and
`DIFF` when unrelated declarations are added to or removed from the precompiled header (`Sniper2_PC_PCH.h`) or
earlier headers of the unit. Experiments with the project's compiler (`cl` 15.00.30729.01, `-FAs`) establish the
exact mechanism:

- **Front-end counter (`c1xx.dll`).** The C++ front end assigns every symbol it enters a sequential integer ID from
  a single monotonic counter (starting around ~2550 for built-in symbols): globals, functions, parameters, typedefs,
  enums, enumerators, classes, members, local variables, templates and template instantiations, unused inline
  function declarations and bodies (including their locals and temporaries), `#line` directives and compiler
  temporaries (`$T<id>`). The counter state is saved in the `.pch` (`-Yc`) and continued by every unit compiled with
  `-Yu`; it does not reset per function. Temporaries without destructors (such as `__m128` / `Asura_SoA_Float`) get
  their ID during parsing, while temporaries with destructors (such as `Asura_String` and `Asura_UnitTest_Failure`)
  get theirs during a later IL-lowering / cleanup pass, so one function's temporaries can span several hundred IDs.
- **Back-end frame layout (`c2.dll` under `-ZI`).** Without `-ZI` (plain `-Od`, `-RTC1` or `-Zi`), temporaries lay
  out in creation order with no wrapping. With `-ZI` (Edit and Continue), named locals lay out first in declaration
  order (unaffected by symbol IDs), followed by the 192-byte (`0xC0`) Edit-and-Continue slack area, and compiler
  temporaries (`$T<id>`) are placed in a **1024-bucket (`0x400`) hash table keyed by `id & 0x3FF` (`id % 1024`)**,
  then allocated downward from `ebp` from **bucket 1023 down to bucket 0** (earlier `id` first on a mod-1024
  collision), with type alignment (up to 16 bytes for `__m128`) and `-RTC1` padding. Wrapping happens at every
  multiple of **1024** (not at decimal width boundaries such as `$T9999`/`$T10000`).
- **Effect on bytes.** A function's temporary layout depends only on `(id + Δ) mod 1024`. When a function's `$T`
  IDs straddle a multiple of 1024 differently from the original build, its temporary `[ebp - disp32]` offsets
  cyclically rotate; when 16-byte-aligned temporaries wrap across 4-byte ones, total frame size can also shift by up
  to 16 bytes of alignment padding (`sub esp`, `lea edi`, `mov ecx`, `add esp`). Instruction opcodes, named locals
  and relocations stay identical.

**Detection.** When a `DIFF` function has the same contribution size, clean relocations, identical trailing data and
identical instructions modulo a 1-to-1 bijection of unnamed temporary `[ebp - disp]`, `[esp + disp]` or (in
SSE-aligned frames established with `mov ebx, esp` + `and esp/ebx, -N`) `[ebx ± disp]` slots outside the PDB's named
locals (`locals.tsv` + `types.tsv`, including `regrel [ebx+...]`, allowing a consistent `<= 0x10`-byte frame
alignment shift), `match.exe` keeps the status `DIFF` (it is not a match) and tags the detail
`temp layout: $T wrap (N slots[, frame ±0x10])` in normal output, `--summary`, `--diff` and `--diff-all`. When the
relocations all resolve cleanly but `reloc_crc` also differs (e.g. shifted `$LN` labels or local-static scopes), it
tags `temp layout: $T wrap (N slots[, frame ±0x10]; reloc CRC differs)` and `--diff` prints the relocation CRC
diagnostics, while `--temp-stops` stops only functions whose `reloc_crc` also agrees.

**Measuring the offset (`--temp-offset`).** `match.exe src/<path>.cpp --temp-offset` compiles the unit once in a
scratch folder with `-FAs` to read every function's `$T<id>` list, solves analytically for the set of counter
offsets `Δ mod 1024` that match each temp-layout `DIFF` function's target slot order (and preserve every already-`MATCH`ing
function's slot order), intersects them across the unit, and verifies the representative offset by compiling a
scratch copy of the unit with throwaway declarations prepended after the PCH (and `#line` restoring original line
numbers and `__FILE__`). It is a measurement only: nothing it generates enters `src\` or `build\obj\`.

**Managing temp-layout stops (`--temp-stops`).** `match.exe --temp-stops [<unit>...] [--write] [--jobs N]` runs
across the named units (all units under `src\` when none is named), finds every claimed function labelled
`temp layout: $T wrap` that fails in its deciding unit (following the linker's `SHARED` rule for header functions:
the owning unit decides when it exists under `src\`, else a header function fails only when no unit produces
`MATCH`), and every function stopped with `// stop: VC9 -ZI temp layout...` whose deciding status is now `MATCH`.
Without `--write` it lists the planned `STOP`, `LIFT` and `BLOCKED` edits; with `--write` it applies them
atomically without ever touching a function stopped for another reason (or `// pending:`) and without moving any
line:
- **Stopping** writes `// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)`
  at the `// match:` line's indentation, either taking the blank line above `// match:` (or an empty line before the
  signature) or, when none exists and `{` stands alone on the function's PDB first line, joining the signature onto
  that `{` line. Otherwise the function is reported `BLOCKED` and left untouched.
- **Lifting** removes the temp-layout `// stop:` line, moves `// match:` down into its slot (preserving indentation
  and any intervening comments), and restores a blank line above `// match:`.

**What an honest fix looks like.** Never add dummy declarations, unused code or reordered declarations to `src\` to
steer the counter. The fix is to make the precompiled header's content match the original `Sniper2_PC_PCH1.obj`
(`pdbx.exe module Sniper2_PC_PCH1.obj`):
1. Match the original PCH's exact 92 included files (for example, the original PCH did not include the 40+ extra
   OLE/RPC/COM/WinSock headers that an unguarded `<windows.h>` pulls in without `WIN32_LEAN_AND_MEAN`).
2. Complete the original declarations and inline function definitions in the 27 project headers read by the PCH
   (`Asura_Maths.h`, `Asura_PlatformMaths.h`, `Asura_Reference_VectorMaths.h`, `Asura_PC_VectorMaths.h`,
   `Asura_String.h`, `Asura_Hash.h`, `Asura_HalfFloat.h`, `Asura_Mem.h`, `Asura_MemoryManagement.h`, etc.), plus any
   non-PCH headers included before the unit's functions. When the PCH's symbol count agrees with the original's mod
   1024, every unit's `$T` wrap points match automatically.

## The byte gate

`match.exe --gate` compiles and compares every unit as `--all` does, then splices into a copy of the target, at the
target's addresses, each item that counts:

- a function that is `MATCH` and claimed, or that no source can annotate: a compiler-generated function (a name with
  a backquote, `` `dynamic initializer for 'x'' ``, `` `scalar deleting destructor' ``, or no line entries: implicit
  members), or one that a header of the compiler or of the Windows SDK defines (`sqrtf`, `strchr`, by the file of its
  PDB line entries), counts when `MATCH`;
- an `INSTANCE`: another `MATCH` instantiation of a claimed template definition, or another module's `MATCH` copy of a
  claimed header `static` (the same name, signature, file and line), checked against the code rules of that
  definition's body;
- a global that is `MATCH` and claimed, or one that counts without a `// data:` line (above);
- a vtable that is `MATCH` and claimed;
- the `.rtc` sections of a unit that claims anything, when `MATCH`.

A header's function compiled by several units follows the linker: when the module that owns the kept copy is a unit
under `src\`, only its copy decides (it is the copy checked for claims and spliced into the gate; other units'
`SHARED` copies are reported without failing). When the owning module is not a unit under `src\`, a claimed `SHARED`
function counts in `--all` and `--gate` if at least one unit's copy is `MATCH` (the gate splices that matching copy
once, and other units' non-`MATCH` `SHARED` copies are reported without failing); it fails only when no unit produces
`MATCH`. A function counts only when it also passes the code rules: the gate runs the rule checker over `src\` once ([rules.md](rules.md)), and a claimed `MATCH` function with
an error finding inside its body is not spliced and fails the gate (fix it, or mark it `// pending:`); an error
outside any function's body (a type defined twice, a scattered `extern`, an annotation) fails the gate too. An item's bytes are our object section's, and each
relocated field gets the value the linker writes, computed from our referent: its address in the target (a
procedure's or thunk's — including CRT import thunks such as `_purecall`, `memset`, `memcmp` and `strlen`, and
self-recursive calls — through its incremental-link thunk: the only one, or, when it has several, the one the
target's field reaches; one with none directly; compiler-generated data where the target has the same content; an
import's IAT slot) plus the addend our
object stores, relative to the field's end for `REL32`. Each
spliced range must equal the target's bytes. The copy is written to `build\gate\SniperV2_CLI_Debug.exe`, and its
SHA-256 and each section's are checked against `config/target.json`. The gate **fails** when a unit does not compile,
a claim is not `MATCH`, an annotation is wrong, a code rule is broken, a spliced range differs, or a hash differs; then each problem is a
`GATE` line. Exit code 0 when it passes, 1 when it fails.

```
gate: 3 units: spliced 3 functions, 0 globals, 4 .rtc sections (185 bytes); 7 of 7 exact
gate: the copy E:\sev2-decomp\build\gate\SniperV2_CLI_Debug.exe: SHA-256 ba2323...afe15: the contract's
gate: sections: .text OK, .rdata OK, .data OK, .idata OK, .rsrc OK, .reloc OK
gate: PASS
```

`--report <file>` then writes the progress report from what the gate spliced ([progress.md](progress.md)).

## Limitations

- Two statics of the module with the same undecorated name and size are `EXTRA` (ambiguous) until they differ.
- A SHARED function compares our copy with the kept one; a header inline function's annotation lives in its header.
  When the module that owns the kept copy is a unit under `src\`, its copy decides; when it is not, `--all` and
  `--gate` count a claimed `SHARED` function if at least one unit's copy is `MATCH`, while a single-unit run checks
  only that unit's copy.
- A deps record does not see a file that would now shadow one the compile read (`--rebuild`); a file replaced by
  another of the same size and time is not seen either.
- A run checks the precompiled header once: a header of it edited during a run is seen by the next run.
- A global's place inside its section, and the bytes of a section between its globals, are not compared.
