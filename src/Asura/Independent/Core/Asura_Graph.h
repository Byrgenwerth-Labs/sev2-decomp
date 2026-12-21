#pragma once

#include "ChunkSystem/Asura_Chunk_Stream.h"

#define ASURA_GRAPH_CHUNK_FLAG_SAMPLES 0x01






































template <typename T>
class Asura_Graph_Point {
public:
    // match: 0x00C479B0
    Asura_Graph_Point(const T &xValue, float fTime)
        : m_xValue(xValue), m_fTime(fTime), m_pxNext(NULL), m_pxPrev(NULL)
    {
    }
    // match: 0x00C47C50
    ~Asura_Graph_Point()
    {
        delete m_pxNext;
    }
    // match: 0x00C47A20
    T GetValue() const { return m_xValue; }
    float GetTime() const { return m_fTime; }
    Asura_Graph_Point<T> *GetNext() { return m_pxNext; }
    // match: 0x00C47B20
    const Asura_Graph_Point<T> *GetNext() const { return m_pxNext; }
    Asura_Graph_Point<T> *GetPrev() { return m_pxPrev; }
    const Asura_Graph_Point<T> *GetPrev() const { return m_pxPrev; }
    void SetValue(const T xValue) { m_xValue = xValue; }
    void ScaleValue(const float);
    void SetTime(const float);
    void AddTime(const float);
    void SetNext(Asura_Graph_Point<T> *pxNext) { m_pxNext = pxNext; }
    // match: 0x00C47C00
    void SetPrev(Asura_Graph_Point<T> *pxPoint) { m_pxPrev = pxPoint; }
private:
    T m_xValue;
    float m_fTime;
    Asura_Graph_Point<T> *m_pxNext;
    Asura_Graph_Point<T> *m_pxPrev;
};










template <typename T>
class Asura_Graph_Source_Data {
public:
    // match: 0x00C47320
    Asura_Graph_Source_Data()
        : m_pxSpline_Points(NULL), m_uFlags(0)
    {
    }
    // match: 0x00C47370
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
    // match: 0x00C47CF0
    T GetValueAtTime_Discrete(float fTime) const
    {
        ASURA_ASSERT(m_uNumberOfDiscreteSamples && m_pxDiscreteSamples, "No discrete samples");
        int iNumDiscreteSamplesMinus1 = m_uNumberOfDiscreteSamples - 1;
        float fIndex = ((fTime - m_fDomainMin) / (m_fDomainMax - m_fDomainMin)) * (float)iNumDiscreteSamplesMinus1;
        int iIndex = Asura_Maths::FloatToInt_Chop(fIndex);
        if (iIndex < 0) {
            return m_pxDiscreteSamples[0];
        }
        if (iIndex >= iNumDiscreteSamplesMinus1) {
            return m_pxDiscreteSamples[iNumDiscreteSamplesMinus1];
        }
        const float fScale = fIndex - (float)iIndex;
        return (m_pxDiscreteSamples[iIndex] * (1.0f - fScale)) + (m_pxDiscreteSamples[iIndex + 1] * fScale);
    }
    float GetDomainMin() const { return m_fDomainMin; }
    float GetDomainMax() const { return m_fDomainMax; }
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
    // match: 0x00F8C110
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
// match: 0x01210860
template <typename T>
Asura_Graph<T>::Asura_Graph()
    : m_pxGraphSourceData(NULL), m_uNumberOfDiscreteSamples(0), m_pxDiscreteSamples(NULL), m_fDomainMin(0.0f), m_fDomainMax(1.0f)
{
}

// match: 0x012109A0
template <typename T>
Asura_Graph<T> &Asura_Graph<T>::operator=(const Asura_Graph<T> &xOriginal)
{
    if (this != &xOriginal) {
        CopyFrom(xOriginal);
    }
    return *this;
}
// match: 0x00F8BC70
template <typename T>
Asura_Graph<T>::Asura_Graph(const Asura_Graph<T> &pxOriginal)
    : m_pxGraphSourceData(NULL)
    , m_uNumberOfDiscreteSamples(0)
    , m_pxDiscreteSamples(NULL)
    , m_fDomainMin(0.0f)
    , m_fDomainMax(1.0f)
{
    CopyFrom(pxOriginal);
}
// match: 0x00C45A40
template <typename T>
Asura_Graph<T>::Asura_Graph(unsigned int uDiscreteSamples, T xStartValue, T xEndValue, float fDomainMin, float fDomainMax)
    : m_pxGraphSourceData(NULL)
    , m_uNumberOfDiscreteSamples(0)
    , m_pxDiscreteSamples(NULL)
{
    Initialise(uDiscreteSamples, xStartValue, xEndValue, fDomainMin, fDomainMax);
}
// match: 0x00C45B60
template <typename T>
void Asura_Graph<T>::Initialise(unsigned int uDiscreteSamples, T xStartValue, T xEndValue, float fDomainMin, float fDomainMax)
{
    if (m_pxDiscreteSamples != NULL) {
        delete[] m_pxDiscreteSamples;
        m_pxDiscreteSamples = NULL;
    }
    if (m_pxGraphSourceData != NULL) {
        delete m_pxGraphSourceData;
        m_pxGraphSourceData = NULL;
    }
    m_pxGraphSourceData = new Asura_Graph_Source_Data<T>();
    m_uNumberOfDiscreteSamples = uDiscreteSamples;
    m_fDomainMin = fDomainMin;
    m_fDomainMax = fDomainMax;





    m_pxDiscreteSamples = new T[uDiscreteSamples];
    AddPointInternal((xStartValue * 2.0f) - xEndValue, (fDomainMin * 2.0f) - fDomainMax);
    AddPointInternal(xStartValue, fDomainMin);
    AddPointInternal(xEndValue, fDomainMax);
    AddPointInternal((xEndValue * 2.0f) - xStartValue, (fDomainMax * 2.0f) - fDomainMin);
    ReCalculateEndPoints();
    ReCalculateDiscreteSamples();
}


























// match: 0x00C5B500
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













// match: 0x00C4BDD0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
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




















































































































































































// match: 0x00C45DF0
template <typename T>
Asura_Graph<T>::~Asura_Graph()
{
    delete[] m_pxDiscreteSamples;
    delete m_pxGraphSourceData;
}











// match: 0x00DF5270
template <typename T>
void Asura_Graph<T>::SetClampingValues(bool bUseClampMin, bool bUseClampMax, float fMinClamp, float fMaxClamp)
{
    ASURA_ASSERT(!bUseClampMin || !bUseClampMax || fMaxClamp > fMinClamp, "Minimum clamp is more or equal to maximum clamp");
    ASURA_ASSERT(m_pxGraphSourceData, "Graph needs source data to set clamping values");
    if (!m_pxGraphSourceData) return;
    m_pxGraphSourceData->m_bUseClampMin = bUseClampMin;
    m_pxGraphSourceData->m_bUseClampMax = bUseClampMax;
    m_pxGraphSourceData->m_fClampMin = fMinClamp;
    m_pxGraphSourceData->m_fClampMax = fMaxClamp;
    Update();
}

































// match: 0x00DF5B70
template <typename T>
void Asura_Graph<T>::Update()
{
    ApplyClamp();
    ReCalculateEndPoints();
    ReCalculateDiscreteSamples();
}























// match: 0x00C47540
template <typename T>
T Asura_Graph<T>::GetValueAtTime(float fTime) const
{
    if (GetControlPoints()) {
        const Asura_Graph_Point<T> *pxPoint = GetControlPoints();
        while (pxPoint->GetNext() && pxPoint->GetNext()->GetTime() < fTime) {
            pxPoint = pxPoint->GetNext();
        }
        if (pxPoint->GetNext()) {
            float fProportion = (fTime - pxPoint->GetTime()) / (pxPoint->GetNext()->GetTime() - pxPoint->GetTime());
            if (!pxPoint->GetPrev() || !pxPoint->GetNext()->GetNext()) {
                return (pxPoint->GetNext()->GetValue() * fProportion) + (pxPoint->GetValue() * (1.0f - fProportion));
            }
            float fProp2 = fProportion * fProportion;
            float fProp3 = fProportion * fProp2;

            T xValue0 = pxPoint->GetPrev()->GetValue();
            T xValue1 = pxPoint->GetValue();
            T xValue2 = pxPoint->GetNext()->GetValue();
            T xValue3 = pxPoint->GetNext()->GetNext()->GetValue();

            T a = (xValue1 * 3.0f) - (xValue2 * 3.0f) + xValue3 - xValue0;
            T b = (xValue0 * 2.0f) - (xValue1 * 5.0f) + (xValue2 * 4.0f) - xValue3;
            T c = (xValue0 * -1.0f) + xValue2;
            T xReturnValue = (((a * fProp3) + (b * fProp2) + (c * fProportion)) * 0.5f) + xValue1;
            ClampValue(xReturnValue);
            return xReturnValue;
        } else {
            return pxPoint->GetValue();
        }
    } else {
        return GetValueAtTime_Discrete(fTime);
    }
}

















// match: 0x00F8C780
template <typename T>
unsigned int Asura_Graph<T>::GetNumDiscreteSamples() const
{
    return m_uNumberOfDiscreteSamples;
}











template <typename T>
T Asura_Graph<T>::GetDiscreteSample(unsigned int uIndex) const
{
    ASURA_ASSERT(uIndex < GetNumDiscreteSamples(), "Invalid index");
    return m_pxDiscreteSamples[uIndex];
}
// match: 0x00C478A0
template <typename T>
Asura_Graph_Point<T> *Asura_Graph<T>::GetControlPoints() const
{
    if (m_pxGraphSourceData) {
        return m_pxGraphSourceData->m_pxSpline_Points;
    }
    return NULL;
}
// match: 0x00F8C8E0
template <typename T>
unsigned int Asura_Graph<T>::GetNumberOfSplinePoints() const
{
    unsigned int u = 0;
    const Asura_Graph_Point<T> *pxPoint = GetControlPoints();
    while (pxPoint != NULL) {
        pxPoint = pxPoint->GetNext();
        u++;
    }
    return u;
}





























































































































template <typename T>
void Asura_Graph<T>::AddPointInternal(T xValue, float fTime)
{
    if (!GetControlPoints()) {
        if (m_pxGraphSourceData == NULL) {
            m_pxGraphSourceData = new Asura_Graph_Source_Data<T>();
        }
        m_pxGraphSourceData->m_pxSpline_Points = new Asura_Graph_Point<T>(xValue, fTime);
    } else {
        Asura_Graph_Point<T> *pxPoint = GetControlPoints();
        while (pxPoint->GetNext() && pxPoint->GetNext()->GetTime() <= fTime) {
            pxPoint = pxPoint->GetNext();
        }





        Asura_Graph_Point<T> *pxNewPoint = new Asura_Graph_Point<T>(xValue, fTime);
        pxNewPoint->SetNext(pxPoint->GetNext());
        if (pxPoint->GetNext()) {
            pxPoint->GetNext()->SetPrev(pxNewPoint);
        }
        pxPoint->SetNext(pxNewPoint);
        pxNewPoint->SetPrev(pxPoint);
    }
}
























































































template <typename T>
void Asura_Graph<T>::CopyFrom(const Asura_Graph<T> &xOriginal)
{
    if (m_pxDiscreteSamples != NULL) {
        delete[] m_pxDiscreteSamples;
        m_pxDiscreteSamples = NULL;
    }
    if (m_pxGraphSourceData != NULL) {
        delete m_pxGraphSourceData;
        m_pxGraphSourceData = NULL;
    }
    m_uNumberOfDiscreteSamples = xOriginal.m_uNumberOfDiscreteSamples;
    m_fDomainMin = xOriginal.m_fDomainMin;
    m_fDomainMax = xOriginal.m_fDomainMax;
    m_pxDiscreteSamples = new T[m_uNumberOfDiscreteSamples];
    if (xOriginal.m_pxGraphSourceData != NULL) {



        m_pxGraphSourceData = new Asura_Graph_Source_Data<T>();
        m_pxGraphSourceData->m_fClampMin = xOriginal.m_pxGraphSourceData->m_fClampMin;
        m_pxGraphSourceData->m_fClampMax = xOriginal.m_pxGraphSourceData->m_fClampMax;
        m_pxGraphSourceData->m_bUseClampMin = xOriginal.m_pxGraphSourceData->m_bUseClampMin;
        m_pxGraphSourceData->m_bUseClampMax = xOriginal.m_pxGraphSourceData->m_bUseClampMax;
        const Asura_Graph_Point<T> *pxPoint = xOriginal.GetControlPoints();
        while (pxPoint != NULL) {
            AddPointInternal(pxPoint->GetValue(), pxPoint->GetTime());
            pxPoint = pxPoint->GetNext();
        }
    }
    for (unsigned int uSample = 0; uSample < m_uNumberOfDiscreteSamples; uSample++) {
        m_pxDiscreteSamples[uSample] = xOriginal.m_pxDiscreteSamples[uSample];
    }
}










// match: 0x00DF5D90
template <typename T>
void Asura_Graph<T>::ApplyClamp()
{
    ASURA_ASSERT(m_pxGraphSourceData, "Graph needs source data to set clamping values");
    if (GetNumberOfSplinePoints() >= 4) {

        Asura_Graph_Point<T> *pxPoint = GetControlPoints()->GetNext();
        while (pxPoint->GetNext()) {

            T xValue = pxPoint->GetValue();
            ClampValue(xValue);
            pxPoint->SetValue(xValue);
            pxPoint = pxPoint->GetNext();
        }
    }
}
// match: 0x00C47F00
template <typename T>
void Asura_Graph<T>::ClampValue(T &xValue) const
{
    ASURA_ASSERT(m_pxGraphSourceData, "Graph needs source data to set clamping values");
    if (m_pxGraphSourceData->m_bUseClampMin) {

        ClampToMinimum(xValue, m_pxGraphSourceData->m_fClampMin);
    }
    if (m_pxGraphSourceData->m_bUseClampMax) {

        ClampToMaximum(xValue, m_pxGraphSourceData->m_fClampMax);
    }
}



































template <typename T>
void Asura_Graph<T>::ReCalculateEndPoints()
{
    ASURA_ASSERT(GetControlPoints(), "No points in graph - something seriously broken here, as four points are created in the constructor.");
    if (!GetControlPoints()) {
        return;
    }
    GetControlPoints()->SetValue((GetControlPoints()->GetNext()->GetValue() * 2.0f) - GetControlPoints()->GetNext()->GetNext()->GetValue());
    Asura_Graph_Point<T> *pxPoint = GetControlPoints();
    while (pxPoint->GetNext()) {
        pxPoint = pxPoint->GetNext();
    }
    pxPoint->SetValue((pxPoint->GetPrev()->GetValue() * 2.0f) - pxPoint->GetPrev()->GetPrev()->GetValue());
}
// match: 0x00C46BA0
template <typename T>
void Asura_Graph<T>::ReCalculateDiscreteSamples()
{
    if (!GetControlPoints()) {
        return;
    }
    if (m_uNumberOfDiscreteSamples == 1) {
        m_pxDiscreteSamples[0] = GetValueAtTime(0.0f);
    } else {
        for (unsigned int u = 0; u < m_uNumberOfDiscreteSamples; u++) {
            const float fProportion = (float)u / (float)(m_uNumberOfDiscreteSamples - 1);
            const float fX = Asura_Maths::Lerp(m_fDomainMin, m_fDomainMax, fProportion);
            m_pxDiscreteSamples[u] = GetValueAtTime(fX);
        }
    }
}

// match: 0x00C4BB90
template <typename T>
inline Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Graph<T> &xGraph)
{
    xGraph.ReadFromChunkStream(xStream);
    return xStream;
}
