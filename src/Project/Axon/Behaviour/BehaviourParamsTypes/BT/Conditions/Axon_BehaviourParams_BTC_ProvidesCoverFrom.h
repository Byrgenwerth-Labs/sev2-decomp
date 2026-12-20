#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x74F1, 136 bytes, vtable 0x01A1FF4C
class Axon_BehaviourParams_BTC_ProvidesCoverFrom : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_ProvidesCoverFrom(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0044 */ Axon_MetaValue m_xCoverpointObject;
    /* 0x0064 */ Axon_MetaValue m_xTargetPosition;
    /* 0x0084 */ bool m_bMustSeePositionFromEmerge;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
