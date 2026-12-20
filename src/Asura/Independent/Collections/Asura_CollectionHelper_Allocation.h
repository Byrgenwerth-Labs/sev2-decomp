#pragma once







































// vtable: 0x01935744
class Asura_CollectionHelper_Allocation {
public:
    virtual ~Asura_CollectionHelper_Allocation();

    // Asura_DLC_Asset_TypeInfo node instantiation at 0x010CC2D0.
    template<class T>
    void Allocate(T *&pxData) { pxData = static_cast<T *>(PerformAllocation(sizeof(T))); }
    template<class T> void Deallocate(T *&pxData) { PerformDeallocation(pxData); pxData = 0; }  // Asura_DLC_Asset_TypeInfo node instantiation at 0x010CCAB0.

protected:
    Asura_CollectionHelper_Allocation();
    virtual void *PerformAllocation(const unsigned int) = 0;
    virtual void PerformDeallocation(void *) = 0;
    virtual void *PerformArrayAllocation(const unsigned int, const unsigned int) = 0;
    virtual void PerformArrayDeallocation(void *) = 0;

private:
    Asura_CollectionHelper_Allocation(const Asura_CollectionHelper_Allocation &);
    Asura_CollectionHelper_Allocation &operator=(const Asura_CollectionHelper_Allocation &);
};
