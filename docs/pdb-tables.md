# PDB tables

`pdbx.exe extract` reads the target's PDB (`config/local.json` key `pdb`) and the exe (key `exe`) and writes these
tables to `build/pdb/`. They are generated output: never committed, rebuilt when the tool or the inputs change.
Every table is UTF-8 TSV with one header line starting `# `; addresses are `0x%08X` virtual addresses (image base
0x00400000), sizes and offsets are decimal unless the column says `_hex`. Empty cell = not known. A cell never holds a
tab or a line break: `\` is written `\\`, TAB `\t`, LF `\n` and CR `\r` (`tools/core/include/sev2/tsv.h`). Type
indices are `0x%04X` (`0x0074`, `0x1DFBE`), flags and CRCs `0x%08X`, other `_hex` cells `0x%X` at their natural
width.

This file is the contract between `pdbx.exe` and its readers (`match.exe` and later tools). A column is added at
the end of a table, never renamed or moved, and this file is updated in the same commit.

## modules.tsv: one row per module (object file) of the DBI stream

| column | meaning |
|---|---|
| `mod` | module index in the DBI stream (0-based) |
| `object` | object file name (`Asura_Volume.obj`) |
| `library` | library the object came from (empty for the project's own objects) |
| `obj_path` | module name as the DBI stores it (full path of the .obj) |
| `source` | the `src` entry of the module's S_ENVBLOCK (full original source path, original case) |
| `cwd` | the `cwd` entry of S_ENVBLOCK |
| `compiler` | the `cl` entry (compiler executable) |
| `cmd` | the `cmd` entry: the object's full compiler command line |
| `module_pdb` | the `pdb` entry (the -Fd PDB) |
| `fe_ver`, `be_ver` | front-end and back-end versions from S_COMPILE3 (`15.0.30729.4455`) |
| `language`, `machine`, `flags_hex` | from S_COMPILE3 |
| `nprocs` | number of S_GPROC32/S_LPROC32 records in the module stream |
| `stream` | the module's symbol stream (empty: none) |
| `sym_bytes`, `c11_bytes`, `c13_bytes` | the module info's byte sizes of the symbols, C11 lines (always 0 here) and C13 lines |
| `nfiles` | the module's file count from the DBI file info substream (its rows in `files.tsv`) |
| `compiler_string` | the version string of S_COMPILE3/S_COMPILE2 (`Microsoft (R) Optimizing Compiler`) |

`language` is `c`, `c++`, `masm`, `cvtres` or `link` (the CV_CFL_LANG name; a number when unknown); `machine` is
`80386`, `pentium`, `pentium3`... (the CV_CPU_TYPE name; `0x%02X` when unknown); `flags_hex` is the whole flags word
(the language in its low byte). In this PDB, 1,410 modules have S_ENVBLOCK and 1,397 of them a `cmd`: the MASM
objects of the CRT (`ftol2.obj`, `chkstk.obj`, ...) have a `src` and no `cmd`. The project's objects say
`15.0.30729.4455`; the CRT objects of `MSVCRT.lib` `15.0.30729.6161`; the import modules (`Import:KERNEL32.dll`) and
`* Linker *` `0.0.0.0`; the four `.obi` members of `OLDNAMES.lib` have no compile record.

## functions.tsv: one row per procedure (S_GPROC32, S_LPROC32) and per S_THUNK32

| column | meaning |
|---|---|
| `va`, `rva` | start address |
| `size` | the procedure's length from its record (code only) |
| `contrib_size` | size of the section contribution that starts at `va` (the whole COMDAT, which can be larger than `size`: RTC frame descriptors and other data that follow the code); empty if no contribution starts there |
| `kind` | `gproc`, `lproc` or `thunk` |
| `name` | the record's (undecorated) name: `Asura_Volume::Update` |
| `mangled` | the S_PUB32 name at the same address (`?Update@Asura_Volume@@QAEXXZ`); empty for statics without a public |
| `mod`, `object` | owning module |
| `file`, `line`, `end_line` | source file of the function's first line entry, first and last line numbers |
| `type_hex` | type index of the procedure's type |
| `sig` | the type printed as a C++ signature |
| `dbg_start`, `dbg_end` | debug start and end offsets (end of prologue, start of epilogue) |
| `frame_size`, `frame_flags_hex` | from S_FRAMEPROC |
| `callconv` | from the type's `calltype`: `__cdecl`, `__stdcall`, `__fastcall`, `__thiscall`... |
| `ret_type` | the return type (constructors and destructors: `void`) |
| `nparams` | the type's parameter count, without `this`; a trailing `...` counts as one |
| `class` | the class of a member function |
| `method` | `member`, `member const` (a const member function), `static` (a static member function) or empty |
| `proc_flags_hex` | the record's CV_PROCFLAGS byte |
| `contrib_mod` | the module of the contribution that starts at `va` (always `mod` here) |
| `thunk_kind` | S_THUNK32's ordinal: `standard` (0: here the import thunks of the `Import:*.dll` modules), `adjustor{N}` (1: this adjusted by N), `vcall{N}` (2), `ordinal3` (3, CodeView's "pcode": here VC9's vtordisp thunks, decorated `$4PPPPPPPM@A@...`), `load` (4) |

Rows are sorted by address. `sig` is the declaration with the record's name: `void __thiscall
Asura_Volume::Update(float)`, `float __thiscall Foo::Get() const`, `static void __cdecl Foo::Callback(void *)`.
`line` is the line of the first line entry (the opening brace), `end_line` the largest line in that file (the
closing brace); the hidden-line markers (0xF00F00, 0xFEEFEE) are skipped. Names are not unique: overloads share
their qualified name (2,175 names carry 4,846 global procedures) and 114 static names occur in several modules: key
on `va` or `mangled`. Facts of this PDB: `contrib_size` equals `size` for every procedure except two in the CRT's
MASM objects (`_ftol2_sse`, `__SEH_prolog4`), whose contribution holds several procedures (four more of them start
inside a contribution and have none); every global procedure has a `mangled` name, no static one does. 5,556
procedures have no line entries: compiler-generated ones (`scalar deleting destructor`, `vbase destructor`,
`dynamic atexit destructor`, implicit constructors and destructors) and the CRT. The 1,266 S_THUNK32 rows are 978
vtordisp thunks (`ordinal3`) and 288 import thunks (`standard`).

## publics.tsv: S_PUB32 records of the public symbol stream

`va`, `rva`, `flags_hex` (code, function, managed, MSIL), `name` (decorated), `undecorated` (DbgHelp's
`UnDecorateSymbolName`, complete form; empty for an undecorated name). Rows are sorted by address, then name. The
table lists the publics of the public symbol stream's hash table; here they are every S_PUB32 of the symbol record
stream (90,957).

## globals.tsv: data symbols

S_GDATA32/S_LDATA32/S_GTHREAD32/S_LTHREAD32 from the global symbol stream and from every module stream.
Columns: `va`, `rva`, `kind` (`gdata`, `ldata`, `gthread`, `lthread`), `name`, `type_hex`, `type_name`, `mod`
(-1 for records found only in the global stream), `func_va` (enclosing procedure of a function-local static,
else empty), `size` (from the type, when known), `contrib_mod` (the module of the section contribution holding
`va`), `decl` (the C++ declaration: `float g_afTable[16]`). Rows are sorted by address. A record of the global
stream with the address and name of a module's record is not repeated.

Facts of this PDB: 3,537 global data symbols are only in the global stream (`mod` -1; static members and other
globals defined in a module, with `contrib_mod` naming it), and 56,223 come from module streams. Function-local
statics include the data the compiler places inside a procedure's range, after its code: S_LDATA32 with no name
and type 0 (31,658 of them, every one inside its procedure): the -RTC1 frame descriptors (`_RTC_framedesc`, the
variable descriptors and their names) and switch tables. A procedure's `size` covers that data. The `-ZI` build
turns `__LINE__` into a function-local static `__LINE__Var` (Edit and Continue): 5,218 of them are publics
(`?__LINE__Var@?1??...`) with no data record, so they are in publics.tsv only.

## contribs.tsv: DBI section contributions

`va`, `rva`, `section`, `offset_hex`, `size`, `characteristics_hex`, `mod`, `data_crc_hex`, `reloc_crc_hex`,
`isect_coff` (the object's section number: version 2 entries only, so empty here: this PDB's substream is version
6.0, 0xF12EBA2D). The incremental linker keeps, per contribution, CRCs of the object section's raw data and of its
relocations, copied as stored. Both are CRC-32 with the reflected polynomial 0xEDB88320, initial value 0 and no
final XOR:

- `data_crc_hex`: over the object section's raw data, the relocated fields holding the object's addends. It equals
  the checksum cl writes in a COMDAT's section-definition record.
- `reloc_crc_hex`: the CRC that cl -ZI computes and stores in the second aux record of the section's symbol
  (`dumpbin -symbols` of a recent toolset prints it as "Relocation CRC"). Over a code COMDAT's symbol name (no NUL;
  no name for a data COMDAT, an associative one or a section that is not a COMDAT), then the relocations in runs
  of 10, 20, 40, 80, ... in table order, each run from its last relocation to its first: the target symbol's name,
  its offset (4 bytes, little-endian) and its type (2 bytes). A name of up to 8 characters (`$LN5`, `__chkstk`,
  `_s_a`) enters as its 8-byte field of the symbol record, padded with NULs; a longer one as the string without
  its NUL. Static and external symbols are alike. Rebuilt from the target, it holds for every one of the 43,311
  procedures of the game's modules whose relocations all name publics (16 of them through the old names that
  oldnames.lib aliases: `__imp__stricmp` for `__imp___stricmp`), and for the 3,697 data COMDATs with relocations;
  the 23,984 data COMDATs without relocations have 0. The 32 misses are procedures of the CRT's objects, built
  without -ZI (docs/match.md).

Rows are in the substream's order (by section and offset).

## thunks.tsv: S_TRAMPOLINE records (the incremental-link thunk table, ILT)

`va` (the thunk), `size`, `target_va`, `kind` (`incremental`, `branch_island`), `target_name` (the procedure at
`target_va`). The records sit in the `* Linker *` module.

## locals.tsv: the symbols inside each procedure, in record order

| column | meaning |
|---|---|
| `func_va` | owning procedure |
| `kind` | `bprel`, `regrel`, `register`, `block`, `end`, `label`, `constant`, `udt`, `ldata`, `framecookie`, `callsite` |
| `offset` | signed offset (frame offset for `bprel` and `framecookie`, register offset for `regrel`, start offset from `func_va` for `block`, `label` and `callsite`); empty for the others |
| `register` | register name for `regrel`/`register` |
| `type_hex`, `type_name` | type of the symbol |
| `name` | symbol name (`this`, parameter and local names) |
| `depth` | block nesting depth (0 = function scope) |
| `length` | length of a `block` |
| `decl` | the symbol as C++: `float fDelta`, `static int s_iCount`, `const int SIZE = 4`, `typedef ...`, `{`/`}` for `block`/`end`, `name:` for a label |
| `va` | the address of a `block`, `label`, `ldata` or `callsite` |
| `value` | a `constant`'s value; a `framecookie`'s type (`copy`, `xor_sp`, `xor_bp`, `xor_r13`) |
| `param` | for `bprel`, `regrel` and `register` at depth 0: 1 for a parameter (`this` included), else 0 |

Rows follow the procedures' address order, each procedure's symbols in record order; the procedure's own S_END is
not a row. A block's `end` row has the block's depth. `param` marks the leading records whose types are `this` and
the arguments in order, compared without top-level const (the frame record of `const unsigned int x` is often
`unsigned int`): in VC9's -Od output a procedure's parameters come first. They are found for every procedure with
frame records except varargs and compiler-generated ones (a `scalar deleting destructor` has no record for its
flags). `callsite` is S_CALLSITEINFO (an indirect call: `type_hex` is the called type); `framecookie` is
S_FRAMECOOKIE (-GS).

## lines.tsv: C13 line entries

`func_va`, `offset` (from `func_va`), `line`, `is_statement`, `file` (path as the PDB stores it, lower case), `mod`
(the module whose C13 lines hold the entry), `va` (the entry's address). Rows are sorted by address, entries at one
address in the PDB's order. Every entry lies in a procedure here (`func_va` is never empty), and no address has
entries from two modules. The entries name 2,329 distinct files.

## types.tsv and members.tsv: the TPI stream

`types.tsv`: `ti_hex`, `kind` (LF_ leaf name without the prefix, lower case: `class`, `structure`, `union`, `enum`,
`pointer`, `modifier`, `procedure`, `mfunction`, `array`, `bitfield`, `arglist`, `fieldlist`, `vtshape`, ...),
`name`, `size`, `fwdref` (1 for a forward declaration), `unique` (decorated unique name), `fields_hex`,
`detail` (printable: pointee, element, return type and arguments, calling convention, `this` type, ...),
`complete_hex` (for a forward declaration: the first complete definition with its unique name, else its name),
`property_hex` (CV_prop_t of a class, struct, union or enum), `ndefs` (complete definitions sharing the unique name,
or the name when there is none). `name` is the C++ type name for every kind (`const char *`, `void (__cdecl *)(int)`,
`int [4]`) except field, argument and method lists and vtable shapes.

**Several definitions of one class.** The incremental link kept every version of a header's types that an object
was compiled against: 729 names have two or more complete definitions (1,648 records), 333 of them with different
sizes (`Asura_Message_TimelineTrigger_SetTriggerTime` is 12 bytes at 0x1DFBE and 8 at 0x23EDD). A stale object was
compiled against an older layout; `complete_hex` is then only the first. A method's `mfunction` type is listed in
the field list of the definitions that declare it, which is how a module's functions select their definition.

`members.tsv`: one row per field-list entry of every complete class, struct, union and enum: `owner_ti_hex`,
`owner`, `kind` (`member`, `static`, `base`, `vbase`, `ivbase`, `vfptr`, `method`, `onemethod`, `nested`,
`enumerate`, `friend`), `offset` (or the enumerator's value), `type_hex`, `type_name`, `name`, `attr` (access and
method properties: `public virtual intro pure static ...`), `vtoff` (vtable offset of an introducing virtual),
`decl` (the entry as C++: `float m_fX`, `unsigned int m_bFlag : 1`, `virtual void Update(float) = 0`,
`static int s_iCount`, `public Base`, `typedef Asura_Message PARENT`, `enum <unnamed-tag>`, `NAME = 3`),
`bitpos`, `bitlen` (a bit field's position and width). Each overload of an LF_METHOD is a `method` row; the field
list's LF_INDEX continuations are followed. A `vbase`/`ivbase` row's `offset` is the vbptr offset and `vtoff` the
virtual base index; a `vfptr` row's offset is 0 for LF_VFUNCTAB. A method's `decl` omits `__thiscall` (and
`__cdecl` for a static one) and any other calling convention is written.

## vtables.tsv

One row per slot of every public named `??_7...@@6B@` (a vtable): `va`, `name`, `class`, `slot`, `slot_va`,
`target_va` (the slot's value, followed through the ILT), `target_name`, `thunk_va` (the ILT thunk the slot
holds; empty when it holds the function itself), `for_class` (the base of a secondary vtable: `??_7D@@6BB@@@`).
Slots are read until the next public or a value that is not in an executable section. `class` and `for_class` come
from the undecorated name. The vtables of classes local to a function hold their functions directly (no ILT).

## sections.tsv

The image's section headers as the PDB records them (the DBI debug header's section header stream): `index`
(1-based), `name`, `va`, `vsize`, `characteristics_hex`. Here: `.textbss` (the incremental link's padding, no file
bytes), `.text`, `.rdata`, `.data`, `.idata`, `.rsrc`, `.reloc`.

## files.tsv: the files each module read

One row per entry of the DBI file info substream (`modStart`, `modFileCount`, then the name offsets into the name
buffer; a module's entries are found by summing the counts before it, `modStart` overflows 16 bits): `mod`,
`object`, `index` (0-based position in the module's list, the substream's order), `file` (the name as the
substream stores it), `checksum_kind` (`none`, `md5`, `sha1`, `sha256`, else the number; empty when the module's
DEBUG_S_FILECHKSMS has no entry for the file), `checksum_hex` (lower case; empty for kind `none`), `lines` (the
module's C13 line entries in this file; names compared case-insensitively). The list is every file the compile
read: the source, every header it included (the precompiled header among them) and the `.pch`. The module's `nfiles` is its
row count.

The checksum comes from the module's own DEBUG_S_FILECHKSMS entry of the same name (entries: `/names` offset,
checksum size, kind, checksum bytes, padded to 4). A FILECHKSMS entry naming a file the substream lacks would be
counted in extract's summary and not written. Here: 130,789 rows over 1,409 modules (3,122 distinct files); every
row has a checksum entry, 129,429 `md5` and 1,360 `none` (the `.pch` of each module compiled with the precompiled
header); in every module the two lists agree in names, order and case (names are lower case in both), so the
FILECHKSMS entries are exactly the rows; 7,120 rows have line entries, 396,449 in all, every entry of `lines.tsv`.

## xrefs.tsv: the references to procedures and data symbols

One row per reference in the image to a procedure (its entry, or the ILT thunk that jumps to it) or to a data
symbol (a named global, or a public in a data section that is not a literal: vtables and the like). Columns:
`target_va` (the procedure's start or the symbol's start, the thunk resolved through `thunks.tsv`), `target_off`
(decimal: the offset inside the symbol when the address points into it, 0 for a procedure), `kind`, `via` (the ILT
thunk the reference went through, empty when it names the target itself), `va` (the address of the reference),
`func_va` (the procedure that holds it, empty in data), `holder_va`, `holder_off` (decimal) (the data symbol that
holds the word, with the offset in it; empty when none is known). Rows are sorted by `target_va`, then `va`.

| kind | the reference |
|---|---|
| `call` | an `E8` rel32 call in a procedure's code; `va` is the instruction's address |
| `jmp` | an `E9` rel32 jump to another procedure's entry or to a thunk (a tail jump; not a jump inside the procedure); `va` is the instruction's |
| `addr` | a 4-byte word with a base relocation inside a procedure's code (the operand of `push offset`, `mov [x], offset`, `lea`), or in code outside any procedure; `va` is the word's address |
| `data` | a relocated word in a data section (a vtable slot, a table, a constructor-list entry); `va` is the word's address |

The code scanned is every procedure and S_THUNK32 of `functions.tsv` from its start up to the first nameless
S_LDATA32 inside it (the RTC frame descriptors and switch tables after the code), disassembled linearly by capstone
without detail; every procedure decodes to its end here. A rel32 target counts when it is a procedure's start or a
thunk. The relocated words are every HIGHLOW entry of the image's `.reloc`, read from the file; a word counts when
its value is a procedure's start, a thunk or inside a named global or non-literal data public (a global's extent
is its type's size; a vtable's, up to the next symbol, at most 4,096 bytes). Not recorded: references to string
literals and floating-point constants (`??_C@`, `__real@`, `__xmm@` publics), to the nameless RTC frame
descriptors, to the import address table, to the inside of a procedure (a jump table's own labels, a pointer to a
label) and relative references that are not `E8`/`E9`, indirect calls (a call through a register or a vtable
slot has no static target).

Here: 464,933 rows, 311,718 `call`, 978 `jmp`, 114,961 `addr`, 37,276 `data` (35,812 with a holder); 338,996 went
through a thunk. 24 MB.
