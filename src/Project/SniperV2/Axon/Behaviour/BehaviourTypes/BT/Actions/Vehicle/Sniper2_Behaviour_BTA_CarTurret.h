#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"

class Asura_Chunk_Stream;
class Asura_Message;
class Asura_Vector_2;
class Sniper2_Brain_Vehicle;
class Sniper2_ServerVehicle_ArmouredCar;





































// vtable: 0x019CF150
class Sniper2_Behaviour_BTA_CarTurret : public Axon_Behaviour_BTA_Base {
public:
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_CarTurret(Sniper2_Brain_Vehicle &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual void Update(const float fTimeslice);
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
protected:
    virtual bool Activate();
    void UpdateMarkerPointsData();
    bool IsTurretPointingAtTarget();
    bool CalculateAimPoint();
    void AimAtTarget();
    void ReturnTurretToCentre();
    bool IsTankGunPointingAtTarget();
    void FireShot();
    void CheckForTargetChange();
    // match: 0x0149F970
    // Sniper2_Behaviour_BTA_CarTurret::GetVehicleBrain
    Sniper2_Brain_Vehicle &GetVehicleBrain() { return m_xVehicleBrain; }
private:
    /* 0x003C */ Sniper2_Brain_Vehicle &m_xVehicleBrain;
    /* 0x0040 */ Sniper2_ServerVehicle_ArmouredCar *m_pxCar;
    /* 0x0044 */ Asura_Vector_3 m_xTankGunPos;
    /* 0x0050 */ Asura_Vector_3 m_xTankGunForward;
    /* 0x005C */ Asura_Vector_3 m_xTankGunUp;
    /* 0x0068 */ Asura_Vector_3 m_xTurretPivotPos;
    /* 0x0074 */ Asura_Vector_3 m_xTurretPivotForward;
    /* 0x0080 */ Asura_Vector_3 m_xTurretPivotLeft;
    /* 0x008C */ Asura_Vector_3 m_xAimFor;
    /* 0x0098 */ float m_fTime;
    /* 0x009C */ bool m_bOnlyFireOnMessage;
    /* 0x009D */ bool m_bShouldAim;
    /* 0x009E */ bool m_bEventFired;
    /* 0x009F */ bool m_bMGFiring;
    /* 0x00A0 */ float m_fMGFiringTimer;
    static const unsigned int uCURRENT_CHUNK_VERSION = 3;
};
