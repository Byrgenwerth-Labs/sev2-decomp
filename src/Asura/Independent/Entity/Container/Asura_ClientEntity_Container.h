#pragma once

#include "Collections/Asura_Collection_BinaryTree.h"
#include "Collections/Deprecated/Asura_LinkList.h"
#include "Core/Events/Asura_EventContext.h"
#include "Entity/Asura_Entity_Renderable.h"
#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_ContainerInstance.h"
#include "Entity/Container/Asura_ContainerState.h"

class ApplyForceMsg_ImpulseData;
class Asura_AVector3;
class Asura_Animation;
class Asura_AnimationAttachment_Animation;
class Asura_Bounding_Box;
class Asura_ClientEntity_Container;
class Asura_ContainerStateMachine;
class Asura_Container_Blueprint;
class Asura_Container_Create_Stream;
class Asura_Container_OverrideFlags;
class Asura_Container_PhysicsParam;
class Asura_Container_PosOrient;
class Asura_Container_SharedMeshCachedData;
template <typename T> class Asura_Container_StorageArray;
class Asura_Entity;
class Asura_Euler_3;
namespace Asura_GeneralPurposeFunctors { template <typename T> struct LessThan; }
template <typename T> class Asura_Hashed_List;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Message;
class Asura_Message_Container_OverrideState;
class Asura_Physics_Object;
class Asura_PosAndOriInterpolator;
class Asura_Quat;
template <typename T> class Asura_ReferenceWrapper;
class Asura_Vector_3;

// pdbx: 0x12C81, 20 bytes
class Asura_Container_PhysicsBlock {
public:
    Asura_Container_PhysicsBlock();
    ~Asura_Container_PhysicsBlock();
    Asura_Physics_Object *GetPhysics();
    const Asura_Physics_Object *GetPhysics() const;
    void SetPhysics(Asura_Physics_Object *pxPhysics);
    void SetCollisionObject();
    void SetPhysicsObjectCullingAllowed(bool bSet);
    bool IsPhysicsObjectCullingAllowed() const;
    /* 0x0000 */ Asura_PosAndOriInterpolator *m_pxInterpolator;
    /* 0x0004 */ Asura_Container_PosOrient *m_pxPosOri;
    /* 0x0008 */ unsigned int m_uUniqueID;
protected:
    /* 0x000C */ Asura_Physics_Object *m_pxPhysics;
    /* 0x0010 */ bool m_bPhysicsObjectCullingAllowed;
};

// pdbx: 0x12CB0, 28 bytes
class Asura_Container_PhysicsBlock_Storage {
public:
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > PhysicsBlockCollection;
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > PhysicsBlockStorageCollection;
    Asura_Container_PhysicsBlock_Storage();
    ~Asura_Container_PhysicsBlock_Storage();
    void ResetAll();
    void RemoveAllInactive();
    void RegisterPhysicsObject(Asura_Container_PhysicsBlock &xPhysicsBlock, Asura_Physics_Object *pxPhysics, unsigned int uUniqueID_Mesh);
    void UnregisterPhysicsObject(Asura_Container_PhysicsBlock &xPhysicsBlock);
    unsigned int GetOwner() const;
    void SetOwner(unsigned int uOwnerEntityGuid);
    void SetInterfaceHandle(Asura_Container_Handle xHandle);
    Asura_Container_Handle GetInterfaceHandle() const;
    int GetNumber() const;
    int GetNumDynamic() const;
    bool HasDynamicObjects() const;
    Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > &GetPhysicsBlockCollection();
    const Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > &GetPhysicsBlockCollection() const;
    const Asura_Container_PhysicsBlock *GetFirstPhysicsBlock() const;
    static Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > &GetPhysicsBlockStorageCollection();
    Asura_Container_PhysicsBlock &FindOrAdd(unsigned int uUniqueID, bool *pbFound);
    const Asura_Container_PhysicsBlock *Find(unsigned int uUniqueID) const;
    Asura_Container_PhysicsBlock *Find(unsigned int uUniqueID);
    void ResetPhysicsBlocks();
    void CopyDataToDynamicPhysics();
    bool CopyPosOriToDynamicPhysics(Asura_Container_PhysicsBlock *pxCurrent);
    bool CopyPosOriToDynamicPhysics(Asura_Container_PhysicsBlock *pxCurrent, const Asura_Container_PhysicsBlock *pxSource, Asura_ClientEntity_Container *pxThis);
    void SetPendingVelocityForPhysics(Asura_Physics_Object *pxPhysics, unsigned int uUniqueID, bool bCreatedNewPhysics);
protected:
    void MovePhysics(Asura_Physics_Object *pxPhysics, const Asura_Vector_3 &xPos, const Asura_Matrix_3x3 &xOri);
private:
    /* 0x0000 */ Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > m_xPhysicsBlockCollection;
    /* 0x0010 */ int m_iNumDynamic;
    /* 0x0014 */ unsigned int m_uOwnerEntityGuid;
    /* 0x0018 */ Asura_Container_Handle m_xInterfaceHandle;
    static Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > s_xPhysicsBlockStorageCollection;
};

// pdbx: 0x12E1A, 48 bytes
class Asura_Container_LinkedAnim_Data {
public:
    Asura_Container_LinkedAnim_Data(Asura_Animation *pxLinkedAnimation);
    Asura_Container_LinkedAnim_Data(Asura_Animation *pxLinkedAnimation, Asura_Vector_3 xObjectSpacePos, Asura_Quat xObjectSpaceOri, int iBoneID, unsigned int uUniqueID);
    Asura_Container_LinkedAnim_Data(Asura_Animation *pxLinkedAnimation, unsigned int uMarker, Asura_AnimationAttachment_Animation *pxAttachment);
    bool operator==(const Asura_Container_LinkedAnim_Data &xOther) const;
    const Asura_Container_LinkedAnim_Data &operator=(const Asura_Container_LinkedAnim_Data &xOther);
    /* 0x0000 */ Asura_Animation *m_pxLinkedAnimation;
    /* 0x0004 */ Asura_Vector_3 m_xObjectSpacePos;
    /* 0x0010 */ Asura_Quat m_xObjectSpaceOri;
    /* 0x0020 */ int m_iBoneID;
    /* 0x0024 */ unsigned int m_uUniqueID;
    /* 0x0028 */ unsigned int m_uMarker;
    /* 0x002C */ Asura_AnimationAttachment_Animation *m_pxAttachment;
};

// pdbx: 0x12E76, 280 bytes, vtable 0x01962B3C
class Asura_Container_ClientFunctor_FindDamageableMeshes : public Asura_Container_ClientFunctor {
    static const unsigned int uMAX_NUM_HEALTH_PER_CONTAINER;
public:
    Asura_Container_ClientFunctor_FindDamageableMeshes(const Asura_Vector_3 &xSourcePos, int iRigidBodyHandle, float fFarDistance);
    unsigned int GetNumOutput() const;
    void GetOutput(unsigned int uIndex, float &fDistance, unsigned int &uMeshUniqueID) const;
    virtual void Process(const Asura_ClientContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
protected:
    void ProcessMesh(const Asura_ClientContainerInstance_Mesh *pxEntry);
    /* 0x0008 */ const Asura_Vector_3 &m_xSourcePos;
    /* 0x000C */ const int m_iRigidBodyHandle;
    /* 0x0010 */ const float m_fFarDistance;
    /* 0x0014 */ unsigned int m_uNumOutput;
    /* 0x0018 */ float m_afDistance[32];
    /* 0x0098 */ unsigned int m_auMeshID[32];
};

// pdbx: 0x12E88, 20 bytes, vtable 0x0195CB0C
class Asura_Container_ClientFunctor_FindPhysicsHandle : public Asura_Container_ClientFunctor {
public:
    Asura_Container_ClientFunctor_FindPhysicsHandle(unsigned int uMeshGroupHash);
    int GetHandle(unsigned int uIndex) const;
    virtual void Process(const Asura_ClientContainerInstance *pxEntry);
protected:
    void ProcessMesh(const Asura_ClientContainerInstance_Mesh *pxEntry);
    /* 0x0008 */ const unsigned int m_uMeshGroupHash;
    /* 0x000C */ int m_iHandle;
    /* 0x0010 */ int m_iFirstHandle;
};

// guess: AnyMeshRendered_Functor: out-of-line functions in Asura_ClientEntity_Container.cpp (3)
// pdbx: 0x1F0FB, 12 bytes, vtable 0x0195DA58
class AnyMeshRendered_Functor : public Asura_Container_ClientFunctor {
public:
    AnyMeshRendered_Functor();
    virtual void Process(const Asura_ClientContainerInstance *pxEntry);
    bool GetResult() const;
    /* 0x0008 */ bool m_bResult;
};

// guess: Asura_Container_ClientFunctor_ApplyImpulse: out-of-line functions in Asura_ClientEntity_Container.cpp (5)
// pdbx: 0x1F0C3, 28 bytes, vtable 0x0195D6F0
class Asura_Container_ClientFunctor_ApplyImpulse : public Asura_Container_ClientFunctor_NonConst {
public:
    Asura_Container_ClientFunctor_ApplyImpulse(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xDirectionFromMsg, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, int iRigidBodyHandle);
    virtual void Process(Asura_ClientContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
protected:
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *pxEntry);
    virtual void ApplyImpulse(Asura_ClientContainerInstance_Mesh *pxEntry, const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass); // vtable +0x0C
    /* 0x0008 */ const Asura_Vector_3 &m_xSourcePos;
    /* 0x000C */ const Asura_Vector_3 &m_xDirectionFromMsg;
    /* 0x0010 */ const Asura_Vector_3 &m_xOffsetFromCentreOfMass;
    /* 0x0014 */ const ApplyForceMsg_ImpulseData &m_xImpulseData;
    /* 0x0018 */ int m_iRigidBodyHandle;
};

// guess: Asura_Container_ClientFunctor_IsDamageable: out-of-line functions in Asura_ClientEntity_Container.cpp (5)
// pdbx: 0x1F0AF, 12 bytes, vtable 0x0195D694
class Asura_Container_ClientFunctor_IsDamageable : public Asura_Container_ClientFunctor {
public:
    Asura_Container_ClientFunctor_IsDamageable();
    bool IsDamageable() const;
    virtual void Process(const Asura_ClientContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
private:
    void ProcessHealth(const Asura_ClientContainerInstance_Health *pxHealth);
    /* 0x0008 */ bool m_bDamageable;
};

// guess: Asura_Container_ClientFunctor_RelinkAnimation: out-of-line functions in Asura_ClientEntity_Container.cpp (5)
// pdbx: 0x1F0EA, 16 bytes, vtable 0x0195DA24
class Asura_Container_ClientFunctor_RelinkAnimation : public Asura_Container_ClientFunctor_NonConst {
public:
    Asura_Container_ClientFunctor_RelinkAnimation(Asura_Container_LinkedAnim_Data *pxData, bool bCanChangeBoneID);
    virtual void Process(Asura_ClientContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
    bool WasRelinkedSuccessfully() const;
protected:
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *pxMesh);
private:
    /* 0x0008 */ Asura_Container_LinkedAnim_Data *m_pxData;
    /* 0x000C */ bool m_bRelinked;
    /* 0x000D */ const bool m_bCanChangeBoneID;
};

// guess: Asura_Container_ClientFunctor_RestoreHealth: out-of-line functions in Asura_ClientEntity_Container.cpp (5)
// pdbx: 0x1F09B, 20 bytes, vtable 0x0195D668
class Asura_Container_ClientFunctor_RestoreHealth : public Asura_Container_ClientFunctor_NonConst {
public:
    Asura_Container_ClientFunctor_RestoreHealth(Asura_Container_StorageArray<float> &xFloatStorage, float fServerTime);
    bool HasDataChanged() const;
    virtual void Process(Asura_ClientContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
private:
    void ProcessHealth(Asura_ClientContainerInstance_Health *pxHealth);
    void ProcessCollection(Asura_ClientContainerInstance_Collection *pxCollection);
    /* 0x0008 */ Asura_Container_StorageArray<float> &m_xFloatStorage;
    /* 0x000C */ float m_fServerTime;
    /* 0x0010 */ bool m_bDataChanged;
};

// guess: Asura_Container_ClientFunctor_UnlinkAnimation: out-of-line functions in Asura_ClientEntity_Container.cpp (5)
// pdbx: 0x1F0D6, 16 bytes, vtable 0x0195D904
class Asura_Container_ClientFunctor_UnlinkAnimation : public Asura_Container_ClientFunctor_NonConst {
public:
    Asura_Container_ClientFunctor_UnlinkAnimation(Asura_Animation *pxAnimationToUnlink);
    virtual void Process(Asura_ClientContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
    bool WasUnlinkedSuccessfully() const;
protected:
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *pxMesh);
private:
    /* 0x0008 */ Asura_Animation *m_pxAnimationToUnlink;
    /* 0x000C */ bool m_bUnlinked;
};

// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_Container_Storage {
public:
    Asura_Container_Storage();
    /* 0x0000 */ unsigned int m_uUniqueID;
    /* 0x0004 */ float m_fServerTimestamp;
    /* 0x0008 */ T m_xData;
};

// pdbx: class template (2 instances in PDB)
template <typename T>
class Asura_Container_StorageArray {
public:
    Asura_Container_StorageArray();
    ~Asura_Container_StorageArray();
    unsigned int GetSize() const;
    void Allocate(unsigned int);
    bool Add(unsigned int, const T &, float);
    void CopyToInstance(Asura_ClientContainerInstance *);
protected:
    void Clear();
    /* 0x0000 */ Asura_Container_Storage<T> *m_pxData;
    /* 0x0004 */ unsigned int m_uSize;
};

// pdbx: 0x12864, 328 bytes
class Asura_ClientEntity_Container : public Asura_Entity_Renderable {
    friend class Asura_Message_Container_Create; // guess: Asura_Message_Container_Create::FillOut accesses protected members and m_uContainerHash; the PDB records no friends
public:
    typedef Asura_Entity_Renderable PARENT;
    Asura_ClientEntity_Container();
    virtual ~Asura_ClientEntity_Container();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *pxMessage);
    virtual bool HandleMessage(const Asura_Message *pxMessage);
    virtual void RenderShadow();
    virtual bool HasShadow();
    virtual void RenderDebugInfo();
    static void DoRenderDebugInfo();
    virtual void SetTexturePriority();
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void GetRenderAABB(Asura_Bounding_Box &xAABB) const;
    virtual void GetLineOfSightAABB(Asura_Bounding_Box &xAABB) const;
    virtual bool WasRenderedThisFrame() const;
    bool GetTightBoundingSphere(float &, Asura_Vector_3 &) const;
    bool GetCoarseBoundingSphere(float &, Asura_Vector_3 &) const;
    virtual bool LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput);
    bool SetInputState(const Asura_Container_InputState &xInputState, float fServerTime);
    const Asura_Container_InputState &GetInputState() const;
    unsigned int GetNumInputs() const;
    bool AddDynamicPhysics(Asura_Physics_Object *pxPhysics, unsigned int uUniqueID_Storage, unsigned int uUniqueID_Mesh, bool bShouldInitFromShared, bool bCullingAllowed);
    Asura_Container_PhysicsBlock_Storage &GetPhysicsBlockStorage();
    const Asura_Container_PhysicsBlock_Storage &GetPhysicsBlockStorage() const;
    unsigned int FindUniqueIDFromRigidBodyHandle(int iHandle);
    Asura_ClientContainerInstance *FindFromUniqueID(unsigned int uUniqueID);
    const Asura_ClientContainerInstance *FindFromUniqueID(unsigned int uUniqueID) const;
    bool ForceOff(unsigned int uUniqueID);
    Asura_Animation *GetAnimationFromUniqueID(unsigned int uUniqueID);
    unsigned int GetContainerHash() const;
    const Asura_ClientContainerInstance *GetClientInstanceRoot() const;
    const Asura_ContainerStateMachine *GetContainerStateMachine() const;
    const Asura_ContainerInterface_ClientInstance &GetInterface() const;
    void ProcessDynamicPhysicsData(unsigned int uUniqueID, const Asura_Vector_3 &xPosition, const Asura_Quat &xOrient, float fServerTime);
    void ProcessPhysicsParam(unsigned int uNumPhysicsParam, const Asura_Container_PhysicsParam *pxPhysicsData, float fServerTime);
    void ProcessPhysicsParam(unsigned int uNumPhysicsParam, Asura_Container_Create_Stream &xStream, float fServerTime);
    void ProcessStateChange();
    void ProcessPFXCollisionPlane(const char *const acData, const float fOffset);
    void ProcessFloatParam(unsigned int uMaxNumFloatParam, unsigned int uNumFloatParamSent, Asura_Container_Create_Stream &xStream, float fServerTime);
    void ProcessForcedOffInstanceParam(unsigned int uNumParams, Asura_Container_Create_Stream &xStream, float fServerTime);
    void ProcessOverrideStates(unsigned int uNumOverrideStates, Asura_Container_Create_Stream &xStream, float fServerTime);
    void ProcessOverrideState(const Asura_Message_Container_OverrideState *pxOverrideData, float fServerTime);
    bool OverrideInputState(unsigned int uUniqueID, const unsigned int *puStateHash, const Asura_Container_OverrideFlags &xStateOverrideFlags, float fServerTime);
    void ProcessSharedMeshCachedData(unsigned int uNumSharedMeshCachedData, Asura_Container_Create_Stream &xStream, float fServerTime);
    virtual void ProcessProjectCreateMessageData(unsigned int uNumBytes, const void *pData); // vtable +0x40
    virtual void PostChangeInitialisation(); // vtable +0x44
    const Asura_Container_Blueprint *FindBlueprint(unsigned int uBlueprintTypeHash, bool bIncludeDisabled) const;
    virtual void ApplyLinearImpulseFromMsg(const Asura_Vector_3 &xSourcePos, const Asura_Vector_3 &xDirectionFromMsg, const Asura_Vector_3 &xOffsetFromCentreOfMass, const ApplyForceMsg_ImpulseData &xImpulseData, int iRigidBodyHandle); // vtable +0x48
    void ApplyLinearImpulse(const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, unsigned int uUniqueID, bool bIgnoreMass, bool bCanTransfer);
    void ApplyRotationalImpulse(const Asura_Euler_3 &xImpulse, unsigned int uUniqueID, bool bIgnoreMass);
    bool LinkAnimation_BoneRelativeObjectSpace(Asura_Animation *pxChildAnimation, const Asura_Vector_3 &xObjectSpacePos, const Asura_Quat &xObjectSpaceOri, int iBoneID, unsigned int uUniqueID, bool bDeleteWithParent);
    Asura_AnimationAttachment_Animation *LinkAnimation(Asura_Animation *pxChildAnimation, unsigned int uMarker);
    bool UnlinkAnimation(Asura_Animation *pxAnimationToUnlink);
    bool IsDamageable() const;
    bool IsDamageable(unsigned int uUniqueID) const;
    float GetHealth(unsigned int uUniqueID) const;
    float GetMaxHealth(unsigned int uUniqueID) const;
    float GetHealthPercent(unsigned int uUniqueID) const;
    const Asura_Physics_Object *GetPhysicsObject(unsigned int uUniqueID) const;
    Asura_Physics_Object *GetPhysicsObject(unsigned int uUniqueID);
    const Asura_Container_PhysicsBlock *GetStoredPhysicsData(unsigned int uUniqueID) const;
    Asura_Container_PhysicsBlock *GetStoredPhysicsData(unsigned int uUniqueID);
    Asura_AVector3 GetCentreOfMass(unsigned int uUniqueID) const;
    const Asura_Vector_3 &GetPosition(unsigned int uUniqueID) const;
    const Asura_Matrix_3x3 &GetOrientation(unsigned int uUniqueID) const;
    const Asura_Vector_3 &GetImpulse(unsigned int uUniqueID) const;
    const Asura_Vector_3 &GetVelocity(unsigned int uUniqueID) const;
    void GetAngVelocity(unsigned int uUniqueID, Asura_Vector_3 &xAng) const;
    bool IsPhysicsObjectIgnored(unsigned int uUniqueID) const;
    int GetPhysicsObjectHandle(unsigned int uUniqueID) const;
    float GetInvMass(unsigned int uUniqueID, bool bReturnEffectiveValue) const;
    int GetPhysicsObjectHandleByMarker(unsigned int uMarker) const;
    bool GetMarkerLocationFromHash(unsigned int uUniqueID, unsigned int uMarkerHash, Asura_Vector_3 *pxOutputPosition, Asura_Matrix_3x3 *pxOutputOrient, bool bWorldSpace) const;
    const Asura_Vector_3 &GetPFXCollisionPlaneNormal() const;
    const Asura_Vector_3 &GetPFXCollisionPlaneOffset() const;
    void HandleEvents();
    void InitialiseEventContext();
    static void Create(const Asura_Message *);
    static void SendRequestCreateMessage(unsigned int uGuid);
    static Asura_ClientEntity_Container *FindEntity(unsigned int uGuid);
    static Asura_ClientEntity_Container *FindEntityIncludingDestroyed(unsigned int uGuid);
    static const Asura_Hashed_List<Asura_ClientEntity_Container> *GetList();
    bool IsExternallyControlled() const;
protected:
    virtual void Update();
    virtual void Render();
    virtual void OnEntityActivate();
    virtual void OnEntityDeactivate();
    void CreateInstance();
    void DestroyInstance();
    void PreStateChange();
    void PostStateChange();
    virtual void PostCreateOrDestroyInstance(); // vtable +0x4C
    void MovePhysics(Asura_Physics_Object *, const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    void SetHealth(unsigned int uUniqueID, float fHealth, float fServerTime);
    const Asura_ClientContainerInstance_Health *GetHealthInstance(unsigned int uUniqueID, bool *pbIsDamageable) const;
    void CopyFloatParamToInstance();
    void CopySharedMeshCachedDataToInstance();
    void RestoreLinkedAnim(Asura_Container_LinkedAnim_Data *pxData);
    void RestoreHealth(float fServerTime);
    bool UsesParentStoredPhysicsData(unsigned int uUniqueID) const;
    void SetExternallyControlled(bool bSet);
    void SetDisableShadows(bool bSet);
    void SetDisableCSMShadows(bool bSet);
    /* 0x0058 */ unsigned int m_uContainerHash;
    /* 0x005C */ Asura_ContainerInterface_ClientInstance m_xInterface;
    /* 0x0090 */ Asura_ClientContainerInstance *m_pxInstance;
    /* 0x0094 */ Asura_Container_InputState m_xInputState;
    /* 0x00B8 */ float m_fStateTimeStamp;
    union {
        /* 0x00BC */ unsigned int m_uFlags;
        struct {
            /* 0x00BC:0 */ unsigned int m_bShouldCallRenderShadow : 1;
            /* 0x00BC:1 */ unsigned int m_bEnableLOSTest : 1;
            /* 0x00BC:2 */ unsigned int m_bIsDamageable : 1;
            /* 0x00BC:3 */ unsigned int m_bIsDamageableInitialised : 1;
            /* 0x00BC:4 */ unsigned int m_bHasHealthInstances : 1;
        };
    };
    /* 0x00C0 */ unsigned int m_uOverallRenderFlags;
    /* 0x00C4 */ Asura_Container_PhysicsBlock_Storage m_xPhysicsBlockStorage;
    /* 0x00E0 */ Asura_Container_StorageArray<float> m_xFloatParamStorage;
    /* 0x00E8 */ Asura_Container_StorageArray<Asura_Container_SharedMeshCachedData> m_xSharedMeshCachedDataStorage;
    /* 0x00F0 */ Asura_LinkList<Asura_Container_LinkedAnim_Data> m_xLinkedAnimStorage;
    /* 0x00FC */ Asura_Vector_3 m_xPFXCollisionPlaneNormal;
    /* 0x0108 */ Asura_Vector_3 m_xPFXCollisionPlaneOffset;
    /* 0x0114 */ Asura_EventContextCollection m_xHandleEventContexts;
    static Asura_Hashed_List<Asura_ClientEntity_Container> s_xList;
private:
    Asura_Physics_Object *GetPhysicsObject_Internal(unsigned int uUniqueID) const;
};
// match: 0x00EEA7A0
inline unsigned int Asura_ClientEntity_Container::GetNumInputs() const { return m_xInputState.GetNumInputs(); }
