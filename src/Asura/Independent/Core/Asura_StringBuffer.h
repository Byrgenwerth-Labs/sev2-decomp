#pragma once
#include <stdarg.h>
#include <string.h>
#include "Core/Asura_String.h"
// guess: ASURA_FORMATSTRING_TYPE: read by 3 modules; narrowest common header (716 readers)
// pdbx: 0x27E0, 4 bytes
enum ASURA_FORMATSTRING_TYPE {
    ASURA_FORMATSTRING = 0,
};

// pdbx: class template (8 instances in PDB)
template <unsigned int BUFFER_SIZE>
class Asura_StringBuffer {
public:
    Asura_StringBuffer();
    Asura_StringBuffer(const char *);
    Asura_StringBuffer(const char *const, ASURA_FORMATSTRING_TYPE, ...);
    char *GetString();
    const char *GetString() const;
    int GetLength() const;
    unsigned int GetMaxLength() const;
    unsigned int GetHash() const;
    unsigned int GetHash_IgnoreExtension() const;
    bool IsBlank() const;
    void MakeBlank();
    void operator=(const char *const szFrom);
    char &operator[](const int);
    char operator[](const int) const;
    void operator+=(const char *const);
    void operator+=(const int);
    void operator+=(const unsigned int);
    void operator+=(const float);
    int CompareIgnoringExtension(const char *const, const bool) const;
    bool EqualsIgnoringExtension(const char *const, const bool) const;
    bool LessThanIgnoringExtension(const char *const, const bool) const;
    bool GreaterThanIgnoringExtension(const char *const, const bool) const;
    int Compare(const char *, const bool) const;
    bool operator<(const char *const) const;
    bool operator>(const char *const) const;
    bool operator==(const char *const) const;
    bool operator!=(const char *const) const;
    bool StartsWith(const char *const, const bool) const;
    bool EndsWith(const char *const, const bool) const;
    bool Contains(const char *const, int *) const;
    void MakeLowercase();
    void MakeUppercase();
    bool SplitFilename(Asura_StringBuffer<BUFFER_SIZE> *const, Asura_StringBuffer<BUFFER_SIZE> *const, Asura_StringBuffer<BUFFER_SIZE> *const) const;
    void RemovePrefix(const unsigned int);
    void Truncate(const unsigned int);
    void StripWhitespace(const unsigned int);
    void ReplaceAllChars(const char, const char);
    void Copy(const char *const);
    void NCopy(const char *const, const unsigned int);
    void Cat(const char *const);
    void Cat(const char);
    bool GetBoolValue(bool *const) const;
    bool GetFloatValue(float *const) const;
    bool GetIntValue(int *const, const bool) const;
    int FindChar(const char) const;
    int ReverseFindChar(const char) const;
    int VPrint(const char *const, char *&);
    int __cdecl Print(const char *const, ...);
    int __cdecl CatPrint(const char *const, ...);
private:
    /* 0x0000 */ char m_szData[BUFFER_SIZE];
};










































































template <unsigned int BUFFER_SIZE>
inline Asura_StringBuffer<BUFFER_SIZE>::Asura_StringBuffer()
{
    m_szData[0] = '\0';
}






















// match: 0x00CFBB00
template <unsigned int BUFFER_SIZE>
inline Asura_StringBuffer<BUFFER_SIZE>::Asura_StringBuffer(const char *const szFormat, ASURA_FORMATSTRING_TYPE eFormatString, ...)
{
    va_list xArgs;
    va_start(xArgs, eFormatString);
    Asura_PrintfToBfr(m_szData, szFormat, xArgs, BUFFER_SIZE, true);
    va_end(xArgs);
}

// match: 0x00CFBB70
template <unsigned int BUFFER_SIZE>
inline char *Asura_StringBuffer<BUFFER_SIZE>::GetString()
{
    return m_szData;
}


template <unsigned int BUFFER_SIZE>
inline const char *Asura_StringBuffer<BUFFER_SIZE>::GetString() const
{
    return m_szData;
}








template <unsigned int BUFFER_SIZE>
inline int Asura_StringBuffer<BUFFER_SIZE>::GetLength() const
{
    return static_cast<int>(strlen(m_szData));
}









template <unsigned int BUFFER_SIZE>
inline unsigned int Asura_StringBuffer<BUFFER_SIZE>::GetMaxLength() const
{
    return BUFFER_SIZE;
}




























template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::IsBlank() const
{
    return m_szData[0] == '\0';
}






template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::MakeBlank()
{
    m_szData[0] = '\0';
}































template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::operator=(const char *const szFrom)
{
    Asura_PrintfToBfr(m_szData, "%s", BUFFER_SIZE, true, szFrom);

    m_szData[BUFFER_SIZE - 1] = '\0';
}







template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::operator+=(const char *const szString)
{
    int iLen = GetLength();
    Asura_PrintfToBfr(m_szData + iLen, "%s", BUFFER_SIZE - iLen, true, szString);

    m_szData[BUFFER_SIZE - 1] = '\0';
}










































































































































































































































































































































































































































































































































template <unsigned int BUFFER_SIZE>
inline int Asura_StringBuffer<BUFFER_SIZE>::VPrint(const char *const szFormat, va_list &xArgs)
{
    const int iLen = Asura_PrintfToBfr(m_szData, szFormat, xArgs, BUFFER_SIZE, true);
    return iLen;
}





















template <unsigned int BUFFER_SIZE>
inline int __cdecl Asura_StringBuffer<BUFFER_SIZE>::CatPrint(const char *const szFormat, ...)
{
    va_list xArgs;
    va_start(xArgs, szFormat);

    int iLen = GetLength();
    int iRet = static_cast<int>(Asura_PrintfToBfr(m_szData + iLen, szFormat, xArgs, BUFFER_SIZE - iLen, true));

    va_end(xArgs);
    return iRet;
}

class Asura_Chunk_Stream;

template <unsigned int BUFFER_SIZE>
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_StringBuffer<BUFFER_SIZE> &xStringBuffer)
{
    char szReadStringBuffer[BUFFER_SIZE];
    xStream.ReadString(szReadStringBuffer, BUFFER_SIZE);
    if (szReadStringBuffer[0] == '\0') {
        xStringBuffer.MakeBlank();
    } else {
        xStringBuffer = szReadStringBuffer;
    }
    return xStream;
}
