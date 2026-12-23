#pragma once

#include "Core/Resources/Asura_Resource_System.h"
template <typename T, typename TKey, int NLog2Buckets> class Asura_ResourceSet;
template <typename T, typename TKey, int NLog2Buckets> class Asura_ResourceSet_Iterator;
template <typename T, typename TKey, int NLog2Buckets> class Asura_ResourceSet_ConstIterator;
struct Asura_ResourceSet_EfficencyReport {
    unsigned int m_uLargestBucketSize;
    unsigned int m_uSmallestBucketSize;
    unsigned int m_uNumEmptyBuckets;
    unsigned int m_uNumVeryLightBuckets;
    unsigned int m_uNumLightBuckets;
    unsigned int m_uNumAvgBuckets;
    unsigned int m_uNumHeavyBuckets;
    unsigned int m_uNumVeryHeavyBuckets;
    unsigned int m_uNumBuckets;
    unsigned int m_uNumResources;
    unsigned int m_uAvgBucketSize;
};
// vtable: 0x0191EDAC, 0x0191EEAC, 0x0192242C
// vtable: 0x019244E8, 0x019334AC, 0x0195FB38
// vtable: 0x01967EFC, 0x0199BA68, 0x0199BA90
// vtable: 0x0199C64C, 0x0199C678, 0x0199C6B0
// vtable: 0x0199C6E4, 0x0199F258, 0x0199F270
// vtable: 0x019A31AC, 0x019A31E8, 0x019A3228
// vtable: 0x019A3264, 0x019BBD00, 0x019BBD28
template <typename T, typename TKey, int NLog2Buckets> class Asura_ResourceSet : private Asura_ResourceSet_Base {
    friend class Asura_ResourceSet_Iterator<T, TKey, NLog2Buckets>;
    friend class Asura_ResourceSet_ConstIterator<T, TKey, NLog2Buckets>;
    typedef Asura_ResourceSet_ConstIterator<T, TKey, NLog2Buckets> ConstIterator;
    typedef Asura_ResourceSet_Iterator<T, TKey, NLog2Buckets> Iterator;
    enum {
        LOG2_NUM_BUCKETS = NLog2Buckets,
        NUM_BUCKETS = 1 << NLog2Buckets
    };
public:
    // match: 0x00CA3F60
    Asura_ResourceSet(const char *pName) : Asura_ResourceSet_Base(pName) { }
    // match: 0x00CA45A0
    virtual ~Asura_ResourceSet() { DestroyAllResourceBanks(); }
    // match: 0x00CA3810
    unsigned int GetNumResources() const { return Asura_ResourceSet_Base::GetNumResources(); }
    // match: 0x00CA3D60
    const Asura_String &GetName() const { return Asura_ResourceSet_Base::GetName(); }
    const T *GetResource(TKey xKey) const;
    T *GetResource(TKey xKey);
    T **GetResourceAddress(TKey xKey);
    bool AddResource(TKey xKey, T &xResource, bool bAssertIfAlreadyInBank = true);
    // match: 0x00CA3860
    void Reset() { DestroyAllResourceBanks(); }
    void ResetBank(const unsigned int);
    // match: 0x00CA3FD0
    virtual void CreateEfficiencyReport(Asura_ResourceSet_EfficencyReport &xReport) const
    {
        unsigned int uMaxBucketCount = 0;
        unsigned int uMinBucketCount = m_uNumResources;
        unsigned int uNumEmptyBuckets = 0;
        unsigned int uNumLightBuckets = 0;
        unsigned int uNumAvgBuckets = 0;
        unsigned int uNumHeavyBuckets = 0;
        unsigned int uNumVeryLightBuckets = 0;
        unsigned int uNumVeryHeavyBuckets = 0;
        unsigned int uAvgBucketCount = (m_uNumResources + NUM_BUCKETS - 1) >> LOG2_NUM_BUCKETS;
        for (unsigned int uBucket = 0; uBucket < NUM_BUCKETS; uBucket++)
        {
            ResourceNode *pxResource = m_apxBuckets[uBucket];
            unsigned int uBucketCount = 0;
            for (; pxResource != NULL; pxResource = pxResource->m_pxNext)
            {
                uBucketCount++;
            }
            uMaxBucketCount = Asura_Maths::Max(uMaxBucketCount, uBucketCount);
            uMinBucketCount = Asura_Maths::Min(uMinBucketCount, uBucketCount);
            if (uBucketCount == 0)
                uNumEmptyBuckets++;
            else if (uBucketCount < (uAvgBucketCount >> 1))
                uNumVeryLightBuckets++;
            else if (uBucketCount < uAvgBucketCount)
                uNumLightBuckets++;
            else if (uBucketCount > (uAvgBucketCount << 1))
                uNumVeryHeavyBuckets++;
            else if (uBucketCount > uAvgBucketCount)
                uNumHeavyBuckets++;
            else if (uBucketCount == uAvgBucketCount)
                uNumAvgBuckets++;
            else
            {








































                ASURA_ASSERT(0, "");
            }
        }
        xReport.m_uLargestBucketSize = uMaxBucketCount;
        xReport.m_uSmallestBucketSize = uMinBucketCount;
        xReport.m_uNumEmptyBuckets = uNumEmptyBuckets;
        xReport.m_uNumVeryLightBuckets = uNumVeryLightBuckets;
        xReport.m_uNumLightBuckets = uNumLightBuckets;
        xReport.m_uNumAvgBuckets = uNumAvgBuckets;
        xReport.m_uNumHeavyBuckets = uNumHeavyBuckets;
        xReport.m_uNumVeryHeavyBuckets = uNumVeryHeavyBuckets;
        xReport.m_uNumBuckets = NUM_BUCKETS;
        xReport.m_uNumResources = m_uNumResources;
        xReport.m_uAvgBucketSize = uAvgBucketCount;
    }
    // match: 0x00CA4340
    virtual void Verify() const
    {
        unsigned int uTotalCount = 0;
        for (unsigned int uBucket = 0; uBucket < NUM_BUCKETS; uBucket++)
        {
            for (ResourceNode *pxResource = m_apxBuckets[uBucket]; pxResource != NULL; pxResource = pxResource->m_pxNext) {
                uTotalCount++;
                ASURA_ASSERT(GetBucketFromKey(pxResource->m_xKey) == uBucket, "");
                ASURA_ASSERT(!pxResource->m_pxNext || pxResource->m_pxNext->m_xKey > pxResource->m_xKey, "");
            }
        }
        ASURA_ASSERT(uTotalCount == m_uNumResources, "");
    }


    struct ResourceNode {
        TKey m_xKey;
        unsigned int m_uBanks;
        T *m_pxResource;
        ResourceNode *m_pxNext;

        ResourceNode(TKey xKey, T *pxResource, unsigned int uBanks);
        // match: 0x00CA4A10
        ~ResourceNode() { delete m_pxResource; }
        void Unlink(ResourceNode *&pxPrevNext);
        void Link(ResourceNode *&pxPrevNext);
    };

private:
    ResourceNode *m_apxBuckets[NUM_BUCKETS];
    virtual void DestroyResourceBank(const unsigned int uResourceBankIndex);
    virtual void DestroyAllResourceBanks();
    // match: 0x00CA3970
    unsigned int GetBucketFromKey(TKey xKey) const { return xKey & (NUM_BUCKETS - 1); }
    ResourceNode *LinearSearchForKeyPosition(TKey xKey, unsigned int uBucket);
    ResourceNode *LinearSearchForBeforeKeyPosition(ResourceNode *&pxNode, TKey xKey, unsigned int uBucket);
};

// match: 0x00CA3EB0
template <typename T, typename TKey, int NLog2Buckets>
inline Asura_ResourceSet<T, TKey, NLog2Buckets>::ResourceNode::ResourceNode(TKey xKey, T *pxResource, unsigned int uBanks)
    : m_xKey(xKey), m_uBanks(uBanks), m_pxResource(pxResource)
{
}

// match: 0x00CA3F10
template <typename T, typename TKey, int NLog2Buckets>
inline void Asura_ResourceSet<T, TKey, NLog2Buckets>::ResourceNode::Link(ResourceNode *&pxPrevNext)
{
    m_pxNext = pxPrevNext;
    pxPrevNext = this;
}

// match: 0x00CA4AB0
template <typename T, typename TKey, int NLog2Buckets>
inline void Asura_ResourceSet<T, TKey, NLog2Buckets>::ResourceNode::Unlink(ResourceNode *&pxPrevNext)
{
    pxPrevNext = m_pxNext;
}

// match: 0x00CA3DB0
template <typename T, typename TKey, int NLog2Buckets>
inline typename Asura_ResourceSet<T, TKey, NLog2Buckets>::ResourceNode *Asura_ResourceSet<T, TKey, NLog2Buckets>::LinearSearchForKeyPosition(TKey xKey, unsigned int uBucket)
{
    ResourceNode *pxResourceNode = m_apxBuckets[uBucket];
    for (; pxResourceNode != NULL && pxResourceNode->m_xKey < xKey; pxResourceNode = pxResourceNode->m_pxNext)
    {
    }
    return pxResourceNode;
}

// match: 0x00CA3E20
template <typename T, typename TKey, int NLog2Buckets>
inline typename Asura_ResourceSet<T, TKey, NLog2Buckets>::ResourceNode *Asura_ResourceSet<T, TKey, NLog2Buckets>::LinearSearchForBeforeKeyPosition(ResourceNode *&pxNode, TKey xKey, unsigned int uBucket)
{
    ResourceNode *pxPrevResourceNode = NULL;
    ResourceNode *pxResourceNode = m_apxBuckets[uBucket];
    for (; pxResourceNode != NULL && pxResourceNode->m_xKey < xKey; pxResourceNode = pxResourceNode->m_pxNext)
    {
        pxPrevResourceNode = pxResourceNode;
    }
    pxNode = pxResourceNode;
    return pxPrevResourceNode;
}

// match: 0x00CA38C0
template <typename T, typename TKey, int NLog2Buckets>
inline T *Asura_ResourceSet<T, TKey, NLog2Buckets>::GetResource(TKey xKey)
{
    ResourceNode *pxResourceNode = LinearSearchForKeyPosition(xKey, GetBucketFromKey(xKey));
    return (pxResourceNode != NULL && pxResourceNode->m_xKey == xKey) ? pxResourceNode->m_pxResource : NULL;
}































// match: 0x00EF1700
template <typename T, typename TKey, int NLog2Buckets>
inline T **Asura_ResourceSet<T, TKey, NLog2Buckets>::GetResourceAddress(TKey xKey)
{
    ResourceNode *pxResourceNode = LinearSearchForKeyPosition(xKey, GetBucketFromKey(xKey));

    return (pxResourceNode != NULL && pxResourceNode->m_xKey == xKey) ? &pxResourceNode->m_pxResource : NULL;
}
// match: 0x00CA39B0
template <typename T, typename TKey, int NLog2Buckets>
inline bool Asura_ResourceSet<T, TKey, NLog2Buckets>::AddResource(TKey xKey, T &xResource, bool bAssertIfAlreadyInBank)
{
    const unsigned int uBucket = GetBucketFromKey(xKey);
    ResourceNode *pxResourceNode;
    ResourceNode *pxPrevResourceNode = LinearSearchForBeforeKeyPosition(pxResourceNode, xKey, uBucket);
    if (pxResourceNode != NULL && pxResourceNode->m_xKey == xKey)
    {
        unsigned int uBankMask = 1 << Asura_Resource_System::GetCurrentResourceBankIndex();



        ASURA_ASSERTF((pxResourceNode->m_uBanks & uBankMask) == 0 || !bAssertIfAlreadyInBank, "Resource already present in this Resource Bank for Resource Set %s", GetName().GetString());
        pxResourceNode->m_uBanks |= uBankMask;
        if (&xResource != pxResourceNode->m_pxResource)
        {
            delete &xResource;
        }
        return true;
    }







    ResourceNode *pxNewNode = new ResourceNode(xKey, &xResource, 1 << Asura_Resource_System::GetCurrentResourceBankIndex());
    if (pxNewNode != NULL)
    {
        m_uNumResources++;
        if (pxPrevResourceNode != NULL)
        {
            pxNewNode->Link(pxPrevResourceNode->m_pxNext);
        }
        else
        {
            pxNewNode->Link(m_apxBuckets[uBucket]);
        }










        ASURA_ASSERT(GetResource(xKey) == &xResource, "Internal Error");
    }
    return pxNewNode != NULL;
}

// match: 0x00CA4610
template <typename T, typename TKey, int NLog2Buckets>
inline void Asura_ResourceSet<T, TKey, NLog2Buckets>::DestroyResourceBank(const unsigned int uResourceBankIndex)
{
    const unsigned int uBankMask = ~(1 << uResourceBankIndex);
    for (unsigned int uBucket = 0; uBucket < NUM_BUCKETS; uBucket++)
    {
        ResourceNode *pxResource = m_apxBuckets[uBucket];
        ResourceNode *pxPrevResource = NULL;
        while (pxResource != NULL)
        {
            ResourceNode *pxNextResource = pxResource->m_pxNext;
            pxResource->m_uBanks &= uBankMask;
            if (pxResource->m_uBanks == 0)
            {
                m_uNumResources--;
                pxResource->Unlink(pxPrevResource ? pxPrevResource->m_pxNext : m_apxBuckets[uBucket]);
                delete pxResource;
            }
            else
            {
                pxPrevResource = pxResource;
            }
            pxResource = pxNextResource;
        }
    }
}

// match: 0x00CA47B0
template <typename T, typename TKey, int NLog2Buckets>
inline void Asura_ResourceSet<T, TKey, NLog2Buckets>::DestroyAllResourceBanks()
{
    for (unsigned int uBucket = 0; uBucket < NUM_BUCKETS; uBucket++)
    {
        ResourceNode *pxResource = m_apxBuckets[uBucket];
        while (pxResource != NULL)
        {
            ResourceNode *pxNextResource = pxResource->m_pxNext;
            delete pxResource;
            pxResource = pxNextResource;
        }
    }
    m_uNumResources = 0;
    memset(m_apxBuckets, 0, sizeof(m_apxBuckets));
}

template <typename T, typename TKey, int NLog2Buckets>
class Asura_ResourceSet_Iterator {
public:
    typedef ::Asura_ResourceSet<T, TKey, NLog2Buckets> Asura_ResourceSet;

    // match: 0x00BCAE60
    Asura_ResourceSet_Iterator(Asura_ResourceSet &xResourceSet)
        : m_pxResourceSet(&xResourceSet)
    {
        Begin();
    }
    // match: 0x00BCB430
    void Begin()
    {
        if (m_pxResourceSet->m_uNumResources != 0)
        {
            m_uBucket = 0;
            while ((m_pxResourceNode = m_pxResourceSet->m_apxBuckets[m_uBucket++]) == NULL)
            {
            }
        }
        else
        {
            m_uBucket = Asura_ResourceSet::NUM_BUCKETS;
            m_pxResourceNode = NULL;
        }
    }
    // match: 0x00BCB500
    void Next()
    {
        do
        {
            if (m_pxResourceNode == NULL && m_uBucket == Asura_ResourceSet::NUM_BUCKETS)
            {
                return;
            }
        } while ((m_pxResourceNode = (m_pxResourceNode != NULL) ? m_pxResourceNode->m_pxNext : m_pxResourceSet->m_apxBuckets[m_uBucket++]) == NULL);
    }
    void End();
    // match: 0x00BCAEC0
    bool Done() const { return m_pxResourceNode == NULL; }
    // match: 0x00BCAF10
    TKey GetCurrentHash() const { return (m_pxResourceNode != NULL) ? m_pxResourceNode->m_xKey : 0; }
    // match: 0x00BCAF80
    T *GetCurrent() const { return (m_pxResourceNode != NULL) ? m_pxResourceNode->m_pxResource : NULL; }

private:
    Asura_ResourceSet *m_pxResourceSet;
    typename Asura_ResourceSet::ResourceNode *m_pxResourceNode;
    unsigned int m_uBucket;
};

template <typename T, typename TKey, int NLog2Buckets>
class Asura_ResourceSet_ConstIterator {
public:
    typedef ::Asura_ResourceSet<T, TKey, NLog2Buckets> Asura_ResourceSet;

    Asura_ResourceSet_ConstIterator(const Asura_ResourceSet_Iterator<T, TKey, NLog2Buckets> &);
    // match: 0x010CCE30
    Asura_ResourceSet_ConstIterator(const Asura_ResourceSet &xResourceSet)
        : m_pxResourceSet(&xResourceSet)
    {
        Begin();
    }
    Asura_ResourceSet_ConstIterator &operator=(const Asura_ResourceSet_Iterator<T, TKey, NLog2Buckets> &);
    Asura_ResourceSet_ConstIterator &operator=(const Asura_ResourceSet_ConstIterator &);
    bool operator==(const Asura_ResourceSet_Iterator<T, TKey, NLog2Buckets> &) const;
    bool operator==(const Asura_ResourceSet_ConstIterator &) const;
    // match: 0x010CCF50
    void Begin()
    {
        if (m_pxResourceSet->m_uNumResources != 0)
        {
            m_uBucket = 0;
            while ((m_pxResourceNode = m_pxResourceSet->m_apxBuckets[m_uBucket++]) == NULL)
            {
            }
        }
        else
        {
            m_uBucket = Asura_ResourceSet::NUM_BUCKETS;
            m_pxResourceNode = NULL;
        }
    }
    // match: 0x010CD020
    void Next()
    {
        do
        {
            if (m_pxResourceNode == NULL && m_uBucket == Asura_ResourceSet::NUM_BUCKETS)
            {
                return;
            }
        } while ((m_pxResourceNode = (m_pxResourceNode != NULL) ? m_pxResourceNode->m_pxNext : m_pxResourceSet->m_apxBuckets[m_uBucket++]) == NULL);
    }
    void End();
    // match: 0x010CCE90
    bool Done() const { return m_pxResourceNode == NULL; }
    TKey GetCurrentHash() const;
    // match: 0x010CCEE0
    const T *GetCurrent() const { return (m_pxResourceNode != NULL) ? m_pxResourceNode->m_pxResource : NULL; }

private:
    const Asura_ResourceSet *m_pxResourceSet;
    const typename Asura_ResourceSet::ResourceNode *m_pxResourceNode;
    unsigned int m_uBucket;
};
