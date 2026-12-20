#include "Core/Asura_BitPacker.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Asura_MessageHeader.h"

static const unsigned int uBITPACKER_SAFETY_BYTES = 64;




























// match: 0x00C8AD60
Asura_BitPacker::Asura_BitPacker(unsigned int uBufferSizeInBytes)
    : m_uBufferSize(uBufferSizeInBytes), m_bOwnBuffer(true)
{



    m_pucBuffer = new unsigned char[uBufferSizeInBytes + uBITPACKER_SAFETY_BYTES];
    Reset();
}

// match: 0x00C8AE10
Asura_BitPacker::Asura_BitPacker(void *pData, const unsigned int uBufferSizeInBytes)
    : m_uBufferSize(uBufferSizeInBytes),
      m_pucBuffer(static_cast<unsigned char *>(pData)),
      m_bOwnBuffer(false)
{
    Reset();
}

// match: 0x00C8AE90
Asura_BitPacker::~Asura_BitPacker()
{
    if (m_bOwnBuffer) {
        delete[] m_pucBuffer;
    }
}


// match: 0x00C8AF10
void Asura_BitPacker::Reset()
{
    Asura_Mem::Set(m_pucBuffer, 0, m_uBufferSize);
    m_uNextBitToWrite = 0;
    m_uBytesSkipped = 0;
}

// match: 0x00C8AF90
// stop: MATCH? repeated ucIgnore statics (tool gap)
void Asura_BitPacker::Pack(unsigned int uValue, unsigned int num_bits_to_pack)
{
    ASURA_ASSERT(num_bits_to_pack <= 32, "too many bits");
    ASURA_ASSERT((num_bits_to_pack == 32) || ((uValue & ((1 << num_bits_to_pack) - 1)) == uValue), "value out of range");

    uValue <<= 32 - num_bits_to_pack;

    unsigned int byte_index = m_uNextBitToWrite >> 3;
    unsigned int bit_index = m_uNextBitToWrite % 8;
    unsigned int empty_space_this_byte = (8 - bit_index) & 7;

    m_uNextBitToWrite += num_bits_to_pack;
    unsigned char *dest = m_pucBuffer + byte_index;

    if (empty_space_this_byte) {
        unsigned int fill_bits = empty_space_this_byte;
        if (fill_bits > num_bits_to_pack) {
            fill_bits = num_bits_to_pack;
        }
        unsigned int to_copy = uValue >> (32 - empty_space_this_byte);
        *dest = static_cast<unsigned char>(*dest | to_copy);
        num_bits_to_pack -= fill_bits;
        dest++;
        uValue <<= fill_bits;
    }

    while (uValue) {
        *dest++ = static_cast<unsigned char>(uValue >> 24);
        uValue <<= 8;
    }
}






















// match: 0x00C8B1B0
void Asura_BitPacker::PackFloat(const float fValue, const float fMin, const float fMax, const unsigned int uNumBitsToPack)
{
    ASURA_ASSERT(uNumBitsToPack < 33, "Cant pack with floats with more than 32 bits.");

    if (uNumBitsToPack == 32) {
        union {
            float f;
            unsigned int u;
        } floint;
        floint.f = fValue;
        Pack(floint.u, 32);
        return;
    }

    const unsigned int uMaxCompressedValue = (1 << uNumBitsToPack) - 1;
    float fCompressedValue = fValue;
    fCompressedValue -= fMin;
    fCompressedValue *= uMaxCompressedValue;
    fCompressedValue /= (fMax - fMin);
    const unsigned int uCompressedValue = Asura_Maths::FloatToInt_Near(fCompressedValue);
    Pack(uCompressedValue, uNumBitsToPack);
}














// match: 0x00C8B360
void Asura_BitPacker::PackVector3(const Asura_Vector_3 &xValue, const Asura_Vector_3 &xMin, const Asura_Vector_3 &xMax, const unsigned int uXBits, const unsigned int uYBits, const unsigned int uZBits)
{
    PackFloat(xValue.x, xMin.x, xMax.x, uXBits);
    PackFloat(xValue.y, xMin.y, xMax.y, uYBits);
    PackFloat(xValue.z, xMin.z, xMax.z, uZBits);
}
// match: 0x00C8B450
void Asura_BitPacker::PackUnitVector3(const Asura_Vector_3 &xValue, unsigned int uNumBits)
{
    const unsigned int uBitsPerAxis = (uNumBits - 1) >> 1;
    PackFloat(xValue.x, -1.0f, 1.0f, uBitsPerAxis);
    PackFloat(xValue.z, -1.0f, 1.0f, uBitsPerAxis);
    PackBool(xValue.y < 0.0f);
}


// match: 0x00C8B5A0
// stop: MATCH? repeated ucIgnore statics (tool gap)
void Asura_BitPacker::GetResult(const unsigned char **ppucDataReturn, unsigned int *puLenReturn) const
{
    unsigned int uLenInBytes = (m_uNextBitToWrite + 7) >> 3;
    *puLenReturn = uLenInBytes;
    unsigned int uSafetyBytes = m_bOwnBuffer ? uBITPACKER_SAFETY_BYTES : 0;



    ASURA_ASSERT((*puLenReturn <= m_uBufferSize) || (*puLenReturn > (m_uBufferSize + uSafetyBytes)), "Bit packer overflowed, unpacked data is likely to be corrupted.");

    ASURA_ASSERT(*puLenReturn <= (m_uBufferSize + uSafetyBytes), "Bit packer overflowed beyond safety margin, this will have corrupted surrounding memory.");
    *ppucDataReturn = m_pucBuffer;
}

// match: 0x00C8B710
// stop: MATCH? repeated ucIgnore statics (tool gap)
const void *Asura_BitPacker::GetResult(unsigned int &uLenReturn) const
{
    unsigned int uLenInBytes = (m_uNextBitToWrite + 7) >> 3;
    uLenReturn = uLenInBytes;
    unsigned int uSafetyBytes = m_bOwnBuffer ? uBITPACKER_SAFETY_BYTES : 0;



    ASURA_ASSERT((uLenReturn <= m_uBufferSize) || (uLenReturn > (m_uBufferSize + uSafetyBytes)), "Bit packer overflowed, unpacked data is likely to be corrupted.");

    ASURA_ASSERT(uLenReturn <= (m_uBufferSize + uSafetyBytes), "Bit packer overflowed beyond safety margin, this will have corrupted surrounding memory.");
    return m_pucBuffer;
}






// match: 0x00C8B880
void Asura_BitPacker::SetByte(unsigned int uByte, unsigned char ucValue)
{
    ASURA_ASSERT(uByte < m_uBytesSkipped, "out of range - did you call SkipBytes?");
    m_pucBuffer[uByte] = ucValue; }
// match: 0x00C8B940
// stop: MATCH? repeated ucIgnore statics (tool gap)
void Asura_BitPacker::SkipBytes(unsigned int uNumBytes)
{
    ASURA_ASSERT(uNumBytes < m_uBufferSize, "can't skip more than buffersize bytes");
    ASURA_ASSERT(m_uNextBitToWrite == 0, "can only skip bytes at the beginning");
    ASURA_ASSERT(m_uBytesSkipped == 0, "can only skip bytes once");
    m_uNextBitToWrite = uNumBytes << 3;
    m_uBytesSkipped = uNumBytes; }
// match: 0x00C8BAD0
// stop: MATCH? repeated ucIgnore statics (tool gap)
bool Asura_BitPacker::HasOverflowed() const
{

    ASURA_ASSERT(m_bOwnBuffer, "Using Asura_BitPacker::HasOverflowed with an externally allocated buffer - this is not safe as any overflow will be beyond the allocated buffer size.");
    unsigned int uLenInBytes = (m_uNextBitToWrite + 7) >> 3;


    ASURA_ASSERT(m_bOwnBuffer && (uLenInBytes <= (m_uBufferSize + uBITPACKER_SAFETY_BYTES)), "Bit packer overflowed beyond safety margin, this will have corrupted surrounding memory.");
    return uLenInBytes > m_uBufferSize;
}
























// match: 0x00C8BC10
Asura_BitUnpacker::Asura_BitUnpacker(const void *pData, unsigned int uLen)
    : m_pucBuffer(static_cast<const unsigned char *>(pData))
{
    m_uNumBitsRemaining = uLen * 8;
    m_uNextBitToRead = 0; }
// match: 0x00C8BC70
// stop: MATCH? repeated ucIgnore statics (tool gap)
unsigned int Asura_BitUnpacker::Unpack(unsigned int uNumBitsToUnpack)
{
    unsigned int uResult = 0;

    ASURA_ASSERT(uNumBitsToUnpack <= 32, "invalid unpack amount requested");
    ASURA_ASSERT(uNumBitsToUnpack <= m_uNumBitsRemaining, "invalid unpack amount requested");
    if (uNumBitsToUnpack > m_uNumBitsRemaining) {
        m_uNumBitsRemaining = 0;
        return 0;
    }

    m_uNumBitsRemaining -= uNumBitsToUnpack;

    while (uNumBitsToUnpack) {
        unsigned int byte_index = m_uNextBitToRead >> 3;
        unsigned int bit_index = m_uNextBitToRead % 8;
        unsigned int src_mask = 1 << (7 - bit_index);
        unsigned int dest_mask = 1 << (uNumBitsToUnpack - 1);
        if (m_pucBuffer[byte_index] & src_mask) {
            uResult |= dest_mask;
        }
        uNumBitsToUnpack--;
        m_uNextBitToRead++;
    }

    return uResult;
}

// match: 0x00C8BE50
float Asura_BitUnpacker::UnpackFloat(const float fMin, const float fMax, const unsigned int uNumBitsToPack)
{
    ASURA_ASSERT(uNumBitsToPack < 33, "Cant unpack with floats with more than 32 bits.");

    if (uNumBitsToPack == 32) {
        union {
            float f;
            unsigned int u;
        } floint;
        floint.u = Unpack(32);
        return floint.f;
    }

    const unsigned int uMaxCompressedValue = (1 << uNumBitsToPack) - 1;
    float fValue = static_cast<float>(Unpack(uNumBitsToPack));
    fValue *= (fMax - fMin);
    fValue /= uMaxCompressedValue;
    fValue += fMin;
    return fValue;
}










// match: 0x00C8BFF0
void Asura_BitUnpacker::UnpackVector3(Asura_Vector_3 &xValue, const Asura_Vector_3 &xMin, const Asura_Vector_3 &xMax, const unsigned int uXBits, const unsigned int uYBits, const unsigned int uZBits)
{
    xValue.x = UnpackFloat(xMin.x, xMax.x, uXBits);
    xValue.y = UnpackFloat(xMin.y, xMax.y, uYBits);
    xValue.z = UnpackFloat(xMin.z, xMax.z, uZBits);
}
// match: 0x00C8C0D0
void Asura_BitUnpacker::UnpackUnitVector3(Asura_Vector_3 &xValue, unsigned int uNumBits)
{
    const unsigned int uBitsPerAxis = (uNumBits - 1) >> 1;
    xValue.x = UnpackFloat(-1.0f, 1.0f, uBitsPerAxis);
    xValue.z = UnpackFloat(-1.0f, 1.0f, uBitsPerAxis);
    const float fYSquared = 1.0f - (xValue.x * xValue.x) - (xValue.z * xValue.z);
    xValue.y = (fYSquared > 0.0f) ? Asura_Maths::Sqrt(fYSquared) : 0.0f;
    const bool bYAxisNegative = UnpackBool();
    if (bYAxisNegative) {
        xValue.y = -xValue.y;
    }
}






// match: 0x00C8C2B0
unsigned int Asura_BitUnpacker::Peek(unsigned int uNumBits)
{
    unsigned int uNumBitsRemainingBackup = m_uNumBitsRemaining;
    unsigned int uNextBitToReadBackup = m_uNextBitToRead;
    unsigned int uResult = Unpack(uNumBits);
    m_uNumBitsRemaining = uNumBitsRemainingBackup;
    m_uNextBitToRead = uNextBitToReadBackup;
    return uResult;
}






// match: 0x00C8C340
bool Asura_MessagePacker::CanPackPositionVector3(const Asura_Vector_3 &xValue)
{
    return Asura_NetMsg_System::CanCompressPosition(xValue);
}
// match: 0x00C8C3A0
void Asura_MessagePacker::PackPositionVector3(const Asura_Vector_3 &xValue)
{
    Asura_NetMsg_System::CompressPosition(xValue, *this);
}

// match: 0x00C8C400
void Asura_MessagePacker::PackGuid(const unsigned int uGuid)
{
    Asura_MessagePacking::PackGuid(uGuid, this);
}


// match: 0x00C8C460
void Asura_MessageUnpacker::UnpackPositionVector3(Asura_Vector_3 &xValue)
{
    Asura_NetMsg_System::UncompressPosition(xValue, *this);
}

// match: 0x00C8C4C0
unsigned int Asura_MessageUnpacker::UnpackGuid()
{
    return Asura_MessagePacking::UnpackGuid(this);
}
