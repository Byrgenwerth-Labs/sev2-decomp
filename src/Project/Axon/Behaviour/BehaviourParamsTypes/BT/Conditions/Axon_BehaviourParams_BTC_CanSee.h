#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "BehaviourTrees/Axon_BehaviourTree_Types.h"

class Asura_Chunk_Stream;

// pdbx: 0x7649, 164 bytes, vtable 0x01A1EF34
class Axon_BehaviourParams_BTC_CanSee : public Axon_BehaviourParams_BTC_Base {
public:
    typedef Axon_BehaviourParams_BTC_Base PARENT;
    Axon_BehaviourParams_BTC_CanSee(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0044 */ Axon_MetaValue m_xSourceActor;
    /* 0x0064 */ Axon_MetaValue m_xTargetObject;
    /* 0x0084 */ Axon_MetaValue m_xMaxKnowledgeLifeTime;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};




















// match: 0x01864BB0
inline const char *Axon_BehaviourParams_BTC_CanSee::GetTypeName() const { return GetTypeNameStatic(); }
// match: 0x01864C00
inline const char *Axon_BehaviourParams_BTC_CanSee::GetTypeNameStatic() { return "Can See"; }
