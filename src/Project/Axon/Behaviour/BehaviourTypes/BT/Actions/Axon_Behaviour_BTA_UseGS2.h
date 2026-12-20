#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;

// guess: Axon_Behaviour_BTA_UseGS2: out-of-line functions in Axon_Behaviour_BTA_UseGS2.cpp (9)
// pdbx: 0x5152, 68 bytes, vtable 0x01A166D0
class Axon_Behaviour_BTA_UseGS2 : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Axon_Behaviour_BTA_UseGS2(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PerFrameUpdate(const float fTimeslice);
    bool InitFromParams();
private:
    /* 0x003C */ unsigned int m_uGS2NodeGuid;
    /* 0x0040 */ bool m_bCreateInline;
    /* 0x0041 */ bool m_bTeleportToNode;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
