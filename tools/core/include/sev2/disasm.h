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

typedef enum {
    X86OP_NONE = 0,
    X86OP_REG = 1,
    X86OP_IMM = 2,
    X86OP_MEM = 3,
} X86OpKind;

typedef struct {
    u8 kind;    /* X86OpKind */
    u8 size;    /* operand width in bytes (1, 2, 4, 8, 16) */
    u16 reg;    /* Capstone x86_reg (for X86OP_REG) */
    i64 imm;    /* immediate value (for X86OP_IMM) */
    u16 seg;    /* memory segment x86_reg (0 if none) */
    u16 base;   /* memory base x86_reg (0 if none) */
    u16 index;  /* memory index x86_reg (0 if none) */
    u8 scale;   /* memory scale (1, 2, 4, 8) */
    i64 disp;   /* memory displacement */
} X86Op;

typedef struct {
    u32 va;
    u32 id;     /* Capstone x86_insn */
    u8 size;
    u8 bytes[16];
    u8 prefix[4];
    char mnemonic[32];
    char operands[160];
    u8 disp_offset, disp_size;
    u8 imm_offset, imm_size;
    u8 op_count;
    X86Op ops[4];
} X86Insn;

Disasm *dis_open(void);
void dis_close(Disasm *d);

/* One instruction from code[0..size) at address va; false if the bytes do not decode. */
bool dis_one(Disasm *d, const u8 *code, size_t size, u32 va, Insn *out);
/* Same, with structured x86 instruction ID and operands from capstone's detail. */
bool dis_one_x86(Disasm *d, const u8 *code, size_t size, u32 va, X86Insn *out);

/* Every instruction of [va, va + size) in the image, allocated. Fails if a byte is not file-backed or does not
 * decode (err names the address). */
bool dis_range(Disasm *d, const Pe *pe, u32 va, u32 size, Insn **out, size_t *count);
