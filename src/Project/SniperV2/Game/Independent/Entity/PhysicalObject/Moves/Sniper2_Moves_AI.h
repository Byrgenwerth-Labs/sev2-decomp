#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Entity/PhysicalObject/Moves/Asura_Move_AnimTemplateAnim.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves.h"
#include "Core/Asura_PrimeSearch.h"
class Asura_Blueprint;
class Asura_Move;
class Asura_PrimeSearch;
class Asura_Vector_3;
class Sniper2_ClientEntity_Actor;




















// vtable: 0x019E4508

class Sniper2_Move_MoveWithTargetPosAndOri : public Sniper2_Move {

public:
    Sniper2_Move_MoveWithTargetPosAndOri(Asura_Movement_System &xParentSystem);
    Sniper2_Move_MoveWithTargetPosAndOri(Asura_Movement_System &xParentSystem, unsigned int uMoveID);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    // match: 0x015AC830

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    virtual bool GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const;
    // match: 0x015AC870

    virtual const char *GetName() const { return "Sniper2_GenericMove_With_Pos_And_Ori"; }
    // match: 0x01437F10

    static unsigned int GetStaticHash() { return 0x12FDFE6Du; }
    typedef Sniper2_Move PARENT;
};

// vtable: 0x019E4730

class Sniper2_Move_AICover : public Sniper2_Move_MoveWithTargetPosAndOri {

    typedef Sniper2_Move_MoveWithTargetPosAndOri PARENT;
public:
    Sniper2_Move_AICover(Asura_Movement_System &xParentSystem, unsigned int uMoveID);
    // match: 0x015ADAD0

    virtual const char *GetName() const { return "Sniper2_Move_AICover"; }
    static unsigned int GetStaticHash();
};

// vtable: 0x019E47E8

class Sniper2_Move_AICover_Enter : public Sniper2_Move_AICover {
    typedef Sniper2_Move_AICover PARENT;
public:
    Sniper2_Move_AICover_Enter(Asura_Movement_System &xParentSystem);
    // match: 0x015ADC40

    virtual const char *GetName() const { return "Sniper2_Move_AICover_Enter"; }
    // match: 0x01437F50

    static unsigned int GetStaticHash() { return 0x2DE0DBD6u; }
};
// vtable: 0x019E48A8
class Sniper2_Move_AICover_EnterHigh : public Sniper2_Move_AICover {
    typedef Sniper2_Move_AICover PARENT;
public:
    Sniper2_Move_AICover_EnterHigh(Asura_Movement_System &xParentSystem);
    // match: 0x015ADDB0

    virtual const char *GetName() const { return "Sniper2_Move_AICover_EnterHigh"; }
    // match: 0x01437F90

    static unsigned int GetStaticHash() { return 0x57F3DE78u; }
};

// vtable: 0x019E4970

class Sniper2_Move_AICover_In : public Sniper2_Move {
    typedef Sniper2_Move PARENT;
public:
    Sniper2_Move_AICover_In(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015ADF20

    virtual const char *GetName() const { return "Sniper2_Move_AICover_In"; }
    // match: 0x01437FD0

    static unsigned int GetStaticHash() { return 0x7DA488E7u; }
};

// vtable: 0x019E4A28

class Sniper2_Move_AICover_InHigh : public Sniper2_Move {
    typedef Sniper2_Move PARENT;
public:
    Sniper2_Move_AICover_InHigh(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015AE1F0

    virtual const char *GetName() const { return "Sniper2_Move_AICover_InHigh"; }
    // match: 0x01438010

    static unsigned int GetStaticHash() { return 0x95089B09u; }
};
// vtable: 0x019E4AE8
class Sniper2_Move_AICover_Return : public Sniper2_Move_AICover {
    typedef Sniper2_Move_AICover PARENT;
public:
    Sniper2_Move_AICover_Return(Asura_Movement_System &xParentSystem);
    // match: 0x015AE4C0

    virtual const char *GetName() const { return "Sniper2_Move_AICover_Return"; }
    // match: 0x01438050

    static unsigned int GetStaticHash() { return 0xA3EB07F2u; }
};
// vtable: 0x019E4BA8
class Sniper2_Move_AICover_ReturnHigh : public Sniper2_Move_AICover {
    typedef Sniper2_Move_AICover PARENT;
public:
    Sniper2_Move_AICover_ReturnHigh(Asura_Movement_System &xParentSystem);
    // match: 0x015AE630

    virtual const char *GetName() const { return "Sniper2_Move_AICover_ReturnHigh"; }
    // match: 0x01438090

    static unsigned int GetStaticHash() { return 0x26929C94u; }
};
class Sniper2_Msg_MoveStart_VehiclePassengerIdle : public Asura_Msg_Move {
public:
    // match: 0x015DF370

    void SetAnimHash(const unsigned int uAnimHash) { m_uAnimHash = uAnimHash; }
    // match: 0x015AEC50

    unsigned int GetAnimHashID() const { return m_uAnimHash; }
    // match: 0x01553CA0

    unsigned int GetVehicleGuid() const { return m_uVehicleGuid; }
    // match: 0x015DF3C0

    void SetVehicleGuid(unsigned int uGuid) { m_uVehicleGuid = uGuid; }
    bool GetIsTrooperPassenger() const;
    // match: 0x015DF410

    void SetIsTrooperPassenger(bool bVal) { m_bIsTrooperPassenger = bVal; }
protected:
    /* 0x0008 */ unsigned int m_uAnimHash;
    /* 0x000C */ unsigned int m_uVehicleGuid;
    /* 0x0010 */ bool m_bIsTrooperPassenger;
    typedef Asura_Msg_Move PARENT;
};

// vtable: 0x019E4C70
class Sniper2_Move_VehiclePassengerIdle : public Sniper2_Move {
public:
    Sniper2_Move_VehiclePassengerIdle(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual void Abort();
    virtual Asura_Move *Update();
    virtual void UpdateStates(const float fTimeStep);
    void UpdateDriverStates();
    // match: 0x015AE7F0

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    virtual bool StartAnimation();
    // match: 0x015AE830

    virtual const char *GetName() const { return "Sniper2_Move_VehiclePassengerIdle"; }
    // match: 0x01553CE0

    static unsigned int GetStaticHash() { return 0xF12BF754u; }
private:
    /* 0x0080 */ unsigned int m_uSteerControllerHash;
    /* 0x0084 */ bool m_bStartTimerAdjusted;
    typedef Sniper2_Move PARENT;
};



// vtable: 0x019E4D38

class Sniper2_Move_VehiclePassengerDismount : public Sniper2_Move {

public:
    Sniper2_Move_VehiclePassengerDismount(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual bool ShouldStart() const;
    virtual void Abort();
    virtual Asura_Move *Update();
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    // match: 0x015AF810

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015AF850

    virtual const char *GetName() const { return "Sniper2_Move_VehiclePassengerDismount"; }
    // match: 0x0157E870

    static unsigned int GetStaticHash() { return 0xEA857CBu; }
private:
    /* 0x0080 */ bool m_bShouldDrawWeapon;
    typedef Sniper2_Move PARENT;
};


// vtable: 0x019E4E08

class Sniper2_Move_VehiclePassengerDismountStand : public Sniper2_Move {

public:
    Sniper2_Move_VehiclePassengerDismountStand(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool ShouldStart() const;
    virtual Asura_Move *Update();
    // match: 0x015B00C0

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B0100

    virtual const char *GetName() const { return "Sniper2_Move_VehiclePassengerDismountStand"; }
    // match: 0x015B0140

    static unsigned int GetStaticHash() { return 0xB0E892EBu; }
    typedef Sniper2_Move PARENT;
};



// vtable: 0x019E4ED8

class Sniper2_Move_VehiclePassengerDismountLand : public Sniper2_Move {

public:
    Sniper2_Move_VehiclePassengerDismountLand(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual Asura_Move *Update();
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;




















    // match: 0x015B0710

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B0750

    virtual const char *GetName() const { return "Sniper2_Move_VehiclePassengerDismountLand"; }
    // match: 0x0157E8B0

    static unsigned int GetStaticHash() { return 0x50040C36u; }
    typedef Sniper2_Move PARENT;
};



// vtable: 0x019E4FA8

class Sniper2_Move_VehiclePassengerDismountLandSide : public Sniper2_Move {

public:
    Sniper2_Move_VehiclePassengerDismountLandSide(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual Asura_Move *Update();
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    // match: 0x015B0F20

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B0F60

    virtual const char *GetName() const { return "Sniper2_Move_VehiclePassengerDismountLandSide"; }
    // match: 0x0157E8F0

    static unsigned int GetStaticHash() { return 0x5A4CDE8Du; }
    typedef Sniper2_Move PARENT;
};


// vtable: 0x019E5080

class Sniper2_Move_VehiclePassengerDismountWalk : public Sniper2_Move {

public:
    Sniper2_Move_VehiclePassengerDismountWalk(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual Asura_Move *Update();
    virtual bool HasFinished() const;
    virtual bool ShouldStart() const;
    // match: 0x015B14F0

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B1530

    virtual const char *GetName() const { return "Sniper2_Move_VehiclePassengerDismountWalk"; }
    // match: 0x015B1570

    static unsigned int GetStaticHash() { return 0x50090C14u; }
private:
    /* 0x0080 */ Asura_Vector_3 m_xDestination;
    typedef Sniper2_Move PARENT;
};


// vtable: 0x019E5158

class Sniper2_Move_VehiclePassengerDismountJump : public Sniper2_Move {

public:
    Sniper2_Move_VehiclePassengerDismountJump(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool ShouldStart() const;
    virtual Asura_Move *Update();
    // match: 0x015B1E00

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B1E40

    virtual const char *GetName() const { return "Sniper2_Move_VehiclePassengerDismountJump"; }
    // match: 0x015B1E80

    static unsigned int GetStaticHash() { return 0x50036E79u; }
    typedef Sniper2_Move PARENT;
};


// vtable: 0x019E5228

class Sniper2_Move_VehiclePassengerDismountJumpSide : public Sniper2_Move {

public:
    Sniper2_Move_VehiclePassengerDismountJumpSide(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool ShouldStart() const;
    virtual Asura_Move *Update();
    // match: 0x015B2540

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B2580

    virtual const char *GetName() const { return "Sniper2_Move_VehiclePassengerDismountJumpSide"; }
    // match: 0x015B25C0

    static unsigned int GetStaticHash() { return 0xAB7B6750u; }
    typedef Sniper2_Move PARENT;
};



// guess: Sniper2_Msg_MoveStart_TankCommanderIdle: its type record directly precedes the class below
// pdbx: 0x15DAC, 12 bytes
class Sniper2_Msg_MoveStart_TankCommanderIdle : public Asura_Msg_Move {
public:
    void SetAnimHash(const unsigned int);
    unsigned int GetAnimHashID() const;
protected:
    /* 0x0008 */ unsigned int m_uAnimHash;
    typedef Asura_Msg_Move PARENT;
};
// vtable: 0x019E5300

class Sniper2_Move_TankCommanderIdle : public Sniper2_Move {

public:
    Sniper2_Move_TankCommanderIdle(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();




    // match: 0x015B2D10

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B2D50

    virtual const char *GetName() const { return "Sniper2_Move_TankCommanderIdle"; }
    // match: 0x015B2D90

    static unsigned int GetStaticHash() { return 0xA457210u; }
    typedef Sniper2_Move PARENT;
};


// vtable: 0x019E53C8

class Sniper2_Move_TankCommanderEmerge : public Sniper2_Move {

public:
    Sniper2_Move_TankCommanderEmerge(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual bool ShouldStart() const;
    // match: 0x015B3130

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B3170

    virtual const char *GetName() const { return "Sniper2_Move_TankCommanderEmerge"; }
    // match: 0x015B31B0

    static unsigned int GetStaticHash() { return 0x8859AE2Fu; }
    typedef Sniper2_Move PARENT;
};


// vtable: 0x019E5490

class Sniper2_Move_TankCommanderEmergedIdle : public Sniper2_Move {

public:
    Sniper2_Move_TankCommanderEmergedIdle(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    // match: 0x015B3700

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B3740

    virtual const char *GetName() const { return "Sniper2_Move_TankCommanderEmergedIdle"; }
    // match: 0x015B3780

    static unsigned int GetStaticHash() { return 0x8694569u; }
    typedef Sniper2_Move PARENT;
};


// vtable: 0x019E5560

class Sniper2_Move_TankCommanderUnemerge : public Sniper2_Move {

public:
    Sniper2_Move_TankCommanderUnemerge(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual bool ShouldStart() const;
    // match: 0x015B3B20

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B3B60

    virtual const char *GetName() const { return "Sniper2_Move_TankCommanderUnemerge"; }
    // match: 0x015B3BA0

    static unsigned int GetStaticHash() { return 0x8B58C708u; }
    typedef Sniper2_Move PARENT;
};

class Sniper2_Msg_MoveStart_AITurn : public Sniper2_Msg_MoveStart {

public:
    // match: 0x015B4A90

    float GetTurnAngle() const { return m_fTurnAngle; }
    // match: 0x01469160

    void SetTurnAngle(float fAngle) { m_fTurnAngle = fAngle; }
protected:
    /* 0x003C */ float m_fTurnAngle;
    typedef Sniper2_Msg_MoveStart PARENT;
};



// vtable: 0x019E5628

class Sniper2_Move_AITurn : public Sniper2_Move {

public:
    Sniper2_Move_AITurn(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();

    // match: 0x015B40E0

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    // match: 0x015B4120

    virtual const char *GetName() const { return "Sniper2_Move_AITurn"; }
    // match: 0x014691B0

    static unsigned int GetStaticHash() { return 0xA1CC7B7u; }
    typedef Sniper2_Move PARENT;
};





















// vtable: 0x019E5750

class Sniper2_Move_VehicleDeath : public Sniper2_Move {

public:
    Sniper2_Move_VehicleDeath(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual void Abort();





    // match: 0x015B4C20

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B4C60

    virtual const char *GetName() const { return "Sniper2_Move_VehicleDeath"; }
    // match: 0x01562B30

    static unsigned int GetStaticHash() { return 0xE725185Au; }
    typedef Sniper2_Move PARENT;
};




// vtable: 0x019E5810

class Sniper2_Move_VehicleDeathIdle : public Sniper2_Move {

public:
    Sniper2_Move_VehicleDeathIdle(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015B5050

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B5090

    virtual const char *GetName() const { return "Sniper2_Move_VehicleDeathIdle"; }
    // match: 0x01562B70

    static unsigned int GetStaticHash() { return 0x23FE9B2Eu; }
    // match: 0x015B4EE0

    void SetDeathIdleAnim(unsigned int uAnimHash) { m_uDeathIdleAnim = uAnimHash; }
private:
    /* 0x0080 */ unsigned int m_uDeathIdleAnim;
    typedef Sniper2_Move PARENT;
};


// vtable: 0x019E58D0

class Sniper2_Move_VehicleDeathIdleFromCheckPoint : public Sniper2_Move {

public:
    Sniper2_Move_VehicleDeathIdleFromCheckPoint(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015B5360

    virtual bool IsOrphanedAnimHandledExternally() const { return true; }
    // match: 0x015B53A0

    virtual const char *GetName() const { return "Sniper2_Move_VehicleDeathIdleFromCheckPoint"; }
    // match: 0x01562BB0

    static unsigned int GetStaticHash() { return 0x2066D360u; }
    typedef Sniper2_Move PARENT;
};



// vtable: 0x019E59A0

class Sniper2_Move_VehicleDeathSpecial : public Sniper2_Move {

public:
    Sniper2_Move_VehicleDeathSpecial(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    // match: 0x015B5670

    virtual const char *GetName() const { return "Sniper2_Move_VehicleDeathSpecial"; }
    // match: 0x01562BF0

    static unsigned int GetStaticHash() { return 0xDEE2EF1Fu; }
    typedef Sniper2_Move PARENT;
};











// vtable: 0x019E5A68

class Sniper2_Move_ShotReaction : public Sniper2_Move {

public:
    Sniper2_Move_ShotReaction(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);

    // match: 0x015B5A70

    virtual const char *GetName() const { return "Sniper2_Move_ShotReaction"; }
    // match: 0x014380D0

    static unsigned int GetStaticHash() { return 0x38BC94B5u; }
    static void ShutdownPrimeSearch();
protected:
    Asura_Blueprint *GetBlueprint() const;
    unsigned int GetAnimation() const;
private:
    static Asura_PrimeSearch *s_pxRandomiser;
    typedef Sniper2_Move PARENT;
};






// vtable: 0x019E5B38

class Sniper2_Move_LookAround : public Sniper2_Move {

public:
    Sniper2_Move_LookAround(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015B6010

    virtual const char *GetName() const { return "Sniper2_Move_LookAround"; }
    // match: 0x01438110

    static unsigned int GetStaticHash() { return 0x5E3C8F3Eu; }
    static void ShutdownPrimeSearch();
protected:
    Asura_Blueprint *GetBlueprint() const;
    unsigned int GetAnimation() const;
private:
    static Asura_PrimeSearch *s_pxRandomiser;
    typedef Sniper2_Move PARENT;
};
















// vtable: 0x019E5BF0

class Sniper2_Move_GrenadeReaction : public Sniper2_Move {

public:
    Sniper2_Move_GrenadeReaction(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool CanBeAborted(const Asura_Msg_Move *) const;
    virtual bool GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const;
    // match: 0x015B65D0

    virtual const char *GetName() const { return "Sniper2_Move_GrenadeReaction"; }
    // match: 0x014917F0

    static unsigned int GetStaticHash() { return 0x676FEA5u; }
    static void ShutdownPrimeSearch();
protected:
    Asura_Blueprint *GetBlueprint() const;
    unsigned int GetStationaryAnimation() const;
    unsigned int GetMovingAnimation(const Asura_Vector_3 &xDirection) const;
    /* 0x0080 */ Asura_Vector_3 m_xDirection;
private:
    static Asura_PrimeSearch *s_pxRandomiser;
    typedef Sniper2_Move PARENT;
};






// vtable: 0x019E5CB0

class Sniper2_Move_ReturnToPassive : public Sniper2_Move {

public:
    Sniper2_Move_ReturnToPassive(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015B70C0

    virtual const char *GetName() const { return "Sniper2_Move_ReturnToPassive"; }
    // match: 0x01438150

    static unsigned int GetStaticHash() { return 0xC75D0E4Au; }
    static void ShutdownPrimeSearch();
protected:
    Asura_Blueprint *GetBlueprint() const;
    unsigned int GetAnimation() const;
private:
    static Asura_PrimeSearch *s_pxRandomiser;
    typedef Sniper2_Move PARENT;
};





// vtable: 0x019E5D70

class Sniper2_Move_PointForward : public Sniper2_Move {

public:
    Sniper2_Move_PointForward(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015B7660

    virtual const char *GetName() const { return "Sniper2_Move_PointForward"; }
    // match: 0x01438190

    static unsigned int GetStaticHash() { return 0x1DF654C7u; }
protected:
    Asura_Blueprint *GetBlueprint() const;
    unsigned int GetAnimation() const;
    typedef Sniper2_Move PARENT;
};


// vtable: 0x019E0278

class Sniper2_Move_AnimTemplateAnim : public Asura_Move_AnimTemplateAnim<Sniper2_Move> {
public:
    // match: 0x01568280
    Sniper2_Move_AnimTemplateAnim(Asura_Movement_System &xParentSystem) : PARENT(xParentSystem) {}
    static unsigned int GetStaticHash();
protected:
    // match: 0x01568370
    virtual bool Start(const Asura_Msg_Move *pxStartMsg)
    {
        Sniper2_ClientEntity_Actor &xActor = GetSniper2ParentSystem().GetActorOwner();
        xActor.SetAimDirectionUsage(Sniper2_ClientEntity_Actor::AIMDIRREQ_MOVE, Sniper2_ClientEntity_Actor::AIM_DIRECTION_RESET);

        return PARENT::Start(pxStartMsg);
    }
    // match: 0x01568480
    virtual const char *GetName() const { return "Sniper2_Move_AnimTemplateAnim"; }
public:
    typedef Asura_Move_AnimTemplateAnim<Sniper2_Move> PARENT;
};
// guess: Sniper2_Message_GrenadeReaction: read by 2 modules; narrowest common header (11 readers)
class Sniper2_Message_GrenadeReaction : public Sniper2_Msg_MoveStart {
public:
    Sniper2_Message_GrenadeReaction();
    /* 0x003C */ Asura_Vector_3 m_xDirection;
};

// guess: Sniper2_Message_VehicleDeathIdleFromCheckpoint: read by 4 modules; narrowest common header (11 readers)
class Sniper2_Message_VehicleDeathIdleFromCheckpoint : public Sniper2_Msg_MoveStart {
public:
    /* 0x003C */ unsigned int m_uDeathIdleAnimHashID;
};
