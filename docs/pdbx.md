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

## Performance

On the target (79 MB PDB): `extract` takes about 3 s and writes about 210 MB of tables (lines.tsv 51 MB,
members.tsv 37 MB, functions.tsv 33 MB). A lookup loads the tables it needs and takes 0.2 to 0.4 s.

## Tests

`tools/tests/pdbx.c` checks the type printer on a type stream built in memory (primitives, modifiers, pointers to
functions, arrays and members, bit fields, forward references) and the tables extracted from
`tools/tests/fixture/pdbx_fixture.cpp`, which the VS2026 x86 tools compile at -Od with /Zi and link incrementally:
calling conventions, signatures, parameters, nested blocks, bit fields, vtables through the ILT, statics.
