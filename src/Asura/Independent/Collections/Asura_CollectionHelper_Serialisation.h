#pragma once

class Asura_Chunk_Stream;
template <class T> class Asura_AbstractClassFactory;

namespace Asura_CollectionHelper_Serialisation {
namespace Implementation {

template <class DataType, class SerialisationDataType>
struct SerialisationPolicy {
public:
    SerialisationPolicy(Asura_Chunk_Stream &);
private:
    Asura_Chunk_Stream &m_xStream;
    SerialisationPolicy &operator=(const SerialisationPolicy &);
};

template <class CollectionType, class SerialisationDataType, class PolicyType>
struct ReadFromChunkStream {
    bool operator()(CollectionType &, PolicyType &);
};

template <class CollectionType, class SerialisationDataType, class PolicyType>
struct WriteToChunkStream {
    bool operator()(const CollectionType &, PolicyType &);
};

} // namespace Implementation

template <class CollectionType>
static inline bool ReadFromChunkStream(CollectionType &xCollection, Asura_Chunk_Stream &xStream)
{
    typedef Implementation::SerialisationPolicy<typename CollectionType::DataType, typename CollectionType::SerialisationDataType> SerialisationPolicy;
    SerialisationPolicy xSerialisationPolicy(xStream);
    return Implementation::ReadFromChunkStream<CollectionType, typename CollectionType::SerialisationDataType, SerialisationPolicy>()(xCollection, xSerialisationPolicy);
}

template <class CollectionType>
static inline bool WriteToChunkStream(const CollectionType &xCollection, Asura_Chunk_Stream &xStream)
{
    typedef Implementation::SerialisationPolicy<typename CollectionType::DataType, typename CollectionType::SerialisationDataType> SerialisationPolicy;
    SerialisationPolicy xSerialisationPolicy(xStream);
    return Implementation::WriteToChunkStream<CollectionType, typename CollectionType::SerialisationDataType, SerialisationPolicy>()(xCollection, xSerialisationPolicy);
}

template <class CollectionType, class FactoryBaseType>
bool ReadFromChunkStream(const Asura_AbstractClassFactory<FactoryBaseType> &xClassFactory, CollectionType &xCollection, Asura_Chunk_Stream &xStream);

template <class CollectionType, class FactoryBaseType>
bool WriteToChunkStream(const Asura_AbstractClassFactory<FactoryBaseType> &xClassFactory, const CollectionType &xCollection, Asura_Chunk_Stream &xStream);

} // namespace Asura_CollectionHelper_Serialisation
