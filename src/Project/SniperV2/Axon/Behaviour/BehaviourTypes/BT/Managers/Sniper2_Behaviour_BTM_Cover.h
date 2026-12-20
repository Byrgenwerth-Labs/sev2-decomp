#pragma once

#include "Behaviour/Axon_Behaviour.h"
#include "Behaviour/BehaviourTypes/BT/Managers/Axon_Behaviour_BTM_Base.h"
#include "Entity/Asura_Entity.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Axon_BehaviourParams;
class Axon_Brain;
class Axon_Project_Brain;

// vtable: 0x019D0828
class Sniper2_Behaviour_BTM_Cover : public Axon_Behaviour_BTM_Base {
public:
    enum State {
        COVER_STATE_INVALID = 0,
        COVER_STATE_ENTER = 1,
        COVER_STATE_IN = 2,
        COVER_STATE_EMERGING = 3,
        COVER_STATE_EMERGED = 4,
        COVER_STATE_RETURNING = 5,
        COVER_STATE_EXIT = 6,
        NUM_COVER_STATES = 7,
    };
    typedef Axon_Behaviour_BTM_Base PARENT;
    Sniper2_Behaviour_BTM_Cover(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void HandleParams(const Axon_BehaviourParams *pxParams);
    virtual Axon_Behaviour::CanRunResult CanRun();
    virtual void DoUpdate(const float fTimeslice);
    virtual void DoPause();
protected:
    virtual bool Activate();
    virtual void Update(const float fTimeslice);
    virtual void PostLoadInitialise();
    virtual bool CanTerminate() const;
    virtual void RequestTerminate();
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    // match: 0x014AA5B0
    virtual unsigned int GetDebugTextColour() const { return 0xFF808080; }
    // match: 0x014AB2B0
    Sniper2_Behaviour_BTM_Cover::State GetCurrentState() const { return m_eState; }
    // match: 0x014AB570
    Sniper2_Behaviour_BTM_Cover::State GetPendingState() const { return m_ePendingState; }
    Axon_Behaviour *GetChildForState(Sniper2_Behaviour_BTM_Cover::State eState);
    void RequestState(Sniper2_Behaviour_BTM_Cover::State eState);
    void OnStateFinished(bool bInError);
    static const char *s_aszStateStrings[7];
    Axon_Project_Brain &GetProjectBrain();
private:
    /* 0x0040 */ Sniper2_Behaviour_BTM_Cover::State m_eState;
    /* 0x0044 */ Sniper2_Behaviour_BTM_Cover::State m_ePendingState;
    /* 0x0048 */ Asura_GuidAndUserData m_xCurrentCoverpoint;
    static const unsigned int uCURRENT_CHUNK_VERSION = 0;
};
