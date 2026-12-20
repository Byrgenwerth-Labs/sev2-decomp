




















#include "ChunkSystem/Asura_SaveBlock.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Asura_Huffman.h"
#include "ChunkSystem/Asura_ZLib.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "Core/Asura_Maths.h"

// data: 0x0192F034
static const unsigned int uASURA_COMPRESSEDSAVEBLOCK_BUFFERSIZE = 32768;
static const unsigned int uASURA_COMPRESSEDSAVEBLOCK_HALFBUFFERSIZE = uASURA_COMPRESSEDSAVEBLOCK_BUFFERSIZE / 2;

// data: 0x01A2C904
unsigned int Asura_CompressedSaveBlock::s_uZLibWindowBits = 10;
// data: 0x01A2C908
unsigned int Asura_CompressedSaveBlock::s_uZlibMemLevel = 4;
// data: 0x01A44F65
static bool dbg_bUncompressed = false;


// match: 0x00C69470
bool Asura_SaveBlock_Base::AddAsuraTerminator()
{
    int aiZeros[4];
    aiZeros[0] = 0;
    aiZeros[1] = 0;
    aiZeros[2] = 0;
    aiZeros[3] = 0;
    return AddData(&aiZeros, 16u);
}
// match: 0x00C69540
unsigned int Asura_SaveBlock_Base::GetSpaceUsed() const {
    return GetBytesWritten();
}









// match: 0x00C695A0
Asura_ProtoSaveBlock::Asura_ProtoSaveBlock()
    : m_pcStart(NULL), m_pcCurrentPos(NULL), m_pcCurrentReadPos(NULL), m_uSize(0u), m_uSpaceLeft(0u), m_uSpaceUsed(0u), m_uBytesRead(0u), m_uBytesLeftToRead(0u)
{
}
// match: 0x00C69940
bool Asura_ProtoSaveBlock::AddData(const void *pSrc, unsigned int uSize)
{
    void *pDest;


    ASURA_ASSERT(uSize > 0, "Invalid data size.");

    pDest = GetAccessPointer(uSize);
    if (pDest == NULL) {
        return false;
    }
    Asura_Mem::Copy(pDest, pSrc, uSize);
    return true;



}

// match: 0x00C69A30
bool Asura_ProtoSaveBlock::AddPatchData(const void *pData, unsigned int uNumberOfBytes, unsigned int uPos)
{
    ASURA_ASSERT(uNumberOfBytes == 4, "only expecting this to be used for 4-byte values");


    ASURA_ASSERT(reinterpret_cast<const char*>(GetCurrentPosition()) >= (m_pcStart + uPos + uNumberOfBytes), "Cannot insert here as it will over-run the buffer"); // RULE-EXCEPTION: R4, original assert string uses reinterpret_cast<const char*>
    Asura_Mem::Copy(m_pcStart + uPos, pData, uNumberOfBytes);
    return true;
}
// match: 0x00C69BB0
unsigned int Asura_ProtoSaveBlock::ReadData(void *pDest, unsigned int uSize) const
{
    ASURA_ASSERT(m_pcCurrentReadPos, "didn't set read pos in save block");
    unsigned int uBytesToRead = Asura_Maths::Min<unsigned int>(uSize, m_uBytesLeftToRead);
    Asura_Mem::Copy(pDest, m_pcCurrentReadPos, uBytesToRead);
    m_pcCurrentReadPos = m_pcCurrentReadPos + uBytesToRead;
    m_uBytesRead = m_uBytesRead + uBytesToRead;
    m_uBytesLeftToRead = m_uBytesLeftToRead - uBytesToRead;
    return uBytesToRead;
}
// match: 0x00C69CD0
unsigned int Asura_ProtoSaveBlock::SkipData(unsigned int uSize) const
{
    ASURA_ASSERT(m_pcCurrentReadPos, "didn't set read pos in save block");
    unsigned int uBytesToSkip = Asura_Maths::Min<unsigned int>(uSize, m_uBytesLeftToRead);
    m_pcCurrentReadPos = m_pcCurrentReadPos + uBytesToSkip;
    m_uBytesRead = m_uBytesRead + uBytesToSkip;
    m_uBytesLeftToRead = m_uBytesLeftToRead - uBytesToSkip;
    return uBytesToSkip;
}

// match: 0x00C69DD0
unsigned int Asura_ProtoSaveBlock::GetBytesRead() const
{
    return m_uBytesRead;
}

// match: 0x00C69E10
unsigned int Asura_ProtoSaveBlock::GetBytesWritten() const
{
    return static_cast<const char *>(GetCurrentPosition()) - GetStartPtr();
}
// match: 0x00C69E90
void Asura_ProtoSaveBlock::RestartRead() const
{
    m_pcCurrentReadPos = m_pcStart;
    m_uBytesRead = 0u;
    m_uBytesLeftToRead = m_uSpaceUsed;
}
// match: 0x00C69EF0
void Asura_ProtoSaveBlock::Clear(bool bWriteFileID)
{
    m_pcCurrentPos = m_pcStart;
    m_uSpaceLeft = m_uSize;
    m_uSpaceUsed = 0u;
    if (bWriteFileID) {
        AddData("Asura   ", 8u);
    }
}






























































// match: 0x00C69F90
bool Asura_ProtoSaveBlock::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    const unsigned int uDataSize = GetSize() - 8;
    const char *pcData = GetStartPtr() + 8;
    if (xStream.Write(uDataSize, pcData) == uDataSize) {
        return true;
    } else {




        ASURA_ASSERT(false, "Wrote incorrect number of bytes.");
        return false;
    }
}
// match: 0x00C6A0F0
void Asura_ProtoSaveBlock::Truncate(unsigned int uLength)
{
    if (uLength > m_uSpaceUsed) {

        ASURA_ASSERT(0, "Can't truncate to larger size.");
        return;
    }
    const unsigned int uDiff = m_uSpaceUsed - uLength;
    m_uSpaceUsed = m_uSpaceUsed - uDiff;
    m_uSpaceLeft = m_uSpaceLeft + uDiff;
    m_pcCurrentPos = m_pcCurrentPos - uDiff;
}




// match: 0x00C6A1F0
Asura_SaveBlock::Asura_SaveBlock()
{
    m_pcStart = NULL;
    m_pcCurrentPos = NULL;
    m_uSize = 0u;
    m_uSpaceLeft = 0u;
    m_uSpaceUsed = 0u;
    m_uSmallestSize = 0x20000;

    AddData("Asura   ", 8u);
}
// match: 0x00C6A320
Asura_SaveBlock::Asura_SaveBlock(const unsigned int uSmallestSize)
{
    m_pcStart = NULL;
    m_pcCurrentPos = NULL;
    m_uSize = 0u;
    m_uSpaceLeft = 0u;
    m_uSpaceUsed = 0u;
    m_uSmallestSize = uSmallestSize;
    AddData("Asura   ", 8u);
}


// match: 0x00C6A3E0
Asura_SaveBlock::~Asura_SaveBlock()
{
    delete[] m_pcStart;
}




// match: 0x00C6A460
void *Asura_SaveBlock::GetAccessPointer(int iNumBytesRequired)
{


    ASURA_ASSERT(iNumBytesRequired > 0, "Invalid data size.");
    if (iNumBytesRequired < 0) {
        return NULL;
    }
    if (static_cast<unsigned int>(iNumBytesRequired) > m_uSpaceLeft) {
        unsigned int uSpaceNeeded = m_uSpaceUsed + iNumBytesRequired;
        unsigned int uNextPowerTwo = 1u;
        while (uNextPowerTwo < uSpaceNeeded && uNextPowerTwo != 0u) {
            uNextPowerTwo = uNextPowerTwo << 1;
        }
        unsigned int uNewSize = uNextPowerTwo;
        while (uNewSize < m_uSmallestSize && uNewSize != 0u) {
            uNewSize = uNewSize << 1;
        }
        if (uNewSize < uSpaceNeeded) {

































            ASURA_ASSERT(false, "More than 2GB allocated - will need to update Asura_SaveBlock to use size_t.");
            uNewSize = uSpaceNeeded;
        }






        char *pcNewStart = new char[uNewSize];
        if (pcNewStart == NULL) {
            return NULL;
        }
        if (m_pcStart != NULL) {
            Asura_Mem::Copy(pcNewStart, m_pcStart, m_uSpaceUsed);
            delete[] m_pcStart;
        }
        m_pcStart = pcNewStart;
        m_pcCurrentPos = m_pcStart + m_uSpaceUsed;
        m_uSpaceLeft = uNewSize - m_uSize + m_uSpaceLeft;
        m_uSize = uNewSize;
    }
    void *pcRet = m_pcCurrentPos;

    m_uSpaceUsed = m_uSpaceUsed + iNumBytesRequired;
    m_uSpaceLeft = m_uSpaceLeft - iNumBytesRequired;
    m_pcCurrentPos = m_pcCurrentPos + iNumBytesRequired;

    return pcRet;
}








// match: 0x00C6A720
Asura_StaticSaveBlock::Asura_StaticSaveBlock(int iBufferSize)
{
    m_pcStart = static_cast<char *>(Asura_AllocateAlign(iBufferSize, ASURA_ALIGN_16_BYTE, __FILE__, __LINE__, 0u));
    m_pcCurrentPos = m_pcStart;
    m_uSize = iBufferSize;
    m_uSpaceLeft = iBufferSize;
    m_uSpaceUsed = 0u;
    AddData("Asura   ", 8u);
}


// match: 0x00C6A870
Asura_StaticSaveBlock::~Asura_StaticSaveBlock()
{
    if (m_pcStart != NULL) {

        Asura_DeallocateAlign(m_pcStart, __FILE__, __LINE__);
        m_pcStart = NULL;
    }
}

// match: 0x00C6A910
void *Asura_StaticSaveBlock::GetAccessPointer(int iNumBytesRequired)
{
    void *pcRet;

    ASURA_ASSERT(iNumBytesRequired > 0, "Invalid data size.");
    if (iNumBytesRequired < 0) {
        return NULL;
    }















    if (static_cast<unsigned int>(iNumBytesRequired) > m_uSpaceLeft) {


        ASURA_ASSERT(false, "No more free space in save block!");
        return NULL;
    }

    pcRet = m_pcCurrentPos;

    m_uSpaceUsed = m_uSpaceUsed + iNumBytesRequired;
    m_uSpaceLeft = m_uSpaceLeft - iNumBytesRequired;
    m_pcCurrentPos = m_pcCurrentPos + iNumBytesRequired;

    return pcRet;
}



// match: 0x00C6AA80
bool Asura_StaticSaveBlock::AddData(const void *pSrc, unsigned int uSize)
{


    ASURA_ASSERT(uSize > 0, "Invalid data size.");
    if (uSize > m_uSpaceLeft) {

        ASURA_ASSERT(false, "No more free space in save block!");
        return false;
    }

    Asura_Mem::Copy(m_pcCurrentPos, pSrc, uSize);

    m_uSpaceUsed = m_uSpaceUsed + uSize;
    m_uSpaceLeft = m_uSpaceLeft - uSize;
    m_pcCurrentPos = m_pcCurrentPos + uSize;

    return true;
}





// match: 0x00C6ABF0
Asura_ExternalStaticSaveBlock::Asura_ExternalStaticSaveBlock(char *pBuffer, int iBufferSize, int iSpaceUsed)
{
    SetBuffer(pBuffer, iBufferSize, iSpaceUsed);
    if (pBuffer != NULL && iBufferSize > 8 && iSpaceUsed == 0) {
        AddData("Asura   ", 8u);
    }
}



// match: 0x00C6AD70
Asura_ExternalStaticSaveBlock::~Asura_ExternalStaticSaveBlock()
{
    m_pcStart = NULL;
}
// match: 0x00C6ADE0
bool Asura_ExternalStaticSaveBlock::SetBuffer(char *pBuffer, int iBufferSize, int iSpaceUsed)
{
    bool bResult;
    bResult = false;
    ASURA_ASSERT(pBuffer && (iBufferSize > 0) && (iBufferSize >= iSpaceUsed), "Invalid buffer specification");
    if (pBuffer != NULL && iBufferSize > 0 && iBufferSize >= iSpaceUsed) {
        m_pcStart = pBuffer;
        m_pcCurrentPos = m_pcStart;
        m_uSize = iBufferSize;
        m_uSpaceLeft = iBufferSize - iSpaceUsed;
        m_uSpaceUsed = iSpaceUsed;
        bResult = true;
    }
    return bResult;
}
















// match: 0x00C6AF00
Asura_CompressedSaveBlock::Asura_CompressedSaveBlock(unsigned int uCompressedSize, bool bUseZlib) : m_bUseZlib(bUseZlib)
{
    m_bOwnsData = true;

    m_pcCompressedData = new char[uCompressedSize];
    m_pcUncompressedBuffer = new char[uASURA_COMPRESSEDSAVEBLOCK_BUFFERSIZE];
    m_uCompressedSize = uCompressedSize;







    m_pcUncompressedBuffer_Active = m_pcUncompressedBuffer;
    m_pcUncompressedBuffer_PendingWrite = m_pcUncompressedBuffer + 16384;
    m_bPendingBufferIsFull = false;

    m_uWritePosInUncompressedBuffer = 0u;
    m_uWritePosInCompressedBuffer = 0u;
    m_uBytesCompressed = 0u;

    m_uReadPosInUncompressedBuffer = 0u;
    m_uReadPosInCompressedBuffer = 0u;
    m_uBytesDecompressed = 0u;

    m_uBytesWritten = 0u;
    m_uBytesRead = 0u;
    m_xZlibStream.zalloc = NULL;
    m_xZlibStream.zfree = NULL;
    m_xZlibStream.opaque = NULL;
}



// match: 0x00C6B1A0
Asura_CompressedSaveBlock::Asura_CompressedSaveBlock(bool bUseZlib) : m_bUseZlib(bUseZlib)
{
    m_bOwnsData = false;


    m_pcUncompressedBuffer = new char[uASURA_COMPRESSEDSAVEBLOCK_BUFFERSIZE];
    m_uCompressedSize = 0u;
    m_pcUncompressedBuffer_Active = NULL;
    m_pcUncompressedBuffer_PendingWrite = NULL;
    m_bPendingBufferIsFull = false;

    m_uWritePosInUncompressedBuffer = 0u;
    m_uWritePosInCompressedBuffer = 0u;
    m_uBytesCompressed = 0u;

    m_uReadPosInUncompressedBuffer = 0u;
    m_uReadPosInCompressedBuffer = 0u;
    m_uBytesDecompressed = 0u;

    m_uBytesWritten = 0u;
    m_uBytesRead = 0u;


    m_xZlibStream.zalloc = NULL;
    m_xZlibStream.zfree = NULL;
    m_xZlibStream.opaque = NULL;

}

// match: 0x00C6B310
void Asura_CompressedSaveBlock::SetCompressedDataPointer(char *pxDataBuffer, unsigned int uSize)
{
    ASURA_ASSERT(m_uCompressedSize == 0, "Attempting to alter the compressedsaveblock");
    m_pcCompressedData = pxDataBuffer;
    m_uCompressedSize = uSize;
}
// match: 0x00C6B3D0
void Asura_CompressedSaveBlock::UnsetCompressedDataPointer()
{
    m_pcCompressedData = NULL;
    m_uCompressedSize = 0u;
}
// match: 0x00C6B420
Asura_CompressedSaveBlock::~Asura_CompressedSaveBlock() {
    delete[] m_pcUncompressedBuffer;
    if (m_bOwnsData) {
        delete[] m_pcCompressedData;
    }
}



// match: 0x00C6B4D0
void Asura_CompressedSaveBlock::WriteDataToUncompressedBuffer(const void *pSrc, unsigned int uSize)
{
    Asura_Mem::Copy(m_pcUncompressedBuffer_Active + m_uWritePosInUncompressedBuffer, pSrc, uSize);
    m_uWritePosInUncompressedBuffer = m_uWritePosInUncompressedBuffer + uSize;
    m_uBytesWritten = m_uBytesWritten + uSize;
    ASURA_ASSERT(m_uWritePosInUncompressedBuffer <= uASURA_COMPRESSEDSAVEBLOCK_HALFBUFFERSIZE, "buffer overrun");
}
// match: 0x00C6B5D0
void Asura_CompressedSaveBlock::ReadDataFromUncompressedBuffer(void *pDest, unsigned int uSize) const
{
    Asura_Mem::Copy(pDest, m_pcUncompressedBuffer + m_uReadPosInUncompressedBuffer, uSize);
    m_uReadPosInUncompressedBuffer = m_uReadPosInUncompressedBuffer + uSize;
    m_uBytesRead = m_uBytesRead + uSize;
    ASURA_ASSERT(m_uReadPosInUncompressedBuffer <= uASURA_COMPRESSEDSAVEBLOCK_BUFFERSIZE, "buffer overrun");
}
// match: 0x00C6B6D0
void Asura_CompressedSaveBlock::SkipDataInUncompressedBuffer(unsigned int uSize) const
{
    m_uReadPosInUncompressedBuffer = m_uReadPosInUncompressedBuffer + uSize;
    m_uBytesRead = m_uBytesRead + uSize;
    ASURA_ASSERT(m_uReadPosInUncompressedBuffer <= uASURA_COMPRESSEDSAVEBLOCK_BUFFERSIZE, "buffer overrun");
}
// match: 0x00C6B7A0
bool Asura_CompressedSaveBlock::AddData(const void *pSrc, unsigned int uSize)
{
    unsigned int uBytesToWrite = uSize;
    const char *pcSource = static_cast<const char *>(pSrc);
    while (uBytesToWrite != 0u) {
        unsigned int uBytesAvailable = 16384 - m_uWritePosInUncompressedBuffer;
        if (uBytesAvailable >= uBytesToWrite) {
            WriteDataToUncompressedBuffer(pcSource, uBytesToWrite);
            return true;
        } else {
            WriteDataToUncompressedBuffer(pcSource, uBytesAvailable);
            pcSource = pcSource + uBytesAvailable;
            uBytesToWrite = uBytesToWrite - uBytesAvailable;
            if (!FlushHalf()) {
                return false;
            }












            ASURA_ASSERT(uASURA_COMPRESSEDSAVEBLOCK_HALFBUFFERSIZE - m_uWritePosInUncompressedBuffer, "no bytes available after Flush()");
        }
    }
    return true;
}


// match: 0x00C6B960
bool Asura_CompressedSaveBlock::AddPatchData(const void *pData, unsigned int uNumberOfBytes, unsigned int uPos)
{
    ASURA_ASSERT(uPos + uNumberOfBytes <= m_uBytesWritten, "patching data that hasn't been written yet");
    ASURA_ASSERT(uNumberOfBytes == 4, "only expecting this to be used for 4-byte values");
    if (uPos >= m_uBytesCompressed) {






        ASURA_ASSERTF((m_uBytesWritten - uPos) <= uASURA_COMPRESSEDSAVEBLOCK_HALFBUFFERSIZE, "Writing patch data %d bytes back in the save block , which is more than half of uASURA_COMPRESSEDSAVEBLOCK_BUFFERSIZE.\nIt has worked on this occasion , but uASURA_COMPRESSEDSAVEBLOCK_BUFFERSIZE should be made higher to prevent this from randomly failing", m_uBytesWritten - uPos);
        unsigned int uOffset = uPos - m_uBytesCompressed;
        if (m_bPendingBufferIsFull) {
            if (uOffset < 16384u) {
                unsigned int uAmountToWrite = Asura_Maths::Min<unsigned int>(uNumberOfBytes, 16384 - uOffset);
                Asura_Mem::Copy(m_pcUncompressedBuffer_PendingWrite + uOffset, pData, uAmountToWrite);
                if (uAmountToWrite == uNumberOfBytes) {
                    return true;
                }
                pData = static_cast<const char *>(pData) + uAmountToWrite;
                uNumberOfBytes = uNumberOfBytes - uAmountToWrite;
                uOffset = 0u;
            } else {
                uOffset = uOffset - 16384;
            }
        }










        ASURA_ASSERT(uOffset < uASURA_COMPRESSEDSAVEBLOCK_HALFBUFFERSIZE, "buffer overrun");
        Asura_Mem::Copy(m_pcUncompressedBuffer_Active + uOffset, pData, uNumberOfBytes);
    } else {



        ASURA_ASSERT(0, "Attempting to write patch data to far back - the destination has already been compressed.\nuASURA_COMPRESSEDSAVEBLOCK_BUFFERSIZE may need increasing.");
        return false;
    }
    return true;
}
// match: 0x00C6BCB0
unsigned int Asura_CompressedSaveBlock::ReadData(void *pDest, unsigned int uSize) const
{
    unsigned int uBytesRead;
    uBytesRead = 0u;
    while (uSize != 0u) {
        ASURA_ASSERT(m_uBytesRead <= m_uBytesWritten, "read more bytes than were written");
        unsigned int uBytesAvailable = Asura_Maths::Min<unsigned int>(32768 - m_uReadPosInUncompressedBuffer, m_uBytesWritten - m_uBytesRead);
        if (uBytesAvailable >= uSize) {
            ReadDataFromUncompressedBuffer(pDest, uSize);
            uBytesRead = uBytesRead + uSize;
            return uBytesRead;
        } else {
            ReadDataFromUncompressedBuffer(pDest, uBytesAvailable);
            uBytesRead = uBytesRead + uBytesAvailable;
            pDest = static_cast<char *>(pDest) + uBytesAvailable;
            uSize = uSize - uBytesAvailable;
            Decompress();
        }
    }
    return uBytesRead;
}









// match: 0x00C6BE40
unsigned int Asura_CompressedSaveBlock::SkipData(unsigned int uSize) const
{
    unsigned int uBytesRead;
    uBytesRead = 0u;
    while (uSize != 0u) {
        ASURA_ASSERT(m_uBytesRead <= m_uBytesWritten, "read more bytes than were written");
        unsigned int uBytesAvailable = Asura_Maths::Min<unsigned int>(32768 - m_uReadPosInUncompressedBuffer, m_uBytesWritten - m_uBytesRead);
        if (uBytesAvailable >= uSize) {
            SkipDataInUncompressedBuffer(uSize);
            uBytesRead = uBytesRead + uSize;
            return uBytesRead;
        } else {
            SkipDataInUncompressedBuffer(uBytesAvailable);
            uBytesRead = uBytesRead + uBytesAvailable;
            uSize = uSize - uBytesAvailable;


            Decompress();
        }
    }
    return uBytesRead;
}








// match: 0x00C6BFC0
unsigned int Asura_CompressedSaveBlock::GetBytesRead() const
{
    return m_uBytesRead;
}

// match: 0x00C6C000
unsigned int Asura_CompressedSaveBlock::GetBytesWritten() const
{
    return m_uBytesWritten;
}
// match: 0x00C6C040
unsigned int Asura_CompressedSaveBlock::GetSpaceUsed() const
{
    return m_uWritePosInCompressedBuffer;
}
// match: 0x00C6C080
unsigned int Asura_CompressedSaveBlock::GetSpaceLeft() const
{
    return m_uCompressedSize - m_uWritePosInCompressedBuffer;
}
// match: 0x00C6C0D0
void Asura_CompressedSaveBlock::RestartRead() const
{
    ASURA_ASSERT(m_uWritePosInUncompressedBuffer == 0, "data remains in uncompressed buffer - Flush() was not called");
    m_uReadPosInUncompressedBuffer = 0u;
    m_uReadPosInCompressedBuffer = 0u;
    m_uBytesDecompressed = 0u;
    m_uBytesRead = 0u;
    if (m_bUseZlib) {
        BeginZlibDecompression();
    }


    Decompress();
}






// match: 0x00C6C1D0
void Asura_CompressedSaveBlock::Clear(bool bWriteFileID)
{
    m_uWritePosInUncompressedBuffer = 0u;
    m_uWritePosInCompressedBuffer = 0u;
    m_uBytesCompressed = 0u;
    m_bPendingBufferIsFull = false;
    m_uReadPosInUncompressedBuffer = 0u;
    m_uReadPosInCompressedBuffer = 0u;
    m_uBytesDecompressed = 0u;
    m_uBytesWritten = 0u;
    m_uBytesRead = 0u;


    if (m_bUseZlib) {

        BeginZlibCompression();
    }

    if (bWriteFileID) {

        AddData("Asura   ", 8u);
    }
}



// match: 0x00C6C2D0
bool Asura_CompressedSaveBlock::AddAsuraTerminator()
{
    bool bOK;
    bOK = Asura_SaveBlock_Base::AddAsuraTerminator();
    if (bOK) {
        bOK = Flush();
    }

    if (m_bUseZlib) {

        EndZlibCompression();
    }

    return bOK;
}

// match: 0x00C6C3C0
void *Asura_CompressedSaveBlock::GetAccessPointer(int iNumBytesRequired)
{


    ASURA_ASSERT(iNumBytesRequired > 0, "Invalid data size.");
    if (iNumBytesRequired < 0) {
        return NULL;
    }
    if (static_cast<unsigned int>(iNumBytesRequired) > GetSpaceLeft()) {
        unsigned int uSpaceNeeded = GetSpaceLeft() + iNumBytesRequired;
        unsigned int uNextPowerTwo = 1u;
        while (uNextPowerTwo < uSpaceNeeded && uNextPowerTwo != 0u) {
            uNextPowerTwo = uNextPowerTwo << 1;
        }
        unsigned int uNewSize = uNextPowerTwo;
        if (uNewSize < uSpaceNeeded) {










            ASURA_ASSERT(false, "More than 2GB allocated - will need to update Asura_CompressedSaveBlock to use size_t.");
            uNewSize = uSpaceNeeded;
        }






        char *pcNewStart = new char[uNewSize];
        if (pcNewStart == NULL) {
            return NULL;
        }
        if (m_pcCompressedData != NULL) {
            Asura_Mem::Copy(pcNewStart, m_pcCompressedData, GetSpaceUsed());
            delete[] m_pcCompressedData;
        }
        m_pcCompressedData = pcNewStart;
        m_uCompressedSize = uNewSize;
    }
    void *pcRet = m_pcCompressedData + m_uWritePosInCompressedBuffer;

    m_uWritePosInCompressedBuffer = m_uWritePosInCompressedBuffer + iNumBytesRequired;

    return pcRet;
}






// match: 0x00C6C650
bool Asura_CompressedSaveBlock::Flush(bool bFlushAll)
{
    ASURA_ASSERT(m_uWritePosInUncompressedBuffer <= uASURA_COMPRESSEDSAVEBLOCK_HALFBUFFERSIZE, "buffer overrun");
    bool bOK = true;

    if (m_bPendingBufferIsFull) {

        bOK = bOK & WriteDataToCompressedBuffer(m_pcUncompressedBuffer_PendingWrite, 16384u);
    }

    if (bFlushAll) {


        if (m_uWritePosInUncompressedBuffer != 0u) {

            bOK = bOK & WriteDataToCompressedBuffer(m_pcUncompressedBuffer_Active, m_uWritePosInUncompressedBuffer);
        }


        m_uWritePosInUncompressedBuffer = 0u;
        m_bPendingBufferIsFull = false;

    } else {


        ASURA_ASSERT(m_uWritePosInUncompressedBuffer == uASURA_COMPRESSEDSAVEBLOCK_HALFBUFFERSIZE, "Only expecting to do a partial flush when the active uncompressed buffer is completely full");

        Asura_Maths::Swap<char *>(m_pcUncompressedBuffer_Active, m_pcUncompressedBuffer_PendingWrite);
        m_uWritePosInUncompressedBuffer = 0u;
        m_bPendingBufferIsFull = true;
    }
    return bOK;
}



// match: 0x00C6C830
bool Asura_CompressedSaveBlock::WriteDataToCompressedBuffer(const void *pData, unsigned int uBytesToWrite)
{
    bool bOK = true;
    char *pcBuffer = m_pcCompressedData + m_uWritePosInCompressedBuffer;

    ASURA_ASSERT(m_uCompressedSize > m_uWritePosInCompressedBuffer, "Compressed buffer overrun");
    if (dbg_bUncompressed) {
        Asura_Mem::Copy(pcBuffer, pData, uBytesToWrite);
        m_uWritePosInCompressedBuffer = m_uWritePosInCompressedBuffer + uBytesToWrite;
    } else {
        if (m_bUseZlib) {
            m_xZlibStream.next_in = static_cast<const Bytef *>(pData);
            m_xZlibStream.avail_in = uBytesToWrite;
            const int iRet = deflate(&m_xZlibStream, 0);
            if (iRet != 0) {
                if (m_xZlibStream.avail_out == 0u) {











                    ASURA_ASSERT(0, "Error compressing saveblock: out of space");
                } else if (m_xZlibStream.msg != NULL) {


                    ASURA_ASSERTF(0, "Error compressing saveblock: %s", m_xZlibStream.msg);
                } else {


                    ASURA_ASSERT(0, "Unknown error compressing saveblock");
                }
                return false;
            }
        } else {
            unsigned int uBufferSize = m_uCompressedSize - m_uWritePosInCompressedBuffer;
            Asura_Chunk_Memory_Stream xMemoryStream(uBufferSize, pcBuffer);
            unsigned int uCompressedSize;
            bOK = Asura_Huffman_Encoder::CompressToBfr(pData, uBytesToWrite, &uCompressedSize, xMemoryStream);
            m_uWritePosInCompressedBuffer += uCompressedSize - 8;













            ASURA_ASSERT(m_uWritePosInCompressedBuffer <= m_uCompressedSize, "Over-ran compressed buffer");
        }
    }
    m_uBytesCompressed = m_uBytesCompressed + uBytesToWrite;
    return bOK;
}





// match: 0x00C6CC50
void Asura_CompressedSaveBlock::Decompress() const
{
    ASURA_ASSERT(m_uBytesDecompressed < m_uBytesCompressed, "shouldn't have decompressed more data than we compressed");
    unsigned int uDecompressedBytes = Asura_Maths::Min<unsigned int>(m_uBytesCompressed - m_uBytesDecompressed, uASURA_COMPRESSEDSAVEBLOCK_BUFFERSIZE);
    const char *pcData = m_pcCompressedData + m_uReadPosInCompressedBuffer;
    char *pcBuffer = m_pcUncompressedBuffer;
    unsigned int uBufferSize = uDecompressedBytes;
    if (dbg_bUncompressed) {
        Asura_Mem::Copy(pcBuffer, pcData, uBufferSize);
        m_uReadPosInCompressedBuffer = m_uReadPosInCompressedBuffer + uDecompressedBytes;
    } else {
        if (m_bUseZlib) {
            m_xZlibStream.avail_out = uBufferSize;
            m_xZlibStream.next_out = reinterpret_cast<Bytef *>(pcBuffer); // RULE-EXCEPTION: R4, char* buffer to zlib Bytef*
            const int iRet = inflate(&m_xZlibStream, 0);








            ASURA_ASSERT(m_xZlibStream.total_out - m_uBytesDecompressed == uDecompressedBytes, "Decompressed unexpected number of bytes");
            if (iRet == 1) {
                EndZlibDecompression();
            } else if (iRet != 0) {




                ASURA_ASSERT(0, "Error decompressing");
                return;
            }
        } else {
            unsigned int uBytesFromHuffman = 0u;
            for (int i = 0; i < 2 && uBytesFromHuffman != uBufferSize; ++i) {
                Asura_Huffman_Decoder xDecoder;
                const Asura_Huffman_Package *pxPackage = reinterpret_cast<const Asura_Huffman_Package *>(pcData); // RULE-EXCEPTION: R4, deserializing Asura_Huffman_Package header from byte buffer
                xDecoder.Begin(pxPackage);









                ASURA_ASSERT(pxPackage->m_uUncompressedDataSize <= uBufferSize-uBytesFromHuffman, "Unexpected amount in huffman package");
                uBytesFromHuffman = xDecoder.Decompress(pcBuffer + uBytesFromHuffman, pxPackage->m_uUncompressedDataSize) + uBytesFromHuffman;
                xDecoder.End();
                m_uReadPosInCompressedBuffer += pxPackage->m_uCompressedDataSize + sizeof(Asura_Huffman_Package);
                pcData = m_pcCompressedData + m_uReadPosInCompressedBuffer;
            }

            ASURA_ASSERT(uBytesFromHuffman == uBufferSize, "decoded unexpected number of bytes");
        }
    }
    unsigned int uPrevBytesDecompressed = m_uBytesDecompressed;
    m_uReadPosInUncompressedBuffer = 0u;
    m_uBytesDecompressed = uPrevBytesDecompressed + uDecompressedBytes;
}






// match: 0x00C6D110
bool Asura_CompressedSaveBlock::BeginZlibCompression()
{
    const int iRet = deflateInit2_(&m_xZlibStream, -1, 8, Asura_CompressedSaveBlock::s_uZLibWindowBits, Asura_CompressedSaveBlock::s_uZlibMemLevel, 0, "1.2.3", 56);
    if (iRet != 0) {


        ASURA_ASSERT(0, "Error opening zlib stream");
        return false;
    }

    m_xZlibStream.avail_out = m_uCompressedSize;
    m_xZlibStream.next_out = reinterpret_cast<Bytef *>(m_pcCompressedData); // RULE-EXCEPTION: R4, char* buffer to zlib Bytef*
    return true;
}

// match: 0x00C6D220
bool Asura_CompressedSaveBlock::BeginZlibDecompression() const
{
    const int iRet = inflateInit2_(&m_xZlibStream, Asura_CompressedSaveBlock::s_uZLibWindowBits, "1.2.3", 56);
    if (iRet != 0) {


        ASURA_ASSERT(0, "Error opening zlib stream");
        return false;
    }
    m_xZlibStream.avail_in = m_uWritePosInCompressedBuffer;
    m_xZlibStream.next_in = reinterpret_cast<const Bytef *>(m_pcCompressedData); // RULE-EXCEPTION: R4, char* buffer to zlib const Bytef*

    return true;
}

// match: 0x00C6D320
bool Asura_CompressedSaveBlock::EndZlibCompression()
{
    const int iRet = deflate(&m_xZlibStream, 4);
    if (iRet != 1) {

        ASURA_ASSERT(0, "Error finishing zlib stream");
        return false;
    }
    m_uWritePosInCompressedBuffer = m_xZlibStream.total_out;
    const int iEndRet = deflateEnd(&m_xZlibStream);
    if (iEndRet != 0) {

        ASURA_ASSERT(0, "Error closing zlib stream");
        return false;
    }
    return true;
}
// match: 0x00C6D480
bool Asura_CompressedSaveBlock::EndZlibDecompression() const
{
    m_uReadPosInCompressedBuffer = m_xZlibStream.total_in;
    const int iEndRet = inflateEnd(&m_xZlibStream);
    if (iEndRet != 0) {

        ASURA_ASSERT(0, "Error closing zlib stream");
        return false;
    }
    return true;
}
// match: 0x00C6D560
void Asura_CompressedSaveBlock::SetMemLevel(unsigned int uMemLevel)
{
    ASURA_ASSERT(1 <= uMemLevel && uMemLevel <= 9, "Mem level out of range");
    Asura_CompressedSaveBlock::s_uZlibMemLevel = Asura_Maths::ClampToRange<unsigned int>(uMemLevel, 1, 9);
}
// match: 0x00C6D650
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_CompressedSaveBlock::SetWindowBits(unsigned int uWindowBits) {
    ASURA_ASSERT(8 <= uWindowBits && uWindowBits <= 15, "Window bits out of range");
    Asura_CompressedSaveBlock::s_uZLibWindowBits = Asura_Maths::ClampToRange<unsigned int>(uWindowBits, 8, 15);
}

//   0x0192F034  const unsigned int uASURA_COMPRESSEDSAVEBLOCK_BUFFERSIZE;
//   0x01A2C904  unsigned int Asura_CompressedSaveBlock::s_uZLibWindowBits;
//   0x01A2C908  unsigned int Asura_CompressedSaveBlock::s_uZlibMemLevel;
//   0x01A44F65  bool dbg_bUncompressed;

//   0x00C69840  Asura_SaveBlock_Base::~Asura_SaveBlock_Base  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:46
//   0x00C697E0  Asura_ProtoSaveBlock::~Asura_ProtoSaveBlock  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:83
//   0x00C69B70  Asura_ProtoSaveBlock::GetCurrentPosition  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:98
//   0x00C6A0B0  Asura_ProtoSaveBlock::GetSize  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:100
//   0x00C69670  Asura_ProtoSaveBlock::GetStartPtr  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:102
//   0x00C696B0  Asura_ProtoSaveBlock::GetStartPtr  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:103
//   0x00C696F0  Asura_ProtoSaveBlock::GetSpaceUsed  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:123
//   0x00C69730  Asura_ProtoSaveBlock::GetSpaceLeft  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:124
//   0x00C6ACA0  Asura_StaticSaveBlock::Asura_StaticSaveBlock  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:195
//   0x00C6C360  Asura_CompressedSaveBlock::Flush  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:274
//   0x00C6B0B0  Asura_CompressedSaveBlock::GetStartPtr  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:284
//   0x00C6B0F0  Asura_CompressedSaveBlock::GetStartPtr  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:285
//   0x00C6B900  Asura_CompressedSaveBlock::FlushHalf  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_saveblock.h:295
//   0x00C6D7B0  Asura_Maths::Swap<char *>  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:2025
//   0x00C6D800  Asura_Maths::Max<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x00C6D740  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00C69770  Asura_ProtoSaveBlock::`scalar deleting destructor'  (no line entries)
//   0x00C69880  Asura_SaveBlock_Base::`scalar deleting destructor'  (no line entries)
//   0x00C698F0  Asura_SaveBlock_Base::Asura_SaveBlock_Base  (no line entries)
//   0x00C6A2B0  Asura_SaveBlock::`scalar deleting destructor'  (no line entries)
//   0x00C6A800  Asura_StaticSaveBlock::`scalar deleting destructor'  (no line entries)
//   0x00C6AD00  Asura_ExternalStaticSaveBlock::`scalar deleting destructor'  (no line entries)
//   0x00C6B130  Asura_CompressedSaveBlock::`scalar deleting destructor'  (no line entries)

