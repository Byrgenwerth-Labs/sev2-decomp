#pragma once
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "AnimTemplates/Axon_Gamescene_AnimSequenceData.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_PhysicalObject_Messages.h"
class Asura_BitPacker;
class Asura_BitUnpacker;
class Asura_NetMsg;
class Asura_Quat;
class Asura_Vector_3;
class Sniper2_ServerEntity_Actor;
// pdbx: 0x11D09, 4 bytes
class Sniper2_Message_Actor_RequestTurn {
public:
    // match: 0x01457970
    void SetTurnAngle(const float fTurnAngle) { m_fTurnAngle = fTurnAngle; }
    // match: 0x01553D20
    float GetTurnAngle() const { return m_fTurnAngle; }
private:
    /* 0x0000 */ float m_fTurnAngle;
};
// pdbx: 0x24BE5, 72 bytes
class Sniper2_Message_ActorPlayerCommands {
public:
    Sniper2_Message_ActorPlayerCommands(const Sniper2_ClientEntity_Actor &xActor);
    Sniper2_Message_ActorPlayerCommands(Asura_BitUnpacker &xUnpacker);
protected:
    Sniper2_Message_ActorPlayerCommands();
private:
    Sniper2_Message_ActorPlayerCommands(const Sniper2_Message_ActorPlayerCommands &);
public:
    void FillActor(const Sniper2_ClientEntity_Actor &xActor);
    void Pack(Asura_BitPacker &xPacker) const;
    void Unpack(Asura_BitUnpacker &xUnpacker);
    // match: 0x01586630
    const Asura_Vector_3 &GetAimDirection() const { return m_xAimDirection; }
    // match: 0x01586670
    const Asura_Vector_3 &GetVelocity() const { return m_xVelocity; }
    // match: 0x015866B0
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x015866F0
    const Asura_Quat &GetOrientation() const { return m_xOrientation; }
    // match: 0x01586730
    Sniper2_MovementSpeed GetMovementSpeed() const { return m_eMovementSpeed; }
    // match: 0x01586770
    Sniper2_CoverState GetCoverState() const { return m_eCoverState; }
    // match: 0x015867B0
    bool IsCrouching() const { return m_bCrouching; }
    // match: 0x015867F0
    bool IsProne() const { return m_bProne; }
    // match: 0x01586830
    bool IsIncapacitated() const { return m_bIncapacitated; }
    // match: 0x01586870
    bool IsAiming() const { return m_bAiming; }
    // match: 0x015868B0
    bool IsFalling() const { return m_bFalling; }
    // match: 0x015868F0
    bool IsUsingBinoculars() const { return m_bIsUsingBinoculars; }
    // match: 0x01586930
    bool IsIdleForFidget() const { return m_bIsIdleForFidget; }
    // match: 0x01586970
    bool IsAtWindow() const { return m_bAtWindow; }
    // match: 0x015869B0
    Sniper2_ActorStance GetStanceCoverTransitionPending() const { return m_eStanceCoverTransition; }
protected:
    /* 0x0000 */ Asura_Vector_3 m_xAimDirection;
    /* 0x000C */ Asura_Vector_3 m_xVelocity;
    /* 0x0018 */ Asura_Vector_3 m_xPosition;
    /* 0x0024 */ Asura_Quat m_xOrientation;
    /* 0x0034 */ Sniper2_MovementSpeed m_eMovementSpeed;
    /* 0x0038 */ Sniper2_CoverState m_eCoverState;
    /* 0x003C */ bool m_bAiming;
    /* 0x003D */ bool m_bIsUsingBinoculars;
    /* 0x003E */ bool m_bCrouching;
    /* 0x003F */ bool m_bProne;
    /* 0x0040 */ bool m_bIncapacitated;
    /* 0x0041 */ bool m_bFalling;
    /* 0x0042 */ bool m_bIsIdleForFidget;
    /* 0x0043 */ bool m_bAtWindow;
    /* 0x0044 */ Sniper2_ActorStance m_eStanceCoverTransition;
private:
    Sniper2_Message_ActorPlayerCommands &operator=(const Sniper2_Message_ActorPlayerCommands &);
};
// pdbx: 0x11D37, 56 bytes
class Sniper2_Message_ActorLaunchProjectile {
public:
    unsigned short GetClassification() const;
    // match: 0x0157E570
    unsigned int GetGuid() const { return m_uGuid; }
    // match: 0x0157E5B0
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; }
    // match: 0x0157E5F0
    const Asura_Quat &GetOrientation() const { return m_xOrientation; }
    // match: 0x0157E630
    const Asura_Vector_3 &GetVelocity() const { return m_xVelocity; }
    // match: 0x0157E670
    float GetDamageMultiplier() const { return m_fDamageMultiplier; }
    // match: 0x0157E6B0
    float GetTimer() const { return m_fTimer; }

























    // match: 0x016BA830
    void SetClassification(unsigned short uClassification) { m_uClassification = uClassification; }

    // match: 0x016BA880
    void SetGuid(unsigned int uGuid) { m_uGuid = uGuid; }

    // match: 0x016BA8D0
    void SetPosition(const Asura_Vector_3 &xPosition) { m_xPosition = xPosition; }

    // match: 0x016BA930
    void SetOrientation(const Asura_Quat &xOrientation) { m_xOrientation = xOrientation; }

    // match: 0x016BA990
    void SetVelocity(const Asura_Vector_3 &xVelocity) { m_xVelocity = xVelocity; }

    // match: 0x016BA9F0
    void SetDamageMultiplier(float fMultiplier) { m_fDamageMultiplier = fMultiplier; }

    // match: 0x016BAA40
    void SetTimer(float fTimer) { m_fTimer = fTimer; }
private:
    /* 0x0000 */ unsigned short m_uClassification;
    /* 0x0004 */ unsigned int m_uGuid;
    /* 0x0008 */ Asura_Vector_3 m_xPosition;
    /* 0x0014 */ Asura_Quat m_xOrientation;
    /* 0x0024 */ Asura_Vector_3 m_xVelocity;
    /* 0x0030 */ float m_fDamageMultiplier;
    /* 0x0034 */ float m_fTimer;
    Sniper2_Message_ActorLaunchProjectile();
    Sniper2_Message_ActorLaunchProjectile(const Sniper2_Message_ActorLaunchProjectile &);
    ~Sniper2_Message_ActorLaunchProjectile();
    Sniper2_Message_ActorLaunchProjectile &operator=(const Sniper2_Message_ActorLaunchProjectile &);
};




// pdbx: 0x24BE9, 172 bytes
class Sniper2_Message_Actor_ClientUpdate : public Sniper2_Message_ActorPhysicalObject_ClientUpdate {
public:
    // match: 0x01546280
    Sniper2_Message_Actor_ClientUpdate() : m_xAimDirection(0.0f, 0.0f, 0.0f), m_xMovementDirection(0.0f, 0.0f, 0.0f), m_uActorFlags(0), m_eGroundType(0), m_uPlayerInfoGuid(0), m_uCurrentAlertState(0), m_fVisionTimer_Player1(0.0f), m_fVisionTimer_Player2(0.0f), m_uCurrentAITarget(ASURA_GUID_UNREGISTERED) {
    }
private:
    Sniper2_Message_Actor_ClientUpdate(const Sniper2_Message_Actor_ClientUpdate &);
public:
    void FillActor(const Sniper2_ServerEntity_Actor &xActor);
    // match: 0x015572F0
    const Axon_Gamescene_AnimSequenceData &GetAnimSequenceData() const { return m_xAnimSequenceData; }
    // match: 0x01557330
    const Asura_Vector_3 &GetAimDirection() const { return m_xAimDirection; }
    // match: 0x01557370
    const Asura_Vector_3 &GetMessageMovementDirection() const { return m_xMovementDirection; }
    bool GetAimDirectionZPositive() const;
    bool GetMovementDirectionZPositive() const;
    // match: 0x015573B0
    Sniper2_MovementSpeed GetMovementSpeed() const { return m_eMovementSpeed; }
    // match: 0x015573F0
    Sniper2_CoverState GetCoverState() const { return m_eCoverState; }
    // match: 0x01557430
    bool IsPlayer() const { return m_bIsPlayer; }
    // match: 0x01557470
    bool IsAiming() const { return m_bAiming; }
    // match: 0x015574C0
    bool IsLookingThroughBins() const { return m_bIsUsingBinoculars; }
    // match: 0x01557510
    bool GetReady() const { return m_bReady; }
    // match: 0x01557560
    bool IsCrouching() const { return m_bCrouching; }
    // match: 0x015575B0
    bool IsProne() const { return m_bProne; }
    // match: 0x01557600
    bool IsIncapacitated() const { return m_bIncapacitated; }
    // match: 0x01557650
    bool IsBeingResuscitated() const { return m_bBeingResuscitated; }
    // match: 0x015576A0
    bool IsResuscitating() const { return m_bResuscitating; }
    // match: 0x015576F0
    bool IsAwareOfPlayer1() const { return m_bIsAwareOfPlayer1; }
    // match: 0x01557740
    bool IsAwareOfPlayer2() const { return m_bIsAwareOfPlayer2; }
    // match: 0x01557790
    bool ShouldForceMovementDirection() const { return m_bForceMovementDirection; }
    // match: 0x015577E0
    bool IsFalling() const { return m_bFalling; }
    // match: 0x01557830
    bool IsIdleForFidget() const { return m_bIsIdleForFidget; }
    // match: 0x01557880
    bool IsPlayerAtWindow() const { return m_bIsPlayerAtWindow; }
    // match: 0x015578D0
    Sniper2_ActorStance GetStanceCoverTransitionPending() const { return static_cast<Sniper2_ActorStance>(m_eStanceCoverTransition); }
    // match: 0x01557920
    float GetClientPosAndOriTime() const { return m_fClientPosAndOriTime; }
    // match: 0x01557960
    bool IsClientPosAndOriTimeValid() const { return m_bClientPosAndOriTimeValid; }
    // match: 0x015579B0
    bool ShouldMaskSounds() const { return m_bMaskSounds; }
    // match: 0x01557A00
    unsigned int GetGroundType() const { return m_eGroundType; }
    unsigned int GetPlayerInfoGuid() const;
    // match: 0x01557A50
    unsigned int GetCurrentAITargetGuid() const { return m_uCurrentAITarget; }
    // match: 0x01557A90
    unsigned int GetCurrentAlertState() const { return m_uCurrentAlertState; }
    float GetPlayerVisionTimer(unsigned int uPlayer) const;
    void SetPlayerVisionTimer(float fTimer, unsigned int uPlayer);
    void SetIsAwareOfPlayer(bool bAware, unsigned int uPlayer);
    // match: 0x01557AD0
    bool GetPlayerOnGS2() const { return m_bPlayerOnGS2; }
    // match: 0x01557B20
    bool GetCorpseSearched() const { return m_bCorpseSearched; }
    // match: 0x01557B70
    bool GetInitiallyAlerted() const { return m_bIsInitiallyAlerted; }
    // match: 0x01557BC0
    unsigned int GetForcedFidgetOverride() const { return m_uForcedFidgetTemplateOverride; }
    // match: 0x01557C00
    bool GetIsTankCommander() const { return m_bIsTankCommander; }
    // match: 0x01557C50
    bool GetIsTruckDriver() const { return m_bIsTruckDriver; }
    // match: 0x01557CA0
    bool GetIsTruckFrontPassenger() const { return m_bIsTruckFrontPassenger; }
    // match: 0x01557CF0
    bool GetIsTruckTrooper1() const { return m_bIsTruckTrooper1; }
    // match: 0x01557D40
    bool GetIsTruckTrooper2() const { return m_bIsTruckTrooper2; }
    // match: 0x01557D90
    bool GetIsTruckTrooper3() const { return m_bIsTruckTrooper3; }
    // match: 0x01557DE0
    bool GetIsTruckTrooper4() const { return m_bIsTruckTrooper4; }
    // match: 0x01557E30
    bool GetIsTruckTrooper5() const { return m_bIsTruckTrooper5; }
    // match: 0x01557E80
    bool GetIsTruckTrooper6() const { return m_bIsTruckTrooper6; }
    // match: 0x01557ED0
    bool GetIsCarDriver() const { return m_bIsCarDriver; }
    // match: 0x01557F20
    bool GetIsCarFrontPassenger() const { return m_bIsCarFrontPassenger; }
    // match: 0x01557F70
    bool GetIsCarBackPassenger1() const { return m_bIsCarBackPassenger1; }
    // match: 0x01557FC0
    bool GetIsCarBackPassenger2() const { return m_bIsCarBackPassenger2; }
    // match: 0x01558010
    float GetIncapacitationEndTime() const { return m_fIncapacitationEndTime; }
    // match: 0x01558050
    float GetResuscitationEndTime() const { return m_fResuscitationEndTime; }
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    // match: 0x01545B80
    static unsigned char GetNumFields() { return Axon_Gamescene_AnimSequenceData::GetNumFields() + PARENT::GetNumFields() + 20; }
    typedef Sniper2_Message_ActorPhysicalObject_ClientUpdate PARENT;
private:
    /* 0x0034 */ Axon_Gamescene_AnimSequenceData m_xAnimSequenceData;
    /* 0x005C */ Asura_Vector_3 m_xAimDirection;
    /* 0x0068 */ Asura_Vector_3 m_xMovementDirection;
    /* 0x0074 */ Sniper2_MovementSpeed m_eMovementSpeed;
    /* 0x0078 */ Sniper2_CoverState m_eCoverState;
    union {
        struct {
            /* 0x007C:0 */ unsigned int m_bIsPlayer : 1;
            /* 0x007C:1 */ unsigned int m_bAiming : 1;
            /* 0x007C:2 */ unsigned int m_bIsUsingBinoculars : 1;
            /* 0x007C:3 */ unsigned int m_bAimDirectionZPositive : 1;
            /* 0x007C:4 */ unsigned int m_bMovementDirectionZPositive : 1;
            /* 0x007C:5 */ unsigned int m_bClientPosAndOriTimeValid : 1;
            /* 0x007C:6 */ unsigned int m_bReady : 1;
            /* 0x007C:7 */ unsigned int m_bCrouching : 1;
            /* 0x007C:8 */ unsigned int m_bProne : 1;
            /* 0x007C:9 */ unsigned int m_bIncapacitated : 1;
            /* 0x007C:10 */ unsigned int m_bBeingResuscitated : 1;
            /* 0x007C:11 */ unsigned int m_bResuscitating : 1;
            /* 0x007C:12 */ unsigned int m_bFalling : 1;
            /* 0x007C:13 */ unsigned int m_bIsIdleForFidget : 1;
            /* 0x007C:14 */ unsigned int m_bForceMovementDirection : 1;
            /* 0x007C:15 */ unsigned int m_bMaskSounds : 1;
            /* 0x007C:16 */ unsigned int m_bPlayerOnGS2 : 1;
            /* 0x007C:17 */ unsigned int m_bIsAwareOfPlayer1 : 1;
            /* 0x007C:18 */ unsigned int m_bIsAwareOfPlayer2 : 1;
            /* 0x007C:19 */ unsigned int m_bIsPlayerAtWindow : 1;
            /* 0x007C:20 */ unsigned int m_bCorpseSearched : 1;
            /* 0x007C:21 */ unsigned int m_bIsInitiallyAlerted : 1;
            /* 0x007C:22 */ unsigned int m_eStanceCoverTransition : 3;
        };
        /* 0x007C */ unsigned int m_uActorFlags;
    };
    union {
        /* 0x0080 */ unsigned int m_uVehiclePassengerFlags;
        struct {
            /* 0x0080:0 */ unsigned int m_bIsTankCommander : 1;
            /* 0x0080:1 */ unsigned int m_bIsTruckDriver : 1;
            /* 0x0080:2 */ unsigned int m_bIsTruckFrontPassenger : 1;
            /* 0x0080:3 */ unsigned int m_bIsTruckTrooper1 : 1;
            /* 0x0080:4 */ unsigned int m_bIsTruckTrooper2 : 1;
            /* 0x0080:5 */ unsigned int m_bIsTruckTrooper3 : 1;
            /* 0x0080:6 */ unsigned int m_bIsTruckTrooper4 : 1;
            /* 0x0080:7 */ unsigned int m_bIsTruckTrooper5 : 1;
            /* 0x0080:8 */ unsigned int m_bIsTruckTrooper6 : 1;
            /* 0x0080:9 */ unsigned int m_bIsCarDriver : 1;
            /* 0x0080:10 */ unsigned int m_bIsCarFrontPassenger : 1;
            /* 0x0080:11 */ unsigned int m_bIsCarBackPassenger1 : 1;
            /* 0x0080:12 */ unsigned int m_bIsCarBackPassenger2 : 1;
        };
    };
    /* 0x0084 */ unsigned char m_eGroundType;
    /* 0x0088 */ float m_fClientPosAndOriTime;
    /* 0x008C */ unsigned int m_uPlayerInfoGuid;
    /* 0x0090 */ unsigned int m_uCurrentAlertState;
    /* 0x0094 */ float m_fVisionTimer_Player1;
    /* 0x0098 */ float m_fVisionTimer_Player2;
    /* 0x009C */ unsigned int m_uForcedFidgetTemplateOverride;
    /* 0x00A0 */ unsigned int m_uCurrentAITarget;
    /* 0x00A4 */ float m_fIncapacitationEndTime;
    /* 0x00A8 */ float m_fResuscitationEndTime;
    Sniper2_Message_Actor_ClientUpdate &operator=(const Sniper2_Message_Actor_ClientUpdate &);
};
