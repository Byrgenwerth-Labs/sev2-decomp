#pragma once

#include "Core/Asura_Platform_MemoryManagement.h"
#include "Core/Asura_Platform_MemoryManagement_GetReturnAddr.h"
#include "Core/Asura_MemoryManagement_DebugOn.h"

void *operator new[](unsigned int, const char *, int, unsigned int);
