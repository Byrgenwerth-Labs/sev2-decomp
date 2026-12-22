#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "ChunkSystem/Asura_Chunk_Loaders.h"
#include "ChunkSystem/Asura_Chunk_ResourceFile.h"
#include "ChunkSystem/Asura_SaveBlock.h"
#include "FileAccess/Asura_FileAccess.h"
#include "Core/Maths/Asura_CompressedVector.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Rendering/Asura_Colour.h"
#include "Debugging/Asura_Assert.h"
#include <string.h>

// data: 0x01A44EEE
unsigned char Asura_Chunk_Stream::s_ucPaddingValue;















































// match: 0x00C5C7D0
bool Asura_Chunk_Stream::ReadChunk_GetNextID(char *const pcChunkBuffer)
{
    if (m_eState == STREAM_ERROR) return false;

    ASURA_ASSERT(m_eState == STREAM_READY, "Unexpected state");


    ASURA_ASSERT(!((reinterpret_cast<uintptr_t>(pcChunkBuffer)) & 3), "Start of chunk not 4-byte aligned"); // RULE-EXCEPTION: R4, original alignment assert string uses reinterpret_cast<uintptr_t>

    Asura_Chunk_Header *const pxHeader = reinterpret_cast<Asura_Chunk_Header *>(pcChunkBuffer); // RULE-EXCEPTION: R4, raw chunk byte buffer to Asura_Chunk_Header*

    m_iChunkSize = 0;


    Read(4u, pxHeader);


    m_iChunkID = pxHeader->ID;


    m_eState = (m_iChunkID != 0) ? STREAM_READ_ID : STREAM_READ_END;


    return m_iChunkID != 0;
}
// match: 0x00C5C960
bool Asura_Chunk_Stream::ReadChunk_GetNextHeader(char *const pcChunkBuffer, const int iHeaderSize)
{
    if (m_eState == STREAM_ERROR) return false;

    ASURA_ASSERT(m_eState == STREAM_READ_ID, "Must call GetNewChunkID before GetNewChunkHeader");


    ASURA_ASSERT(!((reinterpret_cast<uintptr_t>(pcChunkBuffer)) & 3), "Start of chunk not 4-byte aligned"); // RULE-EXCEPTION: R4, original alignment assert string uses reinterpret_cast<uintptr_t>
    Asura_Chunk_Header *const pxHeader = reinterpret_cast<Asura_Chunk_Header *>(pcChunkBuffer); // RULE-EXCEPTION: R4, raw chunk byte buffer to Asura_Chunk_Header*
    const int iBytesRead = Read(iHeaderSize - 4, &pxHeader->Size);

    const int iChunkSize = pxHeader->Size;






    ASURA_ASSERT(iChunkSize >= static_cast<int>(sizeof(Asura_Chunk_Header)), "Chunk smaller than header size");

    m_iExpectedEndPosition = GetPosition() + iChunkSize - iHeaderSize;




    m_eState = STREAM_READ_HEADER;

    return iBytesRead == iHeaderSize - 4;
}
// match: 0x00C5CB70
bool Asura_Chunk_Stream::ReadChunk_End(bool bFinishedReading)
{
    if (m_eState == STREAM_ERROR) return false;

    ASURA_ASSERT(m_eState == STREAM_READ_HEADER, "Must call GetNewChunkHeader before EndChunkRead");
    int iPositionDifference = m_iExpectedEndPosition - GetPosition();
    if (iPositionDifference != 0) {
        if (iPositionDifference < 0) {












            ASURA_ASSERTF(0, "Unexpected end position for chunk %c%c%c%c: went %i bytes past end of chunk.\nSubsequent chunks in file unrecoverable", m_acTextID[0], m_acTextID[1], m_acTextID[2], m_acTextID[3], -iPositionDifference);
            m_eState = STREAM_ERROR;
            return false;
        } else {
            if (static_cast<int>(Skip(iPositionDifference)) != iPositionDifference) {




                ASURA_ASSERT(false, "Failed to skip data to end");
                m_eState = STREAM_ERROR;
                return false;
            }
            if (bFinishedReading) {





                ASURA_ASSERTF(0, "Unexpected end position for chunk %c%c%c%c: didn't read %i bytes of chunk - skipping extra data", m_acTextID[0], m_acTextID[1], m_acTextID[2], m_acTextID[3], iPositionDifference);
            } else {
                iPositionDifference = 0;
            }
        }
    }
    m_eState = STREAM_READY;
    return true;
}



// match: 0x00C5CEA0
void Asura_Chunk_Stream::WriteChunk_Start(int iChunkID, int iVersion, int iFlags)
{






    ASURA_ASSERT(m_eState == STREAM_READY, "Unexpected stream state");
    m_iChunkSize = 0;
    m_uChunkStartPosition = GetPosition();
    m_eState = STREAM_WRITING_CHUNK;

    operator<<(iChunkID) << m_iChunkSize << iVersion << iFlags;
}
// match: 0x00C5CFC0
void Asura_Chunk_Stream::WriteChunk_End()
{
    int iChunkSizeToWrite;
    iChunkSizeToWrite = m_iChunkSize;






    ASURA_ASSERT(m_eState == STREAM_WRITING_CHUNK, "Unexpected stream state");




    Write(4u, &iChunkSizeToWrite, m_uChunkStartPosition + 4);

    m_eState = STREAM_READY;
}
// match: 0x00C5D100
void Asura_Chunk_Stream::WriteResourceChunk_Start(unsigned int uResourceType, unsigned int uResourceSubType, int iVersion, int iFlags, const Asura_String &xFilename)
{






    ASURA_ASSERT(m_eState == STREAM_READY, "Unexpected stream state");

    m_iChunkSize = 0;
    m_uChunkStartPosition = GetPosition();
    m_eState = STREAM_WRITING_CHUNK;

    (*this) << 0x46435352 << m_iChunkSize << iVersion << iFlags;

    m_uResourceFileSizeOffset = sizeof(Asura_Chunk_ResourceFile) + xFilename.GetSizeInInts() * 4;
    (*this) << uResourceType << uResourceSubType << m_uResourceFileSizeOffset;
    Asura_String xLowercaseFilename(xFilename);
    xLowercaseFilename.MakeLowercase();
    (*this) << xLowercaseFilename;
}






// match: 0x00C5D2F0
void Asura_Chunk_Stream::WriteResourceChunk_End()
{
    int iChunkSizeToWrite = m_iChunkSize;
    int iResourceSizeToWrite = m_iChunkSize - m_uResourceFileSizeOffset;










    ASURA_ASSERT(m_eState == STREAM_WRITING_CHUNK, "Unexpected stream state");

    Asura_Chunk_ResourceFile xDummy;
    unsigned int uChunkSizeOffset = reinterpret_cast<char *>(&xDummy.Size) - reinterpret_cast<char *>(&xDummy); // RULE-EXCEPTION: R4, original computes byte offset via char* pointer subtraction
    unsigned int uFileSizeOffset = reinterpret_cast<char *>(&xDummy.FileSize) - reinterpret_cast<char *>(&xDummy); // RULE-EXCEPTION: R4, original computes byte offset via char* pointer subtraction
    Write(4u, &iChunkSizeToWrite, m_uChunkStartPosition + uChunkSizeOffset);
    Write(4u, &iResourceSizeToWrite, m_uChunkStartPosition + uFileSizeOffset);

    m_eState = STREAM_READY;
}






// match: 0x00C5D530
void Asura_Chunk_Stream::WritePadding(const unsigned int uNumBytes, const unsigned char ucPadValue)
{

    for (unsigned int u = 0u; u < uNumBytes; u = u + 1) {

        operator<<(ucPadValue);
    }
}
// match: 0x00C5D5B0
void Asura_Chunk_Stream::SkipPadding(const unsigned int uNumBytes)
{
    if (uNumBytes > 0u) {

        Skip(uNumBytes);
    }
}






// match: 0x00C5D620
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(__int64 &iValue) { Read(8u, &iValue); return *this; }




// match: 0x00C5D690
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const __int64 iValue) { Write(8u, &iValue); return *this; } // pdbx: the closing brace's line entry is line 299




// match: 0x00C5D700
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(unsigned __int64 &uValue) { Read(8u, &uValue); return *this; } // pdbx: the closing brace's line entry is line 305




// match: 0x00C5D770
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const unsigned __int64 uValue) { Write(8u, &uValue); return *this; } // pdbx: the closing brace's line entry is line 311





// match: 0x00C5D7E0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(int &iValue) { Read(4u, &iValue); return *this; } // pdbx: the closing brace's line entry is line 318




// match: 0x00C5D850
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const int iValue) { Write(4u, &iValue); return *this; } // pdbx: the closing brace's line entry is line 324




// match: 0x00C5D8C0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(unsigned int &uValue) { Read(4u, &uValue); return *this; } // pdbx: the closing brace's line entry is line 330




// match: 0x00C5D930
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const unsigned int uValue) { Write(4u, &uValue); return *this; } // pdbx: the closing brace's line entry is line 336




// match: 0x00C5D9A0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(float &fValue) { Read(4u, &fValue); return *this; } // pdbx: the closing brace's line entry is line 342




// match: 0x00C5DA10
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const float fValue) { Write(4u, &fValue); return *this; } // pdbx: the closing brace's line entry is line 348




// match: 0x00C5DA80
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(short &sValue) { Read(2u, &sValue); return *this; } // pdbx: the closing brace's line entry is line 354




// match: 0x00C5DAF0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const short sValue) { Write(2u, &sValue); return *this; } // pdbx: the closing brace's line entry is line 360




// match: 0x00C5DB60
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(unsigned short &usValue) { Read(2u, &usValue); return *this; } // pdbx: the closing brace's line entry is line 366




// match: 0x00C5DBD0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const unsigned short usValue) { Write(2u, &usValue); return *this; } // pdbx: the closing brace's line entry is line 372




// match: 0x00C5DC40
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(char &cValue) { Read(1u, &cValue); return *this; } // pdbx: the closing brace's line entry is line 378




// match: 0x00C5DCB0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const char cValue) { Write(1u, &cValue); return *this; } // pdbx: the closing brace's line entry is line 384




// match: 0x00C5DD20
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(unsigned char &ucValue) { Read(1u, &ucValue); return *this; } // pdbx: the closing brace's line entry is line 390




// match: 0x00C5DD90
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const unsigned char ucValue) { Write(1u, &ucValue); return *this; } // pdbx: the closing brace's line entry is line 396




// match: 0x00C5DE00
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(signed char &cValue) { Read(1u, &cValue); return *this; } // pdbx: the closing brace's line entry is line 402




// match: 0x00C5DE70
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const signed char cValue) { Write(1u, &cValue); return *this; } // pdbx: the closing brace's line entry is line 408



// match: 0x00C5DEE0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(bool &bValue)
{
    unsigned char ucValue;
    operator>>(ucValue);
    bValue = (ucValue ? true : false);
    return *this;
} // pdbx: the closing brace's line entry is line 416
// match: 0x00C5DF90
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const bool bValue)
{
    unsigned char ucValue;
    ucValue = bValue;
    Write(1u, &ucValue);
    return *this;
} // pdbx: the closing brace's line entry is line 423
// match: 0x00C5E040
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(wchar_t &wcValue) { Read(2u, &wcValue); return *this; } // pdbx: the closing brace's line entry is line 429




// match: 0x00C5E0B0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const wchar_t wcValue) { Write(2u, &wcValue); return *this; } // pdbx: the closing brace's line entry is line 435








// match: 0x00C5E120
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_CompressedVector3_Base &xValue) { return operator>>(xValue.m_uCompressedData); } // pdbx: the closing brace's line entry is line 444



// match: 0x00C5E180
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_CompressedVector3_Base &xValue) { return operator<<(xValue.m_uCompressedData); } // pdbx: the closing brace's line entry is line 449



// match: 0x00C5E1E0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_HalfFloat &xValue) { return operator>>(xValue.m_usBits); } // pdbx: the closing brace's line entry is line 454



// match: 0x00C5E240
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_HalfFloat &xValue) { return operator<<(xValue.m_usBits); } // pdbx: the closing brace's line entry is line 459


// match: 0x00C5E2A0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_Comp_Quat &xValue)
{
    unsigned int uBits;
    operator>>(uBits);
    xValue.SetBits(uBits);
    return *this;
} // pdbx: the closing brace's line entry is line 467

// match: 0x00C5E3A0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_Comp_Quat &xValue) { return operator<<(xValue.GetBits()); } // pdbx: the closing brace's line entry is line 472

// match: 0x00C5E440
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_Comp_Quat_Fast &xValue)
{
    unsigned int uBits;
    operator>>(uBits);
    xValue.SetBits(uBits);
    return *this;
} // pdbx: the closing brace's line entry is line 479

// match: 0x00C5E540
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_Comp_Quat_Fast &xValue) { return operator<<(xValue.GetBits()); } // pdbx: the closing brace's line entry is line 484



// match: 0x00C5E5E0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_RGBA &xValue) { return operator>>(xValue.m_fR) >> xValue.m_fG >> xValue.m_fB >> xValue.m_fA; } // pdbx: the closing brace's line entry is line 489



// match: 0x00C5E670
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_Quat &xValue) { return operator>>(xValue.x) >> xValue.y >> xValue.z >> xValue.w; } // pdbx: the closing brace's line entry is line 494



// match: 0x00C5E700
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_Quat &xValue) { return operator<<(xValue.x) << xValue.y << xValue.z << xValue.w; } // pdbx: the closing brace's line entry is line 499



// match: 0x00C5E7A0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_Euler_3 &xValue) { return operator>>(xValue.x) >> xValue.y >> xValue.z; } // pdbx: the closing brace's line entry is line 504



// match: 0x00C5E820
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_Euler_3 &xValue) { return operator<<(xValue.x) << xValue.y << xValue.z; } // pdbx: the closing brace's line entry is line 509



// match: 0x00C5E8B0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_RGBA &xValue) { return operator<<(xValue.m_fR) << xValue.m_fG << xValue.m_fB << xValue.m_fA; } // pdbx: the closing brace's line entry is line 514


// match: 0x00C5E950
unsigned int Asura_Chunk_Stream::ReadString(char *szReadStringBuffer, unsigned int uBufferSize)
{
    unsigned int uBytesRead = 0;

    uBufferSize = uBufferSize & 0xFFFFFFFC;

    char *pcDest = szReadStringBuffer;

    bool bEndFound = false;
    unsigned int uReadStringLength = 0;
    do {

        uBytesRead += Read(4u, pcDest);

        for (unsigned int u = 4; u--; ++uReadStringLength) {

            if (!*pcDest++) {

                bEndFound = true;
                break;
            }
        }

    } while (!bEndFound && uReadStringLength < uBufferSize);


    if (uReadStringLength >= uBufferSize) {

        szReadStringBuffer[uBufferSize - 1] = '\0';
        ASURA_ASSERT(0, "String was too long to read into buffer");
        char szTemp[4];
        do {



            pcDest = szTemp;
            uBytesRead += Read(4u, pcDest);

            for (unsigned int u = 4; u--; ) {

                if (!*pcDest++) {


                    return uBytesRead;
                }
            }

        } while (true);
    }

    return uBytesRead;
} // pdbx: the closing brace's line entry is line 567
// match: 0x00C5EBC0
unsigned int Asura_Chunk_Stream::ReadString(Asura_String *pxString)
{
    static const unsigned int READ_STRING_BUFFER_SIZE = 2048;
    char szReadStringBuffer[READ_STRING_BUFFER_SIZE] = "";
    const unsigned int uBytesRead = ReadString(szReadStringBuffer, READ_STRING_BUFFER_SIZE);
    if (pxString != NULL) {
        if (*reinterpret_cast<unsigned int *>(szReadStringBuffer) == 0xFFFF00) { // RULE-EXCEPTION: R4, original checks 4-byte null-string sentinel 0x00FFFF00 in char buffer
            pxString->MakeNull();
        } else {
            *pxString = szReadStringBuffer;
        }
    }
    return uBytesRead;
} // pdbx: the closing brace's line entry is line 592










// match: 0x00C5ECF0
unsigned int Asura_Chunk_Stream::WriteString(const Asura_String &xString)
{
    if (xString.GetString()) {
        const int iNumPadBytes = (xString.GetSizeInInts() * 4) - xString.GetSizeInBytes();
        const int iZero = 0;
        unsigned int uBytesWritten = Write(xString.GetSizeInBytes(), xString.GetString());
        if (iNumPadBytes > 0) {
            uBytesWritten += Write(iNumPadBytes, &iZero);
        }
        return uBytesWritten;
    } else {
        (*this) << 0xFFFF00;
        return 4;
    }
} // pdbx: the closing brace's line entry is line 613






// match: 0x00C5EE40
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_Vector_2 &xValue) { return operator>>(xValue.x) >> xValue.y; } // pdbx: the closing brace's line entry is line 618



// match: 0x00C5EEB0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_Vector_2 &xValue) { return operator<<(xValue.x) << xValue.y; } // pdbx: the closing brace's line entry is line 623



// match: 0x00C5EF30
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_Vector_3 &xValue) { return operator>>(xValue.x) >> xValue.y >> xValue.z; } // pdbx: the closing brace's line entry is line 628



// match: 0x00C5EFB0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_Vector_3 &xValue) { return operator<<(xValue.x) << xValue.y << xValue.z; } // pdbx: the closing brace's line entry is line 633


// match: 0x00C5F040
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_AVector3 &xValue)
{
    Asura_Vector_3 xTemp;
    operator>>(xTemp);
    xValue = xTemp;
    return *this;
} // pdbx: the closing brace's line entry is line 642


// match: 0x00C5F0F0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_AVector3 &xValue) { return (*this) << xValue.GetX() << xValue.GetY() << xValue.GetZ(); } // pdbx: the closing brace's line entry is line 647


// match: 0x00C5F180
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_AVector4 &xValue)
{
    float afValues[4];
    (*this) >> afValues[0] >> afValues[1] >> afValues[2] >> afValues[3];
    xValue = Asura_AVector4(afValues[0], afValues[1], afValues[2], afValues[3]);
    return *this;
} // pdbx: the closing brace's line entry is line 656


// match: 0x00C5F280
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_AVector4 &xValue) { return (*this) << xValue.GetX() << xValue.GetY() << xValue.GetZ() << xValue.GetW(); } // pdbx: the closing brace's line entry is line 661


// match: 0x00C5F330
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_Matrix_3x3 &xValue)
{
    Asura_ReadFromStream_Array_Wrapper<float> xTempArray(9u, &xValue.e11);
    return operator>><float>(xTempArray);
} // pdbx: the closing brace's line entry is line 668


// match: 0x00C5F3E0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_Matrix_3x3 &xValue) { return operator<<<float>(Asura_WriteToStream_Array_Wrapper<float>(9u, &xValue.e11)); } // pdbx: the closing brace's line entry is line 673




// match: 0x00C5F450
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_AMatrix3x3 &xValue)
{
    Asura_AVector3 xTemp;
    operator>>(xTemp);
    xValue.SetColumn0(xTemp);
    operator>>(xTemp);
    xValue.SetColumn1(xTemp);
    operator>>(xTemp);
    xValue.SetColumn2(xTemp);
    return *this;
} // pdbx: the closing brace's line entry is line 687
// match: 0x00C5F650
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_AMatrix3x3 &xValue)
{
    operator<<(xValue.GetColumn0());
    operator<<(xValue.GetColumn1());
    operator<<(xValue.GetColumn2());
    return *this;
} // pdbx: the closing brace's line entry is line 695


// match: 0x00C5F700
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_Bounding_Box &xValue)
{
    Asura_ReadFromStream_Array_Wrapper<float> xTempArray(6u, &xValue.MinX);
    return operator>><float>(xTempArray);
} // pdbx: the closing brace's line entry is line 703

// match: 0x00C5F7B0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_Bounding_Box &xValue) { return operator<<<float>(Asura_WriteToStream_Array_Wrapper<float>(6u, &xValue.MinX)); } // pdbx: the closing brace's line entry is line 708


// match: 0x00C5F820
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_Bounding_Rectangle &xValue)
{
    Asura_ReadFromStream_Array_Wrapper<float> xTempArray(4u, &xValue.MinX);
    return operator>><float>(xTempArray);
} // pdbx: the closing brace's line entry is line 714

// match: 0x00C5F8D0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_Bounding_Rectangle &xValue) { return operator<<<float>(Asura_WriteToStream_Array_Wrapper<float>(4u, &xValue.MinX)); } // pdbx: the closing brace's line entry is line 719


// match: 0x00C5F940
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_SphericalHarmonics_Order2_RGB &xValue)
{
    Asura_ReadFromStream_Array_Wrapper<float> xTempArray(12u, &xValue.m_afRedCoefficients[0]);
    return operator>><float>(xTempArray);
} // pdbx: the closing brace's line entry is line 725

// match: 0x00C5F9F0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_SphericalHarmonics_Order2_RGB &xValue) { return operator<<<float>(Asura_WriteToStream_Array_Wrapper<float>(12u, &xValue.m_afRedCoefficients[0])); } // pdbx: the closing brace's line entry is line 730




// match: 0x00C5FA60
Asura_Chunk_Stream &Asura_Chunk_Stream::operator>>(Asura_Blueprint_Reference &xValue)
{
    operator>>(xValue.m_uBPTypeHashID);
    operator>>(xValue.m_uBPHashID);
    return *this;
} // pdbx: the closing brace's line entry is line 739
// match: 0x00C5FAD0
Asura_Chunk_Stream &Asura_Chunk_Stream::operator<<(const Asura_Blueprint_Reference &xValue)
{
    operator<<(xValue.m_uBPTypeHashID);
    operator<<(xValue.m_uBPHashID);
    return *this;
} // pdbx: the closing brace's line entry is line 746




// match: 0x00C5FB40
unsigned int Asura_Chunk_File_Stream::Read(unsigned int uNumberOfBytes, void *pData)
{
    unsigned int uBytesRead = 0u;
    if (m_uPeekedBytesRemaining != 0u) {
        const unsigned int uPeekedBytesToUse = Asura_Maths::Min<unsigned int>(uNumberOfBytes, m_uPeekedBytesRemaining);
        m_uPeekedBytesRemaining -= uPeekedBytesToUse;
        uNumberOfBytes -= uPeekedBytesToUse;
        uBytesRead = uPeekedBytesToUse;
        Asura_Mem::Copy(pData, m_pcPeekedDataPtr, uPeekedBytesToUse);
        pData = static_cast<char *>(pData) + uPeekedBytesToUse;
        m_pcPeekedDataPtr += uPeekedBytesToUse;
        m_iChunkSize += uPeekedBytesToUse;
    }
    if (uNumberOfBytes != 0u) {
        if (Asura_FileAccess::ReadData(m_iFileHandle, pData, uNumberOfBytes, false)) {
            m_iChunkSize += uNumberOfBytes;
            uBytesRead += uNumberOfBytes;
        } else {
            Asura_Mem::Set(pData, 0, uNumberOfBytes);
        }
    }
    return uBytesRead;
} // pdbx: the closing brace's line entry is line 785











// match: 0x00C5FCA0
unsigned int Asura_Chunk_File_Stream::Skip(unsigned int uNumberOfBytes)
{
    ASURA_ASSERT(!m_uPeekedBytesRemaining, "CHUNK ERROR: skipping peeked bytes not implemented");
    if (Asura_FileAccess::SkipData(m_iFileHandle, uNumberOfBytes, false)) {
        m_iChunkSize = m_iChunkSize + uNumberOfBytes;
        return uNumberOfBytes;
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 796


// match: 0x00C5FD90
unsigned int Asura_Chunk_File_Stream::Write(unsigned int uNumberOfBytes, const void *pData)
{
    ASURA_ASSERT(0, "Should not try to write to file through this interface");
    return 0u;
} // pdbx: the closing brace's line entry is line 803
// match: 0x00C5FE40
unsigned int Asura_Chunk_File_Stream::Write(unsigned int uNumberOfBytes, const void *pData, unsigned int uPosition)
{
    ASURA_ASSERT(0, "Should not try to write to file through this interface");
    return 0u;
} // pdbx: the closing brace's line entry is line 809
// match: 0x00C5FEF0
unsigned int Asura_Chunk_File_Stream::GetPosition() const
{
    return Asura_FileAccess::GetFilePosition(m_iFileHandle);
} // pdbx: the closing brace's line entry is line 814
// match: 0x00C5FF50
int Asura_Chunk_File_Stream::PeekInt()
{
    int iValue;
    if (m_uPeekedBytesRemaining != 0u) {


        ASURA_ASSERT(m_uPeekedBytesRemaining == 4, "should be reading 4 bytes");
        Asura_Mem::Copy(&iValue, m_pcPeekedDataPtr, 4u);
    } else {
        const bool bBytesRead = Asura_FileAccess::ReadData(m_iFileHandle, &iValue, 4, false);







        ASURA_ASSERT(bBytesRead, "failed to read int");
        Asura_Mem::Copy(m_acPeekedBytes, &iValue, 4u);
        m_pcPeekedDataPtr = m_acPeekedBytes;
        m_uPeekedBytesRemaining = 4u;
    }
    return iValue;
} // pdbx: the closing brace's line entry is line 842







// match: 0x00C60110
Asura_Chunk_SaveBlock_Stream::Asura_Chunk_SaveBlock_Stream(Asura_SaveBlock_Base *pxSaveBlock)
    : m_pxSaveBlock(pxSaveBlock)
{
} // pdbx: the closing brace's line entry is line 850







// match: 0x00C60180
unsigned int Asura_Chunk_SaveBlock_Stream::Read(unsigned int uNumberOfBytes, void *pData)
{
    ASURA_ASSERT(false, "reading from saveblock stream not supported - use Asura_Chunk_SaveBlockReader_Stream");
    return 0u;
} // pdbx: the closing brace's line entry is line 864
// match: 0x00C60230
unsigned int Asura_Chunk_SaveBlock_Stream::Skip(unsigned int uNumberOfBytes)
{
    ASURA_ASSERT(false, "reading from saveblock stream not supported - use Asura_Chunk_SaveBlockReader_Stream");
    return 0u;
} // pdbx: the closing brace's line entry is line 870
// match: 0x00C602E0
unsigned int Asura_Chunk_SaveBlock_Stream::Write(unsigned int uNumberOfBytes, const void *pData)
{
    ASURA_ASSERT(m_pxSaveBlock, "No save block");
    if (m_pxSaveBlock != NULL) {
        m_pxSaveBlock->AddData(pData, uNumberOfBytes);
        m_iChunkSize = m_iChunkSize + uNumberOfBytes;
        return uNumberOfBytes;
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 882

// match: 0x00C603E0
unsigned int Asura_Chunk_SaveBlock_Stream::Write(unsigned int uNumberOfBytes, const void *pData, unsigned int uPosition)
{
    ASURA_ASSERT(uNumberOfBytes == 4, "MH assumption - this method should only ever be used to modify u_int chunk size");
    ASURA_ASSERT(m_pxSaveBlock, "No save block");
    if (m_pxSaveBlock != NULL) {
        if (m_pxSaveBlock->AddPatchData(pData, uNumberOfBytes, uPosition)) {
            return 4u;
        }
    }
    return 0u;
} // pdbx: the closing brace's line entry is line 893
// match: 0x00C60540
unsigned int Asura_Chunk_SaveBlock_Stream::GetPosition() const
{
    return m_pxSaveBlock->GetBytesWritten();
} // pdbx: the closing brace's line entry is line 898



// match: 0x00C605B0
Asura_Chunk_SaveBlockReader_Stream::Asura_Chunk_SaveBlockReader_Stream(const Asura_SaveBlock_Base *pxSaveBlock)
    : m_pxSaveBlock(pxSaveBlock)
{
    m_pcPeekedDataPtr = NULL;
    m_uPeekedBytesRemaining = 0u;
    pxSaveBlock->RestartRead();
} // pdbx: the closing brace's line entry is line 910
// match: 0x00C60720
unsigned int Asura_Chunk_SaveBlockReader_Stream::Read(unsigned int uNumberOfBytes, void *pData)
{
    unsigned int uBytesRead = 0u;
    if (m_uPeekedBytesRemaining != 0u) {
        unsigned int uPeekedBytesToUse = Asura_Maths::Min<unsigned int>(uNumberOfBytes, m_uPeekedBytesRemaining);
        m_uPeekedBytesRemaining -= uPeekedBytesToUse;
        uNumberOfBytes -= uPeekedBytesToUse;
        uBytesRead = uPeekedBytesToUse;
        Asura_Mem::Copy(pData, m_pcPeekedDataPtr, uPeekedBytesToUse);
        pData = static_cast<char *>(pData) + uPeekedBytesToUse;
        m_pcPeekedDataPtr += uPeekedBytesToUse;
    }
    uBytesRead += m_pxSaveBlock->ReadData(pData, uNumberOfBytes);
    return uBytesRead;
} // pdbx: the closing brace's line entry is line 932






// match: 0x00C60830
int Asura_Chunk_SaveBlockReader_Stream::PeekInt()
{
    int iValue;
    if (m_uPeekedBytesRemaining != 0u) {


        ASURA_ASSERT(m_uPeekedBytesRemaining == 4, "should be reading 4 bytes");
        Asura_Mem::Copy(&iValue, m_pcPeekedDataPtr, 4u);
    } else {
        const unsigned int uBytesRead = m_pxSaveBlock->ReadData(&iValue, 4u);







        ASURA_ASSERT(uBytesRead == 4, "failed to read int");
        Asura_Mem::Copy(m_acPeekedBytes, &iValue, 4u);
        m_pcPeekedDataPtr = m_acPeekedBytes;
        m_uPeekedBytesRemaining = 4u;
    }
    return iValue;
} // pdbx: the closing brace's line entry is line 960



// match: 0x00C60A00
unsigned int Asura_Chunk_SaveBlockReader_Stream::Skip(unsigned int uNumberOfBytes)
{
    ASURA_ASSERT(!m_uPeekedBytesRemaining, "CHUNK ERROR: skipping peeked bytes not implemented");
    return m_pxSaveBlock->SkipData(uNumberOfBytes);
} // pdbx: the closing brace's line entry is line 966
// match: 0x00C60AD0
unsigned int Asura_Chunk_SaveBlockReader_Stream::Write(unsigned int uNumberOfBytes, const void *pData)
{
    ASURA_ASSERT(false, "writing to saveblock reader stream not supported - use Asura_Chunk_SaveBlock_Stream");
    return 0u;
} // pdbx: the closing brace's line entry is line 972
// match: 0x00C60B80
unsigned int Asura_Chunk_SaveBlockReader_Stream::Write(unsigned int uNumberOfBytes, const void *pData, unsigned int uPosition)
{
    ASURA_ASSERT(false, "writing to saveblock reader stream not supported - use Asura_Chunk_SaveBlock_Stream");
    return 0u;
} // pdbx: the closing brace's line entry is line 978
// match: 0x00C60C30
unsigned int Asura_Chunk_SaveBlockReader_Stream::GetPosition() const
{
    ASURA_ASSERT(m_pxSaveBlock->GetBytesRead() >= m_uPeekedBytesRemaining, "peeked more bytes than were read from save block");
    return m_pxSaveBlock->GetBytesRead() - m_uPeekedBytesRemaining;
} // pdbx: the closing brace's line entry is line 985






// match: 0x00C60D30
unsigned int Asura_Chunk_Memory_Stream::Read(unsigned int uNumberOfBytes, void *pData)
{
    const unsigned char *pucStart;
    pucStart = m_pucStartOfBlock + m_uCurrentPosition;
    if (uNumberOfBytes + m_uCurrentPosition > m_uSizeOfBlock) {



        ASURA_ASSERT(false, "Not enough data to be read.");
        return 0u;
    } else {
        Asura_Mem::SafeCopy(pData, pucStart, uNumberOfBytes);
        m_uCurrentPosition = m_uCurrentPosition + uNumberOfBytes;
        m_iChunkSize = m_iChunkSize + uNumberOfBytes;
        return uNumberOfBytes;
    }
} // pdbx: the closing brace's line entry is line 1015







// match: 0x00C60E50
unsigned int Asura_Chunk_Memory_Stream::Skip(unsigned int uNumberOfBytes)
{
    if (uNumberOfBytes + m_uCurrentPosition > m_uSizeOfBlock) {



        ASURA_ASSERT(false, "Not enough data to be skipped.");
        return 0u;
    } else {
        m_uCurrentPosition = m_uCurrentPosition + uNumberOfBytes;
        m_iChunkSize = m_iChunkSize + uNumberOfBytes;
        return uNumberOfBytes;
    }
} // pdbx: the closing brace's line entry is line 1036






// match: 0x00C60F40
unsigned int Asura_Chunk_Memory_Stream::Write(unsigned int uNumberOfBytes, const void *pData)
{
    if (m_bReadOnly) {

        ASURA_ASSERT(0, "Attempting to write to a read-only stream");
        return 0u;
    }


    if (uNumberOfBytes + m_uCurrentPosition > m_uSizeOfBlock) {


        if (m_bCanResize) {


            GrowBuffer(uNumberOfBytes + m_uCurrentPosition - m_uSizeOfBlock);

        } else {



            ASURA_ASSERT(false, "Not enough room to write data.");
            return 0u;
        }
    }
    {

        unsigned char *pucStart = m_pucStartOfBlock + m_uCurrentPosition;


        Asura_Mem::Copy(pucStart, pData, uNumberOfBytes);

        m_uCurrentPosition = m_uCurrentPosition + uNumberOfBytes;
        m_iChunkSize = m_iChunkSize + uNumberOfBytes;


        return uNumberOfBytes;
    }
} // pdbx: the closing brace's line entry is line 1076
// match: 0x00C61100
unsigned int Asura_Chunk_Memory_Stream::Write(unsigned int uNumberOfBytes, const void *pData, unsigned int uPosition)
{
    if (m_bReadOnly) {

        ASURA_ASSERT(0, "Attempting to write to a read-only stream");
        return 0u;
    }



    if (uNumberOfBytes + uPosition > m_uSizeOfBlock) {


        if (m_bCanResize) {


            GrowBuffer(uNumberOfBytes + uPosition - m_uSizeOfBlock);

        } else {



            ASURA_ASSERT(false, "Not enough room to write data.");
            return 0u;
        }
    }
    {



        unsigned char *pucStart = m_pucStartOfBlock + uPosition;
        Asura_Mem::Copy(pucStart, pData, uNumberOfBytes);
        return uNumberOfBytes;
    }
} // pdbx: the closing brace's line entry is line 1112
// match: 0x00C61290
void Asura_Chunk_Memory_Stream::BeginPeek()
{
    ASURA_ASSERT(!m_bPeekEnabled, "peek already enabled");
    m_bPeekEnabled = true;
    m_uPrePeekCurrentPosition = m_uCurrentPosition;
    m_iPrePeekChunkSize = m_iChunkSize;
} // pdbx: the closing brace's line entry is line 1121

// match: 0x00C61360
void Asura_Chunk_Memory_Stream::EndPeek()
{
    ASURA_ASSERT(m_bPeekEnabled, "peek was not already enabled");
    m_bPeekEnabled = false;
    m_uCurrentPosition = m_uPrePeekCurrentPosition;
    m_iChunkSize = m_iPrePeekChunkSize;
} // pdbx: the closing brace's line entry is line 1130

// match: 0x00C61430
unsigned int Asura_Chunk_Memory_Stream::GetPosition() const
{
    return m_uCurrentPosition;
} // pdbx: the closing brace's line entry is line 1135
// match: 0x00C61470
int Asura_Chunk_Memory_Stream::PeekInt()
{
    int iValue;
    BeginPeek();
    operator>>(iValue);
    EndPeek();
    return iValue;
} // pdbx: the closing brace's line entry is line 1144
// match: 0x00C61520
void Asura_Chunk_Memory_Stream::SetPosition(unsigned int uPosition)
{
    ASURA_ASSERT((uPosition < m_uSizeOfBlock), "stream position out of range");
    if (uPosition < m_uSizeOfBlock) {
        m_uCurrentPosition = uPosition;
    }
} // pdbx: the closing brace's line entry is line 1153

// match: 0x00C615F0
void Asura_Chunk_Memory_Stream::GrowBuffer(unsigned int uMinimumRequired)
{
    ASURA_ASSERT(m_bOwnsBuffer == true, "Code bug: memory stream shouldn't be trying to change buffer size");

    ASURA_ASSERT(m_bReadOnly == false, "Code bug: memory stream shouldn't be trying to change buffer size");

    ASURA_ASSERT(m_bCanResize == true, "Code bug: memory stream shouldn't be trying to change buffer size");

    ASURA_ASSERT(m_uSizeOfBlock, "Code bug: block size is zero!");
    if (!m_bCanResize) return;


    unsigned int uSizeIncrease = m_uSizeOfBlock;
    while (uSizeIncrease <= uMinimumRequired) {
        uSizeIncrease <<= 1;
    }
    const unsigned int uNewSizeOfBlock = uSizeIncrease + m_uSizeOfBlock;






    unsigned char *pucNewBuffer = new unsigned char[uNewSizeOfBlock];
    if (pucNewBuffer == NULL) {



        ASURA_ASSERTF(false, "Asura_Chunk_Memory_Stream::GrowBuffer(): Failed to allocate %u bytes of memory - CRASH IMMINENT!!!", uNewSizeOfBlock);
    } else {
        Asura_Mem::Copy(pucNewBuffer, m_pucStartOfBlock, m_uSizeOfBlock);
    }
    delete[] m_pucStartOfBlock;
    m_pucStartOfBlock = pucNewBuffer;
    m_uSizeOfBlock = uNewSizeOfBlock;
} // pdbx: the closing brace's line entry is line 1194

















// match: 0x00C61920
Asura_Chunk_ChunkBuffer_Stream::Asura_Chunk_ChunkBuffer_Stream(char *&pcStartOfBlock)
    : m_pcStartOfBlock(pcStartOfBlock), m_pcMovingStartOfBlock(pcStartOfBlock), m_uCurrentPosition(0u), m_pcPrePeekMovingStartOfBlock(NULL), m_uPrePeekCurrentPosition(0u), m_iPrePeekChunkSize(0), m_bPeekEnabled(false), m_bReadOnly(false)
{
} // pdbx: the closing brace's line entry is line 1214










// match: 0x00C61A90
Asura_Chunk_ChunkBuffer_Stream::Asura_Chunk_ChunkBuffer_Stream(const char *&pcStartOfBlock)
    : m_pcStartOfBlock(const_cast<char *>(pcStartOfBlock)), m_pcMovingStartOfBlock(const_cast<char *&>(pcStartOfBlock)), m_uCurrentPosition(0u), m_pcPrePeekMovingStartOfBlock(NULL), m_uPrePeekCurrentPosition(0u), m_iPrePeekChunkSize(0), m_bPeekEnabled(false), m_bReadOnly(true)
{
} // pdbx: the closing brace's line entry is line 1226
// match: 0x00C61BB0
unsigned int Asura_Chunk_ChunkBuffer_Stream::Read(unsigned int uNumberOfBytes, void *pData)
{
    Asura_Mem::Copy(pData, m_pcMovingStartOfBlock, uNumberOfBytes);
    m_pcMovingStartOfBlock = m_pcMovingStartOfBlock + uNumberOfBytes;
    m_uCurrentPosition = m_uCurrentPosition + uNumberOfBytes;
    m_iChunkSize = m_iChunkSize + uNumberOfBytes;
    return uNumberOfBytes;
} // pdbx: the closing brace's line entry is line 1239



// match: 0x00C61D40
unsigned int Asura_Chunk_ChunkBuffer_Stream::Skip(unsigned int uNumberOfBytes)
{
    m_pcMovingStartOfBlock = m_pcMovingStartOfBlock + uNumberOfBytes;
    m_uCurrentPosition = m_uCurrentPosition + uNumberOfBytes;
    m_iChunkSize = m_iChunkSize + uNumberOfBytes;
    return uNumberOfBytes;
} // pdbx: the closing brace's line entry is line 1250



// match: 0x00C61DC0
unsigned int Asura_Chunk_ChunkBuffer_Stream::Write(unsigned int uNumberOfBytes, const void *pData)
{
    if (m_bReadOnly) {

        ASURA_ASSERT(false, "Asura_Chunk_ChunkBuffer_Stream::Write - Attempting to write to a read-only stream");
        return 0u;
    }
    Asura_Mem::Copy(m_pcMovingStartOfBlock, pData, uNumberOfBytes);
    m_pcMovingStartOfBlock = m_pcMovingStartOfBlock + uNumberOfBytes;
    m_uCurrentPosition = m_uCurrentPosition + uNumberOfBytes;
    m_iChunkSize = m_iChunkSize + uNumberOfBytes;
    return uNumberOfBytes;
} // pdbx: the closing brace's line entry is line 1269





// match: 0x00C62000
unsigned int Asura_Chunk_ChunkBuffer_Stream::Write(unsigned int uNumberOfBytes, const void *pData, unsigned int uPosition)
{
    if (m_bReadOnly) {

        ASURA_ASSERT(false, "Asura_Chunk_ChunkBuffer_Stream::Write - Attempting to write to a read-only stream");
        return 0u;
    }
    if (uPosition > m_uCurrentPosition) {


        ASURA_ASSERT(false, "Asura_Chunk_ChunkBuffer_Stream::Write - attempting to write beyond our buffer");
        return 0u;
    }
    Asura_Mem::Copy(m_pcStartOfBlock + uPosition, pData, uNumberOfBytes);
    return uNumberOfBytes;
} // pdbx: the closing brace's line entry is line 1290




// match: 0x00C62160
int Asura_Chunk_ChunkBuffer_Stream::PeekInt()
{
    int iValue;
    BeginPeek();
    operator>>(iValue);
    EndPeek();
    return iValue;
} // pdbx: the closing brace's line entry is line 1299
// match: 0x00C62230
void Asura_Chunk_ChunkBuffer_Stream::BeginPeek()
{
    ASURA_ASSERT(!m_bPeekEnabled, "peek already enabled");
    m_bPeekEnabled = true;
    m_pcPrePeekMovingStartOfBlock = m_pcMovingStartOfBlock;
    m_uPrePeekCurrentPosition = m_uCurrentPosition;
    m_iPrePeekChunkSize = m_iChunkSize;
} // pdbx: the closing brace's line entry is line 1309

// match: 0x00C62310
void Asura_Chunk_ChunkBuffer_Stream::EndPeek()
{
    ASURA_ASSERT(m_bPeekEnabled, "peek was not already enabled");
    m_bPeekEnabled = false;
    m_pcMovingStartOfBlock = m_pcPrePeekMovingStartOfBlock;
    m_uCurrentPosition = m_uPrePeekCurrentPosition;
    m_iChunkSize = m_iPrePeekChunkSize;
} // pdbx: the closing brace's line entry is line 1319





// match: 0x00C623F0
int Asura_Chunk_Dummy_Stream::PeekInt()
{
    int iValue;
    BeginPeek();
    operator>>(iValue);
    EndPeek();
    return iValue;
} // pdbx: the closing brace's line entry is line 1332

// pdbx: globals the PDB places in Asura_Chunk_Stream.obj (their lines are not recorded):
//   0x01A44EEE  unsigned char Asura_Chunk_Stream::s_ucPaddingValue;

// pdbx: functions the PDB places in Asura_Chunk_Stream.obj whose lines are in other files (or that have none):
//   0x00C62620  Asura_WriteToStream_Array_Wrapper<float>::Asura_WriteToStream_Array_Wrapper<float>  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:65
//   0x00C626B0  Asura_Chunk_Stream::operator<<<float>  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:375
//   0x00C606C0  Asura_Chunk_SaveBlockReader_Stream::~Asura_Chunk_SaveBlockReader_Stream  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:605
//   0x00C619E0  Asura_Chunk_ChunkBuffer_Stream::GetPosition  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:765
//   0x00C624A0  Asura_Chunk_Dummy_Stream::BeginPeek  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:839
//   0x00C62560  Asura_Chunk_Dummy_Stream::EndPeek  c:\sourcecode\asura_root\asura\independent\chunksystem\asura_chunk_stream.h:845
//   0x00C5E400  Asura_Comp_Quat::GetBits  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1064
//   0x00C5E350  Asura_Comp_Quat::SetBits  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1065
//   0x00C5E5A0  Asura_Comp_Quat_Fast::GetBits  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1081
//   0x00C5E4F0  Asura_Comp_Quat_Fast::SetBits  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:1082
//   0x00C62880  Asura_String::GetSizeInBytes  c:\sourcecode\asura_root\asura\independent\core\asura_string.h:328
//   0x00C628C0  Asura_String::GetSizeInInts  c:\sourcecode\asura_root\asura\independent\core\asura_string.h:333
//   0x00C62940  Asura_String::MakeLowercase  c:\sourcecode\asura_root\asura\independent\core\asura_string.h:631
//   0x00C627B0  Asura_Mem::SafeCopy  c:\sourcecode\asura_root\asura\independent\core\memory\asura_mem.h:109
//   0x00C5F540  _mm_asura_loadu3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:99
//   0x00C61B50  Asura_AMatrix3x3::GetColumn0  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:867
//   0x00C61C60  Asura_AMatrix3x3::GetColumn1  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:868
//   0x00C61CD0  Asura_AMatrix3x3::GetColumn2  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:869
//   0x00C61EE0  Asura_AMatrix3x3::SetColumn0  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:882
//   0x00C61F40  Asura_AMatrix3x3::SetColumn1  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:883
//   0x00C61FA0  Asura_AMatrix3x3::SetColumn2  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:884
//   0x00C62670  Asura_AVector4::GetW  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:1955
//   0x00C62740  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x00C62820  Asura_Mem::Platform_SafeCopy  c:\sourcecode\asura_root\asura\pc\core\memory\asura_platform_mem.h:42
//   0x00C5D4D0  Asura_Chunk_ResourceFile::Asura_Chunk_ResourceFile  (no line entries)
//   0x00C60650  Asura_Chunk_SaveBlockReader_Stream::`scalar deleting destructor'  (no line entries)
//   0x00C61A20  Asura_Chunk_ChunkBuffer_Stream::`scalar deleting destructor'  (no line entries)
