#include "Interface/Asura_CfgFileReader.h"

// vtable: 0x019BE11C
class Asura_Platform_CfgFileReader : public Asura_CfgFileReader {
public:
    virtual bool Open(const wchar_t *wszFilename);
    virtual READRES ReadLine(wchar_t *wszBfr, unsigned int uBfrSize);
    virtual void Close();

    Asura_Platform_CfgFileReader();
    virtual ~Asura_Platform_CfgFileReader();

private:
    HANDLE m_hFile;
    void *m_pvFileView;
    bool m_bUnicode;
    unsigned int m_uCharsLeft;
    union {
        const char *m_szData;
        const wchar_t *m_wszData;
    };
};
























// match: 0x013F75E0
// Asura_CfgFileReader::Platform_Create
Asura_CfgFileReader *Asura_CfgFileReader::Platform_Create()
{
    return new Asura_Platform_CfgFileReader();
}

// match: 0x013F7680
// Asura_Platform_CfgFileReader::Asura_Platform_CfgFileReader
Asura_Platform_CfgFileReader::Asura_Platform_CfgFileReader()
{
    m_hFile = NULL;
    m_pvFileView = NULL;
    m_bUnicode = false;
    m_uCharsLeft = 0;
}
// match: 0x013F7780
// Asura_Platform_CfgFileReader::~Asura_Platform_CfgFileReader
Asura_Platform_CfgFileReader::~Asura_Platform_CfgFileReader() { Close(); }



// match: 0x013F77F0
// Asura_Platform_CfgFileReader::Open
bool Asura_Platform_CfgFileReader::Open(const wchar_t *wszFilename)
{
    ASURA_ASSERT(!m_hFile, "");
    m_hFile = CreateFileW(wszFilename, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_READONLY | FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (!m_hFile)
    {
        return false;
    }

    m_uCharsLeft = GetFileSize(m_hFile, NULL);
    HANDLE hMapping = CreateFileMapping(m_hFile, NULL, PAGE_READONLY, 0, 0, NULL);
    if (m_uCharsLeft == INVALID_FILE_SIZE || !hMapping)
    {
        CloseHandle(m_hFile);
        m_hFile = NULL;
        return false;
    }

    m_pvFileView = MapViewOfFile(hMapping, FILE_MAP_READ, 0, 0, 0);
    CloseHandle(hMapping);
    if (!m_pvFileView)
    {
        CloseHandle(m_hFile);
        m_hFile = NULL;
        return false;
    }

    m_bUnicode = (*static_cast<const wchar_t *>(m_pvFileView) == 0xFEFF);
    if (m_bUnicode)
    {
        m_wszData = static_cast<const wchar_t *>(m_pvFileView);
        m_wszData++;
        m_uCharsLeft /= 2;
    }
    else
    {
        m_szData = static_cast<const char *>(m_pvFileView);
    }

    return true;
}







// match: 0x013F7A70
// Asura_Platform_CfgFileReader::ReadLine
Asura_CfgFileReader::READRES Asura_Platform_CfgFileReader::ReadLine(wchar_t *wszBfr, unsigned int uBfrSize)
{
    if (!m_uCharsLeft)
    {
        return READRES_EOF;
    }

    READRES eReadRes = READRES_OK;
    wchar_t *const wszEOB = wszBfr + (uBfrSize - 1);



    while (wszBfr < wszEOB)
    {
        const wchar_t wNext = m_bUnicode ? (*m_wszData++) : static_cast<wchar_t>(static_cast<unsigned char>(*m_szData++));
        if (!wNext)
        {
            ASURA_ASSERT(false, "Hit EOF unexpectedly");
            m_uCharsLeft = 0;
            eReadRes = READRES_EOF;
            break;
        }
        if (wNext == L'\r')
        {
            m_uCharsLeft--;
            continue;
        }
        else if (wNext == L'\n')
        {
            m_uCharsLeft--;
            break;
        }
        else
        {
            *wszBfr++ = wNext;
        }

        m_uCharsLeft--;
        if (!m_uCharsLeft)
        {
            break;
        }
    }

    *wszBfr++ = L'\0';

    return eReadRes;
}

// match: 0x013F7C90
// Asura_Platform_CfgFileReader::Close
void Asura_Platform_CfgFileReader::Close()
{
    if (m_hFile)
    {
        UnmapViewOfFile(m_pvFileView);
        CloseHandle(m_hFile);
        m_hFile = NULL;
    }
}
