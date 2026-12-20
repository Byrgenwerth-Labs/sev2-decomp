#pragma once

const float Pi = 3.14159265358979323846f;

class Asura_AVector3;
class Asura_Matrix_3x3;
class Asura_RandomGenerator;

















































































































































































































































































































































































































































































































































































































































































































class Asura_Vector_3 {
public:
    Asura_Vector_3(const Asura_AVector3 &);
    Asura_Vector_3(float, float, float);
    Asura_Vector_3(const Asura_Vector_3 &);
    Asura_Vector_3(const float *);
    // match: 0x00B3BDB0
    Asura_Vector_3() { }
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

#include "Core/Asura_PlatformMaths.h"























































class Asura_Matrix_3x3 {
public:
    union {
        __pragma(warning(push))
        __pragma(warning(disable: 4201))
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
        __pragma(warning(pop))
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


















































































































































































































































































































































































class Asura_Bounding_Box {
public:
    union {
        // The PDB overlays the named coordinates and the array at offset zero.
        __pragma(warning(push))
        __pragma(warning(disable: 4201))
        struct {
            float MinX;
            float MaxX;
            float MinY;
            float MaxY;
            float MinZ;
            float MaxZ;
        };
        __pragma(warning(pop))
        float m_fElement[6];
    };

    void Reset();
    void Set(const Asura_Bounding_Box &);
    void Set(const Asura_Vector_3 &);
    void SetToPoint(const Asura_Vector_3 &);
    bool IsValid() const;
    void Grow(const float);
    void Shrink(const float);
    void Scale(const Asura_Vector_3 &);
    void Scale(const float);
    void Zero();
    // addr: 0x00B4F710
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
