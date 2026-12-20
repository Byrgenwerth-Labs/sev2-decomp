#include "ChunkSystem/Asura_Zlib.h"
#include "FileAccess/Asura_FileAccess.h"

#define ASURA_ZLIB_INPUT_BUFFER_SIZE 8192
#define ASURA_ZLIB_OUTPUT_BUFFER_SIZE 16384














// match: 0x00C6D870
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_Zlib_Decoder::Asura_Zlib_Decoder()
: m_pucSource(NULL)
, m_iFileHandle(ASURA_INVALID_HANDLE)
, m_bStreamOpen(false)
{
    m_pucInputBuffer = new unsigned char[ASURA_ZLIB_INPUT_BUFFER_SIZE];
    m_pucOutputBuffer = (ASURA_ZLIB_OUTPUT_BUFFER_SIZE) ? new unsigned char[ASURA_ZLIB_OUTPUT_BUFFER_SIZE] : NULL;
}

// match: 0x00C6D980
Asura_Zlib_Decoder::~Asura_Zlib_Decoder()
{
    delete[] m_pucInputBuffer;
    delete[] m_pucOutputBuffer;
}

// match: 0x00C6DA10
void Asura_Zlib_Decoder::Begin(int iFileHandle)
{
    m_pucSource = NULL;
    m_iFileHandle = iFileHandle;
    Asura_FileAccess::Platform_ReadData(m_iFileHandle, &m_xHeader, sizeof(m_xHeader));
    SetupCommonState();
}

// match: 0x00C6DAA0
void Asura_Zlib_Decoder::Begin(const void *pSource)
{
    m_pucSource = static_cast<const unsigned char *>(pSource) + sizeof(Asura_Zlib_Header);
    m_iFileHandle = ASURA_INVALID_HANDLE;
    Asura_Mem::Copy(&m_xHeader, pSource, sizeof(m_xHeader));
    SetupCommonState();
}



// match: 0x00C6DB30
void Asura_Zlib_Decoder::SetupCommonState()
{
    m_pucOutputBufferReadPos = m_pucOutputBuffer;
    m_uOutputBufferBytesLeft = 0;


    m_xZlibStream.zalloc = Z_NULL;
    m_xZlibStream.zfree = Z_NULL;
    m_xZlibStream.opaque = Z_NULL;












    if (m_pucSource != NULL) {




        m_xZlibStream.avail_in = m_xHeader.m_uCompressedSize;
        m_xZlibStream.next_in = m_pucSource;

        m_uRemainingSource = 0;
    } else {

        m_xZlibStream.avail_in = 0;
        m_xZlibStream.next_in = Z_NULL;

        m_uRemainingSource = m_xHeader.m_uCompressedSize;
    }


    int iRet = inflateInit2(&m_xZlibStream, 13);

    if (iRet == Z_OK) {

        m_bStreamOpen = true;

    } else {

        ASURA_ASSERT(0, "Error opening zlib stream for decompression");
        m_bStreamOpen = false;
    }
}

// match: 0x00C6DCC0
void Asura_Zlib_Decoder::End()
{
    if (m_bStreamOpen) {
        inflateEnd(&m_xZlibStream);
        m_bStreamOpen = false;
    }
}
// match: 0x00C6DD30
unsigned int Asura_Zlib_Decoder::Decompress(void *pDest, unsigned int uNumBytes)
{
    if (uNumBytes == 0) return 0;
    if (!m_bStreamOpen) {

        ASURA_ASSERT(0, "Zlib stream not open - can't decompress anything");
        return 0;
    }



    unsigned int uNumBytesStillNeeded = uNumBytes;
    bool bOutputDirectToDest = false;

    do {

        if (!bOutputDirectToDest) {


            if (m_uOutputBufferBytesLeft != 0) {



                unsigned int uBytesToCopy = Asura_Maths::Min<unsigned int>(m_uOutputBufferBytesLeft, uNumBytesStillNeeded);
                Asura_Mem::SafeCopy(pDest, m_pucOutputBufferReadPos, uBytesToCopy);

                uNumBytesStillNeeded -= uBytesToCopy;
                m_uOutputBufferBytesLeft -= uBytesToCopy;
                m_pucOutputBufferReadPos += uBytesToCopy;
                pDest = static_cast<unsigned char *>(pDest) + uBytesToCopy;

                if (uNumBytesStillNeeded == 0) {


                    return uNumBytes;
                }
            }




            if (uNumBytesStillNeeded > ASURA_ZLIB_OUTPUT_BUFFER_SIZE) {


                m_xZlibStream.avail_out = uNumBytesStillNeeded;
                m_xZlibStream.next_out = static_cast<Bytef *>(pDest);
                bOutputDirectToDest = true;

            } else {



                m_xZlibStream.avail_out = ASURA_ZLIB_OUTPUT_BUFFER_SIZE;
                m_xZlibStream.next_out = m_pucOutputBuffer;
            }
        } else {

            uNumBytesStillNeeded = m_xZlibStream.avail_out;
        }



        if (m_xZlibStream.avail_in == 0) {
            unsigned int uBytesToRead = Asura_Maths::Min<unsigned int>(m_uRemainingSource, ASURA_ZLIB_INPUT_BUFFER_SIZE);
            if (uBytesToRead == 0) {


                return uNumBytes - uNumBytesStillNeeded;
            }


            ASURA_ASSERT(m_iFileHandle != ASURA_INVALID_HANDLE, "");
            bool bOkay = Asura_FileAccess::Platform_ReadData(m_iFileHandle, m_pucInputBuffer, uBytesToRead);
            if (!bOkay) {

                ASURA_ASSERTF(0, "Error reading file for decompression\nFile : %s", Asura_FileAccess::GetFilename(m_iFileHandle));
                return uNumBytes - uNumBytesStillNeeded;
            }
            m_uRemainingSource -= uBytesToRead;


            m_xZlibStream.avail_in = uBytesToRead;
            m_xZlibStream.next_in = m_pucInputBuffer;
        }



        int iRet = inflate(&m_xZlibStream, Z_NO_FLUSH);
        if (iRet != Z_OK && iRet != Z_STREAM_END) {
            ASURA_ASSERT(0, "Error decompressing");
            return uNumBytes - uNumBytesStillNeeded;
        }


        ASURA_ASSERT(m_xZlibStream.avail_in==0 || m_xZlibStream.avail_out==0, "Zlib decompression not behaving as I'm expecting");

        if (bOutputDirectToDest) {

            if (m_xZlibStream.avail_out == 0) {


                return uNumBytes;
            }
        } else {


            m_pucOutputBufferReadPos = m_pucOutputBuffer;
            m_uOutputBufferBytesLeft = ASURA_ZLIB_OUTPUT_BUFFER_SIZE - m_xZlibStream.avail_out;
        }


    } while (true);
}
