#include "Collections/Asura_CollectionHelper_Allocation.h"
#include "Core/Asura_Mempool.h"



















































// match: 0x013C5750
Asura_CollectionHelper_AllocationMemPool::Asura_CollectionHelper_AllocationMemPool(Asura_Mempool &xMemPool)
    : m_xMemPool(xMemPool), m_uElementSize(xMemPool.GetSizeOfElement())
{
}
// match: 0x013C58D0
void *Asura_CollectionHelper_AllocationMemPool::PerformAllocation(const unsigned int uSize)
{
    if (uSize == m_uElementSize)
    {
        return m_xMemPool.Allocate();
    }
    else
    {
        ASURA_ASSERTF(false, "Cannot allocate %d bytes on this mempool, size expected is %d bytes.", uSize, m_uElementSize);
        return NULL;
    }
}
// match: 0x013C59C0
void Asura_CollectionHelper_AllocationMemPool::PerformDeallocation(void *pData)
{
    m_xMemPool.Deallocate(pData);
}

// match: 0x013C5A20
void *Asura_CollectionHelper_AllocationMemPool::PerformArrayAllocation(const unsigned int uSize, const unsigned int uCount)
{
    ASURA_ASSERT(false, "Cannot allocate arrays using a mempool.");
    return NULL;
}
// match: 0x013C5AD0
void Asura_CollectionHelper_AllocationMemPool::PerformArrayDeallocation(void *pData)
{
    ASURA_ASSERT(false, "Cannot deallocate arrays using a mempool.");
}
