#pragma once

#include "Collections/Deprecated/Asura_HashTable.h"
#include "Core/Asura_Mempool.h"
#include "Debugging/Asura_PlatformLogfile.h"

class Asura_Logfile_Manager {
public:
    enum LOGFILE_TYPE {
        LOGFILE_TYPE_PLAIN_TEXT,
        LOGFILE_TYPE_XML,
        LOGFILE_TYPE_AUTO_XML
    };

    Asura_Logfile_Manager();
    ~Asura_Logfile_Manager();

    void CloseAllOpenLogfiles();
    void Close(const char *szPath);
    bool Clear(const char *szPath, LOGFILE_TYPE eLogfileType);
    bool Write(const char *szPath, const char *szOutput, unsigned int uLength, LOGFILE_TYPE eLogfileType);
    static Asura_Logfile_Manager *GetInstance();

private:
    // addr: 0x013F0A80
    void *Platform_OpenFile(const char *szPath, LOGFILE_TYPE eType);
    // addr: 0x013F0BB0
    bool Platform_WriteFile(void *xFile, const void *pBuffer, unsigned int uBufferSize, unsigned int *puBytesWritten);
    // addr: 0x013F0C90
    void Platform_CloseFile(void *xFile);
    // addr: 0x013F0CF0
    bool Platform_SeekFile(void *xFile, int iDistanceFromEnd);



































    class LogfileMetadata {
    public:
        // match: 0x00D62E40
        LogfileMetadata()
            : m_uPathHash(0),
              m_xFileHandle(ASURA_INVALID_LOGFILE_HANDLE)

        {
        }
        // match: 0x00D63D40
        // stop: incomplete: needs Collections/Deprecated/Asura_HashTable.h template bodies to emit GetHashID
        unsigned int GetHashID() const { return m_uPathHash; }

        LOGFILE_TYPE m_eType;
        unsigned int m_uPathHash;
        void *m_xFileHandle;
        Asura_Mutex m_xFileMutex;
    };

    static void *SupplyHashTableNode();
    static void ReturnHashTableNode(void *pNode);
    LogfileMetadata *OpenInternal(const char *szPath, LOGFILE_TYPE eLogfileType,
                                  unsigned int uPathHash, LogfileMetadata *pxExistingMetadata);
    unsigned int ConvertNewlines(const char **pszInput, unsigned int uInputLength,
                                 char *szOutput, int iOutputBufferSize);

    enum {
        HASH_TABLE_SIZE = 16,
        MAX_OPEN_LOGFILES = 32
    };

    Asura_Mutex m_xMutex;
    unsigned char m_aucMetadataPool[MAX_OPEN_LOGFILES * sizeof(LogfileMetadata)];
    Asura_Mempool m_xMetadataMemPool;

    char m_acHashTableListHeadBfr[HASH_TABLE_SIZE * sizeof(Asura_HashTable_Node<LogfileMetadata>)];
    unsigned char m_aucHashTableNodePool[MAX_OPEN_LOGFILES * sizeof(Asura_HashTable_Node<LogfileMetadata>)];
    Asura_Mempool m_xHashTableNodeMemPool;
    Asura_HashTable<LogfileMetadata> m_xHashTable;

    bool m_bLogfilesClosed;
    static Asura_Logfile_Manager *s_pxInstance;
};
