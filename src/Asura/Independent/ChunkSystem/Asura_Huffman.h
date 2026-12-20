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

class Asura_Huffman_Decoder {
public:
    static unsigned int AllocateAndDecompressAllFromASR(const Asura_Huffman_CompressedFileHdr *, void **);
    static unsigned int DecompressAll(const Asura_Huffman_Package *, void *);
    Asura_Huffman_Decoder();
    ~Asura_Huffman_Decoder();
    void Begin(int);
    void Begin(const Asura_Huffman_Package *);
    // match: 0x00C67D50
    // Asura_Huffman_Decoder::GetDecompressedSize
    unsigned int GetDecompressedSize() const { return m_xPackage.m_uUncompressedDataSize; }
    unsigned int Decompress(void *, unsigned int);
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

class Asura_Huffman_Encoder {
public:
    static bool AllocateAndCompressForASR(const void *, unsigned int, Asura_Huffman_CompressedFileHdr **, unsigned int *, bool);
    static unsigned int GetReqdBfrSize(unsigned int);
    static bool CompressToBfr(const void *, unsigned int, unsigned int *, Asura_Chunk_Memory_Stream &);
};
