#pragma once

#include "Core/Asura_Handle.h"

class Asura_Huffman_Decoder;
class Asura_String;

enum ASURA_ASYNCLOADING_STATUS {
    ASURA_ASYNCLOADING_STATUS_ERROR = 0,
    ASURA_ASYNCLOADING_STATUS_LOADING = 1,
    ASURA_ASYNCLOADING_STATUS_FINISHEDLOADING = 2
};

enum ASURA_COMPRESSION_TYPE {
    ASURA_COMPRESSION_NOTCOMPRESSED = 0,
    ASURA_COMPRESSION_HUFFMAN = 1,
    ASURA_COMPRESSION_ZLIB = 2,
    ASURA_COMPRESSION_LZX = 3,
    ASURA_COMPRESSION_PSARC = 4
};

class Asura_FileAccess {
    friend class Asura_Huffman_Decoder;
    friend class Asura_Zlib_Decoder;
public:
    static void Initialise();
    static void Shutdown();
    static bool IsInitialised();
    static int Open(const char *, bool, bool);
    static int OpenRaw(const char *, bool);
    static int OpenFromMemory(const void *, unsigned int, bool);
    static bool SeekFile(int, unsigned int, bool);
    static bool CanBeRead(int);
    static bool ReadData(int, void *, int, bool);
    // addr: 0x00F5C280
    static bool SkipData(int, int, bool);
    static const char *ReadString(int, unsigned int *, unsigned int *);
    static const char *GetLastReadString(unsigned int *, unsigned int *);
    static unsigned int ReadLine(int, char *, unsigned int);
    static void Close(int, unsigned char *, bool);
    static unsigned int GetFilePosition(int);
    // match: 0x00F5BAB0
    static bool IsFileRaw(const int iFileHandle) { return s_abFileIsRaw[iFileHandle]; }
    static bool ProcessAsuraFileHeader(int, const bool);
    static int LoadAsynchronous(const char *);
    static ASURA_ASYNCLOADING_STATUS GetAsynchronousLoadingStatus(int);
    static const char *GetFilename(int);
    static unsigned int GetNumOpenCompressedFiles();
    static Asura_Huffman_Decoder &SetCompressed(int);
    static void SetZlibCompressed(int);
    static void SetDefaultFileToLoad(const char *);
    static ASURA_COMPRESSION_TYPE GetCompressionType(int);
    static bool DiskExists();
    // match: 0x00C144B0
    static bool FileExists(const char *szFilename) { return Platform_FileExists(szFilename); }
    // match: 0x00F5D840
    static unsigned int GetFileSize(const int iFileHandle) { return Platform_GetFileSize(iFileHandle); }
    // match: 0x00F5A580
    static unsigned int GetFileSize(const char *szFilename) { return Platform_GetFileSize(szFilename); }
    // match: 0x01650180
    static const Asura_String &GetDefaultFileToLoad() { return s_xDefaultFileToLoad; }
    static bool HasDefaultFileToLoad();
    // match: 0x016501C0
    static void SetCorrectFilePathFlag() { s_bCorrectFilePath = true; }
    static unsigned int GetDecompressedFileSize(const int);
    static void ForceDirtyDiscError();
    static void PlatformSetNetworkCfgFile(const char *);
    static void PlatformSetAsuraFilesDir(const char *);
    static const char *PlatformGetAsuraFilesDir();
    static bool PlatformGetNetworkFilename(const char *, char *, unsigned int, bool, bool *);
    static bool PlatformGetNetworkFilenameOrGetLocalCopy(const char *, char *, unsigned int, bool, bool *);
    static bool PlatformGetLocalCopyOfFile(const char *, bool);
    static void PlatformGetNetworkDir(const char *, char *, unsigned int, bool);
    static const char *PlatformGetNetworkPath();
    static bool PlatformUsingNetworkFile(const char *);
    static const char *PlatformRemoveNetworkOrExecutableDir(const char *);
    static void Platform_ForceDirtyDiscError();
    static bool Platform_SetWorkingDirectory();
    static void FindFiles(const char *, const char *, void (__cdecl *)(const char *), bool, const bool);
private:
    static Asura_Handle_List *HandleList;
    static bool s_bNetworkDirectoryInitialised;
    static bool s_abFileIsRaw[12];
    static void Platform_Initialise();
    static void Platform_Shutdown();
    static bool Platform_DiscExists();
    static bool Platform_FileExists(const char *);
    static unsigned int Platform_GetFileSize(const int);
    static unsigned int Platform_GetFileSize(const char *);
    static bool Platform_Open(int, const char *);
    static bool Platform_OpenFromMemory(int, const void *, unsigned int);
    static bool Platform_SeekFile(int, unsigned int);
    static bool Platform_ReadData(int, void *, unsigned int);
    static bool Platform_SkipUncompressedData(int, unsigned int);
    static bool Platform_Close(int);
    static bool Platform_LoadAsynchronous(int, const char *);
    static ASURA_ASYNCLOADING_STATUS Platform_GetAsynchronousLoadingStatus(int);
    static void Platform_FindFiles(const char *, const char *, void (__cdecl *)(const char *), bool, const bool);
    static void SetFilePosition(int, unsigned int);
    static void HandleExcessOpenFiles(const char *, bool);
    static int s_iActiveController;
    static Asura_String s_xDefaultFileToLoad;
    static bool s_bCorrectFilePath;
};


























































// match: 0x01033AA0
inline void Asura_FileAccess::FindFiles(const char *szDirectory, const char *szExtension, void (__cdecl *pfnCallback)(const char *), bool bRecursive, const bool bDLCOnly)
{
    Platform_FindFiles(szDirectory, szExtension, pfnCallback, bRecursive, bDLCOnly);
}
