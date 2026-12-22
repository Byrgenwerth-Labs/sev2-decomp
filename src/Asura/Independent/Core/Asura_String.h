#pragma once

#include <wchar.h>
#include "Core/Asura_Hash.h"
class Asura_Vector_3;
class Asura_String;

class Asura_StringUtil {
public:
    enum {
        STRIP_LEADING = 1,
        STRIP_TRAILING = 2,
        STRIP_BOTH_ENDS = 3
    };

    static bool GetBoolValue(const wchar_t *szToConvert, bool *pbValue);
    static bool GetBoolValue(const char *szToConvert, bool *pbValue);
    static bool GetFloatValue(const wchar_t *szToConvert, float *pfValue);
    static bool GetFloatValue(const char *szToConvert, float *pfValue);
    static bool GetIntValue(const wchar_t *szToConvert, int *piValue, bool bForceHex = false);
    static bool GetIntValue(const char *szToConvert, int *piValue, bool bForceHex = false);


    static void ToString(const Asura_Vector_3 &xValue, Asura_String &xString);
    static void ToString(float fValue, const char *szFormatString, Asura_String &xString);
    static void ToString(float fValue, Asura_String &xString);
    static void ToString(unsigned int uValue, const char *szFormatString, Asura_String &xString);
    static void ToString(unsigned int uValue, Asura_String &xString);
    static void ToString(int iValue, Asura_String &xString);
    static void ToString(unsigned __int64 ulValue, Asura_String &xString);
    static void ToString(__int64 lValue, Asura_String &xString);
    static void ToFriendlyByteString(unsigned int uValue, Asura_String &xString);
    static void Reverse(char *szString);
    static const wchar_t *StripWhitespace(const wchar_t *wszBfr, unsigned int uStripFlags, unsigned int *puNewLen);
    static wchar_t *StripWhitespace(wchar_t *wszBfr, unsigned int uStripFlags);
    static const char *StripWhitespace(const char *szBfr, unsigned int uStripFlags, unsigned int *puNewLen);
    static char *StripWhitespace(char *szBfr, unsigned int uStripFlags);
    static wchar_t *Duplicate(const wchar_t *wszBfr);
    static char *Duplicate(const char *szBfr);
    static const wchar_t *StripQuotes(const wchar_t *wszBfr, unsigned int *puNewLen);
    static wchar_t *StripQuotes(wchar_t *wszBfr);
    static const char *StripQuotes(const char *szBfr, unsigned int *puNewLen);
    static char *StripQuotes(char *szBfr);
    static bool StripExtension(char *szString);
    static bool StripPath(char *szString);
    static bool ReplaceExtension(char *szString, const char *szNewExtension, const unsigned int uBufferSize);
    static char *Replace(const char *szOriginal, unsigned int uToReplaceStart, unsigned int uToReplaceLen, const char *szReplacementText);
    static char *Replace(const char *szOriginal, const char *szToReplace, const char *szReplacementText);
    static void ReplaceAllChars(wchar_t *const wszString, const wchar_t wcSearch, const wchar_t wcReplace);
    static void ReplaceAllChars(char *const szString, const char cSearch, const char cReplace);
    static bool StartsWith(const char *szString, const char *szPrefix, bool bIgnoreCase);
    static bool EndsWith(const char *szString, const char *szSuffix, bool bIgnoreCase);
    static bool CompareAgainstWildcardString(const char *szString, const char *szWildcard, bool bIgnoreCase);
    static bool Contains(const wchar_t *wszString, const wchar_t *wszFindString, int *piPositionInString = NULL);
    static bool Contains(const char *szString, const char *szFindString, int *piPositionInString = NULL);
    static bool Contains_CaseInsensitive(const wchar_t *wszString, const wchar_t *wszFindString, int *piPositionInString = NULL);
    static bool Contains_CaseInsensitive(const char *szString, const char *szFindString, int *piPositionInString = NULL);
    static void MakeLowercase(char *szString);
    static void MakeUppercase(char *szString);
    static bool FindStringPartByIndex(const char *szString, const char *szSeparator, unsigned int uSeparatorLen, unsigned int uStringPartIndex, unsigned int &uStringPartStart, unsigned int &uStringPartLen);
    static bool FindStringPartByIndex(const char *szString, const char cSeparator, unsigned int uStringPartIndex, unsigned int &uStringPartStart, unsigned int &uStringPartLength);
    static bool FindStringPartByIndex(const wchar_t *wszString, const wchar_t wcSeparator, unsigned int uStringPartIndex, unsigned int &uStringPartStart, unsigned int &uStringPartLength);
    static unsigned int CountInstancesOfCharacter(const char *szString, const char cCharacter);
    static unsigned int CountInstancesOfCharacter(const wchar_t *wszString, const wchar_t wcCharacter);
    static unsigned int CountInstancesOfString(const char *szToSearch, const char *szToFind);






































































































































    // match: 0x00BB27E0
    static unsigned int GetLength(const char *szString) { return strlen(szString); }
    // match: 0x00CE8180
    static unsigned int GetLength(const wchar_t *wszString) { return wcslen(wszString); }
    static bool IsEmpty(const wchar_t *);
    static bool IsEmpty(const char *);
    static bool StringContainsTokens(const Asura_String &xString, const Asura_String &xTokens);
    static int Compare(const wchar_t *wszString1, const wchar_t *wszString2, bool bIgnoreCase);
    static int Compare(const char *szString1, const char *szString2, bool bIgnoreCase);
    static unsigned int Copy(wchar_t *wszDest, const wchar_t *wszSource, unsigned int uDestLen);
    static unsigned int Copy(char *szDest, const char *szSource, unsigned int uDestLen);
    static unsigned int Concatenate(wchar_t *wszDest, const wchar_t *wszSource, unsigned int uDestLen);
    static unsigned int Concatenate(char *szDest, const char *szSource, unsigned int uDestLen);
    static unsigned int UTF16ToUTF8(const wchar_t *wszSource, char *szDestination, unsigned int uDestLen);
    static unsigned int UTF8ToUTF16(const char *szSource, wchar_t *wszDestination, unsigned int uDestLen);
    static unsigned int GetBytesForUTF8(const wchar_t *wszSource);
    static unsigned int GetLengthFromUTF8(const char *szSource);
    template <typename T> static bool GetIntegralValue(const char *szString, T *ptValue, const bool bForceHex = false);
};
unsigned int Asura_PrintfToBfr(char *szBfr, const char *szFormat, va_list xArgs, unsigned int uMaxChars, bool bForceNul);
unsigned int Asura_PrintfToBfr(wchar_t *wszBfr, const wchar_t *wszFormat, va_list xArgs, unsigned int uMaxChars, bool bForceNul);
unsigned int Asura_PrintfToBfr(char *szBfr, const char *szFormat, unsigned int uMaxChars, bool bForceNul, ...);
unsigned int Asura_PrintfToBfr(wchar_t *wszBfr, const wchar_t *wszFormat, unsigned int uMaxChars, bool bForceNul, ...);
Asura_String operator+(const Asura_String &xLhs, const Asura_String &xRhs);




























class Asura_String {
public:

    // match: 0x00B8CB30
    Asura_String()
    {
        Buffer = NULL;
        LengthInCharacters = 0;
        MemoryAllocatedInBytes = 0;
    }
    // match: 0x00C058F0
    Asura_String(const Asura_String &string)
    {
        AssignFrom(string);
    }
    // match: 0x00B8F9B0
    Asura_String(const char *string)
    {
        AssignFrom(string);
    }
    // match: 0x00C05950
    Asura_String(const char *string, unsigned int uLen)
    {
        Buffer = NULL;
        LengthInCharacters = 0;
        MemoryAllocatedInBytes = 0;
        if (string != NULL && uLen != 0) {

            Append(string, uLen);
        }
    }
    // match: 0x00B8FA10
    ~Asura_String()
    {
        MakeNull();
    }
    int *IntCopy(int *) const;
    // match: 0x00B71BF0
    char *GetString()
    {
        return Buffer;
    }
    // match: 0x00B73590
    const char *GetString() const {
        return Buffer;
    }























    // match: 0x00C1E130
    int GetLength() const
    {
        return LengthInCharacters;
    }
    // match: 0x00C62880
    int GetSizeInBytes() const
    {
        return MemoryAllocatedInBytes;
    }
    // match: 0x00C628C0
    int GetSizeInInts() const
    {
        if (IsNull())
        {
            return 1;
        }
        else
        {
            return (GetSizeInBytes() + 3) / 4;
        }
    }
    // match: 0x00C23AE0
    unsigned int GetHash() const
    {
        return Asura_GetHashID(Buffer);
    }
    // match: 0x00F89FC0
    unsigned int GetHash_IgnoreExtension() const
    {
        return Asura_GetHashID_IgnoreExtension(Buffer);
    }
    // match: 0x00C05B30
    bool IsNull() const
    {
        return MemoryAllocatedInBytes == 0;
    }
    // match: 0x00B8CD40
    void MakeNull()
    {
        if (Buffer != NULL) {
            delete[] Buffer;
            Buffer = NULL;
        }
        MemoryAllocatedInBytes = 0;
        LengthInCharacters = 0;
    }


    // match: 0x00C1B460
    bool IsBlank() const
    {
        if (Buffer != NULL) {

            return Buffer[0] == '\0';
        }

        return true;
    }
    // match: 0x00DE3D70
    void MakeBlank()
    {
        if (Buffer != NULL) {
            delete[] Buffer;
        }
        AssignFrom("");
    }

    bool IsValidIndex(const int) const;



    const char &operator[](int) const;
    // match: 0x00CE81E0
    char &operator[](int iIndex)
    {
        ASURA_ASSERT(iIndex <= LengthInCharacters, "Retrieving invalid index for writing; this will corrupt memory");
        return Buffer[iIndex];
    }






    // match: 0x00B8CCC0
    Asura_String &operator=(const char *szSource)
    {
        if (Buffer == NULL || szSource != Buffer) {

            MakeNull();
            AssignFrom(szSource);
        }
        return *this; }



    // match: 0x00C14550
    Asura_String &operator=(const Asura_String &xSource) { operator=(xSource.Buffer); return *this; }











    // match: 0x00CE8290
    void operator+=(const char cSource)
    {
        Append(cSource);
    }
    // match: 0x00C0DCC0
    void operator+=(const char *szSource) { if (szSource != NULL) { Append(szSource, static_cast<int>(strlen(szSource))); } }


    void operator+=(const unsigned __int64);
    void operator+=(const __int64);
    // match: 0x00C059F0
    void operator+=(const Asura_String &xSource)
    {
        Append(xSource.Buffer, xSource.LengthInCharacters);
    }











    // match: 0x00C84AD0
    void operator+=(const int iValue)
    {
        Asura_String xNumberString;
        Asura_StringUtil::ToString(iValue, xNumberString);
        Append(xNumberString.Buffer, xNumberString.LengthInCharacters);
    }
    // match: 0x016384D0
    void operator+=(const unsigned int uValue)
    {
        Asura_String xNumberString;
        Asura_StringUtil::ToString(uValue, xNumberString);
        Append(xNumberString.Buffer, xNumberString.LengthInCharacters);
    }
    // match: 0x00F7D5A0
    void operator+=(const float fValue)
    {
        Asura_String xNumberString;
        Asura_StringUtil::ToString(fValue, xNumberString);
        Append(xNumberString.Buffer, xNumberString.LengthInCharacters);
    }
    // match: 0x016385A0
    void operator+=(const Asura_Vector_3 &xVector)
    {
        Asura_String xVectorString;
        Asura_StringUtil::ToString(xVector, xVectorString);
        Append(xVectorString.Buffer, xVectorString.LengthInCharacters);
    }
    // match: 0x00BBACE0
    bool EqualsIgnoringExtension(const char *szOther) const
    {
        for (int i = LengthInCharacters - 1; i >= 0; --i) {

            if (Buffer[i] == '.') {

                return strnicmp(Buffer, szOther, i + 1) == 0;
            }
        }
        return stricmp(Buffer, szOther) == 0;
    }
    bool EqualsIgnoringExtension(const Asura_String &) const;
    bool LessThanIgnoringExtension(const Asura_String &) const;
    bool GreaterThanIgnoringExtension(const Asura_String &) const;
    bool operator<(const char *) const;
    bool operator>(const char *) const;
    // match: 0x00BBADD0
    bool LessThanIgnoringExtension(const char *szOther) const
    {
        for (int i = LengthInCharacters - 1; i >= 0; --i) {

            if (Buffer[i] == '.') {

                return strnicmp(Buffer, szOther, i + 1) <= -1;
            }
        }
        return stricmp(Buffer, szOther) <= -1;
    }
    bool operator!=(const Asura_String &) const;
    // match: 0x00BBAEC0
    bool GreaterThanIgnoringExtension(const char *szOther) const
    {
        for (int i = LengthInCharacters - 1; i >= 0; --i) {

            if (Buffer[i] == '.') {

                return strnicmp(Buffer, szOther, i + 1) >= 1;
            }
        }
        return stricmp(Buffer, szOther) >= 1;
    }





    // match: 0x00C943C0
    int Compare(const Asura_String &string, bool ignoreCase = true) const { return Compare(string.Buffer, ignoreCase); }


    // match: 0x00BBAFB0
    int Compare(const char *szStringBuffer, bool ignoreCase = true) const
    {
        return Asura_StringUtil::Compare(Buffer, szStringBuffer, ignoreCase);
    }


    // match: 0x01267660
    bool operator==(const char *szBfr) const { return Compare(szBfr) == 0; }
    // match: 0x01656FE0
    bool operator!=(const char *szBfr) const { return Compare(szBfr) != 0; }
    // match: 0x012B7BC0
    bool operator<(const Asura_String &xOther) const { return Compare(xOther.Buffer) <= -1; }
    // match: 0x012B7C30
    bool operator>(const Asura_String &xOther) const { return Compare(xOther.Buffer) >= 1; }
    // match: 0x00C1B7B0
    bool operator==(const Asura_String &xOther) const { return Compare(xOther.Buffer) == 0; }
    // match: 0x00C1B4C0
    bool StartsWith(const char *szPrefix, bool bIgnoreCase = false) const
    {
        return Asura_StringUtil::StartsWith(Buffer, szPrefix, bIgnoreCase);
    }
    // match: 0x01650200
    bool EndsWith(const char *szSuffix, bool bIgnoreCase) const
    {
        return Asura_StringUtil::EndsWith(Buffer, szSuffix, bIgnoreCase);
    }
    // match: 0x00CE82F0
    bool Contains(const char *szString, int *piPositionInString = NULL) const
    {
        return Asura_StringUtil::Contains(Buffer, szString, piPositionInString);
    }
    void TidyFilename();
    // match: 0x00D69230
    bool SplitFilename(Asura_String *path, Asura_String *filename, Asura_String *extension) const
    {
        if (IsNull()) { return false; }

        Asura_String workspace(*this);


        int p;
        for (p = workspace.GetLength(); workspace[p] != '.' && p != 0; --p) {}

        if (workspace[p] == '.') {

            workspace[p] = 0;

            if (extension != NULL) {

                extension->operator=(&workspace[p + 1]);
            }
        } else if (extension != NULL) {

            extension->MakeNull();
        }




        for (p = workspace.GetLength(); workspace[p] != '\\' && workspace[p] != '/' && p != 0; --p) {}

        if (filename != NULL) {



            if (p == 0 && workspace[p] != '\\' && workspace[p] != '/') {

                filename->operator=(&workspace[0]);
            } else {

                filename->operator=(&workspace[p + 1]);
            }
        }



        if (workspace[p] == '\\' || workspace[p] == '/') {


            if (path != NULL) {

                workspace[p] = 0;
                path->operator=(&workspace[0]);
            }
        }


        return true;

    }
    void MakeUppercase();

    // match: 0x00C62940
    void MakeLowercase() { Asura_StringUtil::MakeLowercase(Buffer); }







    // match: 0x00CE8360
    void Reverse()
    {
        Asura_StringUtil::Reverse(Buffer);
    }
    // match: 0x013F5B00
    void Replace(const char *szToReplace, const char *szReplacementText)
    {
        char *szNew = Asura_StringUtil::Replace(Buffer, szToReplace, szReplacementText);

        delete[] Buffer;

        Buffer = szNew;
        LengthInCharacters = strlen(Buffer);
        MemoryAllocatedInBytes = LengthInCharacters + 1;
    }
    // match: 0x01653400
    void Replace(unsigned int uToReplaceStart, unsigned int uToReplaceLen, const char *szReplacementText)
    {
        char *szNew = Asura_StringUtil::Replace(Buffer, uToReplaceStart, uToReplaceLen, szReplacementText);

        delete[] Buffer;

        Buffer = szNew;
        LengthInCharacters = strlen(Buffer);
        MemoryAllocatedInBytes = LengthInCharacters + 1;
    }

    // match: 0x00FBBEC0
    void Truncate(int iMaxLength)
    {
        if (iMaxLength < LengthInCharacters) {
            Buffer[iMaxLength] = 0;
            LengthInCharacters = iMaxLength;
            MemoryAllocatedInBytes = LengthInCharacters + 1;
        }
    }


    // match: 0x00D87220
    void StripWhitespace(unsigned int uStripFlags)
    {
        if (Buffer)
        {
            unsigned int uNewLen;
            const char *szStripped = Asura_StringUtil::StripWhitespace(Buffer, uStripFlags, &uNewLen);
            memmove(Buffer, szStripped, uNewLen + 1);
            Buffer[uNewLen] = 0;
            LengthInCharacters = uNewLen;
        }
    }
    // match: 0x00D694D0
    bool StripExtension()
    {
        for (int i = LengthInCharacters - 1; i >= 0; --i) {

            if (Buffer[i] == '.') {

                Buffer[i] = 0;
                LengthInCharacters = i;
                MemoryAllocatedInBytes = i + 1;
                return true;
            }
        }
        return false;
    }






    bool StripPath();




    // match: 0x013F5BC0
    void ReplaceAllChars(const char cSearch, const char cReplace)
    {
        if (Buffer != NULL) {

            Asura_StringUtil::ReplaceAllChars(Buffer, cSearch, cReplace);
        }
    }
    // match: 0x00C05A60
    void Append(const char *szSource, unsigned int uSourceLen)
    {
        if (uSourceLen != 0) {
            if (ExpandBy((IsNull() ? 1 : 0) + uSourceLen)) {

                strncpy(Buffer + LengthInCharacters, szSource, uSourceLen);
                LengthInCharacters += uSourceLen;
                Buffer[LengthInCharacters] = 0;
            }
        }
    }
    // match: 0x0119DFA0
    void Append(const Asura_String &xString)
    {
        Append(xString.Buffer, xString.LengthInCharacters);
    }
    // match: 0x00C05B80
    void Append(const unsigned int uValue, const char *szFormatString)
    {
        Asura_String xNumberString;
        Asura_StringUtil::ToString(uValue, szFormatString, xNumberString);
        Append(xNumberString.Buffer, xNumberString.LengthInCharacters);
    }
    // match: 0x00C84BA0
    void Append(const float fValue, const char *szFormatString)
    {
        Asura_String xNumberString;
        Asura_StringUtil::ToString(fValue, szFormatString, xNumberString);
        Append(xNumberString.Buffer, xNumberString.LengthInCharacters);
    }
    // match: 0x00C05CC0
    void Prepend(const char *szSource, unsigned int uSourceLen)
    {
        if (uSourceLen != 0) {
            if (ExpandBy((IsNull() ? 1 : 0) + uSourceLen)) {

                Asura_Mem::Move(Buffer + uSourceLen, Buffer, LengthInCharacters);
                strncpy(Buffer, szSource, uSourceLen);
                LengthInCharacters += uSourceLen;
                Buffer[LengthInCharacters] = 0;
            }
        }
    }
    // match: 0x00C05C50
    void Prepend(const Asura_String &xString)
    {
        Prepend(xString.Buffer, xString.LengthInCharacters);
    }
    // match: 0x00CE83C0
    Asura_String SubString(unsigned int uStart, unsigned int uLen) const
    {
        if (uStart > static_cast<unsigned int>(LengthInCharacters)) {

            uStart = LengthInCharacters;
        }
        if (uLen > LengthInCharacters - uStart) {

            uLen = LengthInCharacters - uStart;
        }
        return Asura_String(Buffer + uStart, uLen);
    }
private:
    // match: 0x00C05DC0
    bool ExpandBy(int bytes)
    {
        int newSize = MemoryAllocatedInBytes + bytes;

        char *tempBuffer = new char[newSize];
        if (tempBuffer != NULL) {

            if (Buffer != NULL) {

                strcpy(tempBuffer, Buffer);
                delete[] Buffer;
            }

            Buffer = tempBuffer;
            MemoryAllocatedInBytes = newSize;

            return true;

        } else {

            return false;
        }
    }
    // match: 0x00B8D390
    void AssignFrom(const char *szSource)
    {
        if (szSource == NULL) {

            Buffer = NULL;
            LengthInCharacters = MemoryAllocatedInBytes = 0;
        }
        else {

            LengthInCharacters = strlen(szSource);
            MemoryAllocatedInBytes = LengthInCharacters + 1;
            Buffer = new char[MemoryAllocatedInBytes];
            if (Buffer != NULL) {

                strcpy(Buffer, szSource);

            } else {
                MakeNull();
            }
        }
    }
    // match: 0x00C05EB0
    void AssignFrom(const Asura_String &xSource)
    {
        AssignFrom(xSource.Buffer);
    }
    // match: 0x00CE8460
    void Append(const char cSource)
    {
        if (ExpandBy((IsNull() ? 1 : 0) + 1)) {

            Buffer[LengthInCharacters] = cSource;
            Buffer[LengthInCharacters + 1] = 0;
            ++LengthInCharacters;
        }
    }






    char *Buffer;
    int LengthInCharacters;
    int MemoryAllocatedInBytes;

    enum { NULL_STRING_CHUNK = 0x00FFFF00 };
};





















extern bool evilg_bStringUnitTestExpectsFail;

// match: 0x00D90660
template <typename T>
bool Asura_StringUtil::GetIntegralValue(const char *szToConvert, T *piValue, bool bForceHex)
{



    const bool bSuppressAsserts = evilg_bStringUnitTestExpectsFail;





    if (!szToConvert || !*szToConvert)
    {
        return false;
    }

    const char *nptr = szToConvert;
    char c;
    T total = 0;


    while (isspace(*nptr))
    {
        ++nptr;
    }

    c = *nptr++;
    const char sign = c;
    if (c == '-' || c == '+')
    {
        c = *nptr++;
    }


    bool bHex = bForceHex;
    if (c == '0')
    {
        char c2 = *nptr;
        if (c2)
        {
            if (c2 == 'X' || c2 == 'x')
            {
                bHex = true;
                c = *++nptr;
                ++nptr;
            }
            else if (isdigit(c2) && !bForceHex)
            {

                ASURA_ASSERT(false, "Octal values are not supported");
                return false;
            }
        }
    }

    if (bHex)
    {
        if (sign == '-')
        {
            ASURA_ASSERT(bSuppressAsserts, "not supported");
            return false;
        }

        const char *pcStartPos = nptr;




        bool bAllowNegativeNumbers = T(-1) < T(0);

        while (isdigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))
        {
            T newtotal = 0;

            if (c >= 'a' && c <= 'f')
            {
                newtotal = (total * 16) + (c - 'a' + 10);
            }
            else if (c >= 'A' && c <= 'F')
            {
                newtotal = (total * 16) + (c - 'A' + 10);

            } else {

                newtotal = (total * 16) + (c - '0');
            }

            if (!bAllowNegativeNumbers && newtotal < total)
            {
                ASURA_ASSERTF(bSuppressAsserts, "overflow reading hex value %s into unsigned type", szToConvert);
                return false;
            }


            total = newtotal;
            c = *nptr++;
        }


        if (nptr == pcStartPos) return false;

    } else {

        if (!isdigit(c)) return false;

        while (isdigit(c))
        {
            const T newtotal = (total * 10) + (c - '0');
            if (newtotal < total)
            {


                if (static_cast<T>(newtotal - 1) > newtotal && !*nptr && sign == '-' && newtotal <= T(0) && newtotal != T(0))
                { // RULE-EXCEPTION: R17, target emits an empty branch here (line 1005 holds only its jump)






                } else {

                    ASURA_ASSERTF(bSuppressAsserts, "Overflow trying to convert string (%s), value too large", szToConvert);
                    return false;
                }
            }
            total = newtotal;
            c = *nptr++;
        }
    }



    if (c && !isspace(c))
    {
        return false;
    }




    *piValue = (sign == '-') ? (T(0) - total) : total;
    if (sign == '-' && *piValue > 0)
    {
        ASURA_ASSERTF(bSuppressAsserts || '-' != sign || *piValue <= 0, "-ve sign found when trying to convert string (%s) to unsigned type", szToConvert);
        *piValue = total;
        return false;
    }

    return true;
}
