#pragma once







































// vtable: 0x01935744
class Asura_CollectionHelper_Allocation {
public:
    virtual ~Asura_CollectionHelper_Allocation();
    // match: 0x00B87090
    // Asura_DLC_Asset_TypeInfo node instantiation at 0x010CC2D0.
    template<class T>
    void Allocate(T *&pxData) { pxData = static_cast<T *>(PerformAllocation(sizeof(T))); }
    template<class T> void Deallocate(T *&pxData) { PerformDeallocation(pxData); pxData = 0; }  // Asura_DLC_Asset_TypeInfo node instantiation at 0x010CCAB0.
    // match: 0x00C4CEA0
    template<class T> void AllocateArray(T *&pxData, const unsigned int uCount) { pxData = static_cast<T *>(PerformArrayAllocation(sizeof(T), uCount)); }
    // match: 0x00C4CF10
    template<class T> void DeallocateArray(T *&pxData) { PerformArrayDeallocation(pxData); pxData = 0; }


protected:

    // match: 0x013C57D0
    Asura_CollectionHelper_Allocation() {}
    virtual void *PerformAllocation(const unsigned int) = 0;
    virtual void PerformDeallocation(void *) = 0;
    virtual void *PerformArrayAllocation(const unsigned int, const unsigned int) = 0;
    virtual void PerformArrayDeallocation(void *) = 0;

private:
    Asura_CollectionHelper_Allocation(const Asura_CollectionHelper_Allocation &);
    Asura_CollectionHelper_Allocation &operator=(const Asura_CollectionHelper_Allocation &);
};

class Asura_Mempool;

// vtable: 0x019BA748
class Asura_CollectionHelper_AllocationMemPool : public Asura_CollectionHelper_Allocation {
private:
    Asura_CollectionHelper_AllocationMemPool(const Asura_CollectionHelper_AllocationMemPool &);
    Asura_CollectionHelper_AllocationMemPool();
public:
    Asura_CollectionHelper_AllocationMemPool(Asura_Mempool &xMemPool);
protected:
    virtual void *PerformAllocation(const unsigned int uSize);
    virtual void PerformDeallocation(void *pData);
    virtual void *PerformArrayAllocation(const unsigned int uSize, const unsigned int uCount);
    virtual void PerformArrayDeallocation(void *pData);
    typedef Asura_CollectionHelper_Allocation PARENT;
private:
    Asura_Mempool &m_xMemPool;
    unsigned int m_uElementSize;
    Asura_CollectionHelper_AllocationMemPool &operator=(const Asura_CollectionHelper_AllocationMemPool &);
};
