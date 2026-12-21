#pragma once
#include "Entity/PhysicalObject/Vehicle/Sniper2_ClientEntity_Vehicle.h"
#include "Core/Sniper2_CollisionAvoidance_Controller.h"
#include "Core/Asura_HashedList.h"
class Asura_Animation;
class Asura_AnimationAttachment_Animation;
class Asura_AnimationAttachment_BoneRelativeAnimation;
class Asura_Chunk_Memory_Stream;
class Asura_Entity;
class Asura_Hierarchy_Skin;
class Asura_Message;
class Asura_Sound_Event;
class Asura_Vector_3;
class Sniper2_InventoryWeapon_RangedWeapon;
class Sniper2_Inventory_System;
class Sniper2_Message_Tank_ClientUpdate;

// vtable: 0x019E9330
// vtable: 0x019E93E8
// vtable: 0x019E9458
class Sniper2_ClientVehicle_Tank : public Sniper2_ClientEntity_Vehicle {
public:
    enum TANK_ATTACHMENTS {
        TANK_ATTACHMENT_TRACKS_LEFT = 0,
        TANK_ATTACHMENT_TRACKS_RIGHT = 1,
        TANK_ATTACHMENT_FUEL_TANK_LEFT = 2,
        TANK_ATTACHMENT_FUEL_TANK_RIGHT = 3,
        TANK_ATTACHMENT_FUEL_CAP_LEFT = 4,
        TANK_ATTACHMENT_FUEL_CAP_RIGHT = 5,
        TANK_ATTACHMENT_VIEWPORT = 6,
        NUM_TANK_ATTACHMENTS = 7,
    };
    enum TANK_SOUNDS {
        TANK_SOUNDS_ENGINE_IDLE = 0,
        TANK_SOUNDS_ENGINE_MOVE = 1,
        TANK_SOUNDS_TRACKS_MOVE_1 = 2,
        TANK_SOUNDS_TRACKS_MOVE_2 = 3,
        TANK_SOUNDS_TURRET_MOVE = 4,
        TANK_SOUNDS_TURRET_ELEVATE = 5,
        TANK_SOUNDS_MG_PIVOT = 6,
        TANK_SOUNDS_NUM_SOUNDS = 7,
    };
    static const Asura_Hashed_List<Sniper2_ClientVehicle_Tank> *GetList();
    virtual bool HandleMessage(const Asura_Message *pxMsg);
    virtual void Update();
    virtual void PostCreateInitialise();
    virtual void PreDestructionShutdown();
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    void InitialiseInventorySystem();
    // match: 0x015E8F00
    static Sniper2_ClientVehicle_Tank *FindEntity(unsigned int uGUID) { return s_xList.FindEntity(uGUID, true); }









    // match: 0x015E40E0
    virtual Sniper2_Inventory_System *GetInventorySystem() const { return m_pxInventorySystem; }
    // match: 0x015E4120
    virtual Sniper2_InventoryWeapon_RangedWeapon *GetCurrentWeapon() const { return NULL; }
    void ProcessClientUpdate(const Sniper2_Message_Tank_ClientUpdate *pxData, float fServerTime, bool bProcessPosAndOri);
    static Asura_Entity *Create(const Asura_Message *pxMsg);
    virtual void ReadFromClientCreateStream(Asura_Chunk_Memory_Stream &xStream, float fServerTime);
    Asura_AnimationAttachment_Animation *GetLeftTrackAnimationAttachment();
    Asura_AnimationAttachment_Animation *GetRightTrackAnimationAttachment();
    // match: 0x015E5300
    float GetTimeToPlayTurretAnimUntil() const { return m_fTimeToPlayTurretAnimUntil; }
    // match: 0x017CD700
    bool GetTurretAnimDirectionIsLeft() const { return m_bTurretAnimDirectionIsLeft; }
    virtual float GetLeftSideVelocity() const;
    virtual float GetRightSideVelocity() const;
    void SetMGAimDirection(Asura_Vector_3 &);
    // match: 0x015E4160
    virtual bool IsAIActor() const { return true; }
    // match: 0x015E41A0
    virtual unsigned int GetCurrentAlertState() const { return SNIPER2_ALERT_STATE_AGGRESSIVE; }
    void SetTurretAimDirection(Asura_Vector_3 &);
    // match: 0x017CC830
    bool GetShouldOpenHatch() const { return m_bOpenHatch; }
    // match: 0x017CC870
    bool IsHatchOpen() const { return m_bHatchOpen; }
    // match: 0x017CC8B0
    bool GetShouldCloseHatch() const { return m_bCloseHatch; }
    // match: 0x017CC8F0
    void SetShouldOpenHatch(bool bVal) { m_bOpenHatch = bVal; }
    // match: 0x017CC940
    void SetIsHatchOpen(bool bVal) { m_bHatchOpen = bVal; }
    // match: 0x017CC990
    void SetShouldCloseHatch(bool bVal) { m_bCloseHatch = bVal; }
    // match: 0x017CEB50
    const Asura_Vector_3 &GetMGAimDirection() const { return m_xMGAimDir; }
    // match: 0x017CE500
    const Asura_Vector_3 &GetTurretAimDirection() const { return m_xTurretAimDir; }
    virtual bool IsAttachWeakSpot(const unsigned int uAttachMarker) const;
    virtual unsigned int GetDamagedBodyPartFromMarker(unsigned int uMarker) const;
    // match: 0x015E9860
    unsigned int GetAttachmentID(unsigned int uAttachType) const { return m_uAttachmentIDHashIDs[uAttachType]; }
    // match: 0x015E41E0
    virtual bool GetCanGenerateShake() const { return true; }
    // match: 0x015E4220
    virtual bool IsHostileToPlayer(bool bCheckAlive) const { return true; }
    // match: 0x016D4960
    bool GetIsDriverKilled() const { return m_bDriverKilled; }
protected:
    Sniper2_ClientVehicle_Tank(unsigned short usClassification);
    virtual ~Sniper2_ClientVehicle_Tank();
    virtual void SetupDynamicObject(unsigned int uPhysicalObjectFlags);
    void CreateSounds();
    void UpdateTanksSounds();
    void UpdateMovementSounds();
    void UpdateTurretSounds();
    void UpdateMGSounds();
    virtual void StopAllSounds();
    Asura_AnimationAttachment_BoneRelativeAnimation *CreateAndLinkAnimAttachment(Asura_Animation *, Asura_Animation *, const Asura_Hierarchy_Skin *, unsigned int);
    Asura_AnimationAttachment_BoneRelativeAnimation *CreateAndLinkAnimAttachmentViaBlueprint(unsigned int, Asura_Animation *, const Asura_Hierarchy_Skin *);
private:
    /* 0x00F0 */ unsigned int m_uAttachmentBPHashIDs[7];
    /* 0x010C */ unsigned int m_uAttachmentIDHashIDs[7];
    /* 0x0128 */ float m_fTimeToPlayTurretAnimUntil;
    /* 0x012C */ bool m_bTurretAnimDirectionIsLeft;
    /* 0x0130 */ float m_fTankMovingPitchScale;
public:
private:
    /* 0x0134 */ int m_aiSoundEventHandles[7];
    /* 0x0150 */ const Asura_Sound_Event *m_apxSoundEvent[7];
    /* 0x016C */ unsigned int m_auSoundEventBPParamHashIDs[7];
    /* 0x0188 */ Sniper2_Inventory_System *m_pxInventorySystem;
    /* 0x018C */ unsigned int m_eKnowledgeState;
    /* 0x0190 */ float m_fMinPitchScale;
    /* 0x0194 */ float m_fMaxPitchScale;
    /* 0x0198 */ bool m_bOpenHatch;
    /* 0x0199 */ bool m_bHatchOpen;
    /* 0x019A */ bool m_bCloseHatch;
    /* 0x019C */ Asura_Vector_3 m_xMGAimDir;
    /* 0x01A8 */ Asura_Vector_3 m_xTurretAimDir;
    /* 0x01B4 */ Asura_Vector_3 m_xLastMGAimDir;
    /* 0x01C0 */ Asura_Vector_3 m_xLastTurretAimDir;
    /* 0x01CC */ bool m_bHasFuelTanks;
    /* 0x01CD */ bool m_bDriverKilled;
public:
    typedef Sniper2_ClientEntity_Vehicle PARENT;
private:
    static Asura_Hashed_List<Sniper2_ClientVehicle_Tank> s_xList;
};

// guess: Sniper2_Message_Passenger_Dismount: read by 2 modules; narrowest common header (8 readers)
// pdbx: 0x15ED2, 4 bytes
struct Sniper2_Message_Passenger_Dismount {
    /* 0x0000 */ unsigned int m_uDismountAnim;
    static const unsigned int uCURRENTVERSION;
};

// guess: Sniper2_Message_Set_Tank_Commander_Anims: read by 2 modules; narrowest common header (8 readers)
// pdbx: 0x15E9B, 16 bytes
struct Sniper2_Message_Set_Tank_Commander_Anims {
    /* 0x0000 */ unsigned int m_uTankCommanderIdleAnim;
    /* 0x0004 */ unsigned int m_uTankCommanderEmergeAnim;
    /* 0x0008 */ unsigned int m_uTankCommanderEmergedIdleAnim;
    /* 0x000C */ unsigned int m_uTankCommanderUnemergeAnim;
    static const unsigned int uCURRENTVERSION;
};

// guess: Sniper2_Message_Trooper_Dismount_Back: read by 2 modules; narrowest common header (8 readers)
// pdbx: 0x15ED4, 24 bytes
struct Sniper2_Message_Trooper_Dismount_Back {
    /* 0x0000 */ unsigned int m_uStandAnim;
    /* 0x0004 */ unsigned int m_uWalkAnim;
    /* 0x0008 */ unsigned int m_uJumpAnim;
    /* 0x000C */ unsigned int m_uLandAnim;
    /* 0x0010 */ unsigned int m_uExitMarkerHash;
    /* 0x0014 */ unsigned int m_uWalkToMarkerHash;
    static const unsigned int uCURRENTVERSION;
};

// guess: Sniper2_Message_Trooper_Dismount_Side: read by 2 modules; narrowest common header (8 readers)
// pdbx: 0x15ED6, 12 bytes
struct Sniper2_Message_Trooper_Dismount_Side {
    /* 0x0000 */ unsigned int m_uJumpAnim;
    /* 0x0004 */ unsigned int m_uLandAnim;
    /* 0x0008 */ unsigned int m_uExitMarkerHash;
    static const unsigned int uCURRENTVERSION;
};
