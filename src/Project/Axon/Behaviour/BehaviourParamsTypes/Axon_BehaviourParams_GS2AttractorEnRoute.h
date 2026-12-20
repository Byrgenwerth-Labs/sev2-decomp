#pragma once

#include "Behaviour/Axon_BehaviourParams.h"

class Asura_Chunk_Stream;

// pdbx: 0x8002, 44 bytes, vtable 0x01A1C490
class Axon_BehaviourParams_GS2AttractorEnRoute : public Axon_BehaviourParams {
public:
    typedef Axon_BehaviourParams PARENT;
    Axon_BehaviourParams_GS2AttractorEnRoute(const Axon_BehaviourParams_GS2AttractorEnRoute &xAttParams);
    Axon_BehaviourParams_GS2AttractorEnRoute(const unsigned int uBehaviourType);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uParamsType) const;
    virtual const char *GetTypeName() const;
    static const char *GetTypeNameStatic();
    /* 0x0020 */ bool m_bUseDestinationOffset;
    /* 0x0024 */ float m_fDestinationOffset;
    /* 0x0028 */ int m_iNumMovementAttemptsBeforeTeleport;
protected:
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
private:
    static const unsigned int uCURRENT_CHUNK_VERSION;
};

// guess: Axon_Msg_GS2_Attractor_Node_Cancel: read by 1 modules; narrowest common header (4 readers)
// pdbx: 0x1FA74, 4 bytes
struct Axon_Msg_GS2_Attractor_Node_Cancel {
    /* 0x0000 */ unsigned int m_uAttractorGuid;
};
