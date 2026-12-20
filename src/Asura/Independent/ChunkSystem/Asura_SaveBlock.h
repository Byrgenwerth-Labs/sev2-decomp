#pragma once

#include "zlib/zlib.h"

class Asura_Chunk_Stream;

// vtable: 0x0192F080
// pdbx: 0x550D, 4 bytes
class Asura_SaveBlock_Base {
public:
    // match: 0x00C69840
    // Asura_SaveBlock_Base::~Asura_SaveBlock_Base
    virtual ~Asura_SaveBlock_Base() { } // vtable +0x00
    virtual bool AddData(const void *, unsigned int) = 0; // vtable +0x04
    virtual bool AddPatchData(const void *, unsigned int, unsigned int) = 0; // vtable +0x08
    virtual unsigned int ReadData(void *, unsigned int) const = 0; // vtable +0x0C
    virtual unsigned int SkipData(unsigned int) const = 0; // vtable +0x10
    virtual unsigned int GetBytesRead() const = 0; // vtable +0x14
    virtual unsigned int GetBytesWritten() const = 0; // vtable +0x18
    virtual void RestartRead() const = 0; // vtable +0x1C
    virtual void Clear(bool) = 0; // vtable +0x20
    virtual unsigned int GetSpaceUsed() const; // vtable +0x24
    virtual unsigned int GetSpaceLeft() const = 0; // vtable +0x28
    virtual char *GetStartPtr() = 0; // vtable +0x30
    virtual const char *GetStartPtr() const = 0; // vtable +0x2C
    virtual void *GetAccessPointer(int) = 0; // vtable +0x34
    virtual bool AddAsuraTerminator(); // vtable +0x38
};

// vtable: 0x0192F038
// pdbx: 0x5534, 36 bytes
class Asura_ProtoSaveBlock : public Asura_SaveBlock_Base {
public:
    Asura_ProtoSaveBlock();
    // match: 0x00C697E0
    // Asura_ProtoSaveBlock::~Asura_ProtoSaveBlock
    virtual ~Asura_ProtoSaveBlock() { }
    virtual bool AddData(const void *pSrc, unsigned int uSize);
    virtual bool AddPatchData(const void *pData, unsigned int uNumberOfBytes, unsigned int uPos);
    virtual unsigned int ReadData(void *pDest, unsigned int uSize) const;
    virtual unsigned int SkipData(unsigned int uSize) const;
    virtual unsigned int GetBytesRead() const;
    virtual unsigned int GetBytesWritten() const;
    virtual void RestartRead() const;
    virtual void *GetAccessPointer(int) = 0;
    // match: 0x00C69B70
    // Asura_ProtoSaveBlock::GetCurrentPosition
    const void *GetCurrentPosition() const { return m_pcCurrentPos; }
    // match: 0x00C6A0B0
    // Asura_ProtoSaveBlock::GetSize
    unsigned int GetSize() const { return m_uSpaceUsed; }
    // match: 0x00C69670
    // Asura_ProtoSaveBlock::GetStartPtr
    virtual char *GetStartPtr() { return m_pcStart; }
    // match: 0x00C696B0
    // Asura_ProtoSaveBlock::GetStartPtr
    virtual const char *GetStartPtr() const { return m_pcStart; }
    bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void Clear(bool bWriteFileID);
    void Truncate(unsigned int uLength);
    // match: 0x00C696F0
    // Asura_ProtoSaveBlock::GetSpaceUsed
    virtual unsigned int GetSpaceUsed() const { return m_uSpaceUsed; }
    // match: 0x00C69730
    // Asura_ProtoSaveBlock::GetSpaceLeft
    virtual unsigned int GetSpaceLeft() const { return m_uSpaceLeft; }
protected:
    /* 0x0004 */ char *m_pcStart;
    /* 0x0008 */ char *m_pcCurrentPos;
    /* 0x000C */ mutable char *m_pcCurrentReadPos;
    /* 0x0010 */ unsigned int m_uSize;
    /* 0x0014 */ unsigned int m_uSpaceLeft;
    /* 0x0018 */ unsigned int m_uSpaceUsed;
    /* 0x001C */ mutable unsigned int m_uBytesRead;
    /* 0x0020 */ mutable unsigned int m_uBytesLeftToRead;
};

// vtable: 0x0192F390
// pdbx: 0x5545, 36 bytes
class Asura_StaticSaveBlock : public Asura_ProtoSaveBlock {
public:
    Asura_StaticSaveBlock(int iBufferSize);
protected:
    // match: 0x00C6ACA0
    // Asura_StaticSaveBlock::Asura_StaticSaveBlock
    Asura_StaticSaveBlock() { }
public:
    virtual ~Asura_StaticSaveBlock();
    virtual void *GetAccessPointer(int iNumBytesRequired);
    virtual bool AddData(const void *pSrc, unsigned int uSize);
};

// vtable: 0x0192F4B4
// pdbx: 0x24616, 116 bytes
class Asura_CompressedSaveBlock : public Asura_SaveBlock_Base {
public:
    struct SaveBlockPatch {
        /* 0x0000 */ unsigned int m_uPos;
        /* 0x0004 */ unsigned int m_uNumBytes;
        /* 0x0008 */ char m_acValue[4];
    };
    Asura_CompressedSaveBlock(unsigned int uCompressedSize, bool bUseZlib);
    Asura_CompressedSaveBlock(bool bUseZlib);
    virtual ~Asura_CompressedSaveBlock();
    virtual bool AddData(const void *pSrc, unsigned int uSize);
    virtual bool AddPatchData(const void *pData, unsigned int uNumberOfBytes, unsigned int uPos);
    virtual unsigned int ReadData(void *pDest, unsigned int uSize) const;
    virtual unsigned int SkipData(unsigned int uSize) const;
    virtual unsigned int GetBytesRead() const;
    virtual unsigned int GetBytesWritten() const;
    virtual unsigned int GetSpaceUsed() const;
    virtual unsigned int GetSpaceLeft() const;
    virtual void RestartRead() const;
    void SetCompressedDataPointer(char *pxDataBuffer, unsigned int uSize);
    void UnsetCompressedDataPointer();
    // match: 0x00C6C360
    // Asura_CompressedSaveBlock::Flush
    bool Flush() { return Flush(true); }
private:
    bool Flush(bool bFlushAll);
public:
    virtual void Clear(bool bWriteFileID);
    virtual bool AddAsuraTerminator();
    virtual void *GetAccessPointer(int iNumBytesRequired);
    // match: 0x00C6B0B0
    // Asura_CompressedSaveBlock::GetStartPtr
    virtual char *GetStartPtr() { return m_pcCompressedData; }
    // match: 0x00C6B0F0
    // Asura_CompressedSaveBlock::GetStartPtr
    virtual const char *GetStartPtr() const { return m_pcCompressedData; }
    static void SetMemLevel(unsigned int uMemLevel);
    static void SetWindowBits(unsigned int uWindowBits);
    // match: 0x0102A830
    // Asura_CompressedSaveBlock::GetDeflatedSize
    unsigned int GetDeflatedSize() const { return m_uWritePosInCompressedBuffer; }
private:
    // match: 0x00C6B900
    // Asura_CompressedSaveBlock::FlushHalf
    bool FlushHalf() { return Flush(false); }
    void WriteDataToUncompressedBuffer(const void *pSrc, unsigned int uSize);
    void ReadDataFromUncompressedBuffer(void *pDest, unsigned int uSize) const;
    void SkipDataInUncompressedBuffer(unsigned int uSize) const;
    bool WriteDataToCompressedBuffer(const void *pData, unsigned int uBytesToWrite);
    void Decompress() const;
    bool BeginZlibCompression();
    bool BeginZlibDecompression() const;
    bool EndZlibCompression();
    bool EndZlibDecompression() const;
    /* 0x0004 */ bool m_bOwnsData;
    /* 0x0005 */ bool m_bUseZlib;
    /* 0x0006 */ bool m_bPendingBufferIsFull;
    /* 0x0008 */ char *m_pcCompressedData;
    /* 0x000C */ char *m_pcUncompressedBuffer;
    /* 0x0010 */ char *m_pcUncompressedBuffer_Active;
    /* 0x0014 */ char *m_pcUncompressedBuffer_PendingWrite;
    /* 0x0018 */ unsigned int m_uCompressedSize;
    /* 0x001C */ unsigned int m_uWritePosInUncompressedBuffer;
    /* 0x0020 */ unsigned int m_uWritePosInCompressedBuffer;
    /* 0x0024 */ unsigned int m_uBytesCompressed;
    /* 0x0028 */ mutable unsigned int m_uReadPosInUncompressedBuffer;
    /* 0x002C */ mutable unsigned int m_uReadPosInCompressedBuffer;
    /* 0x0030 */ mutable unsigned int m_uBytesDecompressed;
    /* 0x0034 */ unsigned int m_uBytesWritten;
    /* 0x0038 */ mutable unsigned int m_uBytesRead;
    /* 0x003C */ mutable z_stream_s m_xZlibStream;
    static unsigned int s_uZlibMemLevel;
    static unsigned int s_uZLibWindowBits;
};

// vtable: 0x0192F400
// guess: Asura_ExternalStaticSaveBlock: out-of-line functions in Asura_SaveBlock.cpp (3)
// pdbx: 0x21EAB, 36 bytes
class Asura_ExternalStaticSaveBlock : public Asura_StaticSaveBlock {
public:
    Asura_ExternalStaticSaveBlock(char *pBuffer, int iBufferSize, int iSpaceUsed);
    virtual ~Asura_ExternalStaticSaveBlock();
    bool SetBuffer(char *pBuffer, int iBufferSize, int iSpaceUsed);
};

// vtable: 0x0192F2CC
// guess: Asura_SaveBlock: out-of-line functions in Asura_SaveBlock.cpp (4)
// pdbx: 0x1B787, 40 bytes
class Asura_SaveBlock : public Asura_ProtoSaveBlock {
public:
    Asura_SaveBlock();
    Asura_SaveBlock(const unsigned int uSmallestSize);
    virtual ~Asura_SaveBlock();
    virtual void *GetAccessPointer(int iNumBytesRequired);
private:
    /* 0x0024 */ unsigned int m_uSmallestSize;
};
