#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_LOSCheck.h"

class Asura_Chunk_Stream;

// vtable: 0x019D3748
class Sniper2_BehaviourParams_BTC_LOSCheck : public Axon_BehaviourParams_BTC_LOSCheck {
public:
    typedef Axon_BehaviourParams_BTC_LOSCheck PARENT;
    Sniper2_BehaviourParams_BTC_LOSCheck(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    static const char *GetTypeNameStatic();
    /* 0x00E0 */ bool m_bUseIgnoreForAIVisionLOSFlag;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1000;
};
