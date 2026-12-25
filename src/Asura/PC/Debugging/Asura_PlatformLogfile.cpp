#include "Core/Asura_Windows.h"
#include "Debugging/Asura_PlatformLogfile.h"
#include "Debugging/Asura_Logfile_Manager.h"

static bool TryAndCreateDirForLogfile(const char *szLogfilePath);

// guess: target calls _RTC_UninitUse on xLocalSystemModifiedTime in __Asura_Logfile_OverrideDir under -W4 -WX with no -wd4701 on cmdline;
// VC9 c2.dll (15.0.30729.1) emits C4701 from the same uninit-use pass as _RTC_UninitUse, so C4701 must be disabled here.
#pragma warning(disable : 4701)










































































// data: 0x01E60228
static char g_acLogfileDirStorage[MAX_PATH];
// data: 0x01E6032C
static char *g_szLogfilesDir;

// data: 0x01E60338
static Asura_Logfile_Manager g_xLogfileManagerInstance;
// match: 0x013F0A80
void *Asura_Logfile_Manager::Platform_OpenFile(const char *szPath, LOGFILE_TYPE eType)
{
    DWORD uDesiredAccess = FILE_GENERIC_WRITE;
    DWORD uShareMode = FILE_SHARE_READ | FILE_SHARE_WRITE;
    DWORD uCreationDisposition = CREATE_ALWAYS;
    DWORD uFlagsAndAttributes = FILE_ATTRIBUTE_NORMAL;














    if (eType != LOGFILE_TYPE_AUTO_XML) {

        uDesiredAccess &= ~FILE_WRITE_DATA;
        uFlagsAndAttributes |= FILE_FLAG_SEQUENTIAL_SCAN;
    }

    HANDLE xFileHandle = CreateFile(szPath, uDesiredAccess, uShareMode, NULL,
                                   uCreationDisposition, uFlagsAndAttributes, NULL);

    if (xFileHandle == ASURA_INVALID_LOGFILE_HANDLE && GetLastError() == ERROR_PATH_NOT_FOUND &&
        TryAndCreateDirForLogfile(szPath)) {

        xFileHandle = CreateFile(szPath, uDesiredAccess, uShareMode, NULL,
                                 uCreationDisposition, uFlagsAndAttributes, NULL);
    }
    return xFileHandle;
}
// match: 0x013F0BB0
bool Asura_Logfile_Manager::Platform_WriteFile(void *xFile, const void *pBuffer, unsigned int uBufferSize, unsigned int *puBytesWritten)
{
    DWORD ulBytesWritten;
    int iResult = WriteFile(xFile, pBuffer, uBufferSize, &ulBytesWritten, NULL);
    if (puBytesWritten) {

        *puBytesWritten = ulBytesWritten;
    }

    return iResult == TRUE;
}
// match: 0x013F0C90
void Asura_Logfile_Manager::Platform_CloseFile(void *xFile)
{
    CloseHandle(xFile);
}
// match: 0x013F0CF0
bool Asura_Logfile_Manager::Platform_SeekFile(void *xFile, int iDistanceFromEnd)
{
    return SetFilePointer(xFile, iDistanceFromEnd, NULL, FILE_END) != INVALID_SET_FILE_POINTER;
}


// match: 0x013F0D70
bool __Asura_Logfile_OverrideDir(const char *szDir, bool bArchiveExisting)
{
    if (bArchiveExisting) {

        const char *szLogfileBackupDir = "logfile_backups";
        HANDLE xDirHandle = CreateFile(szDir, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                                       NULL, OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS, NULL);
        if (xDirHandle != INVALID_HANDLE_VALUE) {

            FILETIME xModifiedTime;
            SYSTEMTIME xLocalSystemModifiedTime;
            bool bOK = false;


            if (GetFileTime(xDirHandle, NULL, NULL, &xModifiedTime)) {

                SYSTEMTIME xSystemModifiedTime;
                if (FileTimeToSystemTime(&xModifiedTime, &xSystemModifiedTime)) {

                    if (SystemTimeToTzSpecificLocalTime(NULL, &xSystemModifiedTime, &xLocalSystemModifiedTime)) {

                        bOK = true;
                    }
                }
            }

            CloseHandle(xDirHandle);


            if (bOK) {

                BOOL bCreatedOK = CreateDirectory(szLogfileBackupDir, NULL);
                if (!bCreatedOK && GetLastError() != ERROR_ALREADY_EXISTS) {

                    bOK = false;
                }
            }


            if (bOK) {

                char szDestPath[MAX_PATH];
                Asura_PrintfToBfr(szDestPath, "%s\\%s_%04d%02d%02d_%02d%02d%02d", sizeof(szDestPath), true,
                                  szLogfileBackupDir, szDir,
                                  xLocalSystemModifiedTime.wYear,
                                  xLocalSystemModifiedTime.wMonth,
                                  xLocalSystemModifiedTime.wDay,
                                  xLocalSystemModifiedTime.wHour,
                                  xLocalSystemModifiedTime.wMinute,
                                  xLocalSystemModifiedTime.wSecond);

                MoveFile(szDir, szDestPath);
            }

            ASURA_ASSERT(bOK, szDir);
        }
    }


    Asura_PrintfToBfr(g_acLogfileDirStorage, "%s", sizeof(g_acLogfileDirStorage), true, szDir);
    g_szLogfilesDir = g_acLogfileDirStorage;
    return true;
}
// match: 0x013F10F0
const char *__Asura_Logfile_GetDir()
{
    if (g_szLogfilesDir) {

        return g_szLogfilesDir;
    }
    return "logfiles";
}

// match: 0x013F1140
const char *__Asura_Logfile_FixupFilename(const char *szLogfilePath, char *pcBuffer, unsigned int uBufferSize)
{
    if (!g_szLogfilesDir) {

        return szLogfilePath;
    }

    const char *szDefaultDir = "logfiles\\";
    int iDefaultLen = strlen(szDefaultDir);
    if (!_strnicmp(szLogfilePath, szDefaultDir, iDefaultLen)) {

        Asura_PrintfToBfr(pcBuffer, "%s\\%s", uBufferSize, true, g_szLogfilesDir, szLogfilePath + iDefaultLen);
        return pcBuffer;
    }


    return szLogfilePath;
}





// match: 0x013F1210
void Asura_PC_Logfile_CloseAll()
{
    g_xLogfileManagerInstance.CloseAllOpenLogfiles();
}



// match: 0x013F1410
static bool Asura_LogfileClear(const char *szLogfilePath)
{
    ASURA_ASSERT(szLogfilePath, "");

    return g_xLogfileManagerInstance.Clear(szLogfilePath, Asura_Logfile_Manager::LOGFILE_TYPE_PLAIN_TEXT);
}


// match: 0x013F1260
void __Asura_LogfileOutput(const char *szLogfilePath, const char *szFormat, ...)
{
    ASURA_ASSERT(szLogfilePath, "");

    va_list xArgs;
    va_start(xArgs, szFormat);

    char szOutput[65536];
    unsigned int uOutputLength = Asura_PrintfToBfr(szOutput, szFormat, xArgs, sizeof(szOutput), true);

    va_end(xArgs);

    g_xLogfileManagerInstance.Write(szLogfilePath, szOutput, uOutputLength, Asura_Logfile_Manager::LOGFILE_TYPE_PLAIN_TEXT);
}





// match: 0x013F13C0
void __Asura_Logfile_Retail_Clear(const char *szLogfilePath)
{

    Asura_LogfileClear(szLogfilePath);
}












































































































// match: 0x013F14C0
static bool TryAndCreateDirForLogfile(const char *szLogfilePath)
{
    const char *szSlash = strrchr(szLogfilePath, '\\');
    if (szSlash) {

        char szDir[MAX_PATH];

        int iNumChars = Asura_Maths::Min(MAX_PATH - 1, szSlash - szLogfilePath);
        strncpy(szDir, szLogfilePath, iNumChars);
        szDir[iNumChars] = '\0';

        BOOL bOK = CreateDirectory(szDir, NULL);
        if (bOK) {

            return true;
        }
    }

    return false;
}
// match: 0x013F1640
void __Asura_OutputToDebugger(const char *szFormat, ...)
{
    va_list xArgs;
    va_start(xArgs, szFormat);

    char szOutput[65536];
    unsigned int uNumChars = Asura_PrintfToBfr(szOutput, szFormat, xArgs, sizeof(szOutput), true);

    va_end(xArgs);

    if (uNumChars) {

        OutputDebugString(szOutput);
        __Asura_Logfile_Retail_PreFormatted("logfiles\\debugger_output.txt", szOutput, uNumChars);
    }
}
// match: 0x013F1760
bool __Asura_Logfile_CanLogYet()
{


    return Asura_Windows::GetIsCurrentWorkingDirectorySet();






}

// match: 0x013F17F0
void __Asura_Logfile_Retail_PreFormatted(const char *szLogfilePath, const char *szStr, unsigned int uLen)
{
    g_xLogfileManagerInstance.Write(szLogfilePath, szStr, uLen, Asura_Logfile_Manager::LOGFILE_TYPE_PLAIN_TEXT);
}
