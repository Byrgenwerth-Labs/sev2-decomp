#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex: out-of-line functions in Sniper2_Beahviour_BTA_IncrementTacticalRouteIndex.cpp (6)
// pdbx: 0x173C1, 64 bytes, vtable 0x019CB558
class Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_IncrementTacticalRouteIndex(Axon_Project_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    Axon_Project_Brain &GetProjectBrain();
private:
    /* 0x003C */ Axon_Project_Brain &m_xProjectBrain;
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
