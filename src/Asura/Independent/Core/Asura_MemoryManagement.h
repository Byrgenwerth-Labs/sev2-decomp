#pragma once

#include "Core/Asura_Platform_MemoryManagement.h"
#include "Core/Asura_Platform_MemoryManagement_GetReturnAddr.h"

// addr: 0x00CCB970
void *__cdecl operator new(unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr);
void *__cdecl operator new[](unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr);
// addr: 0x00CCBBF0
void __cdecl operator delete(void *pMem, const char *szFile, int iLine, unsigned int uReturnAddr);
void __cdecl operator delete[](void *pMem, const char *szFile, int iLine, unsigned int uReturnAddr);

enum ASURA_ALIGN_ID {
    ASURA_ALIGN_2_BYTE = 2,
    ASURA_ALIGN_16_BIT = 2,
    ASURA_ALIGN_4_BYTE = 4,
    ASURA_ALIGN_32_BIT = 4,
    ASURA_ALIGN_WORD = 4,
    ASURA_ALIGN_8_BYTE = 8,
    ASURA_ALIGN_64_BIT = 8,
    ASURA_ALIGN_16_BYTE = 16,
    ASURA_ALIGN_128_BIT = 16,
    ASURA_ALIGN_QUADWORD = 16,
    ASURA_ALIGN_32_BYTE = 32,
    ASURA_ALIGN_64_BYTE = 64,
    ASURA_ALIGN_128_BYTE = 128,
    ASURA_ALIGN_256_BYTE = 256,
    ASURA_ALIGN_512_BYTE = 512,
    ASURA_ALIGN_1024_BYTE = 1024,
    ASURA_ALIGN_2048_BYTE = 2048,
    ASURA_ALIGN_4096_BYTE = 4096,
    ASURA_ALIGN_8192_BYTE = 8192,
    ASURA_ALIGN_16384_BYTE = 16384,
    ASURA_ALIGN_32768_BYTE = 32768,
};

// addr: 0x00B4F530
void *__cdecl Asura_AllocateAlign(unsigned int uNumBytes, ASURA_ALIGN_ID eAlignment, const char *szFile, int iLine, unsigned int uReturnAddr);
// addr: 0x00B4F5A0
void __cdecl Asura_DeallocateAlign(void *pMem, const char *szFile, int iLine);

#include "Core/Asura_MemoryManagement_DebugOn.h"
