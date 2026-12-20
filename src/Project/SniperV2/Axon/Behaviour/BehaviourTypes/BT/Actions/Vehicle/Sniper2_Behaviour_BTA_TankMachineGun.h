#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Vector_2;
class Sniper2_Brain_Vehicle;
class Sniper2_ServerVehicle_Tank;

// vtable: 0x019CF2A0
class Sniper2_Behaviour_BTA_TankMachineGun : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_TankMachineGun(Sniper2_Brain_Vehicle &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void Update(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    void UpdateMarkerPointsData();
    bool MGIsPointingAtTarget();
    bool CalculateAimPoint();
    void ShootMG();
    bool IsThreatInFrontOfTank();






































    // match: 0x014A1710
    Sniper2_Brain_Vehicle &GetVehicleBrain() { return m_xVehicleBrain; }
private:
    /* 0x003C */ Sniper2_Brain_Vehicle &m_xVehicleBrain;
    /* 0x0040 */ Sniper2_ServerVehicle_Tank *m_pxTank;
    /* 0x0044 */ Asura_Vector_3 m_xMGGunPos;
    /* 0x0050 */ Asura_Vector_3 m_xMGGunForward;
    /* 0x005C */ Asura_Vector_3 m_xMGGunUp;
    /* 0x0068 */ Asura_Vector_3 m_xMGGunLeft;
    /* 0x0074 */ Asura_Vector_3 m_xMGPivotPos;
    /* 0x0080 */ Asura_Vector_3 m_xMGPivotForward;
    /* 0x008C */ Asura_Vector_3 m_xMGPivotLeft;
    /* 0x0098 */ Asura_Vector_3 m_xAimFor;
    /* 0x00A4 */ bool m_bFiring;
    /* 0x00A8 */ float m_fFiringTimer;
    static const unsigned int uCURRENT_CHUNK_VERSION = 1;
};
