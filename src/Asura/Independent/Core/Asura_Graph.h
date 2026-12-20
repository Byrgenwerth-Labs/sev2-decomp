#pragma once

class Asura_Chunk_Stream;
template <typename T> class Asura_Graph_Point;
template <typename T> class Asura_Graph_Source_Data;

// pdbx: class template (4 instances in PDB)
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

// pdbx: class template (4 instances in PDB)
template <typename T>
class Asura_Graph_Point {
public:
    Asura_Graph_Point(const T &, float);
    ~Asura_Graph_Point();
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
    /* 0x0000 */ T m_xValue;
    /* 0x0010 */ float m_fTime;
    /* 0x0014 */ Asura_Graph_Point<T> *m_pxNext;
    /* 0x0018 */ Asura_Graph_Point<T> *m_pxPrev;
};

// pdbx: class templates owned here that were not generalised:
//   Asura_Graph_Source_Data (4 instances: contains overlapping data members (anonymous union))
