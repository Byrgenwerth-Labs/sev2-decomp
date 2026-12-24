#pragma once

#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "Actor/Sniper2_Actor_PhysicsObjectHandler.h"
#include "AnimTemplates/Axon_Gamescene_AnimSequenceData.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_HashedList.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Inventory/Items/Sniper2_InventoryItem_Weapon.h"
#include "Inventory/Sniper2_Inventory_Item.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
class Asura_AVector3;
class Asura_Any_Type;
class Asura_Blueprint;
class Asura_Bounding_Box;
class Asura_Chunk_Memory_Stream;
class Asura_Chunk_Stream;
class Asura_Collision_Object;
template <typename T> class Asura_DynamicBVH;
class Asura_Ent_Prop_Enumerator;
class Asura_Entity;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_OBB;
class Asura_Quat;
class Asura_ResizingMempool;
class Asura_String;
class Asura_Vector_3;
class Axon_Brain;
class Axon_Project_Brain;
class Sniper2_Actor_GhostImageHandler;
class Sniper2_Collision_Descriptor;
class Sniper2_EntityDamage_RequestVictim;
class Sniper2_InventoryWeapon_RangedWeapon;
class Sniper2_Inventory_System;
class Sniper2_Message_ActorPlayerCommands;










































































class Sniper2_ActorLoadout {
public:
    Sniper2_ActorLoadout();
    // match: 0x015795B0
    ~Sniper2_ActorLoadout() {
        m_xItemOverrides.Release();
        m_xItemCountOverrides.Release();
    }
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    Asura_Collection_Vector<unsigned int> &GetItemOverrideList();
    Asura_Collection_Vector<unsigned int> &GetItemCountOverrideList();
    // match: 0x01585320
    unsigned int GetLoadoutBP() const { return m_uLoadoutBP; }
    unsigned int GetRifleOverrideBP() const { return m_uRifleOverrideBP; } // match: 0x01585360
    unsigned int GetPistolOverrideBP() const { return m_uPistolOverrideBP; } // match: 0x015853A0
    unsigned int GetSMGOverrideBP() const { return m_uSMGOverrideBP; } // match: 0x015853E0
    // match: 0x01689460
    void SetOverridesFlag(bool bSet) { m_bOverridesSet = bSet; }
    bool GetOverridesSet() const { return m_bOverridesSet; } // match: 0x01585420
    void SetLoadoutBP(unsigned int uLoadoutBP) { m_uLoadoutBP = uLoadoutBP; } // match: 0x01584A00
    // match: 0x016894B0
    void SetRifleOverrideBP(unsigned int uRifleOverrideBP) { m_uRifleOverrideBP = uRifleOverrideBP; }
    // match: 0x01689500
    void SetPistolOverrideBP(unsigned int uPistolOverrideBP) { m_uPistolOverrideBP = uPistolOverrideBP; }
    // match: 0x01689550
    void SetSMGOverrideBP(unsigned int uSMGOverrideBP) { m_uSMGOverrideBP = uSMGOverrideBP; }
    unsigned int GetBinoculars() const { return m_uBinocularsBP; } // match: 0x01585460
    // match: 0x016895A0
    void SetBinoculars(unsigned int uBinos) { m_uBinocularsBP = uBinos; }
    unsigned int GetRocks() const { return m_uRocksBP; } // match: 0x015854A0
    // match: 0x016895F0
    void SetRocks(unsigned int uRocks) { m_uRocksBP = uRocks; }
    unsigned int GetNumberOfItems() const { return m_uItemCount; } // match: 0x015854E0
    // match: 0x0158CFB0
    void SetNumberOfItems(unsigned int uItemCount) {
        m_uItemCount = uItemCount;
        m_xItemOverrides.Reserve(uItemCount);
        m_xItemCountOverrides.Reserve(uItemCount);
    }
    // match: 0x01689640
    void PushItemOverride(unsigned int uOverride) {
        if (m_xItemOverrides.GetSize() < m_xItemOverrides.GetCapacity()) {

            m_xItemOverrides.PushBack(uOverride);

        } else {

            ASURA_ASSERT(0, "You are trying to add more items to the loadout than are available to the actor");
        }
    }
    // match: 0x01585520
    unsigned int GetItemOverride(unsigned int uItemIndex) {
        if (uItemIndex < m_xItemOverrides.GetSize()) {

            return m_xItemOverrides[uItemIndex];

        } else {

            return 0;
        }
    }
    // match: 0x01689720
    void PushItemCountOverride(unsigned int uOverrideCount) {
        if (m_xItemCountOverrides.GetSize() < m_xItemCountOverrides.GetCapacity()) {

            m_xItemCountOverrides.PushBack(uOverrideCount);

        } else {

            ASURA_ASSERT(0, "You are trying to add more items to the loadout than are available to the actor");
        }
    }
    // match: 0x015855A0
    unsigned int GetItemCountOverride(unsigned int uItemIndex) {
        if (uItemIndex < m_xItemCountOverrides.GetSize()) {

            return m_xItemCountOverrides[uItemIndex];

        } else {

            return 0;
        }
    }
private:
    static const unsigned int uCURRENT_CHUNK_VERSION = 4;
    /* 0x0000 */ unsigned int m_uItemCount;
    /* 0x0004 */ bool m_bOverridesSet;
    /* 0x0008 */ unsigned int m_uLoadoutBP;
    /* 0x000C */ unsigned int m_uRifleOverrideBP;
    /* 0x0010 */ unsigned int m_uPistolOverrideBP;
    /* 0x0014 */ unsigned int m_uSMGOverrideBP;
    /* 0x0018 */ unsigned int m_uBinocularsBP;
    /* 0x001C */ unsigned int m_uRocksBP;
    /* 0x0020 */ Asura_Collection_Vector<unsigned int> m_xItemOverrides;
    /* 0x0030 */ Asura_Collection_Vector<unsigned int> m_xItemCountOverrides;
};



















// vtable: 0x019E0B30
// vtable: 0x019E0BC8
// vtable: 0x019E0C60
class Sniper2_ServerEntity_Actor : public Sniper2_ServerEntity_PhysicalObject {
public:
    typedef Sniper2_ServerEntity_PhysicalObject PARENT;
    static Asura_Entity *Create(unsigned int uGUID);
    static Asura_Entity *Create(unsigned int uGUID, unsigned int uBlueprintHashID, unsigned int uBTBehaviourID);
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void PostLoadInitialise();
    virtual void PreDestructionShutdown();
    virtual void TakeDamageExtended(const Sniper2_EntityDamage_RequestVictim &xDamage, const bool bForceFatal, const bool bSendMessageToClient);
    virtual void MakePlayer(unsigned int uPlayerGuid); // vtable +0x58
    virtual void MakeAI(unsigned int uPlayerInfoGuid); // vtable +0x5C
    virtual void DisconnectPlayer(); // vtable +0x60

    // match: 0x014BEE00
    unsigned int GetPlayerInfoGuid() const { return m_uPlayerInfoGuid; }
    virtual void SetOrientation(const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients);
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual void WriteToClientCreateStream(Asura_Chunk_Memory_Stream &xStream) const;
    virtual bool ShouldTakeDamage(const Sniper2_EntityDamage_RequestVictim &xDamage);
    virtual void RegisterDamageAsKnowledge(unsigned int uSourceGuid, float fDamageAmount, unsigned int uDamageType);
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData);
    virtual bool GetCollisionAvoidanceEnclosingAABB(Asura_Bounding_Box &xAABB) const; // vtable +0x64
    virtual void SendOnDeathMessages();
    // match: 0x01582900
    void SetOccupiedTurretGuid(unsigned int uGuid) { m_uOccupiedTurret = uGuid; }
    // match: 0x01456E00
    unsigned int GetOccupiedTurretGuid() const { return m_uOccupiedTurret; }

    // match: 0x015407E0
    bool IsMounted() const { return m_uOccupiedTurret != ASURA_GUID_UNREGISTERED; }
    Axon_Project_Brain *GetProjectBrain() const;
    // match: 0x01544BE0
    Sniper2_Actor_PhysicsObjectHandler::GROUNDTYPE GetGroundType() const { return static_cast<Sniper2_Actor_PhysicsObjectHandler::GROUNDTYPE>(m_eGroundType); }
    // match: 0x01579190
    virtual bool IsPlayer() const { return m_bIsPlayer; }
    // match: 0x015791E0
    virtual bool IsAIActor() const { return !m_bIsPlayer; }
    virtual bool IsControlledByAnyPlayer() const; // vtable +0x68
    // match: 0x01469030
    Sniper2_MovementSpeed GetMovementSpeed() const { return m_eMovementSpeed; }
    // match: 0x01469070
    void SetMovementSpeed(Sniper2_MovementSpeed eMovementSpeed) { m_eMovementSpeed = eMovementSpeed; }
    // match: 0x014CFA90
    bool IsCrouching() const { return m_eActorStance == SNIPER2_CROUCH; }
    // match: 0x014CFAE0
    bool IsProned() const { return m_eActorStance == SNIPER2_PRONE; }
    bool IsStandUp() const { return m_eActorStance == SNIPER2_STAND; } // match: 0x0158B020
    // match: 0x014690C0
    bool IsIncapacitated() const { return m_eActorStance == SNIPER2_INCAPACITATED; }
    void SetStance(Sniper2_ActorStance eStance, Asura_Vector_3 *pxPos, bool bDontPlayAnim);


    // match: 0x0144EF80
    Sniper2_ActorStance GetStance() const { return m_eActorStance; }
    // match: 0x01586510
    void SetFalling(bool bSet) { m_bFalling = bSet; }
    bool IsFalling() const { return m_bFalling; } // match: 0x01544C30
    // match: 0x01482670
    void SetAiming(bool bSet) { m_bAiming = bSet; }
    bool IsAiming() const { return m_bAiming; } // match: 0x01488870
    bool IsPlayerAtWindow() const { return m_bIsPlayerAtWindow; } // match: 0x01544C80
    Sniper2_ActorStance GetStanceCoverTransitionPending() const { return static_cast<Sniper2_ActorStance>(m_eStanceCoverTransition); } // match: 0x01544CD0
    void SetLookingThroughBins(bool bSet) { m_bUsingBinoculars = bSet; } // match: 0x01586580
    bool IsLookingthroughBins() const { return m_bUsingBinoculars; } // match: 0x01544D20

    Sniper2_CoverState GetCoverState() const { return m_eCoverState; } // match: 0x01544D70
    void SetCoverState(Sniper2_CoverState eCoverState) { m_eCoverState = eCoverState; } // match: 0x015865E0
    // match: 0x01582950
    void SetIdleForFidget(bool bSet) { m_bIsIdleForFidget = bSet; }
    bool IsIdleForFidget() const { return m_bIsIdleForFidget; } // match: 0x01544DB0
    unsigned int GetForcedFidgetOverride() const;
    bool IsCausingADisturbance() const;
    void StartUpdating();
    void StopUpdating();

    // match: 0x015437E0
    Sniper2_Actor_PhysicsObjectHandler *GetPhysicsObjectHandler() { return m_pxPhysicsObjectHandler; }
    // match: 0x0176D5E0
    const Sniper2_Actor_PhysicsObjectHandler *GetPhysicsObjectHandler() const { return m_pxPhysicsObjectHandler; }
    virtual Sniper2_Inventory_System *GetInventorySystem() const { return m_pxInventorySystem; } // match: 0x01579230
    const Axon_Gamescene_AnimSequenceData &GetAnimSequenceData() const { return m_xAnimSequenceData; } // match: 0x01544E00
    const Asura_Collision_Object *GetActorCollisionObject() const;
    void GetEyesPosition(Asura_Vector_3 &xPosition, bool bUseCachedData) const;
    void GetChestPosition(Asura_Vector_3 &xPosition, bool bUseCachedData) const;
    virtual Sniper2_InventoryWeapon_RangedWeapon *GetCurrentWeapon() const;
    unsigned int GetWeaponInSlot(SNIPER2_WEAPON_SLOT eSlot) const;
    unsigned int GetInventoryItemByType(Sniper2InventoryItemType eType) const;





    // match: 0x0168ADC0
    void SetActorLoadout(const Sniper2_ActorLoadout &xLoadout) { m_xActorLoadout = xLoadout; }
    // match: 0x01586020
    unsigned int GetSkinHashIDByIndex(unsigned int uIndex) const { return m_auCharacterSkinHashID[uIndex]; }
    // match: 0x01586070
    void SetSkinHashIDByIndex(unsigned int uHash, unsigned int uIndex) { m_auCharacterSkinHashID[uIndex] = uHash; }
    // match: 0x01579270
    virtual const Asura_Vector_3 &GetAimDirection() const { return m_xAimDirection; }
    void SetAimDirection(const Asura_Vector_3 &xAimDir);
    // match: 0x01544E40
    const Asura_Vector_3 &GetMovementDirection() const { return m_xMovementDirection; }
    void SetMovementDirection(const Asura_Vector_3 &xMovementDirection);
    void ForceMovementDirection(const Asura_Vector_3 &xMovementDirection);
    void RestoreHealth();
    void RegenHealth();
    bool IsImmuneToRegularDamage() const;
    void ActivateBulletCamInvulnerability() { m_fInvulnerabilityTimer = m_fPostBulletCamInvulnerabilityTime; } // match: 0x01774620
    // match: 0x01544E80
    float GetIncapacitatedTimer() const { return m_fIncapacitatedTimer; }
    void SetIncapacitatedTimer();
    // match: 0x0144ACF0
    void ZeroIncapacitatedTimer() { m_fIncapacitatedTimer = 0.0f; }
    void SetToIncapacitatedCollisionGroup();
    void RestoreFromIncapacitatedCollisionGroup();


    // match: 0x01540830
    float GetAIBecomeIncapacitatedProbability() const { return m_fAIBecomeIncapacitatedProbability; }
    // match: 0x01540870
    float GetMinDelayBeforeNewAIIncapacitated() const { return m_fMinDelayBeforeNewAIIncapacitated; }
    // match: 0x01456770
    float GetAIIncapacitatedResusOnTheSpotProbability() const { return m_fAIIncapacitatedResusOnTheSpotProbability; }
    const Sniper2_Collision_Descriptor *GetDefaultCollisionDescriptor();
    // match: 0x015792B0
    virtual bool IsADeadBody() const { return m_bDeadBody; }
    bool IsRagdoll() const;
    bool IsClientPosAndOriTimeValid() const { return m_bClientPosAndOriTimeValid; } // match: 0x01544EC0
    float GetClientPosAndOriTime() const { return m_fClientPosAndOriTime; } // match: 0x01544F10
    // match: 0x014987D0
    unsigned short GetFlagsToIgnore() const { return m_usFlagsToIgnore; }
    void SetReady(bool);
    // match: 0x01544F50
    bool GetReady() const { return m_bReady; }
    bool IsInventoryFullAmmoInfo() const;
    bool IsInventoryFullHealthInfo() const;
    void SetInventoryFullAmmoInfo(bool);
    void SetInventoryFullHealthInfo(bool);
    void DropWeaponPickup(unsigned int uWeaponHash, bool bDropAmmo, Sniper2_InventoryItem_Weapon::WeaponLocationType eDropFrom);







    // match: 0x0144AAA0
    unsigned int GetSquadGuid() const { return m_uSquadGuid; }
    // match: 0x01579300
    virtual void SetSquadGuid(unsigned int uGuid) { m_uSquadGuid = uGuid; } // vtable +0x6C
    // match: 0x015782B0
    void SetDefaultBehaviourHash(unsigned int uHash) { m_uDefaultBehaviourID = uHash; }
    // match: 0x0144A4B0
    unsigned int GetDefaultBehaviourHash() const { return m_uDefaultBehaviourID; }

    bool IsElite() const;
    bool IsPreferredCloser() const;
    // match: 0x014589A0
    bool IsAISniper() const { return m_bIsAISniper; }

    // match: 0x0157B040
    void SetShouldForceMovementDirection(bool bVal) { m_bForceMovementDirection = bVal; }
    // match: 0x01544FA0
    bool GetShouldForceMovementDirection() const { return m_bForceMovementDirection; }
    virtual unsigned int GetSurfaceTypeHash() const;
    void ClearAllAnchorPoints();
    void AddAnchorPoint(unsigned int uGuid);
    void RemoveAnchorPoint(unsigned int uGuid);
    // match: 0x014517A0
    unsigned int GetCurrentAnchor() const { return m_uAnchorPointGuid; }
    unsigned int GetCurrentSound() const;
    float GetAllowedSoundRange() const;





    // match: 0x0143FB20
    const Asura_OBB &GetCollisionAvoidanceOBB() const { return m_xCollisionOBB; }
    const Asura_Vector_3 &GetCollisionEndPos() const;
    const Asura_Vector_3 &GetCollisionStartPos() const;
    float GetCollisionCheckSphereRadiusSQ() const;
    virtual float GetAngularVelocityMovement() const; // vtable +0x70
    virtual float GetAngularVelocityMovementNewResolve() const; // vtable +0x74
    virtual float GetAngularVelocityMovementResolvingCollision() const; // vtable +0x78
    // match: 0x0143FB60
    static Sniper2_ServerEntity_Actor *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    // match: 0x014533C0
    static const Asura_Hashed_List<Sniper2_ServerEntity_Actor> *GetList() { return &s_xList; }
    static const Asura_DynamicBVH<Sniper2_ServerEntity_Actor> &GetBVH();
    static void *AllocateBVHResultsNode();
    static void DeallocateBVHResultsNode(void *pxPtr);
    static void ResetBVH();
    // match: 0x0163EDE0
    void SetShouldBeRescued(bool bShouldBeRescued) { m_bShouldBeRescued = bShouldBeRescued; }
    // match: 0x0163F1C0
    bool CanBeRescued() const { return m_bShouldBeRescued && (m_bCanBeRescuedFromLeft || m_bCanBeRescuedFromRight); }
    // match: 0x01456610
    bool CanBeRescuedFromLeft() const { return m_bCanBeRescuedFromLeft; }
    // match: 0x01456660
    bool CanBeRescuedFromRight() const { return m_bCanBeRescuedFromRight; }
    const Asura_Vector_3 GetRescuePositionFromLeft() const;
    const Asura_Vector_3 GetRescuePositionFromRight() const;
    const Asura_Vector_3 GetRescueApproachPositionFromLeft() const;
    const Asura_Vector_3 GetRescueApproachPositionFromRight() const;
    // match: 0x01456B50
    void SetIsBeingRescued(const bool bIsBeingRescued) { m_bIsBeingRescued = bIsBeingRescued; }
    // match: 0x014A8EF0
    bool IsBeingRescued() const { return m_bIsBeingRescued; }
    void InitialiseResuscitation(unsigned int uRescuer, bool bAIRescuer, float fRequestTimestamp);
    void CancelResuscitation();
    float GetResuscitationTimer() const { return m_fResuscitationTimer; } // match: 0x01544FF0
    // match: 0x01545030
    bool IsBeingResuscitated() const { return m_uResuscitationSource != ASURA_GUID_UNREGISTERED || m_fPostResuscitationDelay > 0.0f; }
    void SetResuscitationTarget(unsigned int uTarget) { m_uResuscitationTarget = uTarget; } // match: 0x01493890
    bool IsResuscitating() const { return m_uResuscitationTarget != ASURA_GUID_UNREGISTERED; } // match: 0x01493A70
    static const Asura_String &GetStanceTypeString(unsigned int uType);
    static void AddConsoleCmdsAndVars();
    static void AllowAllSounds(bool bAllow);
    // match: 0x015450C0
    bool ShouldAllowSounds() const { return m_bAllowAllSounds; }
    // match: 0x01545100
    bool IsPlayerOnGS2() const { return m_bPlayerOnGS2; }





    // match: 0x0148FC80
    void SetPlayerGS2Finished() { m_bPlayerGS2Finished = true; }
    // match: 0x015DF320
    void SetVehicleGuid(unsigned int uGuid) { m_uVehicleGuid = uGuid; }
    unsigned int GetVehicleGuid() { return m_uVehicleGuid; } // match: 0x01584500
    void SetIsTrooperPassenger(bool);
    bool GetIsTrooperPassenger() const;
    // match: 0x015805C0
    bool GetIsInAnchor() const { return m_bIsInAnchor; }

    // match: 0x0145A440
    bool GetIsIndoors() const { return m_bIsIndoors; }
    // match: 0x01545150
    bool GetCorpseSearched() const { return m_bCorpseSearched; }
    // match: 0x0158D1E0
    bool GetHighPriorityRagdoll() const { return m_bHighPriorityRagdoll; }
    void SetHighPriorityRagdoll(bool);
    virtual bool GetExplosionHitPosition(Asura_Vector_3 &xLocation, float &fBSRadius) const;
    virtual void PostSpawnInitialise(const unsigned int uSpawnController, const unsigned int uSpawnPoint);
    bool AIActorHadNearMiss() const;
    void UpdatePlayerLightValue();
    // match: 0x014CFB30
    float GetPlayerLightValue() const { return m_fPlayerLightValue; }


    void SetDeadAnimHashID(unsigned int);
    unsigned int GetDeadAnimHashID() const;
    void SetSkipUpdatingCheck(bool bVal) { m_bSkipUpdatingCheck = bVal; } // match: 0x015716E0
    bool GetIsVehiclePassenger();
    void ClearVehiclePassengerFlag();
    bool GetIsTankCommander() const { return m_bIsTankCommander; } // match: 0x015451A0
    bool GetIsTruckDriver() const { return m_bIsTruckDriver; } // match: 0x015451F0
    bool GetIsTruckFrontPassenger() const { return m_bIsTruckFrontPassenger; } // match: 0x01545240
    bool GetIsTruckTrooper1() const { return m_bIsTruckTrooper1; } // match: 0x01545290
    bool GetIsTruckTrooper2() const { return m_bIsTruckTrooper2; } // match: 0x015452E0
    bool GetIsTruckTrooper3() const { return m_bIsTruckTrooper3; } // match: 0x01545330
    bool GetIsTruckTrooper4() const { return m_bIsTruckTrooper4; } // match: 0x01545380
    bool GetIsTruckTrooper5() const { return m_bIsTruckTrooper5; } // match: 0x015453D0
    bool GetIsTruckTrooper6() const { return m_bIsTruckTrooper6; } // match: 0x01545420
    bool GetIsCarDriver() const { return m_bIsCarDriver; } // match: 0x01545470
    bool GetIsCarFrontPassenger() const { return m_bIsCarFrontPassenger; } // match: 0x015454C0
    bool GetIsCarBackPassenger1() const { return m_bIsCarBackPassenger1; } // match: 0x01545510
    bool GetIsCarBackPassenger2() const { return m_bIsCarBackPassenger2; } // match: 0x01545560
    // match: 0x015E9570
    void SetIsTankCommander(bool bVal) { m_bIsTankCommander = bVal; }
    // match: 0x015EED60
    void SetIsTruckDriver(bool bVal) { m_bIsTruckDriver = bVal; }
    // match: 0x015EEDC0
    void SetIsTruckFrontPassenger(bool bVal) { m_bIsTruckFrontPassenger = bVal; }
    // match: 0x015EEE20
    void SetIsTruckTrooper1(bool bVal) { m_bIsTruckTrooper1 = bVal; }
    // match: 0x015EEE80
    void SetIsTruckTrooper2(bool bVal) { m_bIsTruckTrooper2 = bVal; }
    // match: 0x015EEEE0
    void SetIsTruckTrooper3(bool bVal) { m_bIsTruckTrooper3 = bVal; }
    // match: 0x015EEF40
    void SetIsTruckTrooper4(bool bVal) { m_bIsTruckTrooper4 = bVal; }
    // match: 0x015EEFA0
    void SetIsTruckTrooper5(bool bVal) { m_bIsTruckTrooper5 = bVal; }
    // match: 0x015EF010
    void SetIsTruckTrooper6(bool bVal) { m_bIsTruckTrooper6 = bVal; }
    // match: 0x015FA5B0
    void SetIsCarDriver(bool bVal) { m_bIsCarDriver = bVal; }
    // match: 0x015FA620
    void SetIsCarFrontPassenger(bool bVal) { m_bIsCarFrontPassenger = bVal; }
    // match: 0x015FA690
    void SetIsCarBackPassenger1(bool bVal) { m_bIsCarBackPassenger1 = bVal; }
    // match: 0x015FA700
    void SetIsCarBackPassenger2(bool bVal) { m_bIsCarBackPassenger2 = bVal; }
    enum DialogueType {
        DIALOGUE_TYPE_PASS_HEARD_PLAYER_FOOTSTEP = 0,
        DIALOGUE_TYPE_SUSP_HEARD_PLAYER_FOOTSTEP = 1,
        DIALOGUE_TYPE_AGG_HEARD_PLAYER_FOOTSTEP = 2,
        DIALOGUE_TYPE_PASS_HEARD_PLAYER_ROCK = 3,
        DIALOGUE_TYPE_SUSP_HEARD_PLAYER_ROCK = 4,
        DIALOGUE_TYPE_AGG_HEARD_PLAYER_ROCK = 5,
        DIALOGUE_TYPE_PASS_HEARD_PLAYER_SNIPER_SHOT = 6,
        DIALOGUE_TYPE_SUSP_HEARD_PLAYER_SNIPER_SHOT = 7,
        DIALOGUE_TYPE_ALRT_HEARD_PLAYER_SNIPER_SHOT = 8,
        DIALOGUE_TYPE_PASS_HEARD_PLAYER_OTHER_SHOT = 9,
        DIALOGUE_TYPE_SUSP_HEARD_PLAYER_OTHER_SHOT = 10,
        DIALOGUE_TYPE_PASS_SPOT_PLAYER_NEAR = 11,
        DIALOGUE_TYPE_SUSP_SPOT_PLAYER_NEAR = 12,
        DIALOGUE_TYPE_ALRT_SPOT_PLAYER_NEAR = 13,
        DIALOGUE_TYPE_AGG_SPOT_PLAYER_NEAR = 14,
        DIALOGUE_TYPE_PASS_SPOT_PLAYER_MID = 15,
        DIALOGUE_TYPE_SUSP_SPOT_PLAYER_MID = 16,
        DIALOGUE_TYPE_AGG_SPOT_PLAYER_MID = 17,
        DIALOGUE_TYPE_PASS_SPOT_PLAYER_FAR = 18,
        DIALOGUE_TYPE_SUSP_SPOT_PLAYER_FAR = 19,
        DIALOGUE_TYPE_ALRT_SPOT_PLAYER_FAR = 20,
        DIALOGUE_TYPE_PASS_HEARD_ENEMY_FIRE = 21,
        DIALOGUE_TYPE_SUSP_HEARD_ENEMY_FIRE = 22,
        DIALOGUE_TYPE_ALRT_HEARD_ENEMY_FIRE = 23,
        DIALOGUE_TYPE_PASS_SPOT_ENEMY = 24,
        DIALOGUE_TYPE_SUSP_SPOT_ENEMY = 25,
        DIALOGUE_TYPE_OTHER_GRENADE = 26,
        DIALOGUE_TYPE_OTHER_EXPLOSION = 27,
        DIALOGUE_TYPE_OTHER_SPOT_ALLY_CORPSE = 28,
        DIALOGUE_TYPE_OTHER_SPOT_ALLY_DEATH = 29,
        DIALOGUE_TYPE_OTHER_CHOSE_RESCUE_ALLY = 30,
        DIALOGUE_TYPE_OTHER_RESCUE_ALLY = 31,
        DIALOGUE_TYPE_OTHER_SEARCH_FOR_PLAYER = 32,
        DIALOGUE_TYPE_OTHER_INCAPACITATED = 33,
        DIALOGUE_TYPE_PASS_RETURN_TO_PASSIVE = 34,
        DIALOGUE_TYPE_OTHER_THROW_GRENADE = 35,
        DIALOGUE_TYPE_OTHER_RELOAD = 36,
        DIALOGUE_TYPE_OTHER_PAIN = 37,
        DIALOGUE_TYPE_OTHER_DEATH = 38,
        DIALOGUE_TYPE_AGG_CHATTER_PLAYER = 39,
        DIALOGUE_TYPE_AGG_CHATTER_OTHER = 40,
        DIALOGUE_TYPE_OTHER_START_FIRING_PLAYER = 41,
        DIALOGUE_TYPE_OTHER_START_FIRING_OTHER = 42,
        DIALOGUE_TYPE_OTHER_BECOME_ALERT = 43,
        DIALOGUE_TYPE_ALERT_CHATTER = 44,
        DIALOGUE_TYPE_ALERT_FIND_PLAYER = 45,
        DIALOGUE_TYPE_SUSP_SEARCH_FOR_PLAYER = 46,
        DIALOGUE_TYPE_MAX_TYPES = 47,
    };
    void PlayDialogue(Sniper2_ServerEntity_Actor::DialogueType eDialogueType);




    // match: 0x01467910
    void SetGS2CalledKill() { m_bGS2CalledKill = true; }
    virtual bool IsHostileToPlayer(bool bCheckAlive) const;
    void StartUpdatingDeadPosition() { m_bUpdatingDeadPosition = true; } // match: 0x01571730
    void SetCarryingBodyGuid(unsigned int uGuid) { m_uCarryingBodyGuid = uGuid; } // match: 0x0154DB50
    void SetBeingCarriedByGuid(unsigned int uGuid) { m_uBeingCarriedByGuid = uGuid; } // match: 0x0154DCA0
    unsigned int GetBeingCarriedByGuid() const { return m_uBeingCarriedByGuid; } // match: 0x0157E460
    virtual void TeleportByStaticMessage(const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientation);
protected:
    Sniper2_ServerEntity_Actor(unsigned short usClassification, unsigned int uGUID);
    virtual ~Sniper2_ServerEntity_Actor();
    void ProcessActorPlayerCommands(const Sniper2_Message_ActorPlayerCommands *pxData, float fMessageSentTime);
    virtual void InitialiseSkinsFromBlueprint(const Asura_Blueprint &xBlueprint); // vtable +0x7C
    virtual void InitialiseInventoryFromBlueprint(const Asura_Blueprint &xBlueprint); // vtable +0x80
    virtual void SetupInventory(); // vtable +0x84
    void AddWeapon(unsigned int uWeaponHash, int iAmmoCount);
    void AddItem(unsigned int uItemHash, int iItemCount);
    virtual void MakeClientUpdateMessage();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    virtual void OnEntityDeactivateMessage();
    virtual void MakeDead();
    virtual void BeforeDeath(unsigned int uAttackerID);
    virtual void OnOutOfWorld();
    virtual Axon_Brain *CreateBrain();
    virtual void FillCollisionAvoidanceData(); // vtable +0x88
    bool CanPlaceDeadActorAt();
    void UpdateLoudestSound();
    void UpdateMovementSoundsForAI();
    virtual void RegisterMovementSoundsForAI(); // vtable +0x8C
    virtual void UpdateMovement(); // vtable +0x90
    bool GetClientAnimVelocityOS(const Sniper2_ClientEntity_Actor &xClient, Asura_AVector3 &xAnimVelocity) const;
    bool GetClientAnimAngularVelocityOS(const Sniper2_ClientEntity_Actor &xClient, float &fAngleOut, Asura_AVector3 &xAngVelyAxisOut) const;
    void SendActorCreateMessage(bool bRespawn);
    virtual void SendPlayerInitialiseMessage(); // vtable +0x94
    static void CreateProjectileFromMessage(const Asura_Message *pxMessage);
    static void CreateTrapFromMessage(const Asura_Message *pxMessage);
    unsigned int GetNonChunkingFlags() const;
    bool CheckCanBeRescued(Asura_Vector_3 xRescueOffsetPos) const;
    void UpdateResuscitation();
    void SetNearMissAIToCrouch();
    void UpdateAINearMiss();
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    void ProcessDismountFinished();
    void UpdateCurrentMarkupVolume();
    void SetupDialogueBlueprintHashID();
    bool ShouldPlayDeathDialogue(const Sniper2_EntityDamage_RequestVictim &xDamage);
    void StopDialogue();
    bool ShouldTankCommanderTakeDamage(const Sniper2_EntityDamage_RequestVictim &xDamage, bool bIsExplosive);
    /* 0x007C */ Sniper2_Actor_PhysicsObjectHandler *m_pxPhysicsObjectHandler;
    /* 0x0080 */ Sniper2_Inventory_System *m_pxInventorySystem;
    /* 0x0084 */ Sniper2_Actor_GhostImageHandler *m_pxGhostImageHandler;
    /* 0x0088 */ float m_fObjectSpaceAngVelocityAngle;
    /* 0x0090 */ Asura_AVector3 m_xObjectSpaceAngVelocityAxis;
    /* 0x00A0 */ unsigned short m_usFlagsToIgnore;
    /* 0x00A4 */ float m_fClientPosAndOriTime;
    /* 0x00A8 */ bool m_bSentPlayerInitialiseMessage;
    /* 0x00AC */ Sniper2_MovementSpeed m_eMovementSpeed;
    /* 0x00B0 */ Sniper2_ActorStance m_eActorStance;
    /* 0x00B4 */ Sniper2_CoverState m_eCoverState;
    /* 0x00B8 */ unsigned int m_uSquadGuid;
    /* 0x00BC */ unsigned int m_uCarryingBodyGuid;
    /* 0x00C0 */ unsigned int m_uBeingCarriedByGuid;
private:
    /* 0x00C4 */ Axon_Gamescene_AnimSequenceData m_xAnimSequenceData;
    /* 0x00EC */ Asura_Vector_3 m_xAimDirection;
    /* 0x00F8 */ Asura_Vector_3 m_xMovementDirection;
    /* 0x0104 */ Asura_Vector_3 m_xDeadPos;
    /* 0x0110 */ Asura_Matrix_3x3 m_xDeadOri;
    /* 0x0134 */ Asura_Matrix_3x3 m_xGhostImageLastSeenOri;
    /* 0x0158 */ unsigned int m_uPlayerInfoGuid;
    union {
        /* 0x015C */ unsigned int m_uChunkingFlags;
        struct {
            /* 0x015C:0 */ unsigned int m_eGroundType : 4;
            /* 0x015C:4 */ unsigned int m_bIsPlayer : 1;
            /* 0x015C:5 */ unsigned int m_bDeadBody : 1;
            /* 0x015C:6 */ unsigned int m_bCanBeRescuedFromLeft : 1;
            /* 0x015C:7 */ unsigned int m_bCanBeRescuedFromRight : 1;
            /* 0x015C:8 */ unsigned int m_bIsBeingRescued : 1;
            /* 0x015C:9 */ unsigned int m_bPlayerOnGS2 : 1;
            /* 0x015C:10 */ unsigned int m_bPlayerGS2Finished : 1;
            /* 0x015C:11 */ unsigned int m_bCorpseSearched : 1;
            /* 0x015C:12 */ unsigned int m_bHighPriorityRagdoll : 1;
            /* 0x015C:13 */ unsigned int m_bShouldBeRescued : 1;
            /* 0x015C:14 */ unsigned int m_bOnDeathMessagesSent : 1;
            /* 0x015C:15 */ unsigned int m_bDroppedWeapon : 1;
        };
    };
    union {
        /* 0x0160 */ unsigned int m_uNonChunkingFlags;
        struct {
            /* 0x0160:0 */ unsigned int m_bSentClientUpdateMessage : 1;
            /* 0x0160:1 */ unsigned int m_bClientPosAndOriTimeValid : 1;
            /* 0x0160:2 */ unsigned int m_bAiming : 1;
            /* 0x0160:3 */ unsigned int m_bUsingBinoculars : 1;
            /* 0x0160:4 */ unsigned int m_eCoverType : 2;
            /* 0x0160:6 */ unsigned int m_bReady : 1;
            /* 0x0160:7 */ unsigned int m_bFalling : 1;
            /* 0x0160:8 */ unsigned int m_bIsIdleForFidget : 1;
            /* 0x0160:9 */ unsigned int m_bForceMovementDirection : 1;
            /* 0x0160:10 */ unsigned int m_bIsInAnchor : 1;
            /* 0x0160:11 */ unsigned int m_bIsIndoors : 1;
            /* 0x0160:12 */ unsigned int m_bIsPlayerAtWindow : 1;
            /* 0x0160:13 */ unsigned int m_bIsDropCosmeticWeapon : 1;
            /* 0x0160:14 */ unsigned int m_eStanceCoverTransition : 3;
            /* 0x0160:17 */ unsigned int m_bDeadBodyFailedPlacement : 1;
        };
    };
    union {
        /* 0x0164 */ unsigned int m_uVehiclePassengerFlags;
        struct {
            /* 0x0164:0 */ unsigned int m_bIsTankCommander : 1;
            /* 0x0164:1 */ unsigned int m_bIsTruckDriver : 1;
            /* 0x0164:2 */ unsigned int m_bIsTruckFrontPassenger : 1;
            /* 0x0164:3 */ unsigned int m_bIsTruckTrooper1 : 1;
            /* 0x0164:4 */ unsigned int m_bIsTruckTrooper2 : 1;
            /* 0x0164:5 */ unsigned int m_bIsTruckTrooper3 : 1;
            /* 0x0164:6 */ unsigned int m_bIsTruckTrooper4 : 1;
            /* 0x0164:7 */ unsigned int m_bIsTruckTrooper5 : 1;
            /* 0x0164:8 */ unsigned int m_bIsTruckTrooper6 : 1;
            /* 0x0164:9 */ unsigned int m_bIsCarDriver : 1;
            /* 0x0164:10 */ unsigned int m_bIsCarFrontPassenger : 1;
            /* 0x0164:11 */ unsigned int m_bIsCarBackPassenger1 : 1;
            /* 0x0164:12 */ unsigned int m_bIsCarBackPassenger2 : 1;
        };
    };
    /* 0x0168 */ float m_fMovementNoiseUpdateTimer;
    /* 0x016C */ float m_fMovementNoiseCooldownTimer;
    /* 0x0170 */ float m_fAIAnimTweenTime;
    /* 0x0174 */ unsigned int m_uDeadAnimHashID;
    /* 0x0178 */ Sniper2_ActorLoadout m_xActorLoadout;
    /* 0x01B8 */ unsigned int m_auCharacterSkinHashID[3];
    /* 0x01C4 */ unsigned int m_uFacialAnimFaceHash;
    /* 0x01C8 */ bool m_bInventoryFullAmmoInfo;
    /* 0x01C9 */ bool m_bInventoryFullHealthInfo;
    /* 0x01CA */ bool m_bIsInIncapacitatedState;
    /* 0x01CB */ bool m_bRestoreHealth;
    /* 0x01CC */ bool m_bInitHealthRestore;
    /* 0x01D0 */ SNIPER2_HEALTH_ITEM_TYPE m_eHealthType;
    /* 0x01D4 */ float m_fHealthRestoreAmount;
    /* 0x01D8 */ float m_fHealthRestoreTime;
    /* 0x01DC */ float m_fHealthTimer;
    /* 0x01E0 */ float m_fHealthAtRestore;
    /* 0x01E4 */ float m_fPreviousHealth;
    /* 0x01E8 */ float m_fTimeSinceLastDamage;
    /* 0x01EC */ float m_fLastDamageTimeThreshold;
    /* 0x01F0 */ float m_fHealthRegenRate;
    /* 0x01F4 */ float m_fInvulnerabilityTimer;
    /* 0x01F8 */ float m_fPostBulletCamInvulnerabilityTime;
    /* 0x01FC */ float m_fAIBecomeIncapacitatedProbability;
    /* 0x0200 */ float m_fAIIncapacitatedTime;
    /* 0x0204 */ float m_fMinDelayBeforeNewAIIncapacitated;
    /* 0x0208 */ float m_fAIIncapacitatedResusOnTheSpotProbability;
    /* 0x020C */ float m_fIncapacitatedTimer;
    /* 0x0210 */ float m_fIncapacitatedTime;
    /* 0x0214 */ unsigned int m_uResuscitationTarget;
    /* 0x0218 */ unsigned int m_uResuscitationSource;
    /* 0x021C */ float m_fResuscitationTimer;
    /* 0x0220 */ float m_fPostResuscitationDelay;
    /* 0x0224 */ float m_fAIResuscitationTime;
    /* 0x0228 */ float m_fPlayerResuscitationTime;
    /* 0x022C */ float m_fPlayerResuscitatedInvulnerabilityTime;
    /* 0x0230 */ unsigned int m_uPlayerInitialGS2Node;
    /* 0x0234 */ unsigned int m_uDefaultBehaviourID;
    /* 0x0238 */ bool m_bIsAISniper;
    /* 0x023C */ float m_fAINearMissTime;
    /* 0x0240 */ float m_fAINearMissTimer;
    /* 0x0244 */ float m_fAINearMissInitialDelayBeforeCrouch;
    /* 0x0248 */ float m_fAINearMissInitialDelayBeforeCrouchTimer;
    /* 0x024C */ float m_fAINearMissRemainCrouchedTime;
    /* 0x0250 */ float m_fAINearMissRemainCrouchedTimer;
    /* 0x0254 */ bool m_bAINearMissReturnToPreviousStance;
    /* 0x0258 */ float m_fForceStateTime;
    /* 0x025C */ float m_fRespawnTimer;
    /* 0x0260 */ unsigned int m_uLoudestSound;
    /* 0x0264 */ float m_fAllowedNoiseRange;
    /* 0x0268 */ bool m_bAllowAllSounds;
    /* 0x026C */ unsigned int m_uAnchorPointGuid;
    /* 0x0270 */ Asura_Vector_3 m_xCollisionEndPosition;
    /* 0x027C */ Asura_Vector_3 m_xCollisionStartPosition;
    /* 0x0290 */ Asura_OBB m_xCollisionOBB;
    /* 0x02E0 */ float m_fCollisionCheckSphereRadiusSQ;
    /* 0x02E4 */ unsigned int m_uOccupiedTurret;
    /* 0x02E8 */ unsigned int m_uVehicleGuid;
    /* 0x02EC */ bool m_bIsTrooperPassenger;
    /* 0x02F0 */ unsigned int m_uCurrentMarkupVolumeGuid;
    /* 0x02F4 */ unsigned int m_uDialogBlueprintHashID;
    /* 0x02F8 */ unsigned int m_uSpawnControllerGuid;
    /* 0x02FC */ Sniper2_ServerEntity_Actor::DialogueType m_eLastDialogueType;
    /* 0x0300 */ float m_fPlayerLightValue;
    /* 0x0304 */ float m_fPlayerLightHeadValue;
    /* 0x0308 */ float m_fPlayerLightChestValue;
    /* 0x030C */ float m_fPlayerLightThighValue;
    /* 0x0310 */ unsigned int m_uHatAttachmentHash;
    /* 0x0314 */ unsigned int m_uElementsBPHash;
    /* 0x0318 */ unsigned int m_uCorpseSearcher;
    /* 0x031C */ bool m_bUpdatingDeadPosition;
    /* 0x031D */ bool m_bSkipUpdatingCheck;
    /* 0x031E */ bool m_bDeadBodyHasBeenMoved;
    /* 0x031F */ bool m_bGS2CalledKill;
    /* 0x0320 */ bool m_bHasPlayedDeathDialogue;
    static Asura_DynamicBVH<Sniper2_ServerEntity_Actor> s_xBVH;
    static bool s_bBVHRefreshRequired;
    static Asura_ResizingMempool s_xBVHResultsMempool;
    static bool s_bDoGhostImage;
    static Asura_Hashed_List<Sniper2_ServerEntity_Actor> s_xList;
};
template <typename T> class Sniper2_EntityActorBVH_List_Callback;
// vtable: 0x019DDEDC
template <>
class Sniper2_EntityActorBVH_List_Callback<Sniper2_ServerEntity_Actor> {
public:
    // match: 0x0152CF00
    virtual ~Sniper2_EntityActorBVH_List_Callback() { m_xList.ClearList(); } // vtable +0x00
    // match: 0x0152CF70
    Asura_List<Sniper2_ServerEntity_Actor> &GetResults() { return m_xList; }
    // match: 0x0152DDC0
    bool ShouldStop() const { return false; }
protected:
    // match: 0x0152D4F0
    Sniper2_EntityActorBVH_List_Callback() {
        Asura_List<Sniper2_ServerEntity_Actor>::SetMemorySupplyFunction(Sniper2_ServerEntity_Actor::AllocateBVHResultsNode);
        Asura_List<Sniper2_ServerEntity_Actor>::SetMemoryReturnFunction(Sniper2_ServerEntity_Actor::DeallocateBVHResultsNode);
    }
    /* 0x0004 */ Asura_List<Sniper2_ServerEntity_Actor> m_xList;
};

template <typename T> class Sniper2_EntityActorBVH_AABB_List_Callback;
// vtable: 0x019DDED8
template <>
class Sniper2_EntityActorBVH_AABB_List_Callback<Sniper2_ServerEntity_Actor> : public Sniper2_EntityActorBVH_List_Callback<Sniper2_ServerEntity_Actor> {
public:
    // match: 0x0152CDF0
    Sniper2_EntityActorBVH_AABB_List_Callback(const Asura_Bounding_Box &xBB, unsigned int uIgnoreGuid)
        : m_xAABB(xBB), m_uIgnoreGuid(uIgnoreGuid)
    { }
    // match: 0x0152CEA0
    virtual ~Sniper2_EntityActorBVH_AABB_List_Callback() { }
    // match: 0x0152DD10
    void operator()(Sniper2_ServerEntity_Actor &xEntity)
    {
        if (xEntity.GetGuid() != m_uIgnoreGuid && xEntity.IsEntityActive()) {

            m_xList.AddToList(&xEntity, true);
        }
    }
protected:
    /* 0x0010 */ Asura_Bounding_Box m_xAABB;
    /* 0x0028 */ unsigned int m_uIgnoreGuid;
};
// match: 0x01579350
inline void Sniper2_ServerEntity_Actor::OnOutOfWorld()
{
    MakeDead();
}
