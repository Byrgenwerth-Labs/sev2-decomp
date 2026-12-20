#pragma once

#include <stdarg.h>
#include <string.h>
#include "Core/Asura_String.h"

class Asura_Chunk_Stream;

template <unsigned int BUFFER_SIZE>
class Asura_StringBuffer {
public:
    Asura_StringBuffer() { m_szData[0] = '\0'; }
    Asura_StringBuffer(const char *szStr);
    const char *GetString() const { return m_szData; }
    char *GetString() { return m_szData; }

    int GetLength() const
    {
        return static_cast<int>(strlen(m_szData));
    }

    unsigned int GetMaxLength() const { return BUFFER_SIZE; }
    bool IsBlank() const { return m_szData[0] == '\0'; }
    void MakeBlank() { m_szData[0] = '\0'; }

    void operator=(const char *const szFrom)
    {
        Asura_PrintfToBfr(m_szData, "%s", BUFFER_SIZE, true, szFrom);
        m_szData[BUFFER_SIZE - 1] = '\0';
    }

    void operator+=(const char *const szString)
    {
        int iLen = GetLength();
        Asura_PrintfToBfr(m_szData + iLen, "%s", BUFFER_SIZE - iLen, true, szString);
        m_szData[BUFFER_SIZE - 1] = '\0';
    }

    int __cdecl CatPrint(const char *const szFormat, ...)
    {
        va_list xArgs;
        va_start(xArgs, szFormat);
        int iLen = GetLength();
        int iRet = static_cast<int>(Asura_PrintfToBfr(m_szData + iLen, szFormat, xArgs, BUFFER_SIZE - iLen, true));
        va_end(xArgs);
        return iRet;
    }

private:
    char m_szData[BUFFER_SIZE];
};

template <unsigned int BUFFER_SIZE>
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_StringBuffer<BUFFER_SIZE> &xStringBuffer)
{
    char szReadStringBuffer[BUFFER_SIZE];
    xStream.ReadString(szReadStringBuffer, BUFFER_SIZE);
    if (*reinterpret_cast<unsigned int *>(szReadStringBuffer) == 0x00FFFF00) { // RULE-EXCEPTION: R4, original reads 4-byte NULL_STRING_CHUNK sentinel from char buffer
        xStringBuffer.MakeBlank();
    } else {
        xStringBuffer = szReadStringBuffer;
    }
    return xStream;
}
