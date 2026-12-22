#pragma once
#include "ChunkSystem/Asura_Chunk_Stream.h"
class Asura_Chunk_Stream;



































template<typename T1, typename T2>
class Asura_Pair {
public:
    typedef T1 Type1;
    typedef T2 Type2;

    // match: 0x00D13950
    Asura_Pair() {}
    Asura_Pair(const T1 &xValue1) : m_xValue1(xValue1) {}
    // match: 0x00B87560
    Asura_Pair(const T1 &xValue1, const T2 &xValue2) : m_xValue1(xValue1), m_xValue2(xValue2) {}
    Asura_Pair(Asura_Chunk_Stream &xStream) { ReadFromChunkStream(xStream); }
    // match: 0x00C3F8A0
    Asura_Pair(const Asura_Pair<T1, T2> &xOther) : m_xValue1(xOther.m_xValue1), m_xValue2(xOther.m_xValue2) {}
    Asura_Pair<T1, T2> &operator=(const Asura_Pair<T1, T2> &xOther)
    {
        m_xValue1 = xOther.m_xValue1;
        m_xValue2 = xOther.m_xValue2;
        return *this;
    }

    bool operator<(const Asura_Pair<T1, T2> &xOther) const { return m_xValue1 < xOther.m_xValue1; }
    bool operator<=(const Asura_Pair<T1, T2> &xOther) const { return m_xValue1 <= xOther.m_xValue1; }
    bool operator==(const Asura_Pair<T1, T2> &xOther) const { return m_xValue1 == xOther.m_xValue1; }
    bool operator!=(const Asura_Pair<T1, T2> &xOther) const { return m_xValue1 != xOther.m_xValue1; }
    bool operator>(const Asura_Pair<T1, T2> &xOther) const { return m_xValue1 > xOther.m_xValue1; }
    bool operator>=(const Asura_Pair<T1, T2> &xOther) const { return m_xValue1 >= xOther.m_xValue1; }





    // match: 0x00D146E0
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream) { xStream >> m_xValue1; xStream >> m_xValue2; return true; }
    // match: 0x012C8850
    bool WriteToChunkStream(Asura_Chunk_Stream &xStream) const { xStream << m_xValue1; xStream << m_xValue2; return true; }
    void SetValue1(const T1 &xValue1) { m_xValue1 = xValue1; }
    void SetValue2(const T2 &xValue2) { m_xValue2 = xValue2; }
    T1 *GetPointer1() { return &m_xValue1; }
    const T1 *GetPointer1() const { return &m_xValue1; }
    // match: 0x00C3E8D0
    T1 &GetValue1() { return m_xValue1; }
    // match: 0x00E44750
    const T1 &GetValue1() const { return m_xValue1; }
    // match: 0x00B848B0
    T2 *GetPointer2() { return &m_xValue2; }
    // match: 0x00B7D620
    const T2 *GetPointer2() const { return &m_xValue2; }
    // match: 0x00C3E910
    T2 &GetValue2() { return m_xValue2; }
    // match: 0x00C92250
    const T2 &GetValue2() const { return m_xValue2; }
private:
    T1 m_xValue1;
    T2 m_xValue2;
};













// match: 0x012C80B0
template<typename T1, typename T2> Asura_Chunk_Stream &operator<<(Asura_Chunk_Stream &xStream, const Asura_Pair<T1, T2> &xPair)
{
    xPair.WriteToChunkStream(xStream);
    return xStream;
}

// match: 0x00D14500
template<typename T1, typename T2> Asura_Chunk_Stream &operator>>(Asura_Chunk_Stream &xStream, Asura_Pair<T1, T2> &xPair)
{
    xPair.ReadFromChunkStream(xStream);
    return xStream;
}





template<typename TPair, typename TFirst>
struct Asura_Pair_ReadFirst {
    // match: 0x00D04AF0
    TFirst operator()(const TPair &xValue) const { return xValue.GetValue1(); }
};
