#pragma once

#include "Collections/Asura_Collection_HashTable.h"
#include "Core/MetaElements/Asura_MetaTag_Query.h"

class Asura_Chunk_Stream;
template <typename T> class Asura_Collection_Vector;
template <typename T> class Asura_ConstReferenceWrapper;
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
    void Clear();
    bool WriteToChunkStream(Asura_Chunk_Stream &) const;
    const Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > *FindResources(const Asura_MetaTag_Query &) const;
    const Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> > *FindResources(const Asura_MetaTag_Query &, typename Asura_MetaTaggedResource_Library<T>::NotFoundFunctor_Base *) const;
    unsigned int GetSize() const;
    const Asura_MetaTaggedResource_Library<T> &GetLibrary() const;
    typedef Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey, Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> >, Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> > CachedResults;
private:
    /* 0x0000 */ const Asura_MetaTaggedResource_Library<T> &m_xLibrary;
    /* 0x0004 */ Asura_Collection_HashTable<Asura_MetaTag_QueryCacheKey, Asura_Collection_Vector<Asura_ConstReferenceWrapper<T> >, Asura_Default_Hash<Asura_MetaTag_QueryCacheKey> > m_xCachedResults;
    static const unsigned int s_uChunkVersion;
    Asura_MetaTaggedResource_QueryCache<T> &operator=(const Asura_MetaTaggedResource_QueryCache<T> &);
};
