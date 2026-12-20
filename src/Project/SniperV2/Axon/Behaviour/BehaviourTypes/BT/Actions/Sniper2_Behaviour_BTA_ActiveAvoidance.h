#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
namespace Asura_Navigation { class AStarFunctor; }
namespace Asura_Navigation { class PathRefineFunctor; }
class Asura_Vector_2;
class Axon_Brain;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_BTA_ActiveAvoidance: out-of-line functions in Sniper2_Behaviour_BTA_ActiveAvoidance.cpp (12)
// pdbx: 0x173AE, 80 bytes, vtable 0x019CB730
class Sniper2_Behaviour_BTA_ActiveAvoidance : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_ActiveAvoidance(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
protected:
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    bool FindPositionToReach();
    void Run(float fTimeslice);
    void Cleanup();
    /* 0x003C */ Asura_Vector_3 m_xPositionToReach;
    /* 0x0048 */ Asura_Navigation::AStarFunctor *m_pxAStarFunctor;
    /* 0x004C */ Asura_Navigation::PathRefineFunctor *m_pxRefineFunctor;
private:
    Axon_Project_Brain &GetProjectBrain();
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
