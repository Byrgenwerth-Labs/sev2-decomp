#include "Core/Asura_CommandLine.h"
#include "Core/Asura_String.h"
#include "Core/Asura_StringBuffer.h"
#include "Core/Asura_Hash.h"
#include "Core/Asura_Time_System.h"
#include "Collections/Deprecated/Asura_HeapArray.h"
#include "Debugging/Asura_Logfile.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"

// data: 0x01A2CA58
static const char *szCMD_LINE_LOGFILE = "logfiles\\cmdline.txt";

// data: 0x01A452F8
char **Asura_CommandLine::s_aszTokens = NULL;
// data: 0x01A452FC
unsigned int Asura_CommandLine::s_uNumTokens = 0;
// data: 0x01A2CA5C
bool Asura_CommandLine::s_bLastWasNewLine = true;
// data: 0x01A45300
bool Asura_CommandLine::s_bInitialLoggingDone = false;
// data: 0x01A450F8
unsigned int Asura_CommandLine::s_auTestedOptions[128];
// data: 0x01A45304
unsigned int Asura_CommandLine::s_uNumTestedOptions = 0;
// data: 0x01A45301
bool Asura_CommandLine::s_bDontLog = false;














// match: 0x00C8E340
// Asura_CommandLine::Initialise
bool Asura_CommandLine::Initialise(const char *szCommandLine, bool (__cdecl *pfnError)())
{

    if (s_aszTokens != NULL || s_uNumTokens > 0) {
        ASURA_ASSERT(false, "Attempting to run Asura_CommandLine::Initialise() when it has already been initialised");
        return true;
    }

    bool bSeriousError = false;
    const char *pcCursor = szCommandLine;
    unsigned int uNumTokens = 1;
    bool bInToken = true;
    bool bInString = false;

    while (*pcCursor == ' ') {
        pcCursor++;
    }

    if (*pcCursor == '\0')
        return true;

    while (*pcCursor != '\0') {
        if (*pcCursor == '"' && !bInString) {
            bInString = true;
            if (!bInToken) {
                bInToken = true;
                uNumTokens++;
            }
        } else if (*pcCursor == '"' && bInString) {
            bInString = false;
        }

        if (!bInString && !isspace(*pcCursor) && !bInToken) {
            bInToken = true;
            uNumTokens++;
        } else if (!bInString && isspace(*pcCursor) && bInToken) {
            bInToken = false;
        }

        pcCursor++;
    }


















    s_uNumTokens = uNumTokens;
    s_aszTokens = new char *[s_uNumTokens];
    for (unsigned int u = 0; u < s_uNumTokens; ++u) {
        s_aszTokens[u] = NULL;
    }

    unsigned int uNextToken = 0;
    pcCursor = szCommandLine;
    bInToken = true;
    bInString = false;
    unsigned int uTokenLen = 0;

    while (isspace(*pcCursor)) {
        pcCursor++;
    }

    while (*pcCursor != '\0') {
        if (*pcCursor == '"' && !bInString) {
            bInString = true;
            if (!bInToken) {
                bInToken = true;
                uTokenLen = 0;
            }
        } else if (*pcCursor == '"' && bInString) {
            bInString = false;
        }

        if (!bInString && !isspace(*pcCursor) && !bInToken) {
            bInToken = true;
            uTokenLen = 0;
        } else if (!bInString && isspace(*pcCursor) && bInToken) {





















            if (*(pcCursor - uTokenLen) == '"' && *(pcCursor - 1) == '"') {
                s_aszTokens[uNextToken] = new char[uTokenLen - 1];
                Asura_PrintfToBfr(s_aszTokens[uNextToken], "%s", uTokenLen - 1, true, pcCursor - uTokenLen + 1);
            } else {



                s_aszTokens[uNextToken] = new char[uTokenLen + 1];
                Asura_PrintfToBfr(s_aszTokens[uNextToken], "%s", uTokenLen + 1, true, pcCursor - uTokenLen);
            }
            uNextToken++;
            bInToken = false;
        }

        if (bInToken) {
            uTokenLen++;
        }
        pcCursor++;
    }

    if (bInString) {
        bSeriousError = true;
    }










    if (bInToken) {
        if (*(pcCursor - uTokenLen) == '"' && *(pcCursor - 1) == '"') {
            s_aszTokens[uNextToken] = new char[uTokenLen - 1];
            Asura_PrintfToBfr(s_aszTokens[uNextToken], "%s", uTokenLen - 1, true, pcCursor - uTokenLen + 1);
        } else {



            s_aszTokens[uNextToken] = new char[uTokenLen + 1];
            Asura_PrintfToBfr(s_aszTokens[uNextToken], "%s", uTokenLen + 1, true, pcCursor - uTokenLen);
        }
    }

    unsigned int uNewNumTokens = s_uNumTokens;
    if (s_aszTokens != NULL) {
        for (unsigned int uToken = 0; uToken < s_uNumTokens; ++uToken) {
            if (Asura_PC_Steamworks::IsSteamCommandLineParam(s_aszTokens[uToken])) {
                if (uToken == s_uNumTokens - 1) {
                    LogCommandLineActivity("Expected an argument for %s", s_aszTokens[uToken]);
                    break;
                }
                if (s_aszTokens[uToken + 1][0] == '-' || s_aszTokens[uToken + 1][0] == '+') {
                    LogCommandLineActivity("Did not expect a switched parameter after %s", s_aszTokens[uToken]);
                    break;
                }
                Asura_PC_Steamworks::DealWithCommandLineParam(s_aszTokens[uToken], s_aszTokens[uToken + 1]);
                delete[] s_aszTokens[uToken];
                delete[] s_aszTokens[uToken + 1];
                s_aszTokens[uToken] = NULL;
                s_aszTokens[uToken + 1] = NULL;
                uNewNumTokens -= 2;
                uToken++;
            }
        }
    }

    if (s_uNumTokens != uNewNumTokens) {
        if (uNewNumTokens == 0) {
            delete[] s_aszTokens;
            s_aszTokens = NULL;
            s_uNumTokens = 0;
        } else {


























            char **aszNewList = new char *[uNewNumTokens];
            unsigned int uNewListPosition = 0;
            for (unsigned int uToken = 0; uToken < s_uNumTokens; ++uToken) {
                if (s_aszTokens[uToken] != NULL) {
                    aszNewList[uNewListPosition] = s_aszTokens[uToken];
                    uNewListPosition++;
                }
            }
            delete[] s_aszTokens;
            s_aszTokens = aszNewList;
            s_uNumTokens = uNewNumTokens;
        }
    }

    if (bSeriousError) {
        bool bContinue = false;
        if (pfnError != NULL) {
            bContinue = pfnError();
        } else {
            __Asura_OutputToDebugger("Error parsing commandline, and no error function specified when calling Asura_CommandLine::Initialise()");
            bContinue = false;
        }

        if (bContinue) {
            Shutdown();
        }
        return bContinue;
    }

    for (unsigned int u = 0; u < 128; ++u) {
        s_auTestedOptions[u] = 0;
    }
    s_uNumTestedOptions = 0;
    s_bDontLog = false;

    return true;
}
















// match: 0x00C8EDB0
// Asura_CommandLine::Initialise
bool Asura_CommandLine::Initialise(int iNumArgs, const char **aszArgs, bool (__cdecl *pfnError)())
{
    if (iNumArgs == 0) {
        return false;
    }

    Asura_StringBuffer<2048> xBuffer;
    for (int i = 0; i < iNumArgs; ++i) {
        xBuffer += aszArgs[i];
        if (i < iNumArgs - 1) {
            xBuffer += " ";
        }
    }







    if (xBuffer.GetLength() >= 2047) {
        ASURA_ASSERT(false, "command line too long, max length is 2047 chars");
        if (pfnError != NULL) {
            pfnError();
        }
        return false;
    } else {
        return Initialise(xBuffer.GetString(), pfnError);
    }
}




// match: 0x00C8EF90
// Asura_CommandLine::Shutdown
void Asura_CommandLine::Shutdown()
{
    if (s_aszTokens != NULL) {
        for (unsigned int u = 0; u < s_uNumTokens; ++u) {
            if (s_aszTokens[u] != NULL) {
                delete[] s_aszTokens[u];
            }
        }
        delete[] s_aszTokens;
        s_aszTokens = NULL;
        s_uNumTokens = 0;
    }
}

// match: 0x00C8F080
// Asura_CommandLine::GetBoolArgument
bool Asura_CommandLine::GetBoolArgument(const char *szOption)
{
    if (s_aszTokens == NULL) {
        return false;
    }
    bool bSuccess = GetOption(szOption, NULL, NULL);
    return bSuccess;
}

// match: 0x00C8F0F0
// stop: unsigned > 0 emits xor/cmp/sbb/neg instead of test eax,eax; seta dl (tested >0, >0u, 0<, !=0, >=1, !(==0), !(<=0))
bool Asura_CommandLine::GetIntArgument(const char *szOption, int *piArgument)
{
    if (s_aszTokens == NULL) {
        return false;
    }
    bool bSuccess = GetMultipleIntArguments(szOption, ',', piArgument, 1) > 0;
    return bSuccess;
}
// match: 0x00C8F170
// stop: unsigned > 0 emits xor/cmp/sbb/neg instead of test eax,eax; seta dl (same as GetIntArgument)
bool Asura_CommandLine::GetUintArgument(const char *szOption, unsigned int *puArgument)
{
    if (s_aszTokens == NULL) {
        return false;
    }

    int iArg = 0;
    bool bSuccess = GetMultipleIntArguments(szOption, ',', &iArg, 1) > 0;
    if (bSuccess && iArg >= 0) {
        *puArgument = static_cast<unsigned int>(iArg);
    } else if (iArg < 0) {
        LogCommandLineActivity("Could not extract u_int argument from option, its argument is negative.\n", szOption);
    }



    ASURA_ASSERTF(iArg >= 0, "Attempted to get <0 value ( %i ) as unsigned int from the commandline", iArg);
    return bSuccess;
}
// match: 0x00C8F2E0
// Asura_CommandLine::GetMultipleIntArguments
unsigned int Asura_CommandLine::GetMultipleIntArguments(const char *szOption, char cSeparator, int *piArguments, unsigned int uMaxArguments)
{
    if (s_aszTokens == NULL)
        return 0;

    unsigned int uOptionIndex = 0;
    unsigned int uArgOffset = 0;
    bool bOptionFound = GetOption(szOption, &uOptionIndex, &uArgOffset);
    if (!bOptionFound) {
        return 0;
    }

    const char *pcCursor = s_aszTokens[uOptionIndex] + uArgOffset;
    unsigned int uLenOfInt = 0;
    unsigned int uArgsLeft = uMaxArguments;

    while (true) {
        if (*pcCursor == '\0' || *pcCursor == cSeparator || isspace(*pcCursor)) {
            if (uArgsLeft > 0) {
                Asura_HeapArray<char> xInt;
                xInt.SetSize(uLenOfInt + 1);
                Asura_PrintfToBfr(&xInt[0], "%s", uLenOfInt + 1, true, pcCursor - uLenOfInt);
                int iValue;
                if (Asura_StringUtil::GetIntValue(&xInt[0], &iValue, false)) {
                    piArguments[uMaxArguments - uArgsLeft] = iValue;
                    uLenOfInt = 0;
                    uArgsLeft--;
                } else {










                    LogCommandLineActivity("Attempted to extract int value from token: '%s' using the string '%s', Asura_StringUtil::GetIntValue returned false\n", s_aszTokens[uOptionIndex], &xInt[0]);
                    ASURA_ASSERT(false, "Failed to extract value from commandline argument, see commandline log for details.");
                    break;
                }
            }
        } else {
            uLenOfInt++;
        }

        if (*pcCursor == '\0' || isspace(*pcCursor)) {
            if (uArgsLeft == 0) {
                break;
            } else {









                LogCommandLineActivity("Attempted to extract %u int arguments from token, failed to find %u arguments in token: '%s'\n", uMaxArguments, uArgsLeft, s_aszTokens[uOptionIndex]);
                ASURA_ASSERT(false, "Failed to extract int values from commandline token, not enough arguments, see commandline log for details.");
                break;
            }
        } else if (uArgsLeft == 0) {



            LogCommandLineActivity("Attempted to extract %u int arguments from token, token: '%s' contains more values than that.\n", uMaxArguments, s_aszTokens[uOptionIndex]);
            ASURA_ASSERT(false, "Failed to extract int values from commandline token, array too small, see commandline log for details.");
            break;
        }

        pcCursor++;
    }

    return uMaxArguments - uArgsLeft;
}
// match: 0x00C8F770
unsigned int Asura_CommandLine::GetStringArgument(const char *szOption, char *pcBuffer, unsigned int uBufferSize)
{
    if (s_aszTokens == NULL)
        return 0;

    unsigned int uOptionIndex = 0;
    unsigned int uArgOffset = 0;
    bool bOptionFound = GetOption(szOption, &uOptionIndex, &uArgOffset);
    if (!bOptionFound) {
        return 0;
    }

    if (uArgOffset == 0) {



        LogCommandLineActivity("Attempted to get string argument from token: '%s', could not find any arguments.\n", s_aszTokens[uOptionIndex]);
        ASURA_ASSERTF(false, "Attempted to get string argument for %s, but could not find an argument (see commandline log for details)", s_aszTokens[uOptionIndex]);
        return 0;
    }

    const char *pcCursor = s_aszTokens[uOptionIndex] + uArgOffset;
    bool bInQuotes = false;
    if (*pcCursor == '"') {
        bInQuotes = true;
        pcCursor++;
    }

    unsigned int uOffsetInBuffer = 0;
    while (*pcCursor != '\0') {
        if (bInQuotes && *pcCursor == '"') {
            break;
        }
        if (uOffsetInBuffer + 1 == uBufferSize) {
            break;
        }
        pcBuffer[uOffsetInBuffer] = *pcCursor;
        pcCursor++;
        uOffsetInBuffer++;
    }
    pcBuffer[uOffsetInBuffer] = '\0';
    return uOffsetInBuffer + 1;
}






// match: 0x00C8F9E0
// Asura_CommandLine::LogCommandLine
void Asura_CommandLine::LogCommandLine()
{
    s_bInitialLoggingDone = true;
    LogCommandLineActivity("Tokens found on the commandline:");
    for (unsigned int u = 0; u < s_uNumTokens; ++u) {
        if (s_aszTokens[u] != NULL) {
            LogCommandLineActivity("\n       %s", s_aszTokens[u]);
        }
    }
    LogCommandLineActivity("\n");
}








// match: 0x00C8FAB0
// stop: byte-identical, relocation CRC 0x96F9CAB3 vs 0xD542FB7B (ucIgnore scope / $LN label numbering)
void Asura_CommandLine::LogCommandLineActivity(const char *szFormat, ...)
{
    if (!s_bInitialLoggingDone) {
        return;
    }
    if (s_bDontLog)
        return;

    if (s_bLastWasNewLine) {
        __Asura_LogfileOutput(szCMD_LINE_LOGFILE, "%S: ", Asura_Time_System::GetCurrentTimeString(true));
    }

    char szBuffer[300];
    va_list xArgs;
    va_start(xArgs, szFormat);
    unsigned int uLen = Asura_PrintfToBfr(szBuffer, szFormat, xArgs, 300, true);
    va_end(xArgs);




    if (uLen == 299) {
        ASURA_ASSERT(false, "Commandline logfile writing buffer is too small.");
        szBuffer[uLen - 1] = '\n';
    }

    __Asura_Logfile_Retail_PreFormatted(szCMD_LINE_LOGFILE, szBuffer, uLen);
    if (szBuffer[uLen] == '\n') {
        s_bLastWasNewLine = true;
    } else {
        s_bLastWasNewLine = false;
    }
}

// match: 0x00C8FCC0
// Asura_CommandLine::GetFileToLoadToken
const char *Asura_CommandLine::GetFileToLoadToken()
{
    for (unsigned int u = 0; u < s_uNumTokens; ++u) {
        if (s_aszTokens[u] != NULL) {
            if (!IsSwitch(s_aszTokens[u][0])) {
                return s_aszTokens[u];
            }
        }
    }
    return NULL;
}

// match: 0x00C8FD80
// Asura_CommandLine::SetLoggedOption
void Asura_CommandLine::SetLoggedOption(unsigned int uOption)
{
    if (s_bDontLog) {
        return;
    }
    if (s_uNumTestedOptions < 128) {
        s_auTestedOptions[s_uNumTestedOptions] = uOption;
        s_uNumTestedOptions++;
    }
}

// match: 0x00C8FDF0
// Asura_CommandLine::GetOption
bool Asura_CommandLine::GetOption(const char *szOption, unsigned int *puOptionIndex, unsigned int *puFirstArgPos)
{
    unsigned int uOptionHashID = Asura_GetHashID(szOption);
    s_bDontLog = false;
    for (unsigned int u = 0; u < s_uNumTestedOptions && !s_bDontLog; ++u) {
        if (s_auTestedOptions[u] == uOptionHashID) {
            s_bDontLog = true;
        }
    }

    bool bIgnoreSwitch = false;
    if (!IsSwitch(szOption[0])) {
        bIgnoreSwitch = true;
    }

    for (unsigned int u = 0; u < s_uNumTokens; ++u) {
        unsigned int uOptionOffset = 0;
        unsigned int uTokenOffset = 0;
        if (bIgnoreSwitch && IsSwitch(s_aszTokens[u][0])) {
            uTokenOffset = 1;
        }

        bool bIsMatch = false;
        while (s_aszTokens[u][uTokenOffset] != '=') {
            const char cTokenChar = static_cast<char>(tolower(s_aszTokens[u][uTokenOffset]));
            const char cOptionChar = static_cast<char>(tolower(szOption[uOptionOffset]));
            if (cTokenChar == '\0' && cOptionChar == '\0') {
                bIsMatch = true;
                break;
            }
            if (cTokenChar != cOptionChar) {
                bIsMatch = false;
                break;
            } else {
                bIsMatch = true;
            }
            uOptionOffset++;
            uTokenOffset++;
        }

        if (bIsMatch) {
            if (puFirstArgPos != NULL) {
                if (s_aszTokens[u][uTokenOffset] == '=' && s_aszTokens[u][uOptionOffset + 1] != '\0') {
                    *puFirstArgPos = uTokenOffset + 1;
                }
            }
            if (puOptionIndex != NULL) {
                *puOptionIndex = u;
            }
            LogCommandLineActivity("Found option '%s'.\n", szOption);
            SetLoggedOption(uOptionHashID);
            return true;
        }
    }

    LogCommandLineActivity("Could not find option '%s'.\n", szOption);
    SetLoggedOption(uOptionHashID);
    return false;
}

// match: 0x00C900D0
// Asura_CommandLine::IsSwitch
bool Asura_CommandLine::IsSwitch(const char cCharToTest)
{
    if (cCharToTest == '-' || cCharToTest == '+' || cCharToTest == '/') {
        return true;
    }
    return false;
}
