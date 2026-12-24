#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"

class Asura_Chunk_Stream;
class Asura_Quat;
class Asura_RGBA;
class Asura_Vector_3;

// guess: Asura_Spline_Point_Flags: named after this header, whose class tests flag 1 for straight sections
// pdbx: 0x3C6C, 4 bytes
enum Asura_Spline_Point_Flags {
    Asura_Spline_Point_Flag_Straight = 1,
    Asura_Spline_Point_Flag_First_Unreserved_Flag = 16,
};


















// match: 0x00B503B0
template <typename T>
bool AddCollectionElement(Asura_Collection_Vector<T> &xCollection, const T &xValue, unsigned int uInsertAfter)
{









    return xCollection.InsertIndex(uInsertAfter + 1, xValue);
}
// match: 0x00B50470
template <typename T> void RemoveCollectionElement(Asura_Collection_Vector<T> &xCollection, unsigned int uIndex)
{
    xCollection.EraseIndex(uIndex);








}
// pdbx: 0x3F79, 60 bytes (instantiated as Asura_Spline<Asura_Vector_3>)
// vtable: 0x0191A8AC
template <typename T>
class Asura_Spline {
public:

    // match: 0x00B494F0
    Asura_Spline()
        : m_uNumberOfPoints(0)
        , m_xPositions()
        , m_xSectionFlags()
        , m_xCumulativeLengths()
        , m_fInverseTotalLength(0.0f)
    {
    }
    Asura_Spline(unsigned int, T *);
    Asura_Spline(const Asura_Spline<T> &);
    Asura_Spline(unsigned int);
    virtual ~Asura_Spline();
    Asura_Spline<T> &operator=(const Asura_Spline<T> &);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &) const;
    float GetLengthOfSection(unsigned int) const;
    float GetCumulativeLength(unsigned int) const;
    float GetTotalLength() const;
    float GetPositionFromDistance(float, T &) const;
    float GetTangentFromDistance(float, T &) const;
    float GetCurvatureFromDistance(float, T &) const;
    float GetProportionAlongSpline(float) const;
    // match: 0x00E0FD70
    unsigned int GetNumberOfPoints() const { return m_uNumberOfPoints; }
    T &GetPointPosition(unsigned int);
    const T &GetPointPosition(unsigned int) const;
    unsigned char GetSectionFlags(unsigned int) const;
    void RenderLines(const Asura_RGBA &, const Asura_RGBA &, const bool);
    void CopyFrom(const Asura_Spline<T> *);
    void CalculateLengths();
    void SetPointPosition(unsigned int, const T &);
    virtual void SetPointPositions(unsigned int, const T *);
    virtual void CalculateEndControlPoints();
    virtual bool AddPoint(const unsigned int, const T &);
    virtual void RemovePoint(const unsigned int);
    virtual void OnChanged();
    void AddSectionFlag(unsigned int, const unsigned char);
    void RemoveSectionFlag(unsigned int, const unsigned char);
protected:
    void GetPositionInSection(unsigned int, float, T &) const;
    void GetTangentInSection(unsigned int, float, T &) const;
    void GetCurvatureInSection(unsigned int, float, T &) const;
    float GetLerpAndSectionFromDistance(float, float &, unsigned int &) const;
    bool RenderSection(const bool, const T &, const T &, const float, const float, T &, T &);
    void CalcColours(const Asura_RGBA &, const Asura_RGBA &);
    enum { NUM_COLOURS = 16 };
    static Asura_RGBA s_xBaseColour;
    static Asura_RGBA s_xCustomColour;
    static unsigned int s_auSplineColours[16];
    enum { CHUNK_VERSION = 1 };
    /* 0x0004 */ unsigned int m_uNumberOfPoints;
    /* 0x0008 */ Asura_Collection_Vector<T> m_xPositions;
    /* 0x0018 */ Asura_Collection_Vector<unsigned char> m_xSectionFlags;
    /* 0x0028 */ Asura_Collection_Vector<float> m_xCumulativeLengths;
    /* 0x0038 */ float m_fInverseTotalLength;
};


// match: 0x00B495A0
template <typename T>
inline Asura_Spline<T>::~Asura_Spline()
{
}
// match: 0x016BCBC0
template <typename T>
inline Asura_Spline<T>::Asura_Spline(unsigned int uMaxPoints)
    : m_uNumberOfPoints(0), m_xPositions(), m_xSectionFlags(), m_xCumulativeLengths(), m_fInverseTotalLength(0.0f)
{
    m_xPositions.Reserve(uMaxPoints + 2);
    m_xCumulativeLengths.Reserve(uMaxPoints);
    m_xSectionFlags.Reserve(uMaxPoints);
}
// match: 0x00B49620
template <typename T>
inline void Asura_Spline<T>::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= CHUNK_VERSION, "Unrecognised chunk version");


    const unsigned int uOldNumberOfPoints = m_uNumberOfPoints;

    xStream >> m_uNumberOfPoints;
    ASURA_ASSERT(( m_uNumberOfPoints == uOldNumberOfPoints ) || ( uOldNumberOfPoints == 0 ), "Number of track points has changed since last load.");
    ASURA_ASSERT(m_uNumberOfPoints >= 3, "Should be at least 3 control points for spline");
    const unsigned int uNumberOfPositionsIgnoringEnds = m_uNumberOfPoints - 2;

    m_xPositions.Reserve(m_uNumberOfPoints);

    m_xCumulativeLengths.Reserve(uNumberOfPositionsIgnoringEnds);
    m_xSectionFlags.Reserve(uNumberOfPositionsIgnoringEnds);

    if (uVersion == 0)
    {
        T xPosition;
        for (unsigned int u = 0; u < m_uNumberOfPoints; ++u)
        {
            xStream >> xPosition;
            m_xPositions.PushBack(xPosition);
        }

        float fLength;
        for (unsigned int u = 0; u < uNumberOfPositionsIgnoringEnds; ++u)
        {
            xStream >> fLength;
            m_xCumulativeLengths.PushBack(fLength);
        }

        unsigned char ucFlags;
        for (unsigned int u = 0; u < uNumberOfPositionsIgnoringEnds; ++u)
        {
            xStream >> ucFlags;
            m_xSectionFlags.PushBack(ucFlags);
        }
    }
    else
    {
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xPositions, xStream);
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xCumulativeLengths, xStream);
        Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xSectionFlags, xStream);
    }

    xStream >> m_fInverseTotalLength;

}
// match: 0x00B499D0
template <typename T> inline void Asura_Spline<T>::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << CHUNK_VERSION;
    xStream << m_uNumberOfPoints;

    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xPositions, xStream);
    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xCumulativeLengths, xStream);
    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xSectionFlags, xStream);

    xStream << m_fInverseTotalLength;
}




// match: 0x00CDA5C0
template <typename T>
float Asura_Spline<T>::GetCumulativeLength(unsigned int uIndex) const
{
    if (m_uNumberOfPoints < 2) return 0.0f;
    ASURA_ASSERT(uIndex < (m_uNumberOfPoints - 2), "Index out of range");

    return m_xCumulativeLengths[uIndex];
}
// match: 0x00CDA510
template <typename T> float Asura_Spline<T>::GetTotalLength() const
{
    return GetCumulativeLength(m_uNumberOfPoints - 3);
}
// match: 0x00DF1AD0
template <typename T>
float Asura_Spline<T>::GetPositionFromDistance(float fDistance, T &xOutput) const
{
    unsigned int uSection = 0;
    float fLerp = 0.0f;
    GetLerpAndSectionFromDistance(fDistance, fLerp, uSection);
    GetPositionInSection(uSection, fLerp, xOutput);

    return fDistance;
}
// match: 0x00DF1BD0
template <typename T>
float Asura_Spline<T>::GetTangentFromDistance(float fDistance, T &xOutput) const
{
    unsigned int uSection = 0;
    float fLerp = 0.0f;
    GetLerpAndSectionFromDistance(fDistance, fLerp, uSection);
    GetTangentInSection(uSection, fLerp, xOutput);

    return fDistance;
}


































// match: 0x00CDA1C0
template <typename T>
void Asura_Spline<T>::CopyFrom(const Asura_Spline *pxFrom)
{
    m_uNumberOfPoints = pxFrom->m_uNumberOfPoints;
    m_xPositions = pxFrom->m_xPositions;
    m_xCumulativeLengths = pxFrom->m_xCumulativeLengths;
    m_xSectionFlags = pxFrom->m_xSectionFlags;
}
// match: 0x00B4B610
template <typename T> void Asura_Spline<T>::CalculateLengths()
{
    if (m_uNumberOfPoints <= 3) return;

    const unsigned int uNumSections = m_uNumberOfPoints - 2;

    m_xCumulativeLengths.Clear();
    m_xCumulativeLengths.Reserve(uNumSections);

    float fTrackLength = 0.0f;
    m_xCumulativeLengths.PushBack(0.0f);
    for (unsigned int uSection = 0; uSection < uNumSections - 1; uSection++)
    {
        float fLength = 0.0f;

        if (m_xSectionFlags[uSection] & Asura_Spline_Point_Flag_Straight)
        {
            fLength = (m_xPositions[uSection + 2] - m_xPositions[uSection + 1]).Magnitude();
        }
        else
        {


            T axSegmentPoints[21];

            for (unsigned int uSubSection = 0; uSubSection <= 20; uSubSection++)
            {
                const float f = uSubSection / 20.0f;
                GetPositionInSection(uSection, f, axSegmentPoints[uSubSection]);
            }

            for (unsigned int uSubSection = 0; uSubSection < 20; uSubSection++)
            {
                fLength += (axSegmentPoints[uSubSection] - axSegmentPoints[uSubSection + 1]).Magnitude();
            }
        }

        fTrackLength += fLength;

        m_xCumulativeLengths.PushBack(fTrackLength);
    }
    m_fInverseTotalLength = fTrackLength > 0.0f ? 1.0f / fTrackLength : 0.0f;
}
// match: 0x011F1FF0
template <typename T> inline T &Asura_Spline<T>::GetPointPosition(unsigned int uIndex)
{
    ASURA_ASSERT(uIndex < m_uNumberOfPoints, "Index out of range");
    return m_xPositions[uIndex];
}






// match: 0x00B49AA0
template <typename T>
void Asura_Spline<T>::SetPointPositions(unsigned int uNumberOfPoints, const T *pxPoints)
{
    ASURA_ASSERT(uNumberOfPoints >= 1 && pxPoints, "No points");
    if (!uNumberOfPoints || !pxPoints) return;


    m_xPositions.Clear();
    m_xCumulativeLengths.Clear();
    m_xSectionFlags.Clear();

    m_uNumberOfPoints = uNumberOfPoints + 2;
    m_xPositions.Reserve(m_uNumberOfPoints);
    m_xCumulativeLengths.Reserve(uNumberOfPoints);
    m_xSectionFlags.Reserve(uNumberOfPoints);


    m_xPositions.PushBack(Asura_Maths::ZeroVector3);
    for (unsigned int u = 0; u < uNumberOfPoints; u++)
    {
        m_xPositions.PushBack(pxPoints[u]);
    }
    m_xPositions.PushBack(Asura_Maths::ZeroVector3);

    m_xCumulativeLengths.Assign(uNumberOfPoints, 0.0f);
    m_xSectionFlags.Assign(uNumberOfPoints, 0);

    OnChanged();
}
// match: 0x00B49CA0
template <typename T> void Asura_Spline<T>::CalculateEndControlPoints()
{
    ASURA_ASSERT((m_xPositions.GetSize() > 0), "No positions");
    if (m_uNumberOfPoints < 4) return;

    m_xPositions[0] = m_xPositions[1] * 2.0f - m_xPositions[2];
    m_xPositions[m_uNumberOfPoints - 1] = m_xPositions[m_uNumberOfPoints - 2] * 2.0f - m_xPositions[m_uNumberOfPoints - 3];
}
// match: 0x00B49E50
template <typename T> bool Asura_Spline<T>::AddPoint(const unsigned int uIndexAfter, const T &xPosition)
{
    ASURA_ASSERT(0 < uIndexAfter && uIndexAfter < m_uNumberOfPoints - 1, "Index out of range");
    if (!AddCollectionElement<T>(m_xPositions, xPosition, uIndexAfter)) return false;
    if (!AddCollectionElement<unsigned char>(m_xSectionFlags, 0, uIndexAfter - 1)) return false;

    m_uNumberOfPoints++;


    m_xCumulativeLengths.Clear();

    OnChanged();
    return true;
}
// match: 0x00B49FB0
template <typename T> void Asura_Spline<T>::RemovePoint(const unsigned int uIndex)
{
    ASURA_ASSERT(m_uNumberOfPoints >= 4, "Must leave at least 3 control points in a spline");
    if (m_uNumberOfPoints <= 3)
    {
        return;
    }
    RemoveCollectionElement<T>(m_xPositions, uIndex);
    RemoveCollectionElement<unsigned char>(m_xSectionFlags, uIndex);
    m_uNumberOfPoints--;


    m_xCumulativeLengths.Clear();

    OnChanged();
}
// match: 0x00B4A0D0
template <typename T> void Asura_Spline<T>::OnChanged()
{
    CalculateEndControlPoints();
    CalculateLengths();
}


























































// match: 0x00B4C700
template <typename T> void Asura_Spline<T>::GetPositionInSection(unsigned int uSection, float fLerpValue, T &xOutput) const
{
    const bool bStraightBefore = uSection > 0 ? (m_xSectionFlags[uSection - 1] & Asura_Spline_Point_Flag_Straight) != 0 : false;
    const bool bStraight = (m_xSectionFlags[uSection] & Asura_Spline_Point_Flag_Straight) != 0;
    const bool bStraightAfter = uSection < m_uNumberOfPoints - 3 ? (m_xSectionFlags[uSection + 1] & Asura_Spline_Point_Flag_Straight) != 0 : false;

    Asura_Maths::CalcCatmullRomPosition<T>(
        m_xPositions[uSection], m_xPositions[uSection + 1], m_xPositions[uSection + 2], m_xPositions[uSection + 3],
        fLerpValue, bStraightBefore, bStraight, bStraightAfter, xOutput);
}
// match: 0x00DF1CD0
template <class T>
void Asura_Spline<T>::GetTangentInSection(const unsigned int uSection, const float fLerpValue, T &xOutput) const {
    const bool bStraightBefore = uSection > 0 ? (m_xSectionFlags[uSection - 1] & Asura_Spline_Point_Flag_Straight) != 0 : false;
    const bool bStraight = (m_xSectionFlags[uSection] & Asura_Spline_Point_Flag_Straight) != 0;
    const bool bStraightAfter = uSection < m_uNumberOfPoints - 3 ? (m_xSectionFlags[uSection + 1] & Asura_Spline_Point_Flag_Straight) != 0 : false;


    Asura_Maths::CalcCatmullRomTangent<T>(
        m_xPositions[uSection], m_xPositions[uSection + 1], m_xPositions[uSection + 2], m_xPositions[uSection + 3],
        fLerpValue, bStraightBefore, bStraight, bStraightAfter, xOutput);
}











// match: 0x00CDA260
template <typename T>
float Asura_Spline<T>::GetLerpAndSectionFromDistance(float fDistance, float &fLerp, unsigned int &uSection) const
{
    ASURA_ASSERT(m_uNumberOfPoints >= 4, "Shouldn't be using this function on single point tracks");


    const float fActualDistance = Asura_Maths::ClampToRange<float>(fDistance, 0.0f, GetTotalLength());


    for (uSection = 0; uSection < m_uNumberOfPoints - 2; ++uSection)
    {
        if (m_xCumulativeLengths[uSection + 1] >= fActualDistance)
        {
            break;
        }
    }


    const float fSectionStart = m_xCumulativeLengths[uSection];
    const float fSectionLength = m_xCumulativeLengths[uSection + 1] - fSectionStart;
    if (fSectionLength > 0.0f && fActualDistance > fSectionStart)
    {
        fLerp = (fActualDistance - fSectionStart) / fSectionLength;
    }
    else
    {
        fLerp = 0.0f;
    }
    return fActualDistance;
}

// vtable: 0x019389FC
// pdbx: 0x7F6B, 76 bytes, vtable 0x019389FC
class Asura_Oriented_Spline : public Asura_Spline<Asura_Vector_3> {
public:
    enum {
        CHUNK_VERSION = 1,
    };
    Asura_Oriented_Spline();
    virtual ~Asura_Oriented_Spline();
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    float GetPosAndOriFromDistance(float fDistance, Asura_Vector_3 &xPosition, Asura_Quat &xOrientation) const;
    const Asura_Quat &GetPointOrientation(unsigned int uIndex) const;
    void CopyFrom(const Asura_Oriented_Spline *pxFrom);
protected:
    /* 0x003C */ Asura_Collection_Vector<Asura_Quat> m_xOrientations;
public:
    typedef Asura_Spline<Asura_Vector_3> PARENT;
};
