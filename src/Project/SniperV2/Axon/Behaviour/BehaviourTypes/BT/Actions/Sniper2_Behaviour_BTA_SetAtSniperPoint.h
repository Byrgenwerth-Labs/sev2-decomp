#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;

// vtable: 0x019CDDA8
class Sniper2_Behaviour_BTA_SetAtSniperPoint : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_SetAtSniperPoint(Axon_Project_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:





































    // match: 0x01495B70
    Axon_Project_Brain &GetProjectBrain() const { return static_cast<Axon_Project_Brain &>(GetBrain()); }

    /* 0x003C */ unsigned int m_uSniperPointGuid;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
