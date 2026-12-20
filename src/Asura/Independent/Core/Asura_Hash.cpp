#include "Core/Asura_Hash.h"











































































































































































































































































































































































































// match: 0x00CA24D0
unsigned int Asura_ConcatenateHashID(const unsigned int uInitialHash, const char *szString)
{
    if (!szString) { return uInitialHash; }
    unsigned int uHash = uInitialHash;
    char cThisChar;

    for (; *szString; ++szString) {

        cThisChar = *szString;

        if (cThisChar >= 'A' && cThisChar <= 'Z') {

            cThisChar += 'a' - 'A';

        } else if (cThisChar == '\\') {


            cThisChar = '/';
        }

        uHash = (uHash << 5) - uHash + cThisChar;
    }

    return uHash;
}
// match: 0x00CA2590
unsigned __int64 Asura_ConcatenateHash64ID(const unsigned __int64 uInitialHash, const char *szString)
{
    if (!szString) { return uInitialHash; }
    unsigned __int64 uHash = uInitialHash;
    char cThisChar;

    for (; *szString; ++szString) {

        cThisChar = *szString;

        if (cThisChar >= 'A' && cThisChar <= 'Z') {

            cThisChar += 'a' - 'A';

        } else if (cThisChar == '\\') {


            cThisChar = '/';
        }

        uHash = (uHash << 5) - uHash + cThisChar;
    }

    return uHash;
}

// match: 0x00CA2690
unsigned int Asura_GetHashID(const char *szString)
{
    if (!szString) { return 0; }






    unsigned int uHash = Asura_ConcatenateHashID(0, szString);





    return uHash;
}
// match: 0x00CA2700
unsigned __int64 Asura_GetHash64ID(const char *szString)
{
    if (!szString) { return 0; }

    unsigned __int64 uHash = Asura_ConcatenateHash64ID(0, szString);

    return uHash;
}

// match: 0x00CA2770
unsigned int Asura_GetHashID_IgnoreExtension(const char *szString)
{
    if (!szString) { return 0; }







    const char *pcFinalDot = 0;
    const char *pcStringIter = szString;
    while (*pcStringIter) {

        if (*pcStringIter == '.') {

            pcFinalDot = pcStringIter;
        }
        ++pcStringIter;
    }

    unsigned int uHash = 0;
    char cThisChar;
    for (; *szString && szString != pcFinalDot; ++szString) {

        cThisChar = *szString;

        if (cThisChar >= 'A' && cThisChar <= 'Z') {

            cThisChar += 'a' - 'A';

        } else if (cThisChar == '\\') {


            cThisChar = '/';
        }

        uHash = (uHash << 5) - uHash + cThisChar;
    }











    return uHash;
}
// match: 0x00CA2880
unsigned int Asura_ConcatenateHashID_Binary(unsigned int uInitialHash, const void *pvData, unsigned int uNumBytes)
{
    unsigned int uHash = uInitialHash;
    if (pvData && uNumBytes) {

        const unsigned char *pucData = static_cast<const unsigned char *>(pvData);
        while (uNumBytes--) {

            uHash = (uHash << 5) - uHash + *pucData++;
        }
    }

    return uHash;
}
// match: 0x00CA2920
unsigned int Asura_GetHashID_Binary(const void *pvData, unsigned int uNumBytes)
{





    unsigned int uHash = 0x9E3779B9;
    return Asura_ConcatenateHashID_Binary(uHash, pvData, uNumBytes);
}










































































































// data: 0x01A45410
const Asura_Hash_ID_Wrapper xASURA_HASH_ID_WRAPPER_UNSET(0);
