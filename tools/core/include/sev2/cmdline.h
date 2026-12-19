/* Command lines as the C runtime of VC9 splits them into argv: cl.exe reads its arguments that way, and the PDB's
 * module records (modules.tsv `cmd`) hold them in that form (`-DNAME=\"NY\"`, `-I"c:\Program Files\..."`).
 *
 * The rules (stdargv.c of the VC9 CRT), for the arguments after the program name:
 *   - arguments are separated by spaces and tabs outside quotes;
 *   - a '"' starts or ends quoting and is dropped; inside quotes, `""` is one literal '"' and quoting goes on;
 *   - 2n backslashes before a '"' give n backslashes, and the '"' quotes as above; 2n+1 backslashes before a '"'
 *     give n backslashes and a literal '"';
 *   - backslashes anywhere else are literal.
 * proc_quote (proc.h) is the inverse: cmdline_split of the proc_quote'd arguments gives them back. */
#pragma once
#include "base.h"
#include "vec.h"

/* Appends every argument of `line` (no program name) to out, each allocated. */
void cmdline_split(const char *line, StrList *out);
