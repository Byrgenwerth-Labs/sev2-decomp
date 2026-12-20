#pragma once

class Asura_Bitfield {
public:
    Asura_Bitfield();
    Asura_Bitfield(const unsigned int uNumberOfBits);
    Asura_Bitfield(const Asura_Bitfield &xOther);
    ~Asura_Bitfield();

    Asura_Bitfield &operator=(const Asura_Bitfield &xRHS);

    bool Initialise(const unsigned int uNumberOfBits);
    void Clear();
    void Zero();

    void SetBit(const unsigned int, const bool);
    bool GetBit(const unsigned int) const;
    bool operator[](const unsigned int) const;

private:
    unsigned int m_uArraySizeInBytes;
    unsigned char *m_pucArray;
};
