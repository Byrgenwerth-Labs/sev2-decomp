#pragma once

#include "Core/Asura_Platform_CallStack.h"

class Asura_CallStack {
public:
    static void *Platform_CreateStackDump(unsigned int uLevelsToSkip);
    static void Platform_GetHumanReadableStackDump(const void *pRawStackDump, char *szOutputBfr, unsigned int uOutputBfrSize, bool bIncludeModuleName);
    static void Platform_DeallocStackDump(void *pStackDump);
};
