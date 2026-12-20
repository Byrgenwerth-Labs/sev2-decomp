#include "Core/Asura_String.h"
#include <string.h>
#include <stdio.h>
















// guess: the assertion strings name the character conversion macro and the format buffer limit.
#define GET_CHAR(CHAR_TYPE, c) static_cast<CHAR_TYPE>(c)
#define NUM_CHARS_TO_ALLOW_FOR_FMT_SPEC_COPY 16

template<class CHAR_TYPE>
struct FmtSpecInfo {
    enum { DEFAULT_WIDTH_OR_PRECISION = -1 };

    CHAR_TYPE xSpec;
    int iPrecision;
    int iWidth;
    bool bAlt;
    bool bSpaceForSign;
    bool bLeftAlign;
    bool bShowSign;
    bool bPadWithZeroes;
    bool bIsLongDouble;
    bool bIsShort;
    bool bIsLong;
    bool bIsLongLong;
};

template<class CHAR_TYPE, class SRC_CHAR_TYPE>
static void OutputStr(CHAR_TYPE **ppxOut, unsigned int uMaxChars, const FmtSpecInfo<CHAR_TYPE> &xSpecInfo, const SRC_CHAR_TYPE *pxData, unsigned int uLen);

template<class CHAR_TYPE>
void OutputUsingVsprintf(CHAR_TYPE **ppxOut, unsigned int uMaxChars, const FmtSpecInfo<CHAR_TYPE> &xSpecInfo, va_list xArgs, const CHAR_TYPE *pxFmtSpec, unsigned int uNumCharsInFmtSpec);

template<class CHAR_TYPE>
static void ParseFmtSpec(const CHAR_TYPE *pxSpec, va_list xArgs, FmtSpecInfo<CHAR_TYPE> *pxSpecInfo, unsigned int *puNumCharsInSpec, bool *pbNeedsWidthParam, bool *pbNeedsPrecisionParam);



































// match: 0x00CE7F50
template<class OUT_CHAR_TYPE, class IN_CHAR_TYPE>
static void ConvertInputCharToOutputChar(OUT_CHAR_TYPE *pxOut, const IN_CHAR_TYPE *pxIn)
{
    *pxOut = *pxIn;
}


// match: 0x00CE6DB0
static void ConvertInputCharToOutputChar(char *pcOut, const wchar_t *pwIn)
{
    *pcOut = *pwIn <= 0xFF ? static_cast<char>(*pwIn) : '?';
}


// match: 0x00CE7D20
static void ConvertInputCharToOutputChar(wchar_t *pwOut, const char *pcIn)
{
    *pwOut = *pcIn & 0xFF;
}
// match: 0x00CE7DE0
template<class CHAR_TYPE>
static void GetNarrowCopyOfFmtSpec(char *pxDst, const CHAR_TYPE *pxFmtSpec, unsigned int uNumChars)
{
    ASURA_ASSERT(uNumChars < NUM_CHARS_TO_ALLOW_FOR_FMT_SPEC_COPY, "Need a bigger buffer for fmt spec copy.");
    if (uNumChars >= NUM_CHARS_TO_ALLOW_FOR_FMT_SPEC_COPY) {

        uNumChars = NUM_CHARS_TO_ALLOW_FOR_FMT_SPEC_COPY - 1;
    }

    while (uNumChars--) {

        *pxDst++ = static_cast<char>(*pxFmtSpec++);
    }
    *pxDst++ = 0;
}



// match: 0x00CE6990
// stop: MISSING/EXTRA same-size static overloads have no decorated PDB names (tool gap)
static void GetNullDescriptionString(const char **ppcNullDesc)
{
    *ppcNullDesc = "[NULL]";
}
// match: 0x00CE6E20
// stop: MISSING/EXTRA same-size static overloads have no decorated PDB names (tool gap)
static void GetNullDescriptionString(const wchar_t **ppwNullDesc)
{
    *ppwNullDesc = L"[NULL]";
}
// match: 0x00CE7D70
template<class CHAR_TYPE>
static bool IsDigit(CHAR_TYPE c)
{
    return c >= GET_CHAR(CHAR_TYPE, '0') && c <= GET_CHAR(CHAR_TYPE, '9');
}















// match: 0x00CE5F70
template<class CHAR_TYPE>
static unsigned int StringCopy(CHAR_TYPE *pxDest, const CHAR_TYPE *pxSrc, unsigned int uMax)
{
    unsigned int uNumLeft = uMax;
    while (uNumLeft) {

        --uNumLeft;
        if ((*pxDest++ = *pxSrc++) == 0) {

            break;
        }
    }

    return uMax - uNumLeft;
}


// match: 0x00CE74B0
static unsigned int StringCopy(wchar_t *pxDest, const char *pxSrc, unsigned int uMax)
{
    unsigned int uNumLeft = uMax;
    while (uNumLeft) {

        --uNumLeft;
        if ((*pxDest++ = *pxSrc++) == 0) {

            break;
        }
    }

    return uMax - uNumLeft;
}























// match: 0x00CE4C20
// stop: Both relocation CRCs require scope 118 for the final ucIgnore. VC9 emits scope 105.
template<class CHAR_TYPE, class OTHER_CHAR_TYPE>
static unsigned int InternalPrintfToBfr(CHAR_TYPE *pxBfr, const CHAR_TYPE *pxFormat, unsigned int uMaxChars, bool bForceNul, va_list xArgs, bool bSuppressNumArgsCheck)
{
    ASURA_ASSERT(pxBfr && pxFormat, "Null pointer passed to InternalPrintfToBfr");
    if (!pxBfr || !pxFormat) {

        return 0;
    }

    FmtSpecInfo<CHAR_TYPE> xSpecInfo;
    CHAR_TYPE *pxOut = pxBfr;
    const CHAR_TYPE *pxFmt = pxFormat;






    ASURA_ASSERT(bSuppressNumArgsCheck || Asura_StringUtil::CountInstancesOfCharacter(pxFormat, GET_CHAR(CHAR_TYPE, '%')),
                 "Asura_PrintfToBfr() called with format string that accepts no arguments. Use Asura_StringUtil::Copy() instead.");


    unsigned int uNumCharsLeft = uMaxChars;
    while (uNumCharsLeft) {

        const CHAR_TYPE *const pxFmtStartThisIteration = pxFmt;

        {
            while (*pxFmt && *pxFmt != GET_CHAR(CHAR_TYPE, '%')) {

                ++pxFmt;
            }


            if (pxFmt > pxFmtStartThisIteration) {


                unsigned int uNumToCopy = Asura_Maths::Min(static_cast<unsigned int>(pxFmt - pxFmtStartThisIteration), uNumCharsLeft);
                unsigned int uNumCopied = StringCopy(pxOut, pxFmtStartThisIteration, uNumToCopy);



                ASURA_ASSERT(uNumCopied <= uNumCharsLeft, "");
                pxOut += uNumCopied;
                uNumCharsLeft -= uNumCopied;
            }
        }



        if (!*pxFmt || !uNumCharsLeft) {

            break;
        }

        unsigned int uNumCharsInSpecification;
        bool bNeedsWidthParam = false;
        bool bNeedsPrecisionParam = false;





        ParseFmtSpec(pxFmt, xArgs, &xSpecInfo, &uNumCharsInSpecification, &bNeedsWidthParam, &bNeedsPrecisionParam);



        {
            CHAR_TYPE *const pxOutBeforeOutput = pxOut;

            switch (xSpecInfo.xSpec) {
            case GET_CHAR(CHAR_TYPE, 'd'):
            case GET_CHAR(CHAR_TYPE, 'i'):
            case GET_CHAR(CHAR_TYPE, 'o'):
            case GET_CHAR(CHAR_TYPE, 'u'):
            case GET_CHAR(CHAR_TYPE, 'x'):
            case GET_CHAR(CHAR_TYPE, 'X'): {


                OutputUsingVsprintf(&pxOut, uNumCharsLeft, xSpecInfo, xArgs, pxFmt, uNumCharsInSpecification);
                if (bNeedsWidthParam) {

                    va_arg(xArgs, int);
                }
                if (bNeedsPrecisionParam) {

                    va_arg(xArgs, int);
                }
                if (xSpecInfo.bIsLong) {

                    va_arg(xArgs, long);


                } else if (xSpecInfo.bIsLongLong) {

                    va_arg(xArgs, __int64);


                } else {

                    va_arg(xArgs, int);
                }
                break;
            }
            case GET_CHAR(CHAR_TYPE, 'p'): {

                OutputUsingVsprintf(&pxOut, uNumCharsLeft, xSpecInfo, xArgs, pxFmt, uNumCharsInSpecification);
                if (bNeedsWidthParam) {

                    va_arg(xArgs, int);
                }
                if (bNeedsPrecisionParam) {

                    va_arg(xArgs, int);
                }
                va_arg(xArgs, void *);
                break;
            }
            case GET_CHAR(CHAR_TYPE, 'e'):
            case GET_CHAR(CHAR_TYPE, 'E'):
            case GET_CHAR(CHAR_TYPE, 'f'):
            case GET_CHAR(CHAR_TYPE, 'g'):
            case GET_CHAR(CHAR_TYPE, 'G'): {

                OutputUsingVsprintf(&pxOut, uNumCharsLeft, xSpecInfo, xArgs, pxFmt, uNumCharsInSpecification);
                if (bNeedsWidthParam) {

                    va_arg(xArgs, int);
                }
                if (bNeedsPrecisionParam) {

                    va_arg(xArgs, int);
                }
                if (xSpecInfo.bIsLongDouble) {

                    va_arg(xArgs, long double);

                } else {

                    va_arg(xArgs, double);
                }
                break;
            }
            default: {

                if (bNeedsWidthParam) {

                    xSpecInfo.iWidth = va_arg(xArgs, int);
                }
                if (bNeedsPrecisionParam) {

                    xSpecInfo.iPrecision = va_arg(xArgs, int);
                }
                switch (xSpecInfo.xSpec) {



                case GET_CHAR(CHAR_TYPE, 'c'): {
                    CHAR_TYPE xChar = va_arg(xArgs, CHAR_TYPE);
                    OutputStr(&pxOut, uNumCharsLeft, xSpecInfo, &xChar, 1);
                    break;
                }

                case GET_CHAR(CHAR_TYPE, 'C'): {

                    OTHER_CHAR_TYPE xChar = va_arg(xArgs, OTHER_CHAR_TYPE);
                    OutputStr(&pxOut, uNumCharsLeft, xSpecInfo, &xChar, 1);
                    break;
                }


                case GET_CHAR(CHAR_TYPE, 's'): {
                    OutputStr(&pxOut, uNumCharsLeft, xSpecInfo, va_arg(xArgs, const CHAR_TYPE *), UINT_MAX);
                    break;
                }
                case GET_CHAR(CHAR_TYPE, 'S'): {

                    OutputStr(&pxOut, uNumCharsLeft, xSpecInfo, va_arg(xArgs, const OTHER_CHAR_TYPE *), UINT_MAX);
                    break;
                }



                case GET_CHAR(CHAR_TYPE, 'n'): {
                    int *piCount = va_arg(xArgs, int *);
                    if (piCount) {

                        *piCount = uMaxChars - uNumCharsLeft;
                    }
                    break;
                }





                case GET_CHAR(CHAR_TYPE, '%'): {
                    *pxOut++ = GET_CHAR(CHAR_TYPE, '%');
                    break;
                }



                default: {
                    pxOut += StringCopy(pxOut, pxFmt, Asura_Maths::Min(uNumCharsInSpecification, uNumCharsLeft));
                }
                }
            }
            }




            {
                unsigned int uNumCharsUsed = pxOut - pxOutBeforeOutput;
                ASURA_ASSERT(uNumCharsUsed <= uNumCharsLeft, "");
                uNumCharsLeft -= uNumCharsUsed;
            }
        }



        pxFmt += uNumCharsInSpecification;
    }




    unsigned int uNumCharsWritten = uMaxChars - uNumCharsLeft;


    if (uNumCharsLeft || bForceNul) {

        if (!uNumCharsLeft && uNumCharsWritten) {


            --uNumCharsWritten;
            --pxOut;
        }
        *pxOut++ = 0;
    }

    return uNumCharsWritten;
}




















// match: 0x00CDFA10
unsigned int Asura_PrintfToBfr(char *szBfr, const char *szFormat, va_list xArgs, unsigned int uMaxChars, bool bForceNul)
{
    return InternalPrintfToBfr<char, wchar_t>(szBfr, szFormat, uMaxChars, bForceNul, xArgs, true);
}







// match: 0x00CDFA80
unsigned int Asura_PrintfToBfr(wchar_t *wszBfr, const wchar_t *wszFormat, va_list xArgs, unsigned int uMaxChars, bool bForceNul)
{
    return InternalPrintfToBfr<wchar_t, char>(wszBfr, wszFormat, uMaxChars, bForceNul, xArgs, true);
}









// match: 0x00CDFAF0
unsigned int Asura_PrintfToBfr(char *szBfr, const char *szFormat, unsigned int uMaxChars, bool bForceNul, ...)
{
    va_list xArgs;
    va_start(xArgs, bForceNul);
    unsigned int uNumChars = InternalPrintfToBfr<char, wchar_t>(szBfr, szFormat, uMaxChars, bForceNul, xArgs, false);
    va_end(xArgs);
    return uNumChars;
}








// match: 0x00CDFB70
unsigned int Asura_PrintfToBfr(wchar_t *wszBfr, const wchar_t *wszFormat, unsigned int uMaxChars, bool bForceNul, ...)
{
    va_list xArgs;
    va_start(xArgs, bForceNul);
    unsigned int uNumChars = InternalPrintfToBfr<wchar_t, char>(wszBfr, wszFormat, uMaxChars, bForceNul, xArgs, false);
    va_end(xArgs);
    return uNumChars;
}


















// match: 0x00CE65B0
template<class CHAR_TYPE, class SRC_CHAR_TYPE>
static void OutputStr(CHAR_TYPE **ppxOut, unsigned int uMaxChars, const FmtSpecInfo<CHAR_TYPE> &xSpecInfo, const SRC_CHAR_TYPE *pxData, unsigned int uLen)
{
    CHAR_TYPE *pxOut = *ppxOut;
    unsigned int uCharsLeft = uMaxChars;

    int iWidth = xSpecInfo.iWidth;
    int iPrecision = xSpecInfo.iPrecision;


    {
        if (iWidth == FmtSpecInfo<CHAR_TYPE>::DEFAULT_WIDTH_OR_PRECISION) {


            iWidth = 0;

        } else {

            ASURA_ASSERT(iWidth >= 0, "negative width not supported");
            iWidth = Asura_Maths::Max(iWidth, 0);
        }

        if (iPrecision == FmtSpecInfo<CHAR_TYPE>::DEFAULT_WIDTH_OR_PRECISION) {


            iPrecision = INT_MAX;

        } else {

            ASURA_ASSERT(iPrecision >= 0, "");
        }
    }


    unsigned int uNumCharsToUse = 0;
    if (pxData) {

        const SRC_CHAR_TYPE *pxSrc = pxData;
        while (uNumCharsToUse < uLen && iPrecision-- && *pxSrc++ != 0) {

            ++uNumCharsToUse;
        }

    } else {

        uNumCharsToUse = 6; // "[NULL]"
    }


    unsigned int uPadding = 0;
    if (uNumCharsToUse < static_cast<unsigned int>(iWidth)) {

        uPadding = iWidth - uNumCharsToUse;
    }


    if (!xSpecInfo.bLeftAlign && !xSpecInfo.bPadWithZeroes) {

        for (; uPadding && uCharsLeft; --uPadding, --uCharsLeft) {

            *pxOut++ = GET_CHAR(CHAR_TYPE, ' ');
        }
    }


    {
        const SRC_CHAR_TYPE *pxSrc = pxData;
        if (!pxSrc) GetNullDescriptionString(&pxSrc);

        for (; uNumCharsToUse && uCharsLeft; --uNumCharsToUse, --uCharsLeft) {

            ConvertInputCharToOutputChar(pxOut++, pxSrc++);
        }
    }


    if (xSpecInfo.bLeftAlign || xSpecInfo.bPadWithZeroes) {

        CHAR_TYPE xPadChar = xSpecInfo.bPadWithZeroes ? GET_CHAR(CHAR_TYPE, '0') : GET_CHAR(CHAR_TYPE, ' ');
        for (; uPadding && uCharsLeft; --uPadding, --uCharsLeft) {

            *pxOut++ = xPadChar;
        }
    }


    *ppxOut = pxOut;
}






















// match: 0x00CE6450
template<class CHAR_TYPE>
void OutputUsingVsprintf(CHAR_TYPE **ppxOut, unsigned int uMaxChars, const FmtSpecInfo<CHAR_TYPE> &xSpecInfo, va_list xArgs, const CHAR_TYPE *pxFmtSpec, unsigned int uNumCharsInFmtSpec)
{
    char szTempBuffer[64];
    char szNarrowFmtSpec[NUM_CHARS_TO_ALLOW_FOR_FMT_SPEC_COPY];





    GetNarrowCopyOfFmtSpec(szNarrowFmtSpec, pxFmtSpec, uNumCharsInFmtSpec);
    int iNumCharsWritten = vsprintf(szTempBuffer, szNarrowFmtSpec, xArgs);


    if (iNumCharsWritten > 0) {

        CHAR_TYPE *pxOut = *ppxOut;
        pxOut += StringCopy(pxOut, szTempBuffer, Asura_Maths::Min(static_cast<unsigned int>(iNumCharsWritten), uMaxChars));
        *ppxOut = pxOut;
    }
}

















// match: 0x00CE6020
template<class CHAR_TYPE>
static void ParseFmtSpec(const CHAR_TYPE *pxSpec, va_list xArgs, FmtSpecInfo<CHAR_TYPE> *pxSpecInfo, unsigned int *puNumCharsInSpec, bool *pbNeedsWidthParam, bool *pbNeedsPrecisionParam)
{

    {
        pxSpecInfo->iPrecision = FmtSpecInfo<CHAR_TYPE>::DEFAULT_WIDTH_OR_PRECISION;
        pxSpecInfo->iWidth = FmtSpecInfo<CHAR_TYPE>::DEFAULT_WIDTH_OR_PRECISION;
        pxSpecInfo->xSpec = 0;
        pxSpecInfo->bAlt = false;
        pxSpecInfo->bSpaceForSign = false;
        pxSpecInfo->bLeftAlign = false;
        pxSpecInfo->bShowSign = false;
        pxSpecInfo->bPadWithZeroes = false;
        pxSpecInfo->bIsLongDouble = false;
        pxSpecInfo->bIsShort = false;
        pxSpecInfo->bIsLong = false;
        pxSpecInfo->bIsLongLong = false;
    }

    const CHAR_TYPE *pxNext = pxSpec;


    ASURA_ASSERT(*pxNext == GET_CHAR(CHAR_TYPE, '%'), "");
    ++pxNext;


    {
        bool bWasFlag = true;
        while (bWasFlag) {

            const CHAR_TYPE xNextChar = *pxNext;
            switch (xNextChar) {
            case GET_CHAR(CHAR_TYPE, '#'):

                pxSpecInfo->bAlt = true;
                break;

            case GET_CHAR(CHAR_TYPE, '-'):

                pxSpecInfo->bLeftAlign = true;
                break;

            case GET_CHAR(CHAR_TYPE, '+'):

                pxSpecInfo->bShowSign = true;
                break;

            case GET_CHAR(CHAR_TYPE, ' '):


                pxSpecInfo->bSpaceForSign = true;
                break;

            case GET_CHAR(CHAR_TYPE, '0'):

                pxSpecInfo->bPadWithZeroes = true;
                break;

            default:
                bWasFlag = false;
                break;
            }

            if (bWasFlag) {

                ++pxNext;
            }
        }
    }




    if (*pxNext == GET_CHAR(CHAR_TYPE, '*')) {


        *pbNeedsWidthParam = true;


        ++pxNext;

    } else if (IsDigit(*pxNext)) {

        pxSpecInfo->iWidth = 0;
        do {

            pxSpecInfo->iWidth = pxSpecInfo->iWidth * 10 + (*pxNext - GET_CHAR(CHAR_TYPE, '0'));

        } while (IsDigit(*++pxNext));
    }



    if (*pxNext == GET_CHAR(CHAR_TYPE, '.')) {


        ++pxNext;



        if (*pxNext == GET_CHAR(CHAR_TYPE, '*')) {


            *pbNeedsPrecisionParam = true;


            ++pxNext;

        } else if (IsDigit(*pxNext)) {

            pxSpecInfo->iPrecision = 0;
            do {

                pxSpecInfo->iPrecision = pxSpecInfo->iPrecision * 10 + (*pxNext - GET_CHAR(CHAR_TYPE, '0'));

            } while (IsDigit(*++pxNext));
        }
    }



    {
        bool bWasModifier = true;
        while (bWasModifier) {

            const CHAR_TYPE xNextChar = *pxNext;
            switch (xNextChar) {
            case GET_CHAR(CHAR_TYPE, 'h'):

                pxSpecInfo->bIsShort = true;
                break;

            case GET_CHAR(CHAR_TYPE, 'l'):
                if (pxNext[1] == GET_CHAR(CHAR_TYPE, 'l')) {

                    ++pxNext;

                    pxSpecInfo->bIsLongLong = true;




                } else {

                    pxSpecInfo->bIsLong = true;
                }
                break;

            case GET_CHAR(CHAR_TYPE, 'L'):
                pxSpecInfo->bIsLongDouble = true;
                break;

            default:
                bWasModifier = false;
                break;
            }

            if (bWasModifier) {

                ++pxNext;
            }
        }
    }



    if (*pxNext) {

        pxSpecInfo->xSpec = *pxNext++;
    }

    *puNumCharsInSpec = pxNext - pxSpec;
}

// match: 0x00CDFBF0
bool Asura_StringUtil::GetFloatValue(const char *szToConvert, float *pfValue)
{
    ASURA_ASSERT(szToConvert, "");
    if (!szToConvert || !*szToConvert) {

        return false;
    }

    const char *nptr = szToConvert;
    char c;
    float total = 0.0f;


    while (isspace(*nptr)) {

        ++nptr;
    }

    c = *nptr++;
    const char sign = c;
    if (c == '-' || c == '+') {

        c = *nptr++;
    }

    if (!isdigit(c) && c != '.') return false;

    while (isdigit(c)) {

        total = 10.0f * total + (c - '0');
        c = *nptr++;
    }


    if (c == '.') {

        const float ONE_TENTH = 0.1f;



        float fOneOverDecimalPlace = ONE_TENTH;

        c = *nptr++;
        while (isdigit(c)) {

            total += (c - '0') * fOneOverDecimalPlace;
            fOneOverDecimalPlace *= ONE_TENTH;
            c = *nptr++;
        }
    }


    if (c == 'f') {

        c = *nptr++;
    }



    if (c && !isspace(c)) {

        return false;
    }
    *pfValue = sign == '-' ? -total : total;
    return true;
}

// match: 0x00CDFF20
bool Asura_StringUtil::GetIntValue(const char *szToConvert, int *piValue, bool bForceHex)
{
    ASURA_ASSERT(szToConvert, "");
    if (!szToConvert || !*szToConvert) {

        return false;
    }

    const char *nptr = szToConvert;
    char c;
    int total = 0;


    while (isspace(*nptr)) {

        ++nptr;
    }

    c = *nptr++;
    const char sign = c;
    if (c == '-' || c == '+') {

        c = *nptr++;
    }


    bool bHex = bForceHex;
    if (c == '0') {

        char c2 = *nptr;
        if (c2) {

            if (c2 == 'X' || c2 == 'x') {

                bHex = true;
                c = *++nptr;
                ++nptr;

            } else if (isdigit(c2) && !bForceHex) {


                return false;
            }
        }
    }

    if (bHex) {

        const char *pcStartPos = nptr;

        while (isdigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')) {

            if (c >= 'a' && c <= 'f') {

                total = (total << 4) + (c - 'a' + 10);

            } else if (c >= 'A' && c <= 'F') {

                total = (total << 4) + (c - 'A' + 10);

            } else {

                total = (total << 4) + (c - '0');
            }
            c = *nptr++;
        }


        if (nptr == pcStartPos) return false;

    } else {

        if (!isdigit(c)) return false;

        while (isdigit(c)) {

            total = 10 * total + (c - '0');
            c = *nptr++;
        }
    }



    if (c && !isspace(c)) {

        return false;
    }
    *piValue = sign == '-' ? -total : total;
    return true;
}

// match: 0x00CE02F0
bool Asura_StringUtil::GetBoolValue(const char *szToConvert, bool *pbValue)
{
    ASURA_ASSERT(szToConvert, "");
    if (!szToConvert || !*szToConvert) {

        return false;
    }


    while (*szToConvert && isspace(*szToConvert)) ++szToConvert;

    if (!stricmp(szToConvert, "1") || !stricmp(szToConvert, "true")) {

        *pbValue = true;
        return true;

    } else if (!stricmp(szToConvert, "0") || !stricmp(szToConvert, "false")) {

        *pbValue = false;
        return true;

    } else {

        return false;
    }
}


// match: 0x00CE04B0
bool Asura_StringUtil::GetBoolValue(const wchar_t *szToConvert, bool *pbValue)
{
    ASURA_ASSERT(szToConvert, "");
    if (!szToConvert || !*szToConvert) {

        return false;
    }


    while (*szToConvert && iswspace(*szToConvert)) ++szToConvert;

    if (!wcsicmp(szToConvert, L"1") || !wcsicmp(szToConvert, L"true")) {

        *pbValue = true;
        return true;

    } else if (!wcsicmp(szToConvert, L"0") || !wcsicmp(szToConvert, L"false")) {

        *pbValue = false;
        return true;

    } else {

        return false;
    }
}


// match: 0x00CE0670
bool Asura_StringUtil::GetFloatValue(const wchar_t *szToConvert, float *pfValue)
{
    ASURA_ASSERT(szToConvert, "");
    if (!szToConvert || !*szToConvert) {

        return false;
    }

    const wchar_t *nptr = szToConvert;
    wchar_t c;
    float total = 0.0f;


    while (iswspace(*nptr)) {

        ++nptr;
    }

    c = *nptr++;
    const wchar_t sign = c;
    if (c == '-' || c == '+') {

        c = *nptr++;
    }

    if (!iswdigit(c) && c != '.') return false;

    while (iswdigit(c)) {

        total = 10.0f * total + (c - '0');
        c = *nptr++;
    }


    if (c == '.') {

        const float ONE_TENTH = 0.1f;



        float fOneOverDecimalPlace = ONE_TENTH;

        c = *nptr++;
        while (iswdigit(c)) {

            total += (c - '0') * fOneOverDecimalPlace;
            fOneOverDecimalPlace *= ONE_TENTH;
            c = *nptr++;
        }
    }


    if (c == 'f') {

        c = *nptr++;
    }



    if (c && !iswspace(c)) {

        return false;
    }

    *pfValue = sign == '-' ? -total : total;
    return true;
}






// match: 0x00CE09B0
bool Asura_StringUtil::GetIntValue(const wchar_t *szToConvert, int *piValue, bool bForceHex)
{
    ASURA_ASSERT(szToConvert, "");
    if (!szToConvert || !*szToConvert) {

        return false;
    }

    const wchar_t *nptr = szToConvert;
    wchar_t c;
    int total = 0;


    while (iswspace(*nptr)) {

        ++nptr;
    }

    c = *nptr++;
    const wchar_t sign = c;
    if (c == '-' || c == '+') {

        c = *nptr++;
    }


    bool bHex = bForceHex;
    if (c == '0') {

        wchar_t c2 = *nptr;
        if (c2) {

            if (c2 == 'X' || c2 == 'x') {

                bHex = true;
                c = *++nptr;
                ++nptr;

            } else if (iswdigit(c2) && !bForceHex) {


                return false;
            }
        }
    }

    if (bHex) {

        const wchar_t *pwcStartPosition = nptr;

        while (iswdigit(c) || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')) {

            if (c >= 'a' && c <= 'f') {

                total = (total << 4) + (c - 'a' + 10);

            } else if (c >= 'A' && c <= 'F') {

                total = (total << 4) + (c - 'A' + 10);

            } else {

                total = (total << 4) + (c - '0');
            }
            c = *nptr++;
        }


        if (nptr == pwcStartPosition) return false;

    } else {

        if (!iswdigit(c)) return false;

        while (iswdigit(c)) {

            total = 10 * total + (c - '0');
            c = *nptr++;
        }
    }



    if (c && !iswspace(c)) {

        return false;
    }

    *piValue = sign == '-' ? -total : total;
    return true;
}








// match: 0x00CE0D90
void Asura_StringUtil::ToString(__int64 lValue, Asura_String &xString)
{
    __int64 lSign = 1;
    if (lValue < 0) {

        lSign = -1;
        lValue = -lValue;
    }

    do {

        xString += static_cast<char>(lValue % 10 + '0');
    } while ((lValue /= 10) > 0);

    if (lSign < 0) {

        xString += "-";
    }

    xString.Reverse();
}
// match: 0x00CE0EA0
void Asura_StringUtil::ToString(unsigned __int64 ulValue, Asura_String &xString)
{
    do {

        xString += static_cast<char>(ulValue % 10 + '0');
    } while ((ulValue /= 10) > 0);

    xString.Reverse();
}
// match: 0x00CE0F50
void Asura_StringUtil::ToString(int iValue, Asura_String &xString)
{
    int iSign = 1;
    if (iValue < 0) {

        iSign = -1;
        iValue = -iValue;
    }

    do {

        xString += static_cast<char>(iValue % 10 + '0');
    } while ((iValue /= 10) > 0);

    if (iSign < 0) {

        xString += "-";
    }

    xString.Reverse();
}
// match: 0x00CE1010
void Asura_StringUtil::ToString(unsigned int uValue, Asura_String &xString)
{
    do {

        xString += static_cast<char>(uValue % 10 + '0');
    } while ((uValue /= 10) > 0);

    xString.Reverse();
}
// match: 0x00CE1090
void Asura_StringUtil::ToString(unsigned int uValue, const char *szFormatString, Asura_String &xString)
{
    enum { MAX_UINT_STRING_LENGTH = 64 };
    char s_szBuffer[MAX_UINT_STRING_LENGTH];
    Asura_PrintfToBfr(s_szBuffer, szFormatString, sizeof(s_szBuffer), true, uValue);
    xString = s_szBuffer;
}
// match: 0x00CE1160
void Asura_StringUtil::ToString(float fValue, Asura_String &xString)
{
    enum { MAX_FLOAT_STRING_LENGTH = 64 };
    char s_szBuffer[MAX_FLOAT_STRING_LENGTH];
    Asura_PrintfToBfr(s_szBuffer, "%.6f", sizeof(s_szBuffer), true, Asura_Maths::FtoD(fValue));
    xString = s_szBuffer;
}
// match: 0x00CE1240
void Asura_StringUtil::ToString(float fValue, const char *szFormatString, Asura_String &xString)
{
    enum { MAX_FLOAT_STRING_LENGTH = 64 };
    char s_szBuffer[MAX_FLOAT_STRING_LENGTH];
    Asura_PrintfToBfr(s_szBuffer, szFormatString, sizeof(s_szBuffer), true, Asura_Maths::FtoD(fValue));
    xString = s_szBuffer;
}
// match: 0x00CE1320
void Asura_StringUtil::ToString(const Asura_Vector_3 &xValue, Asura_String &xString)
{
    enum { MAX_VECTOR_STRING_LENGTH = 128 };
    char s_szBuffer[MAX_VECTOR_STRING_LENGTH];
    Asura_PrintfToBfr(s_szBuffer, "( %.6f, %.6f, %.6f )", sizeof(s_szBuffer), true, Asura_Maths::FtoD(xValue.x), Asura_Maths::FtoD(xValue.y), Asura_Maths::FtoD(xValue.z));
    xString = s_szBuffer;
}
// match: 0x00CE1440
void Asura_StringUtil::ToFriendlyByteString(unsigned int uValue, Asura_String &xString)
{


    const unsigned int uOneK = 1024;
    const unsigned int uOneMeg = 1024 * 1024;
    const unsigned int uOneGig = 1024 * 1024 * 1024;
    enum { MAX_STRING_LENGTH = 32 };
    char szBuffer[MAX_STRING_LENGTH];

    if (uValue >= uOneGig) {

        const float fGig = static_cast<float>(uValue) / uOneGig;
        Asura_PrintfToBfr(szBuffer, "%.2f G", sizeof(szBuffer), true, fGig);

    } else if (uValue >= uOneMeg) {

        const float fMeg = static_cast<float>(uValue) / uOneMeg;
        Asura_PrintfToBfr(szBuffer, "%.1f M", sizeof(szBuffer), true, fMeg);

    } else if (uValue >= uOneK) {

        const float fKilo = static_cast<float>(uValue) / uOneK;
        Asura_PrintfToBfr(szBuffer, "%.0f K", sizeof(szBuffer), true, fKilo);

    } else {

        Asura_PrintfToBfr(szBuffer, "%d", sizeof(szBuffer), true, uValue);
    }

    xString = szBuffer;
}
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

    char *szNew = szBfr ? new char[strlen(szBfr) + 1] : NULL;
    if (szNew) strcpy(szNew, szBfr);
    return szNew;
}
// match: 0x00CE1BA0
wchar_t *Asura_StringUtil::Duplicate(const wchar_t *wszBfr)
{

    wchar_t *wszNew = wszBfr ? new wchar_t[wcslen(wszBfr) + 1] : NULL;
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
    char *szNewBfr = new char[uNewSize];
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
// stop: REFERENT recursive call at +0x149 targets ILT 0x00AE6E86 back to 0x00CE2AB0 (tool gap)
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











// match: 0x00CE4370
unsigned int Asura_StringUtil::UTF16ToUTF8(const wchar_t *wszSource, char *szDestination, unsigned int uDestLen)
{
    unsigned int uTotalNumChars = 0;

    if (!wszSource || !szDestination) {

        if (szDestination) {

            *szDestination = 0;
        }
        return 0;
    }


    unsigned int uSourcePos = 0;

    while (wszSource[uSourcePos] && uTotalNumChars + 1 < uDestLen) {

        wchar_t wcCurrent = wszSource[uSourcePos];


        if (wcCurrent < 0x80) {


            szDestination[uTotalNumChars++] = static_cast<char>(wcCurrent & 0x7F);

        } else if (wcCurrent < 0x800) {


            if (uTotalNumChars + 2 >= uDestLen) {


                szDestination[uTotalNumChars] = 0;


                return uTotalNumChars;
            }

            szDestination[uTotalNumChars++] = static_cast<char>(((wcCurrent >> 6) & 0x1F) | 0xC0);
            szDestination[uTotalNumChars++] = static_cast<char>((wcCurrent & 0x3F) | 0x80);

        } else {


            if (uTotalNumChars + 3 >= uDestLen) {


                szDestination[uTotalNumChars] = 0;


                return uTotalNumChars;
            }

            szDestination[uTotalNumChars++] = static_cast<char>(((wcCurrent >> 12) & 0x3F) | 0xE0);
            szDestination[uTotalNumChars++] = static_cast<char>(((wcCurrent >> 6) & 0x3F) | 0x80);
            szDestination[uTotalNumChars++] = static_cast<char>((wcCurrent & 0x3F) | 0x80);
        }
        ++uSourcePos;
    }


    szDestination[uTotalNumChars] = 0;

    return uTotalNumChars;
}

// match: 0x00CE4580
unsigned int Asura_StringUtil::UTF8ToUTF16(const char *szSource, wchar_t *wszDestination, unsigned int uDestLen)
{
    unsigned int uTotalNumChars = 0;

    if (!szSource || !wszDestination) {

        if (wszDestination) {

            *wszDestination = 0;
        }
        return 0;
    }

    const char *pcSource = szSource;


    while (*pcSource && uTotalNumChars + 1 < uDestLen) {

        if ((*pcSource & 0xE0) == 0xE0) {


            wszDestination[uTotalNumChars] = static_cast<wchar_t>(*pcSource++ & 0x0F) << 12;
            wszDestination[uTotalNumChars] += static_cast<wchar_t>(*pcSource++ & 0x3F) << 6;
            wszDestination[uTotalNumChars] += static_cast<wchar_t>(*pcSource++) & 0x3F;
            ++uTotalNumChars;

        } else if ((*pcSource & 0xC0) == 0xC0) {


            wszDestination[uTotalNumChars] = static_cast<wchar_t>(*pcSource++ & 0x1F) << 6;
            wszDestination[uTotalNumChars] += static_cast<wchar_t>(*pcSource++) & 0x3F;
            ++uTotalNumChars;

        } else {

            ASURA_ASSERT(!(*pcSource & 0x80), "UTF8 decoding gone wrong somewhere");

            wszDestination[uTotalNumChars++] = *pcSource++;
        }
    }


    wszDestination[uTotalNumChars] = 0;



    return uTotalNumChars;
}
// match: 0x00CE4820
unsigned int Asura_StringUtil::GetBytesForUTF8(const wchar_t *wszSource)
{
    unsigned int uTotalNumChars = 0;

    if (!wszSource) {

        return 0;
    }


    const wchar_t *wpcSource = wszSource;

    while (*wpcSource) {


        if (*wpcSource < 0x80) {


            ++uTotalNumChars;

        } else if (*wpcSource < 0x800) {


            uTotalNumChars += 2;

        } else {


            uTotalNumChars += 3;
        }
        ++wpcSource;
    }


    ++uTotalNumChars;
    return uTotalNumChars;
}

// match: 0x00CE48E0
unsigned int Asura_StringUtil::GetLengthFromUTF8(const char *szSource)
{
    unsigned int uTotalNumChars = 0;
    const char *pcSource = szSource;


    while (*pcSource) {

        if ((*pcSource & 0xE0) == 0xE0) {


            pcSource += 3;
            ++uTotalNumChars;

        } else if ((*pcSource & 0xC0) == 0xC0) {


            pcSource += 2;
            ++uTotalNumChars;

        } else {

            ASURA_ASSERT(!(*pcSource & 0x80), "UTF8 decoding gone wrong somewhere");

            ++pcSource;
            ++uTotalNumChars;
        }
    }


    ++uTotalNumChars;

    return uTotalNumChars;
}






// match: 0x00CE4A40
void Asura_String::TidyFilename()
{
    if (!Buffer) return;


    bool bLastCharacterWasDirectoryDelimiter = false;



    const char *pcSrc = Buffer;
    char *pcDest = Buffer;


    for (; *pcSrc; ++pcSrc) {

        char cSrcCharacter = *pcSrc;


        if (cSrcCharacter == '/') {

            cSrcCharacter = '\\';
        }

        if (cSrcCharacter == '\\') {


            if (pcSrc == Buffer) {

                bLastCharacterWasDirectoryDelimiter = true;
                continue;
            }


            if (bLastCharacterWasDirectoryDelimiter == true) {

                continue;
            }
            bLastCharacterWasDirectoryDelimiter = true;

        } else {

            bLastCharacterWasDirectoryDelimiter = false;
        }

        *pcDest++ = cSrcCharacter;
    }
    *pcDest++ = 0;


    LengthInCharacters = pcDest - Buffer - 1;



    MemoryAllocatedInBytes = LengthInCharacters + 1;
}

// match: 0x00CE4B60
Asura_String operator+(const Asura_String &xLhs, const Asura_String &xRhs)
{
    Asura_String xResult(xLhs);
    xResult += xRhs;
    return xResult;
}
