#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Managers/Axon_BehaviourParams_BTM_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A21920
class Axon_BehaviourParams_BTM_Continuous : public Axon_BehaviourParams_BTM_Base {
public:
    typedef Axon_BehaviourParams_BTM_Base PARENT;
    Axon_BehaviourParams_BTM_Continuous(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    // match: 0x01871350
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x018713A0
    static const char *GetTypeNameStatic() { return "Continuous"; }
    /* 0x0024 */ float m_fUpdatePeriod;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
