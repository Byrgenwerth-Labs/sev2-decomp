#include "FileAccess/Asura_FileAccess.h"
#include "Debugging/Asura_LogFile.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Network/Steamworks/Asura_PC_SteamworksDLC.h"
#include "Network/Asura_DLC_System.h"
#include <process.h>
#include <ctype.h>







struct OpenFileInfo {
    union {
        struct {
            unsigned int bAsynchronous : 1;
            unsigned int bFinishedLoading : 1;
            unsigned int bErrorLoading : 1;
            unsigned int bAbort : 1;
            unsigned int bSyncedViaPerforce : 1;
        };
        unsigned int uAsyncFlags;
    };
    HANDLE hFile;
    HANDLE hFileMapping;
    void *pvData;
    unsigned int uPos;
    unsigned int uSize;
    unsigned int uFileMappingStart;
    unsigned int uFileMappingEnd;
};






// data: 0x019BD9A0
static const unsigned int g_uMAX_FILE_MAPPING_SIZE = 32 * 1024 * 1024;



// data: 0x01E60D50
static OpenFileInfo g_axOpenFiles[12];



// data: 0x01E60ED0
static char g_szAsuraFilesDir[MAX_PATH];
// data: 0x01E60D48
static int g_iAsuraFilesDirLength;
// data: 0x01E60FD4
static bool g_bAsuraFilesDirSetExternally;
// data: 0x01E60FD5
bool Asura_FileAccess::s_bNetworkDirectoryInitialised;




static void AsyncronousFileThread(void *pData);



























































// match: 0x013F2310
void Asura_FileAccess::Platform_Initialise()
{
    for (unsigned int u = 0; u < 12; ++u) {

        g_axOpenFiles[u].hFile = INVALID_HANDLE_VALUE;
    }
}
// match: 0x013F2380
void Asura_FileAccess::Platform_Shutdown()
{
    for (unsigned int u = 0; u < 12; ++u) {


        ASURA_ASSERTF(INVALID_HANDLE_VALUE == g_axOpenFiles[u].hFile, "File with handle %u ('%s') wasn't closed.", u, GetFilename(u));
    }
}
// match: 0x013F2480
bool Asura_FileAccess::Platform_DiscExists()
{
    return true;
}
// match: 0x013F24B0
bool Asura_FileAccess::Platform_FileExists(const char *szFilename)
{
    const char *szRealFilename = szFilename;

    char szDLCFilename[MAX_PATH];


    if (Asura_PC_Steamworks::IsInUse()) {


        Asura_PC_SteamworksDLC::GetPathToFile(szFilename, szDLCFilename, sizeof(szDLCFilename));
        szRealFilename = szDLCFilename;
    }



    WIN32_FILE_ATTRIBUTE_DATA xFileInfo;
    return GetFileAttributesEx(szRealFilename, GetFileExInfoStandard, &xFileInfo) != 0;
}
// match: 0x013F25D0
// stop: relocation CRC: ucIgnore scopes 10 and 20, ours 9 and 19 (+1 before line 194); 11/11 lines exact, both ifs braced, no S_BLOCK32 or raw log call; note sibling Platform_Open shares the identical Steamworks preamble and matched only via one-line { return false; } on L237
unsigned int Asura_FileAccess::Platform_GetFileSize(const char *szFilename) {
    const char *szRealFilename = szFilename;

    char szDLCFilename[MAX_PATH];


    if (Asura_PC_Steamworks::IsInUse()) {


        Asura_PC_SteamworksDLC::GetPathToFile(szFilename, szDLCFilename, sizeof(szDLCFilename));
        szRealFilename = szDLCFilename;
    }




    WIN32_FILE_ATTRIBUTE_DATA xFileInfo;
    if (!GetFileAttributesEx(szRealFilename, GetFileExInfoStandard, &xFileInfo)) {










        ASURA_ASSERTF(false, "Could not get size of file %s", szFilename);

        return 0;
    }
    ASURA_ASSERT(0 == xFileInfo.nFileSizeHigh, "File is larger than 2Gb");
    return xFileInfo.nFileSizeLow;
}
// match: 0x013F27E0
unsigned int Asura_FileAccess::Platform_GetFileSize(const int iFileHandle)
{
    if (iFileHandle < 0 || iFileHandle >= 12) {

        ASURA_ASSERTF(false, "Invalid handle (%d) passed to Asura_FileAccess::Platform_GetFileSize().", iFileHandle);
        return 0;
    }

    return ::GetFileSize(g_axOpenFiles[iFileHandle].hFile, NULL);
}
// match: 0x013F28E0
bool Asura_FileAccess::Platform_Open(int iHandle, const char *szFilename)
{
    const char *szRealFilename = szFilename;

    char szDLCFilename[MAX_PATH];


    if (Asura_PC_Steamworks::IsInUse()) {


        Asura_PC_SteamworksDLC::GetPathToFile(szFilename, szDLCFilename, sizeof(szDLCFilename));
        szRealFilename = szDLCFilename;
    }









    HANDLE hFile = CreateFile(szRealFilename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);

    if (hFile == INVALID_HANDLE_VALUE) { return false; }

    DWORD uFileSize = ::GetFileSize(hFile, NULL);
    if (uFileSize == INVALID_FILE_SIZE) {

        CloseHandle(hFile);
        return false;
    }

    HANDLE hFileMapping = CreateFileMapping(hFile, NULL, PAGE_READONLY, 0, 0, NULL);
    if (hFileMapping == INVALID_HANDLE_VALUE) {

        ASURA_ASSERT(0, "CreateFileMapping() failed");
        CloseHandle(hFile);
        return false;
    }

    unsigned int uMappingSize = Asura_Maths::Min<unsigned int>(uFileSize, g_uMAX_FILE_MAPPING_SIZE);
    void *pvFileData = MapViewOfFile(hFileMapping, FILE_MAP_READ, 0, 0, uMappingSize);


    if (!pvFileData) {


        ASURA_ASSERT(uMappingSize == 0, "MapViewOfFile() failed");
        CloseHandle(hFileMapping);
        CloseHandle(hFile);
        return false;
    }

    g_axOpenFiles[iHandle].uAsyncFlags = 0;
    g_axOpenFiles[iHandle].hFile = hFile;
    g_axOpenFiles[iHandle].hFileMapping = hFileMapping;
    g_axOpenFiles[iHandle].pvData = pvFileData;
    g_axOpenFiles[iHandle].uPos = 0;
    g_axOpenFiles[iHandle].uFileMappingStart = 0;
    g_axOpenFiles[iHandle].uFileMappingEnd = uMappingSize;
    g_axOpenFiles[iHandle].uSize = uFileSize;














    return true;
}

// match: 0x013F2CE0
bool Asura_FileAccess::Platform_LoadAsynchronous(int iHandle, const char *szFilename)
{
    const char *szRealFilename = szFilename;

    char szDLCFilename[MAX_PATH];


    if (Asura_PC_Steamworks::IsInUse()) {


        Asura_PC_SteamworksDLC::GetPathToFile(szFilename, szDLCFilename, sizeof(szDLCFilename));
        szRealFilename = szDLCFilename;
    }









    HANDLE hFile = CreateFile(szRealFilename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_SEQUENTIAL_SCAN, NULL);

    if (hFile == INVALID_HANDLE_VALUE) { return false; }

    DWORD uFileSize = ::GetFileSize(hFile, NULL);
    if (uFileSize == INVALID_FILE_SIZE) {

        CloseHandle(hFile);
        return false;
    }


    void *pvFileData = Asura_Allocate(uFileSize, __FILE__, __LINE__, 0);
    if (!pvFileData) {

        CloseHandle(hFile);
        return false;
    }

    g_axOpenFiles[iHandle].uAsyncFlags = 0;
    g_axOpenFiles[iHandle].bAsynchronous = true;
    g_axOpenFiles[iHandle].hFile = hFile;
    g_axOpenFiles[iHandle].pvData = pvFileData;
    g_axOpenFiles[iHandle].uPos = 0;
    g_axOpenFiles[iHandle].uSize = uFileSize;


    _beginthread(AsyncronousFileThread, 0, &g_axOpenFiles[iHandle]);

    return true;

}

// match: 0x013F2F80
static void AsyncronousFileThread(void *pData)
{
    OpenFileInfo *pxOpenFile = static_cast<OpenFileInfo *>(pData);

    char *pcBuffer = static_cast<char *>(pxOpenFile->pvData);
    unsigned int uBytesLeft = pxOpenFile->uSize;

    while (!pxOpenFile->bAbort && uBytesLeft) {



        unsigned int uBytesToRead = uBytesLeft;
        if (uBytesToRead > 4096) uBytesToRead = 4096;

        DWORD uBytesRead = 0;
        ReadFile(pxOpenFile->hFile, pcBuffer, uBytesToRead, &uBytesRead, NULL);

        if (uBytesRead != uBytesToRead) {

            pxOpenFile->bErrorLoading = true;
            break;

        } else {

            uBytesLeft -= uBytesToRead;
            pcBuffer += uBytesToRead;
        }
    }

    pxOpenFile->bAbort = false;
    pxOpenFile->bFinishedLoading = uBytesLeft == 0;
}

// match: 0x013F3100
ASURA_ASYNCLOADING_STATUS Asura_FileAccess::Platform_GetAsynchronousLoadingStatus(int iFileHandle)
{
    OpenFileInfo &xOpenFile = g_axOpenFiles[iFileHandle];
    ASURA_ASSERT(INVALID_HANDLE_VALUE != xOpenFile.hFile, "No file open with specified handle.");
    ASURA_ASSERT(xOpenFile.bAsynchronous, "This file isn't being loadad asyncronously");

    if (xOpenFile.bErrorLoading) return ASURA_ASYNCLOADING_STATUS_ERROR;
    if (xOpenFile.bFinishedLoading) return ASURA_ASYNCLOADING_STATUS_FINISHEDLOADING;

    return ASURA_ASYNCLOADING_STATUS_LOADING;
}

// match: 0x013F3250
bool Asura_FileAccess::Platform_Close(int iFileHandle)
{
    OpenFileInfo &xOpenFile = g_axOpenFiles[iFileHandle];













    ASURA_ASSERTF(INVALID_HANDLE_VALUE != xOpenFile.hFile, "No file open with specified handle %d. Last file name associated with that handle was %s", iFileHandle, HandleList->IsValidHandle(iFileHandle) ? GetFilename(iFileHandle) : "UNKNOWN");

    if (xOpenFile.bAsynchronous) {
        // NOTE: the original waits while the abort flag is clear.
        xOpenFile.bAbort = true;
        while (!xOpenFile.bAbort) Sleep(10);

        Asura_Deallocate(xOpenFile.pvData, __FILE__, __LINE__);
        int iClosedOK = CloseHandle(xOpenFile.hFile);

        xOpenFile.pvData = NULL;
        xOpenFile.hFile = INVALID_HANDLE_VALUE;

        return iClosedOK != 0;

    } else {

        int iUnmappedOK = UnmapViewOfFile(xOpenFile.pvData);
        int iClosedOK = CloseHandle(xOpenFile.hFileMapping);
        iClosedOK &= CloseHandle(xOpenFile.hFile);

        xOpenFile.pvData = NULL;
        xOpenFile.hFile = INVALID_HANDLE_VALUE;
        xOpenFile.hFileMapping = INVALID_HANDLE_VALUE;

        return iUnmappedOK && iClosedOK;
    }
}












// match: 0x013F34F0
bool Asura_FileAccess::Platform_SeekFile(int iFileHandle, unsigned int uPosition)
{
    if (uPosition < g_axOpenFiles[iFileHandle].uSize) {

        g_axOpenFiles[iFileHandle].uPos = uPosition;
        return true;
    }

    return false;
}
// match: 0x013F3550
bool Asura_FileAccess::Platform_ReadData(int iFileHandle, void *pvDest, unsigned int uNumBytes)
{
    OpenFileInfo &xOpenFile = g_axOpenFiles[iFileHandle];
    ASURA_ASSERT(INVALID_HANDLE_VALUE != xOpenFile.hFile, "No file open with specified handle.");

    if (xOpenFile.bAsynchronous) {


        if (!xOpenFile.bFinishedLoading) {

            ASURA_ASSERT(0, "Asyncronous loading hasn't finished yet");
            return false;
        }
    }


    if (!xOpenFile.pvData) return false;


    if (xOpenFile.uPos + uNumBytes <= xOpenFile.uSize) {

        if (!xOpenFile.bAsynchronous) {

            unsigned char *pucDest = static_cast<unsigned char *>(pvDest);
            while (uNumBytes) {


                if (xOpenFile.uPos < xOpenFile.uFileMappingStart || xOpenFile.uPos >= xOpenFile.uFileMappingEnd) {




                    int iUnmappedOkay = UnmapViewOfFile(xOpenFile.pvData);

                    ASURA_ASSERT(iUnmappedOkay, "Error unmapping file");



                    xOpenFile.uFileMappingStart = (xOpenFile.uPos / g_uMAX_FILE_MAPPING_SIZE) * g_uMAX_FILE_MAPPING_SIZE;
                    unsigned int uMappingSize = Asura_Maths::Min(xOpenFile.uSize - xOpenFile.uFileMappingStart, g_uMAX_FILE_MAPPING_SIZE);

                    xOpenFile.uFileMappingEnd = xOpenFile.uFileMappingStart + uMappingSize;

                    xOpenFile.pvData = MapViewOfFile(xOpenFile.hFileMapping, FILE_MAP_READ, 0, xOpenFile.uFileMappingStart, uMappingSize);

                    if (!xOpenFile.pvData) {


                        ASURA_ASSERTF(0, "Error mapping view of file. Further attempts to read this file will fail.\nFile %s\nFile mapping start %u", GetFilename(iFileHandle), xOpenFile.uFileMappingStart);
                        return false;
                    }
                }


                unsigned int uBytesToRead = Asura_Maths::Min(uNumBytes, xOpenFile.uFileMappingEnd - xOpenFile.uPos);
                memcpy(pucDest, static_cast<unsigned char *>(xOpenFile.pvData) + (xOpenFile.uPos - xOpenFile.uFileMappingStart), uBytesToRead);

                xOpenFile.uPos += uBytesToRead;
                pucDest += uBytesToRead;
                uNumBytes -= uBytesToRead;
            }
            return true;


        } else {

            memcpy(pvDest, static_cast<unsigned char *>(xOpenFile.pvData) + xOpenFile.uPos, uNumBytes);
            xOpenFile.uPos += uNumBytes;
            return true;
        }

    } else {



        ASURA_OUTPUT_TO_DEBUGGER("WARNING: Reading beyond end of file %s. Position %u; file size %u; attempting to read %u.\n", GetFilename(iFileHandle), xOpenFile.uPos, xOpenFile.uSize, uNumBytes);
        return false;
    }
}
// match: 0x013F39C0
bool Asura_FileAccess::Platform_SkipUncompressedData(int iFileHandle, unsigned int uNumBytes)
{
    g_axOpenFiles[iFileHandle].uPos += uNumBytes;

    const unsigned int uPos = g_axOpenFiles[iFileHandle].uPos;
    const unsigned int uFileSize = g_axOpenFiles[iFileHandle].uSize;
    if (uPos > uFileSize) {

        ASURA_ASSERTF(false, "Can't skip past end of file uPos 0x%X bytes uFileSize 0x%X\n", uPos, uFileSize);
        return false;
    }
    return true;
}
// match: 0x013F4120
static void DetermineNetworkAndCurrentDirectory()
{
    if (!g_bAsuraFilesDirSetExternally) {

        GetCurrentDirectory(MAX_PATH, g_szAsuraFilesDir);
        g_iAsuraFilesDirLength = strlen(g_szAsuraFilesDir);
    }












































































}



































































































































































































































































































































































































































































































// match: 0x013F3AE0
void Asura_FileAccess::PlatformGetNetworkDir(const char *szDir, char *szOutputBuffer, unsigned int uOutputBufferSize, bool bWarnIfOnlyLocal)
{
    ASURA_ASSERT(szDir, "");
    ASURA_ASSERT(strlen(szDir) < uOutputBufferSize, "");
    strcpy(szOutputBuffer, szDir);
}
// match: 0x013F3C00
bool Asura_FileAccess::PlatformGetNetworkFilename(const char *szFilename, char *szOutputBuffer, unsigned int uOutputBufferSize, bool bWarnIfLocalOnly, bool *pbPerforceSuccessFlag)
{

    ASURA_ASSERT(szFilename, "");
    ASURA_ASSERT(strlen(szFilename)<uOutputBufferSize, "");
    strcpy(szOutputBuffer, szFilename);
    return true;
}
// match: 0x013F3D20
bool Asura_FileAccess::PlatformGetNetworkFilenameOrGetLocalCopy(const char *szFilename, char *szOutputBuffer, unsigned int uOutputBufferSize, bool bWarnIfLocalOnly, bool *pbPerforceSuccessFlag)
{
    return PlatformGetNetworkFilename(szFilename, szOutputBuffer, uOutputBufferSize, false, pbPerforceSuccessFlag);
}
// match: 0x013F3D80
bool Asura_FileAccess::PlatformGetLocalCopyOfFile(const char *szFilename, bool bWarnIfLocalOnly)
{

    return Platform_FileExists(szFilename);
}

// match: 0x013F3DD0
bool Asura_FileAccess::PlatformUsingNetworkFile(const char *szFilename)
{
    return false;
}


// match: 0x013F3E00
void Asura_FileAccess::PlatformSetAsuraFilesDir(const char *szPath)
{
    strncpy(g_szAsuraFilesDir, szPath, MAX_PATH);
    g_szAsuraFilesDir[MAX_PATH - 1] = '\0';

    g_iAsuraFilesDirLength = strlen(g_szAsuraFilesDir);

    g_bAsuraFilesDirSetExternally = true;
    s_bNetworkDirectoryInitialised = false;
}
// match: 0x013F3EA0
const char *Asura_FileAccess::PlatformGetAsuraFilesDir()
{
    return g_szAsuraFilesDir;
}

// match: 0x013F3EE0
const char *Asura_FileAccess::PlatformRemoveNetworkOrExecutableDir(const char *szPath) {
    if (!s_bNetworkDirectoryInitialised) {

        DetermineNetworkAndCurrentDirectory();
        s_bNetworkDirectoryInitialised = true;
    }















    Asura_String xTemp(szPath);
    xTemp.Replace("/", "\\");
    ASURA_ASSERT(!strstr(g_szAsuraFilesDir, "/" ), "not expecting '/' in executable path");
    if (!strnicmp(xTemp.GetString(), g_szAsuraFilesDir, g_iAsuraFilesDirLength)) {

        const char *szRet = szPath + g_iAsuraFilesDirLength;
        return *szRet == '\\' ? szRet + 1 : szRet;
    }



    return szPath;
}











// match: 0x013F41B0
bool Asura_FileAccess::Platform_OpenFromMemory(int iFileHandle, const void *pMem, unsigned int uSize)
{
    return false;
}

// match: 0x013F4BE0
static void FindDirectories(const char *szSearchString, Asura_List<Asura_String> &xOutputList)
{
    ASURA_ASSERT(szSearchString && *szSearchString, "");

    Asura_List_ReverseIt<Asura_String> xIt(&xOutputList);

    char szBuffer[MAX_PATH];
    WIN32_FIND_DATA xFindData;


    const int iInitialNumEntries = xOutputList.GetNumEntries();
    for (int iDir = 0; iDir < xOutputList.GetNumEntries() - iInitialNumEntries + 1; ++iDir) {

        char *szFilenameStart;

        {


            if (iDir) {

                if (iDir == 1 && iInitialNumEntries == 0) {





                    xIt.Restart();

                } else {

                    xIt.Next();
                }

                const Asura_String &xNext = *xIt.GetCurrent();
                strcpy(szBuffer, xNext.GetString());
                strcpy(szBuffer + xNext.GetLength(), "/*.*");


            } else {

                strcpy(szBuffer, szSearchString);
            }

            char *szSlash = strrchr(szBuffer, '/');
            szFilenameStart = szSlash ? szSlash + 1 : szBuffer;
        }

        HANDLE hFindFile = FindFirstFile(szBuffer, &xFindData);
        if (hFindFile != INVALID_HANDLE_VALUE) {

            do {

                if (xFindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {



                    if (xFindData.cFileName[0] == '.') {

                        if (!xFindData.cFileName[1] || (xFindData.cFileName[1] == '.' && !xFindData.cFileName[2])) {

                            continue;
                        }
                    }

                    strcpy(szFilenameStart, xFindData.cFileName);
                    xOutputList.AddToList(new Asura_String(szBuffer), true);
                }

            } while (FindNextFile(hFindFile, &xFindData));

            FindClose(hFindFile);
        }
    }
}

// match: 0x013F41E0
void Asura_FileAccess::Platform_FindFiles(const char *szDirectory, const char *szExtension, void (__cdecl *pfnCallback)(const char *), bool bRecursive, const bool bDLCOnly) {











    {
        bool bSlash = Asura_StringUtil::EndsWith(szDirectory, "\\", false);
        bSlash = bSlash || Asura_StringUtil::EndsWith(szDirectory, "/", false);

        const bool bDot = *szExtension == '.';


        ASURA_ASSERTF(bSlash, "\"%s\" must end with a slash.", szDirectory);
        ASURA_ASSERTF(bDot, "\"%s\" must start with a dot.", szExtension);
    }

    Asura_String xPathPlusWildcard(szDirectory);
    xPathPlusWildcard += "*";
    xPathPlusWildcard += szExtension;


    xPathPlusWildcard.ReplaceAllChars('\\', '/');

    Asura_String xTempString;



    char *szFullPathPlusWildcard = xPathPlusWildcard.GetString();

    Asura_List<Asura_String> xDirList;

    const char *szWildcard = NULL;
    const char *szSlash = NULL;


    {
        for (unsigned int uIter = 0; uIter <= Asura_PC_SteamworksDLC::GetNumContentAppIDs(); ++uIter) {

            if (uIter) {



                if (!Asura_PC_Steamworks::IsInUse()) {

                    break;
                }

                const int iAppID = Asura_PC_SteamworksDLC::GetContentAppID(uIter - 1);

                if (!Asura_PC_SteamworksDLC::UserOwnsContent(iAppID)) {

                    continue;
                }


                char szContentDir[MAX_PATH];
                if (!Asura_PC_SteamworksDLC::GetContentDirectory(iAppID, szContentDir, MAX_PATH)) {

                    continue;
                }

                xTempString = Asura_String(szContentDir) + xPathPlusWildcard;
                szFullPathPlusWildcard = xTempString.GetString();

            } else if (bDLCOnly) {


                continue;
            }


            szSlash = strrchr(szFullPathPlusWildcard, '/');

            char szTempBuffer[MAX_PATH];

            if (szSlash && szSlash > szFullPathPlusWildcard) {

                const int iLen = szSlash - szFullPathPlusWildcard;
                strncpy(szTempBuffer, szFullPathPlusWildcard, iLen);
                szTempBuffer[iLen] = '\0';
                xDirList.AddToList(new Asura_String(szTempBuffer), true);

            } else {

                xDirList.AddToList(new Asura_String(szFullPathPlusWildcard), true);
            }

            if (bRecursive) {

                const Asura_String &xRoot = *xDirList.GetHeadObject();
                strcpy(szTempBuffer, xRoot.GetString());
                strcpy(szTempBuffer + xRoot.GetLength(), "/*.*");
                FindDirectories(szTempBuffer, xDirList);
            }


        }



        if (szSlash && szSlash[1]) {

            szWildcard = szSlash + 1;

        } else {

            szWildcard = szFullPathPlusWildcard;
        }
    }
    char szBuffer[MAX_PATH];




    for (Asura_List_It<Asura_String> xIt(&xDirList); !xIt.Done(); xIt.Next()) {

        char *szFilenameStart;


        {

            const Asura_String &xNext = *xIt.GetCurrent();
            const int iLen = xNext.GetLength();

            strcpy(szBuffer, xNext.GetString());
            szBuffer[iLen] = '/';
            strcpy(szBuffer + iLen + 1, szWildcard);

            szFilenameStart = szBuffer + iLen + 1;
        }

        WIN32_FIND_DATA xFindData;
        HANDLE hFindFile = FindFirstFile(szBuffer, &xFindData);
        if (hFindFile != INVALID_HANDLE_VALUE) {

            do {

                if (!(xFindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {







                    if (Asura_StringUtil::CompareAgainstWildcardString(xFindData.cFileName, szWildcard, true)) {

                        strcpy(szFilenameStart, xFindData.cFileName);






                        if (szBuffer[0] == 'D' && szBuffer[1] == 'L' && szBuffer[2] == 'C' && szBuffer[3] == '/') {

                            if (!Asura_PC_Steamworks::IsInUse()) {

                                continue;
                            }


                            const char *szWithoutDLCPrefix = szBuffer + 10;

                            if (!Asura_DLC_System::IsDownloadedFile(szWithoutDLCPrefix)) {

                                continue;

                            } else {

                                pfnCallback(szWithoutDLCPrefix);
                            }

                        } else {



                            pfnCallback(szBuffer);
                        }
                    }
                }

            } while (FindNextFile(hFindFile, &xFindData));

            FindClose(hFindFile);
        }
    }

    for (Asura_List_It<Asura_String> xIt(&xDirList); !xIt.Done(); xIt.Next()) {

        delete xIt.GetCurrent();
    }
}








// match: 0x013F4FF0
void Asura_FileAccess::Platform_ForceDirtyDiscError()
{

}
// match: 0x013F5260
static bool StripBeyondLastSlash(char *szPath)
{
    char *szLastSlash = strrchr(szPath, '\\');
    if (!szLastSlash) {

        szLastSlash = strrchr(szPath, '/');
    }

    if (szLastSlash && szLastSlash > szPath) {

        *szLastSlash = '\0';
        return true;
    }
    return false;
}
// match: 0x013F5020
bool Asura_FileAccess::Platform_SetWorkingDirectory()
{
    char szExeDir[MAX_PATH];

    const char *szFullCmdLine = Asura_StringUtil::StripWhitespace(GetCommandLine(), Asura_StringUtil::STRIP_LEADING, NULL);
    const char *szPathEnd;

    if (*szFullCmdLine == '"') {


        ++szFullCmdLine;
        szPathEnd = strchr(szFullCmdLine, '"');

    } else {



        for (szPathEnd = szFullCmdLine; *szPathEnd; ++szPathEnd) {

            if (isspace(*szPathEnd)) break;
        }
    }

    if (szPathEnd) {
        if (szPathEnd > szFullCmdLine) {
            unsigned int uLen = szPathEnd - szFullCmdLine;
            strncpy(szExeDir, szFullCmdLine, uLen);
            szExeDir[uLen] = '\0';


            if (!StripBeyondLastSlash(szExeDir)) {

                return false;
            }


            StripBeyondLastSlash(szExeDir);
















            SetCurrentDirectory(szExeDir);
        }
    }







    return true;
}
