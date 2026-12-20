#include "Debugging/Asura_Logfile_Manager.h"
#include "Debugging/Asura_Logfile.h"
#include "Core/Asura_MemoryManagement_DebugOff.h"
#include <new>

// data: 0x01B9FAF8
Asura_Logfile_Manager *Asura_Logfile_Manager::s_pxInstance = NULL;













































// match: 0x00D61D60
Asura_Logfile_Manager::Asura_Logfile_Manager()
    : m_xMetadataMemPool(sizeof(LogfileMetadata), MAX_OPEN_LOGFILES, m_aucMetadataPool),
      m_xHashTableNodeMemPool(sizeof(Asura_HashTable_Node<LogfileMetadata>), MAX_OPEN_LOGFILES, m_aucHashTableNodePool),
      m_xHashTable(HASH_TABLE_SIZE, m_acHashTableListHeadBfr),
      m_bLogfilesClosed(false)
{
    s_pxInstance = this;



    m_xHashTable.SetMemorySupplyFunction(SupplyHashTableNode);
    m_xHashTable.SetMemoryReturnFunction(ReturnHashTableNode);
}

// match: 0x00D61E50
Asura_Logfile_Manager::~Asura_Logfile_Manager()
{
    CloseAllOpenLogfiles();
}



// match: 0x00D61EE0
bool Asura_Logfile_Manager::Clear(const char *szPath, LOGFILE_TYPE eLogfileType)
{
    char acWorkBufferForFixedPath[MAX_PATH];
    szPath = __Asura_Logfile_FixupFilename(szPath, acWorkBufferForFixedPath, sizeof(acWorkBufferForFixedPath));

    unsigned int uPathHash = Asura_GetHashID(szPath);

    m_xMutex.Lock();


    LogfileMetadata *pxMetadata = m_xHashTable.FindObjectByHashID(uPathHash);
    if (pxMetadata) {

        pxMetadata->m_xFileMutex.Lock();

        Platform_CloseFile(pxMetadata->m_xFileHandle);

        pxMetadata->m_xFileHandle = ASURA_INVALID_LOGFILE_HANDLE;
    }


    LogfileMetadata *pxNewMetadata = OpenInternal(szPath, eLogfileType, uPathHash, pxMetadata);

    m_xMutex.Unlock();

    if (pxNewMetadata) {

        pxNewMetadata->m_xFileMutex.Unlock();
        return true;
    }
    else {

        return false;
    }
}

// match: 0x00D620A0
unsigned int Asura_Logfile_Manager::ConvertNewlines(const char **pszInput, unsigned int uInputLength, char *szOutput, int iOutputBufferSize)
{
    const char *szCurInput = *pszInput;
    char *szCurOutput = szOutput;

    char cPrevChar;
    char cCurChar = '\0';

    do {



        if (szCurOutput - szOutput + 3 > iOutputBufferSize) {




            *szCurOutput++ = '\0';
            break;
        }

        cPrevChar = cCurChar;
        cCurChar = *szCurInput++;

        switch (cCurChar) {
        case '\n':

            if (cPrevChar != '\r') {

                *szCurOutput++ = '\r';
                if (szCurOutput - szOutput >= iOutputBufferSize) {

                    break;
                }
            }
            // fall through
        default:

            *szCurOutput++ = cCurChar;
        }


    } while (cCurChar && szCurInput - *pszInput <= static_cast<int>(uInputLength));

    *pszInput = cCurChar == '\0' ? NULL : szCurInput;

    return szCurOutput - szOutput - 1;
}




// match: 0x00D621F0
bool Asura_Logfile_Manager::Write(const char *szPath, const char *szOutput, unsigned int uLength, LOGFILE_TYPE eLogfileType)
{
    char acWorkBufferForFixedPath[MAX_PATH];
    szPath = __Asura_Logfile_FixupFilename(szPath, acWorkBufferForFixedPath, sizeof(acWorkBufferForFixedPath));

    char szFixedOutput[1024];

    bool bOK = true;
    while (bOK && szOutput) {

        unsigned int uNewOutputLength = ConvertNewlines(&szOutput, uLength, szFixedOutput, sizeof(szFixedOutput));
        if (!uNewOutputLength) {

            return true;
        }

        unsigned int uPathHash = Asura_GetHashID(szPath);

        m_xMutex.Lock();


        LogfileMetadata *pxMetadata = m_xHashTable.FindObjectByHashID(uPathHash);
        if (pxMetadata) {

            pxMetadata->m_xFileMutex.Lock();
        }
        else {

            pxMetadata = OpenInternal(szPath, eLogfileType, uPathHash, NULL);
        }

        m_xMutex.Unlock();

        if (!pxMetadata) {

            return false;
        }






        ASURA_ASSERT((pxMetadata->m_eType == eLogfileType) || ((pxMetadata->m_eType == LOGFILE_TYPE_XML) && (eLogfileType == LOGFILE_TYPE_PLAIN_TEXT)), "Mismatched macro usage?");



        if (bOK && pxMetadata->m_eType == LOGFILE_TYPE_AUTO_XML) {

            if (!Platform_SeekFile(pxMetadata->m_xFileHandle, -8)) {

                bOK = false;
            }
        }


        if (bOK) {

            unsigned int uNumBytesWritten;
            bool bWrittenOK = Platform_WriteFile(pxMetadata->m_xFileHandle, szFixedOutput, uNewOutputLength, &uNumBytesWritten);
            if (!bWrittenOK || uNumBytesWritten != uNewOutputLength) {

                bOK = false;
            }
        }


        if (bOK && pxMetadata->m_eType == LOGFILE_TYPE_AUTO_XML) {

            unsigned int uNumBytesWritten;
            bool bWrittenOK = Platform_WriteFile(pxMetadata->m_xFileHandle, "</asura>", 8, &uNumBytesWritten);
            if (!bWrittenOK || uNumBytesWritten != 8) {

                bOK = false;
            }
        }

        pxMetadata->m_xFileMutex.Unlock();
    }

    return bOK;
}

// match: 0x00D62600
void *Asura_Logfile_Manager::SupplyHashTableNode()
{
    return s_pxInstance->m_xHashTableNodeMemPool.Allocate();
}

// match: 0x00D62720
void Asura_Logfile_Manager::ReturnHashTableNode(void *pNode)
{
    s_pxInstance->m_xHashTableNodeMemPool.Deallocate(pNode);
}

// match: 0x00D62960
Asura_Logfile_Manager::LogfileMetadata *Asura_Logfile_Manager::OpenInternal(const char *szPath, LOGFILE_TYPE eLogfileType, unsigned int uPathHash, LogfileMetadata *pxExistingMetadata)
{





    if (m_bLogfilesClosed) {

        return NULL;
    }

    if (m_xMetadataMemPool.GetNumAllocated() >= MAX_OPEN_LOGFILES) {

        static bool ls_bAlreadyChecked = false;

        if (!ls_bAlreadyChecked) {

            ls_bAlreadyChecked = true;
            ASURA_ASSERT(false, "Need to increase MAX_OPEN_LOGFILES!");
            ls_bAlreadyChecked = false;
        }
        return NULL;
    }

    if (pxExistingMetadata) {

        ASURA_ASSERT(pxExistingMetadata->m_xFileHandle == ASURA_INVALID_LOGFILE_HANDLE, "");
        ASURA_ASSERT(pxExistingMetadata->m_eType == eLogfileType, "");
        ASURA_ASSERT(pxExistingMetadata->m_uPathHash == uPathHash, "");
    }

    void *xFileHandle = Platform_OpenFile(szPath, eLogfileType);
    if (xFileHandle == ASURA_INVALID_LOGFILE_HANDLE) {

        return NULL;
    }



    LogfileMetadata *pxMetadata;
    if (pxExistingMetadata) {

        pxMetadata = pxExistingMetadata;
        pxMetadata->m_xFileHandle = xFileHandle;
    }
    else {

        pxMetadata = static_cast<LogfileMetadata *>(m_xMetadataMemPool.Allocate());


        new (pxMetadata) LogfileMetadata;

        pxMetadata->m_eType = eLogfileType;
        pxMetadata->m_uPathHash = uPathHash;
        pxMetadata->m_xFileHandle = xFileHandle;

        m_xHashTable.AddObject(pxMetadata);




        ASURA_ASSERT(m_xMetadataMemPool.GetNumAllocated() == static_cast<u_int>(m_xHashTable.GetNumEntries()) && m_xMetadataMemPool.GetNumAllocated() == m_xHashTableNodeMemPool.GetNumAllocated(), "");

        pxMetadata->m_xFileMutex.Lock();
    }


    switch (eLogfileType) {
    default:

        ASURA_ASSERT(false, "");
        // fall through


    case LOGFILE_TYPE_PLAIN_TEXT:

        break;


    case LOGFILE_TYPE_XML:

        Platform_WriteFile(pxMetadata->m_xFileHandle, "<?xml version=\"1.0\"?><asura>", 28, NULL);
        break;


    case LOGFILE_TYPE_AUTO_XML:

        Platform_WriteFile(pxMetadata->m_xFileHandle, "<?xml version=\"1.0\"?><asura></asura>", 36, NULL);
    }



    return pxMetadata;
}

// match: 0x00D62EB0
void Asura_Logfile_Manager::CloseAllOpenLogfiles()
{
    m_xMutex.Lock();




    if (!m_bLogfilesClosed) {

        for (Asura_HashTable_It<LogfileMetadata> xIt(&m_xHashTable); !xIt.Done(); xIt.Next()) {

            LogfileMetadata *pxMetadata = xIt.GetCurrent();

            pxMetadata->m_xFileMutex.Lock();

            Platform_CloseFile(pxMetadata->m_xFileHandle);

            pxMetadata->m_xFileHandle = ASURA_INVALID_LOGFILE_HANDLE;

            pxMetadata->m_xFileMutex.Unlock();

            m_xHashTable.RemoveObjectByHashID(pxMetadata->m_uPathHash);


            pxMetadata->~LogfileMetadata();
            m_xMetadataMemPool.Deallocate(pxMetadata);
        }

        m_bLogfilesClosed = true;




        m_xHashTable.Clear();
    }

    m_xMutex.Unlock();
}


// match: 0x00D63110
void Asura_Logfile_Manager::Close(const char *szPath)
{
    char acWorkBufferForFixedPath[MAX_PATH];
    szPath = __Asura_Logfile_FixupFilename(szPath, acWorkBufferForFixedPath, sizeof(acWorkBufferForFixedPath));

    unsigned int uPathHash = Asura_GetHashID(szPath);

    m_xMutex.Lock();

    LogfileMetadata *pxMetadata = m_xHashTable.FindObjectByHashID(uPathHash);
    ASURA_ASSERTF(pxMetadata, "Close() called on unexpected file %s", szPath);
    if (pxMetadata) {

        pxMetadata->m_xFileMutex.Lock();

        Platform_CloseFile(pxMetadata->m_xFileHandle);

        pxMetadata->m_xFileHandle = ASURA_INVALID_LOGFILE_HANDLE;

        pxMetadata->m_xFileMutex.Unlock();

        m_xHashTable.RemoveObjectByHashID(uPathHash);


        pxMetadata->~LogfileMetadata();
        m_xMetadataMemPool.Deallocate(pxMetadata);




        ASURA_ASSERT(m_xMetadataMemPool.GetNumAllocated() == m_xHashTableNodeMemPool.GetNumAllocated() && m_xMetadataMemPool.GetNumAllocated() == static_cast<u_int>(m_xHashTable.GetNumEntries()), "");
    }

    m_xMutex.Unlock();
}
