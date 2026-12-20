#pragma once

class Asura_Chunk_Memory_Stream;

class Asura_Huffman_Package {
public:
    unsigned int m_uCompressedDataSize;
    unsigned int m_uUncompressedDataSize;
    int m_aiCodelengthCount[11];
    unsigned char m_aucByteAssignment[256];
};

class Asura_Huffman_CompressedFileHdr {
public:
    char m_acASRFileID[8];
    Asura_Huffman_Package m_xHuffmanPackage;
};

class Asura_Huffman_Encoder {
public:
    static bool AllocateAndCompressForASR(const void *pvSrc, unsigned int uNumBytes, Asura_Huffman_CompressedFileHdr **ppxHdr, unsigned int *puTotalSize, bool bSwapEndianness);
    static unsigned int GetReqdBfrSize(unsigned int);
    static bool CompressToBfr(const void *pvSrc, unsigned int uNumBytes, unsigned int *puTotalPackageSize, Asura_Chunk_Memory_Stream &xStream);
};

class Asura_Huffman_Decoder {
public:
    static unsigned int AllocateAndDecompressAllFromASR(const Asura_Huffman_CompressedFileHdr *pxCompFileHdr, void **ppvBfr);
    static unsigned int DecompressAll(const Asura_Huffman_Package *pxPackage, void *pvDest);
    Asura_Huffman_Decoder();
    ~Asura_Huffman_Decoder();
    void Begin(int iFileHandle);
    void Begin(const Asura_Huffman_Package *pxPackage);
    // match: 0x00C67D50
    unsigned int GetDecompressedSize() const { return m_xPackage.m_uUncompressedDataSize; }
    unsigned int Decompress(void *pvDest, unsigned int uNumBytes);
    void End();
private:
    void SetupCommonState();
    const unsigned int *m_puSrcData;
    int m_iFileHandle;
    Asura_Huffman_Package m_xPackage;
    int *m_piTable;
    int m_iAvailable;
    int m_iReserve;
    int m_iWid;
    unsigned int m_uBits;
    unsigned int m_uResBits;
    int m_iFill;
    unsigned int m_uBytesRead;
    bool m_bJumpIntoLoop;
};
