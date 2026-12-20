#pragma once

struct Asura_StackDumpPointers {
    enum { MAX_LEVELS_TO_PROCESS = 32 };
    unsigned int m_uStackDepth;
    void *m_apStack[MAX_LEVELS_TO_PROCESS];
};

void Asura_PC_GetFunctionInfoFromSymbols(const void *pFunctionAddr, char *szFunctionNameBfr,
    unsigned int uFunctionNameBfrSize, char *szSourceFileBfr, unsigned int uSourceFileBfrSize,
    unsigned int *puLineNumber, char *szModuleNameBfr, unsigned int uModuleNameBfrSize);
unsigned int Asura_PC_FormatFunctionInfoFromSymbolsAsText(const void *pFunctionAddr, char *szOutputBfr,
    unsigned int uOutputBfrSize, const char *szNewline, bool bIncludeModuleName);
