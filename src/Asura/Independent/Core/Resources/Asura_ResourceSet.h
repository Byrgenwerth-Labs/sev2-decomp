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

template <typename T, typename TKey, int NLog2Buckets>
class Asura_ResourceSet : private Asura_ResourceSet_Base {
    friend class Asura_ResourceSet_Iterator<T, TKey, NLog2Buckets>;
    friend class Asura_ResourceSet_ConstIterator<T, TKey, NLog2Buckets>;

    typedef Asura_ResourceSet_ConstIterator<T, TKey, NLog2Buckets> ConstIterator;
    typedef Asura_ResourceSet_Iterator<T, TKey, NLog2Buckets> Iterator;

    enum {
        LOG2_NUM_BUCKETS = NLog2Buckets,
        NUM_BUCKETS = 1 << NLog2Buckets
    };

public:
    Asura_ResourceSet(const char *pName);
    virtual ~Asura_ResourceSet();
    unsigned int GetNumResources() const;
    const Asura_String &GetName() const;
    const T *GetResource(TKey) const;
    T *GetResource(TKey);
    T **GetResourceAddress(TKey);
    bool AddResource(TKey, T &, bool);
    void Reset();
    void ResetBank(const unsigned int);
    virtual void CreateEfficiencyReport(Asura_ResourceSet_EfficencyReport &) const;
    virtual void Verify() const;

    struct ResourceNode {
        TKey m_xKey;
        unsigned int m_uBanks;
        T *m_pxResource;
        ResourceNode *m_pxNext;

        ResourceNode(TKey, T *, unsigned int);
        ~ResourceNode();
        void Unlink(ResourceNode *&);
        void Link(ResourceNode *&);
    };

private:
    ResourceNode *m_apxBuckets[NUM_BUCKETS];
    virtual void DestroyResourceBank(const unsigned int);
    virtual void DestroyAllResourceBanks();
    unsigned int GetBucketFromKey(TKey) const;
    ResourceNode *LinearSearchForKeyPosition(TKey, unsigned int);
    ResourceNode *LinearSearchForBeforeKeyPosition(ResourceNode *&, TKey, unsigned int);
};

template <typename T, typename TKey, int NLog2Buckets>
class Asura_ResourceSet_Iterator {
public:
    typedef ::Asura_ResourceSet<T, TKey, NLog2Buckets> Asura_ResourceSet;

    Asura_ResourceSet_Iterator(Asura_ResourceSet &xResourceSet);
    void Begin();
    void Next();
    void End();
    bool Done() const;
    TKey GetCurrentHash() const;
    T *GetCurrent() const;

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
