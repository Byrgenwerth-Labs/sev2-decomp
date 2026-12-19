/* x86-32 disassembly over capstone (disasm.h). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <capstone/capstone.h>

#include "sev2/disasm.h"
#include "sev2/vec.h"

struct Disasm {
    csh handle;
    cs_insn *insn;
};

Disasm *dis_open(void) {
    Disasm *d = xcalloc(1, sizeof *d);
    cs_err err = cs_open(CS_ARCH_X86, CS_MODE_32, &d->handle);
    if (err == CS_ERR_OK) err = cs_option(d->handle, CS_OPT_SYNTAX, CS_OPT_SYNTAX_INTEL);
    if (err == CS_ERR_OK) err = cs_option(d->handle, CS_OPT_DETAIL, CS_OPT_ON);
    if (err != CS_ERR_OK) fatal("capstone: %s", cs_strerror(err));
    d->insn = cs_malloc(d->handle);
    return d;
}

void dis_close(Disasm *d) {
    if (!d) return;
    cs_free(d->insn, 1);
    cs_close(&d->handle);
    free(d);
}

bool dis_one(Disasm *d, const u8 *code, size_t size, u32 va, Insn *out) {
    const u8 *p = code;
    u64 address = va;
    if (!cs_disasm_iter(d->handle, &p, &size, &address, d->insn)) return false;
    const cs_insn *i = d->insn;
    memset(out, 0, sizeof *out);
    out->va = va;
    out->size = (u8)i->size;
    memcpy(out->bytes, i->bytes, i->size < sizeof out->bytes ? i->size : sizeof out->bytes);
    snprintf(out->mnemonic, sizeof out->mnemonic, "%s", i->mnemonic);
    snprintf(out->operands, sizeof out->operands, "%s", i->op_str);
    const cs_x86_encoding *enc = &i->detail->x86.encoding;
    out->disp_offset = enc->disp_offset;
    out->disp_size = enc->disp_size;
    out->imm_offset = enc->imm_offset;
    out->imm_size = enc->imm_size;
    return true;
}

bool dis_range(Disasm *d, const Pe *pe, u32 va, u32 size, Insn **out, size_t *count) {
    *out = NULL;
    *count = 0;
    const u8 *code = pe_va_ptr(pe, va, size);
    if (!code) return err_set("%s: 0x%08X+0x%X is not file-backed", pe->path, va, size);
    VEC(Insn) list = {0};
    for (u32 at = 0; at < size;) {
        Insn *insn = vec_push_zero(&list);
        if (!dis_one(d, code + at, size - at, va + at, insn)) {
            vec_free(&list);
            return err_set("%s: 0x%08X: bytes that do not decode", pe->path, va + at);
        }
        at += insn->size;
    }
    *out = list.data;
    *count = list.len;
    return true;
}
