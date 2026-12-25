#pragma once
#include <stdarg.h>
#include <string.h>
#include "Core/Asura_String.h"
#include "Core/Asura_Maths.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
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
    int CompareIgnoringExtension(const char *const, const bool bIgnoreCase = true) const;
    bool EqualsIgnoringExtension(const char *const, const bool bIgnoreCase = true) const;
    bool LessThanIgnoringExtension(const char *const, const bool bIgnoreCase = true) const;
    bool GreaterThanIgnoringExtension(const char *const, const bool bIgnoreCase = true) const;
    int Compare(const char *, const bool bIgnoreCase = true) const;
    bool operator<(const char *const) const;
    bool operator>(const char *const) const;
    bool operator==(const char *const) const;
    bool operator!=(const char *const) const;
    bool StartsWith(const char *const, const bool bIgnoreCase = true) const;
    bool EndsWith(const char *const, const bool bIgnoreCase = true) const;
    bool Contains(const char *const, int * = NULL) const;
    void MakeLowercase();
    void MakeUppercase();
    bool SplitFilename(Asura_StringBuffer<BUFFER_SIZE> *const, Asura_StringBuffer<BUFFER_SIZE> *const, Asura_StringBuffer<BUFFER_SIZE> *const) const;
    void RemovePrefix(const unsigned int);
    void Truncate(const unsigned int);
    void StripWhitespace(const unsigned int);
    void ReplaceAllChars(const char cSearch, const char cReplace);
    void Copy(const char *const);
    void NCopy(const char *const, const unsigned int);
    void Cat(const char *const);
    void Cat(const char);
    bool GetBoolValue(bool *const) const;
    bool GetFloatValue(float *const) const;
    bool GetIntValue(int *const, const bool = false) const;
    int FindChar(const char) const;
    int ReverseFindChar(const char) const;
    int VPrint(const char *const, char *&);
    int __cdecl Print(const char *const, ...);
    int __cdecl CatPrint(const char *const, ...);
private:
    /* 0x0000 */ char m_szData[BUFFER_SIZE];
};


























































// match: 0x013A2730
template <unsigned int BUFFER_SIZE>
static Asura_StringBuffer<BUFFER_SIZE> operator+(const Asura_StringBuffer<BUFFER_SIZE> &xLhs, const char *szRhs)
{
    Asura_StringBuffer<BUFFER_SIZE> xResult = xLhs;
    xResult += szRhs;
    return xResult;
}




// match: 0x00D610C0
template <unsigned int BUFFER_SIZE>
inline Asura_StringBuffer<BUFFER_SIZE>::Asura_StringBuffer()
{
    m_szData[0] = '\0';
}








// match: 0x013A0E90
template <unsigned int BUFFER_SIZE>
inline Asura_StringBuffer<BUFFER_SIZE>::Asura_StringBuffer(const char *szString)
{
    Asura_PrintfToBfr(m_szData, "%s", BUFFER_SIZE, true, szString);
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

// match: 0x01049C30
template <unsigned int BUFFER_SIZE>
inline const char *Asura_StringBuffer<BUFFER_SIZE>::GetString() const
{
    return m_szData;
}







// match: 0x00D16560
template <unsigned int BUFFER_SIZE>
inline int Asura_StringBuffer<BUFFER_SIZE>::GetLength() const
{
    return static_cast<int>(strlen(m_szData));
}








// match: 0x013A0F60
template <unsigned int BUFFER_SIZE>
inline unsigned int Asura_StringBuffer<BUFFER_SIZE>::GetMaxLength() const
{
    return BUFFER_SIZE;
}






// match: 0x013A0FA0
template <unsigned int BUFFER_SIZE>
inline unsigned int Asura_StringBuffer<BUFFER_SIZE>::GetHash() const
{
    return Asura_GetHashID(m_szData);
}

// match: 0x013A1000
template <unsigned int BUFFER_SIZE>
inline unsigned int Asura_StringBuffer<BUFFER_SIZE>::GetHash_IgnoreExtension() const
{
    return Asura_GetHashID_IgnoreExtension(m_szData);
}








// match: 0x00F5A8C0
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::IsBlank() const
{
    return m_szData[0] == '\0';
}





// match: 0x00C64D00
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::MakeBlank()
{
    m_szData[0] = '\0';
}





// match: 0x013A10B0
template <unsigned int uLength>
inline char &Asura_StringBuffer<uLength>::operator[](const int iIndex)
{
    ASURA_ASSERT(( ( iIndex >= 0 ) && ( iIndex < (int)uLength ) ), "");
    return m_szData[iIndex];
}





// match: 0x013A1210
template <unsigned int uLength>
inline char Asura_StringBuffer<uLength>::operator[](const int iIndex) const
{
    ASURA_ASSERT(( (iIndex >= 0 ) && ( iIndex < (int)uLength ) ), "");
    return m_szData[iIndex];
}









// match: 0x00C64D40
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::operator=(const char *const szFrom)
{
    Asura_PrintfToBfr(m_szData, "%s", BUFFER_SIZE, true, szFrom);

    m_szData[BUFFER_SIZE - 1] = '\0';
}






// match: 0x00D16440
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::operator+=(const char *const szSource)
{
    const int iLen = GetLength();
    Asura_PrintfToBfr(m_szData + iLen, "%s", BUFFER_SIZE - iLen, true, szSource);

    m_szData[BUFFER_SIZE - 1] = '\0';
}







// match: 0x013A1E60
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::operator+=(const int iValue)
{
    const int iLen = GetLength();
    Asura_PrintfToBfr(m_szData + iLen, "%d", BUFFER_SIZE - iLen, true, iValue);
    m_szData[BUFFER_SIZE - 1] = '\0';
}
// match: 0x01049AD0
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::operator+=(const unsigned int uValue)
{
    const int iLen = GetLength();
    Asura_PrintfToBfr(m_szData + iLen, "%u", BUFFER_SIZE - iLen, true, uValue);
    m_szData[BUFFER_SIZE - 1] = '\0';
}

// match: 0x013A1DC0
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::operator+=(const float fValue)
{
    const int iLen = GetLength();
    Asura_PrintfToBfr(m_szData + iLen, "%.6f", BUFFER_SIZE - iLen, true, fValue);
    m_szData[BUFFER_SIZE - 1] = '\0';
}

// match: 0x013A12D0
template <unsigned int BUFFER_SIZE>
inline int Asura_StringBuffer<BUFFER_SIZE>::CompareIgnoringExtension(const char *const szStringBuffer, const bool bIgnoreCase) const
{
    const int iLen = GetLength();
    for (int i = iLen - 1; i >= 0; --i) {
        if (m_szData[i] == '.') {
            if (bIgnoreCase) {
                return strnicmp(m_szData, szStringBuffer, i + 1);
            } else {
                return strncmp(m_szData, szStringBuffer, i + 1);
            }
        }
    }
    if (bIgnoreCase) {
        return stricmp(m_szData, szStringBuffer);
    } else {
        return strcmp(m_szData, szStringBuffer);
    }
}

// match: 0x013A1410
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::EqualsIgnoringExtension(const char *const szOther, const bool bIgnoreCase) const
{
    return CompareIgnoringExtension(szOther, bIgnoreCase) == 0;
}

// match: 0x013A1480
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::LessThanIgnoringExtension(const char *const szOther, const bool bIgnoreCase) const
{
    return CompareIgnoringExtension(szOther, bIgnoreCase) < 0;
}

// match: 0x013A14F0
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::GreaterThanIgnoringExtension(const char *const szOther, const bool bIgnoreCase) const
{
    return CompareIgnoringExtension(szOther, bIgnoreCase) > 0;
}

// match: 0x013A2890
template <unsigned int BUFFER_SIZE>
inline int Asura_StringBuffer<BUFFER_SIZE>::Compare(const char *szStringBuffer, const bool bIgnoreCase) const
{
    if (!m_szData[0]) {
        if (szStringBuffer == NULL || !*szStringBuffer) {
            return 0;
        } else {
            return -1;
        }
    } else if (szStringBuffer == NULL || !*szStringBuffer) {
        return 1;
    }
    if (bIgnoreCase) {
        return stricmp(m_szData, szStringBuffer);
    } else {
        return strcmp(m_szData, szStringBuffer);
    }
}

// match: 0x013A15D0
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::operator>(const char *const szBfr) const
{
    return Compare(szBfr, true) > 0;
}

// match: 0x013A1560
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::operator<(const char *const szBfr) const
{
    return Compare(szBfr, true) < 0;
}

// match: 0x013A1640
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::operator==(const char *const szBfr) const
{
    return Compare(szBfr, true) == 0;
}

// match: 0x013A16B0
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::operator!=(const char *const szBfr) const
{
    return Compare(szBfr, true) != 0;
}

// match: 0x013A2970
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::StartsWith(const char *const szPrefix, const bool bIgnoreCase) const
{
    return Asura_StringUtil::StartsWith(m_szData, szPrefix, bIgnoreCase);
}

// match: 0x013A29E0
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::EndsWith(const char *const szSuffix, const bool bIgnoreCase) const
{
    return Asura_StringUtil::EndsWith(m_szData, szSuffix, bIgnoreCase);
}

// match: 0x013A2A50
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::Contains(const char *const szString, int *piPositionInString) const
{
    return Asura_StringUtil::Contains(m_szData, szString, piPositionInString);
}

// match: 0x013A2AB0
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::MakeLowercase()
{
    Asura_StringUtil::MakeLowercase(m_szData);
}

// match: 0x013A2B10
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::MakeUppercase()
{
    Asura_StringUtil::MakeUppercase(m_szData);
}

// match: 0x013A1710
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::SplitFilename(Asura_StringBuffer<BUFFER_SIZE> *const pxPath, Asura_StringBuffer<BUFFER_SIZE> *const pxFilename, Asura_StringBuffer<BUFFER_SIZE> *const pxExtension) const
{
    if (IsBlank()) {
        return false;
    }
    Asura_StringBuffer<BUFFER_SIZE> xWorkspace;
    xWorkspace = *this;
    int i = xWorkspace.GetLength();
    for (; xWorkspace[i] != '.' && i != 0; --i);
    if (xWorkspace[i] == '.') {
        xWorkspace[i] = '\0';
        if (pxExtension != NULL) {
            *pxExtension = &xWorkspace[i + 1];
        }
    } else if (pxExtension != NULL) {
        pxExtension->MakeBlank();
    }
    i = xWorkspace.GetLength();
    for (; xWorkspace[i] != '\\' && xWorkspace[i] != '/' && i != 0; --i);
    if (pxFilename != NULL) {
        if (i == 0 && xWorkspace[i] != '\\' && xWorkspace[i] != '/') {
            *pxFilename = &xWorkspace[0];
        } else {
            *pxFilename = &xWorkspace[i + 1];
        }
    }
    if (xWorkspace[i] == '\\' || xWorkspace[i] == '/') {
        if (pxPath != NULL) {
            xWorkspace[i] = '\0';
            *pxPath = &xWorkspace[0];
        }
    }
    return true;
}






// match: 0x013A1A60
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::Truncate(const unsigned int uMaxLength)
{
    const int iNewLength = Asura_Maths::Min<unsigned int>(BUFFER_SIZE - 1, uMaxLength);
    m_szData[iNewLength] = '\0';
}























































































































































// match: 0x013A1FF0
template <unsigned int uLength>
inline void Asura_StringBuffer<uLength>::StripWhitespace(const unsigned int uStripFlags)
{
    unsigned int uNewLen;
    const char *szNewBfr = Asura_StringUtil::StripWhitespace(m_szData, uStripFlags, &uNewLen);

    ASURA_ASSERT(( szNewBfr != NULL ), "");

    ASURA_ASSERT(( uNewLen < uLength ), "");

    Asura_PrintfToBfr(m_szData, "%s", uNewLen + 1, true, szNewBfr);
    m_szData[uNewLen] = '\0';
}

// match: 0x010B5960
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::ReplaceAllChars(const char cSearch, const char cReplace)
{
    Asura_StringUtil::ReplaceAllChars(m_szData, cSearch, cReplace);
}

// match: 0x013A2170
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::Copy(const char *const szFrom)
{
    *this = szFrom;
}

// match: 0x013A21D0
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::NCopy(const char *const szFrom, const unsigned int uMaxLength)
{
    const unsigned int uSize = Asura_Maths::Min<unsigned int>(uMaxLength + 1, BUFFER_SIZE);
    Asura_PrintfToBfr(m_szData, "%s", uSize, true, szFrom);
    m_szData[BUFFER_SIZE - 1] = '\0';
}

// match: 0x013A2320
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::Cat(const char *const szString)
{
    *this += szString;
}

// match: 0x013A2280
template <unsigned int BUFFER_SIZE>
inline void Asura_StringBuffer<BUFFER_SIZE>::Cat(const char cChar)
{
    char szString[2];
    szString[0] = cChar;
    szString[1] = '\0';
    *this += szString;
}

// match: 0x013A2380
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::GetBoolValue(bool *const pbValue) const
{
    return Asura_StringUtil::GetBoolValue(m_szData, pbValue);
}

// match: 0x013A23E0
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::GetFloatValue(float *const pfValue) const
{
    return Asura_StringUtil::GetFloatValue(m_szData, pfValue);
}

// match: 0x013A2440
template <unsigned int BUFFER_SIZE>
inline bool Asura_StringBuffer<BUFFER_SIZE>::GetIntValue(int *const piValue, const bool bForceHex) const
{
    return Asura_StringUtil::GetIntValue(m_szData, piValue, bForceHex);
}

// match: 0x013A24B0
template <unsigned int BUFFER_SIZE>
inline int Asura_StringBuffer<BUFFER_SIZE>::FindChar(const char cChar) const
{
    for (unsigned int i = 0; i < BUFFER_SIZE; ++i) {
        if (m_szData[i] == cChar) {
            return i;
        }
        if (m_szData[i] == '\0') {
            return -1;
        }
    }
    return -1;
}

// match: 0x013A2540
template <unsigned int BUFFER_SIZE>
inline int Asura_StringBuffer<BUFFER_SIZE>::ReverseFindChar(const char cChar) const
{
    const int iLen = GetLength();
    if (iLen == 0) {
        return -1;
    }
    for (int i = iLen - 1; i >= 0; --i) {
        if (m_szData[i] == cChar) {
            return i;
        }
    }
    return -1;
}






















































// match: 0x00D60EA0
template <unsigned int BUFFER_SIZE>
inline int Asura_StringBuffer<BUFFER_SIZE>::VPrint(const char *const szFormat, va_list &xArgs)
{
    const int iLen = Asura_PrintfToBfr(m_szData, szFormat, xArgs, BUFFER_SIZE, true);
    return iLen;
}





// match: 0x0140A9C0
template<unsigned int BUFFER_SIZE>
inline int __cdecl Asura_StringBuffer<BUFFER_SIZE>::Print(const char *const szFormat, ...)
{
    va_list xArgs;
    va_start(xArgs, szFormat);
    int iRet = VPrint(szFormat, xArgs);
    va_end(xArgs);
    return iRet;
}
















// match: 0x00D164D0
template <unsigned int BUFFER_SIZE>
inline int __cdecl Asura_StringBuffer<BUFFER_SIZE>::CatPrint(const char *const szFormat, ...)
{
    va_list xArgs;
    va_start(xArgs, szFormat);

    const int iCurrentLength = GetLength();
    const int iNewLength = static_cast<int>(Asura_PrintfToBfr(m_szData + iCurrentLength, szFormat, xArgs, BUFFER_SIZE - iCurrentLength, true));

    va_end(xArgs);
    return iNewLength;
}




// match: 0x013A2B70
template <unsigned int BUFFER_SIZE>
inline Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_StringBuffer<BUFFER_SIZE> &xStringBuffer)
{
    if (!xStringBuffer.IsBlank()) {
        int iZero = 0;
        xStream.Write(xStringBuffer.GetLength() + 1, xStringBuffer.GetString());
        const int iNumPadBytes = 4 - ((xStringBuffer.GetLength() + 1) % 4u);
        if (iNumPadBytes < 4) {
            xStream.Write(iNumPadBytes, &iZero);
        }
    } else {
        return xStream << 0x00FFFF00;
    }
    return xStream;
}

// match: 0x013A2CB0
template <unsigned int BUFFER_SIZE>
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_StringBuffer<BUFFER_SIZE> &xStringBuffer)
{
    char szReadStringBuffer[BUFFER_SIZE];
    xStream.ReadString(szReadStringBuffer, BUFFER_SIZE);
    if (*reinterpret_cast<unsigned int *>(szReadStringBuffer) == 0x00FFFF00u) { // RULE-EXCEPTION: R4, blank string sentinel
        xStringBuffer.MakeBlank();
    } else {
        xStringBuffer = szReadStringBuffer;
    }
    return xStream;
}
