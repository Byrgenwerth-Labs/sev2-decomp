#pragma once

#include "ChunkSystem/Asura_Chunk_Stream.h"
template <class T> class Asura_AbstractClassFactory;
namespace Asura_CollectionHelper_Serialisation {
namespace Implementation {

template <class CollectionType>
struct BeginReadingCollection {
    // match: 0x00D13AD0
    bool operator()(CollectionType &xCollection, const unsigned int uNumElements)
    {
        return true;
    }
};
template <class CollectionType, class DataType>
struct InsertReadDataIntoCollection {
    // match: 0x00BEF970
    bool operator()(CollectionType &xCollection, const unsigned int uIndex, const DataType &xData)
    {
        return xCollection.Insert(xData);
    }
};

template <class CollectionType>
struct EndReadingCollection {
    // match: 0x00BEF9D0
    bool operator()(CollectionType &xCollection, const unsigned int uNumElements)
    {
        return true;
    }
};

template <class CollectionType>
struct BeginWritingCollection {
    // match: 0x00BEFA10
    bool operator()(const CollectionType &xCollection, const unsigned int uNumElements)
    {
        return true;
    }
};

template <class CollectionType>
struct EndWritingCollection {
    // match: 0x00BEFA50
    bool operator()(const CollectionType &xCollection, const unsigned int uNumElements)
    {
        return true;
    }
};

template <class DataType, class SerialisationDataType>
struct SerialisationPolicy {
public:
    // match: 0x00BEEC60
    SerialisationPolicy(Asura_Chunk_Stream &xStream) : m_xStream(xStream) {}
    // match: 0x00BEF580
    bool ReadData(SerialisationDataType &xData)
    {
        m_xStream >> xData;
        return true;
    }
    // match: 0x00BEF640
    bool WriteData(const SerialisationDataType &xData)
    {
        m_xStream << xData;
        return true;
    }
    // match: 0x00BEF700
    Asura_Chunk_Stream &GetStream() { return m_xStream; }
private:
    Asura_Chunk_Stream &m_xStream;
    SerialisationPolicy &operator=(const SerialisationPolicy &);
};

template <class BaseType>
struct SerialisationPolicy<BaseType *, Asura_AbstractClassFactory<BaseType> > {
public:
    // match: 0x00D08FA0
    SerialisationPolicy(const Asura_AbstractClassFactory<BaseType> &xClassFactory, Asura_Chunk_Stream &xStream)
        : m_xClassFactory(xClassFactory), m_xStream(xStream)
    {
    }
    // match: 0x00D093A0
    bool ReadData(BaseType *&pxNewClass)
    {
        return m_xClassFactory.Create(m_xStream, pxNewClass, true);
    }
    // match: 0x00D09410
    bool WriteData(const BaseType *pxData)
    {
        return m_xClassFactory.WriteToChunkStream(m_xStream, pxData);
    }
    // match: 0x00D09480
    Asura_Chunk_Stream &GetStream() { return m_xStream; }
private:
    const Asura_AbstractClassFactory<BaseType> &m_xClassFactory;
    Asura_Chunk_Stream &m_xStream;
    SerialisationPolicy &operator=(const SerialisationPolicy &);
};










































































































































































































































































template <class CollectionType, class SerialisationDataType, class PolicyType>
struct ReadFromChunkStream {
    // match: 0x00BEECB0
    bool operator()(CollectionType &xCollection, PolicyType &xSerialisationPolicy)
    {
        Asura_Chunk_Stream &xStream = xSerialisationPolicy.GetStream();
        unsigned int uVersion;
        xStream >> uVersion;
        switch (uVersion) {
        case 1u:
            {
                unsigned int uCount;
                xStream >> uCount;
                if (BeginReadingCollection<CollectionType>()(xCollection, uCount)) {
                    for (unsigned int u = 0u; u < uCount; ++u) {
                        SerialisationDataType xSerialisationData;
                        if (xSerialisationPolicy.ReadData(xSerialisationData)) {
                            if (!InsertReadDataIntoCollection<CollectionType, SerialisationDataType>()(xCollection, u, xSerialisationData)) {
                                return false;
                            }
                        } else {
                            return false;
                        }
                    }
                    return EndReadingCollection<CollectionType>()(xCollection, uCount);
                } else {
                    return false;
                }
            }
        default:
            {































                ASURA_ASSERT(false, "Unexpected chunk-version found when reading collection");
                return false;
            }
        }
    }
};

template <class CollectionType, class SerialisationDataType, class PolicyType>
struct WriteToChunkStream {
    // match: 0x00BEEF00
    bool operator()(const CollectionType &xCollection, PolicyType &xSerialisationPolicy)
    {
        Asura_Chunk_Stream &xStream = xSerialisationPolicy.GetStream();
        const unsigned int uCount = xCollection.GetSize();
        xStream << 1u;
        xStream << uCount;
        if (BeginWritingCollection<CollectionType>()(xCollection, uCount)) {
            for (typename CollectionType::SaveIterator xIterator = xCollection.BeginSaveIteration(); xIterator.IsIterating(); xIterator.Next()) {
                const SerialisationDataType &xData = xIterator.GetData();
                if (!xSerialisationPolicy.WriteData(xData)) {
                    return false;
                }
            }
            return EndWritingCollection<CollectionType>()(xCollection, uCount);
        } else {
            return false;
        }
    }
};

} // namespace Implementation
// match: 0x00BE2910
template <class CollectionType>
static inline bool ReadFromChunkStream(CollectionType &xCollection, Asura_Chunk_Stream &xStream)
{
    typedef Implementation::SerialisationPolicy<typename CollectionType::SerialisationDataType, typename CollectionType::SerialisationDataType> SerialisationPolicy;
    SerialisationPolicy xSerialisationPolicy(xStream);
    return Implementation::ReadFromChunkStream<CollectionType, typename CollectionType::SerialisationDataType, SerialisationPolicy>()(xCollection, xSerialisationPolicy);
}
// match: 0x00BE29D0
template <class CollectionType>
static inline bool WriteToChunkStream(const CollectionType &xCollection, Asura_Chunk_Stream &xStream)
{
    typedef Implementation::SerialisationPolicy<typename CollectionType::SerialisationDataType, typename CollectionType::SerialisationDataType> SerialisationPolicy;
    SerialisationPolicy xSerialisationPolicy(xStream);
    return Implementation::WriteToChunkStream<CollectionType, typename CollectionType::SerialisationDataType, SerialisationPolicy>()(xCollection, xSerialisationPolicy);
}
// match: 0x00D08D00
template <class CollectionType, class FactoryBaseType>
static inline bool ReadFromChunkStream(const Asura_AbstractClassFactory<FactoryBaseType> &xClassFactory, CollectionType &xCollection, Asura_Chunk_Stream &xStream)
{
    typedef Implementation::SerialisationPolicy<typename CollectionType::SerialisationDataType, Asura_AbstractClassFactory<FactoryBaseType> > SerialisationPolicy;
    SerialisationPolicy xSerialisationPolicy(xClassFactory, xStream);
    return Implementation::ReadFromChunkStream<CollectionType, typename CollectionType::SerialisationDataType, SerialisationPolicy>()(xCollection, xSerialisationPolicy);
}
// match: 0x00D08DC0
template <class CollectionType, class FactoryBaseType>
static inline bool WriteToChunkStream(const Asura_AbstractClassFactory<FactoryBaseType> &xClassFactory, const CollectionType &xCollection, Asura_Chunk_Stream &xStream)
{
    typedef Implementation::SerialisationPolicy<typename CollectionType::SerialisationDataType, Asura_AbstractClassFactory<FactoryBaseType> > SerialisationPolicy;
    SerialisationPolicy xSerialisationPolicy(xClassFactory, xStream);
    return Implementation::WriteToChunkStream<CollectionType, typename CollectionType::SerialisationDataType, SerialisationPolicy>()(xCollection, xSerialisationPolicy);
}

} // namespace Asura_CollectionHelper_Serialisation
