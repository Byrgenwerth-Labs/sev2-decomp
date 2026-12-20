#include "FileAccess/Asura_FileAccess.h"
#include "ChunkSystem/Asura_Huffman.h"
#include "ChunkSystem/Asura_Zlib.h"
#include "Core/Asura_Multithread.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_Logfile.h"

#define ASURA_FILEACCESS_MAX_OPEN_FILES 12
#define ASURA_FILEACCESS_SUSPICIOUS_BYTE_COUNT (128 * 1024 * 1024)

// data: 0x01BA7C30
static unsigned int g_auFilePosition[ASURA_FILEACCESS_MAX_OPEN_FILES];
// data: 0x01BA7C60
bool Asura_FileAccess::s_abFileIsRaw[ASURA_FILEACCESS_MAX_OPEN_FILES];
// data: 0x01BA7C6C
Asura_Handle_List *Asura_FileAccess::HandleList = NULL;
// data: 0x01BA7C70
bool Asura_FileAccess::s_bCorrectFilePath = false;
// data: 0x01BA7C78
static char g_aszFilenames[ASURA_FILEACCESS_MAX_OPEN_FILES][256];
// data: 0x01BA8880
static char g_szReadStringBuffer[512];
// data: 0x01BA8A80
static unsigned int g_uReadStringLength = 0;

class Asura_DecoderWrapper {
public:


    // match: 0x00F5DE50
    // Asura_DecoderWrapper::Asura_DecoderWrapper
    Asura_DecoderWrapper()
        : m_eCompression(ASURA_COMPRESSION_NOTCOMPRESSED)
    { }
    // match: 0x00F5BAF0
    // Asura_DecoderWrapper::IsCompressed
    bool IsCompressed() const { return m_eCompression != ASURA_COMPRESSION_NOTCOMPRESSED; }
    // match: 0x00F5D470
    // Asura_DecoderWrapper::GetCompressionType
    ASURA_COMPRESSION_TYPE GetCompressionType() const { return m_eCompression; }
    // match: 0x00F5B130
    // Asura_DecoderWrapper::SetCompressed
    void SetCompressed(ASURA_COMPRESSION_TYPE eType) { m_eCompression = eType; }
    // match: 0x00F5C180
    // Asura_DecoderWrapper::Decompress
    unsigned int Decompress(void *pvDest, unsigned int uNumBytes)
    {
        switch (m_eCompression) {
        case ASURA_COMPRESSION_ZLIB:
            return m_xZlibDecoder.Decompress(pvDest, uNumBytes);
        case ASURA_COMPRESSION_HUFFMAN:
            return m_xHuffmanDecoder.Decompress(pvDest, uNumBytes);
        default:
            break;
        }











        ASURA_ASSERT(0, "Error in Asura_FileAccess");
        return 0;
    }

    // match: 0x00F5BB40
    // Asura_DecoderWrapper::Begin
    void Begin(int iFileHandle)
    {
        switch (m_eCompression) {
        case ASURA_COMPRESSION_ZLIB:
            m_xZlibDecoder.Begin(iFileHandle);
            return;
        case ASURA_COMPRESSION_HUFFMAN:
            m_xHuffmanDecoder.Begin(iFileHandle);
            return;
        default:
            break;
        }












        ASURA_ASSERT(0, "Error in Asura_FileAccess");
    }

    // match: 0x00F5CC90
    // Asura_DecoderWrapper::End
    void End()
    {
        switch (m_eCompression) {
        case ASURA_COMPRESSION_ZLIB:
            m_xZlibDecoder.End();
            break;
        case ASURA_COMPRESSION_HUFFMAN:
            m_xHuffmanDecoder.End();
            break;
        default:
















            ASURA_ASSERT(0, "Error in Asura_FileAccess");
            break;
        }
        m_eCompression = ASURA_COMPRESSION_NOTCOMPRESSED;
    }

    // match: 0x00F5D890
    // Asura_DecoderWrapper::GetDecompressedSize
    unsigned int GetDecompressedSize()
    {
        switch (m_eCompression) {
        case ASURA_COMPRESSION_ZLIB:
            return m_xZlibDecoder.GetDecompressedSize();
        case ASURA_COMPRESSION_HUFFMAN:
            return m_xHuffmanDecoder.GetDecompressedSize();
        default:
            break;
        }









        ASURA_ASSERT(0, "Error in Asura_FileAccess");
        return 0;
    }
    // match: 0x00F5D1C0
    // Asura_DecoderWrapper::GetHuffmanDecoder
    Asura_Huffman_Decoder &GetHuffmanDecoder() { return m_xHuffmanDecoder; }

private:
    ASURA_COMPRESSION_TYPE m_eCompression;
    Asura_Huffman_Decoder m_xHuffmanDecoder;
    Asura_Zlib_Decoder m_xZlibDecoder;
};

// data: 0x01BA8A98
static Asura_DecoderWrapper g_axDecompressors[ASURA_FILEACCESS_MAX_OPEN_FILES];

// data: 0x01BA9FF8
Asura_String Asura_FileAccess::s_xDefaultFileToLoad("");

// data: 0x01BAA004
static Asura_Mutex g_xHandleListMutex;





















// match: 0x00F5ACB0

void Asura_FileAccess::Initialise()
{
    HandleList = new Asura_Handle_List(ASURA_FILEACCESS_MAX_OPEN_FILES);
    Platform_Initialise();
}
// match: 0x00F5AD60
void Asura_FileAccess::Shutdown() {
    Platform_Shutdown();
    delete HandleList;
    HandleList = NULL;
}
// match: 0x00F5AE20



void Asura_FileAccess::HandleExcessOpenFiles(const char *szFilenameAttemptedToOpen, bool bFailureHandledExternally)
{
    ASURA_ASSERT(bFailureHandledExternally, "Too many files open");
    __Asura_OutputToDebugger("Unable to open file '%s' (too many files open).\n", szFilenameAttemptedToOpen);
    const char *szLogfilePath = "Logfiles\\ExcessOpenFilesLog.txt";
    __Asura_OutputToDebugger("See '%s' for details.\n", szLogfilePath);
    __Asura_LogfileOutput(szLogfilePath, "Attempting to open '%s' at frame %u but %u files open already\nFiles already open:\n\n", szFilenameAttemptedToOpen, Asura_Timers::GetFrameNumber(), ASURA_FILEACCESS_MAX_OPEN_FILES);
    for (unsigned int u = 0; u < ASURA_FILEACCESS_MAX_OPEN_FILES; ++u) {
        __Asura_LogfileOutput(szLogfilePath, "%2u) %s\n", u, g_aszFilenames[u]);
    }
    __Asura_LogfileOutput(szLogfilePath, "\n\n");
}









// match: 0x00F5AF80
// Asura_FileAccess::Open
int Asura_FileAccess::Open(const char *szFilename, bool bComputeChecksum, bool bFailureHandledExternally)
{
    int iFileHandle;
    g_xHandleListMutex.Lock();
    bool success = HandleList->GetNewHandle(iFileHandle);
    g_xHandleListMutex.Unlock();
    if (!success) {
        HandleExcessOpenFiles(szFilename, bFailureHandledExternally);
        return ASURA_INVALID_HANDLE;
    }
    s_abFileIsRaw[iFileHandle] = false;
    success = Platform_Open(iFileHandle, szFilename);
    if (!success) {
        g_xHandleListMutex.Lock();
        HandleList->ReleaseHandle(iFileHandle);
        g_xHandleListMutex.Unlock();
        return ASURA_INVALID_HANDLE;
    }
    Asura_PrintfToBfr(g_aszFilenames[iFileHandle], "%s", 256, true, szFilename);
    g_axDecompressors[iFileHandle].SetCompressed(ASURA_COMPRESSION_NOTCOMPRESSED);
    g_auFilePosition[iFileHandle] = 0;
    return iFileHandle;
}
// match: 0x00F5B180
// Asura_FileAccess::OpenRaw
int Asura_FileAccess::OpenRaw(const char *szFilename, bool bFailureHandledExternally)
{
    int iFileHandle;
    g_xHandleListMutex.Lock();
    bool success = HandleList->GetNewHandle(iFileHandle);
    g_xHandleListMutex.Unlock();
    if (!success) {
        HandleExcessOpenFiles(szFilename, bFailureHandledExternally);
        return ASURA_INVALID_HANDLE;
    }
    s_abFileIsRaw[iFileHandle] = true;
    success = Platform_Open(iFileHandle, szFilename);
    if (!success) {
        g_xHandleListMutex.Lock();
        HandleList->ReleaseHandle(iFileHandle);
        g_xHandleListMutex.Unlock();
        return ASURA_INVALID_HANDLE;
    }
    Asura_PrintfToBfr(g_aszFilenames[iFileHandle], "%s", 256, true, szFilename);
    g_axDecompressors[iFileHandle].SetCompressed(ASURA_COMPRESSION_NOTCOMPRESSED);
    g_auFilePosition[iFileHandle] = 0;
    return iFileHandle;
}
// match: 0x00F5B330
// Asura_FileAccess::OpenFromMemory



























































int Asura_FileAccess::OpenFromMemory(const void *pMem, unsigned int uSize, bool bFailureHandledExternally)
{
    int iFileHandle;
    g_xHandleListMutex.Lock();
    bool bSuccess = HandleList->GetNewHandle(iFileHandle);
    g_xHandleListMutex.Unlock();
    if (!bSuccess) {
        HandleExcessOpenFiles("<from memory>", bFailureHandledExternally);
        return ASURA_INVALID_HANDLE;
    }

    s_abFileIsRaw[iFileHandle] = false;
    if (!Platform_OpenFromMemory(iFileHandle, pMem, uSize)) {



        ASURA_ASSERT(bFailureHandledExternally, "platform can't open from memory");
        g_xHandleListMutex.Lock();
        HandleList->ReleaseHandle(iFileHandle);
        g_xHandleListMutex.Unlock();
        return ASURA_INVALID_HANDLE;
    }

    Asura_PrintfToBfr(g_aszFilenames[iFileHandle], "%s", 256, true, "memory file");
    g_axDecompressors[iFileHandle].SetCompressed(ASURA_COMPRESSION_NOTCOMPRESSED);
    g_auFilePosition[iFileHandle] = 0;

    return iFileHandle;
}


// match: 0x00F5B550
// Asura_FileAccess::LoadAsynchronous
int Asura_FileAccess::LoadAsynchronous(const char *szFilename)
{
    int iFileHandle;
    g_xHandleListMutex.Lock();
    bool success = HandleList->GetNewHandle(iFileHandle);
    g_xHandleListMutex.Unlock();
    if (!success) {
        HandleExcessOpenFiles(szFilename, false);
        return ASURA_INVALID_HANDLE;
    }

    s_abFileIsRaw[iFileHandle] = false;
    success = Platform_LoadAsynchronous(iFileHandle, szFilename);
    if (!success) {
        g_xHandleListMutex.Lock();
        HandleList->ReleaseHandle(iFileHandle);
        g_xHandleListMutex.Unlock();
        return ASURA_INVALID_HANDLE;
    }

    Asura_PrintfToBfr(g_aszFilenames[iFileHandle], "%s", 256, true, szFilename);
    g_axDecompressors[iFileHandle].SetCompressed(ASURA_COMPRESSION_NOTCOMPRESSED);
    g_auFilePosition[iFileHandle] = 0;

    return iFileHandle;
}
// match: 0x00F5B700
// Asura_FileAccess::SeekFile

















bool Asura_FileAccess::SeekFile(int iFileHandle, unsigned int uFilePosition, bool bFailureHandledExternally)
{
    if (IsFileRaw(iFileHandle)) {
        g_xHandleListMutex.Lock();


        ASURA_ASSERT(bFailureHandledExternally || HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
        g_xHandleListMutex.Unlock();
        if (Platform_SeekFile(iFileHandle, uFilePosition)) {
            g_auFilePosition[iFileHandle] = uFilePosition;
            return true;
        } else {
            return false;
        }
    } else {
        bool bReadDataToTempBuffer = g_axDecompressors[iFileHandle].IsCompressed();
        if (bReadDataToTempBuffer) {
            if (Platform_SeekFile(iFileHandle, 0)) {
                g_auFilePosition[iFileHandle] = 0;
                Platform_SkipUncompressedData(iFileHandle, 8);
                g_axDecompressors[iFileHandle].Begin(iFileHandle);

                char acTempBuffer[1024];
                for (unsigned int u = 0; u < uFilePosition; u += 1024) {
                    int iBytesLeft = uFilePosition - u;
                    int iAmountToRead;
                    if (iBytesLeft >= 1024) {
                        iAmountToRead = 1024;
                    } else {
                        iAmountToRead = iBytesLeft;
                    }

                    if (!ReadData(iFileHandle, acTempBuffer, iAmountToRead, false)) {
                        return false;
                    }
                }
                return true;
            }
            return false;
        } else {
            g_xHandleListMutex.Lock();





























            ASURA_ASSERT(bFailureHandledExternally || HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
            g_xHandleListMutex.Unlock();

            if (Platform_SeekFile(iFileHandle, uFilePosition)) {
                g_auFilePosition[iFileHandle] = uFilePosition;
                return true;
            } else {
                return false;
            }
        }
    }
}


// match: 0x00F5BC40
// Asura_FileAccess::CanBeRead
bool Asura_FileAccess::CanBeRead(int iFileHandle)
{
    return iFileHandle != ASURA_INVALID_HANDLE;
}
// match: 0x00F5BC80
// Asura_FileAccess::ReadData

bool Asura_FileAccess::ReadData(int iFileHandle, void *pvDest, int iNumBytes, bool bFailureHandledExternally)
{
    ASURA_ASSERT(bFailureHandledExternally || iNumBytes > 0, "Invalid number of bytes requested.");




    ASURA_ASSERT(bFailureHandledExternally || iNumBytes < ASURA_FILEACCESS_SUSPICIOUS_BYTE_COUNT, "Suspiciously large number of bytes requested");

    if (IsFileRaw(iFileHandle)) {
        if (iNumBytes <= 0) {
            return false;
        } else {
            g_xHandleListMutex.Lock();





            ASURA_ASSERT(bFailureHandledExternally || HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
            g_xHandleListMutex.Unlock();
            if (Platform_ReadData(iFileHandle, pvDest, iNumBytes)) {
                g_auFilePosition[iFileHandle] += iNumBytes;
                return true;
            } else {





                ASURA_ASSERT(bFailureHandledExternally, "Platform_ReadData() failed");
                return false;
            }
        }
    } else {
        if (iNumBytes == 0) {
            return false;
        } else {
            g_xHandleListMutex.Lock();






            ASURA_ASSERT(bFailureHandledExternally || HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
            g_xHandleListMutex.Unlock();

            if (g_axDecompressors[iFileHandle].IsCompressed()) {
                int iNumBytesDecompressed = g_axDecompressors[iFileHandle].Decompress(pvDest, iNumBytes);
                g_auFilePosition[iFileHandle] += iNumBytesDecompressed;







                ASURA_ASSERT(bFailureHandledExternally || iNumBytesDecompressed == iNumBytes, "decompressor ReadData() failed");
                return iNumBytesDecompressed == iNumBytes;
            } else {
                if (Platform_ReadData(iFileHandle, pvDest, iNumBytes)) {
                    g_auFilePosition[iFileHandle] += iNumBytes;
                    return true;
                }










                ASURA_ASSERTF(bFailureHandledExternally, "Platform_ReadData() failed on file %s", GetFilename(iFileHandle));
                return false;
            }
        }
    }
}
// match: 0x00F5C280
bool Asura_FileAccess::SkipData(int iFileHandle, int iNumBytes, bool bFailureHandledExternally)
{
    ASURA_ASSERT(bFailureHandledExternally || iNumBytes >= 0, "Invalid number of bytes specified.");
    if (IsFileRaw(iFileHandle)) {
        g_xHandleListMutex.Lock();



        ASURA_ASSERT(bFailureHandledExternally || HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
        g_xHandleListMutex.Unlock();
        if (Platform_SkipUncompressedData(iFileHandle, iNumBytes)) {
            g_auFilePosition[iFileHandle] += iNumBytes;
            return true;
        } else {
            return false;
        }
    } else {
        g_xHandleListMutex.Lock();








        ASURA_ASSERT(bFailureHandledExternally || HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
        g_xHandleListMutex.Unlock();
        bool bReadDataToTempBuffer = g_axDecompressors[iFileHandle].IsCompressed();
        if (bReadDataToTempBuffer) {
            char dummyBuffer[1024];
            for (int i = 0; i < iNumBytes; i += 1024) {
                int bytesLeft = iNumBytes - i;
                int ammountToRead;
                if (bytesLeft >= 1024) {
                    ammountToRead = 1024;
                } else {
                    ammountToRead = bytesLeft;
                }

                if (!ReadData(iFileHandle, dummyBuffer, ammountToRead, false)) {
                    return false;
                }
            }
        } else {
            if (!Platform_SkipUncompressedData(iFileHandle, iNumBytes)) {
                return false;
            }
            g_auFilePosition[iFileHandle] += iNumBytes;
        }
        return true;
    }
}






// match: 0x00F5C630
// Asura_FileAccess::ReadString
const char *Asura_FileAccess::ReadString(int iFileHandle, unsigned int *puLength, unsigned int *puSizeInInts)
{
    char *pcDest = g_szReadStringBuffer;
    bool bEndFound = false;
    g_uReadStringLength = 0;
    do {
        ReadData(iFileHandle, pcDest, 4, false);
        for (unsigned int u = 4; u--; ++g_uReadStringLength) {
            if (!(*pcDest++)) {
                bEndFound = true;
                break;
            }
        }
    } while (!bEndFound && g_uReadStringLength < 512);
    if (g_uReadStringLength >= 512) {
        g_uReadStringLength = 512;
        g_szReadStringBuffer[g_uReadStringLength - 1] = '\0';
    }
    if (puLength != NULL) {
        *puLength = g_uReadStringLength;
    }
    if (puSizeInInts != NULL) {
        *puSizeInInts = (g_uReadStringLength + 4) >> 2;
    }
    return (*(unsigned int *)g_szReadStringBuffer == 0x00FFFF00) ? NULL : g_szReadStringBuffer;
}
// match: 0x00F5C7A0
// Asura_FileAccess::ReadLine
































unsigned int Asura_FileAccess::ReadLine(int iFileHandle, char *szBfr, unsigned int uBfrSize)
{
    ASURA_ASSERT(uBfrSize, "");
    char *szOut = szBfr;
    while (uBfrSize > 1) {
        bool bRead = ReadData(iFileHandle, szOut, 1, true);
        if (!bRead || !*szOut || *szOut == '\n') {
            break;
        }
        if (*szOut == '\r') {
            continue;
        }
        ++szOut;
        --uBfrSize;
    }
    *szOut = '\0';
    return static_cast<unsigned int>(szOut - szBfr);
}


// match: 0x00F5C8D0
// Asura_FileAccess::GetLastReadString
const char *Asura_FileAccess::GetLastReadString(unsigned int *puLength, unsigned int *puSizeInInts)
{
    if (puLength != NULL) {
        *puLength = g_uReadStringLength;
    }
    if (puSizeInInts != NULL) {
        *puSizeInInts = (g_uReadStringLength + 3) >> 2;
    }
    return (*(unsigned int *)g_szReadStringBuffer == 0x00FFFF00) ? NULL : g_szReadStringBuffer;
}
// match: 0x00F5C950
// Asura_FileAccess::Close






void Asura_FileAccess::Close(int iFileHandle, unsigned char *pucChecksumOutput, bool bFailureHandledExternally)
{
    if (HandleList == NULL) {

        ASURA_ASSERT(bFailureHandledExternally, "Trying to close a file after Asura_FileAccess has been shut down.");
        return;
    }
    if (iFileHandle == ASURA_INVALID_HANDLE) {


        ASURA_ASSERT(iFileHandle != ASURA_INVALID_HANDLE, "Calling Asura_FileAccess::Close() with an invalid handle");
        return;
    }

    if (IsFileRaw(iFileHandle)) {
        g_xHandleListMutex.Lock();


        ASURA_ASSERT(bFailureHandledExternally || HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
        g_xHandleListMutex.Unlock();

        Platform_Close(iFileHandle);
        g_xHandleListMutex.Lock();
        HandleList->ReleaseHandle(iFileHandle);
        g_xHandleListMutex.Unlock();
    } else {
        g_xHandleListMutex.Lock();




        ASURA_ASSERT(bFailureHandledExternally || HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
        g_xHandleListMutex.Unlock();

        if (g_axDecompressors[iFileHandle].IsCompressed()) {
            g_axDecompressors[iFileHandle].End();
        }

        Platform_Close(iFileHandle);
        g_xHandleListMutex.Lock();
        HandleList->ReleaseHandle(iFileHandle);
        g_xHandleListMutex.Unlock();
    }
}

// match: 0x00F5CD90
// Asura_FileAccess::GetFilename











const char *Asura_FileAccess::GetFilename(int iFileHandle)
{
    g_xHandleListMutex.Lock();

    ASURA_ASSERT(HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
    g_xHandleListMutex.Unlock();
    return g_aszFilenames[iFileHandle];
}
// match: 0x00F5CE70
// Asura_FileAccess::GetNumOpenCompressedFiles
unsigned int Asura_FileAccess::GetNumOpenCompressedFiles()
{
    unsigned int uCount = 0;
    g_xHandleListMutex.Lock();
    for (int i = 0; i < ASURA_FILEACCESS_MAX_OPEN_FILES; ++i) {
        if (HandleList->IsValidHandle(i)) {
            if (g_axDecompressors[i].IsCompressed()) {
                ++uCount;
            }
        }
    }
    g_xHandleListMutex.Unlock();
    return uCount;
}

// match: 0x00F5CF40

unsigned int Asura_FileAccess::GetFilePosition(int iFileHandle)
{
    g_xHandleListMutex.Lock();

    ASURA_ASSERT(HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
    g_xHandleListMutex.Unlock();
    return g_auFilePosition[iFileHandle];
}
// match: 0x00F5D020

Asura_Huffman_Decoder &Asura_FileAccess::SetCompressed(int iFileHandle)
{
    g_xHandleListMutex.Lock();

    ASURA_ASSERT(HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
    g_xHandleListMutex.Unlock();

    ASURA_ASSERT(!g_axDecompressors[iFileHandle].IsCompressed(), "You've already called SetCompressed() for this file.");
    g_axDecompressors[iFileHandle].SetCompressed(ASURA_COMPRESSION_HUFFMAN);
    g_axDecompressors[iFileHandle].Begin(iFileHandle);
    return g_axDecompressors[iFileHandle].GetHuffmanDecoder();
}

// match: 0x00F5D200
// Asura_FileAccess::SetZlibCompressed


void Asura_FileAccess::SetZlibCompressed(int iFileHandle)
{
    g_xHandleListMutex.Lock();

    ASURA_ASSERT(HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
    g_xHandleListMutex.Unlock();

    ASURA_ASSERT(!g_axDecompressors[iFileHandle].IsCompressed(), "You've already called SetCompressed() for this file.");
    g_axDecompressors[iFileHandle].SetCompressed(ASURA_COMPRESSION_ZLIB);
    g_axDecompressors[iFileHandle].Begin(iFileHandle);
}

// match: 0x00F5D380
// Asura_FileAccess::GetCompressionType

































ASURA_COMPRESSION_TYPE Asura_FileAccess::GetCompressionType(int iFileHandle)
{
    g_xHandleListMutex.Lock();

    ASURA_ASSERT(HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
    g_xHandleListMutex.Unlock();
    return g_axDecompressors[iFileHandle].GetCompressionType();
}
// match: 0x00F5D4B0

void Asura_FileAccess::SetDefaultFileToLoad(const char *szFileName)
{
    if (s_bCorrectFilePath == true) {


        ASURA_ASSERT(!HasDefaultFileToLoad(), "Attempting to change DefaultFileToLoad this should not be done at runtime.  Check your command line is correct.");
    }
    s_xDefaultFileToLoad = szFileName;
}
// match: 0x00F5D580

void Asura_FileAccess::SetFilePosition(int iFileHandle, unsigned int uFilePos)
{
    g_xHandleListMutex.Lock();

    ASURA_ASSERT(HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
    g_xHandleListMutex.Unlock();
    g_auFilePosition[iFileHandle] = uFilePos;
}

// match: 0x00F5D660
// Asura_FileAccess::GetAsynchronousLoadingStatus
ASURA_ASYNCLOADING_STATUS Asura_FileAccess::GetAsynchronousLoadingStatus(int iFileHandle)
{
    g_xHandleListMutex.Lock();

    ASURA_ASSERT(HandleList->IsValidHandle(iFileHandle), "Invalid file handle.");
    g_xHandleListMutex.Unlock();
    return Platform_GetAsynchronousLoadingStatus(iFileHandle);
}
// match: 0x00F5D740

unsigned int Asura_FileAccess::GetDecompressedFileSize(const int iFileHandle)
{
    if (iFileHandle == ASURA_INVALID_HANDLE) {

        ASURA_ASSERT(iFileHandle != ASURA_INVALID_HANDLE, "");
        return 0;
    }

    if (g_axDecompressors[iFileHandle].IsCompressed()) {
        return g_axDecompressors[iFileHandle].GetDecompressedSize();
    } else {
        return GetFileSize(iFileHandle);
    }
}

// match: 0x00F5D9C0
// Asura_FileAccess::ProcessAsuraFileHeader


bool Asura_FileAccess::ProcessAsuraFileHeader(int iFileHandle, const bool bFailureHandledExternally)
{
    if (iFileHandle == ASURA_INVALID_HANDLE) {

        ASURA_ASSERT(iFileHandle != ASURA_INVALID_HANDLE, "");
        return false;
    }

    char acHeader[8];
    if (ReadData(iFileHandle, acHeader, 8, false)) {
        bool bCompressed = false;
        if (!strnicmp(acHeader, "AsuraZlb", 8)) {
            SetZlibCompressed(iFileHandle);
            bCompressed = true;
        } else if (!strnicmp(acHeader, "AsuraCmp", 8)) {
            SetCompressed(iFileHandle);
            bCompressed = true;
        }

        if (bCompressed) {
            g_axDecompressors[iFileHandle].Decompress(acHeader, 8);
            if (strnicmp(acHeader, "Asura   ", 8)) {
                if (!bFailureHandledExternally) {





























                    ASURA_ASSERTF(false, "Incorrect file header ID in compressed data in '%s'", GetFilename(iFileHandle));
                }
                return false;
            }
            return true;
        }
        if (!strnicmp(acHeader, "Asura   ", 8)) {
            return true;
        }
        if (!bFailureHandledExternally) {
            if (strnicmp(acHeader, "Asura   ", 5)) {







                ASURA_ASSERTF(false, "\"%s\" isn't an Asura file.", GetFilename(iFileHandle));
            } else {


                ASURA_ASSERTF(false, "Unknown Compression Type in asura file '%s'", GetFilename(iFileHandle));
            }
        }
        return false;
    } else {
        return false;
    }
}


// match: 0x00F5DDF0
// Asura_FileAccess::HasDefaultFileToLoad
bool Asura_FileAccess::HasDefaultFileToLoad()
{
    return s_xDefaultFileToLoad.GetLength() > 0;
}
