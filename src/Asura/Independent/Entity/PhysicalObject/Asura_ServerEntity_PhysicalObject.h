#pragma once

#include "Entity/Asura_Entity.h"
#include "Physics/Asura_Physics_Object.h"
#include "Entity/PhysicalObject/Asura_Dynamic_Extents.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Core/Asura_HashedList.h"
class ApplyForceMsg_ImpulseData;
class Asura_AI_NavConnection_Index;
class Asura_Any_Type;
class Asura_Blueprint;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Ent_Prop_Enumerator;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Message_PhysicalObject_ChangeAnimation;
class Asura_NetMsg;
struct Asura_PhysicalObjectCustomEvent;
class Asura_Quat;
class Asura_Vector_3;
class Axon_Brain;
class Axon_Brain_OwnerInterface;


























































// vtable: 0x019524D0
// vtable: 0x01952568
// pdbx: 0x246D0, 148 bytes
class Asura_ServerEntity_PhysicalObject : virtual public Asura_Entity_Server {
public:
    typedef Asura_Entity_Server PARENT;
protected:
    Asura_ServerEntity_PhysicalObject(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_PhysicalObject();
public:
    friend class Sniper2_ServerVehicle_Tank; // guess: Sniper2_ServerVehicle_Tank::KillPassengers (0x015EA010 +0x0075) writes the private m_bIsDestructible; the PDB records no friends
    friend class Sniper2_ServerEntity_Vehicle; // guess: Sniper2_ServerEntity_Vehicle::KillPassengers (0x015E0540) writes the private m_bIsDestructible; the PDB records no friends
    // match: 0x00DE6FA0
    bool IsDead() const { return m_fHealth <= 0.0f; }
    bool IsDestructible() const { return m_bIsDestructible; } // match: 0x00E37680
    void SetDestructible(bool bEnable) { m_bIsDestructible = bEnable; } // match: 0x00E334A0
    bool IsDamageable() const { return IsDestructible() && !IsDead() && !IsDestroyed(); } // match: 0x00E375D0
    // match: 0x00E2B490
    virtual float GetHealth() const { return m_fHealth; } // vtable +0x00
    void SetHealth(float fHealth);
    // match: 0x00E33500
    float GetMaxHealth() const { return m_fMaxHealth; }
    void SetMaxHealth(float fMax) { m_fMaxHealth = fMax; } // match: 0x01579140
    bool HasSkin() const;

    // match: 0x00E1E320
    unsigned int GetSkinID(unsigned int uIndex) const { return m_auSkinID[uIndex]; }
    unsigned int GetAnimID() const { return m_uAnimID; } // match: 0x00E2FBA0
    // match: 0x00E41A90
    void SetSkinAndAnimID(unsigned int uSkinID, unsigned int uAnimID)
    {
        m_auSkinID[0] = uSkinID;
        m_uAnimID = uAnimID;
        ResetCollisionObject();
    }
    // match: 0x015C6660
    void SetSkinID(unsigned int uSkinID, unsigned int uIndex)
    {
        ASURA_ASSERT(uIndex<ASURA_ANIMATION_SKIN_COUNT, "Invalid skin index");
        m_auSkinID[uIndex] = uSkinID;
        if (uIndex == 0)
        {
            ResetCollisionObject();
        }
    }
    // match: 0x00E2FBE0
    int GetAnimFlags() const { return !m_uAnimID ? 0 : m_iAnimFlags; }
    void SetAnimFlags(int iFlags);
    bool GetMarkerLocationFromHash(const unsigned int uMarkerHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientMat, bool bUseWorldSpace, int iAttachmentID, bool bUseCachedData) const;











    // match: 0x00E2FC50
    unsigned int GetPhysicalObjectFlags() const { return m_uPhysicalObjectFlags; }
    void SetPhysicalObjectFlags(unsigned int uFlags);
    bool ShouldBeMergedWithEnvironment() const;
    // match: 0x00E38100
    bool IsMergedWithEnvironment() const { return (m_uPhysicalObjectFlags & 0x10) != 0; }
    // match: 0x00E38150
    bool IsMergedWithSkybox() const { return (m_uPhysicalObjectFlags & 0x80) != 0; }
    bool IsMergedWithInstances() const { return (m_uPhysicalObjectFlags & 0x400) != 0; } // match: 0x00E3B920
    bool IsIgnoreForLOS() const { return (m_uPhysicalObjectFlags & 0x1000) != 0; } // match: 0x00E3B970


    // match: 0x00E381A0
    bool HasIgnoreForPhysicsFlag() const { return (m_uPhysicalObjectFlags & 0x4) != 0; }
    void SetIgnoreForPhysicsFlag(bool bSet);
    void SetBlockNavDataGenerationFlag(bool bBlock);
    bool HasBlockNavDataGenerationFlag() const;

    // match: 0x00E390B0
    bool HasBlockWaypointLinksFlag() const { return (m_uPhysicalObjectFlags & 0x200) != 0; }
    void SetBlockWaypointLinksFlag(bool bBlock);
    void SetAttachedWithPhysicsFlag(bool bAttachWithPhysics);
    // match: 0x00E34770
    bool HasAttachedWithPhysicsFlag() const { return (m_uPhysicalObjectFlags & 0x4000) != 0; }
    // match: 0x00E2AF50
    Asura_Physics_Object::COLLISION_PROXY GetCollisionProxy() const { return !m_pxDynamicObject ? Asura_Physics_Object::COLLISION_PROXY_OBB : m_pxDynamicObject->GetCollisionProxy(); }
    void SetCollisionProxy(Asura_Physics_Object::COLLISION_PROXY eProxy) { if (m_pxDynamicObject) { m_pxDynamicObject->SetCollisionProxy(eProxy); } } // match: 0x00E2F750
    // match: 0x00E3F510
    float GetGravityScale() const { return !m_pxDynamicObject ? 1.0f : m_pxDynamicObject->GetGravityScale(); }
    void SetGravityScale(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetGravityScale(fValue); } } // match: 0x00E3FDC0
    // match: 0x00E3F5A0
    float GetElasticity() const { return !m_pxDynamicObject ? 1.0f : m_pxDynamicObject->GetElasticity(); }
    void SetElasticity(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetElasticity(fValue); } } // match: 0x00E3FE30
    // match: 0x00E3F630
    float GetFriction() const { return !m_pxDynamicObject ? 0.2f : m_pxDynamicObject->GetFriction(); }
    void SetFriction(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetFriction(fValue); } } // match: 0x00E3FEA0
    // match: 0x00E3F6C0
    float GetDrag() const { return !m_pxDynamicObject ? 0.001f : m_pxDynamicObject->GetDrag(); }
    void SetDrag(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetDrag(fValue); } } // match: 0x00E3FF10
    // match: 0x00E3F750
    float GetAngularDrag() const { return !m_pxDynamicObject ? 0.01f : m_pxDynamicObject->GetAngularDrag(); }
    void SetAngularDrag(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetAngularDrag(fValue); } } // match: 0x00E3FF80
    // match: 0x00E3F7E0
    float GetInvMass(bool bReturnEffectiveValue) const { return !m_pxDynamicObject ? 1.0f : m_pxDynamicObject->GetInvMass(bReturnEffectiveValue); }
    void SetInvMass(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetInvMass(fValue); } } // match: 0x00E3FFF0
    // match: 0x00E2AD50
    void SetOnlyCollideWithEnvironmentAndStaticObjects(bool bNewSetting) { if (m_pxDynamicObject) { m_pxDynamicObject->SetOnlyCollideWithEnvironmentAndStaticObjects(bNewSetting); } }
    bool IsOnlyCollideWithEnvironmentAndStaticObjects() const;
    bool ShouldReactToEnvironmentCollisions() const;
    // match: 0x00E2A970
    void SetShouldReactToEnvironmentCollisions(bool bIgnore) { if (m_pxDynamicObject) { m_pxDynamicObject->SetShouldReactToEnvironmentCollisions(bIgnore); } }
    // match: 0x00E2AA40
    bool ShouldReactToObjectCollisions() const { return m_pxDynamicObject && m_pxDynamicObject->ShouldReactToObjectCollisions(); }
    void SetShouldReactToObjectCollisions(bool bIgnore) { if (m_pxDynamicObject) { m_pxDynamicObject->SetShouldReactToObjectCollisions(bIgnore); } } // match: 0x00E2AB30
    void ForceClientUpdate();
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData);







    // match: 0x00E38A30
    static bool WaypointLinkBlockCalculationsInitialised() { return s_pxLinksToBlock != NULL; }
    static void InitialiseWaypointLinkBlockCalculations();
    static void ShutdownWaypointLinkBlockCalculations();
    static void CalculateWaypointLinkBlocksForAllPhysicalObjects();
    virtual bool CalculateWaypointLinkBlocks(); // vtable +0x04
    virtual void UpdateWaypointLinkBlocks(const bool bForceRemoval); // vtable +0x08
    bool DiscardWaypointLinkBlockInformation();
    unsigned int GetNumLinksToBlock() const;
    bool HasBlockedLinks() const;
    void ChangeAnim(const Asura_Message_PhysicalObject_ChangeAnimation *pxData);
    void CreateAttachment(const unsigned int uBlueprintID, const unsigned int uMarkerID) const;
    void DestroyAttachment(const unsigned int uAttachmentID) const;
    void DetachAttachment(const unsigned int uAttachmentID) const;
    void HideAttachment(const unsigned int uAttachmentID) const;
    void UnhideAttachment(const unsigned int uAttachmentID) const;
    void ChangeAttachmentState(unsigned int uAttachmentID, unsigned int uStateID) const;
    bool HasSkinOrHierarchy() const;















    // match: 0x00E2B4D0
    virtual const Asura_Vector_3 &GetPosition() const { return m_pxDynamicObject ? m_pxDynamicObject->GetPosition() : Asura_Maths::ZeroVector3; } // vtable +0x0C
    virtual const Asura_Matrix_3x3 &GetOrientation() const { return m_pxDynamicObject ? m_pxDynamicObject->GetOrientation() : Asura_Maths::IdentityMatrix3x3; } // match: 0x00E2B560 // vtable +0x10
    // match: 0x00E2B5F0
    virtual const Asura_Vector_3 &GetImpulse() const { return m_pxDynamicObject ? m_pxDynamicObject->GetLinImpulse() : Asura_Maths::ZeroVector3; } // vtable +0x14
    virtual void SetLinImpulse(const Asura_Vector_3 &xImpulse) { if (m_pxDynamicObject) { m_pxDynamicObject->SetLinImpulse(xImpulse); } } // match: 0x00E2B680 // vtable +0x18
    virtual const Asura_Vector_3 &GetVelocity() const { return m_pxDynamicObject ? m_pxDynamicObject->GetLinVelocity() : Asura_Maths::ZeroVector3; } // match: 0x00E2B750 // vtable +0x1C
    virtual void SetLinVelocity(const Asura_Vector_3 &xVelocity) { if (m_pxDynamicObject) { m_pxDynamicObject->SetLinVelocity(xVelocity); } } // match: 0x00E2B830 // vtable +0x20
    // match: 0x00E2B8A0
    virtual void GetAngVelocity(Asura_Vector_3 &xAng) const { // vtable +0x24
        if (m_pxDynamicObject)
        {
            Asura_Vector_3 xLin;
            m_pxDynamicObject->GetVelocities(xLin, xAng);
        }
        else
        {
            xAng = Asura_Maths::ZeroVector3;
        }
    }
    virtual void SetAngVelocity(const Asura_Vector_3 &xAngVelocity) { if (m_pxDynamicObject) { m_pxDynamicObject->SetAngVelocity(xAngVelocity); } } // match: 0x00E2B960 // vtable +0x28

    // match: 0x00E29E10
    const Asura_Collision_Object *GetCollisionObject() const { return m_pxDynamicObject ? m_pxDynamicObject->GetCollisionObject() : NULL; }
    // match: 0x00E29D80
    const Asura_Bounding_Box *GetBB() const
    {
        const Asura_Collision_Object *pxCollisionObj = GetCollisionObject();
        return pxCollisionObj ? &pxCollisionObj->GetBoundingBox() : NULL;
    }
    // match: 0x00E337E0
    bool HasPhysicsObject() const { return m_pxDynamicObject != NULL; }
    void SetPhysicsObjectIgnore(const bool bSet) { if (m_pxDynamicObject) { m_pxDynamicObject->SetIgnore(bSet); } } // match: 0x00E3A8E0
    bool IsPhysicsObjectIgnored() const { return m_pxDynamicObject ? m_pxDynamicObject->IsIgnore() : true; } // match: 0x00E39B30
    void SetPhysicsObjectHandleToIgnore(const int xHandle) { if (m_pxDynamicObject) { m_pxDynamicObject->SetHandleToIgnore(xHandle); } } // match: 0x00E171A0
    // match: 0x00DCBC40
    int GetPhysicsObjectHandle() const { return m_pxDynamicObject ? m_pxDynamicObject->GetHandle() : -1; }
    void SleepPhysicsObject();




    // match: 0x00E2AC00
    ASURA_PHYSICS_OBJECT_TYPE GetPhysicsObjectType() const { return m_pxDynamicObject ? m_pxDynamicObject->GetType() : NUM_ASURA_PHYSICS_OBJECT_TYPES; }
    void ChangePhysicsObjectType(ASURA_PHYSICS_OBJECT_TYPE eType, bool bPreserveVelocity);
    void SetPhysicsObjectCollisionObject(int iActorBBIndex);
    void SetPhysicsObjectCollisionProxy(Asura_Physics_Object::COLLISION_PROXY);
    void SetPhysicsObjectAxisConstraint(Asura_Physics_Object::AXIS_CONSTRAINT_ID);






    // match: 0x00E2B9D0
    virtual void SetPosition(const Asura_Vector_3 &xPosition) { if (m_pxDynamicObject) { m_pxDynamicObject->SetPosition(xPosition); } } // vtable +0x2C
    void InitialisePosition(const Asura_Vector_3 &xInitialPosition);


    // match: 0x00E2BA40
    virtual void SetOrientation(const Asura_Matrix_3x3 &xOrientation) { if (m_pxDynamicObject) { m_pxDynamicObject->SetOrientation(xOrientation, false); } } // vtable +0x30
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients); // vtable +0x34



    // match: 0x00E34DF0
    int GetBBIndex() const { return m_iBBIndex; }
    void SetBBIndex(int iIndex);

    // match: 0x00E2FC90
    float GetAnimTimer() const { return m_fAnimTimer; }
    void SetAnimTimer(float fTimer) { m_fAnimTimer = fTimer; } // match: 0x00E41B00
    // match: 0x00E2FCD0
    float GetAnimEndTime() const { return m_fAnimEndTime; }
    // match: 0x00DEDEE0
    Axon_Brain *GetBrain() const { return m_pxBrain; }
    virtual void CreateAndInitialiseBrain(); // vtable +0x38
    virtual void ShutdownAndDestroyBrain(); // vtable +0x3C
    void TakeDamage(float fDamage);
    virtual void PostLoadInitialise();

    // match: 0x00E2BAB0
    virtual void PostSpawnInitialise(const unsigned int uSpawnController, const unsigned int uSpawnPoint) {} // vtable +0x40
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);

    // match: 0x00E31F20
    virtual bool CanBeSavedToChunk() const { return true; }
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    static void DoRenderAIControlledDebugInfo();
    virtual void RenderDebugInfo();
    virtual void MakeDead(); // vtable +0x44
    void PlayDialogue(const unsigned int uDialogueHash, bool bForcePlay);
    void PlaySoundEvent(const unsigned int uSoundEventHash);
    virtual bool LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData) const; // vtable +0x48
























    // match: 0x00E2FD10
    unsigned char GetTextureAnimSequence() const { return m_ucTextureAnimationSequence; }
    short GetTextureAnimSpeed_Short() const { return m_sTextureAnimationSpeed; } // match: 0x00E2FD50
    // match: 0x00E2BAF0
    virtual void ForceUpdateMessage() {} // vtable +0x4C
    void HideForCutscene(bool bHide);
    bool LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, const bool bWithPhysics);
    bool LinkToParent(const unsigned int uParentGuid, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, const unsigned int uBoneID, const unsigned int uUniqueID);
    bool LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, const unsigned int uBoneID, const Asura_Vector_3 &xPosition);
    bool UnlinkFromParent();




    // match: 0x00D85080
    unsigned int GetParentGuid() const { return m_uParentGuid; }
    unsigned int GetParentMarkerHashID() const { return m_uParentMarkerHashID; } // match: 0x00E2FD90
    ASURA_PHYSICS_OBJECT_TYPE GetPhysicsTypeBeforeAttach() const;
    bool IsPhysicsObjectIgnoredByDeactivate() const;
    void SetPhysicsObjectIgnoredByDeactivate(bool);
    virtual void OnApplyLinearImpulseFromMsg(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, unsigned int uFromGuid); // vtable +0x50
    virtual void ApplyImpulse(const Asura_Vector_3 &xImpulse, bool bIgnoreMass); // vtable +0x58
    virtual void ApplyImpulse(const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass); // vtable +0x54







    // match: 0x00D901D0
    float CalculateSquaredDistanceTo(const Asura_Vector_3 &xPosition) const { Asura_Vector_3 xDistance = GetPosition() - xPosition; return xDistance.MagnitudeSquared(); }

    // match: 0x00E2BB30
    virtual bool CanDataUpdateBeCulledByNetMsgSystemLodding() const { return true; } // vtable +0x5C
    static bool GetEntityPositionFromPhysics(unsigned int uGuid, Asura_Vector_3 &xOutputPosition);
    static Asura_Entity *Create(const unsigned int uGuid);
protected:
    void TestForBlockedLinks(Asura_Physics_Object *pxPhysicsObject);
    static void AddWaypointToTest(const unsigned int uWaypointIndex);
    static bool AddLinkToBlock(const unsigned int uWPID, const unsigned int uLinkIndex);
    void BlockLinks(const bool bBlock);
    void ResetCollisionObject();
    virtual void SendOnDestructionMessages(); // vtable +0x60
    virtual void SendOnDeathMessages(); // vtable +0x64
    void SendOnHealthPercentMessages(const float fOldHealth, const float fNewHealth);
    virtual void PreDestructionShutdown();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual void OnStatusInitialsed(Asura_Entity::Status xNewStatus);
    virtual void OnStatusChanged(Asura_Entity::Status xOldStatus, Asura_Entity::Status xNewStatus);





























    // match: 0x00E2BB70
    virtual void HandleHideForCutscene(bool bHide) {} // vtable +0x68
    virtual Axon_Brain *CreateBrain(); // vtable +0x6C
    virtual void DestroyBrain(Axon_Brain *pxBrain); // vtable +0x70
    // match: 0x00E3AFB0
    void SetBrainInterface(Axon_Brain_OwnerInterface *pxInterface) { m_pxBrainInterface = pxInterface; }
    Axon_Brain_OwnerInterface *GetBrainInterface() { return m_pxBrainInterface; } // match: 0x00E3B000
    void SetBrainActive(const bool bActive);
    void SetBrainPaused(const bool bPaused);

    // match: 0x00E2BBB0
    virtual bool CanActivateBrain() const { return !IsDead(); } // vtable +0x74
    void SendBaseAttachmentMessage(const unsigned int uAttachmentID, const unsigned short uMessageID) const;
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    virtual void ProcessMessage_ApplyLinearImpulse(const Asura_Message *pxMessage); // vtable +0x78
    void ProcessMessage_TriggerEvent(const Asura_Message *pxMessage);
    void ConvertOldAnimFlags();
    /* 0x0008 */ Asura_Physics_Object *m_pxDynamicObject;
    /* 0x000C */ unsigned int m_uPhysicalObjectFlags;
    /* 0x0010 */ int m_iNumCustomEvents;
    /* 0x0014 */ Asura_PhysicalObjectCustomEvent *m_pxCustomEvents;
private:
    /* 0x0018 */ unsigned int m_auSkinID[3];
    /* 0x0024 */ unsigned int m_uAnimID;
    /* 0x0028 */ int m_iAnimFlags;
    /* 0x002C */ float m_fAnimTimer;
    /* 0x0030 */ float m_fAnimEndTime;
    /* 0x0034 */ float m_fHealth;
    /* 0x0038 */ float m_fMaxHealth;
    /* 0x003C */ int m_iBBIndex;
    /* 0x0040 */ unsigned int m_uParentGuid;
    /* 0x0044 */ unsigned int m_uParentMarkerHashID;
    /* 0x0048 */ ASURA_PHYSICS_OBJECT_TYPE m_ePhysicsTypeBeforeAttach;
    /* 0x004C */ short m_sTextureAnimationSpeed;
    /* 0x004E */ unsigned char m_ucTextureAnimationSequence;
protected:
    /* 0x0050 */ unsigned int m_uNumLinksToBlock;
    /* 0x0054 */ Asura_AI_NavConnection_Index *m_pxLinksToBlock;
private:
    union {
        /* 0x0058 */ unsigned int m_uFlags;
        struct {
            /* 0x0058:0 */ unsigned int m_bIsDestructible : 1;
            /* 0x0058:1 */ unsigned int m_bBlockedLinks : 1;
            /* 0x0058:2 */ unsigned int m_bPhysicsObjectIgnoredByDeactivate : 1;
            /* 0x0058:3 */ unsigned int m_bHasBrain : 1;
            /* 0x0058:4 */ unsigned int A_SE_PO_Unused : 28;
        };
    };
    /* 0x005C */ Axon_Brain_OwnerInterface *m_pxBrainInterface;
    /* 0x0060 */ Axon_Brain *m_pxBrain;
    /* 0x0064 */ Asura_Message *m_pxGS2SequenceMessage;
    static unsigned short *s_pusWaypoints;
    static unsigned int s_uWaypointArrayCapacity;
    static unsigned int s_uNumWaypoints;
    static Asura_AI_NavConnection_Index *s_pxLinksToBlock;
    static unsigned int s_uLinkArrayCapacity;
    static unsigned int s_uNumLinksToBlock;



public:


















































    // match: 0x00D2DB20
    static Asura_ServerEntity_PhysicalObject *FindEntity(unsigned int uGuid)
    {
        return s_xList.FindEntity(uGuid, true);
    }
    // match: 0x00CAC530
    static const Asura_Hashed_List<Asura_ServerEntity_PhysicalObject> *GetList() {
        return &Asura_ServerEntity_PhysicalObject::s_xList;
    }
    static void ResetAllCollisionObjects();
private:
    static Asura_Hashed_List<Asura_ServerEntity_PhysicalObject> s_xList;
    static const unsigned int uCURRENT_CHUNK_VERSION = 28;
};

















// pdbx: 0x6F86, 80 bytes
class Asura_Message_PhysicalObject_ClientUpdate {
public:
    /* 0x0000 */ Asura_Quat m_xOrientation;
    /* 0x0010 */ Asura_Vector_3 m_xPosition;
    /* 0x001C */ float m_fHealth;
    /* 0x0020 */ unsigned int m_auSkinID[3];
    /* 0x002C */ unsigned int m_uAnimID;
    /* 0x0030 */ int m_iAnimFlags;
    /* 0x0034 */ float m_fAnimTimer;
    /* 0x0038 */ float m_fAnimEndTime;
    /* 0x003C */ unsigned int m_uPhysicalObjectFlags;
    /* 0x0040 */ unsigned int m_uParentGuid;
    /* 0x0044 */ unsigned int m_uParentMarkerHashID;
    /* 0x0048 */ unsigned int m_uBlueprintHashID;
    /* 0x004C */ short m_sTextureAnimSpeed;
    /* 0x004E */ unsigned char m_ucTextureAnimSequence;

    // match: 0x00E2F9E0
    void FillPhysical(const Asura_ServerEntity_PhysicalObject *pxObject)
    {
        m_xOrientation.FromMatrix(pxObject->GetOrientation());
        m_xPosition = pxObject->GetPosition();
        m_fHealth = pxObject->GetHealth();
        m_uPhysicalObjectFlags = pxObject->GetPhysicalObjectFlags();
        for (int i = 0; i < 3; i++)
        {
            m_auSkinID[i] = pxObject->GetSkinID(i);
        }
        m_uAnimID = pxObject->GetAnimID();
        m_iAnimFlags = pxObject->GetAnimFlags();
        m_fAnimTimer = pxObject->GetAnimTimer();
        m_fAnimEndTime = pxObject->GetAnimEndTime();
        m_uParentGuid = pxObject->GetParentGuid();
        m_uParentMarkerHashID = pxObject->GetParentMarkerHashID();
        m_uBlueprintHashID = pxObject->GetBlueprintHashID();
        m_sTextureAnimSpeed = pxObject->GetTextureAnimSpeed_Short();
        m_ucTextureAnimSequence = pxObject->GetTextureAnimSequence();
    }
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);


    // match: 0x00E3BB30
    static unsigned char GetNumFields() { return 16; }
    static void SetHealthFieldAccuracy(unsigned int uBits, float fMin, float fMax, float fChangeThreshold);
    static unsigned int s_uHealthBits;
    static float s_fHealthMin;
    static float s_fHealthMax;
    static float s_fHealthChangeThreshold;
};







































// pdbx: 0x6F92, 8 bytes
class Asura_Message_PhysicalObject_LinkToParent {
public:

    // match: 0x00E3C360
    void SetParentGuid(const unsigned int uGuid) { m_uParentGuid = uGuid; }
    unsigned int GetParentGuid() const { return m_uParentGuid; } // match: 0x00E127E0
    // match: 0x00E3C3B0
    void SetMarkerHash(const unsigned int uHash) { m_uMarkerHash = uHash; }
    unsigned int GetMarkerHash() const { return m_uMarkerHash; } // match: 0x00E12820
private:
    /* 0x0000 */ unsigned int m_uParentGuid;
    /* 0x0004 */ unsigned int m_uMarkerHash;
    Asura_Message_PhysicalObject_LinkToParent &operator=(const Asura_Message_PhysicalObject_LinkToParent &);
};















// pdbx: 0x6FA5, 36 bytes
class Asura_Message_PhysicalObject_LinkToParentBoneRelative {
public:

    // match: 0x00E3C700
    void SetParentGuid(const unsigned int uGuid) { m_uParentGuid = uGuid; }
    unsigned int GetParentGuid() const { return m_uParentGuid; } // match: 0x00E12860
    // match: 0x00E3C750
    void SetBoneID(const unsigned int uBoneID) { m_uBoneID = uBoneID; }
    unsigned int GetBoneID() const { return m_uBoneID; } // match: 0x00E128A0
    // match: 0x00E3C7A0
    void SetPosition(const Asura_Vector_3 &xPostion) { m_xPosition = xPostion; }
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; } // match: 0x00E128E0
    // match: 0x00E3C800
    void SetOrientation(const Asura_Quat &xOrientation) { m_xOrientation = xOrientation; }
    const Asura_Quat &GetOrientation() const { return m_xOrientation; } // match: 0x00E12920
private:
    /* 0x0000 */ unsigned int m_uParentGuid;
    /* 0x0004 */ unsigned int m_uBoneID;
    /* 0x0008 */ Asura_Vector_3 m_xPosition;
    /* 0x0014 */ Asura_Quat m_xOrientation;
    Asura_Message_PhysicalObject_LinkToParentBoneRelative &operator=(const Asura_Message_PhysicalObject_LinkToParentBoneRelative &);
};











// pdbx: 0x6FB6, 24 bytes
class Asura_Message_PhysicalObject_LinkToParentSticky {
public:
    // match: 0x00E3CB40
    void SetParentGuid(const unsigned int uGuid) { m_uParentGuid = uGuid; }
    unsigned int GetParentGuid() const { return m_uParentGuid; } // match: 0x00E12960
    // match: 0x00E3CB90
    void SetMarkerHash(const unsigned int uHash) { m_uMarkerHash = uHash; }
    unsigned int GetMarkerHash() const { return m_uMarkerHash; } // match: 0x00E129A0
    // match: 0x00E3CBE0
    void SetBoneID(const unsigned int uBoneID) { m_uBoneID = uBoneID; }
    unsigned int GetBoneID() const { return m_uBoneID; } // match: 0x00E129E0
    // match: 0x00E3CC30
    void SetPosition(const Asura_Vector_3 &xPositiion) { m_xPosition = xPositiion; }
    const Asura_Vector_3 &GetPosition() const { return m_xPosition; } // match: 0x00E12A20
private:
    /* 0x0000 */ unsigned int m_uParentGuid;
    /* 0x0004 */ unsigned int m_uMarkerHash;
    /* 0x0008 */ unsigned int m_uBoneID;
    /* 0x000C */ Asura_Vector_3 m_xPosition;
    Asura_Message_PhysicalObject_LinkToParentSticky &operator=(const Asura_Message_PhysicalObject_LinkToParentSticky &);
};












// pdbx: 0x6FC5, 40 bytes
class Asura_Message_PhysicalObject_LinkToParentBoneRelativeExtended : public Asura_Message_PhysicalObject_LinkToParentBoneRelative {
public:
    // match: 0x00E3C860
    void SetUniqueID(const unsigned int uUniqueID) { m_uUniqueID = uUniqueID; }
    unsigned int GetUniqueID() const { return m_uUniqueID; } // match: 0x00E12A60
private:
    /* 0x0024 */ unsigned int m_uUniqueID;
    Asura_Message_PhysicalObject_LinkToParentBoneRelativeExtended &operator=(const Asura_Message_PhysicalObject_LinkToParentBoneRelativeExtended &);
};




// pdbx: 0x246D4, 8 bytes
class Asura_Message_PlayDialogueEvent {
public:
    // match: 0x00E12AA0
    unsigned int GetDialogueHashID() const { return m_uDialogueHashID; }
    void SetDialogueHashID(unsigned int uHash) { m_uDialogueHashID = uHash; } // match: 0x00E37EB0
    // match: 0x00E12AE0
    bool GetForcePlay() const { return m_bForcePlay; }
    void SetForcePlay(bool bVal) { m_bForcePlay = bVal; } // match: 0x00E37F00
private:
    Asura_Message_PlayDialogueEvent();
    Asura_Message_PlayDialogueEvent(const Asura_Message_PlayDialogueEvent &);
    ~Asura_Message_PlayDialogueEvent();
    Asura_Message_PlayDialogueEvent &operator=(const Asura_Message_PlayDialogueEvent &);
    /* 0x0000 */ unsigned int m_uDialogueHashID;
    /* 0x0004 */ bool m_bForcePlay;
};
