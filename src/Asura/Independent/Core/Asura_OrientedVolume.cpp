#include "Core/Asura_OrientedVolume.h"









// match: 0x00CD2D80
bool Asura_OrientedVolume::Contains(const Asura_Vector_3 &xPosition) const
{

    if (m_xOrient.w == 1.0f) {


        return m_xBox.Contains(xPosition);

    } else {


        Asura_Vector_3 xCentre = m_xBox.CalculateCentre();
        Asura_Vector_3 xRelative = xPosition - xCentre;


        Asura_Quat xOrientInverse = m_xOrient;
        xOrientInverse.Invert();
        xRelative = xOrientInverse.RotateVector(xRelative);

        return m_xBox.Contains(xRelative + xCentre);
    }
}
// match: 0x00CD2F10
float Asura_OrientedVolume::GetSqdMinDistFromPoint(const Asura_Vector_3 &xPosition) const
{
    if (m_xOrient.w == 1.0f) {

        return m_xBox.GetSqdMinDistFromPoint(xPosition);

    } else {


        Asura_Vector_3 xCentre = m_xBox.CalculateCentre();
        Asura_Vector_3 xRelative = xPosition - xCentre;


        Asura_Quat xOrientInverse = m_xOrient;
        xOrientInverse.Invert();
        xRelative = xOrientInverse.RotateVector(xRelative);

        return m_xBox.GetSqdMinDistFromPoint(xRelative + xCentre);
    }
}
// match: 0x00CD30A0
void Asura_OrientedVolume::CalcMinVectorIntoVolume(const Asura_Vector_3 &xPosition, Asura_Vector_3 &xVector) const
{
    if (m_xOrient.w == 1.0f) {

        m_xBox.CalcMinVectorIntoBox(xPosition, xVector);

    } else {


        Asura_Vector_3 xCentre = m_xBox.CalculateCentre();
        Asura_Vector_3 xRelative = xPosition - xCentre;


        Asura_Quat xOrientInverse = m_xOrient;
        xOrientInverse.Invert();
        xRelative = xOrientInverse.RotateVector(xRelative);

        m_xBox.CalcMinVectorIntoBox(xRelative + xCentre, xVector);


        xVector = m_xOrient.RotateVector(xVector);
    }
}

// match: 0x00CD3260
bool Asura_OBBIntersectTest(const Asura_Vector_3 &xHalfLengthsForA, const Asura_OBB_AdjustedForIntersectionTest &xB)
{
    using Asura_Maths::Abs;


    for (int i = 0; i < 3; ++i) {

        float fRa = xHalfLengthsForA[i];
        float fRb = xB.xHalfLengths[0] * Abs(xB.axOrientationUnitVectors[0][i]) +
                    xB.xHalfLengths[1] * Abs(xB.axOrientationUnitVectors[1][i]) +
                    xB.xHalfLengths[2] * Abs(xB.axOrientationUnitVectors[2][i]);
        if (Abs(xB.xCentre[i]) > fRa + fRb) {

            return false;
        }
    }

    for (int i = 0; i < 3; ++i) {

        float fRa = xHalfLengthsForA.x * Abs(xB.axOrientationUnitVectors[i].x) +
                    xHalfLengthsForA.y * Abs(xB.axOrientationUnitVectors[i].y) +
                    xHalfLengthsForA.z * Abs(xB.axOrientationUnitVectors[i].z);
        float fRb = xB.xHalfLengths[i];
        if (Abs(xB.xCentre.x * xB.axOrientationUnitVectors[i].x +
                xB.xCentre.y * xB.axOrientationUnitVectors[i].y +
                xB.xCentre.z * xB.axOrientationUnitVectors[i].z) > fRa + fRb) {

            return false;
        }
    }





    // The target repeats the same three cross products without indexing by i.
    for (int i = 0; i < 3; ++i) {

        Asura_Vector_3 xAxisToTest;
        float fRa;
        float fRb;
        xAxisToTest = Asura_Vector_3(1.0f, 0.0f, 0.0f) ^ xB.axOrientationUnitVectors[0];
        fRa = xHalfLengthsForA.x * Abs(Asura_Vector_3(1.0f, 0.0f, 0.0f) * xAxisToTest) +
              xHalfLengthsForA.y * Abs(Asura_Vector_3(0.0f, 1.0f, 0.0f) * xAxisToTest) +
              xHalfLengthsForA.z * Abs(Asura_Vector_3(0.0f, 0.0f, 1.0f) * xAxisToTest);
        fRb = xB.xHalfLengths.x * Abs(xB.axOrientationUnitVectors[0] * xAxisToTest) +
              xB.xHalfLengths.y * Abs(xB.axOrientationUnitVectors[1] * xAxisToTest) +
              xB.xHalfLengths.z * Abs(xB.axOrientationUnitVectors[2] * xAxisToTest);
        if (xB.xCentre * xAxisToTest > fRa + fRb) {

            return false;
        }

        xAxisToTest = Asura_Vector_3(0.0f, 1.0f, 0.0f) ^ xB.axOrientationUnitVectors[1];
        fRa = xHalfLengthsForA.x * Abs(Asura_Vector_3(1.0f, 0.0f, 0.0f) * xAxisToTest) +
              xHalfLengthsForA.y * Abs(Asura_Vector_3(0.0f, 1.0f, 0.0f) * xAxisToTest) +
              xHalfLengthsForA.z * Abs(Asura_Vector_3(0.0f, 0.0f, 1.0f) * xAxisToTest);
        fRb = xB.xHalfLengths.x * Abs(xB.axOrientationUnitVectors[0] * xAxisToTest) +
              xB.xHalfLengths.y * Abs(xB.axOrientationUnitVectors[1] * xAxisToTest) +
              xB.xHalfLengths.z * Abs(xB.axOrientationUnitVectors[2] * xAxisToTest);
        if (xB.xCentre * xAxisToTest > fRa + fRb) {

            return false;
        }

        xAxisToTest = Asura_Vector_3(0.0f, 0.0f, 1.0f) ^ xB.axOrientationUnitVectors[2];
        fRa = xHalfLengthsForA.x * Abs(Asura_Vector_3(1.0f, 0.0f, 0.0f) * xAxisToTest) +
              xHalfLengthsForA.y * Abs(Asura_Vector_3(0.0f, 1.0f, 0.0f) * xAxisToTest) +
              xHalfLengthsForA.z * Abs(Asura_Vector_3(0.0f, 0.0f, 1.0f) * xAxisToTest);
        fRb = xB.xHalfLengths.x * Abs(xB.axOrientationUnitVectors[0] * xAxisToTest) +
              xB.xHalfLengths.y * Abs(xB.axOrientationUnitVectors[1] * xAxisToTest) +
              xB.xHalfLengths.z * Abs(xB.axOrientationUnitVectors[2] * xAxisToTest);
        if (xB.xCentre * xAxisToTest > fRa + fRb) {

            return false;
        }
    }
    return true;
}
// match: 0x00CD3BF0
bool Asura_OrientedVolume::Overlaps(const Asura_Quat &xOrient, const Asura_Bounding_Box xOBB, const Asura_Bounding_Box &xAABB)
{
    if (xOrient.w == 1.0f) {


        return xOBB.Intersects(xAABB);
    }



    Asura_Vector_3 xCentre = xAABB.CalculateCentre();
    Asura_Vector_3 xBoundingBoxAHalfLengths(xAABB.MaxX - xCentre.x, xAABB.MaxY - xCentre.y, xAABB.MaxZ - xCentre.z);


    Asura_OBB_AdjustedForIntersectionTest xB;
    xB.xCentre = xOBB.CalculateCentre();
    xB.xHalfLengths.x = xOBB.MaxX - xB.xCentre.x;
    xB.xHalfLengths.y = xOBB.MaxY - xB.xCentre.y;
    xB.xHalfLengths.z = xOBB.MaxZ - xB.xCentre.z;
    xB.xCentre -= xCentre;
    xB.axOrientationUnitVectors[0] = xOrient.RotateVector(Asura_Vector_3(1.0f, 0.0f, 0.0f));
    xB.axOrientationUnitVectors[1] = xOrient.RotateVector(Asura_Vector_3(0.0f, 1.0f, 0.0f));
    xB.axOrientationUnitVectors[2] = xOrient.RotateVector(Asura_Vector_3(0.0f, 0.0f, 1.0f));
    return Asura_OBBIntersectTest(xBoundingBoxAHalfLengths, xB);
}
