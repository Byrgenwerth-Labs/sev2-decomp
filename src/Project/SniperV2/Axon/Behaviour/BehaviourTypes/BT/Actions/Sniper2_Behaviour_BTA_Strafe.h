#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Brain;
class Axon_Project_Brain;

// guess: Sniper2_Behaviour_BTA_Strafe: out-of-line functions in Sniper2_Behaviour_BTA_Strafe.cpp (11)
// pdbx: 0x24E0A, 88 bytes, vtable 0x019CE3B0
class Sniper2_Behaviour_BTA_Strafe : public Axon_Behaviour_BTA_Base {
public:
    enum StrafeDirection {
        SNIPER2_STRAFE_LEFT = 0,
        SNIPER2_STRAFE_RIGHT = 1,
        SNIPER2_STRAFE_BACK = 2,
    };
    enum StrafePathfindingStatus {
        SNIPER2_STRAFE_IDLE = 0,
        SNIPER2_STRAFE_WORKING = 1,
        SNIPER2_STRAFE_TRAVERSING = 2,
    };
    enum StrafePositionScore {
        SNIPER2_STRAFE_POSITION_VALID = 0,
        SNIPER2_STRAFE_POSITION_LOSFAILED = 1,
        SNIPER2_STRAFE_POSITION_LOFFAILED = 2,
    };
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_Strafe(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool Activate();
    virtual void Deactivate();
protected:
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    bool CalculateStrafeToPosition(Sniper2_Behaviour_BTA_Strafe::StrafeDirection eDirection, Asura_Vector_3 &xTargetPosition);
public:
protected:
    Sniper2_Behaviour_BTA_Strafe::StrafePositionScore ScoreTargetPosition(const Asura_Vector_3 &xTestPosition);
    /* 0x003C */ Asura_Vector_3 m_xTargetPosition;
    /* 0x0048 */ Asura_Vector_3 m_xStrafeToPosition;
    /* 0x0054 */ Sniper2_Behaviour_BTA_Strafe::StrafePathfindingStatus m_ePathfindingStatus;
private:
    Axon_Project_Brain &GetProjectBrain();
    static const unsigned int uCURRENT_CHUNK_VERSION;
};
