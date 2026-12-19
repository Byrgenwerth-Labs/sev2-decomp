/* x86-32 disassembly over capstone, Intel syntax, with the encoding offsets of each instruction's displacement and
 * immediate (where a relocation can sit). One Disasm per thread. */
#pragma once
#include "base.h"
#include "pe.h"

typedef struct Disasm Disasm;

typedef struct {
    u32 va;
    u8 size;
    u8 bytes[16];
    char mnemonic[32];
    char operands[160];
    u8 disp_offset, disp_size; /* the displacement's offset in bytes and its size (0: none) */
    u8 imm_offset, imm_size;   /* the immediate's, likewise; a rel32 call or jump target is an immediate */
} Insn;

Disasm *dis_open(void);
void dis_close(Disasm *d);

/* One instruction from code[0..size) at address va; false if the bytes do not decode. */
bool dis_one(Disasm *d, const u8 *code, size_t size, u32 va, Insn *out);

/* Every instruction of [va, va + size) in the image, allocated. Fails if a byte is not file-backed or does not
 * decode (err names the address). */
bool dis_range(Disasm *d, const Pe *pe, u32 va, u32 size, Insn **out, size_t *count);
