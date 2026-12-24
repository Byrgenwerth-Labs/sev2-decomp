#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Core/Asura_Graph.h"
class Asura_Chunk_Stream;
template <typename T> class Asura_Graph;

// guess: Asura_Audio_Graph_Point: out-of-line functions in Asura_Audio_Graph.cpp (4)
// pdbx: 0x14844, 8 bytes
class Asura_Audio_Graph_Point : public Asura_Vector_2 {
public:
    Asura_Audio_Graph_Point();
    Asura_Audio_Graph_Point(const float fX, const float fY);
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, bool bIsExport) const;
private:
    static const unsigned int uCHUNK_VERSION = 0;
};

// guess: Asura_Audio_Graph: out-of-line functions in Asura_Audio_Graph.cpp (18)
// pdbx: 0x14837, 16 bytes
class Asura_Audio_Graph {
public:
    Asura_Audio_Graph();
    Asura_Audio_Graph(Asura_Graph<float> *pxFromAsuraGraph, float fHorzDomainMultiplier);
    Asura_Audio_Graph(Asura_Chunk_Stream &xChunkStream);
    Asura_Audio_Graph(const Asura_Audio_Graph &xOther);
    ~Asura_Audio_Graph();
    float Evaluate(float fValue) const;
    float GetLastChangeInY() const;
    float GetDomainMinX() const;
    float GetDomainMaxX() const;
    float GetDomainMinY() const;
    float GetDomainMaxY() const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream, bool bIsExport) const;
    Asura_Audio_Graph_Point *AddControlPoint(float fX, float fY);
    void ClearControlPoints();
    Asura_Audio_Graph_Point *GetControlPoint(unsigned int uIndex);
    unsigned int GetNumControlPoints() const;
private:
    static const unsigned int uCHUNK_VERSION = 0;
    /* 0x0000 */ Asura_Collection_Vector<Asura_Audio_Graph_Point> m_xControlPoints;
    static int CompareControlPoints(const void *pData1, const void *pData2);
};
