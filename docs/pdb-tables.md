# PDB tables

`pdbx.exe extract` reads the target's PDB (`config/local.json` key `pdb`) and the exe (key `exe`) and writes these
tables to `build/pdb/`. They are generated output: never committed, rebuilt when the tool or the inputs change.
Every table is UTF-8 TSV with one header line starting `# `; addresses are `0x%08X` virtual addresses (image base
0x00400000), sizes and offsets are decimal unless the column says `_hex`. Empty cell = not known. A cell never holds a
tab or a line break: `\` is written `\\`, TAB `\t`, LF `\n` and CR `\r` (`tools/core/include/sev2/tsv.h`).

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

## publics.tsv: S_PUB32 records of the public symbol stream

`va`, `rva`, `flags_hex` (code, function, managed, MSIL), `name` (decorated).

## globals.tsv: data symbols

S_GDATA32/S_LDATA32/S_GTHREAD32/S_LTHREAD32 from the global symbol stream and from every module stream.
Columns: `va`, `rva`, `kind` (`gdata`, `ldata`, `gthread`, `lthread`), `name`, `type_hex`, `type_name`, `mod`
(-1 for records found only in the global stream), `func_va` (enclosing procedure of a function-local static,
else empty), `size` (from the type, when known).

## contribs.tsv: DBI section contributions

`va`, `rva`, `section`, `offset_hex`, `size`, `characteristics_hex`, `mod`, `data_crc_hex`, `reloc_crc_hex`.
The incremental linker keeps, per contribution, CRCs of the object section's raw data and of its relocations;
`docs/pdb-tables.md` records the CRC variant once it is identified.

## thunks.tsv: S_TRAMPOLINE records (the incremental-link thunk table, ILT)

`va` (the thunk), `size`, `target_va`, `kind` (`incremental`, `branch_island`).

## locals.tsv: the symbols inside each procedure, in record order

| column | meaning |
|---|---|
| `func_va` | owning procedure |
| `kind` | `bprel`, `regrel`, `register`, `block`, `end`, `label`, `constant`, `udt`, `ldata` |
| `offset` | signed offset (frame offset for `bprel`, register offset for `regrel`, start offset for `block`/`label`) |
| `register` | register name for `regrel`/`register` |
| `type_hex`, `type_name` | type of the symbol |
| `name` | symbol name (`this`, parameter and local names) |
| `depth` | block nesting depth (0 = function scope) |
| `length` | length of a `block` |

## lines.tsv: C13 line entries

`func_va`, `offset` (from `func_va`), `line`, `is_statement`, `file` (path as the PDB stores it, lower case).

## types.tsv and members.tsv: the TPI stream

`types.tsv`: `ti_hex`, `kind` (LF_ leaf name without the prefix, lower case: `class`, `structure`, `union`, `enum`,
`pointer`, `modifier`, `procedure`, `mfunction`, `array`, `bitfield`, `arglist`, `fieldlist`, `vtshape`, ...),
`name`, `size`, `fwdref` (1 for a forward declaration), `unique` (decorated unique name), `fields_hex`,
`detail` (printable: pointee, element, return type and arguments, calling convention, `this` type, ...).

`members.tsv`: one row per field-list entry of every complete class, struct, union and enum: `owner_ti_hex`,
`owner`, `kind` (`member`, `static`, `base`, `vbase`, `ivbase`, `vfptr`, `method`, `onemethod`, `nested`,
`enumerate`), `offset` (or the enumerator's value), `type_hex`, `type_name`, `name`, `attr` (access and method
properties: `public virtual intro pure static ...`), `vtoff` (vtable offset of an introducing virtual).

## vtables.tsv

One row per slot of every public named `??_7...@@6B@` (a vtable): `va`, `name`, `class`, `slot`, `slot_va`,
`target_va` (the slot's value, followed through the ILT), `target_name`. Slots are read until the next public or
a value that is not a function address.

## sections.tsv

The image's section headers as the PDB records them: `index` (1-based), `name`, `va`, `vsize`,
`characteristics_hex`.
