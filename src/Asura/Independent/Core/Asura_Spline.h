#pragma once

#include "Collections/Asura_Collection_Vector.h"

class Asura_Chunk_Stream;
class Asura_Quat;
class Asura_RGBA;
class Asura_Vector_3;

// pdbx: 0x3F79, 60 bytes (instantiated as Asura_Spline<Asura_Vector_3>)
template <typename T>
class Asura_Spline {
public:
    Asura_Spline(unsigned int, T *);
    Asura_Spline(const Asura_Spline<T> &);
    Asura_Spline(unsigned int);
    Asura_Spline();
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
    unsigned int GetNumberOfPoints() const;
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
    static Asura_RGBA s_xBaseColour;
    static Asura_RGBA s_xCustomColour;
    static unsigned int s_auSplineColours[16];
    /* 0x0004 */ unsigned int m_uNumberOfPoints;
    /* 0x0008 */ Asura_Collection_Vector<T> m_xPositions;
    /* 0x0018 */ Asura_Collection_Vector<unsigned char> m_xSectionFlags;
    /* 0x0028 */ Asura_Collection_Vector<float> m_xCumulativeLengths;
    /* 0x0038 */ float m_fInverseTotalLength;
};

// guess: Asura_Oriented_Spline: out-of-line functions in Asura_Spline.cpp (7)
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

// pdbx: class templates owned here that were not generalised:
//   Asura_Spline (1 instance: only 1 complete instance (cannot distinguish template parameter from fixed types))
