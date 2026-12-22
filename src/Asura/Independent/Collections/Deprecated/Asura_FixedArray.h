#pragma once












































template <class T, unsigned int uNumber>
class Asura_FixedArray {
public:
    // match: 0x00CAFEF0
    Asura_FixedArray()
    {
    }
    // match: 0x00CB0060
    ~Asura_FixedArray()
    {
    }
    // match: 0x01181F20
    T &operator[](const unsigned int uIndex)
    {
        ASURA_ASSERT(( uIndex < uNumber ), "Asura_FixedArray::[] illegal index");
        return m_axData[uIndex];
    }

    // match: 0x00BA2B80
    const T &operator[](const unsigned int uIndex) const
    {
        ASURA_ASSERT(( uIndex < uNumber ), "Asura_FixedArray:: const [] illegal index");
        return m_axData[uIndex];
    }

    // match: 0x00CAE200
    T &operator[](const int iIndex)
    {
        ASURA_ASSERT(( static_cast<u_int>(iIndex) < uNumber ), "Asura_FixedArray::[] illegal index");
        return m_axData[iIndex];
    }

    const T &operator[](const int iIndex) const
    {
        ASURA_ASSERT(( static_cast<u_int>(iIndex) < uNumber ), "Asura_FixedArray::[] illegal index");
        return m_axData[iIndex];
    }

    operator void *()
    {
        return m_axData;
    }
    // match: 0x010B3EB0
    operator const void *() const
    {
        return m_axData;
    }
    // match: 0x012E3810
    unsigned int GetSize() const
    {
        return uNumber;
    }

    unsigned int GetSizeInBytes() const
    {
        return sizeof(m_axData);
    }

private:
    T m_axData[uNumber];
};

template <unsigned int uNumber> class Asura_FixedArrayBoolHelper;
template <unsigned int uNumber> class Asura_FixedArrayBoolHelperConst;













template <unsigned int uNumber>
class Asura_FixedArrayOfBools {
    friend class Asura_FixedArrayBoolHelper<uNumber>;
    friend class Asura_FixedArrayBoolHelperConst<uNumber>;
public:
    // match: 0x012E34B0
    Asura_FixedArrayOfBools() {}
    // match: 0x012E34F0
    ~Asura_FixedArrayOfBools() {}
    Asura_FixedArrayBoolHelper<uNumber> operator[](unsigned int uIndex);
    Asura_FixedArrayBoolHelperConst<uNumber> operator[](unsigned int uIndex) const;


















































    // match: 0x012E3910
    operator void *()
    {
        return m_axData;
    }

    operator const void *() const
    {
        return m_axData;
    }
    // match: 0x012E3950
    unsigned int GetSize() const
    {
        return sizeof(m_axData);
    }
    // match: 0x012E3990
    unsigned int GetNumberOfBools() const
    {
        return uNumber;
    }
    // match: 0x012E3B90
    bool Get(unsigned int uIndex) const
    {
        ASURA_ASSERT(( uIndex < GetNumberOfBools() ), "Asura_FixedArrayOfBools::Get illegal index");
        unsigned int uOffset = uIndex >> 3;
        unsigned int uBit = 1 << (uIndex & 7);
        return (m_axData[uOffset] & uBit) != 0;
    }


    // match: 0x012E3C70
    void Set(unsigned int uIndex, bool bValue)
    {
        ASURA_ASSERT(( uIndex < GetNumberOfBools() ), "Asura_FixedArrayOfBools::Set illegal index");
        unsigned int uOffset = uIndex >> 3;
        unsigned int uBitIndex = uIndex & 7;
        m_axData[uOffset] = static_cast<unsigned char>((m_axData[uOffset] & ~(1 << uBitIndex)) | (bValue << uBitIndex));
    }

private:
    unsigned char m_axData[(uNumber + 7) / 8];
};
// match: 0x012E3850
template <unsigned int uNumber> Asura_FixedArrayBoolHelper<uNumber> Asura_FixedArrayOfBools<uNumber>::operator[](unsigned int uIndex) {
    ASURA_ASSERT(( uIndex < GetNumberOfBools() ), "Asura_FixedArrayOfBools::operator [] const illegal index");
    return Asura_FixedArrayBoolHelper<uNumber>(*this, uIndex);
}

template <unsigned int uNumber>
class Asura_FixedArrayBoolHelper {
    friend class Asura_FixedArrayOfBools<uNumber>;
    Asura_FixedArrayOfBools<uNumber> &m_xArray;
    const unsigned int m_uIndex;
    Asura_FixedArrayBoolHelper &operator=(const Asura_FixedArrayBoolHelper &);
    // match: 0x012E42A0
    Asura_FixedArrayBoolHelper(Asura_FixedArrayOfBools<uNumber> &xArray, unsigned int uIndex)
        : m_xArray(xArray), m_uIndex(uIndex)
    {
    }
public:
    // match: 0x012E3D70
    Asura_FixedArrayBoolHelper<uNumber> &operator=(bool bValue)
    {
        m_xArray.Set(m_uIndex, bValue);
        return *this;
    }
    // match: 0x012E3DE0
    Asura_FixedArrayBoolHelper<uNumber> &operator^=(bool bValue)
    {
        unsigned int uOffset = m_uIndex >> 3;
        unsigned int uBitIndex = m_uIndex & 7;
        m_xArray.m_axData[uOffset] ^= (bValue << uBitIndex);
        return *this;
    }
    // match: 0x012E3E70
    Asura_FixedArrayBoolHelper<uNumber> &operator|=(bool bValue)
    {
        unsigned int uOffset = m_uIndex >> 3;
        unsigned int uBitIndex = m_uIndex & 7;
        m_xArray.m_axData[uOffset] |= (bValue << uBitIndex);
        return *this;
    }
    // match: 0x012E3F00
    Asura_FixedArrayBoolHelper<uNumber> &operator&=(bool bValue)
    {
        unsigned int uOffset = m_uIndex >> 3;
        unsigned int uBitIndex = m_uIndex & 7;
        m_xArray.m_axData[uOffset] &= (bValue << uBitIndex) & 0xFF;
        return *this;
    }
    // match: 0x012E3F90
    operator bool() const
    {
        return m_xArray.Get(m_uIndex);
    }
};
