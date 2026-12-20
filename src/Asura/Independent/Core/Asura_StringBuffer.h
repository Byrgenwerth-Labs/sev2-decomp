#pragma once

#include <stdarg.h>
#include <string.h>
#include "Core/Asura_String.h"

enum ASURA_FORMATSTRING_TYPE {
    ASURA_FORMATSTRING = 0
};

template <unsigned int BUFFER_SIZE>
class Asura_StringBuffer {
public:
    Asura_StringBuffer() { m_szData[0] = '\0'; }
    Asura_StringBuffer(const char *szStr);
    // match: 0x00CFBB00
    Asura_StringBuffer(const char *const szFormat, ASURA_FORMATSTRING_TYPE eFormatString, ...)
    {
        va_list xArgs;
        va_start(xArgs, eFormatString);
        Asura_PrintfToBfr(m_szData, szFormat, xArgs, BUFFER_SIZE, true);
        va_end(xArgs);
    }
    const char *GetString() const { return m_szData; }
    // match: 0x00CFBB70
    char *GetString() { return m_szData; }

    int GetLength() const
    {
        return static_cast<int>(strlen(m_szData));
    }

    unsigned int GetMaxLength() const { return BUFFER_SIZE; }
    bool IsBlank() const { return m_szData[0] == '\0'; }
    void MakeBlank() { m_szData[0] = '\0'; }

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
