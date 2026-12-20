#include "Core/Asura_Maths.h"

















// data: 0x01E5F780
const Asura_Vector_2 Asura_Maths::ZeroVector2(0.0f, 0.0f);
// data: 0x01E5F788
const Asura_Vector_3 Asura_Maths::ZeroVector3(0.0f, 0.0f, 0.0f);



// data: 0x01E5F794
const Asura_Matrix_3x3 Asura_Maths::IdentityMatrix3x3(1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
// data: 0x01E5F7B8
const Asura_Quat Asura_Maths::IdentityQuat(0.0f, 0.0f, 0.0f, 1.0f);


















// match: 0x013EB830
float Asura_Bounding_Box::GetSqdMinDistFromBB(const Asura_Bounding_Box &xOtherBB) const
{
    float fSqdDistance = 0.0f;
    float fDelta;

    if (MinX > xOtherBB.MaxX) {
        fDelta = xOtherBB.MaxX - MinX;
        fSqdDistance += fDelta * fDelta;
    } else if (xOtherBB.MinX > MaxX) {
        fDelta = xOtherBB.MinX - MaxX;
        fSqdDistance += fDelta * fDelta;
    }

    if (MinY > xOtherBB.MaxY) {
        fDelta = xOtherBB.MaxY - MinY;
        fSqdDistance += fDelta * fDelta;
    } else if (xOtherBB.MinY > MaxY) {
        fDelta = xOtherBB.MinY - MaxY;
        fSqdDistance += fDelta * fDelta;
    }

    if (MinZ > xOtherBB.MaxZ) {
        fDelta = xOtherBB.MaxZ - MinZ;
        fSqdDistance += fDelta * fDelta;
    } else if (xOtherBB.MinZ > MaxZ) {
        fDelta = xOtherBB.MinZ - MaxZ;
        fSqdDistance += fDelta * fDelta;
    }

    return fSqdDistance;
}

// match: 0x013EBA30
float Asura_Bounding_Box::GetSqdMinDistFromPoint(const Asura_Vector_3 &xPoint) const
{
    float fSqdDistance = 0.0f;
    float fDelta;

    if (MinX > xPoint.x) {
        fDelta = xPoint.x - MinX;
        fSqdDistance += fDelta * fDelta;
    } else if (xPoint.x > MaxX) {
        fDelta = xPoint.x - MaxX;
        fSqdDistance += fDelta * fDelta;
    }

    if (MinY > xPoint.y) {
        fDelta = xPoint.y - MinY;
        fSqdDistance += fDelta * fDelta;
    } else if (xPoint.y > MaxY) {
        fDelta = xPoint.y - MaxY;
        fSqdDistance += fDelta * fDelta;
    }

    if (MinZ > xPoint.z) {
        fDelta = xPoint.z - MinZ;
        fSqdDistance += fDelta * fDelta;
    } else if (xPoint.z > MaxZ) {
        fDelta = xPoint.z - MaxZ;
        fSqdDistance += fDelta * fDelta;
    }

    return fSqdDistance;
}

// match: 0x013EBC30
void Asura_Bounding_Box::CalcMinVectorIntoBox(const Asura_Vector_3 &xPoint, Asura_Vector_3 &xVector) const
{
    xVector.x = xVector.y = xVector.z = 0.0f;

    if (MinX > xPoint.x) {
        xVector.x = MinX - xPoint.x;
    } else if (xPoint.x > MaxX) {
        xVector.x = MaxX - xPoint.x;
    }

    if (MinY > xPoint.y) {
        xVector.y = MinY - xPoint.y;
    } else if (xPoint.y > MaxY) {
        xVector.y = MaxY - xPoint.y;
    }

    if (MinZ > xPoint.z) {
        xVector.z = MinZ - xPoint.z;
    } else if (xPoint.z > MaxZ) {
        xVector.z = MaxZ - xPoint.z;
    }
}

// match: 0x013EBDE0
void Asura_Bounding_Box::FromOBB(const Asura_Bounding_Box &xOBB, const Asura_Matrix_3x3 &xOri, bool bRotateAboutMidpoint)
{
    Asura_Vector_3 xCentre = xOBB.CalculateCentre();
    Asura_Vector_3 xExtents = xOBB.CalculateExtents();

    float fHalfAABBExtentX = (Asura_Maths::Abs(xOri.e11 * xExtents.x) + Asura_Maths::Abs(xOri.e12 * xExtents.y) + Asura_Maths::Abs(xOri.e13 * xExtents.z)) * 0.5f;
    float fHalfAABBExtentY = (Asura_Maths::Abs(xOri.e21 * xExtents.x) + Asura_Maths::Abs(xOri.e22 * xExtents.y) + Asura_Maths::Abs(xOri.e23 * xExtents.z)) * 0.5f;
    float fHalfAABBExtentZ = (Asura_Maths::Abs(xOri.e31 * xExtents.x) + Asura_Maths::Abs(xOri.e32 * xExtents.y) + Asura_Maths::Abs(xOri.e33 * xExtents.z)) * 0.5f;

    MinX = -fHalfAABBExtentX;
    MaxX = fHalfAABBExtentX;
    MinY = -fHalfAABBExtentY;
    MaxY = fHalfAABBExtentY;
    MinZ = -fHalfAABBExtentZ;
    MaxZ = fHalfAABBExtentZ;

    if (bRotateAboutMidpoint) {
        Displace(xCentre);
    } else {
        Displace(xCentre * xOri);
    }
}

// match: 0x013EC100
float Asura_RandomGenerator::GetNormalFloat()
{
    static float fSpare;
    static bool bGotSpare;

    if (bGotSpare) {
        bGotSpare = false;
        return fSpare;
    }

    float f0;
    float f1;
    float fMagSqd;
    do {
        f0 = 2.0f * GetFloat() - 1.0f;
        f1 = 2.0f * GetFloat() - 1.0f;
        fMagSqd = f0 * f0 + f1 * f1;
    } while (fMagSqd == 0.0f || fMagSqd >= 1.0f);

    float fScale = Asura_Maths::Sqrt(-2.0f * logf(fMagSqd) / fMagSqd);
    fSpare = f1 * fScale;
    bGotSpare = true;
    return f0 * fScale;
}






































































// match: 0x013EC250
// stop: MATCH? repeated ucIgnore statics (tool gap)
Asura_Vector_2 Asura_Vector_2::ChooseRandomDirectionInSegment(const float fMaxTheta, const float fMinTheta) const
{
    if (x * x + y * y < 0.000001f) {



        ASURA_ASSERT(false, "ChooseRandomDirectionInSegment() used with zero starting vector");
        return *this;
    }

    float fCosTheta = Asura_Maths::Cosine((fMaxTheta - fMinTheta) * Asura_Random::GetFloat() + fMinTheta);
    float fSinTheta;
    if (Asura_Random::GetIntU() & 0x40000000) {
        fSinTheta = Asura_Maths::Sqrt(1.0f - fCosTheta * fCosTheta);
    } else {
        fSinTheta = -Asura_Maths::Sqrt(1.0f - fCosTheta * fCosTheta);
    }

    Asura_Vector_2 xRet;
    xRet.x = fCosTheta * x - fSinTheta * y;
    xRet.y = fSinTheta * x + fCosTheta * y;
    xRet.Normalise();
    return xRet;
}

// match: 0x013EC4B0
Asura_Vector_2 Asura_Vector_2::ChooseRandomVectorInSegment(const float fMaxTheta, const float fMinTheta, const float fMaxLength, const float fMinLength) const
{
    return ChooseRandomDirectionInSegment(fMaxTheta, fMinTheta) * ((fMaxLength - fMinLength) * Asura_Random::GetFloat() + fMinLength);
}














// match: 0x013EC560
// stop: MATCH? repeated ucIgnore statics (tool gap)
Asura_Vector_2 Asura_Vector_2::ChooseRandomDirectionInSegmentSeeded(const float fMaxTheta, const float fMinTheta) const
{
    if (x * x + y * y < 0.000001f) {



        ASURA_ASSERT(false, "ChooseRandomDirectionInSegmentSeeded() used with zero starting vector");
        return *this;
    }

    float fCosTheta = Asura_Maths::Cosine((fMaxTheta - fMinTheta) * Asura_Random::GetSeededFloat() + fMinTheta);
    float fSinTheta;
    if (Asura_Random::GetIntU() & 0x40000000) {
        fSinTheta = Asura_Maths::Sqrt(1.0f - fCosTheta * fCosTheta);
    } else {
        fSinTheta = -Asura_Maths::Sqrt(1.0f - fCosTheta * fCosTheta);
    }

    Asura_Vector_2 xRet;
    xRet.x = fCosTheta * x - fSinTheta * y;
    xRet.y = fSinTheta * x + fCosTheta * y;
    xRet.Normalise();
    return xRet;
}

// match: 0x013EC7C0
Asura_Vector_2 Asura_Vector_2::ChooseRandomVectorInSegmentSeeded(const float fMaxTheta, const float fMinTheta, const float fMaxLength, const float fMinLength) const
{
    return ChooseRandomDirectionInSegmentSeeded(fMaxTheta, fMinTheta) * ((fMaxLength - fMinLength) * Asura_Random::GetSeededFloat() + fMinLength);
}

// match: 0x013EC870
Asura_Vector_3 Asura_Vector_3::ChooseRandomDirectionInCone(const float fMaxTheta, const float fMinTheta) const
{
    Asura_Vector_3 xDirection(*this);
    xDirection.Normalise();

    if (fMinTheta > fMaxTheta) {
        return xDirection;
    }

    float fAbsX = Asura_Maths::Abs(xDirection.x);
    float fAbsY = Asura_Maths::Abs(xDirection.y);
    float fAbsZ = Asura_Maths::Abs(xDirection.z);

    Asura_Vector_3 xNormal;
    if (fAbsX > fAbsY) {
        if (fAbsY > fAbsZ) {
            xNormal.x = xDirection.y;
            xNormal.y = -xDirection.x;
            xNormal.z = 0.0f;
        } else {
            xNormal.x = -xDirection.z;
            xNormal.y = 0.0f;
            xNormal.z = xDirection.x;
        }
    } else {
        if (fAbsX > fAbsZ) {
            xNormal.x = xDirection.y;
            xNormal.y = -xDirection.x;
            xNormal.z = 0.0f;
        } else {
            xNormal.x = 0.0f;
            xNormal.y = xDirection.z;
            xNormal.z = -xDirection.y;
        }
    }

    xNormal.Normalise();
    Asura_Vector_3 xNormal2 = xDirection ^ xNormal;

    Asura_Vector_2 xRandom;
    xRandom.RandomDirection();

    float fV1 = Asura_Maths::Cosine(fMinTheta);
    float fV2 = Asura_Maths::Cosine(fMaxTheta);
    float fRandomFloat = Asura_Random::GetFloat() * (fV1 - fV2) + fV2;

    if (fRandomFloat > 1.0f) {
        fRandomFloat = 1.0f;
    } else if (fRandomFloat < -1.0f) {
        fRandomFloat = -1.0f;
    }

    xDirection *= fRandomFloat;
    xDirection += (xNormal * xRandom.x + xNormal2 * xRandom.y) * Asura_Maths::Sqrt(1.0f - fRandomFloat * fRandomFloat);
    return xDirection;
}

// match: 0x013ECC80
Asura_Vector_3 Asura_Vector_3::ChooseRandomVectorInCone(const float fMaxTheta, const float fMinTheta, const float fMaxLength, const float fMinLength) const
{
    float fLength = Asura_Random::GetFloat() * (fMaxLength - fMinLength) + fMinLength;
    return ChooseRandomDirectionInCone(fMaxTheta, fMinTheta) * fLength;
}

// match: 0x013ECD20
Asura_Vector_3 Asura_Vector_3::ChooseRandomDirectionInConeSeeded(const float fMaxTheta, const float fMinTheta) const
{
    Asura_Vector_3 xDirection(*this);
    xDirection.Normalise();

    if (fMinTheta > fMaxTheta) {
        return xDirection;
    }

    float fAbsX = Asura_Maths::Abs(xDirection.x);
    float fAbsY = Asura_Maths::Abs(xDirection.y);
    float fAbsZ = Asura_Maths::Abs(xDirection.z);

    Asura_Vector_3 xNormal;
    if (fAbsX > fAbsY) {
        if (fAbsY > fAbsZ) {
            xNormal.x = xDirection.y;
            xNormal.y = -xDirection.x;
            xNormal.z = 0.0f;
        } else {
            xNormal.x = -xDirection.z;
            xNormal.y = 0.0f;
            xNormal.z = xDirection.x;
        }
    } else {
        if (fAbsX > fAbsZ) {
            xNormal.x = xDirection.y;
            xNormal.y = -xDirection.x;
            xNormal.z = 0.0f;
        } else {
            xNormal.x = 0.0f;
            xNormal.y = xDirection.z;
            xNormal.z = -xDirection.y;
        }
    }

    xNormal.Normalise();
    Asura_Vector_3 xNormal2 = xDirection ^ xNormal;

    Asura_Vector_2 xRandom;
    xRandom.RandomDirectionSeeded();

    float fV1 = Asura_Maths::Cosine(fMinTheta);
    float fV2 = Asura_Maths::Cosine(fMaxTheta);
    float fRandomFloat = Asura_Random::GetSeededFloat() * (fV1 - fV2) + fV2;

    if (fRandomFloat > 1.0f) {
        fRandomFloat = 1.0f;
    } else if (fRandomFloat < -1.0f) {
        fRandomFloat = -1.0f;
    }

    xDirection *= fRandomFloat;
    xDirection += (xNormal * xRandom.x + xNormal2 * xRandom.y) * Asura_Maths::Sqrt(1.0f - fRandomFloat * fRandomFloat);
    return xDirection;
}

// match: 0x013ED180
Asura_Vector_3 Asura_Vector_3::ChooseRandomVectorInConeSeeded(const float fMaxTheta, const float fMinTheta, const float fMaxLength, const float fMinLength) const
{
    float fLength = Asura_Random::GetSeededFloat() * (fMaxLength - fMinLength) + fMinLength;
    return ChooseRandomDirectionInConeSeeded(fMaxTheta, fMinTheta) * fLength;
}

// match: 0x013ED220
void Asura_Maths::OrientationFromDirection(Asura_Matrix_3x3 &Orientation, const Asura_Vector_3 &d)
{
    Asura_Vector_3 XVector;
    Asura_Vector_3 YVector;
    Asura_Vector_3 ZVector(d);

    ZVector.Normalise();

    if (ZVector.z == 0.0f && ZVector.x == 0.0f) {
        XVector.x = -ZVector.y;
        XVector.y = ZVector.x;
        XVector.z = 0.0f;
        XVector.Normalise();
        YVector = (-XVector) ^ ZVector;
    } else {
        XVector.x = ZVector.z;
        XVector.y = 0.0f;
        XVector.z = -ZVector.x;
        XVector.Normalise();
        YVector = (-XVector) ^ ZVector;
    }

    Orientation.e11 = XVector.x;
    Orientation.e21 = XVector.y;
    Orientation.e31 = XVector.z;
    Orientation.e12 = YVector.x;
    Orientation.e22 = YVector.y;
    Orientation.e32 = YVector.z;
    Orientation.e13 = ZVector.x;
    Orientation.e23 = ZVector.y;
    Orientation.e33 = ZVector.z;
}
