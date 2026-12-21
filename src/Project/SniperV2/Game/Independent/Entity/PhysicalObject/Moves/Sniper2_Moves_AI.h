#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Entity/PhysicalObject/Moves/Asura_Move_AnimTemplateAnim.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"

class Asura_Blueprint;
class Asura_Move;
class Asura_PrimeSearch;
class Asura_Vector_3;
class Sniper2_ClientEntity_Actor;

// pdbx: 0x24AB5, 128 bytes, vtable 0x019E4508
class Sniper2_Move_MoveWithTargetPosAndOri : public Sniper2_Move {
public:
    Sniper2_Move_MoveWithTargetPosAndOri(Asura_Movement_System &xParentSystem);
    Sniper2_Move_MoveWithTargetPosAndOri(Asura_Movement_System &xParentSystem, unsigned int uMoveID);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual bool GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const;
    virtual const char *GetName() const;
    // match: 0x01437F10
    static unsigned int GetStaticHash() { return 0x12FDFE6Du; }
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AB6, 128 bytes, vtable 0x019E4730
class Sniper2_Move_AICover : public Sniper2_Move_MoveWithTargetPosAndOri {
public:
    typedef Sniper2_Move_MoveWithTargetPosAndOri PARENT;
    Sniper2_Move_AICover(Asura_Movement_System &xParentSystem, unsigned int uMoveID);
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
};

// pdbx: 0x24AB7, 128 bytes, vtable 0x019E47E8
class Sniper2_Move_AICover_Enter : public Sniper2_Move_AICover {
public:
    typedef Sniper2_Move_AICover PARENT;
    Sniper2_Move_AICover_Enter(Asura_Movement_System &xParentSystem);
    virtual const char *GetName() const;
    // match: 0x01437F50
    static unsigned int GetStaticHash() { return 0x2DE0DBD6u; }
};

// pdbx: 0x24AB8, 128 bytes, vtable 0x019E48A8
class Sniper2_Move_AICover_EnterHigh : public Sniper2_Move_AICover {
public:
    typedef Sniper2_Move_AICover PARENT;
    Sniper2_Move_AICover_EnterHigh(Asura_Movement_System &xParentSystem);
    virtual const char *GetName() const;
    // match: 0x01437F90
    static unsigned int GetStaticHash() { return 0x57F3DE78u; }
};

// pdbx: 0x24AB9, 128 bytes, vtable 0x019E4970
class Sniper2_Move_AICover_In : public Sniper2_Move {
public:
    typedef Sniper2_Move PARENT;
    Sniper2_Move_AICover_In(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual const char *GetName() const;
    // match: 0x01437FD0
    static unsigned int GetStaticHash() { return 0x7DA488E7u; }
};

// pdbx: 0x24ABA, 128 bytes, vtable 0x019E4A28
class Sniper2_Move_AICover_InHigh : public Sniper2_Move {
public:
    typedef Sniper2_Move PARENT;
    Sniper2_Move_AICover_InHigh(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual const char *GetName() const;
    // match: 0x01438010
    static unsigned int GetStaticHash() { return 0x95089B09u; }
};

// pdbx: 0x24ABB, 128 bytes, vtable 0x019E4AE8
class Sniper2_Move_AICover_Return : public Sniper2_Move_AICover {
public:
    typedef Sniper2_Move_AICover PARENT;
    Sniper2_Move_AICover_Return(Asura_Movement_System &xParentSystem);
    virtual const char *GetName() const;
    // match: 0x01438050
    static unsigned int GetStaticHash() { return 0xA3EB07F2u; }
};

// pdbx: 0x24ABC, 128 bytes, vtable 0x019E4BA8
class Sniper2_Move_AICover_ReturnHigh : public Sniper2_Move_AICover {
public:
    typedef Sniper2_Move_AICover PARENT;
    Sniper2_Move_AICover_ReturnHigh(Asura_Movement_System &xParentSystem);
    virtual const char *GetName() const;
    // match: 0x01438090
    static unsigned int GetStaticHash() { return 0x26929C94u; }
};

// pdbx: 0x15D22, 20 bytes
class Sniper2_Msg_MoveStart_VehiclePassengerIdle : public Asura_Msg_Move {
public:
    void SetAnimHash(const unsigned int uAnimHash);
    unsigned int GetAnimHashID() const;
    unsigned int GetVehicleGuid() const;
    void SetVehicleGuid(unsigned int uGuid);
    bool GetIsTrooperPassenger() const;
    void SetIsTrooperPassenger(bool bVal);
protected:
    /* 0x0008 */ unsigned int m_uAnimHash;
    /* 0x000C */ unsigned int m_uVehicleGuid;
    /* 0x0010 */ bool m_bIsTrooperPassenger;
public:
    typedef Asura_Msg_Move PARENT;
};

// pdbx: 0x24ABE, 136 bytes, vtable 0x019E4C70
class Sniper2_Move_VehiclePassengerIdle : public Sniper2_Move {
public:
    Sniper2_Move_VehiclePassengerIdle(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual void Abort();
    virtual Asura_Move *Update();
    virtual void UpdateStates(const float fTimeStep);
    void UpdateDriverStates();
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual bool StartAnimation();
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
private:
    /* 0x0080 */ unsigned int m_uSteerControllerHash;
    /* 0x0084 */ bool m_bStartTimerAdjusted;
public:
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AC0, 132 bytes, vtable 0x019E4D38
class Sniper2_Move_VehiclePassengerDismount : public Sniper2_Move {
public:
    Sniper2_Move_VehiclePassengerDismount(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual bool ShouldStart() const;
    virtual void Abort();
    virtual Asura_Move *Update();
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
private:
    /* 0x0080 */ bool m_bShouldDrawWeapon;
public:
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AC1, 128 bytes, vtable 0x019E4E08
class Sniper2_Move_VehiclePassengerDismountStand : public Sniper2_Move {
public:
    Sniper2_Move_VehiclePassengerDismountStand(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool ShouldStart() const;
    virtual Asura_Move *Update();
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AC2, 128 bytes, vtable 0x019E4ED8
class Sniper2_Move_VehiclePassengerDismountLand : public Sniper2_Move {
public:
    Sniper2_Move_VehiclePassengerDismountLand(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual Asura_Move *Update();
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AC3, 128 bytes, vtable 0x019E4FA8
class Sniper2_Move_VehiclePassengerDismountLandSide : public Sniper2_Move {
public:
    Sniper2_Move_VehiclePassengerDismountLandSide(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual Asura_Move *Update();
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AC5, 140 bytes, vtable 0x019E5080
class Sniper2_Move_VehiclePassengerDismountWalk : public Sniper2_Move {
public:
    Sniper2_Move_VehiclePassengerDismountWalk(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual Asura_Move *Update();
    virtual bool HasFinished() const;
    virtual bool ShouldStart() const;
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
private:
    /* 0x0080 */ Asura_Vector_3 m_xDestination;
public:
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AC6, 128 bytes, vtable 0x019E5158
class Sniper2_Move_VehiclePassengerDismountJump : public Sniper2_Move {
public:
    Sniper2_Move_VehiclePassengerDismountJump(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool ShouldStart() const;
    virtual Asura_Move *Update();
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AC7, 128 bytes, vtable 0x019E5228
class Sniper2_Move_VehiclePassengerDismountJumpSide : public Sniper2_Move {
public:
    Sniper2_Move_VehiclePassengerDismountJumpSide(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool ShouldStart() const;
    virtual Asura_Move *Update();
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AC8, 128 bytes, vtable 0x019E5300
class Sniper2_Move_TankCommanderIdle : public Sniper2_Move {
public:
    Sniper2_Move_TankCommanderIdle(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AC9, 128 bytes, vtable 0x019E53C8
class Sniper2_Move_TankCommanderEmerge : public Sniper2_Move {
public:
    Sniper2_Move_TankCommanderEmerge(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual bool ShouldStart() const;
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24ACA, 128 bytes, vtable 0x019E5490
class Sniper2_Move_TankCommanderEmergedIdle : public Sniper2_Move {
public:
    Sniper2_Move_TankCommanderEmergedIdle(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24ACB, 128 bytes, vtable 0x019E5560
class Sniper2_Move_TankCommanderUnemerge : public Sniper2_Move {
public:
    Sniper2_Move_TankCommanderUnemerge(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual bool ShouldStart() const;
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x15DFF, 64 bytes
class Sniper2_Msg_MoveStart_AITurn : public Sniper2_Msg_MoveStart {
public:
    float GetTurnAngle() const;
    void SetTurnAngle(float fAngle);
protected:
    /* 0x003C */ float m_fTurnAngle;
public:
    typedef Sniper2_Msg_MoveStart PARENT;
};

// pdbx: 0x24ACC, 128 bytes, vtable 0x019E5628
class Sniper2_Move_AITurn : public Sniper2_Move {
public:
    Sniper2_Move_AITurn(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24ACD, 128 bytes, vtable 0x019E5750
class Sniper2_Move_VehicleDeath : public Sniper2_Move {
public:
    Sniper2_Move_VehicleDeath(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual void Abort();
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24ACF, 132 bytes, vtable 0x019E5810
class Sniper2_Move_VehicleDeathIdle : public Sniper2_Move {
public:
    Sniper2_Move_VehicleDeathIdle(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    void SetDeathIdleAnim(unsigned int uAnimHash);
private:
    /* 0x0080 */ unsigned int m_uDeathIdleAnim;
public:
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AD0, 128 bytes, vtable 0x019E58D0
class Sniper2_Move_VehicleDeathIdleFromCheckPoint : public Sniper2_Move {
public:
    Sniper2_Move_VehicleDeathIdleFromCheckPoint(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool IsOrphanedAnimHandledExternally() const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AD1, 128 bytes, vtable 0x019E59A0
class Sniper2_Move_VehicleDeathSpecial : public Sniper2_Move {
public:
    Sniper2_Move_VehicleDeathSpecial(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AD2, 128 bytes, vtable 0x019E5A68
class Sniper2_Move_ShotReaction : public Sniper2_Move {
public:
    Sniper2_Move_ShotReaction(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual const char *GetName() const;
    // match: 0x014380D0
    static unsigned int GetStaticHash() { return 0x38BC94B5u; }
    static void ShutdownPrimeSearch();
protected:
    Asura_Blueprint *GetBlueprint() const;
    unsigned int GetAnimation() const;
private:
    static Asura_PrimeSearch *s_pxRandomiser;
public:
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AD3, 128 bytes, vtable 0x019E5B38
class Sniper2_Move_LookAround : public Sniper2_Move {
public:
    Sniper2_Move_LookAround(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual const char *GetName() const;
    // match: 0x01438110
    static unsigned int GetStaticHash() { return 0x5E3C8F3Eu; }
    static void ShutdownPrimeSearch();
protected:
    Asura_Blueprint *GetBlueprint() const;
    unsigned int GetAnimation() const;
private:
    static Asura_PrimeSearch *s_pxRandomiser;
public:
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AD5, 140 bytes, vtable 0x019E5BF0
class Sniper2_Move_GrenadeReaction : public Sniper2_Move {
public:
    Sniper2_Move_GrenadeReaction(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool CanBeAborted(const Asura_Msg_Move *pxStartMsg) const;
    virtual bool GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const;
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    static void ShutdownPrimeSearch();
protected:
    Asura_Blueprint *GetBlueprint() const;
    unsigned int GetStationaryAnimation() const;
    unsigned int GetMovingAnimation(const Asura_Vector_3 &xDirection) const;
    /* 0x0080 */ Asura_Vector_3 m_xDirection;
private:
    static Asura_PrimeSearch *s_pxRandomiser;
public:
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AD6, 128 bytes, vtable 0x019E5CB0
class Sniper2_Move_ReturnToPassive : public Sniper2_Move {
public:
    Sniper2_Move_ReturnToPassive(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual const char *GetName() const;
    // match: 0x01438150
    static unsigned int GetStaticHash() { return 0xC75D0E4Au; }
    static void ShutdownPrimeSearch();
protected:
    Asura_Blueprint *GetBlueprint() const;
    unsigned int GetAnimation() const;
private:
    static Asura_PrimeSearch *s_pxRandomiser;
public:
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AD7, 128 bytes, vtable 0x019E5D70
class Sniper2_Move_PointForward : public Sniper2_Move {
public:
    Sniper2_Move_PointForward(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual const char *GetName() const;
    // match: 0x01438190
    static unsigned int GetStaticHash() { return 0x1DF654C7u; }
protected:
    Asura_Blueprint *GetBlueprint() const;
    unsigned int GetAnimation() const;
public:
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24AD8, 480 bytes, vtable 0x019E0278
class Sniper2_Move_AnimTemplateAnim : public Asura_Move_AnimTemplateAnim<Sniper2_Move> {
public:
    Sniper2_Move_AnimTemplateAnim(Asura_Movement_System &xParentSystem);
    static unsigned int GetStaticHash();
protected:
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual const char *GetName() const;
public:
    typedef Asura_Move_AnimTemplateAnim<Sniper2_Move> PARENT;
};

// guess: Sniper2_Message_GrenadeReaction: read by 2 modules; narrowest common header (11 readers)
// pdbx: 0x239AB, 72 bytes
class Sniper2_Message_GrenadeReaction : public Sniper2_Msg_MoveStart {
public:
    Sniper2_Message_GrenadeReaction();
    /* 0x003C */ Asura_Vector_3 m_xDirection;
};

// guess: Sniper2_Message_VehicleDeathIdleFromCheckpoint: read by 4 modules; narrowest common header (11 readers)
// pdbx: 0x15E99, 64 bytes
class Sniper2_Message_VehicleDeathIdleFromCheckpoint : public Sniper2_Msg_MoveStart {
public:
    /* 0x003C */ unsigned int m_uDeathIdleAnimHashID;
};





















// match: 0x01469160
inline void Sniper2_Msg_MoveStart_AITurn::SetTurnAngle(float fAngle) { m_fTurnAngle = fAngle; }























// match: 0x014691B0
inline unsigned int Sniper2_Move_AITurn::GetStaticHash() { return 0xA1CC7B7; }
// match: 0x014917F0
inline unsigned int Sniper2_Move_GrenadeReaction::GetStaticHash() { return 0x676FEA5; }
