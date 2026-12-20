#pragma once

#include "ChunkSystem/Asura_Chunk_Stream.h"

#define ASURA_GRAPH_CHUNK_FLAG_SAMPLES 0x01











































template <typename T>
class Asura_Graph_Point {
public:
    Asura_Graph_Point(const T &, float);
    ~Asura_Graph_Point()
    {
        delete m_pxNext;
    }
    T GetValue() const;
    float GetTime() const;
    Asura_Graph_Point<T> *GetNext();
    const Asura_Graph_Point<T> *GetNext() const;
    Asura_Graph_Point<T> *GetPrev();
    const Asura_Graph_Point<T> *GetPrev() const;
    void SetValue(const T);
    void ScaleValue(const float);
    void SetTime(const float);
    void AddTime(const float);
    void SetNext(Asura_Graph_Point<T> *);
    void SetPrev(Asura_Graph_Point<T> *);
private:
    T m_xValue;
    float m_fTime;
    Asura_Graph_Point<T> *m_pxNext;
    Asura_Graph_Point<T> *m_pxPrev;
};












template <typename T>
class Asura_Graph_Source_Data {
public:
    Asura_Graph_Source_Data();
    ~Asura_Graph_Source_Data()
    {
        delete m_pxSpline_Points;
    }

    const Asura_Graph_Source_Data &operator=(const Asura_Graph_Source_Data &);

    Asura_Graph_Point<T> *m_pxSpline_Points;
    float m_fClampMin;
    float m_fClampMax;
    union {
        unsigned int m_uFlags;
        struct {
            unsigned int m_bUseClampMin : 1;
            unsigned int m_bUseClampMax : 1;
            unsigned int SpareBits : 30;
        };
    };
};










template <typename T>
class Asura_Graph {
public:
    T GetValueAtTime_Discrete(float) const;
    float GetDomainMin() const;
    float GetDomainMax() const;
    Asura_Graph();
    Asura_Graph(const Asura_Graph<T> &);
    Asura_Graph(unsigned int, T, T, float, float);
    Asura_Graph(const char *&);
    Asura_Graph(Asura_Chunk_Stream &);
    Asura_Graph(int);
    Asura_Graph<T> &operator=(const Asura_Graph<T> &);
    void Initialise(unsigned int, T, T, float, float);
    void ReadFromChunkStream(Asura_Chunk_Stream &);
    void ProcessFromFileHandle(int);
    void WriteToChunkStream(Asura_Chunk_Stream &, bool, bool) const;
    void FillInChunkBuffer(char *&, bool, bool) const;
    unsigned int GetChunkBufferSize(bool, bool) const;
    void *WriteDataBlock(void *) const;
    unsigned int GetDataBlockSize() const;
    ~Asura_Graph();
    void AddPoint(T xValue, float fTime)
    {
        AddPointInternal(xValue, fTime);
        ReCalculateEndPoints();
    }
    void RemovePoint(Asura_Graph_Point<T> *);
    void SetClampingValues(bool, bool, float, float);
    bool GetClampMin(float &);
    bool GetClampMax(float &);
    void Update();
    void GetDiscreteIndexAndScale(const float, unsigned int &, float &) const;
    T GetDiscreteValueByIndexAndScale(const unsigned int, const float) const;
    const T *GetDiscreteSamples() const;
    T *GetDiscreteSamplesForEdit();
    T GetValueAtTime(float) const;
    unsigned int GetNumDiscreteSamples() const;
    void SetNumDiscreteSamples(unsigned int);
    T GetDiscreteSample(unsigned int) const;
    Asura_Graph_Point<T> *GetControlPoints() const;
    T GetAverageValue() const;
    T GetMinDiscreteValue(const float) const;
    T GetMaxDiscreteValue(const float) const;
    T GetAreaUnderGraph(float) const;
    void IntegrateDiscreteSamples();
    unsigned int GetNumberOfSplinePoints() const;
    void AddPointInternal(T, float);
    Asura_Graph<T> &operator*=(float);
    bool IsConstant() const;
    bool IsLinear() const;
private:
    void CopyFrom(const Asura_Graph<T> &);
    void ApplyClamp();
    T GetZeroElement() const;
    void ClampValue(T &) const;
    void ClampToMinimum(T &, float) const;
    void ClampToMaximum(T &, float) const;
    void RemovePointInternal(Asura_Graph_Point<T> *);
    void ReCalculateEndPoints();
    void ReCalculateDiscreteSamples();
    /* 0x0000 */ Asura_Graph_Source_Data<T> *m_pxGraphSourceData;
    /* 0x0004 */ unsigned int m_uNumberOfDiscreteSamples;
    /* 0x0008 */ T *m_pxDiscreteSamples;
    /* 0x000C */ float m_fDomainMin;
    /* 0x0010 */ float m_fDomainMax;
};










































































































































template <typename T>
Asura_Graph<T>::Asura_Graph(Asura_Chunk_Stream &xStream)
    : m_pxGraphSourceData(NULL),
      m_uNumberOfDiscreteSamples(0),
      m_pxDiscreteSamples(NULL),
      m_fDomainMin(0.0f),
      m_fDomainMax(1.0f)
{
    ReadFromChunkStream(xStream);
}















template <typename T>
void Asura_Graph<T>::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    if (m_pxDiscreteSamples) {

        delete[] m_pxDiscreteSamples;
        m_pxDiscreteSamples = NULL;
    }
    if (m_pxGraphSourceData) {

        delete m_pxGraphSourceData;
        m_pxGraphSourceData = NULL;
    }


    unsigned int uVersionNumber;
    xStream >> uVersionNumber;
    if (uVersionNumber >= 10002) {


        unsigned int uChunkFlags = 0;
        xStream >> uChunkFlags;
































        ASURA_ASSERT(uChunkFlags & ASURA_GRAPH_CHUNK_FLAG_SAMPLES, "Should not be loading spline data outside tools");



        xStream >> m_uNumberOfDiscreteSamples;
        m_pxDiscreteSamples = new T[m_uNumberOfDiscreteSamples];




        for (unsigned int u = 0; u < m_uNumberOfDiscreteSamples; u++) {

            xStream >> m_pxDiscreteSamples[u];
        }


    } else {


        unsigned int uNumSplinePoints;
        if (uVersionNumber < 10000) {


            uNumSplinePoints = uVersionNumber;
            uVersionNumber = 10000;

        } else {

            xStream >> uNumSplinePoints;
        }

















        unsigned int uBytesToSkip = uNumSplinePoints * (sizeof(T) + sizeof(float));
        if (uVersionNumber > 10000) {

            uBytesToSkip += 2 * sizeof(float) + sizeof(unsigned int);
        }
        xStream.Skip(uBytesToSkip);


        xStream >> m_uNumberOfDiscreteSamples;



        m_pxDiscreteSamples = new T[m_uNumberOfDiscreteSamples];

        for (unsigned int u = 0; u < m_uNumberOfDiscreteSamples; u++) {

            xStream >> m_pxDiscreteSamples[u];
        }
    }
}





















































































































































































template <typename T>
Asura_Graph<T>::~Asura_Graph()
{
    delete[] m_pxDiscreteSamples;
    delete m_pxGraphSourceData;
}
