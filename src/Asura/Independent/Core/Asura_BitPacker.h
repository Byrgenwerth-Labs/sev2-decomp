#pragma once

class Asura_Vector_3;

class Asura_BitPacker {
public:
    Asura_BitPacker(unsigned int);
    Asura_BitPacker(void *, const unsigned int);
    ~Asura_BitPacker();
    void Pack(unsigned int, unsigned int);
    // match: 0x00C8B540
    // Asura_BitPacker::PackBool
    void PackBool(bool bValue) { Pack(bValue, 1); }
    void PackFloat(const float, const float, const float, const unsigned int);
    void PackVector3(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int, const unsigned int, const unsigned int);
    void PackUnitVector3(const Asura_Vector_3 &, unsigned int);
    void GetResult(const unsigned char **, unsigned int *) const;
    const void *GetResult(unsigned int &) const;
    void Reset();
    void SkipBytes(unsigned int);
    void SetByte(unsigned int, unsigned char);
    // match: 0x01053D10
    // Asura_BitPacker::RoomForBytes
    bool RoomForBytes(unsigned int uNumBytes) const
    {
        return (((m_uNextBitToWrite + 7) >> 3) + uNumBytes) <= m_uBufferSize;
    }
    // match: 0x01054300
    // Asura_BitPacker::RoomForBits
    bool RoomForBits(unsigned int uNumBits) const
    {
        return (m_uNextBitToWrite + uNumBits) <= (m_uBufferSize << 3);
    }
    bool HasOverflowed() const;

private:
    unsigned int m_uNextBitToWrite;
    unsigned int m_uBytesSkipped;
    unsigned int m_uBufferSize;
    unsigned char *m_pucBuffer;
    bool m_bOwnBuffer;
};

class Asura_BitUnpacker {
public:
    Asura_BitUnpacker(const void *, unsigned int);
    unsigned int Unpack(unsigned int);
    // match: 0x00C8C250
    // Asura_BitUnpacker::UnpackBool
    bool UnpackBool() { return Unpack(1) != 0; }
    float UnpackFloat(const float, const float, const unsigned int);
    void UnpackVector3(Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int, const unsigned int, const unsigned int);
    void UnpackUnitVector3(Asura_Vector_3 &, unsigned int);
    // match: 0x01038B60
    // Asura_BitUnpacker::GetNextBitToRead
    unsigned int GetNextBitToRead() const { return m_uNextBitToRead; }
    // match: 0x010531F0
    // Asura_BitUnpacker::GetNumBitsRemaining
    unsigned int GetNumBitsRemaining() const { return m_uNumBitsRemaining; }
    unsigned int Peek(unsigned int);

private:
    unsigned int m_uNumBitsRemaining;
    unsigned int m_uNextBitToRead;
    const unsigned char *const m_pucBuffer;
};

class Asura_MessagePacker : public Asura_BitPacker {
public:
    Asura_MessagePacker(unsigned int);
    Asura_MessagePacker(void *, const unsigned int);
    bool CanPackPositionVector3(const Asura_Vector_3 &);
    void PackPositionVector3(const Asura_Vector_3 &);
    void PackGuid(const unsigned int);
};

class Asura_MessageUnpacker : public Asura_BitUnpacker {
public:
    Asura_MessageUnpacker(const void *, unsigned int);
    void UnpackPositionVector3(Asura_Vector_3 &);
    unsigned int UnpackGuid();
};
