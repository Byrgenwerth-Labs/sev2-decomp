#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A20DE0
class Axon_BehaviourParams_BTD_Loop : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_Loop(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    // match: 0x0186D980
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0186D9D0
    static const char *GetTypeNameStatic() { return "Loop"; }
    /* 0x0020 */ int m_iLoopMode;
    /* 0x0024 */ int m_iExitMode;
    /* 0x0028 */ int m_iNumLoops;
    /* 0x002C */ float m_fDuration;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
