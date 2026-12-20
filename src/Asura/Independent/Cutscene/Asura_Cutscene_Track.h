#pragma once

#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"

class Asura_Chunk_Stream;

// vtable: 0x0193F378
class Asura_Cutscene_Track {
public:
    Asura_Cutscene_Track();
    virtual ~Asura_Cutscene_Track();
    void Copy(const Asura_Cutscene_Track *);

private:
    int GetChunkBufferSize();
    void FillInChunkBuffer(char *&);

public:
    void LoadFromChunkBuffer(int, int, int, int);
    void InitialiseFromChunkBuffer(const char *&);
    void WriteToChunkStream(Asura_Chunk_Stream &) const;
    virtual void SetPoints(int, const Asura_Vector_3 *);
    void CalculateEndControlPoints();
    void CalculateLengths();
    void GetPositionFromTime(float, Asura_Vector_3 *, const Asura_Cutscene_Track *) const;
    void GetPositionFromDistance(float, Asura_Vector_3 *) const;
    void GetDirectionFromTime(float, Asura_Vector_3 *, const Asura_Cutscene_Track *) const;
    void GetDirectionFromDistance(float, Asura_Vector_3 *) const;
    void GetOrientationFromTime(float, Asura_Matrix_3x3 *, const Asura_Cutscene_Track *) const;
    void GetOrientationFromDistance(float, Asura_Matrix_3x3 *) const;
    float GetSpeedFromTime(float) const;
    float GetSpeedFromDistance(float) const;
    float GetDistanceFromTime(float) const;
    float GetLength() const;
    float GetStartTime() const;
    float GetEndTime() const;
    void GetOrientationAtPoint(int, Asura_Matrix_3x3 &) const;
    void SetOrientationAtPoint(int, const Asura_Matrix_3x3 &);
    int GetNumberOfPoints() const;
    Asura_Vector_3 *GetPoints() const;
    float GetDistanceAtPoint(int) const;
    int NumberOfPivots;
    Asura_Vector_3 *Pivots;
    float *PointArrivalTimes;
    float *PointDurations;
    int *PointFlags;
    float *m_pfPointSpeeds;
    unsigned int m_uTrackFlags;

protected:
    void GetPointOrientationFromDistance(float, Asura_Matrix_3x3 *) const;
    void GetPointOrientationFromTime(float, Asura_Matrix_3x3 *) const;
    float ConvertTimeToBeInRange(float) const;
    void GetOrientationFromTimeMain(float, Asura_Matrix_3x3 *) const;
    void GetLerpAndSectionFromDistance(float, float &, int &) const;
    void GetLerpAndSectionFromTime(float, float &, int &, unsigned int) const;
    void GetPosition(int, float, Asura_Vector_3 *) const;
    int NumberOfSections;
    float *TotalLengths;
    float TrackLength;
    Asura_Quat *m_pxPointOrientations;
    float *m_pfSubTotalLengths;

public:
    Asura_String TrackName;
};

float LengthOfTrackSection(Asura_Vector_3 *axPivots, int iSectionFlags);
void SmoothTrackPosition(const Asura_Vector_3 *pivots, float u, Asura_Vector_3 *output);
