#pragma once

#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Base.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"

class Asura_Chunk_Stream;
class Asura_Matrix_3x3;
class Asura_Vector_2;
class Asura_Vector_3;
class Axon_Brain;
class Axon_Project_Brain;
class Sniper2_ServerEntity_Actor;

// pdbx: 0x17315, 88 bytes, vtable 0x019CC4C0
class Sniper2_Behaviour_BTA_FireWeapon : public Axon_Behaviour_BTA_Base {
public:
    enum WeaponUpdateState {
        UPDATE_STATE_UNSET = 0,
        UPDATE_STATE_IDLE = 1,
        UPDATE_STATE_RELOADING = 2,
        UPDATE_STATE_FIRING = 3,
        UPDATE_STATE_MAX_STATES = 4,
    };
    typedef Axon_Behaviour_BTA_Base PARENT;
    Sniper2_Behaviour_BTA_FireWeapon(Axon_Brain &xBrain);
    virtual bool IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void PerFrameUpdate(const float fTimeslice);
    virtual bool Activate();
    virtual void Deactivate();
    virtual bool CanTerminate() const;
    virtual void RenderDebugInfo(Asura_Vector_2 &xTextPos);
    virtual void RenderDebugGunAimLine(); // vtable +0x74
    void SetTarget(const unsigned int uTargetGuid);
    bool CanFire() const;
private:
    void SwitchToState(Sniper2_Behaviour_BTA_FireWeapon::WeaponUpdateState eNextState);
    void DoFireing(const float fTimeslice);
    bool IsWeaponIdle() const;
    bool CheckFire() const;
    void Shoot();
    bool NeedToReload() const;
    bool ShouldExitOnReload() const;
    bool IsFriendlyInFieldOfFire() const;
    unsigned int GetAmmoCount() const;
    float GetWeaponsMaxRange() const;
    bool GetWeaponMuzzlePositionAndOrientation(Asura_Vector_3 *xPosition, Asura_Matrix_3x3 *xOrientation) const;
    Axon_Project_Brain &GetProjectBrain() const;
    /* 0x003C */ unsigned int m_uTargetGuid;
    /* 0x0040 */ bool m_bWeaponFiring;
    /* 0x0041 */ bool m_bExitOnReload;
    /* 0x0044 */ float m_fShotDelayTimer;
    /* 0x0048 */ bool m_bHasPlayedGlintEffect;
    /* 0x0049 */ bool m_bEndUseRequested;
    /* 0x004A */ bool m_bWasAimingOnEntry;
    /* 0x004C */ Sniper2_Behaviour_BTA_FireWeapon::WeaponUpdateState m_eUpdateState;
    /* 0x0050 */ float m_fWeaponIdleTime;
    /* 0x0054 */ Sniper2_ServerEntity_Actor *m_pxActorTarget;
    static const unsigned int uCURRENT_CHUNK_VERSION = 2;
};

























// match: 0x01488820
inline Axon_Project_Brain &Sniper2_Behaviour_BTA_FireWeapon::GetProjectBrain() const { return static_cast<Axon_Project_Brain &>(GetBrain()); }
