#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Brain;
class Axon_Project_Brain;
class Sniper2_ServerEntity_Actor;

// vtable: 0x019CC0C0
class Sniper2_Behaviour_BTA_DropIncapacitatedAI : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_DropIncapacitatedAI(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:






















    // match: 0x014878D0
    Axon_Project_Brain &GetProjectBrain() const { return static_cast<Axon_Project_Brain &>(GetBrain()); }
    /* 0x003C */ Sniper2_ServerEntity_Actor *m_pxMe;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
