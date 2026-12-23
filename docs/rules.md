# rules.exe: a checker of the code rules

A function counts only when its bytes match **and** it passes every [match] rule (AGENTS.md, "Code rules").
`rules.exe` tests those rules mechanically, and the style-tier rules it can test cheaply, over the sources of the
repository. Its library, `sev2rules`, gives the same findings to other tools (the byte gate) together with the
extent of every annotated function.

```
build\tools\rules.exe [<path>...] [--json] [--warnings] [--no-pdb]
```

With no path it checks every `.c`, `.cpp`, `.cc`, `.cxx`, `.h`, `.hpp`, `.hxx` and `.inl` file under `src\`; a
path is a file or a folder (searched recursively). The checks that span files (a type defined twice, a global
declared twice, an address annotated twice, a placeholder without a `guess:`) always read all of `src\` too, but
report only on the files checked.

| option | effect |
|---|---|
| `--warnings` | also print the style-tier findings (severity `warning`) |
| `--json` | print a JSON object instead of lines (below) |
| `--no-pdb` | skip the checks that read `build\pdb` |

Output: one line per finding, `file:line: <severity> <rule>: <message>`, sorted by file and line; the file is
relative to the repository root. Severity `error` is a [match]-tier violation: a function holding one does not
count. Severity `warning` is a style-tier one. A summary goes to stderr (`rules: 9 files, 0 errors, 0 warnings`),
and so do notes about checks that could not run. Exit code: 0 no error, 1 errors, 2 usage or setup error (a path
that does not exist, no repository root).

`--json` prints `{"files", "errors", "warnings", "findings": [{"file", "line", "severity", "rule", "message",
"function"}], "functions": [{"va", "file", "annot_line", "first_line", "last_line", "name", "stop",
"original_asm", "pending"}], "notes": [...]}`; `function` is the `// match:` address (`0x%08X`) of the annotated
function whose lines hold the finding, absent outside one. Warnings are listed only with `--warnings`; the counts
always include them.

## The PDB tables

The checks that compare the source with the PDB read `build\pdb` (`pdbx.exe extract`, [pdb-tables.md](pdb-tables.md))
when a check needs them: `types.tsv` (R1, R7), `members.tsv` (R13, R17, R1), `locals.tsv` (locals and parameters
of annotated functions), `functions.tsv` and `modules.tsv` (R1: is a type shared), `globals.tsv` (volatile
globals). A missing table skips those checks with a note (`build\pdb\members.tsv: missing (run pdbx.exe extract):
... skipped`); the other checks run.

## Exceptions and markers

`// RULE-EXCEPTION: <rule>, <reason>` (AGENTS.md, "Code rules") suppresses `<rule>` on the comment's own lines. A
comment on a line of its own, alone or opening a block of comment lines, also covers the first line of code
below that block (a blank line ends the block). An R18 exception above a function covers its whole body (an
original `__asm` helper). An exception without a rule or a reason is a warning (`annot`).

`// guess: <evidence>` (an invented or placeholder name) and `// volatile: <evidence>` (a volatile member or
global) are read with the same coverage.

## Annotated functions

For every `// match: 0x<va>` of a checked file (on its own line, or at the end of a one-line definition's or a UnitTest macro line's:
[match.md](match.md), "Annotations") the library records the extent of the definition that follows: the
first line of code after the annotation's comment block (its signature) to the line of the closing brace, found by
brace matching over the tokens (comments, string and character literals and preprocessor lines skipped), with the
qualified name before the parameter list and the `// stop:`, `// stop: ORIGINAL-ASM:` and `// pending:` lines of
the annotation. A finding whose line lies between the annotation line and the closing brace belongs to that
function.

## The checks

### [match] tier: errors

| rule | fires on |
|---|---|
| R18 | `__asm` / `_asm` (one finding per function) and `__declspec(naked)`, unless the function's annotation has `// stop: ORIGINAL-ASM:` or an R18 exception covers it |
| R17 | steering: `__forceinline`, `__declspec(noinline)`, `#pragma` or `__pragma` `optimize`, `inline_depth`, `inline_recursion`, `auto_inline`, `check_stack`, `runtime_checks`, `code_seg`, `intrinsic`, `function`, `strict_gs_check`, `float_control`, `fenv_access`, `fp_contract`, `alloc_text`, `loop`, `omp` |
| R17 | fake code in a function body: `(void)x;`, `x;` (a name alone; upper-case names, macros, excepted), `x = x;` (the same tokens on both sides), `+ 0`, `- 0` and `* 1` before `)`, `;`, `]` or `,`, an empty `if`/`else` statement or block, a bare `;`, an empty `{ }` block, `do { } while (0)`, `if (0)` / `if (false)` |
| R17 | a local never used that the PDB does not list for the annotated procedure; a volatile local whose PDB record is not volatile; any other `volatile` in a function body; a volatile member or global whose PDB type is not volatile (without the PDB: one without a `// volatile:` note) |
| R17 | a padding member (`pad`, `padding`, `unk`, `unknown`, `dummy`, `spare`, with digits or hex after, an `m_` or `_` before) that the PDB's class does not have |
| R4 | a C-style cast of `this` to a pointer or integer type; `reinterpret_cast` anywhere; fixed-offset access: a pointer cast of `(x + N)` or `(x - N)` (N an integer literal) that is dereferenced (`*(int *)(p + 0x10)`), followed by `->`, `.` or `[`, or whose `x` is itself a byte-pointer or integer cast (`(T *)((char *)p + 8)`); indexing through a pointer cast with a literal index (`((int *)p)[3]`) |
| R7 | decompiler names: Ghidra's `FUN_`, `DAT_`, `LAB_`, `SUB_`, `UNK_`, `PTR_..._<address>`, `switchD_`, `caseD_`, `thunk_FUN_`, `local_<hex>`, `param_<n>`, `[a-z]{1,5}Var<n>` (`iVar1`, `pvVar2`), `[a-z]{1,5}Stack_<hex>`, `in_<REG>`, `in_stack_`, `extraout_`, `unaff_`, `stack0x`, `undefined`, `undefined1/2/4/8`; IDA's `sub_<hex>` (unless AGENTS.md's `sub_%08X`), `loc_`, `off_`, `unk_`, `byte_`, `word_`, `dword_`, `qword_`, `flt_`, `dbl_`, `stru_`, `asc_`, `var_`, `arg_`, `j_sub_`, `nullsub_` with a hex tail. The project profile forbids these outright: the PDB names everything |
| R22 | C++11: `nullptr`, `static_assert`, `constexpr`, `decltype`, `noexcept`, `alignas`, `alignof`, `thread_local`, `char16_t`, `char32_t`; `auto` not followed by a type keyword; `enum class` / `enum struct`; `override`, `final`, `sealed` as specifiers; `= delete`, `= default`; `using X = ...`; string and character literals with a `u8`, `u`, `U` or `R` prefix |
| R23 | a UTF-8 BOM, or UTF-16 text (sources are UTF-8 without a BOM) |
| R1 | a type (class, struct, union, enum; `typedef struct { } X` counts as `X`; function-local types aside) defined in two files: a unit's definition of a type a header defines is reported; between headers, or between units, every definition is |
| R1 | a forward declaration whose class key differs from the definition's; a definition or forward declaration whose class key differs from the PDB's (`class` against LF_STRUCTURE): the key is part of the decorated name |
| R1 | a unit (`.c`/`.cpp`) defines a type the PDB has and the PDB shows it shared: a method of it in a header, or in another module |
| R2 | an `extern` variable declaration in a unit (namespace or block scope); a global defined in a header (not `extern`, `static`, a `typedef`, top-level `const`/`constexpr`, a template or `__declspec(selectany)`); a global declared `extern` in two headers (the message says when the types differ) |
| R13 | a `virtual` method whose name the PDB's class (any of its definitions, with template arguments erased on owner and member names, e.g. `~Sniper2_Interpolator<T>`) has no virtual method of; a padding virtual (`vfunc3`, `Virtual12`, `vf`, `vfn`, `func`, `dummy`, `pad`, `unk` with a numeric tail) the PDB's class does not have |
| annot | `// stop:` and `// pending:` on one annotation; `// pending:` without a rule id (`R<n>`) or without a reason; `// pending:` after anything but `match:`; `// stop:` without a reason, `// stop: ORIGINAL-ASM:` without evidence, `// stop:` after `addr:` or `vtable:`; a `stop:`/`pending:` line under no annotation; an address that is not one `0x` hex number (`data:` and `vtable:` above or on a template take several, separated by commas); a `data:` at the end of a line that is not one whole variable definition; `match:` not followed by a function definition (a declaration takes `addr:`); `data:` not followed by a variable definition, or on an `extern`; `vtable:` (or a run of `vtable:` lines for a multiple-inheritance class) not followed by a class definition; `addr:` followed by nothing; an address annotated twice by `match:`, `data:` or `vtable:` |

### Style tier: warnings

| rule | fires on |
|---|---|
| R17 | a `#pragma` not in the plausible set (`once`, `warning`, `pack`, `comment`, `message`, `region`, `endregion`, `push_macro`, `pop_macro`, `include_alias`, `deprecated`, `hdrstop`, `component`, `detect_mismatch`) nor a steering one: `data_seg`, `section`, `init_seg`, `vtordisp`... need evidence |
| R17 | in an annotated function, a local the PDB does not list (used, so possibly the original's under another name); an unused local where there is no PDB record to compare (a local constructed with arguments, a guard, is not "unused"); `!!x` |
| R14 | `goto` and labels |
| R19 | `(void *)this`: the conversion is implicit; a `void *` boundary takes `static_cast` |
| R25 | an `extern` function declaration in a unit (namespace or block scope) |
| R7 | a parameter of an annotated function that the PDB does not name; a placeholder (`sub_%08X`, `g_unk_%08X`, `field<hex offset>`) whose occurrences nowhere carry a `// guess:` (reported once, at its first occurrence); `g_unk_` without 8 hex digits, `field_0x...`; a class, struct, union or enum the PDB's types lack, without a `// guess:` |
| R1 | a unit defines a type the PDB has, without evidence that it is shared (right only if no other unit uses it); a member a PDB class has in none of its definitions |
| annot | an address without 8 hex digits; `// pending: <rule>` naming a rule outside the [match] tier; `addr:` on a definition |

Idioms of the era that pass: empty loop bodies (`while (*d++ = *s++) ;`, `while (x) { ; }`), `case X: ;` and
`label: ;`, `x = y = 0;`, empty function bodies, `static_cast` and `const_cast` of `this`, byte-pointer arithmetic
that no cast dereferences (`(char *)pBuf + uOffset`), `(void)Call();`, `*(float *)&uBits`, call statements with
address-of or dereference arguments (`InitializeCriticalSection(&m_xCriticalSection);`, `Consume(*p);`).

## Not checked

- **R1 layout views** (a struct that copies another's leading fields and is read through a cast): it needs data
  flow. **Members' types and offsets** against the PDB: only their names are compared.
- **`static_cast` of `this` to an unrelated class** (R4): it needs the class hierarchy; C-style and
  `reinterpret_cast` casts of `this` are checked.
- **Arbitrary blocks** (R17): a non-empty bare `{ }` scope is genuine when the PDB has an S_BLOCK32 for it; the
  checker does not compare block ranges.
- **Offset macros** (R4) and **typedef names** (R7: the TPI has no typedef names).
- **Comments** (R21), **layout** (R23 beyond the encoding), **statement order and lines**: the reader's job, and
  match.exe's.
- **Unused in every `#if` branch**: the checker does not preprocess. It reads every branch of an `#if` and does not
  expand macros; a macro invocation without a `;` at namespace or class scope is skipped when its name is upper
  case.

## The library (`tools/rules/rules.h`)

```c
bool rules_check(const RulesOptions *opt, const char *const *paths, size_t npaths, RulesResult *out);
void rules_result_free(RulesResult *r);
const RulesFunction *rules_function_at(const RulesResult *r, const char *file, u32 line);
u32 rules_errors_in(const RulesResult *r, u32 va);
const char *rules_severity_name(RulesSeverity s);
```

`RulesOptions` gives the root (default: the repository root), the PDB tables' folder (default `build\pdb`),
`no_pdb`, and an overlay (`overlay`, `noverlay`: `RulesOverlay` entries of an absolute path, a text and its length):
a file the overlay names is checked as that text instead of what the disk holds, so an edit can be checked before it
is written (`match.exe --claim` checks its planned annotations this way). `RulesResult` holds the findings (`file`,
`line`, `rule`, `severity`, `message`, `func_va`), the annotated functions (`file`, `va`, `annot_line`, `first_line`,
`last_line`, `name`, `stop`, `original_asm`, `pending`), the notes and the counts. Run it once for the whole tree:
`rules_errors_in(r, va)` then tells whether a claimed function passes the [match] checks.

`rules_scan_types(root, dir, out)` gives every named class, struct, union and enum definition under a folder:
its qualified name (`ns::Outer::Inner`, `Foo<int>` for an explicit specialization), its file, whether a template
encloses it, and the line of its class key (`line`); `match.exe --claim` finds a vtable's class with it.

## Tests

`tools/tests/rules.c` (`test_rules`) writes small sources and a few rows of fake PDB tables to
`build\tmp\test_rules` and checks each rule on a violation and on its clean counterpart, the exception comment,
the missing-table note, the extents of annotated functions, an overlay, and the class keys' lines.
