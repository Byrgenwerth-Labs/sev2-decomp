#pragma once

#include "Core/Asura_Mempool.h"
















// vtable: 0x0199490C
// vtable: 0x01993DD8
template <typename T>
class Asura_MempoolFactory_Template {
public:




    // match: 0x0111A9C0
    Asura_MempoolFactory_Template(const unsigned int uNumberOfInstancesPerPool)
    {


        m_pxInstancePool = new Asura_TrackingHandlePool<T>(uNumberOfInstancesPerPool, false);
    }

    // match: 0x01102EE0
    virtual ~Asura_MempoolFactory_Template()
    {

        Reset();


        delete m_pxInstancePool;
    }

    // match: 0x01101890
    void Reset()
    {

        Asura_TrackingHandlePool_Iterator<T> xIterator = m_pxInstancePool->GetIterator();

        for (xIterator.Begin(); !xIterator.End(); xIterator.Next())
        {
            int iHandle = xIterator.GetCurrentHandle();
            DestroyInstance(iHandle);
        }
        m_pxInstancePool->Reset();
    }








    // match: 0x01101980
    int CreateInstance()
    {
        return m_pxInstancePool->Allocate();
    }

    // match: 0x011019E0
    void DestroyInstance(const int iHandle)
    {
        m_pxInstancePool->Deallocate(iHandle);
    }

    // match: 0x01101A40
    T *GetInstancePointer(const int iHandle)
    {
        return m_pxInstancePool->GetPointer(iHandle);
    }

    const T *GetInstancePointer(const int iHandle) const
    {
        return m_pxInstancePool->GetPointer(iHandle);
    }



    // match: 0x010D6A70
    Asura_TrackingHandlePool<T> *GetPool()
    {
        return m_pxInstancePool;
    }

    const Asura_TrackingHandlePool<T> *GetPool() const
    {
        return m_pxInstancePool;
    }

protected:
    /* 0x0004 */ Asura_TrackingHandlePool<T> *m_pxInstancePool;
};
