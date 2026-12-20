#include "Core/Asura_Checksum.h"
#include "Core/Memory/Asura_Mem.h"
#include <string.h>




































// data: 0x01A2CA08
static unsigned char PADDING[64] = { 0x80 };




























// guess: macro names for the four repeated checksum operations.
#define F(x, y, z) (((x) & (y)) | (~(x) & (z)))
#define G(x, y, z) (((x) & (z)) | (~(z) & (y)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | ~(z)))

#define STEP(fn, a, b, c, d, x, s, ac) { \
    (a) += fn(b, c, d) + (x) + (ac); \
    (a) = ((a) << (s)) | ((a) >> (32 - (s))); \
    (a) += (b); \
}
























// match: 0x00C8C640
void Asura_Checksum::Initialise()
{
    m_xContext.uCount[0] = 0;
    m_xContext.uCount[1] = 0;


    m_xContext.uState[0] = 0x67452301;
    m_xContext.uState[1] = 0xefcdab89;
    m_xContext.uState[2] = 0x98badcfe;
    m_xContext.uState[3] = 0x10325476;
}




// match: 0x00C8C6C0
void Asura_Checksum::Update(const unsigned char *pucInputBuffer, unsigned int uInputLen)
{
    unsigned int i, uIndex, uPartLen;


    uIndex = (m_xContext.uCount[0] >> 3) & 0x3f;


    if ((m_xContext.uCount[0] += uInputLen << 3) < (uInputLen << 3)) {

        ++m_xContext.uCount[1];
    }
    m_xContext.uCount[1] += uInputLen >> 29;

    uPartLen = 64 - uIndex;



    if (uInputLen >= uPartLen) {

        Asura_Mem::Copy(&m_xContext.ucBuffer[uIndex], pucInputBuffer, uPartLen);
        Transform(m_xContext.uState, m_xContext.ucBuffer);

        for (i = uPartLen; i + 63 < uInputLen; i += 64) {

            Transform(m_xContext.uState, &pucInputBuffer[i]);
        }

        uIndex = 0;

    } else {

        i = 0;
    }


    Asura_Mem::Copy(&m_xContext.ucBuffer[uIndex], &pucInputBuffer[i], uInputLen - i);
}



// match: 0x00C8C840
// stop: gate links memset directly to the CRT import thunk, skipping the target's incremental-link thunk.
void Asura_Checksum::Finalise(unsigned char aucOutput[CHECKSUM_LENGTH])
{
    unsigned char ucBits[8];
    unsigned int uIndex, uPadLen;


    Encode(ucBits, m_xContext.uCount, sizeof(ucBits));



    uIndex = (m_xContext.uCount[0] >> 3) & 0x3f;
    uPadLen = (uIndex < 56) ? 56 - uIndex : 120 - uIndex;
    Update(PADDING, uPadLen);


    Update(ucBits, sizeof(ucBits));

    Encode(aucOutput, m_xContext.uState, CHECKSUM_LENGTH);



    memset(&m_xContext, 0, sizeof(m_xContext));
}

// match: 0x00C8C990
// stop: gate links memset directly to the CRT import thunk, skipping the target's incremental-link thunk.
void Asura_Checksum::Transform(unsigned int auState[4], const unsigned char *ucBlock)
{
    unsigned int a = auState[0];
    unsigned int b = auState[1];
    unsigned int c = auState[2];
    unsigned int d = auState[3];
    unsigned int x[16];

    Decode(x, ucBlock, sizeof(x));


    STEP(F, a, b, c, d, x[0], 7, 0xd76aa478);
    STEP(F, d, a, b, c, x[1], 12, 0xe8c7b756);
    STEP(F, c, d, a, b, x[2], 17, 0x242070db);
    STEP(F, b, c, d, a, x[3], 22, 0xc1bdceee);
    STEP(F, a, b, c, d, x[4], 7, 0xf57c0faf);
    STEP(F, d, a, b, c, x[5], 12, 0x4787c62a);
    STEP(F, c, d, a, b, x[6], 17, 0xa8304613);
    STEP(F, b, c, d, a, x[7], 22, 0xfd469501);
    STEP(F, a, b, c, d, x[8], 7, 0x698098d8);
    STEP(F, d, a, b, c, x[9], 12, 0x8b44f7af);
    STEP(F, c, d, a, b, x[10], 17, 0xffff5bb1);
    STEP(F, b, c, d, a, x[11], 22, 0x895cd7be);
    STEP(F, a, b, c, d, x[12], 7, 0x6b901122);
    STEP(F, d, a, b, c, x[13], 12, 0xfd987193);
    STEP(F, c, d, a, b, x[14], 17, 0xa679438e);
    STEP(F, b, c, d, a, x[15], 22, 0x49b40821);


    STEP(G, a, b, c, d, x[1], 5, 0xf61e2562);
    STEP(G, d, a, b, c, x[6], 9, 0xc040b340);
    STEP(G, c, d, a, b, x[11], 14, 0x265e5a51);
    STEP(G, b, c, d, a, x[0], 20, 0xe9b6c7aa);
    STEP(G, a, b, c, d, x[5], 5, 0xd62f105d);
    STEP(G, d, a, b, c, x[10], 9, 0x02441453);
    STEP(G, c, d, a, b, x[15], 14, 0xd8a1e681);
    STEP(G, b, c, d, a, x[4], 20, 0xe7d3fbc8);
    STEP(G, a, b, c, d, x[9], 5, 0x21e1cde6);
    STEP(G, d, a, b, c, x[14], 9, 0xc33707d6);
    STEP(G, c, d, a, b, x[3], 14, 0xf4d50d87);
    STEP(G, b, c, d, a, x[8], 20, 0x455a14ed);
    STEP(G, a, b, c, d, x[13], 5, 0xa9e3e905);
    STEP(G, d, a, b, c, x[2], 9, 0xfcefa3f8);
    STEP(G, c, d, a, b, x[7], 14, 0x676f02d9);
    STEP(G, b, c, d, a, x[12], 20, 0x8d2a4c8a);


    STEP(H, a, b, c, d, x[5], 4, 0xfffa3942);
    STEP(H, d, a, b, c, x[8], 11, 0x8771f681);
    STEP(H, c, d, a, b, x[11], 16, 0x6d9d6122);
    STEP(H, b, c, d, a, x[14], 23, 0xfde5380c);
    STEP(H, a, b, c, d, x[1], 4, 0xa4beea44);
    STEP(H, d, a, b, c, x[4], 11, 0x4bdecfa9);
    STEP(H, c, d, a, b, x[7], 16, 0xf6bb4b60);
    STEP(H, b, c, d, a, x[10], 23, 0xbebfbc70);
    STEP(H, a, b, c, d, x[13], 4, 0x289b7ec6);
    STEP(H, d, a, b, c, x[0], 11, 0xeaa127fa);
    STEP(H, c, d, a, b, x[3], 16, 0xd4ef3085);
    STEP(H, b, c, d, a, x[6], 23, 0x04881d05);
    STEP(H, a, b, c, d, x[9], 4, 0xd9d4d039);
    STEP(H, d, a, b, c, x[12], 11, 0xe6db99e5);
    STEP(H, c, d, a, b, x[15], 16, 0x1fa27cf8);
    STEP(H, b, c, d, a, x[2], 23, 0xc4ac5665);


    STEP(I, a, b, c, d, x[0], 6, 0xf4292244);
    STEP(I, d, a, b, c, x[7], 10, 0x432aff97);
    STEP(I, c, d, a, b, x[14], 15, 0xab9423a7);
    STEP(I, b, c, d, a, x[5], 21, 0xfc93a039);
    STEP(I, a, b, c, d, x[12], 6, 0x655b59c3);
    STEP(I, d, a, b, c, x[3], 10, 0x8f0ccc92);
    STEP(I, c, d, a, b, x[10], 15, 0xffeff47d);
    STEP(I, b, c, d, a, x[1], 21, 0x85845dd1);
    STEP(I, a, b, c, d, x[8], 6, 0x6fa87e4f);
    STEP(I, d, a, b, c, x[15], 10, 0xfe2ce6e0);
    STEP(I, c, d, a, b, x[6], 15, 0xa3014314);
    STEP(I, b, c, d, a, x[13], 21, 0x4e0811a1);
    STEP(I, a, b, c, d, x[4], 6, 0xf7537e82);
    STEP(I, d, a, b, c, x[11], 10, 0xbd3af235);
    STEP(I, c, d, a, b, x[2], 15, 0x2ad7d2bb);
    STEP(I, b, c, d, a, x[9], 21, 0xeb86d391);

    auState[0] += a;
    auState[1] += b;
    auState[2] += c;
    auState[3] += d;



    memset(x, 0, sizeof(x));
}




// match: 0x00C8DBE0
void Asura_Checksum::Encode(unsigned char *pucOutput, const unsigned int *puInput, unsigned int uLength)
{
    unsigned int i, j;

    for (i = 0, j = 0; j < uLength; i++, j += 4) {

        pucOutput[j] = static_cast<unsigned char>(puInput[i] & 0xff);
        pucOutput[j + 1] = static_cast<unsigned char>((puInput[i] >> 8) & 0xff);
        pucOutput[j + 2] = static_cast<unsigned char>((puInput[i] >> 16) & 0xff);
        pucOutput[j + 3] = static_cast<unsigned char>((puInput[i] >> 24) & 0xff);
    }
}



// match: 0x00C8DCE0
void Asura_Checksum::Decode(unsigned int *puOutput, const unsigned char *pucInput, unsigned int uLength)
{
    unsigned int i, j;

    for (i = 0, j = 0; j < uLength; i++, j += 4) {

        puOutput[i] = static_cast<unsigned int>(pucInput[j])
                    | (static_cast<unsigned int>(pucInput[j + 1]) << 8)
                    | (static_cast<unsigned int>(pucInput[j + 2]) << 16)
                    | (static_cast<unsigned int>(pucInput[j + 3]) << 24);
    }
}











// match: 0x00C8DDA0
void Asura_Checksum::EncodeFromBuffer(const unsigned char *pucBuffer, unsigned int uDataLength, unsigned char aucOutput[CHECKSUM_LENGTH])
{
    Asura_Checksum xTempChecksumContext;

    // The target explicitly initialises the context again after construction.
    xTempChecksumContext.Initialise();


    xTempChecksumContext.Update(pucBuffer, uDataLength);


    xTempChecksumContext.Finalise(aucOutput);
}










// match: 0x00C8DEE0
// stop: gate links memcmp directly to the CRT import thunk, skipping the target's incremental-link thunk.
bool Asura_Checksum::Compare(const unsigned char aucChecksum1[CHECKSUM_LENGTH], const unsigned char aucChecksum2[CHECKSUM_LENGTH])
{
    return memcmp(aucChecksum1, aucChecksum2, CHECKSUM_LENGTH) == 0;
}
