#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A216C8
class Axon_BehaviourParams_BTD_TimerFilter : public Axon_BehaviourParams_BTD_Base {
public:
    typedef Axon_BehaviourParams_BTD_Base PARENT;
    Axon_BehaviourParams_BTD_TimerFilter(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    // match: 0x01870B30
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x01870B80
    static const char *GetTypeNameStatic() { return "Timer Filter"; }
    /* 0x0020 */ float m_fFilterDuration;
    /* 0x0024 */ bool m_bOnSuccess;
    /* 0x0025 */ bool m_bOnFailure;
    /* 0x0026 */ bool m_bOnTermination;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};
