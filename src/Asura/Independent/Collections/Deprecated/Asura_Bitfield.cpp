#include "Collections/Deprecated/Asura_Bitfield.h"
























// match: 0x013C5B80
Asura_Bitfield::Asura_Bitfield() : m_uArraySizeInBytes(0), m_pucArray(0)
{
}


// match: 0x013C5BD0
Asura_Bitfield::Asura_Bitfield(const unsigned int uNumberOfBits) : m_uArraySizeInBytes(0), m_pucArray(0)
{
    Initialise(uNumberOfBits);
}


// match: 0x013C5C50
Asura_Bitfield::Asura_Bitfield(const Asura_Bitfield &xOther) : m_uArraySizeInBytes(0), m_pucArray(0)
{
    *this = xOther;
}
// match: 0x013C5CD0
Asura_Bitfield::~Asura_Bitfield()
{
    Clear();
}
// match: 0x013C5D20
Asura_Bitfield &Asura_Bitfield::operator=(const Asura_Bitfield &xRHS)
{
    if (this != &xRHS)
    {
        Clear();

        m_uArraySizeInBytes = xRHS.m_uArraySizeInBytes;
        m_pucArray = new(__FILE__, __LINE__, 0) unsigned char[m_uArraySizeInBytes];
        Asura_Mem::Copy(m_pucArray, xRHS.m_pucArray, m_uArraySizeInBytes);
    }

    return *this;
}
// match: 0x013C5DF0
bool Asura_Bitfield::Initialise(const unsigned int uNumberOfBits)
{
    Clear();

    m_uArraySizeInBytes = (uNumberOfBits + 7) >> 3;
    m_pucArray = new(__FILE__, __LINE__, 0) unsigned char[m_uArraySizeInBytes];
    return m_pucArray != 0;
}
// match: 0x013C5EA0
void Asura_Bitfield::Clear()
{
    delete[] m_pucArray;
    m_uArraySizeInBytes = 0;
    m_pucArray = 0;
}

// match: 0x013C5F20
void Asura_Bitfield::Zero()
{
    if (m_pucArray != 0)
    {
        Asura_Mem::Set(m_pucArray, 0, m_uArraySizeInBytes);
    }
}
