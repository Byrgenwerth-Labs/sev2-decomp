#pragma once

































class Asura_HalfFloat {
    friend class Asura_Chunk_Stream;
public:
    Asura_HalfFloat();
    Asura_HalfFloat(const float);
    Asura_HalfFloat(const Asura_HalfFloat &);
    Asura_HalfFloat(const unsigned short);
    ~Asura_HalfFloat();

    Asura_HalfFloat &operator=(const Asura_HalfFloat &);
    Asura_HalfFloat &operator=(const float);
    Asura_HalfFloat &operator+=(const Asura_HalfFloat &);
    Asura_HalfFloat &operator+=(const float);
    Asura_HalfFloat &operator-=(const Asura_HalfFloat &);
    Asura_HalfFloat &operator-=(const float);
    Asura_HalfFloat &operator*=(const Asura_HalfFloat &);
    Asura_HalfFloat &operator*=(const float);
    Asura_HalfFloat &operator/=(const Asura_HalfFloat &);
    Asura_HalfFloat &operator/=(const float);

    Asura_HalfFloat operator-() const;
    Asura_HalfFloat operator-(const Asura_HalfFloat &);
    Asura_HalfFloat operator-(const float);
    operator float() const;
    Asura_HalfFloat operator+(const Asura_HalfFloat &);
    Asura_HalfFloat operator+(const float);
    Asura_HalfFloat operator*(const Asura_HalfFloat &);
    Asura_HalfFloat operator*(const float);
    Asura_HalfFloat operator/(const Asura_HalfFloat &);
    Asura_HalfFloat operator/(const float);

    unsigned short GetUShortBits() const;

protected:
    static unsigned short FloatToHalf(const unsigned int);
    static unsigned int HalfToFloat(const unsigned short);

    union uUIntFloat {
        unsigned int u;
        float f;
    };

private:
    unsigned short m_usBits;
};



























































// match: 0x01244650
inline Asura_HalfFloat::Asura_HalfFloat() {}
// match: 0x012449D0
inline Asura_HalfFloat::Asura_HalfFloat(const float fValue) { uUIntFloat xUnion; xUnion.f = fValue; m_usBits = FloatToHalf(xUnion.u); }
// match: 0x01330DE0
inline Asura_HalfFloat::Asura_HalfFloat(const unsigned short usBits) : m_usBits(usBits) {}
// match: 0x01244690
inline Asura_HalfFloat::~Asura_HalfFloat() {}




// match: 0x0135CD00
inline Asura_HalfFloat &Asura_HalfFloat::operator=(const float fValue)
{
    uUIntFloat xUnion;
    xUnion.f = fValue;
    m_usBits = FloatToHalf(xUnion.u);
    return *this;
}



// match: 0x012446D0
inline Asura_HalfFloat::operator float() const
{
    uUIntFloat xUnion;


    xUnion.u = HalfToFloat(m_usBits);


    return xUnion.f;
}

























































































































































// match: 0x01244A80
inline unsigned short Asura_HalfFloat::FloatToHalf(const unsigned int uInteger)
{
    unsigned int uSign = (uInteger >> 16) & 0x8000;
    int iExponent = ((uInteger >> 23) & 0xFF) - (127 - 15);
    unsigned int uMantissa = uInteger & 0x7FFFFF;


    if (iExponent <= 0) {


        if (iExponent < -10) {


            return 0;


        } else {


            uMantissa = (uMantissa | 0x800000) >> (1 - iExponent);

            return static_cast<unsigned short>(uSign | (uMantissa >> 13));
        }


    } else if (iExponent == 0xFF - (127 - 15)) {

        if (uMantissa == 0) {


            return static_cast<unsigned short>(uSign | 0x7C00);


        } else {


            uMantissa >>= 13;

            return static_cast<unsigned short>(uSign | 0x7C00 | uMantissa | (uMantissa == 0));
        }


    } else {

        if (iExponent > 30) {


            return static_cast<unsigned short>(uSign | 0x7C00);


        } else {

            return static_cast<unsigned short>(uSign | (iExponent << 10) | (uMantissa >> 13));
        }
    }
}
// match: 0x01244770
inline unsigned int Asura_HalfFloat::HalfToFloat(const unsigned short usInteger)
{
    unsigned int uSign = (usInteger >> 15) & 1;
    int iExponent = (usInteger >> 10) & 0x1F;
    unsigned int uMantissa = usInteger & 0x03FF;


    if (iExponent == 0) {

        if (uMantissa == 0) {


            return uSign << 31;


        } else {


            while ((uMantissa & 0x0400) == 0) {

                uMantissa <<= 1;
                --iExponent;
            }

            ++iExponent;
            uMantissa &= ~0x0400;
        }


    } else if (iExponent == 0x1F) {

        if (uMantissa == 0) {


            return (uSign << 31) | 0x7F800000;


        } else {


            return (uSign << 31) | 0x7F800000 | (uMantissa << 13);
        }
    }


    iExponent += 127 - 15;
    uMantissa <<= 13;


    return (uSign << 31) | (iExponent << 23) | uMantissa;
}
