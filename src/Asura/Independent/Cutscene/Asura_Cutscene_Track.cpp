#include "Cutscene/Asura_Cutscene_Track.h"







// match: 0x00D49450
Asura_Cutscene_Track::Asura_Cutscene_Track()
{
    NumberOfPivots = 0;
    Pivots = NULL;
    NumberOfSections = 0;
    TotalLengths = NULL;
    TrackLength = 0.0f;
    PointArrivalTimes = NULL;
    PointDurations = NULL;
    PointFlags = NULL;
    m_uTrackFlags = 0;
    m_pxPointOrientations = NULL;
    m_pfSubTotalLengths = NULL;
    m_pfPointSpeeds = NULL;




}

// match: 0x00D495C0
Asura_Cutscene_Track::~Asura_Cutscene_Track()
{
    delete[] Pivots;
    delete[] TotalLengths;
    delete[] m_pfSubTotalLengths;
    delete[] PointArrivalTimes;
    delete[] PointFlags;
    delete[] PointDurations;
    delete[] m_pxPointOrientations;
    delete[] m_pfPointSpeeds;

    Pivots = NULL;
    TotalLengths = NULL;
    m_pfSubTotalLengths = NULL;
    PointArrivalTimes = NULL;
    PointFlags = NULL;
    PointDurations = NULL;
    m_pxPointOrientations = NULL;
    m_pfPointSpeeds = NULL;






}
// match: 0x00D49790
void Asura_Cutscene_Track::Copy(const Asura_Cutscene_Track *pxTrack)
{
    int iNumberOfPoints = pxTrack->GetNumberOfPoints();
    m_uTrackFlags = pxTrack->m_uTrackFlags;

    SetPoints(iNumberOfPoints, pxTrack->GetPoints());

    for (int i = 0; i < iNumberOfPoints; ++i) {

        PointArrivalTimes[i] = pxTrack->PointArrivalTimes[i];
        PointFlags[i] = pxTrack->PointFlags[i];
        m_pxPointOrientations[i] = pxTrack->m_pxPointOrientations[i];
    }

    if (pxTrack->PointDurations) {

        PointDurations = new(__FILE__, __LINE__, 0) float[iNumberOfPoints];
        for (int i = 0; i < iNumberOfPoints; ++i) {

            PointDurations[i] = pxTrack->PointDurations[i];
        }
    }

    TrackName = pxTrack->TrackName;

    CalculateLengths();
}






























































// match: 0x00D49980
void Asura_Cutscene_Track::SetPoints(int numberOfPoints, const Asura_Vector_3 *points)
{

    int i;

    delete[] Pivots;
    Pivots = NULL;
    delete[] TotalLengths;
    TotalLengths = NULL;
    delete[] m_pfSubTotalLengths;
    m_pfSubTotalLengths = NULL;
    delete[] PointArrivalTimes;
    PointArrivalTimes = NULL;
    delete[] PointDurations;
    PointDurations = NULL;
    delete[] PointFlags;
    PointFlags = NULL;
    delete[] m_pxPointOrientations;
    m_pxPointOrientations = NULL;
    delete[] m_pfPointSpeeds;
    m_pfPointSpeeds = NULL;









    ASURA_ASSERT(numberOfPoints>=1, "");
    ASURA_ASSERT(points, "");

    NumberOfSections = 0;
    TotalLengths = NULL;
    TrackLength = 0.0f;




    if (numberOfPoints == 1) {



        NumberOfPivots = 1;
        Pivots = new(__FILE__, __LINE__, 0) Asura_Vector_3[NumberOfPivots];
        Pivots[0] = points[0];

    } else {

        NumberOfPivots = numberOfPoints + 2;
        Pivots = new(__FILE__, __LINE__, 0) Asura_Vector_3[NumberOfPivots];

        for (i = 0; i < numberOfPoints; ++i) {

            Pivots[i + 1] = points[i];
        }


        CalculateEndControlPoints();

        NumberOfSections = numberOfPoints - 1;
    }



    PointArrivalTimes = numberOfPoints > 0 ? new(__FILE__, __LINE__, 0) float[numberOfPoints] : NULL;
    for (i = 0; i < numberOfPoints; ++i) {

        PointArrivalTimes[i] = static_cast<float>(i);
    }


    PointFlags = numberOfPoints > 0 ? new(__FILE__, __LINE__, 0) int[numberOfPoints] : NULL;
    for (i = 0; i < numberOfPoints; ++i) {

        PointFlags[i] = 0;
    }


    m_pxPointOrientations = numberOfPoints > 0 ? new(__FILE__, __LINE__, 0) Asura_Quat[numberOfPoints] : NULL;
    for (i = 0; i < numberOfPoints; ++i) {

        m_pxPointOrientations[i].x = 0.0f;
        m_pxPointOrientations[i].y = 0.0f;
        m_pxPointOrientations[i].z = 0.0f;
        m_pxPointOrientations[i].w = 1.0f;
    }
}
// match: 0x00D4A0F0
void Asura_Cutscene_Track::CalculateEndControlPoints()
{
    if (NumberOfPivots < 4) { return; }
    ASURA_ASSERT(Pivots, "");

    if ((m_uTrackFlags & 0x20) && GetNumberOfPoints() >= 3) {

        Pivots[0] = Pivots[NumberOfPivots - 3];
        Pivots[NumberOfPivots - 1] = Pivots[2];

    } else {

        Pivots[0] = Pivots[1] * 2.0f - Pivots[2];
        Pivots[NumberOfPivots - 1] = Pivots[NumberOfPivots - 2] * 2.0f - Pivots[NumberOfPivots - 3];
    }

}
// match: 0x00D4A2F0
void Asura_Cutscene_Track::CalculateLengths()
{
    if (NumberOfPivots == 1) { return; }
    CalculateEndControlPoints();


    if (!TotalLengths) {

        TotalLengths = NumberOfSections >= 0 ? new(__FILE__, __LINE__, 0) float[NumberOfSections + 1] : NULL;
    }

    if (!m_pfSubTotalLengths && (m_uTrackFlags & 0x40)) {

        m_pfSubTotalLengths = NumberOfSections * 20 >= 0 ? new(__FILE__, __LINE__, 0) float[NumberOfSections * 20 + 1] : NULL;
    }

    TotalLengths[0] = 0.0f;
    float *pfSubTotal = m_pfSubTotalLengths;
    TrackLength = 0.0f;
    for (int i = 0; i < NumberOfSections; ++i) {

        float fLength = 0.0f;

        if (PointFlags[i] & 1) {

            fLength = (Pivots[i + 2] - Pivots[i + 1]).Magnitude();

            if (m_uTrackFlags & 0x40) {

                for (int j = 0; j < 20; ++j) {

                    *pfSubTotal++ = TrackLength + j * fLength / 20.0f;
                }
            }

        } else {



            Asura_Vector_3 axSegmentPoints[21];

            for (int j = 0; j <= 20; ++j) {

                float f = static_cast<float>(j) / 20.0f;
                GetPosition(i, f, &axSegmentPoints[j]);
            }

            for (int j = 0; j < 20; ++j) {

                if (m_uTrackFlags & 0x40) {

                    *pfSubTotal++ = TrackLength + fLength;
                }
                fLength += (axSegmentPoints[j] - axSegmentPoints[j + 1]).Magnitude();
            }
        }

        TrackLength += fLength;

        TotalLengths[i + 1] = TrackLength;
    }
    if (pfSubTotal) { *pfSubTotal = TrackLength; }




    if (m_uTrackFlags & 0x80) {

        if (!m_pfPointSpeeds) {

            m_pfPointSpeeds = NumberOfSections >= 0 ? new(__FILE__, __LINE__, 0) float[NumberOfSections + 1] : NULL;
        }



        for (int i = 0; i <= NumberOfSections; ++i) {

            if (PointFlags[i] & 2) {

                m_pfPointSpeeds[i] = 0.0f;
                continue;
            }

            int iStart = i ? i - 1 : 0;
            int iEnd = i < NumberOfSections ? i + 1 : NumberOfSections;

            float fTime = PointArrivalTimes[iEnd] - PointArrivalTimes[iStart];
            if (PointDurations) { fTime -= PointDurations[iStart]; }
            if (fTime != 0.0f) {

                m_pfPointSpeeds[i] = (TotalLengths[iEnd] - TotalLengths[iStart]) / fTime;

            } else {

                m_pfPointSpeeds[i] = 0.0f;
            }
        }


        for (int i = 0; i <= NumberOfSections; ++i) {

            if (PointFlags[i] & 2) { continue; }


            float fSpeed1 = m_pfPointSpeeds[i];
            if (i) {

                float fTime = PointArrivalTimes[i] - PointArrivalTimes[i - 1];
                if (PointDurations) { fTime -= PointDurations[i - 1]; }

                if (fTime != 0.0f) {

                    fSpeed1 = (TotalLengths[i] - TotalLengths[i - 1]) * 2.0f / fTime - m_pfPointSpeeds[i - 1];
                    if (fSpeed1 < 0.0f) { fSpeed1 = 0.0f; }
                }
            }


            float fSpeed2 = m_pfPointSpeeds[i];
            if (i < NumberOfSections) {

                float fTime = PointArrivalTimes[i + 1] - PointArrivalTimes[i];
                if (PointDurations) { fTime -= PointDurations[i]; }

                if (fTime != 0.0f) {

                    fSpeed2 = (TotalLengths[i + 1] - TotalLengths[i]) * 2.0f / fTime - m_pfPointSpeeds[i + 1];
                    if (fSpeed2 < 0.0f) { fSpeed2 = 0.0f; }
                }
            }


            m_pfPointSpeeds[i] = (fSpeed1 + fSpeed2) / 2.0f;
        }
        if ((m_uTrackFlags & 0x10) && (m_uTrackFlags & 0x20)) {


            if (m_pfPointSpeeds[0] == 0.0f || m_pfPointSpeeds[NumberOfSections] == 0.0f) {


                m_pfPointSpeeds[0] = 0.0f;
                m_pfPointSpeeds[NumberOfSections] = 0.0f;

            } else {


                m_pfPointSpeeds[0] += m_pfPointSpeeds[NumberOfSections];
                m_pfPointSpeeds[0] /= 2.0f;
                m_pfPointSpeeds[NumberOfSections] = m_pfPointSpeeds[0];
            }
        }
    }
}
// match: 0x00D4AE30
void Asura_Cutscene_Track::GetPositionFromDistance(float distanceAlongTrack, Asura_Vector_3 *output) const
{

    if (NumberOfPivots == 1) {

        *output = Pivots[0];
        return;
    }


    int iSection;
    float fLerp;
    GetLerpAndSectionFromDistance(distanceAlongTrack, fLerp, iSection);


    GetPosition(iSection, fLerp, output);



}
// match: 0x00D4AF30
void Asura_Cutscene_Track::GetPositionFromTime(float fTime, Asura_Vector_3 *pxOutput, const Asura_Cutscene_Track *pxNextTrack) const
{

    if (NumberOfPivots == 1) {


        *pxOutput = Pivots[0];


    } else {

        float fCappedTime = ConvertTimeToBeInRange(fTime);

        int iSection;
        float fLerp;
        GetLerpAndSectionFromTime(fCappedTime, fLerp, iSection, 0);



        GetPosition(iSection, fLerp, pxOutput);
    }


    if (m_uTrackFlags & 1) {

        float fEndTime = GetEndTime();
        if (fTime > fEndTime && pxNextTrack) {

            float fNextStart = pxNextTrack->GetStartTime();
            if (fNextStart > fEndTime) {

                float fLerp = (fTime - fEndTime) / (fNextStart - fEndTime);
                if (fLerp > 1.0f) { fLerp = 1.0f; }

                Asura_Vector_3 xDestination;
                pxNextTrack->GetPositionFromTime(fNextStart, &xDestination, NULL);

                *pxOutput += (xDestination - *pxOutput) * fLerp;
            }
        }
    }
}


// match: 0x00D4B170
void Asura_Cutscene_Track::GetDirectionFromDistance(float distanceAlongTrack, Asura_Vector_3 *output) const
{
    if (NumberOfPivots == 1) {

        Asura_Matrix_3x3 xMat;
        m_pxPointOrientations[0].ToMatrix(xMat);
        output->x = xMat.e13;
        output->y = xMat.e23;
        output->z = xMat.e33;

    } else {

        const float fDIST_SAMPLE_DELTA = 0.1f;

        Asura_Vector_3 p1, p2;

        GetPositionFromDistance(distanceAlongTrack - fDIST_SAMPLE_DELTA, &p1);
        GetPositionFromDistance(distanceAlongTrack + fDIST_SAMPLE_DELTA, &p2);

        *output = p2 - p1;
        if (output->x != 0.0f || output->y != 0.0f || output->z != 0.0f) {

            output->Normalise();
        }
    }
}
// match: 0x00D4B360
void Asura_Cutscene_Track::GetDirectionFromTime(float fTime, Asura_Vector_3 *pxOutput, const Asura_Cutscene_Track *pxNextTrack) const
{
    if (NumberOfPivots == 1) {


        Asura_Matrix_3x3 xMat;
        m_pxPointOrientations[0].ToMatrix(xMat);
        pxOutput->x = xMat.e13;
        pxOutput->y = xMat.e23;
        pxOutput->z = xMat.e33;


    } else {


        float fDistance = GetDistanceFromTime(fTime);
        GetDirectionFromDistance(fDistance, pxOutput);
    }


    if (m_uTrackFlags & 1) {

        float fEndTime = GetEndTime();
        if (fTime > fEndTime && pxNextTrack) {

            float fNextStart = pxNextTrack->GetStartTime();
            if (fNextStart > fEndTime) {

                float fLerp = (fTime - fEndTime) / (fNextStart - fEndTime);
                if (fLerp > 1.0f) { fLerp = 1.0f; }

                Asura_Vector_3 xEndDirection;
                pxNextTrack->GetDirectionFromTime(fNextStart, &xEndDirection, NULL);

                if (*pxOutput != xEndDirection) {


                    Asura_Matrix_3x3 xMat1, xMat2;
                    Asura_Maths::OrientationFromDirection(xMat1, *pxOutput);
                    Asura_Maths::OrientationFromDirection(xMat2, xEndDirection);

                    Asura_Quat xQuat1, xQuat2;
                    xQuat1.FromMatrix(xMat1);
                    xQuat2.FromMatrix(xMat2);

                    Asura_Quat xQuat;
                    xQuat.Slerp(xQuat1, xQuat2, fLerp);
                    Asura_Matrix_3x3 xMat;
                    xQuat.ToMatrix(xMat);

                    pxOutput->x = xMat.e13;
                    pxOutput->y = xMat.e23;
                    pxOutput->z = xMat.e33;
                }
            }
        }
    }
}
// match: 0x00D4B720
void Asura_Cutscene_Track::GetPointOrientationFromDistance(float fDistance, Asura_Matrix_3x3 *pxOutput) const
{
    ASURA_ASSERT(pxOutput, "");
    ASURA_ASSERT(NumberOfPivots, "");


    if (NumberOfPivots == 1) {

        m_pxPointOrientations[0].ToMatrix(*pxOutput);
        return;
    }


    int iSection;
    float fLerp;
    GetLerpAndSectionFromDistance(fDistance, fLerp, iSection);


    Asura_Quat xQuat;
    xQuat.Slerp(m_pxPointOrientations[iSection], m_pxPointOrientations[iSection + 1], fLerp);

    xQuat.ToMatrix(*pxOutput);

}
// match: 0x00D4B920
void Asura_Cutscene_Track::GetPointOrientationFromTime(float fTime, Asura_Matrix_3x3 *pxOutput) const
{
    ASURA_ASSERT(pxOutput, "");
    ASURA_ASSERT(NumberOfPivots, "");


    if (NumberOfPivots == 1) {

        m_pxPointOrientations[0].ToMatrix(*pxOutput);
        return;
    }


    int iSection;
    float fLerp;
    GetLerpAndSectionFromTime(fTime, fLerp, iSection, 0);

    Asura_Quat xQuat;
    xQuat.Slerp(m_pxPointOrientations[iSection], m_pxPointOrientations[iSection + 1], fLerp);

    xQuat.ToMatrix(*pxOutput);

}

// match: 0x00D4BB20
void Asura_Cutscene_Track::GetOrientationFromDistance(float fDistanceAlongTrack, Asura_Matrix_3x3 *pxOutput) const
{


    Asura_Euler_3 xEulerFromPoints;
    if (m_uTrackFlags & 6) {

        Asura_Matrix_3x3 xMat;
        GetPointOrientationFromDistance(fDistanceAlongTrack, &xMat);


        if (m_uTrackFlags & 2) {

            *pxOutput = xMat;
            return;
        }
        xEulerFromPoints.FromMatrix(xMat);
    }



    Asura_Euler_3 xEulerFromTrack;
    {

        Asura_Vector_3 xDirection;
        Asura_Matrix_3x3 xMat;

        GetDirectionFromDistance(fDistanceAlongTrack, &xDirection);

        if (!(m_uTrackFlags & 8)) {

            xDirection.y = 0.0f;
            if (xDirection.x == 0.0f && xDirection.z == 0.0f) { xDirection.x = 1.0f; }

            xDirection.Normalise();
        }

        Asura_Maths::OrientationFromDirection(xMat, xDirection);


        if (!(m_uTrackFlags & 4)) {

            *pxOutput = xMat;
            return;
        }
        xEulerFromTrack.FromMatrix(xMat);
    }



    xEulerFromTrack.z = xEulerFromPoints.z;

    xEulerFromTrack.ToMatrix(*pxOutput);
}
// match: 0x00D4BD90
void Asura_Cutscene_Track::GetOrientationFromTimeMain(float fTime, Asura_Matrix_3x3 *pxOutput) const
{


    Asura_Euler_3 xEulerFromPoints;
    if (m_uTrackFlags & 6) {

        Asura_Matrix_3x3 xMat;
        GetPointOrientationFromTime(fTime, &xMat);


        if (m_uTrackFlags & 2) {

            *pxOutput = xMat;
            return;
        }
        xEulerFromPoints.FromMatrix(xMat);
    }



    Asura_Euler_3 xEulerFromTrack;
    {

        float fDistance = GetDistanceFromTime(fTime);


        Asura_Vector_3 xDirection;
        Asura_Matrix_3x3 xMat;

        GetDirectionFromDistance(fDistance, &xDirection);

        if (!(m_uTrackFlags & 8)) {

            xDirection.y = 0.0f;
            if (xDirection.x == 0.0f && xDirection.z == 0.0f) { xDirection.x = 1.0f; }

            xDirection.Normalise();
        }

        Asura_Maths::OrientationFromDirection(xMat, xDirection);


        if (!(m_uTrackFlags & 4)) {

            *pxOutput = xMat;
            return;
        }
        xEulerFromTrack.FromMatrix(xMat);
    }



    xEulerFromTrack.z = xEulerFromPoints.z;

    xEulerFromTrack.ToMatrix(*pxOutput);
}

// match: 0x00D4C020
void Asura_Cutscene_Track::GetOrientationFromTime(float fTime, Asura_Matrix_3x3 *pxOutput, const Asura_Cutscene_Track *pxNextTrack) const
{

    GetOrientationFromTimeMain(fTime, pxOutput);



    if (m_uTrackFlags & 1) {

        float fEndTime = GetEndTime();
        if (fTime > fEndTime && pxNextTrack) {

            float fNextStart = pxNextTrack->GetStartTime();
            if (fNextStart > fEndTime) {

                float fLerp = (fTime - fEndTime) / (fNextStart - fEndTime);
                if (fLerp > 1.0f) { fLerp = 1.0f; }

                Asura_Matrix_3x3 xEndOrient;
                pxNextTrack->GetOrientationFromTimeMain(fNextStart, &xEndOrient);



                Asura_Quat xQuat1, xQuat2;
                xQuat1.FromMatrix(*pxOutput);
                xQuat2.FromMatrix(xEndOrient);

                Asura_Quat xQuat;
                xQuat.Slerp(xQuat1, xQuat2, fLerp);

                xQuat.ToMatrix(*pxOutput);
            }
        }
    }

}
// match: 0x00D4C250
float Asura_Cutscene_Track::GetDistanceFromTime(float fTime) const
{


    if (NumberOfPivots <= 1) { return 0.0f; }


    int iSection;
    float fLerp;
    GetLerpAndSectionFromTime(fTime, fLerp, iSection, 0x40);


    float fDistance = TotalLengths[iSection];
    fDistance += (TotalLengths[iSection + 1] - TotalLengths[iSection]) * fLerp;

    return fDistance;
}

// match: 0x00D4C370
int Asura_Cutscene_Track::GetNumberOfPoints() const
{
    if (NumberOfPivots <= 1) { return NumberOfPivots; }
    return NumberOfPivots - 2;
}
// match: 0x00D4C3D0
Asura_Vector_3 *Asura_Cutscene_Track::GetPoints() const
{
    if (NumberOfPivots <= 1) { return Pivots; }
    return Pivots + 1;
}
// match: 0x00D4C430
float Asura_Cutscene_Track::GetStartTime() const
{
    return PointArrivalTimes[0];
}
// match: 0x00D4C470
float Asura_Cutscene_Track::GetEndTime() const
{
    float fTime = PointArrivalTimes[GetNumberOfPoints() - 1];
    if (PointDurations) {

        fTime += PointDurations[GetNumberOfPoints() - 1];
    }
    return fTime;
}























































































































































































// match: 0x00D4CD50
void Asura_Cutscene_Track::GetOrientationAtPoint(int iIndex, Asura_Matrix_3x3 &xMat) const
{
    ASURA_ASSERT(iIndex>=0 && iIndex<GetNumberOfPoints(), "Track point index out of range");
    m_pxPointOrientations[iIndex].ToMatrix(xMat);
}
// match: 0x00D4CE20
void Asura_Cutscene_Track::SetOrientationAtPoint(int iIndex, const Asura_Matrix_3x3 &xMat)
{
    ASURA_ASSERT(iIndex>=0 && iIndex<GetNumberOfPoints(), "Track point index out of range");
    m_pxPointOrientations[iIndex].FromMatrix(xMat);
}
// match: 0x00D4CEF0
float Asura_Cutscene_Track::ConvertTimeToBeInRange(float fTime) const
{
    float fStartTime = GetStartTime();
    float fEndTime = GetEndTime();

    if (fTime < fStartTime) { fTime = fStartTime; }

    if (fTime > fEndTime) {

        float fDuration = fEndTime - fStartTime;
        if ((m_uTrackFlags & 0x10) && fDuration > 0.0f) {


            float fLoops = (fTime - fStartTime) / fDuration;

            fLoops -= static_cast<float>(Asura_Maths::FloatToInt_Chop(fLoops));

            fTime = fDuration * fLoops + fStartTime;


            if (fTime < fStartTime) { fTime = fStartTime; }
            if (fTime > fEndTime) { fTime = fEndTime; }



        } else {


            fTime = fEndTime;
        }
    }
    return fTime;
}
