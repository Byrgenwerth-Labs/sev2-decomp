#include "Core/Asura_Encrypt.h"
#include "Core/Asura_Endian.h"


















// data: 0x01A2CA98
char Asura_Encrypt::s_acTEA_Key[16] = { '_', 'P', 'A', 'K', '9', 'T', 'E', 'H', 'A', 'W', 'E', 'S', 'O', 'M', 'E', '_' };

// match: 0x00C911F0
// stop: MATCH? data_address cannot distinguish the two ucIgnore statics in this function.
void Asura_Encrypt::TEA_Encrypt(void *pData, const unsigned int uDataSize, const bool bByteSwap)
{


    if (uDataSize < 8 || uDataSize % 8) {
        // The original asserts the remainder itself on this error path.
        ASURA_ASSERT(uDataSize >= 8, "Need at least 64 bits to TEA Encrypt");
        ASURA_ASSERT(uDataSize % 8, "TEA Encrypt needs quad word aligned data");
        return;
    }

    // RULE-EXCEPTION: R4, the PDB types the key as char[16] and the four loads as unsigned int.
    const unsigned int *puKey = reinterpret_cast<const unsigned int *>(s_acTEA_Key);






    const unsigned int uKey0 = puKey[0];
    const unsigned int uKey1 = puKey[1];
    const unsigned int uKey2 = puKey[2];
    const unsigned int uKey3 = puKey[3];


    const unsigned int uDelta = 0x9e3779b9;


    unsigned int *puCurrentBlock = static_cast<unsigned int *>(pData);
    unsigned int uBlock = uDataSize / 8;


    while (uBlock) {

        unsigned int uPart1 = bByteSwap ? Asura_Endian::SwapBytes(puCurrentBlock[0]) : puCurrentBlock[0];
        unsigned int uPart2 = bByteSwap ? Asura_Endian::SwapBytes(puCurrentBlock[1]) : puCurrentBlock[1];
        unsigned int uSum = 0;


        for (unsigned int u = 0; u < 32; ++u) {

            uSum += uDelta;
            uPart1 += (uPart2 << 4) + (uKey0 ^ uPart2) + (uSum ^ (uPart2 >> 5)) + uKey1;
            uPart2 += (uPart1 << 4) + (uKey2 ^ uPart1) + (uSum ^ (uPart1 >> 5)) + uKey3;
        }

        if (bByteSwap) {

            uPart1 = Asura_Endian::SwapBytes(uPart1);
            uPart2 = Asura_Endian::SwapBytes(uPart2);
        }

        puCurrentBlock[0] = uPart1;
        puCurrentBlock[1] = uPart2;


        --uBlock;
        puCurrentBlock += 2;
    }
}
// match: 0x00C91500
// stop: MATCH? data_address cannot distinguish the two ucIgnore statics in this function.
void Asura_Encrypt::TEA_Decrypt(void *pData, const unsigned int uDataSize)
{
    if (uDataSize < 8 || uDataSize % 8) {
        // The original asserts the remainder itself on this error path.
        ASURA_ASSERT(uDataSize >= 8, "Need at least 64 bits to TEA Encrypt");
        ASURA_ASSERT(uDataSize % 8, "TEA Encrypt needs quad word aligned data");
        return;
    }

    // RULE-EXCEPTION: R4, the PDB types the key as char[16] and the four loads as unsigned int.
    const unsigned int *puKey = reinterpret_cast<const unsigned int *>(s_acTEA_Key);






    const unsigned int uKey0 = puKey[0];
    const unsigned int uKey1 = puKey[1];
    const unsigned int uKey2 = puKey[2];
    const unsigned int uKey3 = puKey[3];


    const unsigned int uDelta = 0x9e3779b9;


    unsigned int *puCurrentBlock = static_cast<unsigned int *>(pData);
    unsigned int uBlock = uDataSize / 8;


    while (uBlock) {

        unsigned int uPart1 = puCurrentBlock[0];
        unsigned int uPart2 = puCurrentBlock[1];
        unsigned int uSum = uDelta << 5;


        for (unsigned int u = 0; u < 32; ++u) {

            uPart2 -= (uPart1 << 4) + (uKey2 ^ uPart1) + (uSum ^ (uPart1 >> 5)) + uKey3;
            uPart1 -= (uPart2 << 4) + (uKey0 ^ uPart2) + (uSum ^ (uPart2 >> 5)) + uKey1;
            uSum -= uDelta;
        }

        puCurrentBlock[0] = uPart1;
        puCurrentBlock[1] = uPart2;


        --uBlock;
        puCurrentBlock += 2;
    }
}

// match: 0x00C91770
void Asura_Encrypt::TEA_SetKey(const char *pcKey, const unsigned int uKeySize)
{


    if (uKeySize != sizeof(s_acTEA_Key)) {
#pragma warning(suppress : 4127) // The assertion stringizes false.
        ASURA_ASSERT(false, "TEA Key must be 128 bits");
        return;
    }

    Asura_Mem::Copy(s_acTEA_Key, pcKey, sizeof(s_acTEA_Key));
}

// match: 0x00C91830
void Asura_Encrypt::TEA_ResetKey()
{
    char acDefault[16] = { '_', 'P', 'A', 'K', '9', 'T', 'E', 'H', 'A', 'W', 'E', 'S', 'O', 'M', 'E', '_' };
    Asura_Mem::Copy(s_acTEA_Key, acDefault, sizeof(s_acTEA_Key));
}
