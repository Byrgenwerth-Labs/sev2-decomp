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
    bool ApproximatelyEquals(const Asura_Vector_3 &, float) const;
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
    bool ApproximatelyEquals(const Asura_Matrix_3x3 &, float) const;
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
    Asura_Bounding_Rectangle();
    void Reset();
    void Set(const float, const float, const float, const float);
    void Set(const Asura_Vector_2 &);
    bool Intersects(const Asura_Bounding_Rectangle &) const;
    void Clip(const Asura_Bounding_Rectangle &, const Asura_Bounding_Rectangle &);
    void Clip(const Asura_Bounding_Rectangle &);
    bool Contains(const Asura_Vector_2 &) const;
    Asura_Vector_2 CalculateCentre() const;
    float GetWidth() const;
    float GetHeight() const;
    void Displace(const Asura_Vector_2 &);
    bool operator==(const Asura_Bounding_Rectangle &) const;
    bool operator!=(const Asura_Bounding_Rectangle &) const;
    const Asura_Vector_2 GetTopLeft() const;
    void SetTopLeft(const float, const float);
    void SetTopLeft(const Asura_Vector_2 &);
    const Asura_Vector_2 GetBottomRight() const;
    void SetBottomRight(const float, const float);
    void SetBottomRight(const Asura_Vector_2 &);
    void SetDimensions(const float, const float);
    void SetDimensions(const Asura_Vector_2 &);
    const Asura_Vector_2 GetDimension() const;
    Asura_Bounding_Rectangle operator*(const float) const;
    void operator*=(const float);
    void Grow(const float);
    void Shrink(const float);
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
bool RayIntersectsSphere(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, float, float *, bool);

// addr: 0x01E5F780
extern const Asura_Vector_2 ZeroVector2;
// addr: 0x01E5F788
extern const Asura_Vector_3 ZeroVector3;
// addr: 0x01E5F794
extern const Asura_Matrix_3x3 IdentityMatrix3x3;
}



namespace Asura_Maths {
    static inline float Lerp(const float fFrom, const float fTo, const float fWeight)
    {
        if (fFrom == fTo)

            return fFrom;

        if (fWeight <= 0.0f) {

            ASURA_ASSERT((fWeight == 0.0f), "Invalid weight specified for Lerp.");
            return fFrom;

        } else {
            if (fWeight >= 1.0f) {
                ASURA_ASSERT((fWeight == 1.0f), "Invalid weight specified for Lerp.");
                return fTo;

            } else {

                const float fFromWeight = 1.0f - fWeight;


                return (fFrom * fFromWeight) + (fTo * fWeight);
            }
        }
    }
}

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




namespace Asura_Maths {
    using ::LargeFloat;
    // match: 0x00CFE170
    static inline int Lerp(const int iFrom, const int iTo, const float fWeight) { return static_cast<int>(Lerp(static_cast<float>(iFrom), static_cast<float>(iTo), fWeight)); }
}



























// match: 0x01393C80
inline void Asura_RandomGenerator::SetSeed(int iSeed) { m_xGenerator.Initialise(iSeed); }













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
    bool ApproximatelyEquals(const Asura_Quat &, float) const;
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

#include "Core/Asura_PlatformMaths.h"









// match: 0x01393C30
inline void Asura_Random::SetSeed(int iSeed) { s_xSharedGenerator.SetSeed(iSeed); }


// match: 0x01393CE0
inline int Asura_Random::GetSeededInt() { return GetInt(); }






































// match: 0x01393E80
inline void Asura_Random::GetCurrentState(int &iLow, int &iHigh) { s_xSharedGenerator.GetCurrentState(iLow, iHigh); }

// match: 0x01393EE0
inline void Asura_Random::SetCurrentState(int iLow, int iHigh) { s_xSharedGenerator.SetCurrentState(iLow, iHigh); }
































// match: 0x00C29E20
inline Asura_Vector_2::Asura_Vector_2() { }

















































// match: 0x00CFED10
inline void Asura_Vector_2::Lerp(const Asura_Vector_2 &xTo, const float fWeight) { const float fFromWeight = 1.0f - fWeight; x = x * fFromWeight + xTo.x * fWeight; y = y * fFromWeight + xTo.y * fWeight; }






















// match: 0x00B3BDB0
inline Asura_Vector_3::Asura_Vector_3() { }



































// match: 0x01188270
inline Asura_Vector_3 &Asura_Vector_3::RandomDirection() { return RandomDirection(Asura_Random::GetSharedGenerator()); }































































































// match: 0x00B3F7C0
inline Asura_Matrix_3x3::Asura_Matrix_3x3() { }


































// match: 0x01223630
inline float *Asura_Matrix_3x3::operator[](int iIdx)
{
    return Element[iIdx];
}



































































// match: 0x00BD9370
inline Asura_Euler_3::Asura_Euler_3() { }
















// match: 0x015020A0
// Asura_Euler_3::operator[]
inline float Asura_Euler_3::operator[](unsigned int u) const
{
    return Element[u];
}














// match: 0x00CFEE00
inline float Asura_Euler_3::MagnitudeSquared() const { return (x * x) + (y * y) + (z * z); }








// match: 0x00B3FDB0
inline Asura_Quat::Asura_Quat() { }



























































































































































































































































































































































































































































































































































































































































































































































































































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
    Asura_IntVector_2();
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























































































































































































namespace Asura_Maths {
// match: 0x00B6AFE0
template <typename T>
inline T ClampToRange(const T &tValue, const T &tMin, const T &tMax)
{
    ASURA_ASSERT(tMin <= tMax, "Invalid parameters passed to ClampToRange. Behaviour is undefined");
    return Min(Max(tValue, tMin), tMax);
}







// match: 0x01239450
template <class T>
inline void Sort(T &tA, T &tB)
{
    T tTemp = tA;
    tA = Min(tA, tB);
    tB = Max(tTemp, tB);
}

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
}

































































































































































































































































































































































































































































































































































































































class Asura_OBB {
public:
    Asura_OBB(const Asura_Bounding_Box &, const Asura_AVector3 &, const Asura_AMatrix3x3 &);
    Asura_OBB(const Asura_Bounding_Box &, const Asura_AMatrix3x3 &);
    Asura_OBB(const Asura_Bounding_Box &, const Asura_AVector3 &);
    // match: 0x00DA5E30
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    // Asura_OBB::Asura_OBB
    Asura_OBB(const Asura_Bounding_Box &xBB)
    {

        SetHalfExtents(xBB);
        m_xCentre = Asura_AVector3(xBB.CalculateCentre());
        m_xOrientation.Identity();
    }
    Asura_OBB(float);
    Asura_OBB(const Asura_AVector3 &, const Asura_AVector3 &, const Asura_AMatrix3x3 &);
    Asura_OBB();
    void SetHalfExtents(const Asura_AVector3 &);
    void SetHalfExtents(const Asura_Bounding_Box &);
    void SetCentre(const Asura_AVector3 &);
    void SetOrientation(const Asura_AMatrix3x3 &);
    const Asura_AVector3 &GetHalfExtents() const;
    float GetHalfExtentX() const;
    float GetHalfExtentY() const;
    float GetHalfExtentZ() const;
    float GetMinimumHalfExtent() const;
    float GetMaximumHalfExtent() const;
    const Asura_AVector3 &GetCentre() const;
    const Asura_AMatrix3x3 &GetOrientation() const;
    const Asura_AVector3 GetMinPosition() const;
    const Asura_AVector3 GetMaxPosition() const;
    void GetCentreAndHalfExtentAlongAxis(const Asura_AVector3 &, float &, float &) const;
    void GetExtentsAlongAxis(const Asura_AVector3 &, float &, float &) const;
    unsigned int GetSupportFeature(Asura_AVector3 *, const Asura_AVector3 &) const;
    void GetPrimaryAxisAndItsRadius(Asura_AVector3 &, float &) const;




































































































































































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
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; frame 0x1C8 vs 0x1B8, same reloc CRC)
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
    bool IntersectsCylinder(const Asura_Vector_3 &, const Asura_Vector_3 &, float, float) const;
    void CalculateEnclosingAABB(Asura_Bounding_Box &) const;
private:
    Asura_AVector3 m_xHalfExtents;
    Asura_AVector3 m_xCentre;
    Asura_AMatrix3x3 m_xOrientation;
};

// match: 0x00D56FC0
// Asura_OBB::GetHalfExtentX
inline float Asura_OBB::GetHalfExtentX() const
{
    return m_xHalfExtents.GetX();
}

// match: 0x00D57010
// Asura_OBB::GetHalfExtentY
inline float Asura_OBB::GetHalfExtentY() const
{
    return m_xHalfExtents.GetY();
}

// match: 0x00D57060
// Asura_OBB::GetHalfExtentZ
inline float Asura_OBB::GetHalfExtentZ() const
{
    return m_xHalfExtents.GetZ();
}

namespace Asura_Maths {
    // addr: 0x01A488A4
    extern const Asura_IntVector_2 ZeroIntVector2;
    // addr: 0x01A488AC
    extern const Asura_Euler_3 ZeroEuler3;
    // addr: 0x01A488D0
    extern const Asura_AVector4 ZeroAVector4W0;
    // addr: 0x01A488E0
    extern const Asura_AVector4 ZeroAVector4W1;
    // addr: 0x01A488F0
    extern const Asura_AMatrix3x3 IdentityAMatrix3x3;
    // addr: 0x01A48920
    extern const Asura_AMatrix4x4 IdentityAMatrix4x4;

    // match: 0x00CC38A0
    // Asura_Maths::ApproximatelyEquals
    static inline bool ApproximatelyEquals(const float fValue1, const float fValue2, const float fEpsilon)
    {
        return Asura_Maths::Abs(fValue1 - fValue2) < fEpsilon;
    }
}

class Asura_SphericalHarmonics_Order3;
class Asura_RGBA;

class Asura_SphericalHarmonics_Order2_RGB {
public:
    void Set(const Asura_SphericalHarmonics_Order3 &, const Asura_SphericalHarmonics_Order3 &, const Asura_SphericalHarmonics_Order3 &);
    void ScaledAdd(const Asura_SphericalHarmonics_Order2_RGB &, const float);
    void Scale(const float);
    void ScaleCoefficients(float, float);
    void Zero();
    Asura_SphericalHarmonics_Order2_RGB &operator+=(const Asura_SphericalHarmonics_Order2_RGB &);
    void AddSampleForDirection(const float, const float, const float, const Asura_Vector_3 &);
    void ScaleCoefficientsForIrradiance();
    float operator[](unsigned int) const;
    float &operator[](unsigned int);
    bool operator==(const Asura_SphericalHarmonics_Order2_RGB &) const;
    void RotateToModelspace(const Asura_Matrix_3x3 &);
    void EvaluateInDirection(const Asura_Vector_3 &, Asura_RGBA &) const;
    void GetBrightestDirection(Asura_Vector_3 &) const;
    void Colourise(const float, const float, const float, float);
    void Desaturate(float);
    union {
        struct {
            /* 0x0000 */ float m_afRedCoefficients[4];
            /* 0x0010 */ float m_afGreenCoefficients[4];
            /* 0x0020 */ float m_afBlueCoefficients[4];
        };
        /* 0x0000 */ float m_afCoefficient[12];
    };
};

// match: 0x00D208D0
inline Asura_Bounding_Rectangle::Asura_Bounding_Rectangle(const float fMinX, const float fMinY, const float fMaxX, const float fMaxY)
    : MinX(fMinX), MinY(fMinY), MaxX(fMaxX), MaxY(fMaxY)
{
}

// match: 0x00CF0CB0
inline float Asura_Bounding_Rectangle::GetWidth() const { return Asura_Maths::Abs(MaxX - MinX); }

// match: 0x00CF0D20
inline float Asura_Bounding_Rectangle::GetHeight() const { return Asura_Maths::Abs(MaxY - MinY); }
