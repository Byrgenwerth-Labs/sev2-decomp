#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x797D, 68 bytes, vtable 0x01A1DCC0
class Axon_BehaviourParams_BTA_PlaySoundEvent : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_PlaySoundEvent(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0185F5B0
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185F600
    static const char *GetTypeNameStatic() { return "Play Sound Event"; }
    /* 0x0020 */ Axon_MetaValue m_xSoundEventHashID;
    /* 0x0040 */ bool m_bWaitForCompletion;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
