#pragma once

#include "Core/Asura_Multithread.h"
#include "Core/Asura_Atomic.h"




























































































template <typename T>
class Asura_LockFreePipe { public:
    // match: 0x00CFB6E0
    // stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
    Asura_LockFreePipe(unsigned int uPipeSize)
    {



        unsigned int uPowerOfTwo = 16;
        while (uPowerOfTwo < uPipeSize)
        {
            uPowerOfTwo <<= 1;
        }
        m_uPipeSize = uPowerOfTwo;




        m_pxFreeSpaceSemaphore = new Asura_Semaphore("ALFP_FreeSpace", m_uPipeSize, m_uPipeSize);


        m_pxDataAvailableSemaphore = new Asura_Semaphore("ALFP_DataAvailable", 0, 0x7FFFFFFF);

        m_uNextData = 0;
        m_uNextFree = 0;

        m_ptData = new T[m_uPipeSize];


        m_uPipeSize--;
    }



    // match: 0x00CFB8B0
    ~Asura_LockFreePipe()
    {
        delete m_pxDataAvailableSemaphore;
        delete m_pxFreeSpaceSemaphore;
        delete[] m_ptData;
    }



    // match: 0x00CFB9C0
    void Add(const T &tItem)
    {
        m_pxFreeSpaceSemaphore->Wait();



        unsigned int uEntry = Asura_Atomic::Increment(m_uNextFree) - 1;
        uEntry &= m_uPipeSize;










        m_ptData[uEntry] = tItem;


        m_pxDataAvailableSemaphore->Signal();
    }

    // match: 0x012068D0
    bool TryToAdd(const T &tItem)
    {
        if (!m_pxFreeSpaceSemaphore->TryWait()) {
            return false;
        }
        unsigned int uEntry = Asura_Atomic::Increment(m_uNextFree) - 1;
        uEntry &= m_uPipeSize;
        m_ptData[uEntry] = tItem;
        m_pxDataAvailableSemaphore->Signal();
        return true;
    }

    // match: 0x00CFBA60
    void Get(T &tItem)
    {
        m_pxDataAvailableSemaphore->Wait();



        unsigned int uEntry = Asura_Atomic::Increment(m_uNextData) - 1;
        uEntry &= m_uPipeSize;


        tItem = m_ptData[uEntry];


        m_pxFreeSpaceSemaphore->Signal();
    }

    // match: 0x01206990
    bool TryToGet(T &tItem)
    {
        if (!m_pxDataAvailableSemaphore->TryWait()) {
            return false;
        }
        unsigned int uEntry = Asura_Atomic::Increment(m_uNextData) - 1;
        uEntry &= m_uPipeSize;
        tItem = m_ptData[uEntry];
        m_pxFreeSpaceSemaphore->Signal();
        return true;
    }

private:
    Asura_Semaphore *m_pxFreeSpaceSemaphore;
    Asura_Semaphore *m_pxDataAvailableSemaphore;
    unsigned int m_uPipeSize;
    unsigned int m_uNextFree;
    unsigned int m_uNextData;
    T *m_ptData;
};
