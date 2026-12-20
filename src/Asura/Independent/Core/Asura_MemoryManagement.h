#pragma once

#include "Core/Asura_Platform_MemoryManagement.h"
#include "Core/Asura_Platform_MemoryManagement_GetReturnAddr.h"
#include "Core/Asura_MemoryManagement_DebugOn.h"

// addr: 0x00CCB970
void *operator new(unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr);
void *operator new[](unsigned int uNumBytes, const char *szFile, int iLine, unsigned int uReturnAddr);
// addr: 0x00CCBBF0
void operator delete(void *pMem, const char *szFile, int iLine, unsigned int uReturnAddr);
