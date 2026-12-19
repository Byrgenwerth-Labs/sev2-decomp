# pdbx.exe: the PDB's tables and lookups

`pdbx.exe` (sources `tools/pdbx/`) reads the target's PDB and exe (`config/local.json` keys `pdb` and `exe`) and
writes the tables of [pdb-tables.md](pdb-tables.md) to `build/pdb/`; the lookup commands read those tables. Every
command takes `--pdb <file>`, `--exe <file>` and `--out <folder>` to use other inputs or another table folder (the
tests do).

## Commands

| command | what it prints |
|---|---|
| `pdbx.exe extract [--force]` | writes every table (atomically) and prints the counts per table and the time; does nothing when every table is newer than the PDB, the exe and `pdbx.exe` itself, unless `--force` |
| `pdbx.exe func <0xVA\|name\|decorated name>` | the function card; several matches are listed |
| `pdbx.exe module <object\|index\|path substring>` | the module card; several matches are listed |
| `pdbx.exe type <name\|0xTI>` | a class, struct, union or enum as a C++ declaration with offsets; every complete definition of the name |
| `pdbx.exe skeleton <object\|path substring>` | a starting `.cpp` for the module, on stdout |
| `pdbx.exe find <pattern>` | functions, publics, globals and types whose name matches (at most 300 of each) |
| `pdbx.exe pick [--top N] [--max-procs N] [--category asura\|game\|axon\|middleware] [--include-existing] [--include-empty] [--lanes K]` | the modules to reconstruct next, ranked; `--lanes` splits them for parallel workers |
| `pdbx.exe pick --missing-headers [--top N]` | the headers that most units read and that `src/` lacks |
| `pdbx.exe xref <0xVA\|name> [--kind call\|jmp\|addr\|data] [--max N]` | every reference to a procedure or a global |
| `pdbx.exe xref --from <0xVA\|name> [--kind ...] [--max N]` | what a procedure (or a vtable, or any global holding addresses) refers to |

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
such.

### module

The object, source, cwd, compiler, versions and the full command line, then the functions in address order (VA,
size, contribution size, first line, kind, name), the same in source-line order grouped by file (the module's
source first, then the headers whose inline functions it compiled, then those without line entries), its globals
(its own data records and those of the global stream that lie in its contributions) and its section contributions
with their CRCs, then the files the object read (`files.tsv`): index, number of line entries, checksum (kind and the
first 8 hex digits) and path, headers and the `.pch` included, `>` marking the module's source and `*` the files
the repository already has under `src/` (the path map `config/paths.tsv`; without a path map no file is marked).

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
nested types their type index. When a name has several complete definitions (an incremental link keeps each
version of a header that some object was compiled against: 729 names here), all are printed, the one asked for by
index first. `0x<TI>` of a forward reference prints its complete definitions; of any other type, its types.tsv row.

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
deferred (listed at the end) when its missing headers belong to two lanes. A lane prints its units and the
missing headers it owns, which only that lane writes.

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

## Performance

On the target (79 MB PDB): `extract` takes about 6 s and writes about 245 MB of tables (lines.tsv 51 MB,
members.tsv 37 MB, functions.tsv 33 MB, xrefs.tsv 24 MB; scanning the 11 MB of code for `xrefs` is about 2.5 s of
that). A lookup loads the tables it needs and takes 0.2 to 0.4 s; `xref` and `pick` are in that range.

## Tests

`tools/tests/pdbx.c` checks the type printer on a type stream built in memory (primitives, modifiers, pointers to
functions, arrays and members, bit fields, forward references) and the tables extracted from
`tools/tests/fixture/pdbx_fixture.cpp`, which the VS2026 x86 tools compile at -Od with /Zi and link incrementally:
calling conventions, signatures, parameters, nested blocks, bit fields, vtables through the ILT, statics, and the
references of `fixture_entry` (a call through a thunk, a direct call, the addresses of two globals) in `xrefs.tsv`
and the `xref` command over them. `pick` is checked on the target only.
