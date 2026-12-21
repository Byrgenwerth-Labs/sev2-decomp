#pragma once

#include "AI/Asura_AI_Navigation.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Core/Events/Asura_EventContext.h"
#include "Entity/Asura_Entity.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/Container/Asura_ServerContainerInstance.h"

class ApplyForceMsg_ImpulseData;
class Asura_AVector3;
class Asura_Any_Type;
class Asura_Blueprint;
class Asura_Bounding_Box;
class Asura_Chunk_Stream;
class Asura_ClientContainerInstance;
class Asura_ClientEntity_Container;
class Asura_Container;
class Asura_ContainerStateMachine;
class Asura_ContainerTraversalFlags;
class Asura_Container_Blueprint;
class Asura_Container_Create_Stream;
class Asura_Container_PhysicsParam;
class Asura_Container_PosOrientVel;
class Asura_Container_Velocity;
class Asura_Ent_Prop_Enumerator;
namespace Asura_GeneralPurposeFunctors { template <typename T> struct LessThan; }
template <typename T> class Asura_Hashed_List;
template <typename T1, typename T2, typename T3> class Asura_Iterator_HashTable;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Physics_Object;
class Asura_Quat;
class Asura_Vector_3;
class Axon_Brain;
class Axon_Brain_OwnerInterface;

// pdbx: 0xE928, 20 bytes
class Asura_Container_ApplyDamageOutput {
public:
    Asura_Container_ApplyDamageOutput();
    void Reset();
    /* 0x0000 */ float m_fOldHealth;
    /* 0x0004 */ float m_fNewHealth;
    /* 0x0008 */ float m_fOldHealthPercent;
    /* 0x000C */ float m_fNewHealthPercent;
    /* 0x0010 */ bool m_bFound;
    /* 0x0011 */ bool m_bChangedHealth;
    /* 0x0012 */ bool m_bDamageOverrideChanged;
};

// pdbx: 0xE935, 16 bytes
class Asura_Container_ApplyDamageInput {
public:
    Asura_Container_ApplyDamageInput(float fDamage, const Asura_Vector_3 &xPosition);
private:
    Asura_Container_ApplyDamageInput();
    Asura_Container_ApplyDamageInput(const Asura_Container_ApplyDamageInput &);
public:
    float GetDamage() const;
    void GetPosition(Asura_Vector_3 &xPosition) const;
private:
    /* 0x0000 */ float m_fDamage;
    /* 0x0004 */ Asura_Vector_3 m_xPosition;
    Asura_Container_ApplyDamageInput &operator=(const Asura_Container_ApplyDamageInput &);
};

// pdbx: 0xE942, 20 bytes
class Asura_Container_ConstraintList {
public:
    Asura_Container_ConstraintList();
    typedef Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > ConstraintList;
    typedef Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> >,unsigned int,Asura_CollectionNode_HashTable<unsigned int,unsigned int> > Iterator;
    /* 0x0000 */ Asura_Collection_HashTable<unsigned int,unsigned int,Asura_Default_Hash<unsigned int> > m_xConstraintCollection;
};

// pdbx: 0x2487C, 8 bytes
class Asura_WaypointBlockerLink {
public:
    Asura_WaypointBlockerLink();
    bool operator<(const Asura_WaypointBlockerLink &xRHS) const;
    bool operator!=(const Asura_WaypointBlockerLink &) const;
    bool operator==(const Asura_WaypointBlockerLink &xRHS) const;
    /* 0x0000 */ unsigned int m_uUniqueID;
    /* 0x0004 */ Asura_AI_NavConnection_Index m_xLink;
};

// pdbx: 0x2487A, 276 bytes, vtable 0x019627B8
class Asura_ServerEntity_Container : public Asura_Entity_Server {
public:
    typedef Asura_Entity_Server PARENT;
    Asura_ServerEntity_Container(unsigned int uGuid);
    virtual ~Asura_ServerEntity_Container();
    static Asura_Entity *Create(unsigned int uGuid);
    static void Create(unsigned int uGuid, Asura_Chunk_Stream &xStream);
    static Asura_ServerEntity_Container *Create(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrientationQuat);
    static Asura_ServerEntity_Container *Create(unsigned int uContainerHash, const Asura_Container_InputState &xInputState, const Asura_Container_PosOrientVel &xInitial);
    void SetLifetime(float fSeconds);
    virtual void Update();
    void UpdateDynamicPhysicsData(bool bForceUpdate);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    void HandleEvents();
    void InitialiseEventContext();
    virtual void PostLoadInitialise();
    virtual void PreDestructionShutdown();
    virtual void InitialiseFromBlueprint(const Asura_Blueprint &xBlueprint);
    virtual bool CanBeSavedToChunk() const;
    virtual void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    virtual void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    virtual bool GetHasCreateMessage() const;
    virtual void MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed);
    virtual bool GetProperty(const unsigned int uProperty, Asura_Any_Type &xOutputValue, const Asura_Any_Type &xAdditionalData) const;
    unsigned int GetContainerHash() const { return m_uContainerHash; }
    const Asura_ServerContainerInstance *GetServerInstanceRoot() const;
    Asura_ServerContainerInstance *GetServerInstanceRootNonConst();
    const Asura_ContainerStateMachine *GetContainerStateMachine() const;
    const Asura_Vector_3 &GetPosition() const;
    const Asura_Vector_3 &GetPosition(unsigned int uUniqueID) const;
    bool GetPosition(unsigned int uUniqueID, Asura_Vector_3 &xPosition) const;
    Asura_Quat GetOrientationQuat(unsigned int uUniqueID) const;
    void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrient, bool bInformClients);
    void SetPendingVelocity(const Asura_Vector_3 &xLinVelocity, const Asura_Vector_3 &xAngVelocity);
    void ClearPendingVelocity();
    Asura_Vector_3 GetAveragePhysicsPosition() const;
    unsigned int GetNumPhysicsParam() const { return m_uNumPhysicsParam; }
    void IncrementNumPhysicsParam();
    unsigned int GetNumFloatParamTotal() const { return m_uNumFloatParamTotal; }
    void IncrementNumOverrideStatesToSend();
    unsigned int FillOverrideStates(Asura_Container_Create_Stream &xStream) const;
    void IncrementNumSharedMeshCachedData();
    unsigned int FillSharedMeshCachedData(Asura_Container_Create_Stream &xStream) const;
    void FillPhysicsParam(Asura_Container_PhysicsParam *&pxPhysicsData, unsigned int uNumToWrite) const;
    unsigned int FillPhysicsParam(Asura_Container_Create_Stream &xStream) const;
    unsigned int FillFloatParam(Asura_Container_Create_Stream &xStream) const;
    unsigned int FillForcedOffInstanceParam(Asura_Container_Create_Stream &xStream) const;
    unsigned int CalculateNumForcedOffInstanceParam() const;
    bool GetStoredPhysicsVelocity(unsigned int uUniqueID, Asura_Vector_3 &xLinVelocity, Asura_Vector_3 &xAngVelocity, bool bUseCreationVelocity);
    bool HasPendingVelocityData() const;
    unsigned int GetNumInputs() const { return m_xInputState.GetNumInputs(); }
    const Asura_Container_InputState &GetInputState() const { return m_xInputState; }
    void ChangeState(const Asura_Container_InputState &xNewInputState);
    void OverrideInputState(unsigned int uUniqueID, const Asura_Container_InputState &xInputState, bool bPermanentOverride);
    bool ApplyDamage(Asura_Container_ApplyDamageOutput &xOutput, const Asura_Container_ApplyDamageInput &xInput, unsigned int uUniqueID, bool bSendMessageToClient, Asura_Container_ServerFunctor_NonConst *pxPreStateChangeFunctor, Asura_Container_ServerFunctor_NonConst *pxStateChangeFunctor, Asura_Container_ServerFunctor_NonConst *pxPostStateChangeFunctor);
    Asura_ServerContainerInstance *FindFromUniqueID(unsigned int uUniqueID);
    const Asura_ServerContainerInstance *FindFromUniqueID(unsigned int uUniqueID) const;
    bool ForceOff(unsigned int uUniqueID, bool bSendMessageToClient);
    bool IsDamageable() const;
    bool IsDamageable(unsigned int uUniqueID) const;
    float GetHealth(unsigned int uUniqueID) const;
    float GetMaxHealth(unsigned int uUniqueID) const;
    float GetHealthPercent(unsigned int uUniqueID) const;
    const Asura_Physics_Object *GetPhysicsObject(unsigned int uUniqueID) const;
    const Asura_Container_PosOrientVel *GetStoredPhysicsData(unsigned int uUniqueID) const;
    Asura_AVector3 GetCentreOfMass(unsigned int uUniqueID) const;
    const Asura_Matrix_3x3 &GetOrientation(unsigned int uUniqueID) const;
    const Asura_Vector_3 &GetImpulse(unsigned int uUniqueID) const;
    const Asura_Vector_3 &GetVelocity(unsigned int uUniqueID) const;
    void GetAngVelocity(unsigned int uUniqueID, Asura_Vector_3 &xAng) const;
    bool IsPhysicsObjectIgnored(unsigned int uUniqueID) const;
    int GetPhysicsObjectHandle(unsigned int uUniqueID) const;
    float GetInvMass(unsigned int uUniqueID, bool bReturnEffectiveValue) const;
    void GetBoundingBox(unsigned int uUniqueID, Asura_Bounding_Box &xBB) const;
    bool GetMarkerLocationFromHash(unsigned int uUniqueID, unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputOrient, bool bWorldSpace) const;
    void WakeUpPhysics();
    void WakeUpPhysics(unsigned int uUniqueID);
    void SetPhysicsHandleToIgnore(int iHandle);
    void AddConstraint(unsigned int uConstraintEntityGuid);
    void InitialiseConstraints();
    int GetDynamicPhysicsObjectHandleForMeshGroup(unsigned int uMeshGroupHash, unsigned int uIndex) const;
    Axon_Brain *GetBrain() const;
    virtual void CreateAndInitialiseBrain(); // vtable +0x7C
    virtual void ShutdownAndDestroyBrain(); // vtable +0x80
    typedef Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > LinkCollection;
    const Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > &GetWaypointLinks() const;
    bool BlockLinkForInstance(unsigned int uUniqueID, const Asura_Container &xContainer, bool bBlock);
    bool CalculateLinkToBlock(unsigned int uUniqueID, const Asura_Container &xContainer);
    virtual void BlockLinkForInstanceProjectFlags(const Asura_AI_NavConnection_Index &xNavConnection, unsigned int uUniqueID, const Asura_Container &xContainer, bool bBlock); // vtable +0x84
    void UpdateWaypointLinkBlocksOnActiveChange(bool bActive);
    virtual unsigned int GetNumBytesForProjectCreateMessageData() const; // vtable +0x88
    virtual void FillProjectCreateMessageData(void *pData) const; // vtable +0x8C
    const Asura_Container_Blueprint *FindBlueprint(unsigned int uBlueprintTypeHash, bool bIncludeDisabled) const;
    float CalculateSquaredDistanceTo(const Asura_Vector_3 &xPosition) const;
    virtual void OnApplyLinearImpulseFromMsg(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xDirection, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, unsigned int uFromGuid, int iRigidBodyHandle); // vtable +0x90
    bool ConvertToObjectSpace(unsigned int uUniqueID, const Asura_Vector_3 &xWorldPos, const Asura_Quat &xWorldOri, Asura_Vector_3 &xObjectRelativePos, Asura_Quat &xObjectRelativeOri) const;
    virtual void RenderDebugInfo();
    static void DoRenderDebugInfo();
    static void DoRenderAIControlledDebugInfo();
    const Asura_ClientContainerInstance *GetClientInstance() const;
    const Asura_Vector_3 &GetPFXCollisionPlaneNormal() const { return m_xPFXCollisionPlaneNormal; }
    const Asura_Vector_3 &GetPFXCollisionPlaneOffset() const { return m_xPFXCollisionPlaneOffset; }
    void SetPFXCollisionPlaneNormal(const Asura_Vector_3 &);
    void SetPFXCollisionPlaneOffset(const Asura_Vector_3 &);
    bool IsExternallyControlled() const;
    void SetExternallyControlled(bool bSet);
    bool GetDisableShadows() const { return (m_uContainerFlags >> 9) & 1; }
    void SetDisableShadows(bool);
    bool GetDisableCSMShadows() const { return (m_uContainerFlags >> 10) & 1; }
    void SetDisableCSMShadows(bool);
protected:
    virtual Axon_Brain *CreateBrain(); // vtable +0x94
    virtual void DestroyBrain(Axon_Brain *pxBrain); // vtable +0x98
    void SetBrainInterface(Axon_Brain_OwnerInterface *pxInterface);
    Axon_Brain_OwnerInterface *GetBrainInterface();
    void SetBrainActive(bool bActive);
    void SetBrainPaused(bool bPaused);
    bool HasBlockedLinks() const;
    virtual void MakeClientUpdateMessage();
    virtual void ProcessMessage_ApplyLinearImpulse(const Asura_Message *pxMessage); // vtable +0x9C
    virtual bool ApplyDamageFromMsg(unsigned int uUniqueID, float fDamage, const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, unsigned int uFromGuid, bool bSendMessageToClient); // vtable +0xA0
    virtual void OnEntityActivateMessage();
    virtual void OnEntityDeactivateMessage();
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    virtual void EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const;
    virtual void PreStateChange(); // vtable +0xA4
    virtual void PostStateChange(); // vtable +0xA8
public:
    // match: 0x00EE82B0
    const Asura_Quat &GetOrientationQuat() const { return m_xOriQuat; }
protected:
    void SendOnDestructionMessages();
    void SendOnHealthPercentMessages(float fOldHealthPercent, float fNewHealthPercent);
    void CreateInstance(bool bCallChangeState);
    void DestroyInstance();
    void AdjustNumberOfInputStates();
    void UpdateStoredAnimTimerData() const;
    void UpdateStoredConstraintData() const;
    Asura_ServerContainerInstance_Health *GetHealthInstance(unsigned int uUniqueID, bool *pbIsDamageable) const;
    void RestoreHealth(const Asura_Message *pxMessage);
    virtual void RefreshUpdateableStatus(); // vtable +0xAC
    /* 0x0028 */ unsigned int m_uContainerHash;
    /* 0x002C */ Asura_Vector_3 m_xPosition;
    /* 0x0038 */ Asura_Quat m_xOriQuat;
    /* 0x0048 */ Axon_Brain_OwnerInterface *m_pxBrainInterface;
    /* 0x004C */ Axon_Brain *m_pxBrain;
    /* 0x0050 */ Asura_Container_Velocity *m_pxPendingVel;
    union {
        /* 0x0054 */ unsigned int m_uContainerFlags;
        struct {
            /* 0x0054:0 */ unsigned int m_bSentCreateMessages : 1;
            /* 0x0054:1 */ unsigned int m_bUpdateAlways : 1;
            /* 0x0054:2 */ unsigned int m_bDynamicPhysicsAwake : 1;
            /* 0x0054:3 */ unsigned int m_bDeletePendingVelocities : 1;
            /* 0x0054:4 */ unsigned int m_bIsDamageable : 1;
            /* 0x0054:5 */ unsigned int m_bIsDamageableInitialised : 1;
            /* 0x0054:6 */ unsigned int m_bHasBrain : 1;
            /* 0x0054:7 */ unsigned int m_bExternallyControlled : 1;
            /* 0x0054:8 */ unsigned int m_bHasHealthInstances : 1;
            /* 0x0054:9 */ unsigned int m_bDisableShadows : 1;
            /* 0x0054:10 */ unsigned int m_bDisableCSMShadows : 1;
        };
    };
    /* 0x0058 */ Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > m_xWaypointLinks;
    /* 0x006C */ int m_iNumAppliedLinkBlocks;
    /* 0x0070 */ Asura_Container_InputState m_xInputState;
    /* 0x0094 */ unsigned int m_uNumPhysicsParam;
    /* 0x0098 */ unsigned int m_uNumDynamicPhysics;
    /* 0x009C */ unsigned int m_uUpdatedDynamicPhysicsFrameStamp;
    /* 0x00A0 */ Asura_ServerContainerInstance_Interface m_xInterface;
    /* 0x00C8 */ Asura_ServerContainerInstance *m_pxServerInstance;
    /* 0x00CC */ unsigned int m_uNumFloatParamTotal;
    /* 0x00D0 */ unsigned int m_uNumForcedOffInstanceParam;
    /* 0x00D4 */ unsigned int m_uNumOverrideStatesToSend;
    /* 0x00D8 */ unsigned int m_uNumSharedMeshCachedData;
    /* 0x00DC */ float m_fGameTimeToDie;
    /* 0x00E0 */ Asura_Vector_3 m_xPFXCollisionPlaneNormal;
    /* 0x00EC */ Asura_Vector_3 m_xPFXCollisionPlaneOffset;
    /* 0x00F8 */ Asura_EventContextCollection m_xHandleEventContexts;
    /* 0x0110 */ Asura_Container_ConstraintList *m_pxConstraints;
public:
    static Asura_ServerEntity_Container *FindEntity(unsigned int uGuid, bool bIgnoreDestroyedEntities);
    static Asura_ServerEntity_Container *FindEntityIncludingDestroyed(unsigned int uGuid);
    static const Asura_Hashed_List<Asura_ServerEntity_Container> *GetList();
protected:
    static Asura_Hashed_List<Asura_ServerEntity_Container> s_xList;
};

// guess: Asura_Container_ServerFunctor_BlockLinkByActiveStatus: out-of-line functions in Asura_ServerEntity_Container.cpp (2)
// pdbx: 0x1E8A6, 12 bytes, vtable 0x0196382C
class Asura_Container_ServerFunctor_BlockLinkByActiveStatus : public Asura_Container_ServerFunctor_NonConst {
public:
    Asura_Container_ServerFunctor_BlockLinkByActiveStatus(bool bEntityActive);
    virtual void Process(Asura_ServerContainerInstance *pxEntry);
private:
    /* 0x0008 */ bool m_bEntityActive;
};

// guess: Asura_Container_ServerFunctor_ForcedOffCounter: out-of-line functions in Asura_ServerEntity_Container.cpp (3)
// pdbx: 0x1E85C, 12 bytes, vtable 0x0196303C
class Asura_Container_ServerFunctor_ForcedOffCounter : public Asura_Container_ServerFunctor {
public:
    Asura_Container_ServerFunctor_ForcedOffCounter();
    unsigned int GetCount() const;
    virtual void Process(const Asura_ServerContainerInstance *pxEntry);
private:
    /* 0x0008 */ unsigned int m_uCount;
};

// guess: Asura_Container_ServerFunctor_IsDamageable: out-of-line functions in Asura_ServerEntity_Container.cpp (5)
// pdbx: 0x1E886, 12 bytes, vtable 0x019630DC
class Asura_Container_ServerFunctor_IsDamageable : public Asura_Container_ServerFunctor {
public:
    Asura_Container_ServerFunctor_IsDamageable();
    bool IsDamageable() const;
    virtual void Process(const Asura_ServerContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
private:
    void ProcessHealth(const Asura_ServerContainerInstance_Health *pxHealth);
    /* 0x0008 */ bool m_bDamageable;
};

// guess: Asura_Container_ServerFunctor_RestoreHealth: out-of-line functions in Asura_ServerEntity_Container.cpp (6)
// pdbx: 0x1E872, 12 bytes, vtable 0x019630A0
class Asura_Container_ServerFunctor_RestoreHealth : public Asura_Container_ServerFunctor_NonConst {
public:
    Asura_Container_ServerFunctor_RestoreHealth();
    bool HasDataChanged() const;
    virtual void Process(Asura_ServerContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
private:
    void ProcessHealth(Asura_ServerContainerInstance_Health *pxHealth);
    void ProcessCollection(Asura_ServerContainerInstance_Collection *pxCollection);
    /* 0x0008 */ bool m_bDataChanged;
};

// guess: Asura_Container_ServerFunctor_UpdateStoredAnimTimers: out-of-line functions in Asura_ServerEntity_Container.cpp (5)
// pdbx: 0x1E8BA, 12 bytes, vtable 0x019638D8
class Asura_Container_ServerFunctor_UpdateStoredAnimTimers : public Asura_Container_ServerFunctor {
public:
    Asura_Container_ServerFunctor_UpdateStoredAnimTimers(const Asura_ClientEntity_Container *pxClient);
    virtual ~Asura_Container_ServerFunctor_UpdateStoredAnimTimers();
    virtual void Process(const Asura_ServerContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
protected:
    void ProcessMesh(const Asura_ServerContainerInstance_Mesh *pxEntry);
    /* 0x0008 */ const Asura_ClientEntity_Container *m_pxClient;
};

// guess: Asura_Container_ServerFunctor_UpdateStoredConstraintData: out-of-line functions in Asura_ServerEntity_Container.cpp (3)
// pdbx: 0x1E8CC, 12 bytes, vtable 0x019638E8
class Asura_Container_ServerFunctor_UpdateStoredConstraintData : public Asura_Container_ServerFunctor {
public:
    Asura_Container_ServerFunctor_UpdateStoredConstraintData(const Asura_ClientEntity_Container *pxClient);
    virtual void Process(const Asura_ServerContainerInstance *pxEntry);
protected:
    void ProcessConstraint(const Asura_ServerContainerInstance_BaseConstraint *pxServerInstance);
    /* 0x0008 */ const Asura_ClientEntity_Container *m_pxClient;
};

























































































// match: 0x00EE87F0
inline bool Asura_ServerEntity_Container::IsExternallyControlled() const { return m_bExternallyControlled; }
// match: 0x00EE9A90
inline unsigned int Asura_ServerEntity_Container::GetContainerHash() const { return m_uContainerHash; }
// match: 0x00EEA630
inline unsigned int Asura_ServerEntity_Container::GetNumPhysicsParam() const { return m_uNumPhysicsParam; }
// match: 0x00EE9AD0
inline unsigned int Asura_ServerEntity_Container::GetNumFloatParamTotal() const { return m_uNumFloatParamTotal; }
// match: 0x00EE9B10
inline unsigned int Asura_ServerEntity_Container::GetNumInputs() const { return m_xInputState.GetNumInputs(); }
// match: 0x00EE9B70
inline const Asura_Container_InputState &Asura_ServerEntity_Container::GetInputState() const { return m_xInputState; }
// match: 0x00EE9BB0
inline const Asura_Vector_3 &Asura_ServerEntity_Container::GetPFXCollisionPlaneNormal() const { return m_xPFXCollisionPlaneNormal; }
// match: 0x00EE9BF0
inline const Asura_Vector_3 &Asura_ServerEntity_Container::GetPFXCollisionPlaneOffset() const { return m_xPFXCollisionPlaneOffset; }
// match: 0x00EE9C30
inline bool Asura_ServerEntity_Container::GetDisableShadows() const { return (m_uContainerFlags >> 9) & 1; }
// match: 0x00EE9C80
inline bool Asura_ServerEntity_Container::GetDisableCSMShadows() const { return (m_uContainerFlags >> 10) & 1; }
