#pragma once

#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_CollectionHelper_Algorithms.h"
#include "Core/Asura_GeneralPurposeFunctors.h"
#include "Core/MetaElements/Asura_MetaTag_Query.h"

template <typename T> class Asura_MetaTaggedResource_Library;

// pdbx: 0x24625, 136 bytes
class Asura_MetaTag_QueryCacheKey {
public:
    Asura_MetaTag_QueryCacheKey(const Asura_MetaTag_Query &xQuery, unsigned int uNotFoundClassHash);
    unsigned int GetHashID() const;
    bool operator==(const Asura_MetaTag_QueryCacheKey &xOther) const;
    bool operator<(const Asura_MetaTag_QueryCacheKey &) const;
    const Asura_MetaTag_Query &GetQuery() const;
    unsigned int GetNotFoundClassHash() const;
private:
    /* 0x0000 */ Asura_MetaTag_Query m_xQuery;
    /* 0x0084 */ unsigned int m_uNotFoundClassHash;
};

// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_MetaTaggedResource_QueryCache {
public:
    typedef Asura_MetaTaggedResource_Library<T> Library;
    typedef Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > Results;
    Asura_MetaTaggedResource_QueryCache(const Asura_MetaTaggedResource_Library<T> &, const unsigned int);
private:
    Asura_MetaTaggedResource_QueryCache();
    Asura_MetaTaggedResource_QueryCache(const Asura_MetaTaggedResource_QueryCache<T> &);
public:
    // match: 0x00BF7860
    void Clear() { m_xCachedResults.Clear(); }
    template <typename TResourceFindFunctor>
    bool ReadFromChunkStream(Asura_Chunk_Stream &xStream, TResourceFindFunctor &xResourceFindFunctor);
    bool WriteToChunkStream(Asura_Chunk_Stream &) const;
    const Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > *FindResources(const Asura_MetaTag_Query &) const;
    const Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > *FindResources(const Asura_MetaTag_Query &, typename Asura_MetaTaggedResource_Library<T>::NotFoundFunctor_Base *) const;
    unsigned int GetSize() const;
    const Asura_MetaTaggedResource_Library<T> &GetLibrary() const;
    typedef Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey, Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> >, Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> > CachedResults;
private:
    /* 0x0000 */ const Asura_MetaTaggedResource_Library<T> &m_xLibrary;
    /* 0x0004 */ mutable Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey, Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> >, Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> > m_xCachedResults;
    static const unsigned int s_uChunkVersion;
    Asura_MetaTaggedResource_QueryCache<T> &operator=(const Asura_MetaTaggedResource_QueryCache<T> &);
};

































































// match: 0x00C17CC0
inline Asura_MetaTag_QueryCacheKey::Asura_MetaTag_QueryCacheKey(const Asura_MetaTag_Query &xQuery, unsigned int uNotFoundClassHash)
    : m_xQuery(xQuery)
    , m_uNotFoundClassHash(uNotFoundClassHash)
{
}
// match: 0x00C19300
inline unsigned int Asura_MetaTag_QueryCacheKey::GetHashID() const
{
    unsigned int uHash = m_xQuery.GetHashID();
    if (m_uNotFoundClassHash != 0)
    {
        uHash = Asura_ConcatenateHashID_Binary(uHash, &m_uNotFoundClassHash, sizeof(m_uNotFoundClassHash));
    }
    return uHash;
}
// match: 0x00C18150
inline bool Asura_MetaTag_QueryCacheKey::operator==(const Asura_MetaTag_QueryCacheKey &xOther) const
{
    if (m_uNotFoundClassHash != xOther.m_uNotFoundClassHash)
    {
        return false;
    }
    if (m_xQuery.GetSize() != xOther.m_xQuery.GetSize())
    {
        return false;
    }
    return Asura_CollectionHelper_Algorithms::Equal(m_xQuery.GetBegin(), m_xQuery.GetEnd(), xOther.m_xQuery.GetBegin());
}





















































// match: 0x00BFE2C0
template <typename T>
inline Asura_MetaTaggedResource_QueryCache<T>::Asura_MetaTaggedResource_QueryCache(const Asura_MetaTaggedResource_Library<T> &xLibrary, const unsigned int uHashTableSize)
    : m_xLibrary(xLibrary), m_xCachedResults(uHashTableSize, NULL)
{
}
// match: 0x00C177D0
template <typename T>
template <typename TResourceFindFunctor>
inline bool Asura_MetaTaggedResource_QueryCache<T>::ReadFromChunkStream(Asura_Chunk_Stream &xStream, TResourceFindFunctor &xResourceFindFunctor)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    if (xReadHelper.ReadAndCheckVersion(2, 0xFFFFFFFFu))
    {
        unsigned int uNumKeys;
        if (xReadHelper.Read(1, uNumKeys))
        {
            for (unsigned int u = 0; u < uNumKeys; ++u)
            {
                Asura_MetaTag_Query xQuery;
                xQuery.ReadFromChunkStream(xStream);

                unsigned int uFilterClassHash;
                xReadHelper.ReadOld(1, 2, uFilterClassHash);

                unsigned int uNotFoundClassHash;
                xReadHelper.Read(1, uNotFoundClassHash);

                Asura_MetaTag_QueryCacheKey xKey(xQuery, uNotFoundClassHash);
                const bool bKeyAlreadyExists = m_xCachedResults.Contains(xKey);

                unsigned int uNumResources;
                xReadHelper.Read(1, uNumResources);

                Results xNewResults(uNumResources, NULL);
                for (unsigned int v = 0; v < uNumResources; ++v)
                {
                    unsigned int uResourceHash;
                    xReadHelper.Read(1, uResourceHash);

                    if (!bKeyAlreadyExists)
                    {
                        const T *pxResource = xResourceFindFunctor.FindResource(uResourceHash);
                        if (pxResource == NULL)
                        {
                            ASURA_ASSERTF(false, "Failed to find resource %08X when reading data for the mete-tag query-cache.", uResourceHash);
                        }
                        else
                        {
                            xNewResults.Insert(Asura_ConstReferenceWrapper<T>(*pxResource));
                        }
                    }
                }

                if (!bKeyAlreadyExists)
                {
                    m_xCachedResults.Insert(xKey, xNewResults);
                }
            }
            return true;
        }
        else
        {
            return false;
        }
    }
    else
    {
        return false;
    }
}
























































// match: 0x017F1A30
template <typename T>
inline const Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > *Asura_MetaTaggedResource_QueryCache<T>::FindResources(const Asura_MetaTag_Query &xQuery) const
{

    Asura_MetaTag_QueryCacheKey xKey(xQuery, 0u);

    const Results *pxResults = m_xCachedResults.Find(xKey);

    if (pxResults != NULL)
    {


        return pxResults;
    }
    else
    {
        Results xTempResults;


        m_xLibrary.FindResources(xQuery, xTempResults);

        { // PDB block +0x87..+0x15D, xNewIterator

            Asura_ConstIterator_HashTable<CachedResults, Results, Asura_CollectionNode_HashTable<Asura_MetaTag_QueryCacheKey, Results> > xNewIterator(m_xCachedResults.InsertReturningIterator(xKey, xTempResults));

            if (xNewIterator.IsValid())
            {
                const Results &xInsertedResults = xNewIterator.GetData();



                return &xInsertedResults;
            }
            else
            {
                ASURA_ASSERT(false, "Failed to add results to meta-tagged resource query-cache.");

                return NULL;
            }
        }
    }
}
