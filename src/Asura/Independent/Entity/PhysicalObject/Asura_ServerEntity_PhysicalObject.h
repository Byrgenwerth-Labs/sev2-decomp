#pragma once

#include "Entity/Asura_Entity.h"
#include "Physics/Asura_Physics_Object.h"
#include "Entity/PhysicalObject/Asura_Dynamic_Extents.h"
class ApplyForceMsg_ImpulseData;
class Asura_AI_NavConnection_Index;
class Asura_Any_Type;
class Asura_Blueprint;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_Collision_Object;
class Asura_Ent_Prop_Enumerator;
template <typename T> class Asura_Hashed_List;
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

// pdbx: 0x246D0, 148 bytes
class Asura_ServerEntity_PhysicalObject : virtual public Asura_Entity_Server {
public:
    typedef Asura_Entity_Server PARENT;
protected:
    Asura_ServerEntity_PhysicalObject(unsigned short usClassification, unsigned int uGuid);
    virtual ~Asura_ServerEntity_PhysicalObject();
public:
    bool IsDead() const;
    bool IsDestructible() const;
    void SetDestructible(bool bEnable);
    bool IsDamageable() const;
    virtual float GetHealth() const; // vtable +0x00
    void SetHealth(float fHealth);
    float GetMaxHealth() const;
    void SetMaxHealth(float fMax);
    bool HasSkin() const;
    unsigned int GetSkinID(unsigned int uIndex) const;
    unsigned int GetAnimID() const;
    void SetSkinAndAnimID(unsigned int uSkinID, unsigned int uAnimID);
    void SetSkinID(unsigned int uSkinID, unsigned int uIndex);
    int GetAnimFlags() const;
    void SetAnimFlags(int);
    bool GetMarkerLocationFromHash(const unsigned int uMarkerHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientMat, bool bUseWorldSpace, int iAttachmentID, bool bUseCachedData) const;
    unsigned int GetPhysicalObjectFlags() const;
    void SetPhysicalObjectFlags(unsigned int uFlags);
    bool ShouldBeMergedWithEnvironment() const;
    bool IsMergedWithEnvironment() const;
    bool IsMergedWithSkybox() const;
    bool IsMergedWithInstances() const;
    bool IsIgnoreForLOS() const;
    bool HasIgnoreForPhysicsFlag() const;
    void SetIgnoreForPhysicsFlag(bool bSet);
    void SetBlockNavDataGenerationFlag(bool bBlock);
    bool HasBlockNavDataGenerationFlag() const;
    bool HasBlockWaypointLinksFlag() const;
    void SetBlockWaypointLinksFlag(bool bBlock);
    void SetAttachedWithPhysicsFlag(bool bAttachWithPhysics);
    bool HasAttachedWithPhysicsFlag() const;
    Asura_Physics_Object::COLLISION_PROXY GetCollisionProxy() const;
    void SetCollisionProxy(Asura_Physics_Object::COLLISION_PROXY eProxy);
    // match: 0x00E3F510
    float GetGravityScale() const { return !m_pxDynamicObject ? 1.0f : m_pxDynamicObject->GetGravityScale(); }
    // match: 0x00E3FDC0
    void SetGravityScale(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetGravityScale(fValue); } }
    // match: 0x00E3F5A0
    float GetElasticity() const { return !m_pxDynamicObject ? 1.0f : m_pxDynamicObject->GetElasticity(); }
    // match: 0x00E3FE30
    void SetElasticity(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetElasticity(fValue); } }
    // match: 0x00E3F630
    float GetFriction() const { return !m_pxDynamicObject ? 0.2f : m_pxDynamicObject->GetFriction(); }
    // match: 0x00E3FEA0
    void SetFriction(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetFriction(fValue); } }
    // match: 0x00E3F6C0
    float GetDrag() const { return !m_pxDynamicObject ? 0.001f : m_pxDynamicObject->GetDrag(); }
    // match: 0x00E3FF10
    void SetDrag(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetDrag(fValue); } }
    // match: 0x00E3F750
    float GetAngularDrag() const { return !m_pxDynamicObject ? 0.01f : m_pxDynamicObject->GetAngularDrag(); }
    // match: 0x00E3FF80
    void SetAngularDrag(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetAngularDrag(fValue); } }
    // match: 0x00E3F7E0
    float GetInvMass(bool bReturnEffectiveValue) const { return !m_pxDynamicObject ? 1.0f : m_pxDynamicObject->GetInvMass(bReturnEffectiveValue); }
    // match: 0x00E3FFF0
    void SetInvMass(const float fValue) { if (m_pxDynamicObject) { m_pxDynamicObject->SetInvMass(fValue); } }
    void SetOnlyCollideWithEnvironmentAndStaticObjects(bool bNewSetting);
    bool IsOnlyCollideWithEnvironmentAndStaticObjects() const;
    bool ShouldReactToEnvironmentCollisions() const;
    void SetShouldReactToEnvironmentCollisions(bool bIgnore);
    bool ShouldReactToObjectCollisions() const;
    void SetShouldReactToObjectCollisions(bool bIgnore);
    void ForceClientUpdate();
    virtual bool IsBaseOrDerivativeOf(unsigned short usClassification) const;
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const;
    virtual bool SetProperty(const unsigned int uProperty, const Asura_Any_Type &xValueToSet, const Asura_Any_Type &xAdditionalData);
    static bool WaypointLinkBlockCalculationsInitialised();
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
    virtual const Asura_Vector_3 &GetPosition() const; // vtable +0x0C
    virtual const Asura_Matrix_3x3 &GetOrientation() const; // vtable +0x10
    virtual const Asura_Vector_3 &GetImpulse() const; // vtable +0x14
    virtual void SetLinImpulse(const Asura_Vector_3 &xImpulse); // vtable +0x18
    virtual const Asura_Vector_3 &GetVelocity() const; // vtable +0x1C
    virtual void SetLinVelocity(const Asura_Vector_3 &xVelocity); // vtable +0x20
    virtual void GetAngVelocity(Asura_Vector_3 &xAng) const; // vtable +0x24
    virtual void SetAngVelocity(const Asura_Vector_3 &xAngVelocity); // vtable +0x28
    const Asura_Collision_Object *GetCollisionObject() const;
    const Asura_Bounding_Box *GetBB() const;
    bool HasPhysicsObject() const;
    void SetPhysicsObjectIgnore(const bool bSet);
    bool IsPhysicsObjectIgnored() const;
    void SetPhysicsObjectHandleToIgnore(const int xHandle);















































































































































    // match: 0x00DCBC40
    int GetPhysicsObjectHandle() const { return m_pxDynamicObject ? m_pxDynamicObject->GetHandle() : -1; }
    void SleepPhysicsObject();
    ASURA_PHYSICS_OBJECT_TYPE GetPhysicsObjectType() const;
    void ChangePhysicsObjectType(ASURA_PHYSICS_OBJECT_TYPE eType, bool bPreserveVelocity);
    void SetPhysicsObjectCollisionObject(int iActorBBIndex);
    void SetPhysicsObjectCollisionProxy(Asura_Physics_Object::COLLISION_PROXY);
    void SetPhysicsObjectAxisConstraint(Asura_Physics_Object::AXIS_CONSTRAINT_ID);
    virtual void SetPosition(const Asura_Vector_3 &xPosition); // vtable +0x2C
    void InitialisePosition(const Asura_Vector_3 &xInitialPosition);
    virtual void SetOrientation(const Asura_Matrix_3x3 &xOrientation); // vtable +0x30
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients); // vtable +0x34
    int GetBBIndex() const;
    void SetBBIndex(int iIndex);
    float GetAnimTimer() const;
    void SetAnimTimer(float fTimer);
    float GetAnimEndTime() const;
    Axon_Brain *GetBrain() const;
    virtual void CreateAndInitialiseBrain(); // vtable +0x38
    virtual void ShutdownAndDestroyBrain(); // vtable +0x3C
    void TakeDamage(float fDamage);
    virtual void PostLoadInitialise();
    virtual void PostSpawnInitialise(const unsigned int uSpawnController, const unsigned int uSpawnPoint); // vtable +0x40
    virtual void Update();
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual bool CanBeSavedToChunk() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    static void DoRenderAIControlledDebugInfo();
    virtual void RenderDebugInfo();
    virtual void MakeDead(); // vtable +0x44
    void PlayDialogue(const unsigned int uDialogueHash, bool bForcePlay);
    void PlaySoundEvent(const unsigned int uSoundEventHash);
    virtual bool LOSTest(const Asura_LOS_InputData *pxInputData, Asura_LOS_OutputData *pxOutputData) const; // vtable +0x48
    unsigned char GetTextureAnimSequence() const;
    short GetTextureAnimSpeed_Short() const;
    virtual void ForceUpdateMessage(); // vtable +0x4C
    void HideForCutscene(bool bHide);
    bool LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, const bool bWithPhysics);
    bool LinkToParent(const unsigned int uParentGuid, const Asura_Vector_3 &xBoneRelativePos, const Asura_Quat &xBoneRelativeOri, const unsigned int uBoneID, const unsigned int uUniqueID);
    bool LinkToParent(const unsigned int uParentGuid, const unsigned int uMarkerHash, const unsigned int uBoneID, const Asura_Vector_3 &xPosition);
    bool UnlinkFromParent();
    unsigned int GetParentGuid() const;
    unsigned int GetParentMarkerHashID() const;
    ASURA_PHYSICS_OBJECT_TYPE GetPhysicsTypeBeforeAttach() const;
    bool IsPhysicsObjectIgnoredByDeactivate() const;
    void SetPhysicsObjectIgnoredByDeactivate(bool);
    virtual void OnApplyLinearImpulseFromMsg(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, unsigned int uFromGuid); // vtable +0x50
    virtual void ApplyImpulse(const Asura_Vector_3 &xImpulse, bool bIgnoreMass); // vtable +0x58
    virtual void ApplyImpulse(const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass); // vtable +0x54
    float CalculateSquaredDistanceTo(const Asura_Vector_3 &xPosition) const;
    virtual bool CanDataUpdateBeCulledByNetMsgSystemLodding() const; // vtable +0x5C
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
    virtual void HandleHideForCutscene(bool bHide); // vtable +0x68
    virtual Axon_Brain *CreateBrain(); // vtable +0x6C
    virtual void DestroyBrain(Axon_Brain *pxBrain); // vtable +0x70
    void SetBrainInterface(Axon_Brain_OwnerInterface *pxInterface);
    Axon_Brain_OwnerInterface *GetBrainInterface();
    void SetBrainActive(const bool bActive);
    void SetBrainPaused(const bool bPaused);
    virtual bool CanActivateBrain() const; // vtable +0x74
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
    static Asura_ServerEntity_PhysicalObject *FindEntity(unsigned int uGuid);
    static const Asura_Hashed_List<Asura_ServerEntity_PhysicalObject> *GetList();
    static void ResetAllCollisionObjects();
private:
    static Asura_Hashed_List<Asura_ServerEntity_PhysicalObject> s_xList;
    static const unsigned int uCURRENT_CHUNK_VERSION;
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
    void FillPhysical(const Asura_ServerEntity_PhysicalObject *pxObject);
    static bool RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification);
    static void RegisterFields(Asura_NetMsg *pxNetMsg);
    static unsigned char GetNumFields();
    static void SetHealthFieldAccuracy(unsigned int uBits, float fMin, float fMax, float fChangeThreshold);
    static unsigned int s_uHealthBits;
    static float s_fHealthMin;
    static float s_fHealthMax;
    static float s_fHealthChangeThreshold;
};

// pdbx: 0x6F92, 8 bytes
class Asura_Message_PhysicalObject_LinkToParent {
public:
    void SetParentGuid(const unsigned int uGuid);
    unsigned int GetParentGuid() const;
    void SetMarkerHash(const unsigned int uHash);
    unsigned int GetMarkerHash() const;
private:
    /* 0x0000 */ unsigned int m_uParentGuid;
    /* 0x0004 */ unsigned int m_uMarkerHash;
    Asura_Message_PhysicalObject_LinkToParent &operator=(const Asura_Message_PhysicalObject_LinkToParent &);
};

// pdbx: 0x6FA5, 36 bytes
class Asura_Message_PhysicalObject_LinkToParentBoneRelative {
public:
    void SetParentGuid(const unsigned int uGuid);
    unsigned int GetParentGuid() const;
    void SetBoneID(const unsigned int uBoneID);
    unsigned int GetBoneID() const;
    void SetPosition(const Asura_Vector_3 &xPostion);
    const Asura_Vector_3 &GetPosition() const;
    void SetOrientation(const Asura_Quat &xOrientation);
    const Asura_Quat &GetOrientation() const;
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
    void SetParentGuid(const unsigned int uGuid);
    unsigned int GetParentGuid() const;
    void SetMarkerHash(const unsigned int uHash);
    unsigned int GetMarkerHash() const;
    void SetBoneID(const unsigned int uBoneID);
    unsigned int GetBoneID() const;
    void SetPosition(const Asura_Vector_3 &xPositiion);
    const Asura_Vector_3 &GetPosition() const;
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
    void SetUniqueID(const unsigned int uUniqueID);
    unsigned int GetUniqueID() const;
private:
    /* 0x0024 */ unsigned int m_uUniqueID;
    Asura_Message_PhysicalObject_LinkToParentBoneRelativeExtended &operator=(const Asura_Message_PhysicalObject_LinkToParentBoneRelativeExtended &);
};

// pdbx: 0x246D4, 8 bytes
class Asura_Message_PlayDialogueEvent {
public:
    unsigned int GetDialogueHashID() const;
    void SetDialogueHashID(unsigned int uHash);
    bool GetForcePlay() const;
    void SetForcePlay(bool bVal);
private:
    Asura_Message_PlayDialogueEvent();
    Asura_Message_PlayDialogueEvent(const Asura_Message_PlayDialogueEvent &);
    ~Asura_Message_PlayDialogueEvent();
    Asura_Message_PlayDialogueEvent &operator=(const Asura_Message_PlayDialogueEvent &);
    /* 0x0000 */ unsigned int m_uDialogueHashID;
    /* 0x0004 */ bool m_bForcePlay;
};















































// match: 0x00CAC530
inline const Asura_Hashed_List<Asura_ServerEntity_PhysicalObject> *Asura_ServerEntity_PhysicalObject::GetList()
{
    return &Asura_ServerEntity_PhysicalObject::s_xList;
}

// match: 0x00E1E320
inline unsigned int Asura_ServerEntity_PhysicalObject::GetSkinID(unsigned int uIndex) const { return m_auSkinID[uIndex]; }
