#include "Core/Asura_String.h"
#include <string.h>
















































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// match: 0x00CE1650
void Asura_StringUtil::Reverse(char *szString)
{
    unsigned int uLength = GetLength(szString);

    char *pcStart = szString;
    char *pcEnd = szString + uLength - 1;
    while (pcStart < pcEnd) {

        const char cTemp = *pcStart;
        *pcStart = *pcEnd;
        *pcEnd = cTemp;
        ++pcStart;
        --pcEnd;
    }
}
// match: 0x00CE1700
char *Asura_StringUtil::StripWhitespace(char *szBfr, unsigned int uStripFlags)
{
    unsigned int uNewLen;
    const char *szNewBfr = StripWhitespace(szBfr, uStripFlags, &uNewLen);

    if (!szNewBfr) return NULL;

    szBfr += szNewBfr - szBfr;
    szBfr[uNewLen] = 0;
    return szBfr;
}
// match: 0x00CE17C0
const char *Asura_StringUtil::StripWhitespace(const char *szBfr, unsigned int uStripFlags, unsigned int *puNewLen)
{
    if (!szBfr) return NULL;

    if (uStripFlags & STRIP_LEADING) {

        while (*szBfr && isspace(*szBfr)) ++szBfr;
    }

    const char *szEnd = szBfr;
    while (*szEnd) ++szEnd;

    if (uStripFlags & STRIP_TRAILING) {

        while (szEnd > szBfr && isspace(szEnd[-1])) --szEnd;
    }

    if (puNewLen) *puNewLen = szEnd - szBfr;

    return szBfr;
}
// match: 0x00CE18E0
wchar_t *Asura_StringUtil::StripWhitespace(wchar_t *wszBfr, unsigned int uStripFlags)
{
    unsigned int uNewLen;
    const wchar_t *wszNewBfr = StripWhitespace(wszBfr, uStripFlags, &uNewLen);

    if (!wszNewBfr) return NULL;

    wszBfr += wszNewBfr - wszBfr;
    wszBfr[uNewLen] = 0;
    return wszBfr;
}
// match: 0x00CE19B0
const wchar_t *Asura_StringUtil::StripWhitespace(const wchar_t *wszBfr, unsigned int uStripFlags, unsigned int *puNewLen)
{
    if (!wszBfr) return NULL;

    if (uStripFlags & STRIP_LEADING) {

        while (*wszBfr && iswspace(*wszBfr)) ++wszBfr;
    }

    const wchar_t *wszEnd = wszBfr;
    while (*wszEnd) ++wszEnd;

    if (uStripFlags & STRIP_TRAILING) {

        while (wszEnd > wszBfr && iswspace(wszEnd[-1])) --wszEnd;
    }

    if (puNewLen) *puNewLen = wszEnd - wszBfr;

    return wszBfr;
}
// match: 0x00CE1AD0
char *Asura_StringUtil::Duplicate(const char *szBfr)
{

    char *szNew = szBfr ? new (__FILE__, __LINE__, 0) char[strlen(szBfr) + 1] : NULL;
    if (szNew) strcpy(szNew, szBfr);
    return szNew;
}
// match: 0x00CE1BA0
wchar_t *Asura_StringUtil::Duplicate(const wchar_t *wszBfr)
{

    wchar_t *wszNew = wszBfr ? new (__FILE__, __LINE__, 0) wchar_t[wcslen(wszBfr) + 1] : NULL;
    if (wszNew) wcscpy(wszNew, wszBfr);
    return wszNew;
}
// match: 0x00CE1CA0
char *Asura_StringUtil::StripQuotes(char *szBfr)
{
    unsigned int uNewLen;
    const char *szNewBfr = StripQuotes(szBfr, &uNewLen);

    if (!szNewBfr) return NULL;

    szBfr += szNewBfr - szBfr;
    szBfr[uNewLen] = 0;
    return szBfr;
}
// match: 0x00CE1D60
const char *Asura_StringUtil::StripQuotes(const char *szBfr, unsigned int *puNewLen)
{
    unsigned int uLen = szBfr ? GetLength(szBfr) : 0;

    if (uLen >= 2) {

        if (szBfr[0] == '"' && szBfr[uLen - 1] == '"') {

            if (strchr(szBfr + 1, '"') == szBfr + uLen - 1) {

                ++szBfr;
                uLen -= 2;
            }
        }
    }

    if (puNewLen) *puNewLen = uLen;

    return szBfr;
}




// match: 0x00CE1E60
wchar_t *Asura_StringUtil::StripQuotes(wchar_t *wszBfr)
{
    unsigned int uNewLen;
    const wchar_t *wszNewBfr = StripQuotes(wszBfr, &uNewLen);

    if (!wszNewBfr) return NULL;

    wszBfr += wszNewBfr - wszBfr;
    wszBfr[uNewLen] = 0;
    return wszBfr;
}
// match: 0x00CE1F30
const wchar_t *Asura_StringUtil::StripQuotes(const wchar_t *wszBfr, unsigned int *puNewLen)
{
    unsigned int uLen = wszBfr ? GetLength(wszBfr) : 0;

    if (uLen >= 2) {

        if (wszBfr[0] == '"' && wszBfr[uLen - 1] == '"') {

            if (wcschr(wszBfr + 1, '"') == wszBfr + uLen - 1) {

                ++wszBfr;
                uLen -= 2;
            }
        }
    }

    if (puNewLen) *puNewLen = uLen;

    return wszBfr;
}





// match: 0x00CE2030
bool Asura_StringUtil::StripExtension(char *szString)
{
    if (szString) {

        char *szDot = strrchr(szString, '.');
        if (szDot) {

            *szDot = 0;
            return true;
        }
    }

    return false;
}
// match: 0x00CE20B0
bool Asura_StringUtil::ReplaceExtension(char *szString, const char *szNewExtension, const unsigned int uBufferSize)
{
    if (szString) {

        char *szDot = strrchr(szString, '.');
        if (szDot) {

            char *szExt = szDot + 1;
            const unsigned int uPosition = szExt - szString;
            Copy(szExt, szNewExtension, uBufferSize - uPosition);
            return true;
        }
    }

    return false;
}
// match: 0x00CE2150
bool Asura_StringUtil::StripPath(char *szString)
{
    if (!szString) {

        return false;
    }

    char *pcFind = szString;
    int iLastDelim = -1;
    int iIndex = 0;

    while (*pcFind) {

        if (*pcFind == '/' || *pcFind == '\\') {

            iLastDelim = iIndex;
        }
        ++iIndex;
        ++pcFind;
    }

    if (iLastDelim == -1) {
        return false;
    }

    Asura_Mem::Move(szString, szString + iLastDelim + 1, iIndex - iLastDelim);

    return true;
}




// match: 0x00CE2240
char *Asura_StringUtil::Replace(const char *szOriginal, const char *szToReplace, const char *szReplacementText)
{
    if (!szOriginal) return NULL;

    unsigned int uToReplaceLen = szToReplace ? GetLength(szToReplace) : 0;
    if (!uToReplaceLen) return Duplicate(szOriginal);

    const char *szSearch = strstr(szOriginal, szToReplace);
    if (!szSearch) return Duplicate(szOriginal);

    return Replace(szOriginal, szSearch - szOriginal, uToReplaceLen, szReplacementText);
}
// match: 0x00CE2340
char *Asura_StringUtil::Replace(const char *szOriginal, unsigned int uToReplaceStart, unsigned int uToReplaceLen, const char *szReplacementText)
{
    if (!szOriginal) { return NULL; }

    unsigned int uReplacementLen = szReplacementText ? GetLength(szReplacementText) : 0;
    unsigned int uOriginalLen = GetLength(szOriginal);

    ASURA_ASSERT(uToReplaceStart + uToReplaceLen <= uOriginalLen, "");

    unsigned int uCharsBefore = uToReplaceStart;
    unsigned int uStartOfCharsAfter = uToReplaceStart + uToReplaceLen;
    unsigned int uCharsAfter = uOriginalLen - uStartOfCharsAfter;

    unsigned int uNewLen = uCharsBefore + uReplacementLen + uCharsAfter;
    unsigned int uNewSize = uNewLen + 1;
    char *szNewBfr = new (__FILE__, __LINE__, 0) char[uNewSize];
    *szNewBfr = 0;

    if (uCharsBefore) strncat(szNewBfr, szOriginal, uCharsBefore);

    if (uReplacementLen) strcat(szNewBfr, szReplacementText);

    if (uCharsAfter) strncat(szNewBfr, szOriginal + uStartOfCharsAfter, uCharsAfter);

    return szNewBfr;
}

// match: 0x00CE2530
void Asura_StringUtil::ReplaceAllChars(char *const szString, const char cSearch, const char cReplace)
{
    int i = 0;
    while (szString[i]) {

        if (szString[i] == cSearch) {

            szString[i] = cReplace;
        }
        ++i;
    }
}
// match: 0x00CE25B0
void Asura_StringUtil::ReplaceAllChars(wchar_t *const wszString, const wchar_t wcSearch, const wchar_t wcReplace)
{
    int i = 0;
    while (wszString[i]) {

        if (wszString[i] == wcSearch) {

            wszString[i] = wcReplace;
        }
        ++i;
    }
}
// match: 0x00CE2630
bool Asura_StringUtil::StartsWith(const char *szString, const char *szPrefix, bool bIgnoreCase)
{
    if (!szString || !szPrefix) return false;

    if (bIgnoreCase) {

        while (true) {

            char cNextString = *szString++;
            char cNextPrefix = *szPrefix++;

            if (isupper(cNextString)) cNextString = static_cast<char>(tolower(cNextString));
            if (isupper(cNextPrefix)) cNextPrefix = static_cast<char>(tolower(cNextPrefix));

            if (!cNextPrefix) break;

            if (cNextString != cNextPrefix) return false;
        }

    } else {

        while (true) {

            char cNextString = *szString++;
            char cNextPrefix = *szPrefix++;

            if (!cNextPrefix) break;

            if (cNextString != cNextPrefix) return false;
        }
    }

    return true;
}
// match: 0x00CE27E0
bool Asura_StringUtil::EndsWith(const char *szString, const char *szSuffix, bool bIgnoreCase)
{
    if (!szString || !szSuffix) return false;

    unsigned int uStringLen = GetLength(szString);
    unsigned int uSuffixLen = GetLength(szSuffix);

    if (uSuffixLen > uStringLen) return false;

    const char *szOffsetString = szString + (uStringLen - uSuffixLen);
    return (bIgnoreCase ? stricmp(szOffsetString, szSuffix) : strcmp(szOffsetString, szSuffix)) == 0;
}
// match: 0x00CE28E0
int Asura_StringUtil::Compare(const char *szString1, const char *szString2, bool bIgnoreCase)
{

    if (!szString1 || !*szString1) {

        if (!szString2 || !*szString2) {

            return 0;

        } else {

            return -1;
        }

    } else {

        if (!szString2 || !*szString2) {

            return 1;
        }
    }

    if (bIgnoreCase) {

        return stricmp(szString1, szString2);

    } else {

        return strcmp(szString1, szString2);
    }
}
// match: 0x00CE29C0
int Asura_StringUtil::Compare(const wchar_t *wszString1, const wchar_t *wszString2, bool bIgnoreCase)
{

    if (!wszString1 || !*wszString1) {

        if (!wszString2 || !*wszString2) {

            return 0;

        } else {

            return -1;
        }

    } else {

        if (!wszString2 || !*wszString2) {

            return 1;
        }
    }

    if (bIgnoreCase) {

        return wcsicmp(wszString1, wszString2);

    } else {

        return wcscmp(wszString1, wszString2);
    }
}
// match: 0x00CE2AB0
bool Asura_StringUtil::CompareAgainstWildcardString(const char *szString, const char *szWildcard, bool bIgnoreCase)
{
    if (!szString || !szWildcard) return false;

    int (__cdecl *pfnCmp)(const char *, const char *, unsigned int) = bIgnoreCase ? strnicmp : strncmp;

    while (true) {

        const char *szNextWildcardChar = szWildcard;
        while (true) {

            char cNext = *szNextWildcardChar;
            if (!cNext || cNext == '?' || cNext == '*') {

                break;

            } else {

                ++szNextWildcardChar;
            }
        }

        unsigned int uCount = szNextWildcardChar - szWildcard;
        if (uCount) {

            if (pfnCmp(szString, szWildcard, uCount)) {

                return false;
            }

            szString += uCount;
            szWildcard += uCount;
        }

        switch (*szWildcard) {
        case '*': {
            if (szWildcard[1] == '*') {
                ++szWildcard;
                break;
            }

            const char *szRecursiveSearch = szString;
            do {
                if (CompareAgainstWildcardString(szRecursiveSearch, szWildcard + 1, bIgnoreCase)) {
                    return true;
                }
            } while (*szRecursiveSearch++);

            return false;
        }
        case '?':
            if (*szString) {
                ++szString;
                ++szWildcard;
            } else {
                return false;
            }
            break;

        case 0:
            return !*szString;
        }
    }
}


























// match: 0x00CE2CF0
bool Asura_StringUtil::Contains(const char *szString, const char *szFindString, int *piPositionInString)
{
    if (!szString) return false;
    if (!szFindString) return false;

    const char *const szSubString = strstr(szString, szFindString);
    if (!szSubString) return false;

    if (piPositionInString) *piPositionInString = szSubString - szString;

    return true;
}

// match: 0x00CE2D90
bool Asura_StringUtil::Contains_CaseInsensitive(const char *szString, const char *szFindString, int *piPositionInString)
{
    if (!szString) return false;
    if (!szFindString) return false;

    const char *const szStart = szString;


    for (; *szString; ++szString) {

        const char *szIt1 = szString;
        const char *szIt2 = szFindString;

        while (*szIt1 && *szIt2) {

            char c1 = *szIt1;
            char c2 = *szIt2;

            if ((isupper(c1) ? tolower(c1) : c1) != (isupper(c2) ? tolower(c2) : c2)) {

                break;
            }

            ++szIt1;
            ++szIt2;
        }

        if (!*szIt2) {

            if (piPositionInString) *piPositionInString = szString - szStart;

            return true;
        }
    }

    return false;
}

// match: 0x00CE2F70
bool Asura_StringUtil::Contains(const wchar_t *wszString, const wchar_t *wszFindString, int *piPositionInString)
{
    if (!wszString) return false;
    if (!wszFindString) return false;

    const wchar_t *const wszSubString = wcsstr(wszString, wszFindString);
    if (!wszSubString) return false;

    if (piPositionInString) *piPositionInString = wszSubString - wszString;

    return true;
}

// match: 0x00CE3020
bool Asura_StringUtil::Contains_CaseInsensitive(const wchar_t *wszString, const wchar_t *wszFindString, int *piPositionInString)
{
    if (!wszString) return false;
    if (!wszFindString) return false;

    const wchar_t *const wszStart = wszString;


    for (; *wszString; ++wszString) {

        const wchar_t *wszIt1 = wszString;
        const wchar_t *wszIt2 = wszFindString;

        while (*wszIt1 && *wszIt2) {

            wchar_t wc1 = *wszIt1;
            wchar_t wc2 = *wszIt2;

            if ((iswupper(wc1) ? towlower(wc1) : wc1) != (iswupper(wc2) ? towlower(wc2) : wc2)) {

                break;
            }

            ++wszIt1;
            ++wszIt2;
        }

        if (!*wszIt2) {

            if (piPositionInString) *piPositionInString = wszString - wszStart;

            return true;
        }
    }

    return false;
}

// match: 0x00CE3210
void Asura_StringUtil::MakeLowercase(char *szString)
{
    if (!szString) return;

    for (;; ++szString) {

        char cNext = *szString;

        if (!cNext) break;

        if (isupper(cNext)) *szString = static_cast<char>(tolower(cNext));
    }
}

// match: 0x00CE32D0
void Asura_StringUtil::MakeUppercase(char *szString)
{
    if (!szString) return;

    for (;; ++szString) {

        char cNext = *szString;

        if (!cNext) break;

        if (islower(cNext)) *szString = static_cast<char>(toupper(cNext));
    }
}



// match: 0x00CE3390
bool Asura_StringUtil::FindStringPartByIndex(const wchar_t *wszString, const wchar_t wcSeparator, unsigned int uStringPartIndex, unsigned int &uStringPartStart, unsigned int &uStringPartLength)
{
    uStringPartStart = 0;
    uStringPartLength = 0;

    ASURA_ASSERT(wszString != NULL, "Invalid string");
    if (!wszString) return false;

    unsigned int uIndex = 0;

    while (uStringPartIndex > 0) {

        wchar_t wcChar = wszString[uIndex++];

        if (!wcChar) return false;
        if (wcChar == wcSeparator) --uStringPartIndex;
    }
    uStringPartStart = uIndex;

    while (wszString[uIndex] != wcSeparator && wszString[uIndex]) {

        ++uIndex;
        ++uStringPartLength;
    }

    return true;
}





// match: 0x00CE3500
bool Asura_StringUtil::FindStringPartByIndex(const char *szString, const char cSeparator, unsigned int uStringPartIndex, unsigned int &uStringPartStart, unsigned int &uStringPartLength)
{
    uStringPartStart = 0;
    uStringPartLength = 0;
    bool bFound = false;

    ASURA_ASSERT(szString != NULL, "Invalid string");
    if (szString) {

        const unsigned int uLength = GetLength(szString);
        unsigned int uIndex = 0;


        while (uStringPartIndex > 0 && uIndex < uLength) {

            if (szString[uIndex++] == cSeparator) {

                --uStringPartIndex;
            }
        }

        if (uIndex < uLength) {

            bFound = true;
            uStringPartStart = uIndex;

            while (uIndex < uLength && szString[uIndex] != cSeparator) {

                ++uIndex;
                ++uStringPartLength;
            }
        }
    }

    return bFound;
}


// match: 0x00CE36A0
bool Asura_StringUtil::FindStringPartByIndex(const char *szString, const char *szSeparator, unsigned int uSeparatorLen, unsigned int uStringPartIndex, unsigned int &uStringPartStart, unsigned int &uStringPartLen)
{
    uStringPartStart = 0;
    uStringPartLen = 0;
    bool bFound = false;

    ASURA_ASSERT(szString != NULL, "FindStringPartByIndex called with NULL szString");
    ASURA_ASSERT(szSeparator != NULL, "FindStringPartByIndex called with NULL szSeparator");
    ASURA_ASSERT(uSeparatorLen > 0, "FindStringPartByIndex called with 0 length separator");

    if (szString && szSeparator && uSeparatorLen > 0) {

        const unsigned int uLength = GetLength(szString);



        if (uLength < uSeparatorLen) {

            if (uStringPartIndex == 0) {

                uStringPartLen = uLength;
                return true;

            } else {

                return false;
            }
        }
        unsigned int uIndex = 0;

        while (uStringPartIndex > 0 && uIndex <= uLength - uSeparatorLen) {

            unsigned int uOffset = 0;
            while (szString[uIndex + uOffset] == szSeparator[uOffset]) {

                ++uOffset;
                if (uOffset >= uSeparatorLen) {

                    --uStringPartIndex;
                    uIndex += uSeparatorLen - 1;
                    break;
                }
            }
            ++uIndex;
        }

        if (uStringPartIndex == 0 && uIndex <= uLength) {

            bFound = true;
            uStringPartStart = uIndex;
            while (uIndex < uLength) {

                unsigned int uOffset = 0;
                while (szString[uIndex + uOffset] == szSeparator[uOffset] && uIndex + uOffset < uLength) {

                    ++uOffset;
                    if (uOffset >= uSeparatorLen) {

                        return true;
                    }
                }
                ++uIndex;
                ++uStringPartLen;
            }
        }
    }

    return bFound;
}



// match: 0x00CE39B0
unsigned int Asura_StringUtil::CountInstancesOfCharacter(const wchar_t *wszString, const wchar_t wcCharacter)
{
    unsigned int uInstances = 0;
    unsigned int uIndex = 0;

    if (wszString) {

        while (wszString[uIndex]) {

            if (wszString[uIndex++] == wcCharacter) {

                ++uInstances;
            }
        }
    }

    return uInstances;
}
// match: 0x00CE3A70
unsigned int Asura_StringUtil::CountInstancesOfCharacter(const char *szString, const char cCharacter)
{
    unsigned int uInstances = 0;
    unsigned int uIndex = 0;

    if (szString) {

        while (szString[uIndex]) {

            if (szString[uIndex++] == cCharacter) {

                ++uInstances;
            }
        }
    }

    return uInstances;
}
// match: 0x00CE3B20
unsigned int Asura_StringUtil::CountInstancesOfString(const char *szToSearch, const char *szToFind)
{
    unsigned int uInstances = 0;
    unsigned int uIndex = 0;

    if (szToSearch) {

        while (szToSearch[uIndex]) {

            unsigned int uOffset = 0;
            while (szToSearch[uIndex + uOffset] && szToSearch[uIndex + uOffset] == szToFind[uOffset]) {

                if (!szToFind[uOffset + 1]) {

                    ++uInstances;
                    uIndex += uOffset;
                    break;
                }
                ++uOffset;
            }
            ++uIndex;
        }
    }

    return uInstances;
}
// match: 0x00CE3C00
bool Asura_StringUtil::StringContainsTokens(const Asura_String &xString, const Asura_String &xTokens)
{
    if (xTokens.IsBlank()) {

        return true;
    }

    Asura_String xTokensLC(xTokens);
    xTokensLC.MakeLowercase();

    Asura_String xStringLC(xString);
    xStringLC.MakeLowercase();




    Asura_String xToken;
    int iStart = 0;
    int iLength = 0;
    for (int i = 0; i < xTokensLC.GetLength(); ++i) {

        const bool bFoundEmptySpace = xTokensLC[i] == ' ';

        if (!bFoundEmptySpace) {

            ++iLength;
        }

        if (bFoundEmptySpace || i == xTokensLC.GetLength() - 1) {

            if (iLength > 0) {

                xToken = xTokensLC.SubString(iStart, iLength);

                if (!xStringLC.Contains(xToken.GetString(), NULL)) {

                    return false;
                }

                iLength = 0;
            }

            iStart = i + 1;
        }
    }

    return true;
}



// match: 0x00CE3E70
unsigned int Asura_StringUtil::Copy(char *szDest, const char *szSource, unsigned int uDestLen)
{
    ASURA_ASSERT(szDest && szSource && uDestLen, "invalid arguments");

    const char *const szStartOfDest = szDest;

    --uDestLen;

    while (uDestLen) {

        --uDestLen;
        char cSrc = *szSource++;
        if (!cSrc) {

            break;
        }
        *szDest++ = cSrc;
    }
    *szDest = 0;
    return szDest - szStartOfDest;
}

// match: 0x00CE3F90
unsigned int Asura_StringUtil::Copy(wchar_t *wszDest, const wchar_t *wszSource, unsigned int uDestLen)
{
    ASURA_ASSERT(wszDest && wszSource && uDestLen, "invalid arguments");

    const wchar_t *const wszStartOfDest = wszDest;

    --uDestLen;

    while (uDestLen) {

        --uDestLen;
        wchar_t wcSrc = *wszSource++;
        if (!wcSrc) {

            break;
        }
        *wszDest++ = wcSrc;
    }
    *wszDest = 0;

    return wszDest - wszStartOfDest;
}

// match: 0x00CE40C0
unsigned int Asura_StringUtil::Concatenate(char *szDest, const char *szSource, unsigned int uDestLen)
{
    ASURA_ASSERT(szDest && szSource && uDestLen, "invalid arguments");

    const char *const szStartOfDest = szDest;

    while (*szDest && uDestLen) {

        ++szDest;
        --uDestLen;
    }

    if (uDestLen) {

        --uDestLen;

        while (uDestLen) {

            --uDestLen;
            char cSrc = *szSource++;
            if (!cSrc) {

                break;
            }
            *szDest++ = cSrc;
        }

        *szDest = 0;
    }

    return szDest - szStartOfDest;
}

// match: 0x00CE4210
unsigned int Asura_StringUtil::Concatenate(wchar_t *wszDest, const wchar_t *wszSource, unsigned int uDestLen)
{
    ASURA_ASSERT(wszDest && wszSource && uDestLen, "invalid arguments");

    const wchar_t *const wszStartOfDest = wszDest;

    while (*wszDest && uDestLen) {

        ++wszDest;
        --uDestLen;
    }

    if (uDestLen) {

        --uDestLen;

        while (uDestLen) {

            --uDestLen;
            wchar_t wcSrc = *wszSource++;
            if (!wcSrc) {

                break;
            }
            *wszDest++ = wcSrc;
        }

        *wszDest = 0;
    }

    return wszDest - wszStartOfDest;
}
