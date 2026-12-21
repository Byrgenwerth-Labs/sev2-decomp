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









// 0x12C81: 20 bytes, unique name VAsura_Container_PhysicsBlock@@, property 0x0202
class Asura_Container_PhysicsBlock {
public:
    Asura_Container_PhysicsBlock();
    ~Asura_Container_PhysicsBlock();
    // match: 0x00EC9670
    // Asura_Container_PhysicsBlock::GetPhysics
    Asura_Physics_Object *GetPhysics() { return m_pxPhysics; }
    // match: 0x00EEC870
    // Asura_Container_PhysicsBlock::GetPhysics
    const Asura_Physics_Object *GetPhysics() const { return m_pxPhysics; }  // pdbx: line 56
    void SetPhysics(Asura_Physics_Object *);
    void SetCollisionObject();
    // match: 0x00ECC640
    // Asura_Container_PhysicsBlock::SetPhysicsObjectCullingAllowed
    void SetPhysicsObjectCullingAllowed(const bool bSet) { m_bPhysicsObjectCullingAllowed = bSet; }  // pdbx: line 61
    // match: 0x00EEDBA0
    // Asura_Container_PhysicsBlock::IsPhysicsObjectCullingAllowed
    bool IsPhysicsObjectCullingAllowed() const { return m_bPhysicsObjectCullingAllowed; }  // pdbx: line 62
    /* 0x0000 */ Asura_PosAndOriInterpolator *m_pxInterpolator;
    /* 0x0004 */ Asura_Container_PosOrient *m_pxPosOri;
    /* 0x0008 */ unsigned int m_uUniqueID;
protected:
    /* 0x000C */ Asura_Physics_Object *m_pxPhysics;
    /* 0x0010 */ bool m_bPhysicsObjectCullingAllowed;
};








// 0x12CB0: 28 bytes, unique name VAsura_Container_PhysicsBlock_Storage@@, property 0x0236
class Asura_Container_PhysicsBlock_Storage {
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > PhysicsBlockCollection; // 0x12C82
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > PhysicsBlockStorageCollection; // 0x12C83
public:
    Asura_Container_PhysicsBlock_Storage();
    ~Asura_Container_PhysicsBlock_Storage();
    // match: 0x00ECEDE0
    // Asura_Container_PhysicsBlock_Storage::ResetAll
    void ResetAll() { ResetPhysicsBlocks(); m_xPhysicsBlockCollection.Clear(); }
    void RemoveAllInactive();
    void RegisterPhysicsObject(Asura_Container_PhysicsBlock &, Asura_Physics_Object *, const unsigned int);
    void UnregisterPhysicsObject(Asura_Container_PhysicsBlock &);






    // match: 0x00ECA170
    // Asura_Container_PhysicsBlock_Storage::GetOwner
    unsigned int GetOwner() const { return m_uOwnerEntityGuid; }
    void SetOwner(unsigned int);
    // match: 0x00ECACC0
    // Asura_Container_PhysicsBlock_Storage::SetInterfaceHandle
    void SetInterfaceHandle(Asura_Container_Handle xHandle) { m_xInterfaceHandle = xHandle; }  // pdbx: line 106
    Asura_Container_Handle GetInterfaceHandle() const;
    // match: 0x00ECD730
    // Asura_Container_PhysicsBlock_Storage::GetNumber
    int GetNumber() const { return m_xPhysicsBlockCollection.GetSize(); }  // pdbx: line 109
    // match: 0x00ECD780
    // Asura_Container_PhysicsBlock_Storage::GetNumDynamic
    int GetNumDynamic() const { return m_iNumDynamic; }  // pdbx: line 110
    // match: 0x00F25030
    // Asura_Container_PhysicsBlock_Storage::HasDynamicObjects
    bool HasDynamicObjects() const { return m_iNumDynamic > 0; }  // pdbx: line 111
    // match: 0x00F2F610
    // Asura_Container_PhysicsBlock_Storage::GetPhysicsBlockCollection
    Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > &GetPhysicsBlockCollection() { return m_xPhysicsBlockCollection; }  // pdbx: line 113
    // match: 0x00EEDBE0
    // Asura_Container_PhysicsBlock_Storage::GetPhysicsBlockCollection
    const Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > &GetPhysicsBlockCollection() const { return m_xPhysicsBlockCollection; }  // pdbx: line 114
    const Asura_Container_PhysicsBlock *GetFirstPhysicsBlock() const;
    // match: 0x00EEDC20
    // Asura_Container_PhysicsBlock_Storage::GetPhysicsBlockStorageCollection
    static Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > &GetPhysicsBlockStorageCollection() { return s_xPhysicsBlockStorageCollection; }  // pdbx: line 118
    Asura_Container_PhysicsBlock &FindOrAdd(const unsigned int, bool *);
    const Asura_Container_PhysicsBlock *Find(const unsigned int) const;
    Asura_Container_PhysicsBlock *Find(const unsigned int);
    void ResetPhysicsBlocks();
    void CopyDataToDynamicPhysics();
    bool CopyPosOriToDynamicPhysics(Asura_Container_PhysicsBlock *);
    bool CopyPosOriToDynamicPhysics(Asura_Container_PhysicsBlock *, const Asura_Container_PhysicsBlock *, Asura_ClientEntity_Container *);
    void SetPendingVelocityForPhysics(Asura_Physics_Object *, const unsigned int, const bool);
protected:
    void MovePhysics(Asura_Physics_Object *, const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
private:
    /* 0x0000 */ Asura_Collection_BinaryTree<unsigned int,Asura_Container_PhysicsBlock,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > m_xPhysicsBlockCollection;
    /* 0x0010 */ int m_iNumDynamic;
    /* 0x0014 */ unsigned int m_uOwnerEntityGuid;
    /* 0x0018 */ Asura_Container_Handle m_xInterfaceHandle;
    static Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_Container_PhysicsBlock_Storage>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > s_xPhysicsBlockStorageCollection;
};






















template <typename T>
class Asura_Container_Storage {
public:


    // match: 0x00ED5EB0
    Asura_Container_Storage() : m_uUniqueID(uASURA_CONTAINER_UNIQUE_ID_INVALID), m_fServerTimestamp(0.0f), m_xData() { }
    /* 0x0000 */ unsigned int m_uUniqueID;
    /* 0x0004 */ float m_fServerTimestamp;
    /* 0x0008 */ T m_xData;
};

template <typename T>
class Asura_Container_StorageArray {
public:

    // match: 0x00ED3EF0
    Asura_Container_StorageArray() : m_pxData(NULL), m_uSize(0) { }
    // match: 0x00ED3F40
    ~Asura_Container_StorageArray() { Clear(); }
    // match: 0x00ED3F90
    unsigned int GetSize() const { return m_uSize; }
    // match: 0x00ED3FD0
    void Allocate(unsigned int uSize)
    {
        Clear();
        m_uSize = uSize;
        if (m_uSize > 0) {

            m_pxData = new Asura_Container_Storage<T>[uSize];
        }
    }


    // match: 0x00ED40E0
    bool Add(const unsigned int uUniqueID, const T &xData, float fServerTime)
    {
        if (uUniqueID == uASURA_CONTAINER_UNIQUE_ID_INVALID) {

            return false;
        }

        for (unsigned int u = 0; u < m_uSize; ++u) {

            const unsigned int uOldID = m_pxData[u].m_uUniqueID;

            if (uOldID == uASURA_CONTAINER_UNIQUE_ID_INVALID || uOldID == uUniqueID) {


                if (fServerTime >= m_pxData[u].m_fServerTimestamp) {

                    m_pxData[u].m_uUniqueID = uUniqueID;
                    m_pxData[u].m_fServerTimestamp = fServerTime;
                    m_pxData[u].m_xData = xData;
                    return true;
                }
                return false;
            }
        }


        ASURA_ASSERT(0, "No more space left in container storage array.");
        return false;
    }

    // match: 0x00ED4260
    void CopyToInstance(Asura_ClientContainerInstance *pxInstance)
    {
        if (pxInstance == NULL) { return; }

        for (unsigned int u = 0; u < m_uSize; ++u) {

            const unsigned int uID = m_pxData[u].m_uUniqueID;
            if (uID == uASURA_CONTAINER_UNIQUE_ID_INVALID) {

                break;
            }

            Asura_ClientContainerInstance *const pxFound = pxInstance->FindFromUniqueID(uID);
            if (pxFound != NULL) {

                pxFound->SetParam(m_pxData[u].m_xData);
            }
        }
    }
protected:
    // match: 0x00ED54F0
    void Clear()
    {
        m_uSize = 0;
        delete[] m_pxData;
        m_pxData = NULL;
    }
    /* 0x0000 */ Asura_Container_Storage<T> *m_pxData;
    /* 0x0004 */ unsigned int m_uSize;
};













// 0x12E1A: 48 bytes, unique name VAsura_Container_LinkedAnim_Data@@, property 0x0226
class Asura_Container_LinkedAnim_Data {
public:
    // match: 0x00ED1980
    // Asura_Container_LinkedAnim_Data::Asura_Container_LinkedAnim_Data
    Asura_Container_LinkedAnim_Data(Asura_Animation *pxLinkedAnimation) : m_pxLinkedAnimation(pxLinkedAnimation), m_xObjectSpacePos(Asura_Maths::ZeroVector3), m_xObjectSpaceOri(Asura_Maths::IdentityQuat), m_iBoneID(-1), m_uUniqueID(uASURA_CONTAINER_UNIQUE_ID_INVALID), m_uMarker(0), m_pxAttachment(NULL) { }











    // match: 0x00ED1360
    // Asura_Container_LinkedAnim_Data::Asura_Container_LinkedAnim_Data
    Asura_Container_LinkedAnim_Data(Asura_Animation *pxLinkedAnimation, Asura_Vector_3 xObjectSpacePos, Asura_Quat xObjectSpaceOri, int iBoneID, const unsigned int uUniqueID) : m_pxLinkedAnimation(pxLinkedAnimation), m_xObjectSpacePos(xObjectSpacePos), m_xObjectSpaceOri(xObjectSpaceOri), m_iBoneID(iBoneID), m_uUniqueID(uUniqueID), m_uMarker(0), m_pxAttachment(NULL) { }








    // match: 0x00ED1780
    // Asura_Container_LinkedAnim_Data::Asura_Container_LinkedAnim_Data
    Asura_Container_LinkedAnim_Data(Asura_Animation *pxLinkedAnimation, unsigned int uMarker, Asura_AnimationAttachment_Animation *pxAttachment) : m_pxLinkedAnimation(pxLinkedAnimation), m_xObjectSpacePos(Asura_Maths::ZeroVector3), m_xObjectSpaceOri(Asura_Maths::IdentityQuat), m_iBoneID(-1), m_uUniqueID(uASURA_CONTAINER_UNIQUE_ID_INVALID), m_uMarker(uMarker), m_pxAttachment(pxAttachment) { }
    // match: 0x00ED5930
    // Asura_Container_LinkedAnim_Data::operator==
    bool operator==(const Asura_Container_LinkedAnim_Data &xOther) const
    {
        return m_pxLinkedAnimation == xOther.m_pxLinkedAnimation;
    }
    // match: 0x00ED63A0
    const Asura_Container_LinkedAnim_Data &operator=(const Asura_Container_LinkedAnim_Data &xOther)
    {
        m_pxLinkedAnimation = xOther.m_pxLinkedAnimation;
        m_xObjectSpacePos = xOther.m_xObjectSpacePos;
        m_xObjectSpaceOri = xOther.m_xObjectSpaceOri;
        m_iBoneID = xOther.m_iBoneID;
        m_uUniqueID = xOther.m_uUniqueID;
        m_uMarker = xOther.m_uMarker;
        m_pxAttachment = xOther.m_pxAttachment;
        return *this;
    }

    /* 0x0000 */ Asura_Animation *m_pxLinkedAnimation;
    /* 0x0004 */ Asura_Vector_3 m_xObjectSpacePos;
    /* 0x0010 */ Asura_Quat m_xObjectSpaceOri;
    /* 0x0020 */ int m_iBoneID;
    /* 0x0024 */ unsigned int m_uUniqueID;
    /* 0x0028 */ unsigned int m_uMarker;
    /* 0x002C */ Asura_AnimationAttachment_Animation *m_pxAttachment;
};




















// pdbx: vtable for Asura_Entity
// vtable: 0x0195D278
// pdbx: vtable for Asura_Entity_Client
// vtable: 0x0195D2E8
// 0x12864: 328 bytes, unique name VAsura_ClientEntity_Container@@, property 0x0236
class Asura_ClientEntity_Container : public Asura_Entity_Renderable {
    friend class Asura_Message_Container_Create; // guess: Asura_Message_Container_Create::FillOut (0x00EE9D90) writes the protected m_uContainerHash and calls the protected SetExternallyControlled
public:
    typedef Asura_Entity_Renderable PARENT;

    Asura_ClientEntity_Container();
    virtual ~Asura_ClientEntity_Container();
    static Asura_Entity *CreateFromCreateMessage(const Asura_Message *);
    virtual bool HandleMessage(const Asura_Message *);
    virtual void RenderShadow();
    virtual bool HasShadow();
    virtual void RenderDebugInfo();
    static void DoRenderDebugInfo();
    virtual void SetTexturePriority();
    virtual void TeleportTo(const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    virtual void GetRenderAABB(Asura_Bounding_Box &) const;
    virtual void GetLineOfSightAABB(Asura_Bounding_Box &) const;
    virtual bool WasRenderedThisFrame() const;
    bool GetTightBoundingSphere(float &, Asura_Vector_3 &) const;
    bool GetCoarseBoundingSphere(float &, Asura_Vector_3 &) const;
    virtual bool LOSTest(const Asura_LOS_InputData *, Asura_LOS_OutputData *);
    bool SetInputState(const Asura_Container_InputState &, float);
    const Asura_Container_InputState &GetInputState() const;
    // match: 0x00EEA7A0
    // Asura_ClientEntity_Container::GetNumInputs
    unsigned int GetNumInputs() const { return m_xInputState.GetNumInputs(); }
    bool AddDynamicPhysics(Asura_Physics_Object *, const unsigned int, const unsigned int, bool, bool);






    // match: 0x00F25080
    // Asura_ClientEntity_Container::GetPhysicsBlockStorage
    Asura_Container_PhysicsBlock_Storage &GetPhysicsBlockStorage() { return m_xPhysicsBlockStorage; }
    // match: 0x00F2A6F0
    // Asura_ClientEntity_Container::GetPhysicsBlockStorage
    const Asura_Container_PhysicsBlock_Storage &GetPhysicsBlockStorage() const { return m_xPhysicsBlockStorage; }  // pdbx: line 395
    unsigned int FindUniqueIDFromRigidBodyHandle(int);
    Asura_ClientContainerInstance *FindFromUniqueID(unsigned int);
    const Asura_ClientContainerInstance *FindFromUniqueID(unsigned int) const;
    bool ForceOff(const unsigned int);
    Asura_Animation *GetAnimationFromUniqueID(unsigned int);
    unsigned int GetContainerHash() const;






    // match: 0x00ED39A0
    // Asura_ClientEntity_Container::GetClientInstanceRoot
    const Asura_ClientContainerInstance *GetClientInstanceRoot() const { return m_pxInstance; }
    const Asura_ContainerStateMachine *GetContainerStateMachine() const;
    // match: 0x00F2F970
    // Asura_ClientEntity_Container::GetInterface
    const Asura_ContainerInterface_ClientInstance &GetInterface() const { return m_xInterface; }  // pdbx: line 414
    void ProcessDynamicPhysicsData(unsigned int, const Asura_Vector_3 &, const Asura_Quat &, float);
    void ProcessPhysicsParam(unsigned int, const Asura_Container_PhysicsParam *, float);
    void ProcessPhysicsParam(unsigned int, Asura_Container_Create_Stream &, float);
    void ProcessStateChange();
    void ProcessPFXCollisionPlane(const char acData[], const float fOffset);
    void ProcessFloatParam(unsigned int, unsigned int, Asura_Container_Create_Stream &, float);
    void ProcessForcedOffInstanceParam(unsigned int, Asura_Container_Create_Stream &, float);
    void ProcessOverrideStates(unsigned int, Asura_Container_Create_Stream &, float);
    void ProcessOverrideState(const Asura_Message_Container_OverrideState *, float);
    bool OverrideInputState(const unsigned int, const unsigned int *, const Asura_Container_OverrideFlags &, const float);
    void ProcessSharedMeshCachedData(unsigned int, Asura_Container_Create_Stream &, float);















    // match: 0x00ECAD20
    // Asura_ClientEntity_Container::ProcessProjectCreateMessageData
    virtual void ProcessProjectCreateMessageData(unsigned int uNumBytes, const void *pData) { }  // vtable +0x40

    // match: 0x00ECAD60
    // Asura_ClientEntity_Container::PostChangeInitialisation
    virtual void PostChangeInitialisation() { }  // vtable +0x44
    const Asura_Container_Blueprint *FindBlueprint(unsigned int, bool) const;
    virtual void ApplyLinearImpulseFromMsg(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const ApplyForceMsg_ImpulseData &, int); // vtable +0x48
    void ApplyLinearImpulse(const Asura_Vector_3 &, const Asura_Vector_3 &, unsigned int, bool, bool);
    void ApplyRotationalImpulse(const Asura_Euler_3 &, unsigned int, bool);
    bool LinkAnimation_BoneRelativeObjectSpace(Asura_Animation *, const Asura_Vector_3 &, const Asura_Quat &, int, unsigned int, bool);
    Asura_AnimationAttachment_Animation *LinkAnimation(Asura_Animation *, unsigned int);
    bool UnlinkAnimation(Asura_Animation *);
    bool IsDamageable() const;
    bool IsDamageable(unsigned int) const;
    float GetHealth(unsigned int) const;
    float GetMaxHealth(unsigned int) const;
    float GetHealthPercent(unsigned int) const;





















































    // match: 0x00ED2D90
    // Asura_ClientEntity_Container::GetPhysicsObject
    const Asura_Physics_Object *GetPhysicsObject(unsigned int uUniqueID) const { return GetPhysicsObject_Internal(uUniqueID); }
    // match: 0x01455C10
    // Asura_ClientEntity_Container::GetPhysicsObject
    Asura_Physics_Object *GetPhysicsObject(unsigned int uUniqueID) { return GetPhysicsObject_Internal(uUniqueID); }  // pdbx: line 518
    const Asura_Container_PhysicsBlock *GetStoredPhysicsData(unsigned int) const;
    Asura_Container_PhysicsBlock *GetStoredPhysicsData(unsigned int);
    Asura_AVector3 GetCentreOfMass(unsigned int) const;
    const Asura_Vector_3 &GetPosition(unsigned int) const;
    const Asura_Matrix_3x3 &GetOrientation(unsigned int) const;
    const Asura_Vector_3 &GetImpulse(unsigned int) const;
    const Asura_Vector_3 &GetVelocity(unsigned int) const;
    void GetAngVelocity(unsigned int, Asura_Vector_3 &) const;
    bool IsPhysicsObjectIgnored(unsigned int) const;
    int GetPhysicsObjectHandle(unsigned int) const;
    float GetInvMass(unsigned int, bool) const;
    int GetPhysicsObjectHandleByMarker(unsigned int) const;
    bool GetMarkerLocationFromHash(unsigned int, unsigned int, Asura_Vector_3 *, Asura_Matrix_3x3 *, bool) const;


    // match: 0x00EAFBE0
    // Asura_ClientEntity_Container::GetPFXCollisionPlaneNormal
    const Asura_Vector_3 &GetPFXCollisionPlaneNormal() const { return m_xPFXCollisionPlaneNormal; }
    // match: 0x00EAFC20
    // Asura_ClientEntity_Container::GetPFXCollisionPlaneOffset
    const Asura_Vector_3 &GetPFXCollisionPlaneOffset() const { return m_xPFXCollisionPlaneOffset; }  // pdbx: line 539
    void HandleEvents();
    void InitialiseEventContext();
    static void Create(const Asura_Message *);
    static void SendRequestCreateMessage(unsigned int);

    // match: 0x00E17210
    // Asura_ClientEntity_Container::FindEntity
    static Asura_ClientEntity_Container *FindEntity(unsigned int uGuid) { return s_xList.FindEntity(uGuid, true); }
    // match: 0x00E184E0
    // Asura_ClientEntity_Container::FindEntityIncludingDestroyed
    static Asura_ClientEntity_Container *FindEntityIncludingDestroyed(unsigned int uGuid) { return s_xList.FindObject(uGuid, false); }  // pdbx: line 550
    // match: 0x00ECD910
    // Asura_ClientEntity_Container::GetList
    static const Asura_Hashed_List<Asura_ClientEntity_Container> *GetList() { return &s_xList; }  // pdbx: line 551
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

    // match: 0x00ECADA0
    // Asura_ClientEntity_Container::PostCreateOrDestroyInstance
    virtual void PostCreateOrDestroyInstance() { }  // vtable +0x4C
    void MovePhysics(Asura_Physics_Object *, const Asura_Vector_3 &, const Asura_Matrix_3x3 &);
    void SetHealth(unsigned int, float, float);
    const Asura_ClientContainerInstance_Health *GetHealthInstance(unsigned int, bool *) const;
    void CopyFloatParamToInstance();
    void CopySharedMeshCachedDataToInstance();
    void RestoreLinkedAnim(Asura_Container_LinkedAnim_Data *);
    void RestoreHealth(float);
    bool UsesParentStoredPhysicsData(unsigned int) const;












    // match: 0x00ECB980
    // Asura_ClientEntity_Container::SetExternallyControlled
    void SetExternallyControlled(const bool bSet) { m_xInterface.SetExternallyControlled(bSet); }
    void SetDisableShadows(bool);
    void SetDisableCSMShadows(bool);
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
    Asura_Physics_Object *GetPhysicsObject_Internal(unsigned int) const;
};










































// vtable: 0x01962B3C
// 0x12E76: 280 bytes, unique name VAsura_Container_ClientFunctor_FindDamageableMeshes@@, property 0x0226
class Asura_Container_ClientFunctor_FindDamageableMeshes : public Asura_Container_ClientFunctor {
    // base Asura_Container_ClientFunctor at 0
    static const unsigned int uMAX_NUM_HEALTH_PER_CONTAINER = 32;
public:
    // match: 0x00F250C0
    // Asura_Container_ClientFunctor_FindDamageableMeshes::Asura_Container_ClientFunctor_FindDamageableMeshes
    Asura_Container_ClientFunctor_FindDamageableMeshes(const Asura_Vector_3 &xSourcePos, int iRigidBodyHandle, float fFarDistance) : m_xSourcePos(xSourcePos), m_iRigidBodyHandle(iRigidBodyHandle), m_fFarDistance(fFarDistance), m_uNumOutput(0) { }
    // match: 0x00F25160
    // Asura_Container_ClientFunctor_FindDamageableMeshes::GetNumOutput
    unsigned int GetNumOutput() const { return m_uNumOutput; }
    // match: 0x00F251A0
    // Asura_Container_ClientFunctor_FindDamageableMeshes::GetOutput
    void GetOutput(unsigned int uIndex, float &fDistance, unsigned int &uMeshUniqueID) const
    {
        if (uIndex < uMAX_NUM_HEALTH_PER_CONTAINER) {

            fDistance = m_afDistance[uIndex];
            uMeshUniqueID = m_auMeshID[uIndex];

            return;
        }
        ASURA_ASSERT(0, "Invalid output index.");
        fDistance = 0.0f;
        uMeshUniqueID = uASURA_CONTAINER_UNIQUE_ID_INVALID;

    }
    // match: 0x00F252A0
    virtual void Process(const Asura_ClientContainerInstance *pxEntry)
    {
        if (pxEntry->GetClassification() == AsuraContainerClass_Mesh) {

            ProcessMesh(static_cast<const Asura_ClientContainerInstance_Mesh *>(pxEntry));
        }
    }
    // match: 0x00F25310
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
    {
        xFlags.Reset(AsuraContainerClass_Mesh);
    }

protected:
    void ProcessMesh(const Asura_ClientContainerInstance_Mesh *pxEntry);









































































    /* 0x0008 */ const Asura_Vector_3 &m_xSourcePos;
    /* 0x000C */ const int m_iRigidBodyHandle;
    /* 0x0010 */ const float m_fFarDistance;
    /* 0x0014 */ unsigned int m_uNumOutput;
    /* 0x0018 */ float m_afDistance[32];
    /* 0x0098 */ unsigned int m_auMeshID[32];
};








// vtable: 0x0195CB0C
// 0x12E88: 20 bytes, unique name VAsura_Container_ClientFunctor_FindPhysicsHandle@@, property 0x0226
class Asura_Container_ClientFunctor_FindPhysicsHandle : public Asura_Container_ClientFunctor {
    // base Asura_Container_ClientFunctor at 0
public:
    // match: 0x00EBA1E0
    // Asura_Container_ClientFunctor_FindPhysicsHandle::Asura_Container_ClientFunctor_FindPhysicsHandle
    Asura_Container_ClientFunctor_FindPhysicsHandle(unsigned int uMeshGroupHash) : m_uMeshGroupHash(uMeshGroupHash), m_iHandle(-1), m_iFirstHandle(-1) { }
    // match: 0x00EBA270
    // Asura_Container_ClientFunctor_FindPhysicsHandle::GetHandle
    int GetHandle(unsigned int uIndex) const { return (uIndex != 0) ? m_iFirstHandle : m_iHandle; }
    // match: 0x00EBA2E0
    virtual void Process(const Asura_ClientContainerInstance *pxEntry)
    {
        if (pxEntry->GetClassification() == AsuraContainerClass_Mesh) {

            ProcessMesh(static_cast<const Asura_ClientContainerInstance_Mesh *>(pxEntry));
        }
    }
protected:
    void ProcessMesh(const Asura_ClientContainerInstance_Mesh *);
    /* 0x0008 */ const unsigned int m_uMeshGroupHash;
    /* 0x000C */ int m_iHandle;
    /* 0x0010 */ int m_iFirstHandle;
};

// guess: AnyMeshRendered_Functor: its out-of-line functions are in asura_cliententity_container.cpp (3)
// vtable: 0x0195DA58
// 0x1F0FB: 12 bytes, unique name VAnyMeshRendered_Functor@@, property 0x0226
class AnyMeshRendered_Functor : public Asura_Container_ClientFunctor {
    // base Asura_Container_ClientFunctor at 0
public:
    AnyMeshRendered_Functor();
    virtual void Process(const Asura_ClientContainerInstance *);
    bool GetResult() const;
    /* 0x0008 */ bool m_bResult;
};

// guess: Asura_Container_ClientFunctor_ApplyImpulse: its out-of-line functions are in asura_cliententity_container.cpp (5)
// vtable: 0x0195D6F0
// 0x1F0C3: 28 bytes, unique name VAsura_Container_ClientFunctor_ApplyImpulse@@, property 0x0226
class Asura_Container_ClientFunctor_ApplyImpulse : public Asura_Container_ClientFunctor_NonConst {
    // base Asura_Container_ClientFunctor_NonConst at 0
public:
    Asura_Container_ClientFunctor_ApplyImpulse(const Asura_Vector_3 &, const Asura_Vector_3 &, const Asura_Vector_3 &, const ApplyForceMsg_ImpulseData &, int);
    virtual void Process(Asura_ClientContainerInstance *);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &) const;
protected:
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *);
    virtual void ApplyImpulse(Asura_ClientContainerInstance_Mesh *, const Asura_Vector_3 &, const Asura_Vector_3 &, bool); // vtable +0x0C
    /* 0x0008 */ const Asura_Vector_3 &m_xSourcePos;
    /* 0x000C */ const Asura_Vector_3 &m_xDirectionFromMsg;
    /* 0x0010 */ const Asura_Vector_3 &m_xOffsetFromCentreOfMass;
    /* 0x0014 */ const ApplyForceMsg_ImpulseData &m_xImpulseData;
    /* 0x0018 */ int m_iRigidBodyHandle;
};

// guess: Asura_Container_ClientFunctor_IsDamageable: its out-of-line functions are in asura_cliententity_container.cpp (5)
// vtable: 0x0195D694
// 0x1F0AF: 12 bytes, unique name VAsura_Container_ClientFunctor_IsDamageable@@, property 0x0226
class Asura_Container_ClientFunctor_IsDamageable : public Asura_Container_ClientFunctor {
    // base Asura_Container_ClientFunctor at 0
public:
    Asura_Container_ClientFunctor_IsDamageable();
    bool IsDamageable() const;
    virtual void Process(const Asura_ClientContainerInstance *);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &) const;
private:
    void ProcessHealth(const Asura_ClientContainerInstance_Health *const);
    /* 0x0008 */ bool m_bDamageable;
};

// guess: Asura_Container_ClientFunctor_RelinkAnimation: its out-of-line functions are in asura_cliententity_container.cpp (5)
// vtable: 0x0195DA24
// 0x1F0EA: 16 bytes, unique name VAsura_Container_ClientFunctor_RelinkAnimation@@, property 0x0226
class Asura_Container_ClientFunctor_RelinkAnimation : public Asura_Container_ClientFunctor_NonConst {
    // base Asura_Container_ClientFunctor_NonConst at 0
public:
    Asura_Container_ClientFunctor_RelinkAnimation(Asura_Container_LinkedAnim_Data *, bool);
    virtual void Process(Asura_ClientContainerInstance *);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &) const;
    bool WasRelinkedSuccessfully() const;
protected:
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *);
private:
    /* 0x0008 */ Asura_Container_LinkedAnim_Data *m_pxData;
    /* 0x000C */ bool m_bRelinked;
    /* 0x000D */ const bool m_bCanChangeBoneID;
};

// guess: Asura_Container_ClientFunctor_RestoreHealth: its out-of-line functions are in asura_cliententity_container.cpp (5)
// vtable: 0x0195D668
// 0x1F09B: 20 bytes, unique name VAsura_Container_ClientFunctor_RestoreHealth@@, property 0x0226
class Asura_Container_ClientFunctor_RestoreHealth : public Asura_Container_ClientFunctor_NonConst {
    // base Asura_Container_ClientFunctor_NonConst at 0
public:
    Asura_Container_ClientFunctor_RestoreHealth(Asura_Container_StorageArray<float> &, float);
    bool HasDataChanged() const;
    virtual void Process(Asura_ClientContainerInstance *);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &) const;
private:
    void ProcessHealth(Asura_ClientContainerInstance_Health *const);
    void ProcessCollection(Asura_ClientContainerInstance_Collection *const);
    /* 0x0008 */ Asura_Container_StorageArray<float> &m_xFloatStorage;
    /* 0x000C */ float m_fServerTime;
    /* 0x0010 */ bool m_bDataChanged;
};

// guess: Asura_Container_ClientFunctor_UnlinkAnimation: its out-of-line functions are in asura_cliententity_container.cpp (5)
// vtable: 0x0195D904
// 0x1F0D6: 16 bytes, unique name VAsura_Container_ClientFunctor_UnlinkAnimation@@, property 0x0226
class Asura_Container_ClientFunctor_UnlinkAnimation : public Asura_Container_ClientFunctor_NonConst {
    // base Asura_Container_ClientFunctor_NonConst at 0
public:
    Asura_Container_ClientFunctor_UnlinkAnimation(Asura_Animation *);
    virtual void Process(Asura_ClientContainerInstance *);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &) const;
    bool WasUnlinkedSuccessfully() const;
protected:
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *);
private:
    /* 0x0008 */ Asura_Animation *m_pxAnimationToUnlink;
    /* 0x000C */ bool m_bUnlinked;
};
