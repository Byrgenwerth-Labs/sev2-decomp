#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/Locations/OrientedNode/SniperPoint/Sniper2_ServerNode_SniperPoint.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Project_Brain;

// vtable: 0x019CB940
class Sniper2_Behaviour_BTA_AlertSniping : public Axon_Behaviour_BTA_Base {
public:
    enum eAlertSnipingState {
        ALERTSNIPINGSTATE_SNIPING = 0,
        ALERTSNIPINGSTATE_MOVING_TO_LINKED_SNIPERPOINT = 1,
        ALERTSNIPINGSTATE_NUM_STATES = 2,
    };
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_AlertSniping(Axon_Project_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
    virtual void Update(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    // match: 0x01482440
    Axon_Project_Brain &GetProjectBrain() const { return static_cast<Axon_Project_Brain &>(GetBrain()); }
    bool IsCurrentSniperPointOk();
    bool GetInitialSnipingSectorAndPostureFromActor();
    void ResetChangeLookDirectionTimer();
    bool GetTargetPosition(Asura_Vector_3 &xTargetPosition, const unsigned int uTargetGuid) const;
    void UpdateTargetKnowledge();
    void AdjustPostureForAngleToTarget(const unsigned int uTargetGuid, SNIPER_FOV_SECTOR_POSTURE eCurrentPosture);
    void UpdateAimAtTarget(const float fTimeslice);
    void UpdateShootAtTarget(const float fTimeslice);
    void UpdateShouldRelocateCheck();
    void UpdateMovingToLinkedSniperPoint();
    // match: 0x01482490
    Sniper2_Behaviour_BTA_AlertSniping::eAlertSnipingState GetAlertSnipingState() const { return m_eAlertSnipingState; }
    // match: 0x014824D0
    void SetAlertSnipingState(Sniper2_Behaviour_BTA_AlertSniping::eAlertSnipingState eState) { m_eAlertSnipingState = eState; }
    void SwitchToState(Sniper2_Behaviour_BTA_AlertSniping::eAlertSnipingState eNextState);
    /* 0x003C */ Sniper2_Behaviour_BTA_AlertSniping::eAlertSnipingState m_eAlertSnipingState;
    /* 0x0040 */ SNIPER_FOV_SECTOR m_eCurrentFOVSector;
    /* 0x0044 */ SNIPER_FOV_SECTOR m_eDesiredFOVSector;
    /* 0x0048 */ SNIPER_FOV_SECTOR_POSTURE m_eCurrentPosture;
    /* 0x004C */ SNIPER_FOV_SECTOR_POSTURE m_eDesiredPosture;
    /* 0x0050 */ unsigned int m_uLinkedSniperPointToMoveTo;
    /* 0x0054 */ unsigned int m_uGuidToTarget;
    /* 0x0058 */ float m_fTimeToShootAtLastSeenTarget;
    /* 0x005C */ Sniper2_ServerNode_SniperPoint *m_pxCurrentSniperPoint;
    /* 0x0060 */ float m_fChangeLookDirectionTimer;
    /* 0x0064 */ float m_fAdjustPostureTimer;
    /* 0x0068 */ float m_fMinTimeToStayAtThisSniperPoint;
    /* 0x006C */ Asura_Vector_3 m_xDesiredLookDirection;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
