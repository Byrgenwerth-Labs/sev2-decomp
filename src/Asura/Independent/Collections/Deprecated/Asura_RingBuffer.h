#pragma once

#include "Core/Asura_PlatformBasics.h"

template<typename T, unsigned int uDefaultAlign = 0>
class Asura_RingBuffer {
public:
    Asura_RingBuffer(unsigned int uCapacity, ASURA_ALIGN_ID uAlignment);
    Asura_RingBuffer(unsigned char *pucBuffer, unsigned int uCapacity, unsigned int uRead, unsigned int uFillCount, unsigned int uDataSize);
    ~Asura_RingBuffer();
    bool Create(unsigned int uCapacity, ASURA_ALIGN_ID uAlignment);
    void Destroy();
    void Reset();
    unsigned int Write(const T *pxData, unsigned int uCount, bool bAllowPartial = false);
    unsigned int Read(T *pxData, unsigned int uCount);
    T *Alloc();
    T *Alloc_Overwrite();
    void Drop(unsigned int uCount);
    unsigned int GetReadPos() const;
    unsigned int GetWritePos() const;
    unsigned int GetCapacity() const;
    unsigned int GetCount() const;
    unsigned int GetUnusedSpace() const;
    bool IsEmpty() const;
    bool IsFull() const;
    void GetRingBufferVariables(unsigned char *&pucBuffer, unsigned int &uCapacity, unsigned int &uRead, unsigned int &uFillCount, unsigned int &uDataSize) const;
protected:
    unsigned char *m_pucBuffer;
    unsigned int m_uCapacity;
    unsigned int m_uRead;
    unsigned int m_uFillCount;
    unsigned int m_uDataSize;
    bool m_bExternallyCreated;
};
