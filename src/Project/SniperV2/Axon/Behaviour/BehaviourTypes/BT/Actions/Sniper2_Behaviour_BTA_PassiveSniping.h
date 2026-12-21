#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"
#include "Entity/Locations/OrientedNode/SniperPoint/Sniper2_ServerNode_SniperPoint.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
#include "Core/BrainTypes/Axon_Project_Brain.h"

// vtable: 0x019CCC58
class Sniper2_Behaviour_BTA_PassiveSniping : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_PassiveSniping(Axon_Project_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
private:
    Axon_Project_Brain &GetProjectBrain() const;
    bool IsCurrentSniperPointOk();
    bool GetInitialSnipingSectorAndPostureFromActor();
    void ResetChangeLookDirectionTimer();
    void UpdateLookForTarget(const float fTimeslice);
    /* 0x003C */ SNIPER_FOV_SECTOR m_eCurrentFOVSector;
    /* 0x0040 */ SNIPER_FOV_SECTOR m_eDesiredFOVSector;
    /* 0x0044 */ SNIPER_FOV_SECTOR_POSTURE m_eCurrentPosture;
    /* 0x0048 */ SNIPER_FOV_SECTOR_POSTURE m_eDesiredPosture;
    /* 0x004C */ unsigned int m_uCurrentSniperPoint;
    /* 0x0050 */ Sniper2_ServerNode_SniperPoint *m_pxCurrentSniperPoint;
    /* 0x0054 */ float m_fChangeLookDirectionTimer;
    /* 0x0058 */ Asura_Vector_3 m_xDesiredLookDirection;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
























// match: 0x0148CE60
inline Axon_Project_Brain &Sniper2_Behaviour_BTA_PassiveSniping::GetProjectBrain() const { return static_cast<Axon_Project_Brain &>(GetBrain()); }
