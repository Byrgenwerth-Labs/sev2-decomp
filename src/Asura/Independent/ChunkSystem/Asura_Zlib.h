#pragma once

#include "zlib/zlib.h"

struct Asura_Zlib_Header {
    unsigned int m_uBigEndian;
    unsigned int m_uCompressedSize;
    unsigned int m_uUncompressedSize;
};

class Asura_Zlib_Decoder {
public:
    Asura_Zlib_Decoder();
    ~Asura_Zlib_Decoder();
    void Begin(const void *pSource);
    void Begin(int iFileHandle);
    // match: 0x00F5D980
    unsigned int GetDecompressedSize() const { return m_xHeader.m_uUncompressedSize; }
    unsigned int Decompress(void *pDest, unsigned int uNumBytes);
    void End();

private:
    void SetupCommonState();

    const unsigned char *m_pucSource;
    int m_iFileHandle;
    Asura_Zlib_Header m_xHeader;
    unsigned char *m_pucInputBuffer;
    unsigned char *m_pucOutputBuffer;
    unsigned int m_uRemainingSource;
    unsigned char *m_pucOutputBufferReadPos;
    unsigned int m_uOutputBufferBytesLeft;
    bool m_bStreamOpen;
    z_stream_s m_xZlibStream;
};
