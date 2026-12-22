#pragma once
const float LargeFloat = 1.0e30f;
const float Pi = 3.14159265358979323846f;
class Asura_Vector_2;
class Asura_AVector3;
class Asura_AMatrix3x3;
class Asura_Matrix_3x3;
class Asura_Ranrot;
class Asura_RandomGenerator;
class Asura_Quat;

namespace Asura_Maths {
static inline float Sqrt(float f);
template <typename T> inline void Sort(T &tA, T &tB);
extern const Asura_AVector3 ZeroAVector3;
extern const Asura_Quat IdentityQuat;
}

class Asura_Vector_3 {
public:
    Asura_Vector_3(const Asura_AVector3 &);
    Asura_Vector_3(float, float, float);
    Asura_Vector_3(const Asura_Vector_3 &);
    Asura_Vector_3(const float *);
    Asura_Vector_3();
    void operator=(const Asura_Vector_3 &);
    void operator=(const Asura_AVector3 &);
    void operator+=(const Asura_Vector_3 &);
    void operator-=(const Asura_Vector_3 &);
    void operator*=(float);
    void operator/=(float);
    Asura_Vector_3 operator-(const Asura_Vector_3 &) const;
    Asura_Vector_3 operator-() const;
    Asura_Vector_3 operator+(const Asura_Vector_3 &) const;
    Asura_Vector_3 operator*(const Asura_Matrix_3x3 &) const;
    float operator*(const Asura_Vector_3 &) const;
    Asura_Vector_3 operator*(float) const;
    Asura_Vector_3 operator/(float) const;
    Asura_Vector_3 operator^(const Asura_Vector_3 &) const;
    bool operator==(const Asura_Vector_3 &) const;
    bool ApproximatelyEquals(const Asura_Vector_3 &, float = 0.000001f) const;
    bool operator!=(const Asura_Vector_3 &) const;
    Asura_Vector_3 Vector_Multiply(const Asura_Vector_3 &) const;
    Asura_Vector_3 &RandomDirection(Asura_RandomGenerator *);
    Asura_Vector_3 &RandomDirection();
    Asura_Vector_3 &RandomVector(Asura_RandomGenerator *);
    Asura_Vector_3 &RandomVector();
    Asura_Vector_3 ChooseRandomDirectionInCone(const float, const float) const;
    Asura_Vector_3 ChooseRandomVectorInCone(const float, const float, const float, const float) const;
    Asura_Vector_3 &RandomDirectionSeeded();
    Asura_Vector_3 &RandomVectorSeeded();
    Asura_Vector_3 ChooseRandomDirectionInConeSeeded(const float, const float) const;
    Asura_Vector_3 ChooseRandomVectorInConeSeeded(const float, const float, const float, const float) const;
    float Normalise();
    float Magnitude() const;
    float MagnitudeSquared() const;
    void Lerp(const Asura_Vector_3 &, const Asura_Vector_3 &, const float);
    void Lerp(const Asura_Vector_3 &, const float);
    void Zero();
    float operator[](unsigned int) const;
    float &operator[](unsigned int);
    float GetElement(unsigned int) const;
    void SetElement(unsigned int, float);
    float GetX() const;
    float GetY() const;
    float GetZ() const;
    void SetX(float);
    void SetY(float);
    void SetZ(float);
    bool AnyComponentIsNaN() const;
    float x;
    float y;
    float z;
};

// guess: VC9 C4201 is disabled for the overlapping named components and arrays in the PDB.



class Asura_Matrix_3x3 {
public:
    union {
        struct {
            float e11;
            float e12;
            float e13;
            float e21;
            float e22;
            float e23;
            float e31;
            float e32;
            float e33;
        };
        float Element[3][3];
    };

    Asura_Matrix_3x3(const Asura_Matrix_3x3 &);
    Asura_Matrix_3x3(float, float, float, float, float, float, float, float, float);
    Asura_Matrix_3x3();
    void operator=(const Asura_Matrix_3x3 &);
    const float *operator[](int) const;
    float *operator[](int);
    Asura_Vector_3 GetColumn(const unsigned int);
    Asura_Vector_3 GetColumn0() const;
    Asura_Vector_3 GetColumn1() const;
    Asura_Vector_3 GetColumn2() const;
    void SetColumn0(const Asura_Vector_3 &);
    void SetColumn1(const Asura_Vector_3 &);
    void SetColumn2(const Asura_Vector_3 &);
    void Transpose();
    Asura_Vector_3 ApplyTranspose(const Asura_Vector_3 &) const;
    void Identity();
    Asura_Matrix_3x3 operator*(const float) const;
    Asura_Matrix_3x3 operator*(const Asura_Matrix_3x3 &) const;
    void Zero();
    bool ApproximatelyEquals(const Asura_Matrix_3x3 &, float = 0.000001f) const;
    bool operator==(const Asura_Matrix_3x3 &) const;
    bool operator!=(const Asura_Matrix_3x3 &) const;
    float Heading() const;
    bool AnyComponentIsNaN() const;
};

class Asura_Euler_3 {
public:
    union {
        struct {
            float x;
            float y;
            float z;
        };
        float Element[3];
    };

    Asura_Euler_3(const Asura_Matrix_3x3 &);
    Asura_Euler_3(float, float, float);
    Asura_Euler_3(const Asura_Euler_3 &);
    Asura_Euler_3();
    void operator+=(const Asura_Euler_3 &);
    void operator-=(const Asura_Euler_3 &);
    void operator*=(float);
    void operator/=(float);
    Asura_Euler_3 operator-(const Asura_Euler_3 &) const;
    Asura_Euler_3 operator-() const;
    Asura_Euler_3 operator+(const Asura_Euler_3 &) const;
    Asura_Euler_3 operator*(float) const;
    Asura_Euler_3 operator/(float) const;
    float operator[](unsigned int) const;
    float &operator[](unsigned int);
    void ToMatrix(Asura_Matrix_3x3 &) const;
    void FromMatrix(const Asura_Matrix_3x3 &);
    float MagnitudeSquared() const;
    void Zero();
};






namespace Asura_Maths {

const float Deg90 = Pi * 0.5f;
const float Deg180 = Pi;
const float Deg270 = Pi * 1.5f;
const float Deg360 = Pi * 2.0f;

const float DegToRadConstant = Pi / 180.0f;
const float RadToDegConstant = 180.0f / Pi;
}
class Asura_Quat {
public:
    float x;
    float y;
    float z;
    float w;
    Asura_Quat(const Asura_AMatrix3x3 &);
    Asura_Quat(const Asura_Matrix_3x3 &);
    Asura_Quat(const Asura_Euler_3 &);
    Asura_Quat(float, float, float, float);
    Asura_Quat();
    void Identity();
    void Invert();
    Asura_Quat operator*(const Asura_Quat &) const;
    Asura_Quat operator*(float) const;
    Asura_AVector3 RotateVector(const Asura_AVector3 &) const;
    Asura_Vector_3 RotateVector(const Asura_Vector_3 &) const;
    Asura_Quat operator-() const;
    Asura_Quat operator+(const Asura_Quat &) const;
    bool ApproximatelyEquals(const Asura_Quat &, float = 0.000001f) const;
    bool operator==(const Asura_Quat &) const;
    bool operator!=(const Asura_Quat &) const;
    float MagnitudeSquared() const;
    void ToMatrix(Asura_AMatrix3x3 &) const;
    void ToMatrix(Asura_Matrix_3x3 &) const;
    void ToEuler(Asura_Euler_3 &) const;
    void FromEuler(const Asura_Euler_3 &);
    void FromMatrix(const Asura_AMatrix3x3 &);
    void FromMatrix(const Asura_Matrix_3x3 &);
    void FromRotation(float, const Asura_AVector3 &);
    void FromRotation(float, const Asura_Vector_3 &);
    float ToRotation(Asura_AVector3 &) const;
    float ToRotation(Asura_Vector_3 &) const;
    void RotationFromAToB(const Asura_AVector3 &, const Asura_AVector3 &);
    void RotationFromAToB(const Asura_Vector_3 &, const Asura_Vector_3 &);
    void Normalise();
    float Dot(const Asura_Quat &) const;
    void Slerp(const Asura_Quat &, const Asura_Quat &, float);
    void Slerp(const Asura_Quat &, float);
    void NLerp(const Asura_Quat &, const Asura_Quat &, float);
    Asura_Quat ScaleRotation(float) const;
    bool AnyComponentIsNaN() const;
};





class Asura_Ranrot {
public:
    Asura_Ranrot();
    void Initialise(int iSeed);
    int GetInt();
    void GetState(int &iLow, int &iHigh);
    void SetState(int iLow, int iHigh);
private:
    int m_iHigh;
    int m_iLow;
};














class Asura_Random {
public:
    static void Initialise();
    static void Shutdown();
    static int GetInt(int, int);
    static int GetInt();
    static unsigned int GetIntU(unsigned int, unsigned int);
    static unsigned int GetIntU();
    static void SetSeed(int);
    static int GetSeededInt(int, int);
    static int GetSeededInt();
    static unsigned int GetSeededIntU(unsigned int, unsigned int);
    static unsigned int GetSeededIntU();
    static float GetFloat(float, float);
    static float GetFloat();
    static float GetSeededFloat(float, float);
    static float GetSeededFloat();
    static float GetNormalFloat();
    static void GetCurrentState(int &, int &);
    static void SetCurrentState(int, int);
    static Asura_RandomGenerator *GetSharedGenerator();
private:
    static Asura_RandomGenerator s_xSharedGenerator;
};



class Asura_Vector_2 {
public:
    union {
        struct {
            float x;
            float y;
        };
        float Element[2];
    };
    float operator[](unsigned int) const;
    float &operator[](unsigned int);
    float GetElement(unsigned int) const;
    void SetElement(unsigned int, float);
    Asura_Vector_2(float, float);
    Asura_Vector_2(const Asura_Vector_2 &);
    Asura_Vector_2();
    Asura_Vector_2 operator-(const Asura_Vector_2 &) const;
    Asura_Vector_2 operator-() const;
    Asura_Vector_2 operator+(const Asura_Vector_2 &) const;
    void operator+=(const Asura_Vector_2 &);
    void operator-=(const Asura_Vector_2 &);
    float operator*(const Asura_Vector_2 &) const;
    Asura_Vector_2 operator*(float) const;
    void operator*=(float);
    void operator/=(float);
    bool operator==(const Asura_Vector_2 &) const;
    bool operator!=(const Asura_Vector_2 &) const;
    Asura_Vector_2 &RandomDirection(Asura_RandomGenerator *);
    Asura_Vector_2 &RandomDirection();
    Asura_Vector_2 &RandomVector(Asura_RandomGenerator *);
    Asura_Vector_2 &RandomVector();
    Asura_Vector_2 ChooseRandomDirectionInSegment(const float, const float) const;
    Asura_Vector_2 ChooseRandomVectorInSegment(const float, const float, const float, const float) const;
    Asura_Vector_2 &RandomDirectionSeeded();
    Asura_Vector_2 &RandomVectorSeeded();
    Asura_Vector_2 ChooseRandomDirectionInSegmentSeeded(const float, const float) const;
    Asura_Vector_2 ChooseRandomVectorInSegmentSeeded(const float, const float, const float, const float) const;
    float Normalise();
    float Magnitude() const;
    float MagnitudeSquared() const;
    void Lerp(const Asura_Vector_2 &, const Asura_Vector_2 &, const float);
    void Lerp(const Asura_Vector_2 &, const float);
    void Zero();
};

class Asura_Bounding_Box {
public:
    union {
        struct {
            float MinX;
            float MaxX;
            float MinY;
            float MaxY;
            float MinZ;
            float MaxZ;
        };
        float m_fElement[6];
    };
    void Reset();
    void Set(const Asura_Bounding_Box &);
    void Set(const Asura_Vector_3 &);
    void SetToPoint(const Asura_Vector_3 &);
    bool IsValid() const;
    bool IsValidAndSensiblySized() const;
    void Grow(const float);
    void Shrink(const float);
    void Scale(const Asura_Vector_3 &);
    void Scale(const float);
    void Zero();
    Asura_Vector_3 CalculateCentre() const;
    Asura_Vector_3 CalculateExtents() const;
    float GetVolume() const;
    float GetSurfaceArea() const;
    bool Intersects(const Asura_Bounding_Box &, const Asura_Vector_3 &) const;
    bool Intersects(const Asura_Bounding_Box &) const;
    bool IntersectsSphere(const Asura_Vector_3 &, const float) const;
    bool DoesRayIntersect_NoDivisions(const Asura_Vector_3 &, const Asura_Vector_3 &, float &) const;
    bool DoesRayIntersect(const Asura_Vector_3 &, const Asura_Vector_3 &, float &) const;
    bool DoesRayIntersectVertDown(const Asura_Vector_3 &, float &) const;
    bool Contains(const Asura_Bounding_Box &) const;
    bool Contains(const Asura_Vector_3 &) const;
    void Displace(const Asura_Vector_3 &);
    float GetSqdMinDistFromBB(const Asura_Bounding_Box &) const;
    float GetSqdMinDistFromPoint(const Asura_Vector_3 &) const;
    void CalcMinVectorIntoBox(const Asura_Vector_3 &, Asura_Vector_3 &) const;
    bool operator==(const Asura_Bounding_Box &) const;
    bool operator!=(const Asura_Bounding_Box &) const;
    void FromOBB(const Asura_Bounding_Box &, const Asura_Matrix_3x3 &, bool);
    Asura_Bounding_Box Intersection(const Asura_Bounding_Box &) const;
    float CalculateRadius() const;
    Asura_Vector_3 GetMax() const;
    Asura_Vector_3 GetMin() const;
    Asura_Vector_3 GetNear(const Asura_Vector_3 &);
    Asura_Vector_3 GetFar(const Asura_Vector_3 &);
};

namespace Asura_Maths {
// addr: 0x013ED220
void OrientationFromDirection(Asura_Matrix_3x3 &, const Asura_Vector_3 &);

// addr: 0x00CA8560
bool RayIntersectsSphere(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, float, float * = NULL, bool = false);

// addr: 0x01E5F780
extern const Asura_Vector_2 ZeroVector2;
// addr: 0x01E5F788
extern const Asura_Vector_3 ZeroVector3;
// addr: 0x01E5F794
extern const Asura_Matrix_3x3 IdentityMatrix3x3;
extern const Asura_AMatrix3x3 IdentityAMatrix3x3;
void OrientationFromNormal(Asura_Matrix_3x3 &, const Asura_Vector_3 &);
void OrientationFromNormal(Asura_Matrix_3x3 &, const Asura_Vector_3 &, const Asura_Vector_3 &);
void OrientationFromNormalAndDirection(Asura_Matrix_3x3 &, const Asura_Vector_3 &, const Asura_Vector_3 &);
    // match: 0x01301840
    static inline float Lerp(const float fFrom, const float fTo, const float fWeight)
    {
        if (fFrom == fTo) {

            return fFrom;
        }
        if (fWeight <= 0.0f) {

            ASURA_ASSERT((fWeight == 0.0f), "Invalid weight specified for Lerp.");
            return fFrom;

        } else if (fWeight >= 1.0f) {

            ASURA_ASSERT((fWeight == 1.0f), "Invalid weight specified for Lerp.");
            return fTo;

        } else {

            const float fFromWeight = 1.0f - fWeight;


            return (fFrom * fFromWeight) + (fTo * fWeight);
        }
    }

}

class Asura_RandomGenerator {
public:
    Asura_RandomGenerator(int iSeed);
    Asura_RandomGenerator();
    void SetSeed(int iSeed);
    int GetInt(int iMin, int iMax);
    int GetInt();
    unsigned int GetIntU(unsigned int uMin, unsigned int uMax);
    unsigned int GetIntU();
    float GetFloat(float fMin, float fMax);
    float GetFloat();
    float GetNormalFloat();
    void GetCurrentState(int &iLow, int &iHigh);
    void SetCurrentState(int iLow, int iHigh);
private:
    int GetIntInternal();
    static unsigned int I2U(int);
    Asura_Ranrot m_xGenerator;
};






// match: 0x00BBE630
inline int Asura_Ranrot::GetInt()
{
    m_iHigh = (m_iHigh << 16) + (m_iHigh >> 16);
    m_iHigh += m_iLow;
    m_iLow += m_iHigh;

    return m_iHigh;
}

namespace Asura_Maths {
    // match: 0x00CFE170
    static inline int Lerp(const int iFrom, const int iTo, const float fWeight) { return static_cast<int>(Lerp(static_cast<float>(iFrom), static_cast<float>(iTo), fWeight)); }
    using ::LargeFloat;
    bool IsAngleInRange(float fAngle, float fAntiClockwiseBound, float fClockwiseBound, float *pfLerpParametric = NULL);
}
// match: 0x00CC6680
inline Asura_Ranrot::Asura_Ranrot() { Initialise(0); }
// match: 0x00CC66E0
inline void Asura_Ranrot::Initialise(int iSeed) { m_iLow = iSeed; m_iHigh = ~iSeed; }
// match: 0x00CC2F60
inline void Asura_Ranrot::GetState(int &iLow, int &iHigh) { iLow = m_iLow; iHigh = m_iHigh; }
// match: 0x01062850
inline void Asura_Ranrot::SetState(int iLow, int iHigh)
{
    m_iLow = iLow;
    m_iHigh = iHigh;
}











// match: 0x00CC6620
inline Asura_RandomGenerator::Asura_RandomGenerator() { m_xGenerator.Initialise(0); }
// match: 0x00DFF6A0
inline Asura_RandomGenerator::Asura_RandomGenerator(int iSeed) { m_xGenerator.Initialise(iSeed); }
// match: 0x01393C80
inline void Asura_RandomGenerator::SetSeed(int iSeed) { m_xGenerator.Initialise(iSeed); }























// match: 0x00CC2F00
inline void Asura_RandomGenerator::GetCurrentState(int &iLow, int &iHigh) { m_xGenerator.GetState(iLow, iHigh); }
// match: 0x010627F0
inline void Asura_RandomGenerator::SetCurrentState(int iLow, int iHigh) { m_xGenerator.SetState(iLow, iHigh); }
// match: 0x00BBE5E0
inline int Asura_RandomGenerator::GetIntInternal() { return m_xGenerator.GetInt(); }


// match: 0x00BBE6B0
inline unsigned int Asura_RandomGenerator::I2U(int i) { return static_cast<unsigned int>(i) >> 1; }






















// match: 0x00BBE530
inline unsigned int Asura_Random::GetIntU() { return s_xSharedGenerator.GetIntU(); }

// match: 0x00BF68C0
inline int Asura_Random::GetInt(int iMin, int iMax) { return s_xSharedGenerator.GetInt(iMin, iMax); }

// match: 0x00BF29E0
inline unsigned int Asura_Random::GetIntU(unsigned int uMin, unsigned int uMax) { return s_xSharedGenerator.GetIntU(uMin, uMax); }



// match: 0x01393C30
inline void Asura_Random::SetSeed(int iSeed) { s_xSharedGenerator.SetSeed(iSeed); }


// match: 0x01393CE0
inline int Asura_Random::GetSeededInt() { return GetInt(); }




// match: 0x00D79D90
inline int Asura_Random::GetSeededInt(int iMin, int iMax) { return Asura_Random::GetInt(iMin, iMax); }

// match: 0x00E1F2C0
inline unsigned int Asura_Random::GetSeededIntU(unsigned int uMin, unsigned int uMax) { return Asura_Random::GetIntU(uMin, uMax); }




// match: 0x00DA66B0
// Asura_Random::GetFloat
inline float Asura_Random::GetFloat() { return s_xSharedGenerator.GetFloat(); }

// match: 0x00BCA2C0
inline float Asura_Random::GetFloat(float fMin, float fMax) { return s_xSharedGenerator.GetFloat(fMin, fMax); }
// match: 0x00FFB130
inline float Asura_Vector_2::Magnitude() const
{
    return Asura_Maths::Sqrt(x * x + y * y);
}
// match: 0x013ED130
inline float Asura_Random::GetSeededFloat() { return GetFloat(); }
// match: 0x00E72D30
inline float Asura_Random::GetSeededFloat(float fMin, float fMax) { return Asura_Random::GetFloat(fMin, fMax); }




// match: 0x01486A40
inline float Asura_Random::GetNormalFloat() { return s_xSharedGenerator.GetNormalFloat(); }




// match: 0x01393E80
inline void Asura_Random::GetCurrentState(int &iLow, int &iHigh) { s_xSharedGenerator.GetCurrentState(iLow, iHigh); }

// match: 0x01393EE0
inline void Asura_Random::SetCurrentState(int iLow, int iHigh) { s_xSharedGenerator.SetCurrentState(iLow, iHigh); }


// match: 0x011882D0
inline Asura_RandomGenerator *Asura_Random::GetSharedGenerator() { return &s_xSharedGenerator; }






// match: 0x012E8370
inline int Asura_RandomGenerator::GetInt() { return GetIntInternal(); }
// match: 0x00BBE580
inline unsigned int Asura_RandomGenerator::GetIntU() { return I2U(GetIntInternal()); }












// match: 0x00E7E940
inline float &Asura_Vector_2::operator[](unsigned int u) { return Element[u]; }
// match: 0x00CF0560
inline float Asura_Vector_2::operator[](unsigned int u) const { return Element[u]; }


// match: 0x00C29E20
inline Asura_Vector_2::Asura_Vector_2() { }



















// match: 0x01218520
inline Asura_Vector_2 &Asura_Vector_2::RandomDirection() { return RandomDirection(Asura_Random::GetSharedGenerator()); }
// match: 0x01218580
inline Asura_Vector_2 &Asura_Vector_2::RandomVector() { return RandomVector(Asura_Random::GetSharedGenerator()); }



// match: 0x013ED4A0
inline Asura_Vector_2 &Asura_Vector_2::RandomDirectionSeeded() { return RandomDirection(); }


class Asura_Comp_Quat {
public:
    Asura_Comp_Quat(const Asura_Quat &);
    Asura_Comp_Quat();
    void ToQuat(Asura_Quat &) const;
    void FromQuat(const Asura_Quat &);
    unsigned int GetBits() const;
    void SetBits(unsigned int);
private:
    unsigned int m_uBits;
};








// match: 0x00CFED10
inline void Asura_Vector_2::Lerp(const Asura_Vector_2 &xTo, const float fWeight) { const float fFromWeight = 1.0f - fWeight; x = x * fFromWeight + xTo.x * fWeight; y = y * fFromWeight + xTo.y * fWeight; }







class Asura_Comp_Quat_Fast {
public:
    Asura_Comp_Quat_Fast(const Asura_Quat &);
    Asura_Comp_Quat_Fast();
    void ToQuat(Asura_Quat &) const;
    void FromQuat(const Asura_Quat &);
    unsigned int GetBits() const;
    void SetBits(unsigned int);
private:
    unsigned int m_uBits;
};




// match: 0x00B3BDB0
inline Asura_Vector_3::Asura_Vector_3() { }

class Asura_Complex {
public:
    Asura_Complex(float, float);
    Asura_Complex(const Asura_Complex &);
    Asura_Complex();
    Asura_Complex &operator=(const Asura_Complex &);
    float &operator[](unsigned int);
    float operator[](unsigned int) const;
    Asura_Complex &operator*=(const Asura_Complex &);
    Asura_Complex &operator+=(const Asura_Complex &);
    Asura_Complex &operator-=(const Asura_Complex &);
    Asura_Complex operator*(const Asura_Complex &) const;
    Asura_Complex operator+(const Asura_Complex &) const;
    Asura_Complex operator-(const Asura_Complex &) const;
    float GetR() const;
    float GetI() const;
    void Set(float, float);
    void SetR(float);
    void SetI(float);
    Asura_Complex &Conjugate();
    Asura_Complex GetConjugate() const;
    union {
        float m_afE[2];
        struct {
            float m_fR;
            float m_fI;
        };
    };
};


#include "Core/Asura_PlatformMaths.h"


// match: 0x01188270
inline Asura_Vector_3 &Asura_Vector_3::RandomDirection() { return RandomDirection(Asura_Random::GetSharedGenerator()); }
// match: 0x01311290
inline Asura_Vector_3 &Asura_Vector_3::RandomVector() { return RandomVector(Asura_Random::GetSharedGenerator()); }




















// match: 0x00BD6A00
inline float &Asura_Vector_3::operator[](unsigned int u) { return (&x)[u]; }
// match: 0x00B78E00
inline float Asura_Vector_3::operator[](unsigned int u) const { return (&x)[u]; }
// match: 0x00C71800
inline float Asura_Vector_3::GetElement(unsigned int u) const
{ return (&x)[u]; }
// match: 0x00CA94D0
inline void Asura_Vector_3::SetElement(unsigned int u, float f) { (&x)[u] = f; }
// match: 0x00B8A070
inline float Asura_Vector_3::GetX() const { return x; }
// match: 0x00B8A0B0
inline float Asura_Vector_3::GetY() const { return y; }
// match: 0x00B8A0F0
inline float Asura_Vector_3::GetZ() const { return z; }
// match: 0x00BBB280
inline void Asura_Vector_3::SetX(float fX) { x = fX; }
// match: 0x00B7CBD0
inline void Asura_Vector_3::SetY(float fY) { y = fY; }
// match: 0x00BBB2D0
inline void Asura_Vector_3::SetZ(float fZ) { z = fZ; }
// match: 0x010DA870
inline bool Asura_Vector_3::AnyComponentIsNaN() const
{

    return Asura_Maths::IsNaN(x) || Asura_Maths::IsNaN(y) || Asura_Maths::IsNaN(z); }
// match: 0x00BAB590
inline void Asura_Vector_3::Lerp(const Asura_Vector_3 &xTo, const float fWeight)
{
    const float fFromWeight = 1.0f - fWeight;


    x = x * fFromWeight + xTo.x * fWeight;
    y = y * fFromWeight + xTo.y * fWeight;
    z = z * fFromWeight + xTo.z * fWeight;
}


// match: 0x00D593F0
inline void Asura_Vector_3::Lerp(const Asura_Vector_3 &xFrom, const Asura_Vector_3 &xTo, const float fWeight)
{
    const float fFromWeight = 1.0f - fWeight;


    x = xFrom.x * fFromWeight + xTo.x * fWeight;
    y = xFrom.y * fFromWeight + xTo.y * fWeight;
    z = xFrom.z * fFromWeight + xTo.z * fWeight;
}

























// match: 0x00B3F7C0
inline Asura_Matrix_3x3::Asura_Matrix_3x3() { }
// match: 0x011487A0
inline Asura_Matrix_3x3::Asura_Matrix_3x3(float new_e11, float new_e12, float new_e13, float new_e21, float new_e22, float new_e23, float new_e31, float new_e32, float new_e33)
{
    e11 = new_e11;
    e12 = new_e12;
    e13 = new_e13;

    e21 = new_e21;
    e22 = new_e22;
    e23 = new_e23;

    e31 = new_e31;
    e32 = new_e32;
    e33 = new_e33;
}
// match: 0x00B70390
inline void Asura_Matrix_3x3::operator=(const Asura_Matrix_3x3 &xOtherMat)
{
    e11 = xOtherMat.e11;
    e12 = xOtherMat.e12;
    e13 = xOtherMat.e13;
    e21 = xOtherMat.e21;
    e22 = xOtherMat.e22;
    e23 = xOtherMat.e23;
    e31 = xOtherMat.e31;
    e32 = xOtherMat.e32;
    e33 = xOtherMat.e33;
}
// match: 0x00B75090
inline Asura_Matrix_3x3::Asura_Matrix_3x3(const Asura_Matrix_3x3 &xOther) {


    *this = xOther; }

// match: 0x01223630
inline float *Asura_Matrix_3x3::operator[](int iIdx)
{
    return Element[iIdx];
}
// match: 0x00B43E60
inline const float *Asura_Matrix_3x3::operator[](int iIdx) const
{
    return Element[iIdx];
}

// match: 0x00CC4B30
inline Asura_Vector_3 Asura_Matrix_3x3::GetColumn0() const { return Asura_Vector_3(e11, e21, e31); }
// match: 0x00CC4BB0
inline Asura_Vector_3 Asura_Matrix_3x3::GetColumn1() const { return Asura_Vector_3(e12, e22, e32); }
// match: 0x00B67B00
inline Asura_Vector_3 Asura_Matrix_3x3::GetColumn2() const { return Asura_Vector_3(e13, e23, e33); }
// match: 0x01582700
inline void Asura_Matrix_3x3::SetColumn0(const Asura_Vector_3 &xVec) { e11 = xVec.x; e21 = xVec.y; e31 = xVec.z; }
// match: 0x01582770
inline void Asura_Matrix_3x3::SetColumn1(const Asura_Vector_3 &xVec) { e12 = xVec.x; e22 = xVec.y; e32 = xVec.z; }
// match: 0x015827E0
inline void Asura_Matrix_3x3::SetColumn2(const Asura_Vector_3 &xVec) { e13 = xVec.x; e23 = xVec.y; e33 = xVec.z; }


// match: 0x00B9D6A0
inline void Asura_Matrix_3x3::Zero()
{
    e11 = e12 = e13 = e21 = e22 = e23 = e31 = e32 = e33 = 0.0f;
}

// match: 0x00C10950
inline bool Asura_Matrix_3x3::operator==(const Asura_Matrix_3x3 &xMat) const
{
    return e11 == xMat.e11 && e12 == xMat.e12 && e13 == xMat.e13 &&
           e21 == xMat.e21 && e22 == xMat.e22 && e23 == xMat.e23 &&
           e31 == xMat.e31 && e32 == xMat.e32 && e33 == xMat.e33;
}
// match: 0x00C108E0
inline bool Asura_Matrix_3x3::operator!=(const Asura_Matrix_3x3 &xMat) const {
    return !(*this == xMat);
}








// match: 0x015AD020
inline bool Asura_Matrix_3x3::AnyComponentIsNaN() const
{

    return GetColumn0().AnyComponentIsNaN() || GetColumn1().AnyComponentIsNaN() || GetColumn2().AnyComponentIsNaN(); }

















// match: 0x00BD9370
inline Asura_Euler_3::Asura_Euler_3() { }

// match: 0x00C134C0
inline Asura_Euler_3::Asura_Euler_3(const Asura_Euler_3 &xRhs)
{
    x = xRhs.x;
    y = xRhs.y;
    z = xRhs.z;
}
// match: 0x016B9510
inline Asura_Euler_3::Asura_Euler_3(const Asura_Matrix_3x3 &xMatrix)
{

    FromMatrix(xMatrix);
}












// match: 0x015020A0
// Asura_Euler_3::operator[]
inline float Asura_Euler_3::operator[](unsigned int u) const
{
    return Element[u];
}
// match: 0x00DB42C0
inline float &Asura_Euler_3::operator[](unsigned int u) { return Element[u]; }


// match: 0x00CFEE00
inline float Asura_Euler_3::MagnitudeSquared() const { return (x * x) + (y * y) + (z * z); }








// match: 0x00B3FDB0
inline Asura_Quat::Asura_Quat() { }


// match: 0x011FDA00
inline Asura_Quat::Asura_Quat(const Asura_Euler_3 &e) { FromEuler(e); }
// match: 0x00B88460
inline Asura_Quat::Asura_Quat(const Asura_Matrix_3x3 &m) { FromMatrix(m); }
// match: 0x00F1D250
inline Asura_Quat::Asura_Quat(const Asura_AMatrix3x3 &m) { FromMatrix(m); }








// match: 0x00E847E0
inline bool Asura_Quat::operator!=(const Asura_Quat &q) const { return !(*this == q); }






























// match: 0x00BAD2E0
inline void Asura_Quat::Slerp(const Asura_Quat &xInput2, float fDist)
{
    Asura_Quat xTempQuat = *this;




    Slerp(xTempQuat, xInput2, fDist);
}



// match: 0x012402E0
inline Asura_Comp_Quat::Asura_Comp_Quat() {}
// match: 0x01242B00
inline Asura_Comp_Quat::Asura_Comp_Quat(const Asura_Quat &xQuat) { FromQuat(xQuat); }



// match: 0x00C5E400
inline unsigned int Asura_Comp_Quat::GetBits() const { return m_uBits; }








// match: 0x00BBCE40
inline Asura_Comp_Quat_Fast::Asura_Comp_Quat_Fast() {}
// match: 0x00DD9F70
inline Asura_Comp_Quat_Fast::Asura_Comp_Quat_Fast(const Asura_Quat &xQuat) { FromQuat(xQuat); }



// match: 0x00C5E5A0
inline unsigned int Asura_Comp_Quat_Fast::GetBits() const { return m_uBits; }







class Asura_Bounding_Rectangle {
public:
    union {
        struct {
            float MinX;
            float MinY;
            float MaxX;
            float MaxY;
        };
        float m_fElement[4];
    };

    Asura_Bounding_Rectangle(const float, const float, const float, const float);

    // match: 0x00C0E630
    Asura_Bounding_Rectangle() {}


    void Reset();

    // match: 0x00C10410
    void Set(const float fMinX, const float fMinY, const float fMaxX, const float fMaxY)
    {
        MinX = fMinX;
        MinY = fMinY;
        MaxX = fMaxX;
        MaxY = fMaxY;
    }

    void Set(const Asura_Vector_2 &);
    bool Intersects(const Asura_Bounding_Rectangle &) const;
    void Clip(const Asura_Bounding_Rectangle &, const Asura_Bounding_Rectangle &);
    void Clip(const Asura_Bounding_Rectangle &);
    bool Contains(const Asura_Vector_2 &) const;
    Asura_Vector_2 CalculateCentre() const;
    float GetWidth() const;
    float GetHeight() const;
    void Displace(const Asura_Vector_2 &);

    // match: 0x00FD0B90
    bool operator==(const Asura_Bounding_Rectangle &xRect) const
    {

        return MinX == xRect.MinX && MinY == xRect.MinY && MaxX == xRect.MaxX && MaxY == xRect.MaxY;
    }
    void SetTopLeft(const float, const float);
    void SetTopLeft(const Asura_Vector_2 &);
    void SetBottomRight(const float, const float);
    // match: 0x00FD0B20
    bool operator!=(const Asura_Bounding_Rectangle &xRect) const
    {
        return !(*this == xRect);
    }
    void SetBottomRight(const Asura_Vector_2 &);
    void SetDimensions(const float, const float);
    void SetDimensions(const Asura_Vector_2 &);
    const Asura_Vector_2 GetDimension() const;
    // match: 0x00F9C0C0
    const Asura_Vector_2 GetTopLeft() const
    {
        return Asura_Vector_2(MinX, MinY);
    }




    // match: 0x00FAF9D0
    const Asura_Vector_2 GetBottomRight() const
    {
        return Asura_Vector_2(MaxX, MaxY);
    }






























    // match: 0x01329180
    Asura_Bounding_Rectangle operator*(const float fScalar) const
    {
        return Asura_Bounding_Rectangle(MinX * fScalar, MinY * fScalar, MaxX * fScalar, MaxY * fScalar);
    }
    // match: 0x01329240
    void operator*=(const float fScalar)
    {
        MinX *= fScalar;
        MinY *= fScalar;
        MaxX *= fScalar;
        MaxY *= fScalar;
    }
    // match: 0x01328BE0
    void Grow(const float fIncrease)
    {
        ASURA_ASSERT(( fIncrease >= 0.0f ), "Must grow by a +ve amount.");

        MinX -= fIncrease;
        MinY -= fIncrease;

        MaxX += fIncrease;
        MaxY += fIncrease;
    }
    // match: 0x01328770
    void Shrink(const float fDecrease)
    {
        ASURA_ASSERT(( fDecrease >= 0.0f ), "Must shrink by a +ve amount.");

        MinX += fDecrease;
        if (MinX > MaxX) {

            MinX = MaxX;
        }
        MinY += fDecrease;
        if (MinY > MaxY) {

            MinY = MaxY;
        }

        MaxX -= fDecrease;
        if (MinX > MaxX) {

            MaxX = MinX;
        }
        MaxY -= fDecrease;
        if (MinY > MaxY) {

            MaxY = MinY;
        }
    }
};

// match: 0x0171B400
inline Asura_Vector_2 Asura_Bounding_Rectangle::CalculateCentre() const
{
    return Asura_Vector_2((MinX + MaxX) * 0.5f, (MinY + MaxY) * 0.5f);
}

















// match: 0x00B43500
inline void Asura_Bounding_Box::SetToPoint(const Asura_Vector_3 &xPoint)
{
    MinX = MaxX = xPoint.x;
    MinY = MaxY = xPoint.y;
    MinZ = MaxZ = xPoint.z;
}

// match: 0x00D7EC00
inline bool Asura_Bounding_Box::IsValid() const
{

    return MinX <= MaxX && MinY <= MaxY && MinZ <= MaxZ;
}

// match: 0x00D7EAE0
inline bool Asura_Bounding_Box::IsValidAndSensiblySized() const
{
    const float fLimit = 20000.0f;




    return IsValid() && MinX > -fLimit && MinY > -fLimit && MinZ > -fLimit && MaxX < fLimit && MaxY < fLimit && MaxZ < fLimit;
}

// match: 0x00B4FB70
// stop: VC9 -ZI emits __LINE__Var for out-of-line inline; the target has the literal 1299, so Grow was defined in-class at line 1294 (Asura_Bounding_Box is at line 315 in shared PCH)
inline void Asura_Bounding_Box::Grow(const float fIncrease)
{
    ASURA_ASSERT(( fIncrease >= 0.0f ), "Asura_Bounding_Box::Grow - must grow by a +ve amount.");

    MinX = MinX - fIncrease;
    MinY = MinY - fIncrease;
    MinZ = MinZ - fIncrease;

    MaxX = MaxX + fIncrease;
    MaxY = MaxY + fIncrease;
    MaxZ = MaxZ + fIncrease;
}



// match: 0x013AA560
// stop: VC9 -ZI emits __LINE__Var for out-of-line inline; original defined Shrink in-class at line 1311 (Asura_Bounding_Box is at line 315 in shared PCH)
inline void Asura_Bounding_Box::Shrink(const float fDecrease)
{
    ASURA_ASSERT(( fDecrease >= 0.0f ), "Asura_Bounding_Box::Shrink - must shrink by a +ve amount.");

    MinX = MinX + fDecrease;
    if (MinX > MaxX) {

        MinX = MaxX;
    }
    MinY = MinY + fDecrease;
    if (MinY > MaxY) {

        MinY = MaxY;
    }
    MinZ = MinZ + fDecrease;
    if (MinZ > MaxZ) {

        MinZ = MaxZ;
    }

    MaxX = MaxX - fDecrease;
    if (MinX > MaxX) {

        MaxX = MinX;
    }
    MaxY = MaxY - fDecrease;
    if (MinY > MaxY) {

        MaxY = MinY;
    }
    MaxZ = MaxZ - fDecrease;
    if (MinZ > MaxZ) {

        MaxZ = MinZ;
    }
}
// match: 0x011FF3D0
// stop: VC9 -ZI emits __LINE__Var for out-of-line inline; the target has the constant 1350 (Asura_Bounding_Box is at line 315 in shared PCH)
inline void Asura_Bounding_Box::Scale(const float fScale)
{
    ASURA_ASSERT((fScale >= 0.0f), "Must scale by a +ve amount");

    MinX *= fScale;
    MinY *= fScale;
    MinZ *= fScale;

    MaxX *= fScale;
    MaxY *= fScale;
    MaxZ *= fScale;
}
// match: 0x00B78C70
// stop: VC9 -ZI emits __LINE__Var for out-of-line inline; original defined Scale in-class at line 1361 (Asura_Bounding_Box is at line 315 in shared PCH)
inline void Asura_Bounding_Box::Scale(const Asura_Vector_3 &xScale) {
    ASURA_ASSERT(((xScale[0] > 0.0f) && (xScale[1] > 0.0f) && (xScale[2] > 0.0f)), "Must scale by a +ve amount");

    MinX *= xScale[0];
    MinY *= xScale[1];
    MinZ *= xScale[2];

    MaxX *= xScale[0];
    MaxY *= xScale[1];
    MaxZ *= xScale[2];
}
// match: 0x00B4FCC0
inline void Asura_Bounding_Box::Zero() { MinX = MaxX = MinY = MaxY = MinZ = MaxZ = 0.0f; }




// match: 0x00CA7F70
inline float Asura_Bounding_Box::GetSurfaceArea() const
{
    const float fLength = MaxX - MinX;
    const float fWidth = MaxZ - MinZ;
    const float fHeight = MaxY - MinY;

    return (fLength * fWidth + fHeight * fWidth + fLength * fHeight) * 2.0f;
}
















// match: 0x00FCE420
// stop: SHARED REFERENT module-local LargeFloat copy (tool gap)
inline void Asura_Bounding_Rectangle::Reset()
{

    MinX = LargeFloat;
    MinY = LargeFloat;

    MaxX = -LargeFloat;
    MaxY = -LargeFloat;
}
// match: 0x00EA3800
inline bool Asura_Bounding_Box::operator==(const Asura_Bounding_Box &xBB) const
{

    return MinX == xBB.MinX && MinY == xBB.MinY && MinZ == xBB.MinZ && MaxX == xBB.MaxX && MaxY == xBB.MaxY && MaxZ == xBB.MaxZ;
}
// match: 0x00EA3790
inline bool Asura_Bounding_Box::operator!=(const Asura_Bounding_Box &xBB) const
{
    return !(*this == xBB);
}
// match: 0x01023B10
inline Asura_Bounding_Box Asura_Bounding_Box::Intersection(const Asura_Bounding_Box &b) const
{
    Asura_Bounding_Box result = b;
    if (result.MaxX > MaxX) { result.MaxX = MaxX; }
    if (result.MaxY > MaxY) { result.MaxY = MaxY; }
    if (result.MaxZ > MaxZ) { result.MaxZ = MaxZ; }

    if (result.MinX < MinX) { result.MinX = MinX; }
    if (result.MinY < MinY) { result.MinY = MinY; }
    if (result.MinZ < MinZ) { result.MinZ = MinZ; }



    if (result.MinX > result.MaxX || result.MinY > result.MaxY || result.MinZ > result.MaxZ) {

        result.MinX = MinX; result.MaxX = result.MinX;
        result.MinY = MinY; result.MaxY = result.MinY;
        result.MinZ = MinZ; result.MaxZ = result.MinZ; }

    return result;
}
// match: 0x00B80720
inline float Asura_Bounding_Box::CalculateRadius() const
{
    return CalculateExtents().Magnitude() * 0.5f;
}
// match: 0x00B72C40
inline Asura_Vector_3 Asura_Bounding_Box::GetMax() const { return Asura_Vector_3(MaxX, MaxY, MaxZ); }
// match: 0x00B72CC0
inline Asura_Vector_3 Asura_Bounding_Box::GetMin() const { return Asura_Vector_3(MinX, MinY, MinZ); }

















class Asura_HermiteSpline {
public:

    // match: 0x00DA3440
    void Recalculate(const Asura_Vector_3 &xPos0, const Asura_Vector_3 &xPos1, const Asura_Vector_3 &xVel0, const Asura_Vector_3 &xVel1)
    {




        m_xA = xPos0 * 2.0f + xPos1 * -2.0f + xVel0 + xVel1;
        m_xB = xPos0 * -3.0f + xPos1 * 3.0f + xVel0 * -2.0f - xVel1;
        m_xC = xVel0;
        m_xD = xPos0;
    }


    // match: 0x00DA35E0
    void GetPosition(float fTime, Asura_Vector_3 &xOutput) const
    {
        ASURA_ASSERT(fTime >= 0.0f && fTime <= 1.0f, "cubic spline parameter out of range");
        float fTime2 = fTime * fTime;
        float fTime3 = fTime2 * fTime;
        xOutput = m_xA * fTime3 + m_xB * fTime2 + m_xC * fTime + m_xD;
    }

    // match: 0x00DA3770
    void GetVelocity(float fTime, Asura_Vector_3 &xVelOutput) const {
        ASURA_ASSERT(fTime >= 0.0f && fTime <= 1.0f, "cubic spline parameter out of range");



        float fTime2 = fTime * fTime;
        xVelOutput = m_xA * (fTime2 * 3.0f) + m_xB * (fTime * 2.0f) + m_xC;
    }
private:

    Asura_Vector_3 m_xA;
    Asura_Vector_3 m_xB;
    Asura_Vector_3 m_xC;
    Asura_Vector_3 m_xD;
};








// match: 0x013212B0
inline Asura_Complex::Asura_Complex() { }
// match: 0x013212F0
inline Asura_Complex::Asura_Complex(const Asura_Complex &xOther) : m_fR(xOther.m_fR), m_fI(xOther.m_fI) { }
// match: 0x01321350
inline Asura_Complex::Asura_Complex(float fR, float fI) : m_fR(fR), m_fI(fI) { }
// match: 0x013216C0
inline Asura_Complex &Asura_Complex::operator=(const Asura_Complex &xOther)
{
    m_fR = xOther.m_fR;
    m_fI = xOther.m_fI;
    return *this;
}


// match: 0x00C722E0
inline bool Asura_Bounding_Box::Intersects(const Asura_Bounding_Box &b) const
{

    if (MaxX >= b.MinX && b.MaxX >= MinX && MaxY >= b.MinY && b.MaxY >= MinY && MaxZ >= b.MinZ && b.MaxZ >= MinZ) {

        return true;
    } else {
        return false;
    }
}

// match: 0x013213B0
inline float Asura_Complex::GetR() const { return m_fR; }
// match: 0x013213F0
inline float Asura_Complex::GetI() const { return m_fI; }
// match: 0x01321430
inline void Asura_Complex::SetR(float fR) { m_fR = fR; }
// match: 0x01321480
inline void Asura_Complex::SetI(float fI) { m_fI = fI; }
// match: 0x01322760
inline Asura_Complex &Asura_Complex::Conjugate() { m_fI = -m_fI; return *this; }
// match: 0x013227C0
inline Asura_Complex Asura_Complex::GetConjugate() const { return Asura_Complex(m_fR, -m_fI); }




















class Asura_SphericalHarmonics_Order3 {
    enum { NUMBER_OF_TERMS = 9 };
public:


    // match: 0x01329CC0
    void Zero()
    {
        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            m_afCoefficient[u] = 0.0f;
        }
    }
    // match: 0x01329D30
    bool IsZero() const
    {
        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            if (m_afCoefficient[u] != 0.0f) { return false; }
        }
        return true;
    }
    // match: 0x01329F70
    bool operator==(const Asura_SphericalHarmonics_Order3 &xOther) const
    {
        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            if (m_afCoefficient[u] != xOther.m_afCoefficient[u]) { return false; }
        }
        return true;
    }

    bool operator!=(const Asura_SphericalHarmonics_Order3 &) const;




    // match: 0x0132AF60
    float EvaluateInDirection(const Asura_Vector_3 &xNormal) const
    {
        float f;

        f = m_afCoefficient[0];
        f += m_afCoefficient[1] * xNormal.x;
        f += m_afCoefficient[2] * xNormal.y;
        f += m_afCoefficient[3] * xNormal.z;
        f += m_afCoefficient[4] * xNormal.x * xNormal.y;
        f += m_afCoefficient[5] * xNormal.y * xNormal.z;
        f += m_afCoefficient[6] * xNormal.x * xNormal.z;
        f += m_afCoefficient[7] * (3.0f * xNormal.z * xNormal.z - 1.0f);
        f += m_afCoefficient[8] * (xNormal.x * xNormal.x - xNormal.y * xNormal.y);

        return f;
    }
    // match: 0x0132ACE0
    float GetZerothOrderOcclusionTerm() const
    {
        return m_afCoefficient[0];
    }


    // match: 0x0132B3C0
    float Integrate(const Asura_SphericalHarmonics_Order3 &xSH) const
    {
        float fIntegral = 0.0f;

        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            fIntegral += xSH.m_afCoefficient[u] * m_afCoefficient[u];
        }

        return fIntegral;
    }

    // match: 0x0132A980
    void AddSampleForDirection(const float fSample, const Asura_Vector_3 &xNormal)
    {
        m_afCoefficient[0] += fSample;
        m_afCoefficient[1] += fSample * xNormal.x;
        m_afCoefficient[2] += fSample * xNormal.y;
        m_afCoefficient[3] += fSample * xNormal.z;
        m_afCoefficient[4] += fSample * xNormal.x * xNormal.y;
        m_afCoefficient[5] += fSample * xNormal.y * xNormal.z;
        m_afCoefficient[6] += fSample * xNormal.x * xNormal.z;
        m_afCoefficient[7] += fSample * (3.0f * xNormal.z * xNormal.z - 1.0f);
        m_afCoefficient[8] += fSample * (xNormal.x * xNormal.x - xNormal.y * xNormal.y);

    }

    // match: 0x0132B9D0
    void ScaleCoefficientsForNSamples(const float fNumberOfSamples)
    {
        float fScale = 1.0f / fNumberOfSamples;

        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            m_afCoefficient[u] *= fScale;
        }
    }

    void ScaleCoefficientsForIrradiance();






















































    // match: 0x0132BCC0
    Asura_SphericalHarmonics_Order3 &operator+=(const Asura_SphericalHarmonics_Order3 &xOther)
    {
        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            m_afCoefficient[u] += xOther.m_afCoefficient[u];
        }
        return *this;
    }
    // match: 0x0132BF30
    Asura_SphericalHarmonics_Order3 &operator*=(const Asura_SphericalHarmonics_Order3 &xOther)
    {


        float fCoeff0 = m_afCoefficient[0] * xOther.m_afCoefficient[0];
        float fCoeff1 = xOther.m_afCoefficient[0] * m_afCoefficient[1] + m_afCoefficient[0] * xOther.m_afCoefficient[1];
        float fCoeff2 = xOther.m_afCoefficient[0] * m_afCoefficient[2] + m_afCoefficient[0] * xOther.m_afCoefficient[2];
        float fCoeff3 = xOther.m_afCoefficient[0] * m_afCoefficient[3] + m_afCoefficient[0] * xOther.m_afCoefficient[3];

        m_afCoefficient[0] = fCoeff0;
        m_afCoefficient[1] = fCoeff1;
        m_afCoefficient[2] = fCoeff2;
        m_afCoefficient[3] = fCoeff3;


        return *this;
    }
    // match: 0x0132BA60
    void Scale(float f)
    {
        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            m_afCoefficient[u] *= f;
        }
    }
    // match: 0x0132C560
    float operator[](unsigned int u) const
    {
        return m_afCoefficient[u];
    }
    // match: 0x01329DB0
    float &operator[](unsigned int u)
    {
        return m_afCoefficient[u];
    }
private:

    float m_afCoefficient[NUMBER_OF_TERMS];
};



class Asura_IntVector_2 {
public:
    union {
        struct {
            int iX;
            int iY;
        };
        int iElement[2];
    };

    int operator[](unsigned int) const;
    int &operator[](unsigned int);
    Asura_IntVector_2(int, int);
    Asura_IntVector_2(const Asura_IntVector_2 &);
    // match: 0x00D691F0
    Asura_IntVector_2() { }
    Asura_IntVector_2 operator*(int) const;
    Asura_IntVector_2 operator+(const Asura_IntVector_2 &) const;
    void operator+=(const Asura_IntVector_2 &);
    Asura_IntVector_2 operator-(const Asura_IntVector_2 &) const;
    void operator-=(const Asura_IntVector_2 &);
    void operator*=(int);
    void operator/=(int);
    bool operator==(const Asura_IntVector_2 &) const;
    bool operator!=(const Asura_IntVector_2 &) const;
    void Zero();
};
// match: 0x012F21C0
inline int &Asura_IntVector_2::operator[](unsigned int u) { return iElement[u]; }
// match: 0x00CC6390
inline Asura_IntVector_2::Asura_IntVector_2(int x0, int y0) { iX = x0; iY = y0; }
// match: 0x012F2610
inline Asura_IntVector_2 Asura_IntVector_2::operator*(int iScale) const
{
    return Asura_IntVector_2(iX * iScale, iY * iScale);
}
// match: 0x012F2B50
inline Asura_IntVector_2 Asura_IntVector_2::operator+(const Asura_IntVector_2 &v) const
{
    return Asura_IntVector_2(iX + v.iX, iY + v.iY);
}
// match: 0x012F2DD0
inline void Asura_IntVector_2::operator+=(const Asura_IntVector_2 &v) {
    iX += v.iX;
    iY += v.iY;
}
// match: 0x012F3280
inline Asura_IntVector_2 Asura_IntVector_2::operator-(const Asura_IntVector_2 &v) const
{
    return Asura_IntVector_2(iX - v.iX, iY - v.iY);
}
// match: 0x012F34A0
inline void Asura_IntVector_2::operator-=(const Asura_IntVector_2 &v) {
    iX -= v.iX;
    iY -= v.iY;
}
// match: 0x012F3840
inline void Asura_IntVector_2::operator*=(int i)
{
    iX *= i;
    iY *= i;
}
// match: 0x012F3A30
inline void Asura_IntVector_2::operator/=(int i) {
    iX /= i;
    iY /= i;
}
// match: 0x012F3BF0
inline bool Asura_IntVector_2::operator==(const Asura_IntVector_2 &v) const
{
    return iX == v.iX && iY == v.iY;
}
// match: 0x012F2680
inline bool Asura_IntVector_2::operator!=(const Asura_IntVector_2 &v) const
{
    return iX != v.iX || iY != v.iY;
}

namespace Asura_Maths {
// addr: 0x01A488A4
extern const Asura_IntVector_2 ZeroIntVector2;
}













namespace Asura_Maths {
// match: 0x01301FF0
static inline bool IsPowerOf2(unsigned int u)
{
    return ((u - 1) & u) == 0;
}
// match: 0x013027F0
static inline unsigned int Power(unsigned int x, unsigned int y)
{
    unsigned int uResult = 1;
    while (y) {
        if (y & 1) {
            uResult *= x;
        }
        y >>= 1;
        x *= x;
    }
    return uResult;
}

}
// match: 0x00BAD560
inline Asura_Quat Asura_Quat::ScaleRotation(float fScale) const
{
    Asura_Quat xResult;

    xResult.NLerp(Asura_Maths::IdentityQuat, *this, fScale);
    return xResult;
}




// match: 0x00BD6B10
inline bool Asura_Bounding_Box::DoesRayIntersect_NoDivisions(const Asura_Vector_3 &xAlpha, const Asura_Vector_3 &xOneOverBeta, float &fDistance) const
{
    float fMax = fDistance;
    fDistance = 0.0f;



    const Asura_Vector_3 xMin(MinX, MinY, MinZ);
    const Asura_Vector_3 xMax(MaxX, MaxY, MaxZ);


    for (int i = 0; i < 3; ++i) {

        const float fOneOverBeta = xOneOverBeta[i];

        if (fOneOverBeta != 0.0f) {


            float fDist1 = (xMin[i] - xAlpha[i]) * fOneOverBeta;
            float fDist2 = (xMax[i] - xAlpha[i]) * fOneOverBeta;


            Asura_Maths::Sort(fDist1, fDist2);

            fDistance = Asura_Maths::Max(fDist1, fDistance);
            fMax = Asura_Maths::Min(fDist2, fMax);


            if (fDistance > fMax) {

                return false;
            }
        } else {

            if (xAlpha[i] < xMin[i] || xAlpha[i] > xMax[i]) {

                return false;
            }
        }
    }
    return true;
}






















// match: 0x013B6760
inline bool Asura_Bounding_Box::DoesRayIntersectVertDown(const Asura_Vector_3 &xRayOrigin, float &fDistance) const
{
    if (xRayOrigin.x >= MinX &&
        xRayOrigin.x <= MaxX &&
        xRayOrigin.z >= MinZ &&
        xRayOrigin.z <= MaxZ &&
        xRayOrigin.y <= MaxY &&
        xRayOrigin.y + fDistance >= MinY) {

        fDistance = Asura_Maths::Max(0.0f, MinY - xRayOrigin.y);
        return true;
    }
    return false;
}

namespace Asura_Maths {
// match: 0x00B6AFE0
template <typename T>
inline T ClampToRange(const T &tValue, const T &tMin, const T &tMax)
{
    ASURA_ASSERT(tMin <= tMax, "Invalid parameters passed to ClampToRange. Behaviour is undefined");
    return Min(Max(tValue, tMin), tMax);
}
// match: 0x01334280
template <typename T>
inline T SmoothStep(const T &tValue, const T &tMin, const T &tMax)
{
    return (ClampToRange(tValue, tMin, tMax) - tMin) / (tMax - tMin);
}

// match: 0x01239450
template <class T>
inline void Sort(T &tA, T &tB)
{
    T tTemp = tA;
    tA = Min(tA, tB);
    tB = Max(tTemp, tB);
}
// match: 0x00C6D7B0
template <typename T>
inline void Swap(T &tA, T &tB)
{
    const T tTemp = tA;
    tA = tB;
    tB = tTemp;
}
}

namespace Asura_Maths {
// addr: 0x00CA8DE0
bool RayIntersectsBoundingBox(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Bounding_Box &xBox,
    float *pfDistance, Asura_Vector_3 *pxHitPosition, bool *pbInside, Asura_Vector_3 *pxNormal);

// addr: 0x00CA9520
bool RayIntersectsBoundingBox_AllowInside(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection, const Asura_Bounding_Box &xBox,
    float *pfDistance, Asura_Vector_3 *pxHitPosition, bool *pbInside, Asura_Vector_3 *pxNormal);

// addr: 0x00CAA430
bool RayIntersectsCylinder(const Asura_Vector_3 &xRayOrigin, const Asura_Vector_3 &xRayDirection,
    const Asura_Vector_3 &xCylinderStart, const Asura_Vector_3 &xCylinderVector,
    const float fCylinderRadius, float *pfDistance, int *piHitFace);

template <class T>
void GetNearestPointOnLineSegment(const T &xLineStart, const T &xLineEnd, const T &xPoint, T &xNearestPoint);

// match: 0x01471000
template <class T>
inline void ResolveToPlane(const T &xPlaneNormal, const T &xVectorIn, T &xVectorOut)
{
    const float fVectorInLength = xVectorIn.Magnitude();
    xVectorOut = xVectorIn ^ xPlaneNormal;
    xVectorOut = xPlaneNormal ^ xVectorOut;
    xVectorOut.Normalise();
    xVectorOut *= fVectorInLength;
}
}

namespace Asura_Maths {
// match: 0x00B50510
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
template <typename T>
void CalcCatmullRomPosition(const T &xP0, const T &xP1, const T &xP2, const T &xP3, const float fLerpValue,
    const bool bStraightBefore, const bool bStraight, const bool bStraightAfter, T &xOutput) {
    ASURA_ASSERT(0.0f <= fLerpValue && fLerpValue <= 1.0f, "CalcCatmullRomPosition - interpolation parameter out of range");

    if (bStraight) {
        // interpolate linearly
        xOutput = xP1 * (1.0f - fLerpValue) + xP2 * fLerpValue;
        return;
    }

    const float fLerpSquared = fLerpValue * fLerpValue;
    const float fLerpCubed = fLerpSquared * fLerpValue;

    if (bStraightBefore) {

        if (bStraightAfter) {
            xOutput =
                xP0 * (-0.5f * fLerpCubed + fLerpSquared - 0.5f * fLerpValue) +
                xP1 * (2.5f * fLerpCubed - 4.0f * fLerpSquared + 0.5f * fLerpValue + 1.0f) +
                xP2 * (-2.5f * fLerpCubed + 3.5f * fLerpSquared) +
                xP3 * (0.5f * fLerpCubed - 0.5f * fLerpSquared);
        } else {
            xOutput =
                xP0 * (-0.5f * fLerpCubed + fLerpSquared - 0.5f * fLerpValue) +
                xP1 * (2.0f * fLerpCubed - 3.5f * fLerpSquared + 0.5f * fLerpValue + 1.0f) +
                xP2 * (-2.0f * fLerpCubed + 3.0f * fLerpSquared) +
                xP3 * (0.5f * fLerpCubed - 0.5f * fLerpSquared);
        }
    } else {
        if (bStraightAfter) {
            xOutput =
                xP0 * (-0.5f * fLerpCubed + fLerpSquared - 0.5f * fLerpValue) +
                xP1 * (2.0f * fLerpCubed - 3.0f * fLerpSquared + 1.0f) +
                xP2 * (-2.0f * fLerpCubed + 2.5f * fLerpSquared + 0.5f * fLerpValue) +
                xP3 * (0.5f * fLerpCubed - 0.5f * fLerpSquared);
        } else {
            xOutput =
                xP0 * (-0.5f * fLerpCubed + fLerpSquared - 0.5f * fLerpValue) +
                xP1 * (1.5f * fLerpCubed - 2.5f * fLerpSquared + 1.0f) +
                xP2 * (-1.5f * fLerpCubed + 2.0f * fLerpSquared + 0.5f * fLerpValue) +
                xP3 * (0.5f * fLerpCubed - 0.5f * fLerpSquared);
        }
    }
}
}





namespace Asura_Maths {

// match: 0x00DF1E70
template <typename T>
void CalcCatmullRomTangent(const T &xP0, const T &xP1, const T &xP2, const T &xP3, const float fLerpValue, const bool bStraightBefore, const bool bStraight, const bool bStraightAfter, T &xOutput) {
    ASURA_ASSERT(0.0f <= fLerpValue && fLerpValue <= 1.0f, "CalcCatmullRomTangent - interpolation parameter out of range");

    if (bStraight) {

        xOutput = xP2 - xP1;
        return;
    }

    const float fLerpSquared = fLerpValue * fLerpValue;

    if (bStraightBefore) {

        if (bStraightAfter) {

            xOutput =
                xP0 * (-1.5f * fLerpSquared + 2.0f * fLerpValue - 0.5f) +
                xP1 * (7.5f * fLerpSquared - 8.0f * fLerpValue + 0.5f) +
                xP2 * (-7.5f * fLerpSquared + 7.0f * fLerpValue) +
                xP3 * (1.5f * fLerpSquared - fLerpValue);

        } else {

            xOutput =
                xP0 * (-1.5f * fLerpSquared + 2.0f * fLerpValue - 0.5f) +
                xP1 * (6.0f * fLerpSquared - 7.0f * fLerpValue + 0.5f) +
                xP2 * (-6.0f * fLerpSquared + 6.0f * fLerpValue) +
                xP3 * (1.5f * fLerpSquared - fLerpValue);
        }

    } else if (bStraightAfter) {

        xOutput =
            xP0 * (-1.5f * fLerpSquared + 2.0f * fLerpValue - 0.5f) +
            xP1 * (6.0f * fLerpSquared - 6.0f * fLerpValue) +
            xP2 * (-6.0f * fLerpSquared + 5.0f * fLerpValue + 0.5f) +
            xP3 * (1.5f * fLerpSquared - fLerpValue);

    } else {

        xOutput =
            xP0 * (-1.5f * fLerpSquared + 2.0f * fLerpValue - 0.5f) +
            xP1 * (4.5f * fLerpSquared - 5.0f * fLerpValue) +
            xP2 * (-4.5f * fLerpSquared + 4.0f * fLerpValue + 0.5f) +
            xP3 * (1.5f * fLerpSquared - fLerpValue);
    }
}
}































































class Asura_RGBA;

class Asura_SphericalHarmonics_Order2_RGB {
    friend class Asura_Chunk_Stream;
    enum { NUMBER_OF_TERMS = 4, NUMBER_OF_COEFFICIENTS = 12 };
public:
    // match: 0x0132C4A0
    void Set(const Asura_SphericalHarmonics_Order3 &xR, const Asura_SphericalHarmonics_Order3 &xG, const Asura_SphericalHarmonics_Order3 &xB)
    {
        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            m_afRedCoefficients[u] = xR[u];
            m_afGreenCoefficients[u] = xG[u];
            m_afBlueCoefficients[u] = xB[u];
        }
    }
    // match: 0x0101E9B0
    void ScaledAdd(const Asura_SphericalHarmonics_Order2_RGB &xAdd, const float fScale)
    {
        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            m_afRedCoefficients[u] += xAdd.m_afRedCoefficients[u] * fScale;
            m_afGreenCoefficients[u] += xAdd.m_afGreenCoefficients[u] * fScale;
            m_afBlueCoefficients[u] += xAdd.m_afBlueCoefficients[u] * fScale;
        }
    }
    // match: 0x0101EAB0
    void Scale(const float fScale)
    {
        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            m_afRedCoefficients[u] *= fScale;
            m_afGreenCoefficients[u] *= fScale;
            m_afBlueCoefficients[u] *= fScale;
        }
    }

    // match: 0x00B79BE0
    void Zero()
    {
        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            m_afRedCoefficients[u] = 0.0f;
            m_afGreenCoefficients[u] = 0.0f;
            m_afBlueCoefficients[u] = 0.0f;
        }
    }
    void ScaleCoefficients(float, float);
    // match: 0x0101F5D0
    Asura_SphericalHarmonics_Order2_RGB &operator+=(const Asura_SphericalHarmonics_Order2_RGB &xOther)
    {
        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            m_afRedCoefficients[u] += xOther.m_afRedCoefficients[u];
            m_afGreenCoefficients[u] += xOther.m_afGreenCoefficients[u];
            m_afBlueCoefficients[u] += xOther.m_afBlueCoefficients[u];
        }
        return *this;
    }
    // match: 0x0101FBB0
    void AddSampleForDirection(const float fR, const float fG, const float fB, const Asura_Vector_3 &xNormal)
    {
        m_afRedCoefficients[0] += fR;
        m_afRedCoefficients[1] += fR * xNormal.x;
        m_afRedCoefficients[2] += fR * xNormal.y;
        m_afRedCoefficients[3] += fR * xNormal.z;

        m_afGreenCoefficients[0] += fG;
        m_afGreenCoefficients[1] += fG * xNormal.x;
        m_afGreenCoefficients[2] += fG * xNormal.y;
        m_afGreenCoefficients[3] += fG * xNormal.z;

        m_afBlueCoefficients[0] += fB;
        m_afBlueCoefficients[1] += fB * xNormal.x;
        m_afBlueCoefficients[2] += fB * xNormal.y;
        m_afBlueCoefficients[3] += fB * xNormal.z;

    }

    // match: 0x0101ECB0
    void ScaleCoefficientsForIrradiance()
    {
        const float fConst1 = 4.0f / 17.0f;
        const float fConst2 = 8.0f / 17.0f;

        m_afRedCoefficients[0] *= fConst1;
        m_afRedCoefficients[1] *= fConst2;
        m_afRedCoefficients[2] *= fConst2;
        m_afRedCoefficients[3] *= fConst2;

        m_afGreenCoefficients[0] *= fConst1;
        m_afGreenCoefficients[1] *= fConst2;
        m_afGreenCoefficients[2] *= fConst2;
        m_afGreenCoefficients[3] *= fConst2;

        m_afBlueCoefficients[0] *= fConst1;
        m_afBlueCoefficients[1] *= fConst2;
        m_afBlueCoefficients[2] *= fConst2;
        m_afBlueCoefficients[3] *= fConst2;
    }

    // match: 0x0101EB80
    float &operator[](unsigned int u)
    {
        return m_afCoefficient[u];
    }









    float operator[](unsigned int) const;
    // match: 0x0132D8A0
    void RotateToModelspace(const Asura_Matrix_3x3 &xOri)
    {
        float fX, fY, fZ;
        // guess: each channel's six operations have one line entry.
#define ASURA_ROTATE_SH_CHANNEL(coeff) \
    fX = xOri.e11 * coeff[1] + xOri.e21 * coeff[2] + xOri.e31 * coeff[3]; \
    fY = xOri.e12 * coeff[1] + xOri.e22 * coeff[2] + xOri.e32 * coeff[3]; \
    fZ = xOri.e13 * coeff[1] + xOri.e23 * coeff[2] + xOri.e33 * coeff[3]; \
    coeff[1] = fX; \
    coeff[2] = fY; \
    coeff[3] = fZ


        ASURA_ROTATE_SH_CHANNEL(m_afRedCoefficients);
        ASURA_ROTATE_SH_CHANNEL(m_afGreenCoefficients);
        ASURA_ROTATE_SH_CHANNEL(m_afBlueCoefficients);
#undef ASURA_ROTATE_SH_CHANNEL

    }
    bool operator==(const Asura_SphericalHarmonics_Order2_RGB &) const;





    // match: 0x0132DE60
    void GetBrightestDirection(Asura_Vector_3 &xDirection) const
    {
        xDirection.x = m_afRedCoefficients[1] + m_afGreenCoefficients[1] + m_afBlueCoefficients[1];
        xDirection.y = m_afRedCoefficients[2] + m_afGreenCoefficients[2] + m_afBlueCoefficients[2];
        xDirection.z = m_afRedCoefficients[3] + m_afGreenCoefficients[3] + m_afBlueCoefficients[3];
        xDirection.Normalise();
    }


    void EvaluateInDirection(const Asura_Vector_3 &, Asura_RGBA &) const;

    // match: 0x0132E420
    void Colourise(const float fR, const float fG, const float fB, float fLerp)
    {
        fLerp = Asura_Maths::ClampToRange(fLerp, 0.0f, 1.0f);

        const float fOneMinusLerp = 1.0f - fLerp;

        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            float fMonochromaticCoefficient = 0.3f * m_afRedCoefficients[u] + 0.59f * m_afGreenCoefficients[u] + 0.11f * m_afBlueCoefficients[u];

            fMonochromaticCoefficient *= fLerp;

            m_afRedCoefficients[u] = m_afRedCoefficients[u] * fOneMinusLerp + fMonochromaticCoefficient * fR;
            m_afGreenCoefficients[u] = m_afGreenCoefficients[u] * fOneMinusLerp + fMonochromaticCoefficient * fG;
            m_afBlueCoefficients[u] = m_afBlueCoefficients[u] * fOneMinusLerp + fMonochromaticCoefficient * fB;
        }

    }

    // match: 0x011EB120
    void Desaturate(float fDesaturation)
    {
        float fLerp = Asura_Maths::ClampToRange(fDesaturation, 0.0f, 1.0f);

        if (fLerp == 0.0f) { return; }

        const float fOneMinusLerp = 1.0f - fLerp;

        for (unsigned int u = 0; u < NUMBER_OF_TERMS; ++u) {

            float fMonochromaticCoefficient = 0.3f * m_afRedCoefficients[u] + 0.59f * m_afGreenCoefficients[u] + 0.11f * m_afBlueCoefficients[u];

            fMonochromaticCoefficient *= fLerp;

            m_afRedCoefficients[u] = m_afRedCoefficients[u] * fOneMinusLerp + fMonochromaticCoefficient;
            m_afGreenCoefficients[u] = m_afGreenCoefficients[u] * fOneMinusLerp + fMonochromaticCoefficient;
            m_afBlueCoefficients[u] = m_afBlueCoefficients[u] * fOneMinusLerp + fMonochromaticCoefficient;
        }

    }
    union {
        struct {
            float m_afRedCoefficients[NUMBER_OF_TERMS];
            float m_afGreenCoefficients[NUMBER_OF_TERMS];
            float m_afBlueCoefficients[NUMBER_OF_TERMS];
        };
        float m_afCoefficient[NUMBER_OF_COEFFICIENTS];
    };
};








// match: 0x014D9C00
inline float Asura_Matrix_3x3::Heading() const
{
    if (e13 == 0.0f && e33 == 0.0f) { return 0.0f; }

    return Asura_Maths::ArcTangent(e13, e33);
}












































































































































































































class Asura_OBB {
public:
    // match: 0x0143FCD0
    Asura_OBB()
    {
    }
    // match: 0x00E308C0
    Asura_OBB(const Asura_AVector3 &xHalfExtents, const Asura_AVector3 &xCentre, const Asura_AMatrix3x3 &xOrientation)
    {

        SetHalfExtents(xHalfExtents);
        SetCentre(xCentre);
        SetOrientation(xOrientation);
    }
    // match: 0x0132EF50
    Asura_OBB(float fSphereRadius)
    {

        m_xHalfExtents = Asura_AVector3(fSphereRadius, fSphereRadius, fSphereRadius);
        m_xCentre.Zero();
        m_xOrientation.Identity();
    }

    // match: 0x00DA5E30
    Asura_OBB(const Asura_Bounding_Box &xBB)
    {
        SetHalfExtents(xBB);
        m_xCentre = Asura_AVector3(xBB.CalculateCentre());
        m_xOrientation.Identity();
    }

    // match: 0x00DCB160
    Asura_OBB(const Asura_Bounding_Box &xBB, const Asura_AVector3 &xCentre)
    {
        SetHalfExtents(xBB);
        m_xCentre = Asura_AVector3(xBB.CalculateCentre());
        m_xCentre += xCentre;
        m_xOrientation.Identity();
    }

    // match: 0x00E29CA0
    Asura_OBB(const Asura_Bounding_Box &xBB, const Asura_AMatrix3x3 &xOrientation)
    {
        SetHalfExtents(xBB);
        m_xCentre = Asura_AVector3(xBB.CalculateCentre()) * xOrientation;
        SetOrientation(xOrientation);
    }
    // match: 0x00E2D250
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    Asura_OBB(const Asura_Bounding_Box &xBB, const Asura_AVector3 &xCentre, const Asura_AMatrix3x3 &xOrientation)
    {
        SetHalfExtents(xBB);
        m_xCentre = Asura_AVector3(xBB.CalculateCentre()) * xOrientation;
        m_xCentre += xCentre;
        SetOrientation(xOrientation);
    }
    // match: 0x00DA6010
    void SetHalfExtents(const Asura_Bounding_Box &xBB)
    {
        m_xHalfExtents = Asura_AVector3(xBB.MaxX - xBB.MinX, xBB.MaxY - xBB.MinY, xBB.MaxZ - xBB.MinZ);
        m_xHalfExtents *= 0.5f;
    }
    // match: 0x00E30960
    void SetHalfExtents(const Asura_AVector3 &xHalfExtents)
    {
        m_xHalfExtents = xHalfExtents;
    }
    // match: 0x00DA60E0
    void SetCentre(const Asura_AVector3 &xCentre)
    {
        m_xCentre = xCentre;
    }
    // match: 0x00DA6140
    void SetOrientation(const Asura_AMatrix3x3 &xOrientation)
    {
        m_xOrientation = xOrientation;
    }
    // match: 0x00CC6190
    const Asura_AVector3 &GetHalfExtents() const
    {
        return m_xHalfExtents;
    }
    // match: 0x00D56FC0
    float GetHalfExtentX() const
    {
        return m_xHalfExtents.GetX();
    }
    // match: 0x00D57010
    float GetHalfExtentY() const
    {
        return m_xHalfExtents.GetY();
    }
    // match: 0x00D57060
    float GetHalfExtentZ() const
    {
        return m_xHalfExtents.GetZ();
    }
    // match: 0x0132F9A0
    float GetMinimumHalfExtent() const
    {
        float fMinRadius = GetHalfExtentX();
        fMinRadius = Asura_Maths::Min(fMinRadius, GetHalfExtentY());
        fMinRadius = Asura_Maths::Min(fMinRadius, GetHalfExtentZ());

        return fMinRadius;
    }
    // match: 0x010E5E10
    float GetMaximumHalfExtent() const
    {
        float fMaxRadius = GetHalfExtentX();
        fMaxRadius = Asura_Maths::Max(fMaxRadius, GetHalfExtentY());
        fMaxRadius = Asura_Maths::Max(fMaxRadius, GetHalfExtentZ());

        return fMaxRadius;
    }
    // match: 0x00CC61D0
    const Asura_AVector3 &GetCentre() const
    {
        return m_xCentre;
    }
    // match: 0x00CC6210
    const Asura_AMatrix3x3 &GetOrientation() const
    {
        return m_xOrientation;
    }
    // match: 0x0132FA90
    const Asura_AVector3 GetMinPosition() const
    {
        return Asura_AVector3(m_xCentre - m_xHalfExtents);
    }
    // match: 0x0132FB20
    const Asura_AVector3 GetMaxPosition() const
    {
        return Asura_AVector3(m_xCentre + m_xHalfExtents);
    }
    // match: 0x00E30F60
    void GetCentreAndHalfExtentAlongAxis(const Asura_AVector3 &xAxis, float &fCentre, float &fHalfExtent) const
    {















        fHalfExtent = Asura_Maths::Abs(xAxis * GetOrientation().GetColumn0()) * GetHalfExtentX()
                    + Asura_Maths::Abs(xAxis * GetOrientation().GetColumn1()) * GetHalfExtentY()
                    + Asura_Maths::Abs(xAxis * GetOrientation().GetColumn2()) * GetHalfExtentZ();



        fCentre = GetCentre() * xAxis;
    }
    // match: 0x00E30E70
    void GetExtentsAlongAxis(const Asura_AVector3 &xAxis, float &fMin, float &fMax) const
    {
        float fProjectedCentre;
        float fHalfExtent;

        GetCentreAndHalfExtentAlongAxis(xAxis, fProjectedCentre, fHalfExtent);


        fMin = fProjectedCentre - fHalfExtent;
        fMax = fProjectedCentre + fHalfExtent;
    }
    // match: 0x010E6440
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    void GetPrimaryAxisAndItsRadius(Asura_AVector3 &xAxis, float &fRadius) const
    {
        if (GetHalfExtentX() > GetHalfExtentY()) {

            if (GetHalfExtentX() > GetHalfExtentZ()) {


                xAxis = Asura_AVector3(GetHalfExtentX(), 0.0f, 0.0f);
                fRadius = Asura_Maths::Max(GetHalfExtentY(), GetHalfExtentZ());

            } else {

                xAxis = Asura_AVector3(0.0f, 0.0f, GetHalfExtentZ());
                fRadius = Asura_Maths::Max(GetHalfExtentX(), GetHalfExtentY());
            }
        } else {
            if (GetHalfExtentY() > GetHalfExtentZ()) {


                xAxis = Asura_AVector3(0.0f, GetHalfExtentY(), 0.0f);
                fRadius = Asura_Maths::Max(GetHalfExtentX(), GetHalfExtentZ());

            } else {

                xAxis = Asura_AVector3(0.0f, 0.0f, GetHalfExtentZ());
                fRadius = Asura_Maths::Max(GetHalfExtentX(), GetHalfExtentY());
            }
        }
        xAxis = xAxis * GetOrientation();
    }
    unsigned int GetSupportFeature(Asura_AVector3 *, const Asura_AVector3 &) const;
    // match: 0x00E309C0
    // Asura_OBB::Intersects
    bool Intersects(const Asura_OBB &xOtherOBB) const
    {
        const Asura_AMatrix3x3 &xObjectAOrient = GetOrientation();
        const Asura_AMatrix3x3 &xObjectBOrient = xOtherOBB.GetOrientation();





        const unsigned int uNumberOfSeparatingAxes = 15;


        Asura_AVector3 axAxes[uNumberOfSeparatingAxes] = {

            xObjectAOrient.GetColumn0(),
            xObjectAOrient.GetColumn1(),
            xObjectAOrient.GetColumn2(),

            xObjectBOrient.GetColumn0(),
            xObjectBOrient.GetColumn1(),
            xObjectBOrient.GetColumn2(),

            xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn0(),
            xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn1(),
            xObjectAOrient.GetColumn0() ^ xObjectBOrient.GetColumn2(),

            xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn0(),
            xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn1(),
            xObjectAOrient.GetColumn1() ^ xObjectBOrient.GetColumn2(),

            xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn0(),
            xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn1(),
            xObjectAOrient.GetColumn2() ^ xObjectBOrient.GetColumn2()
        };

        for (unsigned int u = 0; u < uNumberOfSeparatingAxes; ++u) {

            float fMinA = 0.0f;
            float fMaxA = 0.0f;
            float fMinB = 0.0f;
            float fMaxB = 0.0f;





            if (axAxes[u].MagnitudeSquared() < 0.01f) { continue; }

            GetExtentsAlongAxis(axAxes[u], fMinA, fMaxA);
            xOtherOBB.GetExtentsAlongAxis(axAxes[u], fMinB, fMaxB);


            if (fMinB > fMaxA || fMinA > fMaxB) {


                return false;
            }
        }


        return true;
    }

    // match: 0x013AEEB0
    // Asura_OBB::IntersectsSphere
    bool IntersectsSphere(const Asura_AVector3 &xSphereCentre, const float fSphereRadius) const {



        Asura_AVector3 xSphereCentreInOBBSpace = xSphereCentre - GetCentre();
        xSphereCentreInOBBSpace = GetOrientation().ApplyTranspose(xSphereCentreInOBBSpace);

        const float fSX = xSphereCentreInOBBSpace.GetX();
        const float fSY = xSphereCentreInOBBSpace.GetY();
        const float fSZ = xSphereCentreInOBBSpace.GetZ();


        const float fPX = Asura_Maths::ClampToRange(fSX, -GetHalfExtentX(), GetHalfExtentX());
        const float fPY = Asura_Maths::ClampToRange(fSY, -GetHalfExtentY(), GetHalfExtentY());
        const float fPZ = Asura_Maths::ClampToRange(fSZ, -GetHalfExtentZ(), GetHalfExtentZ());

        Asura_AVector3 xDisp(fPX - fSX, fPY - fSY, fPZ - fSZ);

        float fDistanceSquared = xDisp.MagnitudeSquared();


        return fDistanceSquared <= fSphereRadius * fSphereRadius;
    }






    // match: 0x00E2D350
    void CalculateEnclosingAABB(Asura_Bounding_Box &xAABB) const
    {




        float fWorldSpaceExtentX = Asura_Maths::Abs(m_xHalfExtents.GetX() * m_xOrientation.GetColumn0().GetX())
                                 + Asura_Maths::Abs(m_xHalfExtents.GetY() * m_xOrientation.GetColumn1().GetX())
                                 + Asura_Maths::Abs(m_xHalfExtents.GetZ() * m_xOrientation.GetColumn2().GetX());

        float fWorldSpaceExtentY = Asura_Maths::Abs(m_xHalfExtents.GetX() * m_xOrientation.GetColumn0().GetY())
                                 + Asura_Maths::Abs(m_xHalfExtents.GetY() * m_xOrientation.GetColumn1().GetY())
                                 + Asura_Maths::Abs(m_xHalfExtents.GetZ() * m_xOrientation.GetColumn2().GetY());

        float fWorldSpaceExtentZ = Asura_Maths::Abs(m_xHalfExtents.GetX() * m_xOrientation.GetColumn0().GetZ())
                                 + Asura_Maths::Abs(m_xHalfExtents.GetY() * m_xOrientation.GetColumn1().GetZ())
                                 + Asura_Maths::Abs(m_xHalfExtents.GetZ() * m_xOrientation.GetColumn2().GetZ());

        xAABB.MinX = m_xCentre.GetX() - fWorldSpaceExtentX;
        xAABB.MaxX = m_xCentre.GetX() + fWorldSpaceExtentX;

        xAABB.MinY = m_xCentre.GetY() - fWorldSpaceExtentY;
        xAABB.MaxY = m_xCentre.GetY() + fWorldSpaceExtentY;

        xAABB.MinZ = m_xCentre.GetZ() - fWorldSpaceExtentZ;
        xAABB.MaxZ = m_xCentre.GetZ() + fWorldSpaceExtentZ;
    }
    bool IntersectsCylinder(const Asura_Vector_3 &, const Asura_Vector_3 &, float, float) const;
private:















    Asura_AVector3 m_xHalfExtents;
    Asura_AVector3 m_xCentre;
    Asura_AMatrix3x3 m_xOrientation;
};
namespace Asura_Maths {
    // match: 0x00CC38A0
    // Asura_Maths::ApproximatelyEquals
    static inline bool ApproximatelyEquals(const float fValue1, const float fValue2, const float fEpsilon)
    {
        return Asura_Maths::Abs(fValue1 - fValue2) < fEpsilon;
    }
    // addr: 0x01A488AC
    extern const Asura_Euler_3 ZeroEuler3;
    // addr: 0x01A488D0
    extern const Asura_AVector4 ZeroAVector4W0;
    // addr: 0x01A488E0
    extern const Asura_AVector4 ZeroAVector4W1;
    // addr: 0x01A48920
    extern const Asura_AMatrix4x4 IdentityAMatrix4x4;


    // addr: 0x00CC17A0
    void FindClosestPointOnTriangle(const Asura_AVector3 &xP, const Asura_AVector3 &xA, const Asura_AVector3 &xB, const Asura_AVector3 &xC, Asura_AVector3 &xClosestPoint);
    // addr: 0x00CC1E00
    void FindClosestPointOnTriangle(const Asura_Vector_3 &xP, const Asura_Vector_3 &xA, const Asura_Vector_3 &xB, const Asura_Vector_3 &xC, Asura_Vector_3 &xClosestPoint);
}
// match: 0x012E8320
inline int Asura_Random::GetInt() { return s_xSharedGenerator.GetInt(); }
// match: 0x00D208D0
inline Asura_Bounding_Rectangle::Asura_Bounding_Rectangle(const float fMinX, const float fMinY, const float fMaxX, const float fMaxY)
    : MinX(fMinX), MinY(fMinY), MaxX(fMaxX), MaxY(fMaxY)
{
}
// match: 0x00CF0CB0
inline float Asura_Bounding_Rectangle::GetWidth() const { return Asura_Maths::Abs(MaxX - MinX); }
// match: 0x00CF0D20
inline float Asura_Bounding_Rectangle::GetHeight() const { return Asura_Maths::Abs(MaxY - MinY); }
// match: 0x00F89A80
inline void Asura_Bounding_Rectangle::SetTopLeft(const Asura_Vector_2 &xTopLeft)
{
    MinX = xTopLeft.x;
    MinY = xTopLeft.y;
}
// match: 0x00F89AE0
inline void Asura_Bounding_Rectangle::SetBottomRight(const Asura_Vector_2 &xBottomRight)
{
    MaxX = xBottomRight.x;
    MaxY = xBottomRight.y;
}
// match: 0x00F89130
inline const Asura_Vector_2 Asura_Bounding_Rectangle::GetDimension() const
{
    return Asura_Vector_2(GetWidth(), GetHeight());
}
// match: 0x00FC4310
inline void Asura_Bounding_Rectangle::Clip(const Asura_Bounding_Rectangle &xParentRect, const Asura_Bounding_Rectangle &xChildRect)
{
    if (xParentRect.MinX > xChildRect.MaxX || xChildRect.MinX > xParentRect.MaxX || xParentRect.MinY > xChildRect.MaxY || xChildRect.MinY > xParentRect.MaxY) {
        MaxX = MinX;
        MaxY = MinY;
    } else {
        MinX = (xParentRect.MinX > xChildRect.MinX) ? xParentRect.MinX : xChildRect.MinX;
        MaxX = (xChildRect.MaxX > xParentRect.MaxX) ? xParentRect.MaxX : xChildRect.MaxX;
        MinY = (xParentRect.MinY > xChildRect.MinY) ? xParentRect.MinY : xChildRect.MinY;
        MaxY = (xChildRect.MaxY > xParentRect.MaxY) ? xParentRect.MaxY : xChildRect.MaxY;
    }
}
// match: 0x00FC42B0
inline void Asura_Bounding_Rectangle::Clip(const Asura_Bounding_Rectangle &xParentRect)
{
    Clip(xParentRect, *this);
}
// match: 0x00C72250
inline float Asura_Bounding_Box::GetVolume() const
{
    float x = MaxX - MinX;
    float y = MaxY - MinY;
    float z = MaxZ - MinZ;
    return x * y * z;
}
// match: 0x00C723A0
inline bool Asura_Bounding_Box::Contains(const Asura_Bounding_Box &b) const
{
    if (b.MinX >= MinX && MaxX >= b.MaxX && b.MinY >= MinY && MaxY >= b.MaxY && b.MinZ >= MinZ && MaxZ >= b.MaxZ) {
        return true;
    }
    return false;
}
// match: 0x00FFB000
inline void Asura_Vector_2::operator*=(float s)
{
    x *= s;
    y *= s;
}
// match: 0x00FFB070
inline float Asura_Vector_2::Normalise()
{
    const float m = Magnitude();
    if (m == 0.0f) {
        return m;
    }
    const float rm = 1.0f / m;
    x *= rm;
    y *= rm;
    return m;
}
// match: 0x00F8F320
inline void Asura_Bounding_Rectangle::Displace(const Asura_Vector_2 &xDisp)
{
    MinX += xDisp.x;
    MaxX += xDisp.x;
    MinY += xDisp.y;
    MaxY += xDisp.y;
}
// match: 0x00FAFAD0
inline void Asura_Bounding_Rectangle::Set(const Asura_Vector_2 &v)
{
    if (v.x > MaxX) MaxX = v.x;
    if (v.y > MaxY) MaxY = v.y;

    if (MinX > v.x) MinX = v.x;
    if (MinY > v.y) MinY = v.y;
}
// match: 0x00F94630
inline bool Asura_Bounding_Rectangle::Contains(const Asura_Vector_2 &point) const {
    if (point.x >= MinX && MaxX >= point.x && point.y >= MinY && MaxY >= point.y) return true;
    return false;
}

namespace Asura_Maths {
    // match: 0x00B5B640
    static inline unsigned int FloatToSortableUInt(const float f)
    {
        union Bits {
            float m_f;
            unsigned int m_u;
        };
        Bits xBits;
        xBits.m_f = f;
        if (xBits.m_u & 0x80000000) {
            return ~xBits.m_u;
        } else {
            return xBits.m_u | 0x80000000;
        }
    }
    // match: 0x00B6AE60
    template <class T>
    inline void GetNearestPointOnLineSegment(const T &xLineStart, const T &xLineEnd, const T &xPoint, T &xNearestPoint)
    {
        T xLine = xLineEnd - xLineStart;
        const float fLineLengthSquared = xLine.MagnitudeSquared();
        float fLambda = 0.0f;
        if (fLineLengthSquared > 0.0f) {
            fLambda = ClampToRange(((xPoint - xLineStart) * xLine) / fLineLengthSquared, 0.0f, 1.0f);
        }
        xNearestPoint = xLineStart + (xLine * fLambda);
    }
    union Asura_IntOrFloat {
        int I;
        float F;
    };


}

namespace Asura_Maths {
// match: 0x00F313D0
template <typename T>
inline T Square(const T xValue)
{
    return xValue * xValue;
}
}

// pdbx: 0xCE73, 16 bytes
class Asura_Plane {
public:
    // match: 0x0177B830
    Asura_Plane() {}
    // match: 0x01778650
    Asura_Plane &operator=(const Asura_Plane &xPlane) { m_xXYZD = xPlane.m_xXYZD; return *this; }
    // match: 0x017783F0
    float CalculateClosestDistance(const Asura_Vector_3 &xPoint) const
    {
        return CalculateClosestDistance(Asura_AVector4(xPoint, 0.0f));
    }
    // match: 0x017786B0
    Asura_Plane(const Asura_Vector_3 &xPoint, const Asura_Vector_3 &xNormal) : m_xXYZD(xNormal, -(xPoint * xNormal))
    {
    }
    // match: 0x01778460
    float CalculateClosestDistance(const Asura_AVector4 &xPoint) const
    {
        float fDistance = m_xXYZD.DotProduct3(xPoint) + m_xXYZD.GetW();
        return fDistance;
    }
    Asura_Plane(const Asura_AVector3 &, const Asura_AVector3 &);
    Asura_Plane(const float, const float, const float, const float);
    Asura_Plane(const Asura_Plane &);
    float CalculateClosestDistance(const Asura_AVector3 &) const;
    bool CalculateIntersectionT(const Asura_AVector4 &, const Asura_AVector4 &, float &) const;
    bool CalculateIntersectionT(const Asura_AVector3 &, const Asura_AVector3 &, float &) const;
    bool CalculateIntersectionT(const Asura_Vector_3 &, const Asura_Vector_3 &, float &) const;
    void CalculateClosestPoint(const Asura_AVector3 &, Asura_AVector3 &) const;
    void CalculateClosestPoint(const Asura_Vector_3 &, Asura_Vector_3 &) const;
    bool CalculateIntersectionPoint(const Asura_AVector3 &, const Asura_AVector3 &, Asura_AVector3 &) const;
    bool CalculateIntersectionPoint(const Asura_Vector_3 &, const Asura_Vector_3 &, Asura_Vector_3 &) const;
private:
    /* 0x0000 */ Asura_AVector4 m_xXYZD;
};
