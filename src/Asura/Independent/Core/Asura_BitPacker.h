#pragma once

class Asura_Vector_3;

class Asura_BitPacker {
public:
    Asura_BitPacker(unsigned int);
    Asura_BitPacker(void *, const unsigned int);
    ~Asura_BitPacker();
    void Pack(unsigned int, unsigned int);
    void PackBool(bool bValue);
    void PackFloat(const float, const float, const float, const unsigned int);
    void PackVector3(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int, const unsigned int, const unsigned int);
    void PackUnitVector3(const Asura_Vector_3 &, unsigned int);
    void GetResult(const unsigned char **, unsigned int *) const;
    const void *GetResult(unsigned int &) const;
    void Reset();
    void SkipBytes(unsigned int);
    void SetByte(unsigned int, unsigned char);
    bool RoomForBytes(unsigned int uNumBytes) const;
    bool RoomForBits(unsigned int uNumBits) const;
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
    bool UnpackBool();
    float UnpackFloat(const float, const float, const unsigned int);
    void UnpackVector3(Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const unsigned int, const unsigned int, const unsigned int);
    void UnpackUnitVector3(Asura_Vector_3 &, unsigned int);
    unsigned int GetNextBitToRead() const;
    unsigned int GetNumBitsRemaining() const;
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
