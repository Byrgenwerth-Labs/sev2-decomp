#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;
class Axon_Project_Brain;

// pdbx: 0x1715B, 64 bytes, vtable 0x019CD9D0
class Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_ResuscitateIncapacitatedAI(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    Axon_Project_Brain &GetProjectBrain() const;
    /* 0x003C */ float m_fWaitToReviveIncapacitatedAITimer;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
