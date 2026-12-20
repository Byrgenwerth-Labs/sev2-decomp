#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Debugging/Asura_Logfile.h"
#include <ctype.h>

// data: 0x01A2C77C
static bool dbg_bLogFailedAsuraFileLoads = true;
// data: 0x01A2C77D
static bool dbg_bPrintFailedAsuraFileLoads = true;
// data: 0x01A2C780
static const char *FILELOADING_LOGFILE = "logfiles\\loads.txt";
// data: 0x01A44D7C
static bool dbg_bLogSucessfulAsuraFileLoads = false;
// data: 0x01A44D7D
static bool dbg_bPrintSuccessfulAsuraFileLoads = false;
// data: 0x01A44D7E
static bool dbg_bCheckGuardBytesForEveryChunk = false;
// data: 0x01A44D80
static bool (__cdecl *ProjectSpecificChunkParser)(Asura_Chunk_Header *, Asura_Chunk_File_Stream &) = NULL;

// data: 0x01A2C784
int Asura_ChunkLoading_System::s_iRecursionLevel = -1;
// data: 0x01A2C788
int Asura_ChunkLoading_System::s_xLastFileHandle = -1;
// data: 0x01A44D6C
float Asura_ChunkLoading_System::s_fUncompressedFileSize = 0.0f;
// data: 0x01A44D70
void (__cdecl *Asura_ChunkLoading_System::s_pfnEndLoadCallback)(bool) = NULL;
// data: 0x01A44D74
void (__cdecl *Asura_ChunkLoading_System::s_pfnBeginLoadCallback)(const char *) = NULL;
// data: 0x01A44D78
ASURA_CHUNKID Asura_ChunkLoading_System::s_eCurrentChunkID = ASURA_CHUNK_VOID;
// data: 0x01A44D7F
bool Asura_ChunkLoading_System::s_bDisplayDebugInfo = false;
// data: 0x01A44D84
bool Asura_ChunkLoading_System::s_bShouldTerminate = false;
// data: 0x01A44D88
int Asura_ChunkLoading_System::s_iAllowTerminationCounter = 0;












































































// match: 0x00C37770
void SetProjectSpecificChunkParser(bool (__cdecl *function)(Asura_Chunk_Header *, Asura_Chunk_File_Stream &))
{
    ProjectSpecificChunkParser = function;
}
// match: 0x00C377B0
bool LoadAsuraFile(const char *szName)
{
    return Asura_ChunkLoading_System::LoadAsuraFile(szName, NULL);
}






































// match: 0x00C37800
bool Asura_ChunkLoading_System::LoadAsuraFile(const char *szName, unsigned char *pucChecksumOutput)
{
    if (szName == NULL) {
        return false;
    }

    ++s_iRecursionLevel;

    bool bComputeChecksum = pucChecksumOutput != NULL;
    int iHandle = Asura_FileAccess::Open(szName, bComputeChecksum, false);

    s_xLastFileHandle = iHandle;

    if (iHandle == ASURA_INVALID_HANDLE) {
        if (dbg_bLogFailedAsuraFileLoads) {
            __Asura_LogfileOutput(FILELOADING_LOGFILE, "failed to load %s\n", szName);
        }
        if (dbg_bPrintFailedAsuraFileLoads) {
            __Asura_OutputToDebugger("failed to load %s\n", szName);
        }

        --s_iRecursionLevel;
        return false;
    } else {
        if (dbg_bLogSucessfulAsuraFileLoads) {
            __Asura_LogfileOutput(FILELOADING_LOGFILE, "loaded %s\n", szName);
        }
        if (dbg_bPrintSuccessfulAsuraFileLoads) {
            __Asura_OutputToDebugger("loaded %s\n", szName);
        }
    }

    if (s_bDisplayDebugInfo) {
        __Asura_OutputToDebugger("\nLoading Asura file \"%s\"...\n", szName);
    }

    bool bOkay = LoadAsuraFileMain(iHandle);

    if (s_bDisplayDebugInfo) {
        if (bOkay) {
            __Asura_OutputToDebugger("...succeeded.\n\n");
        } else {
            __Asura_OutputToDebugger("...failed.\n\n");
        }
    }

    Asura_FileAccess::Close(iHandle, pucChecksumOutput, false);
    --s_iRecursionLevel;
    return bOkay;
}






















































// match: 0x00C379F0
bool Asura_ChunkLoading_System::LoadAsuraFile(int iFileHandle)
{
    ++s_iRecursionLevel;
    bool bOkay = LoadAsuraFileMain(iFileHandle);
    --s_iRecursionLevel;
    return bOkay;
}


// match: 0x00C37A70
void Asura_ChunkLoading_System::SetFileLoadCallbacks(void (__cdecl *pfnBeginLoad)(const char *), void (__cdecl *pfnEndLoad)(bool))
{
    s_pfnBeginLoadCallback = pfnBeginLoad;
    s_pfnEndLoadCallback = pfnEndLoad;
}
// match: 0x00C37AC0
bool Asura_ChunkLoading_System::ProcessAsuraFileHeader(Asura_Chunk_File_Stream &xStream)
{
    const int iHandle = xStream.GetFileHandle();
    if (Asura_FileAccess::ProcessAsuraFileHeader(iHandle, false)) {
        return true;
    }
    return false;
}












// match: 0x00C37B40
// stop: incomplete: 15KB chunk-dispatcher switch (requires ~100 Asura_Chunk_* headers)
bool Asura_ChunkLoading_System::ProcessChunk(Asura_Chunk_File_Stream &xStream)
{
    return false;
}


























































































































































































































































































































































































































































// match: 0x00C3C600
void Asura_ChunkLoading_System::EndProcessAsuraFile(Asura_Chunk_File_Stream &xStream)
{
}















// match: 0x00C3C630
bool Asura_ChunkLoading_System::LoadAsuraFileMain(int iHandle)
{
    ASURA_ASSERT(iHandle != ASURA_INVALID_HANDLE, "");

    const char *szName = Asura_FileAccess::GetFilename(iHandle);
    if (s_iRecursionLevel == 0 && s_pfnBeginLoadCallback != NULL) {
        s_pfnBeginLoadCallback(szName);
    }

    Asura_Chunk_File_Stream xStream(iHandle);
    bool bLoadedOK = false;

    if (ProcessAsuraFileHeader(xStream)) {
        int iNumChunks = 0;
        if (s_iAllowTerminationCounter == 0) {
            s_bShouldTerminate = false;
        }
        ++s_iAllowTerminationCounter;

        bool bMoreToProcess;
        do {
            bMoreToProcess = ProcessChunk(xStream);
            ++iNumChunks;
        } while (bMoreToProcess && !s_bShouldTerminate);

        --s_iAllowTerminationCounter;
        if (s_iAllowTerminationCounter == 0) {
            s_bShouldTerminate = false;
        }

        EndProcessAsuraFile(xStream);
        bLoadedOK = true;
    }

    if (s_iRecursionLevel == 0 && s_pfnEndLoadCallback != NULL) {
        s_pfnEndLoadCallback(bLoadedOK);
    }

    return bLoadedOK;
}






































































// match: 0x00C3C870
void Asura_ChunkLoading_System::SetFileSize(unsigned int uFileSize)
{
    s_fUncompressedFileSize = static_cast<float>(uFileSize);
}
// match: 0x00C3C8D0
void Asura_ChunkLoading_System::YieldBackgroundProcessing()
{
}

// match: 0x00C3C900
void Asura_ChunkLoading_System::FixUpDirectoryPathInReferencedFile(int iCurFileHandle, char *szReferencedFile)
{
    const char *szCurFilePath = Asura_FileAccess::GetFilename(iCurFileHandle);
    const char *szLastSlash = NULL;
    for (const char *szIt = szCurFilePath; *szIt; ++szIt) {
        if (*szIt == '/' || *szIt == '\\') {
            szLastSlash = szIt;
        }
    }
    if (szLastSlash != NULL) {
        const char *szIt1, *szIt2;
        for (szIt1 = szReferencedFile, szIt2 = szCurFilePath; szIt2 < szLastSlash + 1; ++szIt1, ++szIt2) {
            const char c1 = (*szIt1 == '/') ? '\\' : static_cast<char>(tolower(*szIt1));
            const char c2 = (*szIt2 == '/') ? '\\' : static_cast<char>(tolower(*szIt2));
            if (c1 != c2) {
                break;
            }
        }
        if (szIt2 == szLastSlash + 1) {
            Asura_Mem::Copy(szReferencedFile, szCurFilePath, static_cast<unsigned int>(szLastSlash + 1 - szCurFilePath));
        }
    }
}
