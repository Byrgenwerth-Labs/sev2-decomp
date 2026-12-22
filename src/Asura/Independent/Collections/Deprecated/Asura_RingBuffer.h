#pragma once

#include "Core/Asura_PlatformBasics.h"
#include "Core/Asura_MemoryManagement_DebugOff.h"
#include <new>





































template<typename T, unsigned int uDefaultAlign = 0>
class Asura_RingBuffer {
public:
    // match: 0x0108C9D0
    Asura_RingBuffer(unsigned int uCapacity, ASURA_ALIGN_ID uAlignment)
    {

        m_pucBuffer = NULL;
        m_uCapacity = 0u;
        m_uRead = 0u;
        m_uFillCount = 0u;
        m_bExternallyCreated = false;

        if (uCapacity != 0u)
        {
            Create(uCapacity, uAlignment);
        }
    }
    Asura_RingBuffer(unsigned char *pucBuffer, unsigned int uCapacity, unsigned int uRead, unsigned int uFillCount, unsigned int uDataSize);







    // match: 0x0108CA70
    ~Asura_RingBuffer()
    {

        if (!m_bExternallyCreated)
        {
            Destroy();
        }
    }

















    // match: 0x0108CAD0
    bool Create(unsigned int uCapacity, ASURA_ALIGN_ID uAlignBytes)
    {
        ASURA_ASSERT(m_pucBuffer == NULL, "Create called twice without destroy called inbetween");

        m_uDataSize = sizeof(T) * uCapacity;
        m_pucBuffer = static_cast<unsigned char *>(Asura_AllocateAlign(m_uDataSize, uAlignBytes, __FILE__, __LINE__, 0u));
        if (m_pucBuffer != NULL)
        {




            for (unsigned int i = 0u; i < uCapacity; ++i)
            {
                new (reinterpret_cast<T *>(m_pucBuffer) + i) T; // RULE-EXCEPTION: R4, placement new into aligned byte buffer
            }



            m_uRead = 0u;
            m_uCapacity = uCapacity;
            m_uFillCount = 0u;
            return true;
        }
        return false;
    }








    // match: 0x0108CC20
    void Destroy()
    {
        if (m_pucBuffer != NULL)
        {

            for (unsigned int i = 0u; i < m_uCapacity; ++i)
            {
                (reinterpret_cast<T *>(m_pucBuffer) + i)->~T(); // RULE-EXCEPTION: R4, explicit destructor call on aligned byte buffer
            }

            Asura_DeallocateAlign(m_pucBuffer, __FILE__, __LINE__);
            m_pucBuffer = NULL;
            m_uCapacity = 0u;
            m_uFillCount = 0u;
        }
    }






    // match: 0x0108CCE0
    void Reset()
    {
        m_uRead = 0u;
        m_uFillCount = 0u;
    }











    // match: 0x01216F00
    T *Alloc()
    {
        ASURA_ASSERT(m_pucBuffer != NULL, "[Asura_RingBuffer::Alloc] - Buffer not created\n");

        if (!IsFull())
        {
            T *pNext = reinterpret_cast<T *>(m_pucBuffer) + GetWritePos(); // RULE-EXCEPTION: R4, aligned byte buffer
            ++m_uFillCount;
            return pNext;
        }

        return NULL;
    }


    // match: 0x01216910
    T *Alloc_Overwrite()
    {
        if (IsFull())
        {
            Drop(1);
        }

        return Alloc();
    }






    // match: 0x0108CD30
    unsigned int Write(const T *pReadPtr, unsigned int uWriteCount, bool bWrap)
    {
        unsigned int uWrittenCount = 0u;
        if (uWriteCount > 0u)
        {
            if (uWriteCount <= GetUnusedSpace())
            {
                T *pWritePos = BeginAlloc();
                if (pWritePos != NULL)
                {
                    unsigned int uFirstWriteSize = m_uCapacity - GetWritePos();

                    if (uWriteCount <= uFirstWriteSize)
                    {
                        Asura_Mem::Copy(pWritePos, pReadPtr, sizeof(T) * uWriteCount);
                        uWrittenCount += uWriteCount;
                    }
                    else
                    {
                        Asura_Mem::Copy(pWritePos, pReadPtr, sizeof(T) * uFirstWriteSize);
                        uWrittenCount += uFirstWriteSize;
                        if (bWrap)
                        {
                            Asura_Mem::Copy(m_pucBuffer, pReadPtr + uFirstWriteSize, sizeof(T) * (uWriteCount - uFirstWriteSize));
                            uWrittenCount += uWriteCount - uFirstWriteSize;
                        }
                    }
                    EndAlloc(uWrittenCount);
                }
            }
        }
        return uWrittenCount;
    }









    // match: 0x0108CE80
    unsigned int Read(T *pBuffer, unsigned int uElementsToRead)
    {
        unsigned int uReadCount = 0u;

        uElementsToRead = Asura_Maths::Min<unsigned int>(GetCount(), uElementsToRead);
        if (uElementsToRead != 0u)
        {
            const unsigned int uFirstReadElements = m_uCapacity - m_uRead;
            if (uElementsToRead <= uFirstReadElements)
            {
                Asura_Mem::Copy(pBuffer, reinterpret_cast<T *>(m_pucBuffer) + m_uRead, sizeof(T) * uElementsToRead); // RULE-EXCEPTION: R4, aligned byte buffer
            }
            else
            {
                Asura_Mem::Copy(pBuffer, reinterpret_cast<T *>(m_pucBuffer) + m_uRead, sizeof(T) * uFirstReadElements); // RULE-EXCEPTION: R4, aligned byte buffer
                Asura_Mem::Copy(pBuffer + uFirstReadElements, m_pucBuffer, sizeof(T) * (uElementsToRead - uFirstReadElements));
            }

            uElementsToRead = Asura_Maths::Min<unsigned int>(GetCount(), uElementsToRead); // BUG: the original repeats the clamp after the copy; the bytes show both
            m_uFillCount -= uElementsToRead;
            m_uRead = (m_uRead + uElementsToRead) % m_uCapacity;

            uReadCount = uElementsToRead;
        }
        return uReadCount;
    }





















    // match: 0x0108D600
    T *BeginAlloc()
    {
        ASURA_ASSERT(m_pucBuffer != NULL, "[Asura_RingBuffer::BeginAlloc] - Buffer not created\n");

        if (!IsFull())
        {
            T *pNext = reinterpret_cast<T *>(m_pucBuffer) + GetWritePos(); // RULE-EXCEPTION: R4, aligned byte buffer
            return pNext;
        }

        return NULL;
    }










    // match: 0x0108D6D0
    void EndAlloc(unsigned int uCount)
    {
        ASURA_ASSERT(uCount <= m_uCapacity, "[Asura_RingBuffer::EndAlloc] - uCount is too big!\n");

        if (GetUnusedSpace() > uCount)
        {
            m_uFillCount += uCount;
            return;
        }
        m_uFillCount = m_uCapacity;
    }













    // match: 0x01216980
    T *Peek(unsigned int uOffset) const
    {
        ASURA_ASSERT(m_pucBuffer != NULL, "[Asura_RingBuffer::Peek] - Buffer not created\n");
        ASURA_ASSERT(uOffset < m_uCapacity, "[Asura_RingBuffer::Peek] - uOffset is too big!\n");

        const unsigned int uRead = (m_uRead + uOffset) % m_uCapacity;

        if (uOffset < GetCount())
        {
            return reinterpret_cast<T *>(m_pucBuffer) + uRead; // RULE-EXCEPTION: R4, aligned byte buffer
        }

        return NULL;
    }









    // match: 0x012EAF60
    void Drop(unsigned int uCount)
    {
        ASURA_ASSERT(m_pucBuffer != NULL, "[Asura_RingBuffer::Drop] - Buffer not created\n");
        ASURA_ASSERT(uCount <= m_uCapacity, "[Asura_RingBuffer::Drop] - uCount is too big!\n");

        if (!IsEmpty())
        {
            uCount = Asura_Maths::Min<unsigned int>(uCount, GetCount());
            m_uRead += uCount;
            m_uRead %= m_uCapacity;
            m_uFillCount -= uCount;
        }
    }
    // match: 0x012EB0E0
    unsigned int GetReadPos() const
    {
        return m_uRead;
    }
    // match: 0x0108D7B0
    unsigned int GetWritePos() const
    {
        unsigned int uWrite = (m_uRead + m_uFillCount) % m_uCapacity;
        return uWrite;
    }
    // match: 0x0108D810
    unsigned int GetCapacity() const
    {
        return m_uCapacity;
    }
    // match: 0x0108D000
    unsigned int GetCount() const
    {
        return m_uFillCount;
    }
    // match: 0x0108D040
    unsigned int GetUnusedSpace() const
    {
        return GetCapacity() - m_uFillCount;
    }
    // match: 0x012EB120
    bool IsEmpty() const
    {
        return m_uFillCount == 0u;
    }
    // match: 0x0108DAF0
    bool IsFull() const
    {
        return m_uFillCount == m_uCapacity;
    }
    void GetRingBufferVariables(unsigned char *&pucBuffer, unsigned int &uCapacity, unsigned int &uRead, unsigned int &uFillCount, unsigned int &uDataSize) const;
protected:
    unsigned char *m_pucBuffer;
    unsigned int m_uCapacity;
    unsigned int m_uRead;
    unsigned int m_uFillCount;
    unsigned int m_uDataSize;
    bool m_bExternallyCreated;
};

#include "Core/Asura_MemoryManagement_DebugOn.h"
