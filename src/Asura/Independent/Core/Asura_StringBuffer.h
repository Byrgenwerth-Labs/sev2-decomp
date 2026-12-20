#pragma once

#include <stdarg.h>
#include <string.h>
#include "Core/Asura_String.h"
#include "Core/Asura_Maths.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"

enum ASURA_FORMATSTRING_TYPE {
    ASURA_FORMATSTRING = 0
};

template <unsigned int uLength>
class Asura_StringBuffer {
public:
    Asura_StringBuffer();
    Asura_StringBuffer(const char *szString);
    // match: 0x00CFBB00
    Asura_StringBuffer(const char *const szFormat, ASURA_FORMATSTRING_TYPE eFormatString, ...)
    {
        va_list xArgs;
        va_start(xArgs, eFormatString);
        Asura_PrintfToBfr(m_szData, szFormat, xArgs, uLength, true);
        va_end(xArgs);
    }

    const char *GetString() const;
    // match: 0x00CFBB70
    char *GetString() { return m_szData; }

    int GetLength() const;
    unsigned int GetMaxLength() const;
    unsigned int GetHash() const;
    unsigned int GetHash_IgnoreExtension() const;
    bool IsBlank() const;
    void MakeBlank();

    char &operator[](const int iIndex);
    char operator[](const int iIndex) const;

    void operator=(const char *const szFrom);
    void operator+=(const char *const szSource);
    void operator+=(const int iValue);
    void operator+=(const unsigned int uValue);
    void operator+=(const float fValue);

    int CompareIgnoringExtension(const char *const szStringBuffer, const bool bIgnoreCase = true) const;
    bool EqualsIgnoringExtension(const char *const szOther, const bool bIgnoreCase = true) const;
    bool LessThanIgnoringExtension(const char *const szOther, const bool bIgnoreCase = true) const;
    bool GreaterThanIgnoringExtension(const char *const szOther, const bool bIgnoreCase = true) const;

    int Compare(const char *szStringBuffer, const bool bIgnoreCase = true) const;
    bool operator<(const char *const szBfr) const;
    bool operator>(const char *const szBfr) const;
    bool operator==(const char *const szBfr) const;
    bool operator!=(const char *const szBfr) const;

    bool StartsWith(const char *const szPrefix, const bool bIgnoreCase = true) const;
    bool EndsWith(const char *const szSuffix, const bool bIgnoreCase = true) const;
    bool Contains(const char *const szString, int *piPositionInString = NULL) const;
    void MakeLowercase();
    void MakeUppercase();

    bool SplitFilename(Asura_StringBuffer<uLength> *const pxPath, Asura_StringBuffer<uLength> *const pxFilename, Asura_StringBuffer<uLength> *const pxExtension) const;
    void RemovePrefix(const unsigned int uPrefixLength);
    void Truncate(const unsigned int uMaxLength);
    void StripWhitespace(const unsigned int uStripFlags);
    void ReplaceAllChars(const char cOld, const char cNew);

    void Copy(const char *const szFrom);
    void NCopy(const char *const szFrom, const unsigned int uMaxLength);
    void Cat(const char cChar);
    void Cat(const char *const szString);

    bool GetBoolValue(bool *const pbValue) const;
    bool GetFloatValue(float *const pfValue) const;
    bool GetIntValue(int *const piValue, const bool bForceHex = false) const;

    int FindChar(const char cChar) const;
    int ReverseFindChar(const char cChar) const;

    int VPrint(const char *const szFormat, char *&xArgs);
    int __cdecl Print(const char *const szFormat, ...);
    int __cdecl CatPrint(const char *const szFormat, ...);

private:
    char m_szData[uLength];
};






































// match: 0x013A2730
template <unsigned int uLength>
static Asura_StringBuffer<uLength> operator+(const Asura_StringBuffer<uLength> &xLhs, const char *szRhs)
{
    Asura_StringBuffer<uLength> xResult = xLhs;
    xResult += szRhs;
    return xResult;
}





// match: 0x013A1AE0
template <unsigned int uLength>
Asura_StringBuffer<uLength>::Asura_StringBuffer()
{
    m_szData[0] = '\0';
}







// match: 0x013A0E90
template <unsigned int uLength>
Asura_StringBuffer<uLength>::Asura_StringBuffer(const char *szString)
{
    Asura_PrintfToBfr(m_szData, "%s", uLength, true, szString);
}


























// match: 0x013A2DA0
template <unsigned int uLength>
const char *Asura_StringBuffer<uLength>::GetString() const
{
    return m_szData;
}







// match: 0x013A0F00
template <unsigned int uLength>
int Asura_StringBuffer<uLength>::GetLength() const
{
    return static_cast<int>(strlen(m_szData));
}








// match: 0x013A0F60
template <unsigned int uLength>
unsigned int Asura_StringBuffer<uLength>::GetMaxLength() const
{
    return uLength;
}





// match: 0x013A0FA0
template <unsigned int uLength>
unsigned int Asura_StringBuffer<uLength>::GetHash() const
{
    return Asura_GetHashID(m_szData);
}





// match: 0x013A1000
template <unsigned int uLength>
unsigned int Asura_StringBuffer<uLength>::GetHash_IgnoreExtension() const
{
    return Asura_GetHashID_IgnoreExtension(m_szData);
}





// match: 0x013A1060
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::IsBlank() const
{
    return m_szData[0] == '\0';
}





// match: 0x013A1D10
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::MakeBlank()
{
    m_szData[0] = '\0';
}




// match: 0x013A10B0
template <unsigned int uLength>
char &Asura_StringBuffer<uLength>::operator[](const int iIndex)
{
    ASURA_ASSERT(( ( iIndex >= 0 ) && ( iIndex < (int)uLength ) ), "");
    return m_szData[iIndex];
}





// match: 0x013A1210
template <unsigned int uLength>
char Asura_StringBuffer<uLength>::operator[](const int iIndex) const
{
    ASURA_ASSERT(( (iIndex >= 0 ) && ( iIndex < (int)uLength ) ), "");
    return m_szData[iIndex];
}






// match: 0x013A1BD0
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::operator=(const char *const szFrom)
{
    Asura_PrintfToBfr(m_szData, "%s", uLength, true, szFrom);
    m_szData[uLength - 1] = '\0';
}

// match: 0x013A1C40
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::operator+=(const char *const szSource)
{
    const int iLen = GetLength();
    Asura_PrintfToBfr(m_szData + iLen, "%s", uLength - iLen, true, szSource);
    m_szData[uLength - 1] = '\0';
}

// match: 0x013A1E60
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::operator+=(const int iValue)
{
    const int iLen = GetLength();
    Asura_PrintfToBfr(m_szData + iLen, "%d", uLength - iLen, true, iValue);
    m_szData[uLength - 1] = '\0';
}

template <unsigned int uLength>
void Asura_StringBuffer<uLength>::operator+=(const unsigned int uValue)
{
    const int iLen = GetLength();
    Asura_PrintfToBfr(m_szData + iLen, "%u", uLength - iLen, true, uValue);
    m_szData[uLength - 1] = '\0';
}

// match: 0x013A1DC0
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::operator+=(const float fValue)
{
    const int iLen = GetLength();
    Asura_PrintfToBfr(m_szData + iLen, "%.6f", uLength - iLen, true, fValue);
    m_szData[uLength - 1] = '\0';
}

// match: 0x013A12D0
template <unsigned int uLength>
int Asura_StringBuffer<uLength>::CompareIgnoringExtension(const char *const szStringBuffer, const bool bIgnoreCase) const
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
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::EqualsIgnoringExtension(const char *const szOther, const bool bIgnoreCase) const
{
    return CompareIgnoringExtension(szOther, bIgnoreCase) == 0;
}

// match: 0x013A1480
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::LessThanIgnoringExtension(const char *const szOther, const bool bIgnoreCase) const
{
    return CompareIgnoringExtension(szOther, bIgnoreCase) < 0;
}

// match: 0x013A14F0
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::GreaterThanIgnoringExtension(const char *const szOther, const bool bIgnoreCase) const
{
    return CompareIgnoringExtension(szOther, bIgnoreCase) > 0;
}

// match: 0x013A2890
template <unsigned int uLength>
int Asura_StringBuffer<uLength>::Compare(const char *szStringBuffer, const bool bIgnoreCase) const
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
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::operator>(const char *const szBfr) const
{
    return Compare(szBfr, true) > 0;
}

// match: 0x013A1560
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::operator<(const char *const szBfr) const
{
    return Compare(szBfr, true) < 0;
}

// match: 0x013A1640
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::operator==(const char *const szBfr) const
{
    return Compare(szBfr, true) == 0;
}

// match: 0x013A16B0
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::operator!=(const char *const szBfr) const
{
    return Compare(szBfr, true) != 0;
}

// match: 0x013A2970
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::StartsWith(const char *const szPrefix, const bool bIgnoreCase) const
{
    return Asura_StringUtil::StartsWith(m_szData, szPrefix, bIgnoreCase);
}

// match: 0x013A29E0
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::EndsWith(const char *const szSuffix, const bool bIgnoreCase) const
{
    return Asura_StringUtil::EndsWith(m_szData, szSuffix, bIgnoreCase);
}

// match: 0x013A2A50
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::Contains(const char *const szString, int *piPositionInString) const
{
    return Asura_StringUtil::Contains(m_szData, szString, piPositionInString);
}

// match: 0x013A2AB0
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::MakeLowercase()
{
    Asura_StringUtil::MakeLowercase(m_szData);
}

// match: 0x013A2B10
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::MakeUppercase()
{
    Asura_StringUtil::MakeUppercase(m_szData);
}

// match: 0x013A1710
// stop: incomplete: 8 bytes size diff
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::SplitFilename(Asura_StringBuffer<uLength> *const pxPath, Asura_StringBuffer<uLength> *const pxFilename, Asura_StringBuffer<uLength> *const pxExtension) const
{
    if (IsBlank()) {
        return false;
    }
    Asura_StringBuffer<uLength> xWorkspace;
    xWorkspace = *this;
    int i = xWorkspace.GetLength();
    for (; xWorkspace[i] != '.' && i != 0; --i) {
    }
    if (xWorkspace[i] == '.') {
        xWorkspace[i] = '\0';
        if (pxExtension != NULL) {
            *pxExtension = &xWorkspace[i + 1];
        }
    } else if (pxExtension != NULL) {
        pxExtension->MakeBlank();
    }
    i = xWorkspace.GetLength();
    for (; xWorkspace[i] != '\\' && xWorkspace[i] != '/' && i != 0; --i) {
    }
    if (pxFilename != NULL) {
        if (i == 0 && xWorkspace[i] != '\\' && xWorkspace[i] != '/') {
            *pxFilename = &xWorkspace[0];
        } else {
            *pxFilename = &xWorkspace[i + 1];
        }
    }
    if (pxPath != NULL) {
        if (xWorkspace[i] == '\\' || xWorkspace[i] == '/') {
            xWorkspace[i] = '\0';
            *pxPath = &xWorkspace[0];
        } else {
            pxPath->MakeBlank();
        }
    }
    return true;
}

// match: 0x013A1A60
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::Truncate(const unsigned int uMaxLength)
{
    const int iNewLength = Asura_Maths::Min<unsigned int>(uLength - 1, uMaxLength);
    m_szData[iNewLength] = '\0';
}







































































































































































// match: 0x013A1FF0
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::StripWhitespace(const unsigned int uStripFlags)
{
    unsigned int uNewLen;
    const char *szNewBfr = Asura_StringUtil::StripWhitespace(m_szData, uStripFlags, &uNewLen);

    ASURA_ASSERT(( szNewBfr != NULL ), "");

    ASURA_ASSERT(( uNewLen < uLength ), "");

    Asura_PrintfToBfr(m_szData, "%s", uNewLen + 1, true, szNewBfr);
    m_szData[uNewLen] = '\0';
}

// match: 0x013A2170
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::Copy(const char *const szFrom)
{
    *this = szFrom;
}

// match: 0x013A21D0
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::NCopy(const char *const szFrom, const unsigned int uMaxLength)
{
    const unsigned int uSize = Asura_Maths::Min<unsigned int>(uMaxLength + 1, uLength);
    Asura_PrintfToBfr(m_szData, "%s", uSize, true, szFrom);
    m_szData[uLength - 1] = '\0';
}

// match: 0x013A2320
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::Cat(const char *const szString)
{
    *this += szString;
}

// match: 0x013A2280
template <unsigned int uLength>
void Asura_StringBuffer<uLength>::Cat(const char cChar)
{
    char szString[2] = { cChar, '\0' };
    *this += szString;
}

// match: 0x013A2380
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::GetBoolValue(bool *const pbValue) const
{
    return Asura_StringUtil::GetBoolValue(m_szData, pbValue);
}

// match: 0x013A23E0
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::GetFloatValue(float *const pfValue) const
{
    return Asura_StringUtil::GetFloatValue(m_szData, pfValue);
}

// match: 0x013A2440
template <unsigned int uLength>
bool Asura_StringBuffer<uLength>::GetIntValue(int *const piValue, const bool bForceHex) const
{
    return Asura_StringUtil::GetIntValue(m_szData, piValue, bForceHex);
}

// match: 0x013A24B0
template <unsigned int uLength>
int Asura_StringBuffer<uLength>::FindChar(const char cChar) const
{
    for (unsigned int i = 0; i < uLength; ++i) {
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
template <unsigned int uLength>
int Asura_StringBuffer<uLength>::ReverseFindChar(const char cChar) const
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

// match: 0x013A30B0
template <unsigned int uLength>
int Asura_StringBuffer<uLength>::VPrint(const char *const szFormat, char *&xArgs)
{
    const int iLen = static_cast<int>(Asura_PrintfToBfr(m_szData, szFormat, xArgs, uLength, true));
    return iLen;
}

// match: 0x013A25F0
template <unsigned int uLength>
int __cdecl Asura_StringBuffer<uLength>::Print(const char *const szFormat, ...)
{
    va_list xArgs;
    va_start(xArgs, szFormat);
    const int iLen = VPrint(szFormat, xArgs);
    va_end(xArgs);
    return iLen;
}

// match: 0x013A26A0
template <unsigned int uLength>
int __cdecl Asura_StringBuffer<uLength>::CatPrint(const char *const szFormat, ...)
{
    va_list xArgs;
    va_start(xArgs, szFormat);
    const int iLen = GetLength();
    const int iRet = static_cast<int>(Asura_PrintfToBfr(m_szData + iLen, szFormat, xArgs, uLength - iLen, true));
    va_end(xArgs);
    return iRet;
}

// match: 0x013A2B70
template <unsigned int uLength>
Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_StringBuffer<uLength> &xStringBuffer)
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
template <unsigned int uLength>
Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_StringBuffer<uLength> &xStringBuffer)
{
    char szReadStringBuffer[uLength];
    xStream.ReadString(szReadStringBuffer, uLength);
    if (*reinterpret_cast<unsigned int *>(szReadStringBuffer) == 0x00FFFF00u) { // RULE-EXCEPTION: R4, blank string sentinel
        xStringBuffer.MakeBlank();
    } else {
        xStringBuffer = szReadStringBuffer;
    }
    return xStream;
}
