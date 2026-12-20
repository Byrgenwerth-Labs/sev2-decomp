#pragma once

class Asura_Chunk_Stream;

namespace Asura_CollectionHelper_Serialisation {
namespace Implementation {

template <class CollectionType>
struct BeginReadingCollection {
    bool operator()(CollectionType &xCollection, const unsigned int uNumElements) { return true; }
};

template <class CollectionType, class SerialisationDataType>
struct InsertReadDataIntoCollection {
    // match: 0x00C4A530
    bool operator()(CollectionType &xCollection, const unsigned int, const SerialisationDataType &xData)
    {
        return xCollection.Insert(xData);
    }

};

template <class CollectionType>
struct EndReadingCollection {
    // match: 0x00C4A590
    bool operator()(CollectionType &, const unsigned int)
    {
        return true;
    }


};

template <class DataType, class SerialisationDataType>
struct SerialisationPolicy {
public:
    // match: 0x00C4A190
    SerialisationPolicy(Asura_Chunk_Stream &xStream) : m_xStream(xStream) {}
    // match: 0x00C4A420
    bool ReadData(SerialisationDataType &xData) { m_xStream >> xData; return true; }
    // match: 0x00C4A480
    Asura_Chunk_Stream &GetStream() { return m_xStream; }
private:
    Asura_Chunk_Stream &m_xStream;
    SerialisationPolicy &operator=(const SerialisationPolicy &);
};

template <class CollectionType, class SerialisationDataType, class PolicyType>
struct ReadFromChunkStream {
    bool operator()(CollectionType &xCollection, PolicyType &xSerialisationPolicy);
};

template <class CollectionType, class SerialisationDataType, class PolicyType>
struct WriteToChunkStream {
    bool operator()(const CollectionType &, PolicyType &);
};






























































































































































































































































































































// match: 0x00C4A1E0
template <class CollectionType, class SerialisationDataType, class PolicyType>
bool ReadFromChunkStream<CollectionType, SerialisationDataType, PolicyType>::operator()(CollectionType &xCollection, PolicyType &xSerialisationPolicy)
{
    Asura_Chunk_Stream &xStream = xSerialisationPolicy.GetStream();



    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {
    case 1:
        {





            unsigned int uCount;
            xStream >> uCount;

            if (BeginReadingCollection<CollectionType>()(xCollection, uCount)) {


                for (unsigned int u = 0; u < uCount; u++) {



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
    default: {



        ASURA_ASSERT(false, "Unexpected chunk-version found when reading collection");
        return false;
    }
    }
}

} // namespace Implementation

// match: 0x00C49BD0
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

} // namespace Asura_CollectionHelper_Serialisation
