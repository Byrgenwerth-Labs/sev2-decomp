#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
namespace Asura_Navigation { class AStarFunctor; }
namespace Asura_Navigation { class PathRefineFunctor; }
class Asura_Vector_2;
class Axon_Brain;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_BTA_ReactToGrenade: out-of-line functions in Sniper2_Behaviour_BTA_ReactToGrenade.cpp (21)
// pdbx: 0x23E29, 92 bytes, vtable 0x019CD610
class Sniper2_Behaviour_BTA_ReactToGrenade : public Axon_Behaviour_BTA_Base {
public:
    enum State {
        RTG_STATE_LOOK = 0,
        RTG_STATE_BARK = 1,
        RTG_STATE_RUN = 2,
        RTG_STATE_ANALYSE = 3,
        RTG_STATE_COWER = 4,
        RTG_STATE_REACT = 5,
        RTG_STATE_RECOVER = 6,
        RTG_STATE_WAITFORRECOVERY = 7,
        RTG_NUM_STATES = 8,
    };
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_ReactToGrenade(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
protected:
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    void LookAt(float fTimeslice);
    void Bark(float fTimeslice);
    void Recover(float fTimeslice);
    void WaitForRecovery(float fTimeslice);
    void Analyse(float fTimeslice);
    void Cower(float fTimeslice);
    void React(float fTimeslice);
    void StartMove();
    void StartLookAroundMove();
    void AbortMove();
    void Cleanup();
public:
protected:
    /* 0x003C */ Sniper2_Behaviour_BTA_ReactToGrenade::State m_eState;
    void SetState(Sniper2_Behaviour_BTA_ReactToGrenade::State eNewState);
    /* 0x0040 */ unsigned int m_uGrenadeReactingTo;
    /* 0x0044 */ float m_fLookAtTimer;
    /* 0x0048 */ Asura_Navigation::AStarFunctor *m_pxAStarFunctor;
    /* 0x004C */ Asura_Navigation::PathRefineFunctor *m_pxRefineFunctor;
    /* 0x0050 */ Asura_Vector_3 m_xDirectionToAvoid;
private:
    Axon_Project_Brain &GetProjectBrain();
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
