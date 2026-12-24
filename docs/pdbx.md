# pdbx.exe: the PDB's tables and lookups

`pdbx.exe` (sources `tools/pdbx/`) reads the target's PDB and exe (`config/local.json` keys `pdb` and `exe`) and
writes the tables of [pdb-tables.md](pdb-tables.md) to `build/pdb/`; the lookup commands read those tables. Every
command takes `--pdb <file>`, `--exe <file>` and `--out <folder>` to use other inputs or another table folder (the
tests do).

## Commands

| command | what it prints |
|---|---|
| `pdbx.exe extract [--force]` | writes every table (atomically) and prints the counts per table and the time; does nothing when every table is newer than the PDB, the exe and `pdbx.exe` itself, unless `--force` |
| `pdbx.exe func <0xVA\|name\|decorated name> [...]` | one or more function cards separated by a blank line; several matches per argument are listed |
| `pdbx.exe module <object\|index\|path substring> [--cards]` | the module card (`--cards` appends every function card of the module in source-line order); several matches are listed |
| `pdbx.exe type <name\|0xTI> [--module <object\|index\|path>]` | a class, struct, union or enum as a C++ declaration with offsets; every complete definition of the name, or with `--module` the layout that module saw |
| `pdbx.exe data <0xVA\|name> [--count N] [--as float\|double\|int\|uint\|str\|wstr\|bytes]` | the value of a global or constant from the target image, typed from the PDB when known, raw otherwise |
| `pdbx.exe skeleton <object\|path substring> [--lift]` | a starting `.cpp` for the module, on stdout (`--lift` replaces each body with its lifted draft) |
| `pdbx.exe header <path\|substring>` | a draft of one header, on stdout; several matches are listed |
| `pdbx.exe header --list [pattern]` | the project's headers with their counts, most inline functions first |
| `pdbx.exe header --bank [--top N \| --all \| <path>...] [--out <folder>] [--dry-run] [--verify] [--jobs N]` | writes compile-ready declaration headers mechanically from the PDB, without overwriting existing files under `src/` |
| `pdbx.exe find <pattern>` | functions, publics, globals and types whose name matches (at most 300 of each) |
| `pdbx.exe pick [--top N] [--max-procs N] [--category asura\|game\|axon\|middleware] [--include-existing] [--include-empty] [--lanes K] [--busy FILE]...` | the modules to reconstruct next, ranked; `--lanes` splits them for parallel workers; `--busy` leaves out what running lanes hold |
| `pdbx.exe pick --missing-headers [--top N]` | the headers that most units read and that `src/` lacks |
| `pdbx.exe xref <0xVA\|name> [--kind call\|jmp\|addr\|data] [--max N]` | every reference to a procedure or a global |
| `pdbx.exe xref --from <0xVA\|name> [--kind ...] [--max N]` | what a procedure (or a vtable, or any global holding addresses) refers to |
| `pdbx.exe lift [<0xVA\|name\|object\|path substring> ...] [--all-trivial] [--stats] [--max N]` | C++ body drafts lifted from VC9 `-Od` machine code (`--all-trivial` filters to empty or <= 32 body-byte functions; `--stats` prints coverage by body-size band) |
| `pdbx.exe place <header> <0xVA> [--from <file>] [--write]` | inserts an inline function definition (`lift` draft, or `--from <file>`) into `<header>` so its opening brace lands on its first PDB line without moving occupied lines; prints to stdout or applies with `--write` |
| `pdbx.exe place --missing <header> [--object <obj>] [--write]` | inserts every missing PDB inline function of `<header>` (optionally only those `<obj>` owns or references via `xrefs.tsv`) as lifted drafts on their PDB lines, refusing and listing occupied ones |
| `pdbx.exe linecheck [<file\|dir>...]` | compares every `// match:` function's first line (its opening brace, or its name for in-class constructors and member templates of class templates) and header closing-brace range against the PDB's line entries, listing shifts and the nearest blank lines that absorb them |
| `pdbx.exe linealign <file\|dir>... [--write] [--no-statements]` | aligns each `// match:` function's opening brace to its PDB line by inserting or deleting blank lines only in gaps outside function bodies, reporting partial/blocked shifts and per-function statement line differences against `lines.tsv` |
| `pdbx.exe stop <file> <0xVA\|name> "<reason>" [--write]` | inserts `// stop: <reason>` after a `// match:` or `// data:` annotation without shifting any annotated function's lines (or refuses); prints the plan without `--write` |
| `pdbx.exe stop --lift <file> <0xVA\|name> [--write]` | removes the `// stop:` line on `<0xVA\|name>` and restores a blank line above the annotation so all lines below stay in place |

The lookups run `extract` first when a table is missing or stale. A pattern is a case-insensitive substring, or a
glob when it has `*` or `?` (`find "Asura_Volume::*"`). `func` takes an address inside a function, a decorated
name (`?Update@...`), an exact qualified name, a last name component (`Initialise` lists every
`...::Initialise`), else a substring.

### func

```
> pdbx.exe func Asura_Message_TimelineTrigger_SetTriggerTime::ReadFromChunkStream
0x00F576B0  Asura_Message_TimelineTrigger_SetTriggerTime::ReadFromChunkStream
  kind        gproc
  size        88 (contribution 88), rva 0x00B576B0
  decorated   ?ReadFromChunkStream@Asura_Message_TimelineTrigger_SetTriggerTime@@QAEXAAVAsura_Chunk_Stream@@PAUAsura_StaticMessage@@@Z
  signature   void __thiscall Asura_Message_TimelineTrigger_SetTriggerTime::ReadFromChunkStream(Asura_Chunk_Stream &, Asura_StaticMessage *)
  type        0x23EDB __thiscall, 2 parameters, member
  module      976 Asura_Message_TimelineTrigger_SetTriggerTime.obj
  source      C:\SourceCode\ASURA_ROOT\Asura\Independent\Entity\StaticMessages\Triggers\Asura_Message_TimelineTrigger_SetTriggerTime.cpp
  lines       52..55 in c:\sourcecode\asura_root\asura\independent\entity\staticmessages\triggers\asura_message_timelinetrigger_settriggertime.cpp
  frame       204 bytes, flags 0x00000200; debug start +35, end +66
  ilt         0x00AFEB49
locals (3):
  bprel       [ebp-8]      Asura_Message_TimelineTrigger_SetTriggerTime *const this  // parameter
  bprel       [ebp+8]      Asura_Chunk_Stream &xStream  // parameter
  bprel       [ebp+12]     Asura_StaticMessage *pxStaticMessage  // parameter
lines (4):
  +0x0000  52
  +0x0023  53
  +0x0033  54
  +0x0042  55
```

The card also names the vtable slots that hold the function. Locals are indented by block depth; a block shows its
code range, and the unnamed static data inside a function (its -RTC1 frame descriptor, switch tables) is marked as
such. Several addresses or names may be passed in one call (`pdbx.exe func 0xA 0xB Name`), printing each card
separated by a blank line.

### module

The object, source, cwd, compiler, versions and the full command line, then the functions in address order (VA,
size, contribution size, first line, kind, name), the same in source-line order grouped by file (the module's
source first, then the headers whose inline functions it compiled, then those without line entries), its globals
(its own data records and those of the global stream that lie in its contributions) and its section contributions
with their CRCs, then the files the object read (`files.tsv`): index, number of line entries, checksum (kind and the
first 8 hex digits) and path, headers and the `.pch` included, `>` marking the module's source and `*` the files
the repository already has under `src/` (the path map `config/paths.tsv`; without a path map no file is marked).
With `--cards`, every non-thunk function card of the module is appended in source-line order (the module's source
first, then headers, then functions without line entries).

### data

Reads the bytes of a global or constant from the target PE image (`exe`) and prints its value:

```
pdbx.exe data <0xVA|name> [--count N] [--as float|double|int|uint|str|wstr|bytes]
```

The subject is an address (`0x<VA>`) or a name looked up in `publics.tsv` (exact decorated name) and `globals.tsv`
(exact name, `::last` component, else substring/glob across globals and publics; multiple hits are listed). Without
`--as`, a global known to the PDB is formatted recursively from `types.tsv` and `members.tsv`: scalars (including
`bool`, enums by enumerator name, bitfields, pointers with target symbol or string preview), arrays (printable
`char[]`/`wchar_t[]` as strings; other arrays element-by-element up to 64 or `--count N`), and structs/classes/unions
(base subobjects, `vfptr`s and typed members with offsets). Without a PDB global type, known publics (`__real@`,
`__xmm@`, `??_C@_0`/`??_C@_1` strings, `??_7` vtables) are decoded automatically, and any other address falls back
to a hex/ASCII dump (`--count N` bytes, default 64). With `--as`, the bytes are decoded directly as `float`, `double`,
`int`, `uint`, narrow `str`, UTF-16LE `wstr`, or raw `bytes` (`--count N` elements or bytes). Uninitialised addresses
in virtual-only section tails (`.bss` / `.data` tail) are zero-filled and marked `uninitialised in image`.

### type

```
> pdbx.exe type Asura_StaticMessage
// 0x57F5: 24 bytes, unique name UAsura_StaticMessage@@, property 0x0202
struct Asura_StaticMessage {
    Asura_StaticMessage();
    /* 0x0000 */ unsigned short m_usMsgID;
    /* 0x0002 */ unsigned short m_usDataSize;
    ...
    bool IsRandom() const;
    void Copy(const Asura_StaticMessage *);
};
```

Members carry their offsets (`/* 0x0030:1 */` for a bit field at bit 1), introducing virtuals their vtable offset,
nested types their type index. Overlapping member offsets are wrapped in anonymous `union { ... };`, and consecutive
bitfields sharing a storage unit (or sequential non-overlapping fields) inside a union are grouped into an anonymous
`struct { ... };` (shared with `header` and `header --bank`). When a name has several complete definitions (an incremental link keeps each
version of a header that some object was compiled against: 729 names here), `type` notes that several layouts/type
indexes exist across modules and prints all of them (the one asked for by index first). Passing
`--module <object|index|path>` prints the single layout that module saw, resolved in order from: (1) complete type
indices directly referenced by that module's locals or globals, (2) class methods defined in that module whose
signatures match a definition's field list, (3) enclosing complete UDTs referenced by the module (direct member/base
type or member byte-span fit), else (4) the latest merged surviving definition. `0x<TI>` of a forward reference
prints its complete definitions; of any other type, its types.tsv row.
A method's overloads are listed as the PDB's method list has them, which is the reverse of their declaration order (of
the neighbouring overloads in a method list whose functions have their lines in one file, 2,773 pairs have decreasing
lines and 303 increasing); `header` writes them in declaration order.

### skeleton

A draft unit for a person or an agent, not source that compiles or matches:

- the functions whose first line entry is in the module's source, in line order, each with `// match: 0x<VA>`, the
  qualified name of a method on the next line, and the signature with the parameter names of its frame records
  (the calling convention written only when it is not the default; `static` for a file-static function; `()` for
  an unprototyped C function);
- the opening brace on the line of the first line entry, the closing brace on the last line (blank lines pad the
  gaps); where two functions overlap, a `// pdbx: overlap` comment says so and the lines shift;
- the locals at function scope on the first lines of the body, each block's locals on the line where its code
  starts (`{ unsigned int u;`), its `}` on the line of its last code, and `// +0x0023` on every line that has code;
- a global with a dynamic initializer defined (with its `// data:` line) on that initializer's line; the module's
  other globals, and the functions whose lines are in other files (inline functions of headers) or that have none,
  listed in comments at the end.

A function written after its line keeps its body's lines in order and drops blank ones (not those of its
declarations) to bring its closing brace back to its line; what does not fit shifts.

With `--lift`, each hand-written function's body is replaced by its lifted C++ draft (`lift`, below), keeping
original line alignment, constructor member initializer lists and local declarations (skipping synthetic
`ucIgnore` blocks of collapsed asserts and locals declared inline at their constructor call).

### header

A draft of one header for a person or an agent, not source that compiles or matches. The argument selects a file among
those the modules read (`files.tsv`), module sources and precompiled headers excepted: a full path (either slash), a
base name, else a case-insensitive substring or glob; several matches are listed on stderr. A module's source is its
S_ENVBLOCK's, else the file it read that is named like its object with a C or C++ extension.

- **Definitions.** The procedures whose first line entry is in the header, compiler-generated ones excepted, grouped
  by first line and name without template arguments: one definition is the instances of a template
  (`Box<int>::Value`, `Box<char>::Value`) or the copies of a static function, one per module (`lproc`); an
  incremental link keeps one copy of a COMDAT, so no decorated name repeats. A definition of one procedure gets its
  `// match: 0x<VA>` line and, for a method, its qualified name; a definition of several gets no annotation (it takes
  one address: the author chooses) but `// pdbx: N instances of one template definition` and, when they are at most
  three and fit before its line, their addresses, else a list at the end. It is written as its first instance, or as
  the instance of the class written. Several definitions on one line (a macro) are said so.
- **Classes.** The classes of those procedures, one per class name without template arguments (a class template is
  written as its instance with the most functions here, with the count of instances). Of a class's complete
  definitions (an incremental link keeps every version of a header that an object was compiled against), the one whose
  field list declares the most of the class's functions of this header (`functions.tsv` `type_hex` and name against
  the method rows of `members.tsv`), then of all its functions, then the one merged last; when there are several, each
  is listed with its counts. The class is written by the type printer (`type`), with its overloads in declaration
  order, without its compiler-generated members (`compgen`: implicit copy constructors and assignments,
  `__vecDelDtor`), its nested enums in full, its nested classes of this header in its body, its vtables as
  `// vtable: 0x<VA>` (secondary ones preceded by their base), and the headers that hold its other inline functions named.
- **Inline functions in their class.** The PDB does not tell a body written in its class from an inline definition
  after the class. The draft writes a function in its class's body, at its method's declaration, when its line fits
  the order of the class's declarations: the longest run of the class's functions whose lines grow in declaration
  order. The others, member templates (no field list declares them), free functions and the functions of a class
  without a complete definition are written after it, qualified. A one-line function is written on its line with
  `{ }` (its locals inside); a longer one has its signature on the line before its opening brace, its body as
  `skeleton` writes one.
- **Lines.** A class is placed so that the first function its body meets lands on its line (else so that it ends
  before its first function), each function on its line when the lines before it allow; a function written later
  says `// pdbx: line N`. Annotations take lines the original did not have (two per method), so consecutive one-line
  functions drift.
- **Globals initialized at run time**: a global whose dynamic initializers (`` `dynamic initializer for 'x'' ``,
  one per module for a header's static) have their first line here is declared on that line, with the number of
  initializers, the first one's address and the namespace of its name.
- **Guesses** (`// guess: <evidence>`), for classes with no inline function here: the type named after the header
  (`asura_foo.h`, `Asura_Foo`), and the classes whose out-of-line functions are in the source of the same base name
  (the header's folder first), unless their inline functions are in another header. They are written after the
  rest.
- **The end**: the presentation above, the instances and copies not listed at their definitions, the classes with
  no complete definition, the other compiler-generated functions whose first line is here, the static data members
  of the header's class templates (their definitions belong with the template), and the header's likely constants
  (`// guess:`): a module-scope static in two or more modules, every one of which read the header, with no header
  read by fewer of those modules (ties named), unless it is declared above.
- `#pragma once` on line 1 when a module that read the header defines `ASURA_USE_PRAGMA_ONCE`. No `#include`s: the
  order of a module's files in `files.tsv` is not the order of its includes (a module's source comes in the middle of
  its list, the headers that follow a header differ from module to module), and the files every reader of a header
  also read are its includes' closure mixed with its readers' other includes.

`--list` prints one line per project header (a file under the folder that the sources of the project's own objects,
those of no library, share): its procedures (compiler-generated ones excepted), definitions, classes (names without
template arguments) and the modules that read it, most procedures first; a pattern keeps the paths that match. Here:
1,456 headers, 996 of them with 29,571 procedures.

### header --bank

Writes compile-ready C++03 declaration headers mechanically from the PDB so parallel matching lanes share one
consistent set of class, struct, union, enum and template declarations.

- **Selection and output.** `--top N` (default 400) selects the N missing project headers read by the most candidate
  units (same ranking as `pick --missing-headers`); `--all` selects every project header; one or more `<path>`
  arguments select specific headers (exact path, basename, or substring/glob). Transitive `#include` dependencies and
  paired `Asura\PC\` targets of `Asura\PC-CLI\` forwarding wrappers are included automatically. `--out <folder>`
  writes under `<folder>` instead of `src/` (note: `--out` before `header` still sets the PDB table directory;
  `--out` after `header --bank` sets the header output directory). `--dry-run` computes ownership, dependencies and
  the report without writing files. Paths use recovered folder case (from module sources and `src/`) and filename
  case (from module and class names, e.g. `Asura_Handle.h`).
- **Single-definition ownership and non-overwrite.** Every project class, struct, union and enum is assigned at most
  one owner header across `src/` and the bank: (1) the header holding its inline functions, else (2) the header named
  after the `.cpp` holding its out-of-line functions, else (3) the narrowest header read by every module that reads
  the type (`files.tsv`), with cycle-breaking moves for guessed types when needed. Inferred owners carry a
  `// guess: <name>: <evidence>` comment. Before writing, `src/` is scanned via `rules`'s parser: any type already
  defined under `src/` is never emitted again, and any file that already exists under `src/` (including the
  precompiled header chain under `src/Asura/Independent/Core/Asura.h`) is never overwritten — its unimplemented owned
  types are listed in the report instead.
- **Exact declarations.** Members carry the PDB's names, types, `/* 0x0010 */` offsets, bitfield positions, inlined
  unnamed nested structs/unions/enums (including arrays of unnamed types), and reconstructed anonymous unions/structs
  for overlapping offsets; bases, access specifiers, `virtual` methods in vtable slot order, static members, nested
  enums/classes and parameter names (from `locals.tsv`) match the PDB. Inline functions are declared only (no bodies
  and no `// match:` or `// vtable:` claiming annotations); compiler-generated members are omitted.
  - Top-level `const`/`volatile` qualifiers on by-value and pointer parameters are stripped by default (preserving
    pointee/referent and array `const`) to avoid VC9 C4373 override mismatches under `-W4 -WX`; when a virtual
    method overrides an ancestor already defined under `src/`, its parameter top-level `const` qualifiers are matched
    to that base declaration in `src/`.
  - Diamond virtual inheritance (`>= 2` direct bases with a direct or indirect virtual base) is wrapped in
    `#pragma warning(push)` / `#pragma warning(disable : 4250)` / `#pragma warning(pop)`; enum values of
    `-2147483648` are written `(-2147483647 - 1)` (C4146).
  - Class templates with `>= 2` complete PDB instances are emitted when a single parameterised declaration
    forward-instantiates identically to every complete instance (including generalised definitions of their nested
    classes); class templates with a single complete PDB instance (and clean template arguments) are emitted as a
    primary forward declaration plus an exact `template <>` explicit specialisation directly from the PDB (no guessed
    parameterisation). Omitted templates are listed in the report and in a comment at the end of their owner header,
    while still receiving forward declarations when referenced by pointer/reference.
- **Includes and SDK headers.** Complete-type dependencies (bases, by-value members, enums, nested types, and
  covariant virtual return types) emit `#include "..."` paths relative to the original include roots (`AGENTS.md`);
  pointer/reference/parameter-only dependencies emit forward declarations with the PDB's class key (retained even
  when an `#include`d existing `src/` header does not yet define that type). SDK types are mapped by scanning the
  `vc9`, `winsdk` and `dxsdk` include trees in `config/local.json`, omitting headers already pulled in by the PCH
  chain.
- **`--verify` (`--jobs N`).** Compiles every written header in a scratch `.cpp` under `build/` in parallel using
  `match`'s VC9 SP1 compilation machinery (`-W4 -WX` with `Sniper2_PC_PCH.h` forced in and the bank's output folder
  prepended to the include path; headers outside the 8 include roots, such as unpaired `Asura\PC\` headers, are
  included by their written path), reporting passed/failed counts and the first error (or warning-as-error) for each
  failing header. Exits non-zero when any verified header fails.

### pick

Which of the 1,368 units (modules compiled from a `.c` or `.cpp` under `C:\SourceCode\ASURA_ROOT\`, with a command
line and no library) to reconstruct next. A table of the best ones:

```
rank   mod  object                                  procs    code   inl  glob hdr ok/no   score  unit
   1   701  Asura_Platform_FullScreenSFX_System.obj     1      37     0     0       0/1   137.2  src\Asura\PC-CLI\specialFX\...cpp
```

`procs` is the module's procedures (S_THUNK32 not counted), `code` the bytes of its code contributions, `inl` the
procedures whose first line is in a header, `glob` its named globals that are not function-local (its own records
and the global stream's whose contribution is the module's), `hdr ok/no` the project headers it read (`files.tsv`:
the project files but its source and the `.pch`) that exist / do not exist under `src/` (the original path mapped
by `config/paths.tsv`; the unit path is the module's source mapped the same way). The headers the unit that builds
the precompiled header (`-Yc`) read are left out of `ok/no`: every unit needs them, and `--missing-headers` marks
them `pch`.

The score, higher first:

```
effort = procs + code / 128 + glob / 2 + 4 * no
ok_fraction = ok / (ok + no)            (1 when the unit reads no such header)
score = 1000 * (1 + ok_fraction) / (2 + effort)
```

Ties go to the smaller effort, then the lower module number. A unit that exists in `src/` is left out
(`--include-existing`), and so is one with no procedure and no global (an empty source with nothing to match;
`--include-empty`). `--max-procs N` keeps units of at most N procedures; `--category` keeps one root: `asura`
(`Asura\`), `game` (`Project\SniperV2\`), `axon` (`Project\Axon\`), `middleware` (`Middleware\`); `--top N` (30)
limits the rows.

`--lanes K` splits the top N into K lanes for parallel workers, greedily in rank order: a unit goes to the lane
that already owns one of its missing headers, to the least loaded lane (by effort) when none does, and is
deferred (listed at the end) when its missing headers belong to two lanes. A lane prints its units and every
missing header it owns (`writes <path>`, untruncated), which only that lane writes.

`--busy FILE` (repeatable) names what lanes already running hold: a saved `pick --lanes` output, or any text in
its form (UTF-8, UTF-8 BOM or UTF-16). Every word ending in `.obj` is a module they hold, and every `writes <path>`
line (separated by spaces or tabs, with `\` or `/`, repo-relative, `src\`-relative or PDB path) a header they write
(compared case-insensitively); the `deferred` and `held` lines are ignored. Their modules are no longer candidates;
with `--lanes`, a unit that needs a header they write is held (listed at the end, apart from the deferred ones) and
no new lane writes such a header.

`pick --missing-headers` lists the project files that do not exist under `src/`, by the number of candidate units
that read them (the `--category`, `--max-procs` and `--include-*` filters apply). Header names carry the case of
the folders some module's source shows; file names are as the PDB stores them (lower case).

### xref

```
> pdbx.exe xref 0x00B3B6E0
0x00B3B6E0  Asura_Tracking_Handle_List::ReleaseHandle  (procedure, module 1367 Asura_Affector_System.obj)
  ilt   0x00AECD31
  2 references: 1 calls, 0 jmps, 0 addresses in code, 1 in data
  from 1 procedures in 1 modules
  call  0x00E5EE42  Asura_Ragdoll_Wrapper::~Asura_Ragdoll_Wrapper  +0x72  (Asura_Ragdoll_Wrapper.obj)  via ilt 0x00AECD31
  data  0x019194F4  in const Asura_Tracking_Handle_List::`vftable' +0x4  via ilt 0x00AECD31
```

The references come from `xrefs.tsv` ([pdb-tables.md](pdb-tables.md)): a `call` or `jmp` to the procedure or to
its ILT thunk; an `addr`, a relocated 4-byte address in code (`push offset`, `mov [x], offset`, `lea`) that points
at the procedure, its thunk or into a global; a `data`, such a word in data (a vtable slot, a table, a static
initialiser) with the symbol that holds it. A line gives the kind, the address of the call or of the word, the
procedure that holds it with the offset in it (or the data symbol), `via ilt` when it went through a thunk and
`target +0x..` when the address is inside the global. The subject is a procedure, a global or a data public (a
vtable); the name lookup is `func`'s (an address, a decorated name, an exact name, a last component, else a
substring or glob), over procedures and globals. Several matches are listed with their number of references, to
pick one by address.

At most `--max N` references are printed (50; 0 prints all), after a summary: the counts per kind, the number of
procedures and modules they come from and, when the list is cut, the modules with most of them
(`xref _RTC_CheckEsp`: 54,644 references from 43,654 procedures in 1,249 modules). `--kind` keeps one kind.

`xref --from` prints the other direction: the references a procedure makes (its callees, with `via ilt`, and the
globals whose address it takes), or the words a data symbol holds (a vtable's slots), by offset.

### lift

Lifts VC9 `-Od -RTC1 -ZI` x86 machine code into C++ body drafts using the vendored Capstone disassembler
(`tools/core/include/sev2/disasm.h`), the PDB tables (`functions.tsv`, `locals.tsv`, `lines.tsv`, `types.tsv`,
`members.tsv`, `globals.tsv`, `publics.tsv`, `thunks.tsv`, `vtables.tsv`) and the target PE image (code bytes,
base relocations, imports, string and floating-point literals).

```
pdbx.exe lift <0xVA|name|object|path substring> [<0xVA|name> ...] [--all-trivial] [--stats] [--max N]
pdbx.exe lift --stats
pdbx.exe lift --all-trivial [--max N]
```

Target resolution accepts one or more arguments, each an address (`0x<VA>`), a module (`.obj`, source path, module
index or path substring), or a function name (decorated, exact, `::last` component, substring or glob); multiple
targets are lifted in one pass (opening the PE and tables once) separated by blank lines, as `func` does.
`--all-trivial` filters to hand-written functions whose body between `dbg_start` and `dbg_end` is at most 32 bytes;
`--max N` caps printed functions (0 prints all); `--stats` prints full-lift and instruction coverage broken down by
body-size band over the selected targets or all hand-written functions.

What it lifts:

- **Prologue and epilogue:** skips `[0, dbg_start)` and `[dbg_end, end)`, trailing `_RTC_CheckStackVars` /
  `__security_check_cookie` / SEH unwind / constructor `mov eax, [ebp-this]` idioms, and mid-body `-RTC1`
  instrumentation (`mov esi/edi/ebx, esp` / `cmp reg, esp` / `_RTC_CheckEsp` checks and `cmp byte ptr [ebp-X], 0` /
  `_RTC_UninitUse` uninitialised-local guard blocks).
- **Data, types and members:** resolves parameters and locals by `[ebp±n]` and `[ebx±n]` (16-byte SSE-aligned
  frames) and `S_BLOCK32` scope, resolves multi-definition classes using the layout of the function's own module
  (locals, globals, methods and enclosing UDT member spans, falling back to the latest merged definition rather than
  a stale `complete_hex`), reads `__LINE__Var` statics, follows pointer and member chains (including
  bitfields, arrays and base classes), formats narrow (`"..."`) and UTF-16LE (`L"..."`, from `??_C@_1` publics,
  target UTF-16LE bytes, or `wchar_t *` callee parameter types) string literals, enum constants, `bool` literals,
  `NULL`, character escapes, unsigned suffixes for overloaded calls, and narrowing `static_cast<T>(...)` for
  `-W4 -WX`.
- **Trivial and compound idioms:** empty bodies, `return` (scalars, floats, enums, members, globals, `sret`
  return-by-value UDTs, and early `return`s / `break` / `continue` inside `if` and loops), member/local/global
  assignments, POD struct copies (`m_xBox = xBox`), constructors (vptr stores skipped, base/member initializer lists),
  destructors (vptr stores and base/member dtor calls skipped), `new T(args)` / `new T[N]` expressions through debug
  `operator new(size, file, line, 0)` and `operator new[]` (with overflow-checked `mul`/`seto`/`neg`/`or` and
  `` `vector constructor iterator' ``), implicit local/member array construction/destruction
  (`` `vector constructor iterator' `` / `` `vector destructor iterator' ``), direct calls through the ILT, IAT
  imports, virtual calls via `vfptr` vtables (even across intervening instructions), calls through member function
  pointers (`(obj->*pmf)(...)`) and plain function pointers (using `types.tsv` and `S_CALLSITEINFO`), operator sugar
  (`>>`, `<<`, `=`, `[]`, ...), arithmetic/bitwise/SSE2/x87 float ops, SSE2 `ucomiss`/`lahf`/`test ah` and x87
  `fcomp`/`fnstsw`/`test ah` floating-point compares, carry-flag `sbb` boolean idioms, `if`/`else`, `for`/`while`
  loops, short-circuit `&&` and ternary/boolean temp materialisation, and `Asura_AssertFired` macro blocks (collapsed
  to `ASURA_ASSERT(cond)` / `ASURA_ASSERT(cond, "desc")`).
- **Honesty:** instructions that cannot be cleanly lifted are never guessed — they are printed as
  `// unrec +0xOFFSET: <insn>` comments on their source line and counted in `partial lift`. Only `match.exe`
  verifies whether a draft matches.

### place

Inserts an inline function definition into an existing header file so that its opening brace `{` lands on the
function's first PDB line entry (`functions.tsv` `line`) and its `// match: 0x<VA>` annotation precedes it, without
moving any line already occupied.

```
pdbx.exe place <header> <0xVA> [--from <file>] [--write]
pdbx.exe place --missing <header> [--object <obj>] [--write]
```

- **Source text:** without `--from`, generates the function's lifted draft (`lift` + `draft_signature`, with
  `inline` / `static inline`, falling back to `draft_body` if lifting fails), aligned so the opening brace sits on
  the first PDB line and statements/closing brace align to their PDB lines. With `--from <file>`, reads the
  definition from `<file>`, trims leading and trailing blank lines, finds its first opening brace `{` outside
  comments and literals, and prepends `// match: 0x<VA>` (at the first line's indentation) if none is present.
- **Batch mode (`--missing`):** finds every non-generated inline function definition the PDB places in `<header>`
  (grouping template instantiations and `static inline` copies by `(line, generic_name)`), skips definitions any of
  whose addresses already carry a `// match:` annotation in `<header>`, and inserts each remaining one as a lifted
  draft on its PDB lines. With `--object <obj>`, limits placement to definitions owned by `<obj>` or referenced from
  `<obj>`'s procedures or contributions (`xrefs.tsv`). Definitions whose target lines are already occupied (or lack
  room above their PDB first line) are refused and listed on stderr while non-conflicting ones are placed; exit code
  is `1` when any definition is refused.
- **Line preservation and conflicts:** pads the header with blank lines only when the function extends past the
  file's end; every line outside the inserted range stays at its exact original line number, preserving the file's
  line endings (`\r\n` or `\n`). If any line in the target range is already non-blank (or if the PDB first line
  leaves no room for the lines preceding `{`), single-function `place` refuses with exit code 1, lists the occupied
  line numbers and their contents on stderr, and leaves `<header>` untouched.
- **Output:** prints the resulting header to stdout, or applies it atomically to `<header>` with `--write`.

### linecheck

Checks every `// match: 0x<VA>` function definition in the given files or folders (all source and header files under
`src\` when none is named) against the PDB's line entries (`functions.tsv` `line` and `end_line`):

```
pdbx.exe linecheck [<file|dir>...]
```

For each `// match:` function, `linecheck` locates its opening `{` and matching `}` (skipping comments, literals and
preprocessor directives) and the line VC9 records first for it ([below](#the-first-line-of-a-definition)), and
reports every function whose first line moved from `line` (`open L vs PDB P`, or `first (name) L vs PDB P` when the
first line is its name's) — and, for header inline functions (`.h`, `.hpp`, `.hxx`, `.inl`), any whose closing brace
differs from `end_line` — showing the signed line delta and the nearest blank line runs (above for positive shifts to
delete, below for negative shifts to absorb an insertion, or inside the body for an expanded header function). Exits
`0` when all checked functions match their PDB lines, `1` when any moved, and `2` on usage or missing-path errors.

### The first line of a definition

VC9 (`-Od -ZI`) records a function's first line entry (offset 0) on the line of its opening `{` when the `{` is on a
later line than the function's name, except in two cases, where it records the line of the name (the line of the
parameter list's `(`, below any `template <...>` line):

- a constructor defined in its class's body that is not a template itself, when it has no member-initializer list,
  or (in a class that is not a template) when its initializer list starts on a later line than its name and the `{`
  is on that line (`X(int a)` / `    : m_a(a) {}`);
- a member function template (its own `template <...>`) defined in the body of a class template.

Everything else takes the `{`'s line: functions defined outside their class, destructors, methods, constructors whose
initializer list starts on their name's line or whose `{` is on a line of its own below the initializer list, and
constructor templates. The evidence is our own compiles of every unit of `src\` (each function's first line entry in
`.debug$S` against the source it was compiled from): in-class constructors without initializers 194 on the name's
line and none on the `{`'s, constructor templates 11 on the `{`'s; initializer list below the name with the `{` on its
line 7 on the name's line (plain classes) and 10 on the `{`'s (class templates); initializer list and `{` on separate
lines 177 on the `{`'s; member templates of class templates 271 on the name's line and none on the `{`'s; member
templates of plain classes and free function templates 694 on the `{`'s. The module `sev2core` (`srcdef.h`) holds the
rule for `linecheck`, `linealign` and `match.exe --merge-check`.

### linealign

Aligns every `// match: 0x<VA>` function in one or more source files or folders (`.cpp` units or headers) so the line
VC9 records first for it ([its `{`, or its name](#the-first-line-of-a-definition)) lands on its PDB first line entry
(`functions.tsv` `line`), preserving the token stream:

```
pdbx.exe linealign <file|dir>... [--write] [--statements | --no-statements]
```

- **Blank-gap edits only.** Moves each annotated function (with its `// match:`, `// stop:`/`// pending:`,
  qualified-name and immediately attached comment lines as one rigid block) by inserting or deleting blank lines
  strictly in gaps outside function bodies, multiline block comments and backslash-continued macros — never inside a
  function and never deleting a non-blank line. Insertions are capped by downstream blank-line slack so no
  already-aligned function below is pushed off its PDB line. When a gap cannot absorb a full shift, places the
  function as close as it can and reports `PARTIAL` or `BLOCKED`.
- **Token-stream check.** Before writing (`--write`, preserving CRLF or LF line endings), verifies that the aligned
  file is byte-identical to the original with ASCII whitespace stripped; refuses to write otherwise.
- **Statement line report.** Unless `--no-statements` is passed, compares each function's aligned body against its
  C13 line entries in `lines.tsv` (printed in detail for explicit files, or with `--statements` on directories),
  reporting closing-brace diffs, executable statements sitting off the PDB line table (tagging `ASURA_ASSERT`,
  `new` and `__LINE__` users with `[__LINE__]`), and PDB body lines with no code on them. Exits `0` when every
  checked function is on its PDB line, `1` when any could not reach it, and `2` on usage or I/O errors.
- **Statement placement (`--statements`).** After the functions, moves the statements of each `// match:` function
  onto their PDB lines (relative to the function's first line), by inserting blank lines before a statement or
  deleting blank lines between two statements, inside the body only. The k-th statement line of the body (the first
  line of an executable statement, as the report counts them) goes to the k-th PDB line strictly inside the function,
  and the closing `}` to the PDB's last line, only when the two counts agree (`STMTS ... not placed: N statement
  lines, M PDB lines in the body` otherwise). The blank lines directly below the `}` absorb the body's change, so no
  line outside the body moves (`not placed` when there are too few). A line holding `__LINE__`-sensitive code — a
  `__LINE__`, `new`, or any upper-case macro call (`ASURA_ASSERT`, `ASURA_ASSERTF`, ...) — never moves: a function
  whose plan would move one is left as it is (the pairing is by order, so even a target that looks right is not
  trusted). Each function placed prints `STMTS ... moved K of N lines onto the PDB's (+D lines)`, with the lines that
  could not reach theirs (`stmt L.. -> L.., PDB L.. (+n left)`: no blank line to take); the summary counts the
  functions placed, placed in part, not placed (counts differ; `__LINE__` or no room below) and the lines moved. The
  bytes do not change: check the unit with `match.exe` (`--lines` for the line table). Measured over every file of
  `src\` (a scratch copy; `linealign src --statements --write`, then `match.exe --all`): the same statuses as
  `linealign src --write` alone (33,268 `MATCH`), and 14,354 functions with exact line tables instead of 11,919.

### stop

Inserts or removes a `// stop:` annotation in `<file>` without changing the line count or moving any annotated
function's opening or closing brace (preserving `__LINE__` in asserts below):

```
pdbx.exe stop <file> <0xVA|name> "<reason>" [--write]
pdbx.exe stop --lift <file> <0xVA|name> [--write]
```

- **Target resolution.** `<0xVA|name>` selects one `// match:` or `// data:` annotation in `<file>` by hex VA,
  decorated name, exact PDB name, `::last` component(s) (case-sensitive then case-insensitive), or case-insensitive
  substring; ambiguous matches are listed on stderr.
- **At the end of a line.** An annotation at the end of a one-line definition's line takes its stop there too
  (`// match: 0x<va> // stop: <reason>`), and `--lift` takes it off again; so does a `// data:` at the end of a
  variable's line. An annotation that lists several instances of a template is refused: one stop would bound them all.
- **Line-neutral insertion.** Refuses if the annotation already has `// stop:` or `// pending:`. Otherwise inserts
  `// stop: <reason>` at the annotation's indentation after `// match:`/`// data:` and absorbs the extra line in
  priority order: (1) delete a blank line immediately above the annotation (or above attached `//` comment lines),
  (2) replace a blank line between the annotation and the definition, (3) delete a blank line from the nearest
  multi-line blank run (else nearest single blank line) above the annotation without crossing any function body,
  other annotation, multiline comment, backslash-continued macro or `__LINE__`/`ASURA_ASSERT` line, or (4) for
  `// match:` functions, join the signature onto a standalone `{` on the function's PDB line. Verifies before
  writing that every annotated function's opening and closing brace lines are unchanged; refuses otherwise.
- **Line-neutral lift (`--lift`).** Removes the `// stop:` line on `<0xVA|name>` and restores a blank line above the
  annotation (or above attached `//` comments), keeping every line below in place.
- **Output and exit codes.** Without `--write`, prints the plan and leaves `<file>` untouched; with `--write`,
  writes atomically preserving `\r\n` or `\n` line endings. Exits `0` on success, `1` when refused (already
  stopped, no stop to lift, or no line-neutral placement exists), and `2` on usage, lookup or I/O errors.

## Performance

On the target (79 MB PDB): `extract` takes about 6 s and writes about 245 MB of tables (lines.tsv 51 MB,
members.tsv 37 MB, functions.tsv 33 MB, xrefs.tsv 24 MB; scanning the 11 MB of code for `xrefs` is about 2.5 s of
that). A lookup loads the tables it needs and takes 0.2 to 0.4 s; `xref` and `pick` are in that range, `header`
takes about 0.6 s and `header --list` 0.25 s.

## Tests

`tools/tests/pdbx.c` checks the type printer on a type stream built in memory (primitives, modifiers, pointers to
functions, arrays and members, bit fields, forward references) and the tables extracted from
`tools/tests/fixture/pdbx_fixture.cpp`, which the VS2026 x86 tools compile at -Od with /Zi and link incrementally:
calling conventions, signatures, parameters, nested blocks, bit fields, vtables through the ILT, statics, and the
references of `fixture_entry` (a call through a thunk, a direct call, the addresses of two globals) in `xrefs.tsv`
and the `xref` command over them. Its header `fixture/pdbx_fixture.h` (included at the end of the source) gives
`header` a class with one-line and multi-line inline functions and a nested enum, a class template and a function
template instantiated twice each, and the source's classes to guess; the test checks the draft's lines, `--list`,
and `header --bank` (`--dry-run`, exact declarations, declared-only inline methods, parameter names, guessed `.cpp`
owners, generalised `Box<T>` and `rules_scan_types`), plus batched `func`, `module --cards`, `data` (typed and raw
`--as`), `place --missing [--object]`, `linecheck`, `linealign`, `stop` (insert strategies, refusal, CRLF, `--lift`
and CLI), union bitfield grouping, and module-aware `type --module`. `pick` is checked on the target only.
