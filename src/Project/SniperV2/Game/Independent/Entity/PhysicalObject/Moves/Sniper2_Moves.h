#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Actor/Sniper2_Actor_MoveTestsHandler.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_OrientationInterpolation.h"
#include "Entity/PhysicalObject/Moves/Asura_MoveData_PositionInterpolation.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Asura_Moves.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Actor_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_MoveData_Animation.h"

class Asura_Matrix_3x3;
class Asura_Vector_3;
class Sniper2_MoveData_Animation;
class Sniper2_Msg_MoveStart;
























// vtable: 0x019E2D30
class Sniper2_Move : public Asura_Move {
public:
    Sniper2_Move(Asura_Movement_System &xParentSystem, const unsigned int uMoveHash);
    virtual ~Sniper2_Move();
    Sniper2_Actor_Movement_System &GetSniper2ParentSystem() { return static_cast<Sniper2_Actor_Movement_System &>(GetParentSystem()); } // match: 0x01568430
    const Sniper2_Actor_Movement_System &GetSniper2ParentSystem() const { return static_cast<const Sniper2_Actor_Movement_System &>(GetParentSystem()); } // match: 0x015A4AD0
    Sniper2_MoveData_Animation *GetSniper2AnimationData();
    const Sniper2_MoveData_Animation *GetSniper2AnimationData() const;


    bool IsVault() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_VAULT; } // match: 0x0156EC70
    bool IsFall() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_FALL; } // match: 0x0156F7E0
    bool IsMantle() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_MANTLEON; } // match: 0x0156ED90
    bool IsClimbUp() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_CLIMB_UP; } // match: 0x0156EEB0
    bool IsStanceTransition() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_TO_PRONE || m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_TO_CROUCH || m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_TO_STAND; } // match: 0x0156EFD0


    bool IsEnterCover() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_ENTER_COVER; } // match: 0x0156F240
    bool IsExitCover() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_EXIT_COVER; } // match: 0x0156F360
    bool IsCoverEmerge() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_COVER_EMERGE; } // match: 0x0156F120
    bool IsCoverReturn() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_COVER_RETURN; } // match: 0x0156F480
    bool IsCoverTurn() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_COVER_CORNERING; } // match: 0x0156F5A0
    bool IsTurretTurn() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_TURRET_TURN; } // match: 0x0156F6C0
    bool IsMount() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_MOUNT; } // match: 0x0156F900
    bool IsDismount() const { return m_eMoveType == Sniper2_Actor_MoveTestsHandler::SNIPER2_DISMOUNT; } // match: 0x0156FA20

    bool IsWeaponUsageAllowed() const { return m_bWeaponUsageAllowed; } // match: 0x015689A0
    bool IsStanceChangeAllowed() const { return m_bStanceChangeAllowed; } // match: 0x01568AA0
    bool AreContextMovesAllowed() const { return m_bContextMovesAllowed; } // match: 0x01568BA0
    bool AreFidgetsAllowed() const { return m_bFidgetsAllowed; } // match: 0x016F01D0
    bool AreHoldAnimsAllowed() const { return m_bHoldAnimsAllowed; } // match: 0x01573D40
    bool ShouldResetBlendedMovementTimer() const { return m_bResetBlendedMovementTimer; } // match: 0x01596E80
    virtual bool GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const; // vtable +0x68
    virtual const Sniper2_Actor_AnimStateData *GetCurrentAnimStateOverride() const; // vtable +0x6C
    bool GetCanFinishEarly() const;



    // match: 0x016E4BC0
    bool GetPlayInMovementGroup() const {
        return m_pxSniper2AnimationData ? m_pxSniper2AnimationData->GetPlayInMovementGroup() : false;
    }

    virtual Sniper2_CoverState GetCoverStateOverride() const { return m_eCoverState; } // match: 0x015682F0 // vtable +0x70
    virtual void HandleAnimFlags(unsigned int uAllAnimsFlags); // vtable +0x74


    void RequestFinish() { m_bRequestFinishEarly = true; } // match: 0x01596FC0
protected:
    virtual bool ShouldStart() const;
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool StartAnimation();
    virtual bool UpdateAnimation(const float fTimeStep);

    virtual bool IsOrphanedAnimHandledExternally() const { return false; } // match: 0x01568330 // vtable +0x78
    virtual Asura_Move *Update();
    virtual void UpdateStates(const float fTimeStep);
    virtual bool HasFinished() const;
    virtual void Finish();
    virtual void Abort();
    virtual void Reset();
    void ActivateExternalControlPhysics();
    void DeactivateExternalControlPhysics();
    bool SetAnimHashIDFromMovesBlueprint(unsigned int uAnimBPParam);
    bool SetMoveParamsFromBlueprint(const Sniper2_Msg_MoveStart *pxMsg);
    void TeleportWeaponToStorageMarkerPoint();
    void DrawWeaponFromMarkerPoint();
    void InterruptReloadIfReloading();
    void EnsureAnimationFinishes(bool bStartTweenImmediately);
    void TweenOutAnimation();
    bool IsThereUnexpectedCollisions(int &xHandle);
    bool IsLooped() const;
    bool IsWaitingForCompletion() const;
    bool HasValidAnimation() const;
    bool GetLeaveAnimAtEnd() const;
    bool GetUseAnimatedTween() const;
    unsigned int GetAnimPriority() const;








    // match: 0x015A0D30
    float GetParametricTimer() const { return m_pxSniper2AnimationData ? m_pxSniper2AnimationData->GetParametricTimer() : 0.0f; }
    float GetTweenInDuration() const;
    float GetTweenOutDuration() const;
    float GetAnimationDuration() const { return m_pxSniper2AnimationData ? m_pxSniper2AnimationData->GetAnimationDuration() : 0.0f; } // match: 0x0159E700
    unsigned int GetAnimHash() const { return m_pxSniper2AnimationData ? m_pxSniper2AnimationData->GetAnimHash() : 0; } // match: 0x015A7FA0
    unsigned int GetGroupControllerHash() const;
    unsigned int GetAnimationControllerHash() const { return m_pxSniper2AnimationData ? m_pxSniper2AnimationData->GetAnimationControllerHash() : 0; } // match: 0x015AEF70
    void SetAnimHash(const unsigned int uHash);
    void SetAnimFlags(const unsigned int uFlagsToSet);
    void SetAnimPriority(const unsigned int uPriority);
    void SetGroupControllerHash(const unsigned int uHash);
    void SetBodyGroupControllerHash();
    void SetLeaveAnimAtEnd(const bool bValue);
    void SetWaitForCompletion(const bool bValue);
    void SetDontCalculateVelocity(const bool bValue);
    void SetDontCalculateAngularVelocity(const bool bValue);
    void SetTweenData(const float fTweenInDuration, const float fTweenOutDuration, const bool bAnimatedTween);
    void SetParametricTimes(const float fStartTime, const float fEndTime);
    void SetPlayInMovementGroup(const bool bValue);
    void ClearAnimFlags(const unsigned int uFlagsToClear);
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const; // vtable +0x7C
    /* 0x004C */ Sniper2_MoveData_Animation *m_pxSniper2AnimationData;
    /* 0x0050 */ Sniper2_ClientEntity_Actor::AimDirectionUsage m_eAimUsageForMove;
    /* 0x0054 */ Asura_Vector_3 m_xTargetAimDirection;
    /* 0x0060 */ float m_fAimDirectionLimitAngle;
    /* 0x0064 */ Asura_MoveData_PositionInterpolation *m_pxSniper2PositionInterpolation;
    /* 0x0068 */ Asura_MoveData_OrientationInterpolation *m_pxSniper2OrientationInterpolation;
    /* 0x006C */ Sniper2_Actor_MoveTestsHandler::SNIPER2_ACTOR_MOVE m_eMoveType;
    /* 0x0070 */ Sniper2_CoverState m_eCoverState;
    /* 0x0074 */ Sniper2_MovementSpeed m_eDefaultForcedMovementSpeed;
    union {
        /* 0x0078 */ unsigned int m_uSniperMoveFlags;
        struct {
            /* 0x0078:0 */ unsigned int m_bSupportCanTweenFlag : 1;
            /* 0x0078:1 */ unsigned int m_bCanFinishEarly : 1;
            /* 0x0078:2 */ unsigned int m_bFinishEarly : 1;
            /* 0x0078:3 */ unsigned int m_bRequestFinishEarly : 1;
            /* 0x0078:4 */ unsigned int m_bWeaponUsageAllowed : 1;
            /* 0x0078:5 */ unsigned int m_bStanceChangeAllowed : 1;
            /* 0x0078:6 */ unsigned int m_bContextMovesAllowed : 1;
            /* 0x0078:7 */ unsigned int m_bResetBlendedMovementTimer : 1;
            /* 0x0078:8 */ unsigned int m_bFidgetsAllowed : 1;
            /* 0x0078:9 */ unsigned int m_bForceStationaryEnd : 1;
            /* 0x0078:10 */ unsigned int m_bHoldAnimsAllowed : 1;
            /* 0x0078:11 */ unsigned int m_bEnsureUpToDateFinish : 1;
        };
    };
    /* 0x007C */ bool m_bEnsureAnimationFinishesCalled;
public:
    typedef Asura_Move PARENT;
};






























// vtable: 0x019E3050
class Sniper2_Generic_Move : public Sniper2_Move {
public:
    Sniper2_Generic_Move(Asura_Movement_System &xParentSystem, const unsigned int uHash);
    // match: 0x015A0760
    virtual bool Start(const Asura_Msg_Move *pxStartMsg) { return Start(pxStartMsg, true); }
    bool Start(const Asura_Msg_Move *pxStartMsg, bool bIgnoreCover);
    virtual Asura_Move *Update();
    virtual void Finish();
    virtual void Abort();
    // match: 0x015A07C0
    virtual const char *GetName() const { return "Sniper2_Generic_Move"; }
protected:
    void MakeCleanFinish();
    /* 0x0080 */ float m_fTweenInDuration;
    /* 0x0084 */ float m_fTweenOutDuration;
    /* 0x0088 */ bool m_bAnimatedTween;
    /* 0x0089 */ bool m_bWeaponUnholstered;
public:
    typedef Sniper2_Move PARENT;
};

















// vtable: 0x019E65C8
class Sniper2_Move_Vault : public Sniper2_Generic_Move {
public:
    Sniper2_Move_Vault(Asura_Movement_System &xParentSystem);
    Sniper2_Move_Vault(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual void Abort();
    virtual Asura_Move *Update();
    virtual const char *GetName() const { return "Sniper2_Move_Vault"; } // match: 0x015BCAE0
    static unsigned int GetStaticHash() { return 0x961CF8E0; } // match: 0x015BCB20
protected:
    /* 0x008C */ float m_fLandingTimer;
public:
    typedef Sniper2_Generic_Move PARENT;
};














// vtable: 0x019E64F8
class Sniper2_Move_MantleOn : public Sniper2_Generic_Move {
public:
    Sniper2_Move_MantleOn(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual const char *GetName() const { return "Sniper2_Move_MantleOn"; } // match: 0x015BC850
    static unsigned int GetStaticHash() { return 0x2317FD04; } // match: 0x015BC890
    typedef Sniper2_Generic_Move PARENT;
};














// vtable: 0x019E5E48
class Sniper2_Move_ClimbUp : public Sniper2_Generic_Move {
public:
    Sniper2_Move_ClimbUp(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual const char *GetName() const { return "Sniper2_Move_ClimbUp"; } // match: 0x015B7A90
    static unsigned int GetStaticHash() { return 0xA7C84F3Eu; } // match: 0x015B7AD0
    typedef Sniper2_Generic_Move PARENT;
};















// vtable: 0x019E5F18
class Sniper2_Move_EnterCover : public Sniper2_Move {
public:
    Sniper2_Move_EnterCover(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual Asura_Move *Update();
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    virtual bool GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const;
    virtual Sniper2_CoverState GetCoverStateOverride() const;
    virtual void Finish();
    virtual const char *GetName() const { return "Sniper2_Move_EnterCover"; } // match: 0x015B7D90
    static unsigned int GetStaticHash() { return 0x022589F1; } // match: 0x015B7DD0
    typedef Sniper2_Move PARENT;
private:
    /* 0x0080 */ unsigned int m_uLeftAnimHashID;
    /* 0x0084 */ bool m_bIsLeft;
};














// vtable: 0x019E6058
class Sniper2_Move_ExitCover : public Sniper2_Move {
public:
    Sniper2_Move_ExitCover(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual Asura_Move *Update();
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    virtual void Finish();
    virtual const char *GetName() const { return "Sniper2_Move_ExitCover"; } // match: 0x015B8E60
    static unsigned int GetStaticHash() { return 0xEA05DD07; } // match: 0x015B8EA0
    typedef Sniper2_Move PARENT;
private:
    /* 0x0080 */ unsigned int m_uLeftAnimHashID;
};














// vtable: 0x019E6118
class Sniper2_Move_Cover_CornerTurn : public Sniper2_Move {
public:
    Sniper2_Move_Cover_CornerTurn(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool HasFinished() const;
    virtual Asura_Move *Update();
    void SpecialUpdatePos(const float fTimeStep);
    virtual bool GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const;
    virtual const char *GetName() const { return "Sniper2_Move_Cover_CornerTurn"; } // match: 0x015B9730
    static unsigned int GetStaticHash() { return 0xC0157A6C; } // match: 0x015B9770
    typedef Sniper2_Move PARENT;
private:
    /* 0x0080 */ Asura_Vector_3 m_xFinalDir;
    /* 0x008C */ Asura_Vector_3 m_xInitialPos;
    /* 0x0098 */ Asura_Vector_3 m_xFinalPos;
    /* 0x00A4 */ float m_fSpeed;
    /* 0x00A8 */ Sniper2_MovementSpeed m_eSpeed;
    /* 0x00AC */ bool m_bSpecialPosInterpFinished;
};














// vtable: 0x019E61D8
class Sniper2_Move_Cover_StopAtEnd : public Sniper2_Move {
public:
    Sniper2_Move_Cover_StopAtEnd(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual const char *GetName() const { return "Sniper2_Move_Cover_StopAtEnd"; } // match: 0x015BA610
    static unsigned int GetStaticHash() { return 0xBEA06FAC; } // match: 0x015BA650
    typedef Sniper2_Move PARENT;
private:
    /* 0x0080 */ bool m_bForceSpeed;
};













// vtable: 0x019E6298
class Sniper2_Move_CoverEmerge : public Sniper2_Move {
public:
    Sniper2_Move_CoverEmerge(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual Asura_Move *Update();
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    virtual const char *GetName() const { return "Sniper2_Move_CoverEmerge"; } // match: 0x015BAC10
    static unsigned int GetStaticHash() { return 0x38DA9598; } // match: 0x015BAC50
    typedef Sniper2_Move PARENT;
private:
    /* 0x0080 */ bool m_bIsRight;
    /* 0x0081 */ bool m_bIsLeft;
};

// guess: Sniper2_Move_Cover_DoorSwitch and Sniper2_Move_Cover_RollOver: their type records stand between those of the
// classes above and below, and the PDB lines leave this gap
// pdbx: 0x24A81, 128 bytes
class Sniper2_Move_Cover_DoorSwitch : public Sniper2_Move {
public:
    Sniper2_Move_Cover_DoorSwitch(Asura_Movement_System &);
    virtual bool Start(const Asura_Msg_Move *);
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};

// pdbx: 0x24A82, 128 bytes
class Sniper2_Move_Cover_RollOver : public Sniper2_Move {
public:
    Sniper2_Move_Cover_RollOver(Asura_Movement_System &);
    virtual bool Start(const Asura_Msg_Move *);
    virtual const char *GetName() const;
    static unsigned int GetStaticHash();
    typedef Sniper2_Move PARENT;
};






































// vtable: 0x019E3108
class Sniper2_Move_Prone_EdgeTurn : public Sniper2_Move {
public:
    Sniper2_Move_Prone_EdgeTurn(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015A1080
    virtual const char *GetName() const { return "Sniper2_Move_Prone_EdgeTurn"; }
    static unsigned int GetStaticHash() { return 0x6C39587; } // match: 0x015A10C0
    typedef Sniper2_Move PARENT;
};












// vtable: 0x019E3200
class Sniper2_Move_GrabBody : public Sniper2_Move {
public:
    Sniper2_Move_GrabBody(Asura_Movement_System &xParentSystem);
    Sniper2_Move_GrabBody(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual Asura_Move *Update();
    // match: 0x015A16D0
    virtual const char *GetName() const { return "Sniper2_Move_GrabBody"; }
    static unsigned int GetStaticHash() { return 0x5FCBD8A; } // match: 0x015A1710
protected:
    /* 0x0080 */ unsigned int m_uParamHashID;
public:
    typedef Sniper2_Move PARENT;
};














// vtable: 0x019E32B8
class Sniper2_Move_Grabbed : public Sniper2_Move {
public:
    Sniper2_Move_Grabbed(Asura_Movement_System &xParentSystem);
    Sniper2_Move_Grabbed(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015A2260
    virtual const char *GetName() const { return "Sniper2_Move_Grabbed"; }
    static unsigned int GetStaticHash() { return 0x852891E3; } // match: 0x01553B60
protected:
    /* 0x0080 */ unsigned int m_uParamHashID;
public:
    typedef Sniper2_Move PARENT;
};














// vtable: 0x019E33D0
class Sniper2_Move_PickupBody : public Sniper2_Move {
public:
    Sniper2_Move_PickupBody(Asura_Movement_System &xParentSystem);
    Sniper2_Move_PickupBody(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual void UpdateStates(const float fTimeStep);
    // match: 0x015A1FB0
    void SetPickupBlueprint(unsigned int uPickupBlueprint) { m_uPickupBlueprint = uPickupBlueprint; }
    // match: 0x015A2D50
    virtual const char *GetName() const { return "Sniper2_Move_PickupBody"; }
    static unsigned int GetStaticHash() { return 0xF9385C30; } // match: 0x015A2000
protected:
    /* 0x0080 */ unsigned int m_uPickupBlueprint;
public:
    typedef Sniper2_Move PARENT;
};















// vtable: 0x019E3488
class Sniper2_Move_Pickedup : public Sniper2_Move {
public:
    Sniper2_Move_Pickedup(Asura_Movement_System &xParentSystem);
    Sniper2_Move_Pickedup(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    // match: 0x015A2C50
    void SetPickupBlueprint(unsigned int uPickupBlueprint) { m_uPickupBlueprint = uPickupBlueprint; }
    // match: 0x015A33D0
    virtual const char *GetName() const { return "Sniper2_Move_Pickedup"; }
    static unsigned int GetStaticHash() { return 0xD4B8F6B7; } // match: 0x01553BA0
protected:
    /* 0x0080 */ unsigned int m_uPickupBlueprint;
public:
    typedef Sniper2_Move PARENT;
};














// vtable: 0x019E3540
class Sniper2_Move_Carried : public Sniper2_Move {
public:
    Sniper2_Move_Carried(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual Asura_Move *Update();
    // match: 0x015A38C0
    virtual const char *GetName() const { return "Sniper2_Move_Carried"; }
    static unsigned int GetStaticHash() { return 0x95843218; } // match: 0x015549D0
protected:
    /* 0x0080 */ unsigned int m_uParamHashID;
public:
    typedef Sniper2_Move PARENT;
};














// vtable: 0x019E35F8
class Sniper2_Move_DropBody : public Sniper2_Move {
public:
    Sniper2_Move_DropBody(Asura_Movement_System &xParentSystem);
    Sniper2_Move_DropBody(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual void Abort();
    virtual Asura_Move *Update();
    // match: 0x015A3C50
    virtual const char *GetName() const { return "Sniper2_Move_DropBody"; }
    static unsigned int GetStaticHash() { return 0xEF6BA3; } // match: 0x015A3C90
    typedef Sniper2_Move PARENT;
};














// vtable: 0x019E36B0
class Sniper2_Move_Dropped : public Sniper2_Move {
public:
    Sniper2_Move_Dropped(Asura_Movement_System &xParentSystem);
    Sniper2_Move_Dropped(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool HasFinished() const;
    virtual void Finish();
    virtual void Abort();
    // match: 0x015A4260
    virtual const char *GetName() const { return "Sniper2_Move_Dropped"; }
    static unsigned int GetStaticHash() { return 0xE741BAEE; } // match: 0x01553BE0
protected:
    virtual void UpdateStates(const float fTimeStep);
    /* 0x0080 */ unsigned int m_uCarrierDropAnim;
public:
    typedef Sniper2_Move PARENT;
};














// vtable: 0x019E3768
class Sniper2_Move_StealthKill : public Sniper2_Move {
public:
    Sniper2_Move_StealthKill(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    // match: 0x015A4E70
    virtual const char *GetName() const { return "Sniper2_Move_StealthKill"; }
    static unsigned int GetStaticHash() { return 0xB074560F; } // match: 0x015688B0
protected:
    /* 0x0080 */ unsigned int m_uParamHashID;
public:
    typedef Sniper2_Move PARENT;
};














// vtable: 0x019E3828
class Sniper2_Move_StealthKilled : public Sniper2_Move {
public:
    Sniper2_Move_StealthKilled(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool HasFinished() const;
    virtual void Finish();
    // match: 0x015A54A0
    virtual const char *GetName() const { return "Sniper2_Move_StealthKilled"; }
    static unsigned int GetStaticHash() { return 0x64B71AEE; } // match: 0x01553C20
protected:
    /* 0x0080 */ unsigned int m_uParamHashID;
public:
    typedef Sniper2_Move PARENT;
};







































// vtable: 0x019E3988
class Sniper2_Move_ResuscitationStart : public Sniper2_Move {
public:
    Sniper2_Move_ResuscitationStart(Asura_Movement_System &xParentSystem);
    Sniper2_Move_ResuscitationStart(Asura_Movement_System &, const unsigned int);
    // match: 0x015A60E0
    virtual const char *GetName() const { return "Sniper2_Move_ResuscitationStart"; }
    static unsigned int GetStaticHash() { return 0x514A0B6F; } // match: 0x0156DD20
protected:
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual void Abort();
    virtual void UpdateStates(const float fTimeStep);
    virtual bool HasFinished() const;
    /* 0x0080 */ bool m_bReadyToFinish;
public:
    typedef Sniper2_Move PARENT;
};














// vtable: 0x019E3A50
class Sniper2_Move_ResuscitationLoop : public Sniper2_Move {
public:
    Sniper2_Move_ResuscitationLoop(Asura_Movement_System &xParentSystem);
    Sniper2_Move_ResuscitationLoop(Asura_Movement_System &, const unsigned int);
    // match: 0x015A65C0
    virtual const char *GetName() const { return "Sniper2_Move_ResuscitationLoop"; }
    static unsigned int GetStaticHash() { return 0xF217E9F7; } // match: 0x015A61E0
protected:
    virtual bool ShouldStart() const;
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual void Abort();
    virtual void UpdateStates(const float fTimeStep);
    virtual bool HasFinished() const;
    /* 0x0080 */ bool m_bReadyToFinish;
public:
    typedef Sniper2_Move PARENT;
};














// vtable: 0x019E3B18
class Sniper2_Move_ResuscitationEnd : public Sniper2_Move {
public:
    Sniper2_Move_ResuscitationEnd(Asura_Movement_System &xParentSystem);
    Sniper2_Move_ResuscitationEnd(Asura_Movement_System &, const unsigned int);
    // match: 0x015A6AB0
    virtual const char *GetName() const { return "Sniper2_Move_ResuscitationEnd"; }
    static unsigned int GetStaticHash() { return 0x10112F28; } // match: 0x01553C60
protected:
    virtual bool ShouldStart() const;
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void UpdateStates(const float fTimeStep);
    virtual void Finish();
    virtual void Abort();
    /* 0x0080 */ bool m_bWeaponUnholstered;
public:
    typedef Sniper2_Move PARENT;
};















// vtable: 0x019E3BD8
class Sniper2_Move_SearchCorpse : public Sniper2_Move {
public:
    Sniper2_Move_SearchCorpse(Asura_Movement_System &xParentSystem);
    Sniper2_Move_SearchCorpse(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual Asura_Move *Update();
    // match: 0x015A7140
    virtual const char *GetName() const { return "Sniper2_Move_SearchCorpse"; }
    static unsigned int GetStaticHash() { return 0x82147CB6; } // match: 0x015A7180
protected:
    /* 0x0080 */ unsigned int m_uParamHashID;
    /* 0x0084 */ bool m_bSearched;
public:
    typedef Sniper2_Move PARENT;
};















// vtable: 0x019E3C98
class Sniper2_Move_UseCrate : public Sniper2_Move {
public:
    Sniper2_Move_UseCrate(Asura_Movement_System &xParentSystem);
    Sniper2_Move_UseCrate(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual Asura_Move *Update();
    // match: 0x015A76A0
    virtual const char *GetName() const { return "Sniper2_Move_UseCrate"; }
    static unsigned int GetStaticHash() { return 0xA090D2E; } // match: 0x0154D820
protected:
    /* 0x0080 */ unsigned int m_uParamHashID;
public:
    typedef Sniper2_Move PARENT;
};














// vtable: 0x019E3D50
class Sniper2_Move_Mount : public Sniper2_Move {
public:
    Sniper2_Move_Mount(Asura_Movement_System &xParentSystem);
    Sniper2_Move_Mount(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Abort();
    virtual void Finish();
    virtual Asura_Move *Update();
    // match: 0x015A7AC0
    virtual const char *GetName() const { return "Sniper2_Move_Mount"; }
    static unsigned int GetStaticHash() { return 0x95A482C7; } // match: 0x015A7B00
protected:
    /* 0x0080 */ unsigned int m_uTurretGuid;
    /* 0x0084 */ unsigned int m_uParamHashID;
public:
    typedef Sniper2_Move PARENT;
};














// vtable: 0x019E3E08
class Sniper2_Move_Turret_Turn : public Sniper2_Move {
public:
    Sniper2_Move_Turret_Turn(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015A8670
    virtual const char *GetName() const { return "Sniper2_Move_Turret_Turn"; }
    static unsigned int GetStaticHash() { return 0x3449EA9A; } // match: 0x014DC8B0
    typedef Sniper2_Move PARENT;
};















// vtable: 0x019E3EF8
class Sniper2_Move_Dismount : public Sniper2_Move {
public:
    Sniper2_Move_Dismount(Asura_Movement_System &xParentSystem);
    Sniper2_Move_Dismount(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void Finish();
    virtual Asura_Move *Update();
    // match: 0x015A8B90
    virtual const char *GetName() const { return "Sniper2_Move_Dismount"; }
    static unsigned int GetStaticHash() { return 0x2B8672DD; } // match: 0x015A8BD0
protected:
    /* 0x0080 */ unsigned int m_uParamHashID;
    /* 0x0084 */ unsigned int m_uTurretGuid;
public:
    typedef Sniper2_Move PARENT;
};
// guess: Sniper2_Move_StanceTransition: out-of-line functions in Sniper2_Moves.cpp (5)
// vtable: 0x019E38E8
class Sniper2_Move_StanceTransition : public Sniper2_Move {
public:
    virtual Asura_Move *Update();
    virtual void Finish();
    virtual void Abort();
    virtual bool GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const;
protected:
    Sniper2_Move_StanceTransition(Asura_Movement_System &xParentSystem, const unsigned int uHash);
    /* 0x0080 */ Sniper2_MovementSpeed m_eTargetMovementSpeed;
    /* 0x0084 */ Asura_Vector_3 m_xTargetMovementDirection;
public:
    typedef Sniper2_Move PARENT;
};
// vtable: 0x019E3FB0
class Sniper2_Move_ToProne : public Sniper2_Move_StanceTransition {
public:
    Sniper2_Move_ToProne(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void HandleAnimFlags(unsigned int uAllAnimsFlags);
    virtual const char *GetName() const { return "Sniper2_Move_ToProne"; } // match: 0x015A91F0
    static unsigned int GetStaticHash() { return 0x3095E2B7; } // match: 0x015A9230
    typedef Sniper2_Move_StanceTransition PARENT;
};












// vtable: 0x019E40A8
class Sniper2_Move_ToIncapacitated : public Sniper2_Move_StanceTransition {
public:
    Sniper2_Move_ToIncapacitated(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015A9D00
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const { return false; }
    // match: 0x015A9D40
    virtual const char *GetName() const { return "Sniper2_Move_ToIncapacitated"; }
    static unsigned int GetStaticHash() { return 0x15B9607F; } // match: 0x015A9D80
    typedef Sniper2_Move_StanceTransition PARENT;
};












// vtable: 0x019E4168
class Sniper2_Move_ToPlayerIncapacitated : public Sniper2_Move_StanceTransition {
public:
    Sniper2_Move_ToPlayerIncapacitated(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool ShouldStart() const;
    // match: 0x015AA510
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const { return false; }
    virtual void HandleAnimFlags(unsigned int uAllAnimsFlags);

    // match: 0x015AA550
    virtual const char *GetName() const { return "Sniper2_Move_ToPlayerIncapacitated"; }
    static unsigned int GetStaticHash() { return 0xE82EC0FE; } // match: 0x015AA590
    typedef Sniper2_Move_StanceTransition PARENT;
};













// vtable: 0x019E4330
class Sniper2_Move_ToCrouch : public Sniper2_Move_StanceTransition {
public:
    Sniper2_Move_ToCrouch(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    virtual void Finish();
    // match: 0x015AB200
    virtual const char *GetName() const { return "Sniper2_Move_ToCrouch"; }
    static unsigned int GetStaticHash() { return 0xCBF78E87; } // match: 0x015AB240
    typedef Sniper2_Move_StanceTransition PARENT;
};













// vtable: 0x019E4230
class Sniper2_Move_ToStand : public Sniper2_Move_StanceTransition {
public:
    Sniper2_Move_ToStand(Asura_Movement_System &xParentSystem);
    Sniper2_Move_ToStand(Asura_Movement_System &, const unsigned int);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    // match: 0x015AA9A0
    virtual const char *GetName() const { return "Sniper2_Move_ToStand"; }
    static unsigned int GetStaticHash() { return 0x30C0DD69; } // match: 0x015AA9E0
protected:
    /* 0x0090 */ unsigned int m_uParamHashID;
public:
    typedef Sniper2_Move_StanceTransition PARENT;
};















// vtable: 0x019E6370
class Sniper2_Move_Fall : public Sniper2_Move {
public:
    Sniper2_Move_Fall(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void UpdateStates(const float fTimeStep);
    virtual Asura_Move *Update();
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const { return false; } // match: 0x015BB800

    virtual const char *GetName() const { return "Sniper2_Move_Fall"; } // match: 0x015BB840
    static unsigned int GetStaticHash() { return 0x5765030D; } // match: 0x0155F420
    typedef Sniper2_Move PARENT;
};















// vtable: 0x019E6428
class Sniper2_Move_Impact : public Sniper2_Move {
public:
    Sniper2_Move_Impact(Asura_Movement_System &xParentSystem);
    virtual bool ShouldStart() const;
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual Asura_Move *Update();
    virtual const char *GetName() const { return "Sniper2_Move_Impact"; } // match: 0x015BC140
    static unsigned int GetStaticHash() { return 0x17F9CC58; } // match: 0x015BC180
    typedef Sniper2_Move PARENT;
protected:
    /* 0x0080 */ unsigned int m_uParamID;
    /* 0x0084 */ float m_fMinHeight;
    /* 0x0088 */ Sniper2_Fall_Type m_eLandingForFallType;
};








// vtable: 0x019E4428
class Sniper2_Move_MovementStateTransition : public Sniper2_Move {
public:
    Sniper2_Move_MovementStateTransition(Asura_Movement_System &xParentSystem);
    virtual bool Start(const Asura_Msg_Move *pxStartMsg);
    virtual void UpdateStates(const float fTimeStep);
    virtual bool GetForcedMovementInput(Asura_Vector_3 &xDirection, Sniper2_MovementSpeed &eSpeed) const;
    virtual bool ShouldEndMoveEarly(const Sniper2_ClientEntity_Actor &xOwner) const;
    // match: 0x015ABC80
    virtual const char *GetName() const { return "Sniper2_Move_MovementStateTransition"; }
    static unsigned int GetStaticHash() { return 0xF8485345; } // match: 0x0155D430
protected:
    /* 0x0080 */ Asura_Vector_3 m_xTargetMovementDirection;
    /* 0x008C */ Sniper2_MovementSpeed m_eTargetMovementSpeed;
    /* 0x0090 */ Asura_MoveData_OrientationInterpolation m_xOrientationInterpolation;
    /* 0x0150 */ bool m_bWasAiming;
    /* 0x0154 */ Sniper2_MovementState m_eStartingMovementState;
public:
    typedef Sniper2_Move PARENT;
};








// pdbx: 0x11207, 60 bytes
class Sniper2_Msg_MoveStart : public Asura_Msg_Move {
public:
    typedef Asura_Msg_Move PARENT;
    void SetTargetPosition(Asura_Vector_3 xTarget) { m_xPosition = xTarget; } // match: 0x01435C90
    void SetTargetBaseDirection(Asura_Vector_3 xTarget) { m_xBaseDirection = xTarget; } // match: 0x014DC8F0
    void SetTargetSecondaryDirection(Asura_Vector_3 xTarget) { m_xSecondDirection = xTarget; } // match: 0x015A2040
    void SetAnimParamHashID(unsigned int uHash) { m_uAnimParamHash = uHash; } // match: 0x014DC950
    void SetMoveBPHashID(unsigned int uHash) { m_uMoveBPHash = uHash; } // match: 0x015A20A0
    void SetTeleportWeaponOnStart(bool bTeleport) { m_bTeleportWhenStarting = bTeleport; } // match: 0x01720A80
    void SetRevertPhysicsObject(bool bRevert) { m_bRevertPhysics = bRevert; } // match: 0x01720AD0
    void SetTargetGuidForMove(unsigned int uGuid) { m_uTargetGuid = uGuid; } // match: 0x015A20F0
    const Asura_Vector_3 GetBaseDirection() const { return m_xBaseDirection; } // match: 0x0159E7A0
    const Asura_Vector_3 GetSecondaryDirection() const { return m_xSecondDirection; } // match: 0x015A1570
    const Asura_Vector_3 GetPosition() const { return m_xPosition; } // match: 0x0159E800
    unsigned int GetAnimParamHashID() const { return m_uAnimParamHash; } // match: 0x015A0A90
    unsigned int GetMoveBPHashID() const { return m_uMoveBPHash; } // match: 0x0159E860
    bool GetTeleportWeaponOnStart() const { return m_bTeleportWhenStarting; } // match: 0x015A0AD0
    bool GetRevertPhysicsObject() const { return m_bRevertPhysics; } // match: 0x015AA440
    unsigned int GetTargetGuidForMove() const { return m_uTargetGuid; } // match: 0x0157E830
    void Clear();
protected:
    /* 0x0008 */ Asura_Vector_3 m_xPosition;
    /* 0x0014 */ Asura_Vector_3 m_xBaseDirection;
    /* 0x0020 */ Asura_Vector_3 m_xSecondDirection;
    /* 0x002C */ unsigned int m_uAnimParamHash;
    /* 0x0030 */ unsigned int m_uMoveBPHash;
    /* 0x0034 */ unsigned int m_uTargetGuid;
    /* 0x0038 */ bool m_bTeleportWhenStarting;
    /* 0x0039 */ bool m_bRevertPhysics;
};











// pdbx: 0x114BC, 36 bytes
class Sniper2_Msg_Move_MovementStateTransition_Start : public Asura_Msg_Move {
public:
    void SetAnimHash(const unsigned int uAnimHash) { m_uAnimHash = uAnimHash; } // match: 0x0175D1A0
    void SetTargetMovementHeading(const float fHeading) { m_fTargetMovementHeading = fHeading; } // match: 0x0175D1F0
    void SetTargetMovementSpeed(Sniper2_MovementSpeed eSpeed) { m_eTargetMovementSpeed = eSpeed; } // match: 0x0175D240
    void SetHoldAnimAimingState(Sniper2_AimingState eAim) { m_eHoldAnimAimingState = eAim; } // match: 0x0175D290
    void SetHoldAnimMovementState(Sniper2_MovementState eStance) { m_eHoldAnimMovementState = eStance; } // match: 0x0175D2E0
    void SetHoldAnimRegion(const unsigned int uRegion) { m_uHoldAnimRegion = uRegion; } // match: 0x0175D330
    void SetHoldAnimIndex(const unsigned int uAnimIndex) { m_uHoldAnimIndex = uAnimIndex; } // match: 0x0175D380
    // match: 0x015AC260
    unsigned int GetAnimHash() const { return m_uAnimHash; }
    float GetTargetMovementHeading() const { return m_fTargetMovementHeading; } // match: 0x015AC2A0
    Sniper2_MovementSpeed GetTargetMovementSpeed() const { return m_eTargetMovementSpeed; } // match: 0x015AC2E0
    Sniper2_AimingState GetHoldAnimAimingState() const { return m_eHoldAnimAimingState; } // match: 0x015AC320
    Sniper2_MovementState GetHoldAnimMovementState() const { return m_eHoldAnimMovementState; } // match: 0x015AC360
    unsigned int GetHoldAnimRegion() const { return m_uHoldAnimRegion; } // match: 0x015AC3A0
    unsigned int GetHoldAnimIndex() const { return m_uHoldAnimIndex; } // match: 0x015AC3E0
protected:
    /* 0x0008 */ unsigned int m_uAnimHash;
    /* 0x000C */ float m_fTargetMovementHeading;
    /* 0x0010 */ Sniper2_MovementSpeed m_eTargetMovementSpeed;
    /* 0x0014 */ Sniper2_AimingState m_eHoldAnimAimingState;
    /* 0x0018 */ Sniper2_MovementState m_eHoldAnimMovementState;
    /* 0x001C */ unsigned int m_uHoldAnimRegion;
    /* 0x0020 */ unsigned int m_uHoldAnimIndex;
public:
    typedef Asura_Msg_Move PARENT;
};




// pdbx: 0x114DF, 108 bytes
class Sniper2_Msg_AIMoveStart_WithTargetPosAndOri : public Asura_Msg_Move {
public:
    typedef Asura_Msg_Move PARENT;
    void SetTargetPosition(Asura_Vector_3 xTarget) { m_xTargetPosition = xTarget; } // match: 0x01437320
    void SetTargetOrientation(Asura_Matrix_3x3 xTarget) { m_xTargetOritantion = xTarget; } // match: 0x01437380
    void SetAnimHashID(unsigned int uHash) { m_uAnimHash = uHash; } // match: 0x014373E0
    void SetLeaveAnimAtEnd(bool bVal) { m_bLeaveAnimAtEnd = bVal; } // match: 0x01437430
    void SetPosMovementType(Asura_MoveData_PositionInterpolation::MovementOffsetOperation eType) { m_ePosMoveType = eType; } // match: 0x01437480
    void SetOriMovementType(Asura_MoveData_OrientationInterpolation::MovementOffsetOperation eType) { m_eOriMoveType = eType; } // match: 0x014374D0
    void SetTweenInTime(float fTime) { m_fTweenInTime = fTime; } // match: 0x01437520
    void SetTweenOutTime(float fTime) { m_fTweenOutTime = fTime; } // match: 0x01437570
    void SetIsAnimatedTween(bool bVal) { m_bIsAnimtedTween = bVal; } // match: 0x014375C0
    void SetIsLooped(bool bVal) { m_bIsLooped = bVal; } // match: 0x01437610
    void SetMovementState(Sniper2_MovementState eState) { m_eMovementState = eState; } // match: 0x01437660
    void SetMovementSpeed(Sniper2_MovementSpeed eSpeed) { m_eMovementSpeed = eSpeed; } // match: 0x014376B0
    void SetShouldPlayInMoveGroup(bool bVal) { m_bPlayInMoveGroup = bVal; } // match: 0x01437700
    void SetUseAnimDuration(bool bVal) { m_bUseAnimDuration = bVal; } // match: 0x01437750
    void SetInterpolationDuration(float fDuration) { m_fInterpolationDuration = fDuration; } // match: 0x014377A0

    Asura_Vector_3 GetTargetPosition() const { return m_xTargetPosition; } // match: 0x015AD480
    Asura_Matrix_3x3 GetTargetOrientation() const { return m_xTargetOritantion; } // match: 0x015AD4E0
    unsigned int GetAnimHashID() const { return m_uAnimHash; } // match: 0x015AD540
    bool GetLeaveAnimAtEnd() const { return m_bLeaveAnimAtEnd; } // match: 0x015AD580
    Asura_MoveData_PositionInterpolation::MovementOffsetOperation GetPosMovementType() const { return m_ePosMoveType; } // match: 0x015AD5C0
    Asura_MoveData_OrientationInterpolation::MovementOffsetOperation GetOriMovementType() const { return m_eOriMoveType; } // match: 0x015AD600
    float GetTweenInTime() const { return m_fTweenInTime; } // match: 0x015AD640
    float GetTweenOutTime() const { return m_fTweenOutTime; } // match: 0x015AD680
    bool GetIsAnimatedTween() const { return m_bIsAnimtedTween; } // match: 0x015AD6C0
    bool GetIsLooped() const { return m_bIsLooped; } // match: 0x015AD700
    Sniper2_MovementState GetMovementState() const { return m_eMovementState; } // match: 0x015AD740
    Sniper2_MovementSpeed GetMovementSpeed() const { return m_eMovementSpeed; } // match: 0x015AD780
    bool GetShouldPlayInMoveGroup() const { return m_bPlayInMoveGroup; } // match: 0x015AD7C0
    bool GetUseAnimDuration() const { return m_bUseAnimDuration; } // match: 0x015AD800
    float GetInterpolationDuration() const { return m_fInterpolationDuration; } // match: 0x015AD840
    void Clear();
protected:
    /* 0x0008 */ Asura_Vector_3 m_xTargetPosition;
    /* 0x0014 */ Asura_MoveData_PositionInterpolation::MovementOffsetOperation m_ePosMoveType;
    /* 0x0018 */ Asura_Matrix_3x3 m_xTargetOritantion;
    /* 0x003C */ Asura_MoveData_OrientationInterpolation::MovementOffsetOperation m_eOriMoveType;
    /* 0x0040 */ bool m_bLeaveAnimAtEnd;
    /* 0x0044 */ float m_fTweenInTime;
    /* 0x0048 */ float m_fTweenOutTime;
    /* 0x004C */ bool m_bIsAnimtedTween;
    /* 0x0050 */ unsigned int m_uAnimHash;
    /* 0x0054 */ bool m_bIsLooped;
    /* 0x0058 */ Sniper2_MovementState m_eMovementState;
    /* 0x005C */ bool m_bPlayInMoveGroup;
    /* 0x0060 */ Sniper2_MovementSpeed m_eMovementSpeed;
    /* 0x0064 */ bool m_bUseAnimDuration;
    /* 0x0068 */ float m_fInterpolationDuration;
};
