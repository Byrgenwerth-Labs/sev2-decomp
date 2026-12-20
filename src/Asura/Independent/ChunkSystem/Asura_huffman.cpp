#include "ChunkSystem/Asura_huffman.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "FileAccess/Asura_FileAccess.h"
#include <stdlib.h>
#include <string.h>

struct HuffItem {
    int Symbol;
    unsigned int Count;
};

struct HuffNode {
    HuffNode *zero;
    HuffNode *one;
    HuffNode *parent;
    unsigned int bits;
};

struct HuffEncode {
    int wid;
    int bits;
};

static void Encode_PerformSymbolCensus(HuffItem *pxCensus, const unsigned char *pucSrc, unsigned int uNumBytes);
static int Encode_SymbolSortCallback(const void *pvCmp1, const void *pvCmp2);
static void Encode_MakeTreeFromCensus(HuffNode *pxTreeNodes, const HuffItem *pxSymbolCensus);
static void Encode_MakeCodeLengthsFromHuffTree(int *piDepths, const HuffNode *pxSymbolCensus);
static void Encode_AdjustDepths(int *piDepths);
static void Encode_MakeEncodeTable(HuffEncode *pxEncodingTable, const HuffItem *item, const int *piDepths);
static unsigned int Encode_EncodeBytes(int *piDest, const unsigned char *pucSrc, unsigned int uNumBytes, const HuffEncode *pxEncodingTable);
static void Decode_MakeDecodeTable(const int *piDepths, const unsigned char *pucByteAssignments, int *piOut);













































// match: 0x00C67440
// stop: MATCH? repeated ucIgnore statics (tool gap)
bool Asura_Huffman_Encoder::AllocateAndCompressForASR(const void *pvSrc, unsigned int uNumBytes, Asura_Huffman_CompressedFileHdr **ppxHdr, unsigned int *puTotalSize, bool bSwapEndianness)
{
    const unsigned int uMaxCompressedDataSize = uNumBytes + sizeof(Asura_Huffman_CompressedFileHdr);

    void *pvBfr = Asura_Allocate(uMaxCompressedDataSize, __FILE__, __LINE__, 0);
    if (!pvBfr) {
        return false;
    }

    Asura_Chunk_Memory_Stream xStream(uMaxCompressedDataSize, pvBfr);





    ASURA_ASSERT(!bSwapEndianness, "Not supported outside tools builds.");
    xStream.Write(8, "AsuraCmp");
    if (CompressToBfr(pvSrc, uNumBytes, puTotalSize, xStream)) {
        *ppxHdr = static_cast<Asura_Huffman_CompressedFileHdr *>(pvBfr);
        return true;
    } else {






        Asura_Deallocate(pvBfr, __FILE__, __LINE__);
        return false;
    }
}
// match: 0x00C677C0
bool Asura_Huffman_Encoder::CompressToBfr(const void *pvSrc, unsigned int uNumBytes, unsigned int *puTotalPackageSize, Asura_Chunk_Memory_Stream &xStream)
{
    HuffItem *pxSymbolCensus = new HuffItem[257];
    HuffNode *pxTreeNodes = new HuffNode[514];
    int *piDepths = new int[12];
    HuffEncode *pxEncodingTable = new HuffEncode[257];

    bool bOK = (pxSymbolCensus && pxTreeNodes && piDepths && pxEncodingTable);
    if (bOK) {
        const unsigned char *pucSrcBytes = static_cast<const unsigned char *>(pvSrc);
        Encode_PerformSymbolCensus(pxSymbolCensus, pucSrcBytes, uNumBytes);
        qsort(pxSymbolCensus, 257, sizeof(HuffItem), Encode_SymbolSortCallback);
        Encode_MakeTreeFromCensus(pxTreeNodes, pxSymbolCensus);
        Encode_MakeCodeLengthsFromHuffTree(piDepths, pxTreeNodes);
        Encode_AdjustDepths(piDepths);
        Encode_MakeEncodeTable(pxEncodingTable, pxSymbolCensus + 256, piDepths);

        Asura_Huffman_Package *pxPackage = static_cast<Asura_Huffman_Package *>(xStream.GetAddress());
        int *piOutput = static_cast<int *>(static_cast<void *>(pxPackage + 1));
        unsigned int uCompressedSize = Encode_EncodeBytes(piOutput, pucSrcBytes, uNumBytes, pxEncodingTable);

        xStream << uCompressedSize;
        xStream << uNumBytes;

        for (int i = 0; i < 11; i++) {
            xStream << piDepths[i + 1];
        }
        for (int i = 0; i < 256; i++) {
            xStream << static_cast<unsigned char>(pxSymbolCensus[i + 1].Symbol);
        }

        if (puTotalPackageSize) {
            *puTotalPackageSize = uCompressedSize + sizeof(Asura_Huffman_CompressedFileHdr);
        }
    }

    delete[] pxEncodingTable;
    delete[] piDepths;
    delete[] pxTreeNodes;
    delete[] pxSymbolCensus;

    return bOK;
}
























// match: 0x00C67B90
unsigned int Asura_Huffman_Decoder::AllocateAndDecompressAllFromASR(const Asura_Huffman_CompressedFileHdr *pxCompFileHdr, void **ppvBfr)
{
    void *pvBfr = Asura_Allocate(pxCompFileHdr->m_xHuffmanPackage.m_uUncompressedDataSize, __FILE__, __LINE__, 0);
    *ppvBfr = pvBfr;
    return pvBfr ? DecompressAll(&pxCompFileHdr->m_xHuffmanPackage, pvBfr) : 0; }
// match: 0x00C67C40
unsigned int Asura_Huffman_Decoder::DecompressAll(const Asura_Huffman_Package *pxPackage, void *pvDest)
{
    Asura_Huffman_Decoder xDecoder;
    xDecoder.Begin(pxPackage);
    unsigned int uNumBytes = xDecoder.Decompress(pvDest, xDecoder.GetDecompressedSize());
    xDecoder.End();
    return uNumBytes; }


// match: 0x00C67D90
Asura_Huffman_Decoder::Asura_Huffman_Decoder()
{



    m_piTable = new int[2048];
}

// match: 0x00C67E20
Asura_Huffman_Decoder::~Asura_Huffman_Decoder()
{
    delete[] m_piTable;
}

// match: 0x00C67E90
void Asura_Huffman_Decoder::Begin(int iFileHandle)
{
    m_puSrcData = 0;
    m_iFileHandle = iFileHandle;
    Asura_FileAccess::Platform_ReadData(m_iFileHandle, &m_xPackage, sizeof(Asura_Huffman_Package));
    SetupCommonState();
}

// match: 0x00C67F20
void Asura_Huffman_Decoder::Begin(const Asura_Huffman_Package *pxPackage)
{
    m_puSrcData = static_cast<const unsigned int *>(static_cast<const void *>(pxPackage + 1));
    m_iFileHandle = -1;
    Asura_Mem::Copy(&this->m_xPackage, pxPackage, sizeof(Asura_Huffman_Package));
    SetupCommonState();
}

// match: 0x00C67FB0
void Asura_Huffman_Decoder::SetupCommonState()
{
    Decode_MakeDecodeTable(m_xPackage.m_aiCodelengthCount, m_xPackage.m_aucByteAssignment, m_piTable);
    m_iAvailable = 0;
    m_iReserve = 0;
    m_iWid = 0;
    m_uBits = 0;
    m_uResBits = 0;
    m_iFill = 0;
    m_uBytesRead = 0;
    m_bJumpIntoLoop = false;
}

// match: 0x00C680A0
void Asura_Huffman_Decoder::End()
{
}













































// match: 0x00C680E0
// stop: MATCH? repeated ucIgnore statics (tool gap)
unsigned int Asura_Huffman_Decoder::Decompress(void *pvDest, unsigned int uNumBytes)
{
    unsigned char *pucDest = static_cast<unsigned char *>(pvDest);
    unsigned char *const pucDestStart = pucDest;
    const short *psTableStart = static_cast<const short *>(static_cast<const void *>(m_piTable));
    const unsigned char *p;

    if (m_bJumpIntoLoop) {
        goto lpent;
    }

    m_bJumpIntoLoop = true;

    do {
        m_iAvailable += m_iWid;
        m_iFill = 31 - m_iAvailable;
        m_uBits <<= m_iFill;

        if (m_iFill > m_iReserve) {
            m_iFill -= m_iReserve;
            m_iAvailable += m_iReserve;
            if (m_iReserve) {
                m_uBits = (m_uBits >> m_iReserve) | (m_uResBits << (32 - m_iReserve));
            }
            if (m_uBytesRead < m_xPackage.m_uCompressedDataSize) {
                if (m_puSrcData) {
                    m_uResBits = *m_puSrcData++;
                } else {
                    Asura_FileAccess::Platform_ReadData(m_iFileHandle, &m_uResBits, 4);
                }
            } else {


















                ASURA_ASSERT(m_uBytesRead == m_xPackage.m_uCompressedDataSize, "");
                m_uResBits = 0;
            }
            m_uBytesRead += 4;
            m_iReserve = 32;
        }

        m_uBits = (m_uBits >> m_iFill) | (m_uResBits << (32 - m_iFill));
        m_uResBits >>= m_iFill;
        m_iReserve -= m_iFill;
        m_iAvailable = 31;
        goto lpent;

        do {
            m_uBits >>= m_iWid;
            *pucDest++ = p[1];
            {
                unsigned int uBytesDecoded = pucDest - pucDestStart;
                if (uBytesDecoded == uNumBytes) {
                    return uBytesDecoded;
                }
            }
        lpent:
            p = static_cast<const unsigned char *>(static_cast<const void *>(psTableStart + (m_uBits & 0xFFE)));
            m_iWid = p[0];
        } while ((m_iAvailable -= m_iWid) >= 0);
    } while (m_iAvailable > -32);

    return pucDest - pucDestStart;
}

// match: 0x00C68520
static void Encode_PerformSymbolCensus(HuffItem *pxCensus, const unsigned char *pucSrc, unsigned int uNumBytes)
{
    for (int i = 0; i < 257; i++) {
        pxCensus[i].Symbol = i;
        pxCensus[i].Count = 0;
    }

    for (; uNumBytes; uNumBytes--) {
        pxCensus[*pucSrc++].Count++;
    }
}

// match: 0x00C685E0
static int Encode_SymbolSortCallback(const void *pvCmp1, const void *pvCmp2)
{
    const unsigned int uCount1 = static_cast<const HuffItem *>(pvCmp1)->Count;
    const unsigned int uCount2 = static_cast<const HuffItem *>(pvCmp2)->Count;

    if (uCount1 > uCount2) {
        return 1;
    } else if (uCount1 < uCount2) {
        return -1;
    } else {
        return 0;
    }
}

// match: 0x00C68650
static void Encode_MakeTreeFromCensus(HuffNode *pxTreeNodes, const HuffItem *pxSymbolCensus)
{
    HuffNode *movdest = pxTreeNodes + 1;
    HuffNode *temp = pxTreeNodes + 257;
    int upperlim;
    int lowerlim;
    int index;
    unsigned int sum;

    for (int i = 0; i < 257; i++) {
        temp[i].zero = 0;
        temp[i].one = 0;
        temp[i].parent = 0;
        temp[i].bits = pxSymbolCensus[i].Count;
    }

    unsigned int uCount = 257;
    while ((upperlim = --uCount) != 0) {
        if (temp[0].zero) {
            temp[0].one->parent = movdest;
            temp[0].zero->parent = movdest;
        }
        if (temp[1].zero) {
            temp[1].zero->parent = temp[1].one->parent = movdest + 1;
        }

        movdest[0] = *temp++;
        movdest[1] = temp[0];
        sum = movdest[0].bits + movdest[1].bits;

        lowerlim = 1;
        while (lowerlim != upperlim) {
            index = (lowerlim + upperlim) >> 1;
            if (sum >= temp[index].bits) {
                lowerlim = index + 1;
            } else {
                upperlim = index;
            }
        }
        index = lowerlim - 1;
        memmove(temp, temp + 1, index * sizeof(HuffNode));
        temp[index].bits = sum;
        temp[index].zero = movdest;
        temp[index].one = movdest + 1;
        movdest += 2;
    }

    *pxTreeNodes = *temp;
    if (pxTreeNodes->zero) {
        pxTreeNodes->one->parent = pxTreeNodes;
        pxTreeNodes->zero->parent = pxTreeNodes;
    }
}

// match: 0x00C68940
static void Encode_MakeCodeLengthsFromHuffTree(int *piDepths, const HuffNode *pxSymbolCensus)
{
    memset(piDepths, 0, 12 * sizeof(int));

    const HuffNode *pxCurNode = pxSymbolCensus;
    const HuffNode *pxBack;
    int iDepth = 0;

    while (true) {
        while (pxCurNode->one) {
            pxCurNode = pxCurNode->one;
            iDepth++;
        }

        piDepths[Asura_Maths::Min(iDepth, 11)]++;

        do {
            pxBack = pxCurNode;
            pxCurNode = pxCurNode->parent;
            if (!iDepth--) {
                return;
            }
        } while (pxBack == pxCurNode->zero);

        pxCurNode = pxCurNode->zero;
        iDepth++;
    }
}

















// match: 0x00C68AC0
static void Encode_AdjustDepths(int *piDepths)
{
    unsigned int items;
    unsigned int sum;
    unsigned int goal = 1 << 11;
    unsigned int gain;
    unsigned int excess;
    unsigned int hi;
    int m;
    int n;
    int busts;
    int promotions;

    for (n = 0, sum = 0, items = 0; n <= 11; n++) {
        items += piDepths[n];
        sum += (goal >> n) * piDepths[n];
    }
    ASURA_ASSERT(items <= goal, "");

    for (n = 10; sum > goal; n--) {
        if (piDepths[n]) {
            gain = (1 << (11 - n)) - 1;
            busts = (sum - goal + gain - 1) / gain;
            busts = (piDepths[n] < busts) ? piDepths[n] : busts;
            piDepths[n] -= busts;
            piDepths[11] += busts;
            sum -= busts * gain;
        }
    }

    excess = goal - sum;
    for (n = 0; excess; n++) {
        hi = 1 << (11 - n);
        for (m = n + 1; m <= 11; m++) {
            gain = hi - (1 << (11 - m));
            if (excess < gain) {
                break;
            }
            if (piDepths[m]) {
                promotions = excess / gain;
                promotions = (piDepths[m] > promotions) ? promotions : piDepths[m];
                piDepths[n] += promotions;
                piDepths[m] -= promotions;
                excess -= promotions * gain;
            }
        }
    }
}

// match: 0x00C68E00
static void Encode_MakeEncodeTable(HuffEncode *pxEncodingTable, const HuffItem *item, const int *piDepths)
{
    unsigned int d;
    unsigned int bitwidth;
    unsigned int depthbit;
    unsigned int bt;
    unsigned int cur;
    const int *dep = piDepths + 1;

    bitwidth = 0;
    cur = 0;

    do {
        do {
            bitwidth++;
            depthbit = 1 << (bitwidth - 1);
            d = *dep++;
        } while (!d);

        while (d--) {
            pxEncodingTable[item->Symbol].wid = bitwidth;
            pxEncodingTable[item->Symbol].bits = cur;
            item--;
            bt = depthbit;
            while (true) {
                cur ^= bt;
                if ((cur & bt) || !bt) {
                    break;
                }
                bt >>= 1;
            }
        }
    } while (cur);
}

// match: 0x00C68F30
static unsigned int Encode_EncodeBytes(int *piDest, const unsigned char *pucSrc, unsigned int uNumBytes, const HuffEncode *pxEncodingTable)
{
    int *start;
    int wid;
    int val;
    int available;
    unsigned int accum = 0;
    unsigned int bits;
    const unsigned char *sourcelim;
    const unsigned char *sourceend;

    if (!uNumBytes) {
        return 0;
    }

    start = piDest;
    sourcelim = sourceend = pucSrc + uNumBytes;
    available = 32;

    if (sourcelim - 32 < sourcelim) {
        sourcelim -= 32;
    } else {
        sourcelim = pucSrc;
    }

    if (pucSrc < sourcelim) {
        do {
            goto lpstart;
            do {
                accum = (accum >> wid) | (bits << (32 - wid));
            lpstart:
                val = *pucSrc++;
                wid = pxEncodingTable[val].wid;
                bits = pxEncodingTable[val].bits;
                available -= wid;
            } while (available >= 0);

            wid += available;
            if (wid) {
                accum = (accum >> wid) | (bits << (32 - wid));
            }
            *piDest++ = accum;
            wid -= available;
            accum = bits << (32 - wid);
            available += 32;
        } while (pucSrc < sourcelim);
    }

    while (true) {
        if (pucSrc < sourceend) {
            val = *pucSrc++;
        } else if (pucSrc == sourceend) {
            val = 256;
            pucSrc++;
        } else {
            break;
        }

        wid = pxEncodingTable[val].wid;
        bits = pxEncodingTable[val].bits;
        available -= wid;
        if (available < 0) {
            wid += available;
            if (wid) {
                accum = (accum >> wid) | (bits << (32 - wid));
            }
            *piDest++ = accum;
            wid -= available;
            accum = bits << (32 - wid);
            available += 32;
        } else {
            accum = (accum >> wid) | (bits << (32 - wid));
        }
    }

    *piDest++ = accum >> available;
    return (piDest - start) * 4;
}

// match: 0x00C69200
static void Decode_MakeDecodeTable(const int *piDepths, const unsigned char *pucByteAssignments, int *piOut)
{
    int count;
    int depthbit;
    int repcount;
    int repspace;
    int thisdepth;
    int temp;
    int lenbits;
    int *outp;
    int o;
    const unsigned char *p;

    o = 0;
    thisdepth = 0;
    repcount = 1 << 11;
    repspace = 1;
    count = 0;
    depthbit = 4;
    p = pucByteAssignments + 255;

    while (true) {
        do {
            thisdepth++;
            depthbit <<= 1;
            repspace <<= 1;
            repcount >>= 1;
        } while ((count = *piDepths++) == 0);

        do {
            if (p < pucByteAssignments) {
                temp = 255;
            } else {
                temp = (*p-- << 8) | thisdepth;
            }
            outp = piOut + (o >> 2);
            lenbits = repcount;
            do {
                unsigned char *pucOutput = static_cast<unsigned char *>(static_cast<void *>(outp));
                pucOutput[0] = static_cast<unsigned char>(temp & 0xFF);
                pucOutput[1] = static_cast<unsigned char>((temp >> 8) & 0xFF);
                pucOutput[2] = static_cast<unsigned char>((temp >> 16) & 0xFF);
                pucOutput[3] = static_cast<unsigned char>((temp >> 24) & 0xFF);
                outp += repspace;
            } while (--lenbits);

            temp = depthbit;
            do {
                temp >>= 1;
                if (temp & 3) {
                    return;
                }
                o ^= temp;
            } while ((o & temp) == 0);
        } while (--count);
    }
}
