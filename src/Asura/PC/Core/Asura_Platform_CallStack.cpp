#include "Core/Asura_CallStack.h"
#include "Core/Asura_Windows.h"
#include "Core/Asura_Platform_MultithreadTypes.h"
#include <dbghelp.h>















































// match: 0x013EAE20
void *Asura_CallStack::Platform_CreateStackDump(unsigned int uLevelsToSkip)
{
    void *pDumpBuffer = NULL;

    HMODULE hKernel32DLL = LoadLibraryA("Kernel32.dll");
    if (hKernel32DLL) {
        typedef USHORT (WINAPI *CaptureStackBackTraceFunction)(ULONG, ULONG, void **, ULONG *);

        // RULE-EXCEPTION: R4, GetProcAddress returns FARPROC for the stdcall capture function.
        CaptureStackBackTraceFunction pfnCaptureStackBackTrace = reinterpret_cast<CaptureStackBackTraceFunction>(GetProcAddress(hKernel32DLL, "RtlCaptureStackBackTrace"));
        if (pfnCaptureStackBackTrace) {

            pDumpBuffer = HeapAlloc(GetProcessHeap(), 0, sizeof(Asura_StackDumpPointers));
            if (pDumpBuffer) {

                Asura_StackDumpPointers *pxDump = static_cast<Asura_StackDumpPointers *>(pDumpBuffer);
                pxDump->m_uStackDepth = pfnCaptureStackBackTrace(uLevelsToSkip, Asura_StackDumpPointers::MAX_LEVELS_TO_PROCESS, pxDump->m_apStack, NULL);
            }
        }

        FreeLibrary(hKernel32DLL);
    }

    return pDumpBuffer;
}

// match: 0x013EAF50
void Asura_CallStack::Platform_GetHumanReadableStackDump(const void *pRawStackDump, char *szOutputBfr, unsigned int uOutputBfrSize, bool bIncludeModuleName)
{
    ASURA_ASSERT(szOutputBfr && uOutputBfrSize, "");

    const Asura_StackDumpPointers *pxData = static_cast<const Asura_StackDumpPointers *>(pRawStackDump);

    const void *const *ppStackAddrs = pxData->m_apStack;
    const unsigned int uNumStackAddresses = pxData->m_uStackDepth;

    if (!uNumStackAddresses) {

        *szOutputBfr++ = '\0';
        return;
    }

    unsigned int uRemainingOutputBfrChars = uOutputBfrSize;
    for (unsigned int u = 0; u < uNumStackAddresses; ++u) {

        const void *pNextAddr = *ppStackAddrs;
        ++ppStackAddrs;

        unsigned int uCharsOutput = Asura_PC_FormatFunctionInfoFromSymbolsAsText(
            pNextAddr, szOutputBfr, uRemainingOutputBfrChars, "\n", bIncludeModuleName);

        ASURA_ASSERT(uCharsOutput < uRemainingOutputBfrChars, "");
        szOutputBfr += uCharsOutput;
        uRemainingOutputBfrChars -= uCharsOutput;
    }


    const char *szThreadName = Asura_PC_GetCurrentThreadName();
    if (szThreadName) {

        Asura_PrintfToBfr(szOutputBfr, "\nThread:\n%s\n", uRemainingOutputBfrChars, true, szThreadName);
    }

}



















































































// match: 0x013EB150
void Asura_CallStack::Platform_DeallocStackDump(void *pStackDump)
{
    HeapFree(GetProcessHeap(), 0, pStackDump);
}






// match: 0x013EB1C0
void Asura_PC_GetFunctionInfoFromSymbols(const void *pFunctionAddr, char *szFunctionNameBfr,
    unsigned int uFunctionNameBfrSize, char *szSourceFileBfr, unsigned int uSourceFileBfrSize,
    unsigned int *puLineNumber, char *szModuleNameBfr, unsigned int uModuleNameBfrSize)
{
    HANDLE xCurProcess = GetCurrentProcess();

    Asura_Windows::InitialiseSymbols(xCurProcess);
    // RULE-EXCEPTION: R4, DbgHelp takes a 64-bit address and VC9 sign-extends the pointer.
    DWORD64 uFunctionAddr = reinterpret_cast<DWORD64>(pFunctionAddr);


    if (szFunctionNameBfr) {
        DWORD64 auSymInfoBfr[(sizeof(SYMBOL_INFO) + MAX_SYM_NAME) / sizeof(DWORD64)];
        // RULE-EXCEPTION: R4, DbgHelp uses a variable-length SYMBOL_INFO in aligned storage.
        SYMBOL_INFO *pxSymInfo = reinterpret_cast<SYMBOL_INFO *>(auSymInfoBfr);
        pxSymInfo->SizeOfStruct = sizeof(SYMBOL_INFO);
        pxSymInfo->MaxNameLen = MAX_SYM_NAME;

        bool bGotName = false;
        DWORD64 uDisplacementSymbol;

        if (SymFromAddr(xCurProcess, uFunctionAddr, &uDisplacementSymbol, pxSymInfo)) {

            unsigned int uUndecorateFlags = UNDNAME_NO_MS_KEYWORDS
                | UNDNAME_NO_THISTYPE
                | UNDNAME_NO_ACCESS_SPECIFIERS
                | UNDNAME_NO_MEMBER_TYPE
                | UNDNAME_NO_SPECIAL_SYMS;

            if (UnDecorateSymbolName(pxSymInfo->Name, szFunctionNameBfr, uFunctionNameBfrSize, uUndecorateFlags)) {

                bGotName = true;
            }
        }

        if (!bGotName) {

            *szFunctionNameBfr = '\0';
        }
    }

    if (szSourceFileBfr || puLineNumber) {

        IMAGEHLP_LINE64 xLineInfo;
        xLineInfo.SizeOfStruct = sizeof(xLineInfo);
        DWORD uDisplacementLine;

        if (SymGetLineFromAddr64(xCurProcess, uFunctionAddr, &uDisplacementLine, &xLineInfo)) {

            if (szSourceFileBfr) {

                Asura_PrintfToBfr(szSourceFileBfr, "%s", uSourceFileBfrSize, true, xLineInfo.FileName);
                Asura_StringUtil::StripPath(szSourceFileBfr);
            }

            if (puLineNumber) {

                *puLineNumber = xLineInfo.LineNumber;
            }

        } else {

            if (szSourceFileBfr) {

                *szSourceFileBfr = '\0';
            }

            if (puLineNumber) {

                *puLineNumber = 0;
            }
        }
    }

    if (szModuleNameBfr) {

        IMAGEHLP_MODULE64 xModuleInfo;
        xModuleInfo.SizeOfStruct = sizeof(xModuleInfo);

        if (SymGetModuleInfo64(xCurProcess, uFunctionAddr, &xModuleInfo)) {

            Asura_PrintfToBfr(szModuleNameBfr, "%s", uModuleNameBfrSize, true, xModuleInfo.ImageName);
            Asura_StringUtil::StripPath(szModuleNameBfr);

        } else {

            *szModuleNameBfr = '\0';
        }
    }
}

// match: 0x013EB550
unsigned int Asura_PC_FormatFunctionInfoFromSymbolsAsText(const void *pFunctionAddr, char *szOutputBfr,
    unsigned int uOutputBfrSize, const char *szNewline, bool bIncludeModuleName)
{
    char szSymbolName[MAX_SYM_NAME];
    char szSourceFile[MAX_PATH];
    char szModuleName[MAX_PATH];
    unsigned int uSourceLineNumber;

    Asura_PC_GetFunctionInfoFromSymbols(pFunctionAddr,
        szSymbolName, sizeof(szSymbolName),
        szSourceFile, sizeof(szSourceFile),
        &uSourceLineNumber,
        szModuleName, sizeof(szModuleName));

    if (!szSymbolName[0]) {

        Asura_StringUtil::Copy(szSymbolName, "<unknown fn>", sizeof(szSymbolName));
    }

    if (szSourceFile[0] && uSourceLineNumber) {

        if (bIncludeModuleName) {

            return Asura_PrintfToBfr(szOutputBfr, "0x%08p: %s (%s: %s @ %u)%s",
                uOutputBfrSize, true, pFunctionAddr, szSymbolName, szModuleName,
                szSourceFile, uSourceLineNumber, szNewline ? szNewline : "");

        } else {

            return Asura_PrintfToBfr(szOutputBfr, "%s (%s @ %u)%s",
                uOutputBfrSize, true, szSymbolName, szSourceFile,
                uSourceLineNumber, szNewline ? szNewline : "");
        }

    } else {


        return Asura_PrintfToBfr(szOutputBfr, "0x%08p: %s (%s)%s",
            uOutputBfrSize, true, pFunctionAddr, szSymbolName, szModuleName,
            szNewline ? szNewline : "");
    }
}
