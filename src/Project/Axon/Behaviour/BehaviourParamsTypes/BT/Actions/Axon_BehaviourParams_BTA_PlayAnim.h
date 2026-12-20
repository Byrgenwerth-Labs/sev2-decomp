#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1D998
class Axon_BehaviourParams_BTA_PlayAnim : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_PlayAnim(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0185E290
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185E2E0
    static const char *GetTypeNameStatic() { return "Play Anim"; }
    /* 0x0020 */ unsigned int m_uAnimTemplateSequenceID;
    /* 0x0024 */ bool m_bWaitForAnimCompletion;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};
