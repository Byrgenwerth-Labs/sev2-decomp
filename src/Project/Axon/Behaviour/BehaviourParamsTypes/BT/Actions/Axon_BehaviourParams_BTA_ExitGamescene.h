#pragma once

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Base.h"

class Asura_Chunk_Stream;

// vtable: 0x01A1D138
class Axon_BehaviourParams_BTA_ExitGamescene : public Axon_BehaviourParams_BTA_Base {
public:
    typedef Axon_BehaviourParams_BTA_Base PARENT;
    Axon_BehaviourParams_BTA_ExitGamescene(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    // match: 0x0185BB40
    virtual const char *GetTypeName() const { return GetTypeNameStatic(); }
    // match: 0x0185BB90
    static const char *GetTypeNameStatic() { return "GS2 Exit Gamescene"; }
    /* 0x0020 */ bool m_bPreserveMomentum;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
