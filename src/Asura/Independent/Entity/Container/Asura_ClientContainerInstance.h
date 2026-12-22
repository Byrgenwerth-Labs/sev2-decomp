#pragma once

#include "Collections/Asura_Collection_BinaryTree.h"
#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Deprecated/Asura_LinkList.h"
#include "Core/Events/Asura_Event.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_ContainerInstance.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Light/Asura_Photon.h"
#include "Physics/Asura_Physics_Object.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "SpecialFX/Asura_Corona_System.h"
#include "SpecialFX/Asura_Lightshaft.h"
#include "Volume/Asura_VolumeGroup.h"

class ApplyForceMsg_ImpulseData;
class Asura_Animation;
class Asura_AnimationAttachment_ContainerInstance_Internal;
class Asura_AnimationAttachment_RenderCB;
class Asura_Bounding_Box;
class Asura_ClientContainerInstance;
class Asura_ClientContainerInstance_Attachment;
class Asura_ClientContainerInstance_Collection;
class Asura_ClientContainerInstance_Health;
class Asura_ClientContainerInstance_Mesh;
class Asura_ClientContainerInstance_Physics;
class Asura_ClientEntity_Container;
template <typename T1, typename T2, typename T3> class Asura_Collection_SortedVector;
template <typename T> class Asura_ConstIterator_RandomAccess;
class Asura_ContainerInterface_ClientInstance;
class Asura_Container_InputStateWithOverride;
class Asura_Container_OverrideFlags;
class Asura_Container_SharedMeshCachedData;
class Asura_Container_UID_Relative;
template <typename T> class Asura_ContainerRegisterClientInstance;
class Asura_Entity_PFX_Effect_Data;
class Asura_Euler_3;
class Asura_EventContextCollection;
namespace Asura_GeneralPurposeFunctors { template <typename T> struct LessThan; }
template <typename T> class Asura_Iterator_RandomAccess;
class Asura_LOS_InputData;
class Asura_LOS_OutputData;
class Asura_Matrix_3x3;
class Asura_Physics_Constraint;
class Asura_Physics_Constraint_OneBody;
class Asura_Physics_Constraint_TwoBody;
class Asura_Physics_RigidBodyInstance;
class Asura_Quat;
template <typename T> class Asura_ReferenceWrapper;
class Asura_ServerEntity_Container;
class Asura_ServerEntity_PhysicalObject;
class Asura_ShadowParameters;
class Asura_Vector_2;
class Asura_Vector_3;
class Asura_WaypointBlockerLink;
// vtable: 0x0191FC0C
class Asura_Container_ClientFunctor : public Asura_Container_Functor {
public:
    // match: 0x00B9FFA0
    Asura_Container_ClientFunctor() { }
    virtual void Process(const Asura_ClientContainerInstance *) = 0; // vtable +0x08
};
// vtable: 0x0195ACB8
class Asura_Container_ClientFunctor_NonConst : public Asura_Container_Functor {
public:
    // match: 0x00E9F070
    Asura_Container_ClientFunctor_NonConst() { }
    virtual void Process(Asura_ClientContainerInstance *) = 0; // vtable +0x08
};











// vtable: 0x0195CED4
class Asura_Container_ClientFunctor_SetExternallyControlled : public Asura_Container_ClientFunctor_NonConst {
public:
    // match: 0x00EBD120
    Asura_Container_ClientFunctor_SetExternallyControlled(bool bExternallyControlled) : m_bExternallyControlled(bExternallyControlled) { }
private:
    Asura_Container_ClientFunctor_SetExternallyControlled();
    Asura_Container_ClientFunctor_SetExternallyControlled(const Asura_Container_ClientFunctor_SetExternallyControlled &);
public:
    virtual void Process(Asura_ClientContainerInstance *pxEntry);
    typedef Asura_Container_ClientFunctor_NonConst PARENT;
private:
    /* 0x0008 */ bool m_bExternallyControlled;
    Asura_Container_ClientFunctor_SetExternallyControlled &operator=(const Asura_Container_ClientFunctor_SetExternallyControlled &);
};

// pdbx: 0x127E9, 12 bytes
class Asura_ContainerIdentifier_ClientInstance {
public:
    Asura_ContainerIdentifier_ClientInstance(const Asura_ClientContainerInstance &xInstance, unsigned int uContextHash);
    Asura_ContainerIdentifier_ClientInstance(const Asura_Container_Handle &xHandle, unsigned int uUniqueID, unsigned int uContextHash);
    Asura_ContainerIdentifier_ClientInstance(const Asura_ContainerIdentifier_ClientInstance &xOther);
private:
    Asura_ContainerIdentifier_ClientInstance();
public:





















    // match: 0x00EF72C0
    bool operator<(const Asura_ContainerIdentifier_ClientInstance &xOther) const
    {
        if (m_xHandle < xOther.m_xHandle) {

            return true;

        } else if (m_xHandle == xOther.m_xHandle) {

            if (m_uUniqueID < xOther.m_uUniqueID) {

                return true;

            } else if (m_uUniqueID == xOther.m_uUniqueID) {

                return m_uContextHash < xOther.m_uContextHash;

            } else {

                return false;
            }

        } else {

            return false;
        }
    }
    Asura_ClientContainerInstance *GetInstance() const;



    Asura_Container_Handle GetHandle() const { return m_xHandle; } // match: 0x00EEE240
    unsigned int GetUniqueID() const { return m_uUniqueID; } // match: 0x00EEE2A0
    unsigned int GetContextHash() const { return m_uContextHash; } // match: 0x00EEE450
private:
    /* 0x0000 */ Asura_Container_Handle m_xHandle;
    /* 0x0004 */ unsigned int m_uUniqueID;
    /* 0x0008 */ unsigned int m_uContextHash;
    Asura_ContainerIdentifier_ClientInstance &operator=(const Asura_ContainerIdentifier_ClientInstance &);
};

































// pdbx: 0x127F4, 28 bytes
class Asura_ContainerInstance_Properties {
public:
    Asura_ContainerInstance_Properties(Asura_ClientEntity_Container *pxOwner, unsigned int uEntityGuid) : m_iNumRenderShadow(0), m_iNumPhysics(0), m_iNumDynamicPhysics(0), m_iNumLOS(0), m_uNumHealthInstances(0u), m_pxOwner(pxOwner), m_uEntityGuid(uEntityGuid) { } // match: 0x00B9FA30
    bool AddDynamicPhysics(Asura_Physics_Object *pxPhysics, unsigned int uUniqueID_Storage, unsigned int uUniqueID_Mesh, bool bShouldInitFromShared, bool bCullingAllowed);
    // match: 0x00E9E1C0
    unsigned int GetOwnerGuid() const { return m_uEntityGuid; }
    /* 0x0000 */ int m_iNumRenderShadow;
    /* 0x0004 */ int m_iNumPhysics;
    /* 0x0008 */ int m_iNumDynamicPhysics;
    /* 0x000C */ int m_iNumLOS;
    /* 0x0010 */ unsigned int m_uNumHealthInstances;
private:
    /* 0x0014 */ Asura_ClientEntity_Container *const m_pxOwner;
    /* 0x0018 */ const unsigned int m_uEntityGuid;
};



























































// vtable: 0x0195A8E0
class Asura_ClientContainerInstance : public Asura_ContainerInstance {
public:
    friend class Asura_Container_System; // guess: Asura_Container_System::DestroyClientInstance (0x00EECF40 +0x0135) deletes through the protected destructor
    typedef Asura_ContainerInstance PARENT;
    unsigned int GetContainerHash() const;
    unsigned int GetClassification() const;
    // match: 0x00EA2310
    unsigned int GetOwnerGuid() const { return m_uOwnerGuid; }
    unsigned int GetClassificationSkipAttachment() const;
    virtual bool ChangeState(const Asura_Container_InputState &xInputState) { return true; } // match: 0x00E9C750 // vtable +0x08
    virtual void SetStrobe(bool bStrobeOn); // vtable +0x0C
    void SetParam(float fValue) { SetParam_Float(fValue); } // match: 0x00ECEAB0
    void SetParam(const Asura_Container_SharedMeshCachedData &xData) { SetParam_SharedMeshCachedData(xData); } // match: 0x00ED4790
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation); // vtable +0x10
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation); // vtable +0x14
    virtual void Render(unsigned int uOverallRenderFlags, const Asura_ContainerTraversalFlags &xTraversalFlags) { } // match: 0x00E9C790 // vtable +0x18
    virtual void RegisterShadow(bool bShadowsDisabled, bool bCSMShadowsDisabled) { } // match: 0x00E9C7D0 // vtable +0x1C
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, unsigned int uRenderFlags) const { } // match: 0x00E9C810 // vtable +0x20
    const Asura_Container &GetBaseContainer() const;
    void DebugRender_Default(Asura_Vector_2 &xTextPosition, const char *szElementName) const { DebugRender_DefaultBase(xTextPosition, szElementName, IsDisabled()); } // match: 0x00EA6450
    virtual void SetTexturePriority(); // vtable +0x24
    bool IsEnabled() const { return !GetFlag(32u); } // match: 0x00EA2960
    bool IsDisabled() const { return GetFlag(32u); } // match: 0x00EA2350
    void DisableInstance() { if (IsEnabled()) { SetFlag(32u); OnDisableInstance(); } } // match: 0x00EA55F0
    void EnableInstance() { if (IsDisabled()) { ResetFlag(32u); OnEnableInstance(); } } // match: 0x00EA7280
    virtual bool GetTightBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const { return false; } // match: 0x00E9C850 // vtable +0x28
    virtual bool GetCoarseBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const { return false; } // match: 0x00E9C890 // vtable +0x2C
    virtual bool GetRenderAABB(Asura_Bounding_Box &xAABB) const { return false; } // match: 0x00E9C8D0 // vtable +0x30
    virtual bool LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const; // vtable +0x34
    virtual Asura_Animation *GetAnimation() const { return NULL; } // match: 0x00E9C910 // vtable +0x38
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData); // vtable +0x3C
    virtual bool FindMarkerPoint(Asura_ClientContainerInstance_Attachment *pxAttachment) { return false; } // match: 0x00E9C950 // vtable +0x40
    virtual Asura_ClientContainerInstance *FindByMarker(unsigned int uMarkerHash) { return NULL; } // match: 0x00E9C990 // vtable +0x44
    virtual void SetAttachedToMarkerPoint() { SetFlag(1u); } // match: 0x00E9C9D0 // vtable +0x48
    bool IsAttachedToMarker() const { return GetFlag(1u); } // match: 0x00EA11E0
    virtual void OnAttachedTo() { } // match: 0x00E9CA80 // vtable +0x4C
    virtual bool GetGraphColour(Asura_Container_GraphColour_Output &xOutput) { return false; } // match: 0x00E9CAC0 // vtable +0x54
    virtual bool GetGraphColour(Asura_Container_GraphColour_Output &xCurrent, Asura_Container_GraphColour_Output &xMin, Asura_Container_GraphColour_Output &xMax, bool bGetFinalStateMinMax) { return false; } // match: 0x00E9CB00 // vtable +0x50
    virtual Asura_ClientContainerInstance *GetRelevantInstance() { return this; } // match: 0x00E9CB40 // vtable +0x58
    virtual Asura_ClientContainerInstance *FindFromUniqueID_Internal(Asura_Container_UID_Relative xRelativeUID) { return xRelativeUID.IsThisNode() ? this : NULL; } // match: 0x00E9CB80 // vtable +0x5C
    Asura_ClientContainerInstance *FindFromUniqueID(unsigned int uUniqueID) { return FindFromUniqueID_Internal(Asura_Container_UID_Relative(uUniqueID)); } // match: 0x00E9E9C0
    const Asura_ClientContainerInstance *FindFromUniqueID(unsigned int uUniqueID) const { return const_cast<Asura_ClientContainerInstance *>(this)->FindFromUniqueID_Internal(Asura_Container_UID_Relative(uUniqueID)); } // match: 0x00E9EB20
    Asura_ClientContainerInstance_Mesh *FindFromUniqueID_Mesh(unsigned int uUniqueID);
    const Asura_ClientContainerInstance_Mesh *FindFromUniqueID_Mesh(unsigned int uUniqueID) const;
    Asura_ClientContainerInstance_Collection *FindFromUniqueID_Collection(unsigned int uUniqueID);
    const Asura_ClientContainerInstance_Collection *FindFromUniqueID_Collection(unsigned int uUniqueID) const;
    const Asura_ClientContainerInstance_Collection *FindFromUniqueID_CollectionOrParent(unsigned int uUniqueID) const;
    Asura_ClientContainerInstance_Health *FindFromUniqueID_Health(unsigned int uUniqueID);
    const Asura_ClientContainerInstance_Health *FindFromUniqueID_Health(unsigned int uUniqueID) const;
    virtual Asura_ClientContainerInstance *FindFromHash(unsigned int uHash); // vtable +0x60
    const Asura_ClientContainerInstance *FindFromHash(unsigned int) const;
    bool IsForcedOff() const { return GetFlag(128u); } // match: 0x00EA23B0
    Asura_ClientContainerInstance *GetParent();
    const Asura_ClientContainerInstance_Collection *GetParentCollection() const { return m_pxParentCollection; } // match: 0x00F25760
    Asura_ClientContainerInstance_Collection *GetParentCollection() { return m_pxParentCollection; } // match: 0x00EBC170
    virtual Asura_ClientContainerInstance *FindFromRigidBodyHandle(int iHandle) { return NULL; } // match: 0x00E9CC30 // vtable +0x64
    virtual void Traverse(Asura_Container_ClientFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const; // vtable +0x6C
    virtual void Traverse(Asura_Container_ClientFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags); // vtable +0x68
    void Traverse(Asura_Container_ClientFunctor &xFunctor) const { Asura_ContainerTraversalFlags xFlags; xFunctor.GetTraversalFlags(xFlags); Traverse(xFunctor, xFlags); } // match: 0x00BA15E0
    void Traverse(Asura_Container_ClientFunctor_NonConst &xFunctor) { Asura_ContainerTraversalFlags xFlags; xFunctor.GetTraversalFlags(xFlags); Traverse(xFunctor, xFlags); } // match: 0x00BA1170
    bool GetGraphColourCurrentMinMaxFromCollection(Asura_Container_GraphColour_Output &xCurrent, Asura_Container_GraphColour_Output &xMin, Asura_Container_GraphColour_Output &xMax, bool bGetFinalStateMinMax) const;
    bool IsStrobeEnabledForCollection() const;
    void SetIgnorePhysics(bool bIgnore);
    unsigned int GetLastFrameRendered() const { return m_uLastFrameRendered; } // match: 0x00EEC830
    Asura_ContainerInterface_ClientInstance &GetInterface();
    const Asura_ContainerInterface_ClientInstance &GetInterface() const { return m_xInterface; } // match: 0x00E9C010
    const Asura_Vector_3 &GetCachedPosition() const { return m_xCachedPosition; } // match: 0x00EBD010
    const Asura_Matrix_3x3 &GetCachedOrientation() const;
    bool HasPositionChangedThisFrame() const;
    virtual void OnDisableInstance(); // vtable +0x70
    virtual void OnExternalMovement() { } // match: 0x00E9CC70 // vtable +0x74
    virtual void OnEnableInstance(); // vtable +0x78
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent); // vtable +0x7C
    virtual void OnStateChange(); // vtable +0x80
    virtual void OnTick(); // vtable +0x84
    virtual void OnTimerExpired(unsigned int uContextHash); // vtable +0x88
    virtual bool HasOnParentStateChangeEvent() const { return false; } // match: 0x00E9CCB0 // vtable +0x8C
    virtual void UpdateCachedBoundingBox() { } // match: 0x00E9CCF0 // vtable +0x90
    virtual bool HasCachedBoundingBox() const { return false; } // match: 0x00E9CD30 // vtable +0x94
protected:
    virtual void SetParam_Float(float fValue) { } // match: 0x00E9CD70 // vtable +0x98
    virtual void SetParam_SharedMeshCachedData(const Asura_Container_SharedMeshCachedData &xData) { } // match: 0x00E9CDB0 // vtable +0x9C
    Asura_ClientContainerInstance(const Asura_Container &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance() { } // match: 0x00E9CE60
    static Asura_ClientContainerInstance *ConvertChild(Asura_ClientContainerInstance *pxChild) { return pxChild ? pxChild->GetRelevantInstance() : NULL; } // match: 0x00EA7820
    bool GetGraphColourFromCollection(Asura_Container_GraphColour_Output &xOutput);
    bool CanRender() const;
    void BeginInitialisation(Asura_ClientContainerInstance_Collection *pxParentCollection, const Asura_ContainerInstance_Properties &xData);
    void EndInitialisation();
    bool ValidateBoundingBox(const Asura_Bounding_Box &xBB) const;
    bool RegisterRender();
    bool UnregisterRender();
    bool CanIgnoreEventRegistration() const;
    bool RegisterEvent_OnTick();
    bool UnregisterEvent_OnTick();
    bool IsRegisteredForEvent_OnTick();
    bool RegisterEvent_OnExternalMovement();
    bool UnregisterEvent_OnExternalMovement();
    bool RegisterEvent_OnTimerExpired(float fDuration, unsigned int uContextHash);
    bool HasPositionChanged(const Asura_Vector_3 &xNewPos, const Asura_Matrix_3x3 &xNewOri) const;
    /* 0x001C */ unsigned int m_uOwnerGuid;
    /* 0x0020 */ Asura_ContainerInterface_ClientInstance &m_xInterface;
    /* 0x0024 */ Asura_ClientContainerInstance_Collection *m_pxParentCollection;
    /* 0x0028 */ mutable unsigned int m_uLastFrameRendered;
    /* 0x002C */ unsigned int m_uLastFramePositionChanged;
    /* 0x0030 */ Asura_Vector_3 m_xCachedPosition;
    /* 0x003C */ Asura_Matrix_3x3 m_xCachedOrientation;
};
// vtable: 0x0195ACC8
class Asura_ClientContainerInstance_Mesh : public Asura_ClientContainerInstance {
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_Mesh ContainerType;
    Asura_ClientContainerInstance_Mesh(const Asura_Container_Mesh &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    // match: 0x00E9F490
    virtual Asura_Animation *GetAnimation() const { return m_pxAnimation; }
    const Asura_Physics_Object *GetPhysicsObject() const { return m_pxPhysicsObject; } // match: 0x00BA04A0
    Asura_Physics_Object *GetPhysicsObject() { return m_pxPhysicsObject; } // match: 0x00EAA6C0
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void Render(unsigned int uOverallRenderFlags, const Asura_ContainerTraversalFlags &xTraversalFlags);
    virtual void RegisterShadow(bool bShadowsDisabled, bool bCSMShadowsDisabled);
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, unsigned int uRenderFlags) const;
    virtual void SetTexturePriority();
    virtual bool GetTightBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const;
    virtual bool GetCoarseBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const;
    virtual bool GetRenderAABB(Asura_Bounding_Box &xAABB) const;
    virtual bool LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const;
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    virtual bool FindMarkerPoint(Asura_ClientContainerInstance_Attachment *pxAttachment);
    virtual Asura_ClientContainerInstance *FindByMarker(unsigned int uMarkerHash);
    virtual void SetAttachedToMarkerPoint();
    virtual void OnAttachedTo();
    virtual void ApplyImpulse(const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass); // vtable +0xA0
    virtual void ApplyRotationalImpulse(const Asura_Euler_3 &xImpulse, bool bIgnoreMass); // vtable +0xA4
    virtual Asura_ClientContainerInstance *FindFromRigidBodyHandle(int iHandle);
    bool IsIgnoreForDamage() const;
    bool GetBasePosOriForAttachment(bool bUseCentreOfObject, Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation) const;
    bool GetBasePosOriForAttachmentCache(Asura_Vector_3 &xPosition_Centre, Asura_Vector_3 &xPosition_Pivot, Asura_Quat &xOrientQuat) const;
    const Asura_Container_Mesh &GetContainer() const { return static_cast<const Asura_Container_Mesh &>(m_xContainer); } // match: 0x00E9F880
    void SetIgnorePhysicsFlag(bool bIgnore);
    void SetExternallyControlled(bool bSet);
    bool IsExternallyControlled() const { return m_ePhysicsTypeBeforeExternalControl != NUM_ASURA_PHYSICS_OBJECT_TYPES; } // match: 0x00EA1240
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    unsigned int GetAnimationControllerHash() const { return m_uAnimationControllerHash; } // match: 0x00E9F8C0
    void SetAnimationControllerHash(unsigned int uControllerHash) { m_uAnimationControllerHash = uControllerHash; } // match: 0x00EA0BD0
    virtual void OnExternalMovement();
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent);
    virtual void OnTick();
    virtual void OnTimerExpired(unsigned int uContextHash);
    virtual void UpdateCachedBoundingBox();
    virtual bool HasCachedBoundingBox() const { return true; } // match: 0x00E9F4D0
    bool ShouldNotifyParentOnAnimFinished() const;
protected:
    virtual ~Asura_ClientContainerInstance_Mesh();
    virtual void SetParam_Float(float fValue) { SetAnimTimer(fValue); } // match: 0x00E9F510
    void CreateAnimation(const Asura_Container_Mesh *pxContainer);
    void SetParamFromContainer(const Asura_Container_Mesh *pxContainer);
    void CreatePhysicsObject(const Asura_Container_Mesh *pxContainer);
    void DestroyPhysicsObject();
    void MovePhysics(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void CopyPhysicsProperties();
    void UpdateFromGraphColour();
    void SetAnimTimer(float fAnimTimer);
    bool ShouldFreezeAnimation() const;
    void UpdatePhysicsFlags();
    void BlockLinks(const Asura_Container_Mesh &xContainerMesh, bool bBlock);
    bool GetDontRenderFlag() const;
    /* 0x0060 */ Asura_Animation *m_pxAnimation;
    /* 0x0064 */ Asura_Physics_Object *m_pxPhysicsObject;
    /* 0x0068 */ bool m_bAABBValid;
    /* 0x006C */ Asura_Bounding_Box m_xAABB;
    /* 0x0084 */ unsigned int m_uAnimationControllerHash;
    /* 0x0088 */ float m_fInitialAnimTimer;
    /* 0x008C */ float m_fCreatedLocalTime;
    /* 0x0090 */ ASURA_PHYSICS_OBJECT_TYPE m_ePhysicsTypeBeforeExternalControl;
};
// vtable: 0x0195AFC8
class Asura_ClientContainerInstance_SoundEvent : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_SoundEvent>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_SoundEvent ContainerType;
    virtual void SetStrobe(bool bStrobeOn);
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    // match: 0x00EA5BC0
    const Asura_Container_SoundEvent &GetContainer() const { return static_cast<const Asura_Container_SoundEvent &>(m_xContainer); }
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent);
    virtual void OnEventFinished(); // vtable +0xA0
    virtual void OnTimerExpired(unsigned int uContextHash);
    virtual void OnTick();
protected:
    Asura_ClientContainerInstance_SoundEvent(const Asura_Container_SoundEvent &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_SoundEvent();
    void CreateSound(bool bUpdateStrobe);
    /* 0x0060 */ int m_iSoundEventHandle;
};

// vtable: 0x0195B138
class Asura_ClientContainerInstance_Collection : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Collection>; // guess: its CreateInstance calls the protected constructor
public:
    struct CachedChildData;
    class MeshGroupAnimData;
    class CachedAnimTimers;
    struct CachedChildData {
        CachedChildData() { Reset(); } // match: 0x00EA69A0
        void Reset() { ResetColourGraphs(); m_ucPhysics = 255; m_ucSharedPhysics = 255; m_ucMeshAttach = 255; } // match: 0x00EA6A00
        void ResetColourGraphs() { m_aucGraph[0] = m_aucGraph[1] = m_aucGraph[2] = m_aucGraph[3] = 255; m_ucNumGraphColours = 255; } // match: 0x00EA6A70
        /* 0x0000 */ unsigned char m_aucGraph[4];
        /* 0x0004 */ unsigned char m_ucNumGraphColours;
        /* 0x0005 */ unsigned char m_ucPhysics;
        /* 0x0006 */ unsigned char m_ucSharedPhysics;
        /* 0x0007 */ unsigned char m_ucMeshAttach;
    };
    class MeshGroupAnimData {
    public:
        MeshGroupAnimData() : m_uAnimHash(0u), m_uMeshGroupHash(0u) { m_fParametricTimer = 0.0f; m_iAnimFlags = 0; } // match: 0x00EAD150
        unsigned int GetGuid() const { return m_uMeshGroupHash; } // match: 0x00EBDC50
        /* 0x0000 */ unsigned int m_uAnimHash;
        /* 0x0004 */ unsigned int m_uMeshGroupHash;
        /* 0x0008 */ float m_fParametricTimer;
        /* 0x000C */ int m_iAnimFlags;
    };
    class CachedAnimTimers {
    public:
        CachedAnimTimers() { Reset(); } // match: 0x00EA6AD0
        void Reset();
        bool GetAnimTimer(unsigned int uAnimHash, unsigned int uMeshGroupHash, float &fTimer) const;
        bool StoreAnimTimer(unsigned int uAnimHash, unsigned int uMeshGroupHash, float fTimer, int iAnimFlags);
        const Asura_ClientContainerInstance_Collection::MeshGroupAnimData *GetMeshGroup(unsigned int uMeshGroupHash) const;
    private:
        /* 0x0000 */ Asura_LinkList<Asura_ClientContainerInstance_Collection::MeshGroupAnimData> m_xList;
    };
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_Collection ContainerType;
    typedef Asura_Collection_Vector<Asura_ClientContainerInstance *> ChildCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > ChildIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > ChildConstIterator;
    typedef Asura_Collection_Vector<Asura_Event::Cache *> EventCacheCollection;
    typedef Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Event::Cache *> > EventCacheIterator;
    typedef Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Event::Cache *> > EventCacheConstIterator;
    virtual bool ChangeState(const Asura_Container_InputState &xInputState);
    virtual void SetStrobe(bool bStrobeOn);
    bool IsOff() const { return m_xInputState.IsOff(); } // match: 0x00EA78A0
    const Asura_Container_InputState &GetCurrentState() const { return m_xInputState; } // match: 0x00ECE860
    void SetInputStateOverride(const Asura_Container_InputStateWithOverride &xNewInputState);
    void SetInputStateOverrideFlags(const Asura_Container_OverrideFlags &);
    void SetInputStateOverrideStickyFlag() { m_xStateOverrideFlags.SetSticky(); } // match: 0x00ECEB20
    // match: 0x00ECF1F0
    void ResetInputStateOverride() { m_xStateOverrideFlags.Reset(); }
    const Asura_Container_OverrideFlags &GetInputStateOverrideFlags() const { return m_xStateOverrideFlags; } // match: 0x00ECE8A0
    // match: 0x00ECF290
    bool HasInputStateOverrides() const { return m_xStateOverrideFlags.HasOverrides(); }
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void Render(unsigned int uOverallRenderFlags, const Asura_ContainerTraversalFlags &xTraversalFlags);
    virtual void RegisterShadow(bool bShadowsDisabled, bool bCSMShadowsDisabled);
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, unsigned int uRenderFlags) const;
    virtual void SetTexturePriority();
    virtual bool GetTightBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const;
    virtual bool GetCoarseBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const;
    virtual bool GetRenderAABB(Asura_Bounding_Box &xAABB) const;
    virtual bool LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const;
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    virtual bool FindMarkerPoint(Asura_ClientContainerInstance_Attachment *pxAttachment);
    virtual Asura_ClientContainerInstance *FindByMarker(unsigned int uMarkerHash);
    virtual void SetAttachedToMarkerPoint();
    unsigned int WakeUpPhysics();
    virtual bool GetGraphColour(Asura_Container_GraphColour_Output &xOutput);
    virtual bool GetGraphColour(Asura_Container_GraphColour_Output &xCurrent, Asura_Container_GraphColour_Output &xMin, Asura_Container_GraphColour_Output &xMax, bool bGetFinalStateMinMax);
    virtual Asura_ClientContainerInstance *GetRelevantInstance() { return NULL; } // match: 0x00EA6830
    virtual Asura_ClientContainerInstance *FindFromUniqueID_Internal(Asura_Container_UID_Relative xRelativeUID);
    virtual Asura_ClientContainerInstance *FindFromHash(unsigned int uHash);
    virtual Asura_ClientContainerInstance *FindFromRigidBodyHandle(int iHandle);
    const Asura_ClientContainerInstance_Health *FindHealth(bool bEnabledOnly) const;
    const Asura_ClientContainerInstance_Physics *FindPhysics() const;
    Asura_ClientContainerInstance_Mesh *FindSharedPhysicsMesh();
    const Asura_Quat &GetSharedOrientQuat() const { return m_xSharedOrientQuat; } // match: 0x00F18C90
    const Asura_Vector_3 &GetSharedPosition_Centre() const { return m_xSharedPosition_Centre; } // match: 0x00F18CD0
    const Asura_Vector_3 &GetSharedPosition_Pivot() const { return m_xSharedPosition_Pivot; } // match: 0x00F18D10
    bool IsMeshAttachDataValid() const { return m_xCachedChildData.m_ucMeshAttach != 255; } // match: 0x00F18D50
    const Asura_Container_Blueprint *FindBlueprint(unsigned int uBlueprintTypeHash, bool bIncludeDisabled) const;
    bool HasDamageOverrideChanged(float fOldHealthPercent, float fNewHealthPercent) const;
    bool GetBasePosOriForAttachment(bool bUseCentreOfObject, Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation);
    bool GetBasePosOriForAttachmentCache(Asura_Vector_3 &xPosition_Centre, Asura_Vector_3 &xPosition_Pivot, Asura_Quat &xOrientQuat) const;
    virtual void Traverse(Asura_Container_ClientFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const;
    virtual void Traverse(Asura_Container_ClientFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags);
    bool HasEvents() const { return 0u < m_xEventCacheCollection.GetSize(); } // match: 0x00EBC1B0
    void HandleEvents(Asura_EventContextCollection &xContexts);
    virtual bool HasOnParentStateChangeEvent() const { return GetContainer().HasOnParentStateChangeEvent(); } // match: 0x00EA6870
    void StoreAnimTimer(unsigned int uAnimHash, unsigned int uMeshGroupHash, float fTimer, int iAnimFlags);
    float RestoreAnimTimer(unsigned int uAnimHash, unsigned int uMeshGroupHash, bool bRestore, bool bRandomise, float fSavedTime);
    bool GetTweenData(unsigned int uAnimHash, unsigned int uMeshGroupHash, unsigned int &uOldAnimHash, float &fOldAnimTime, int &iOldAnimFlags) const;
    unsigned int GetNumChildren() const;
    Asura_Collection_Vector<Asura_ClientContainerInstance *> &GetChildCollection() { return m_xChildCollection; } // match: 0x00EBC210
    const Asura_Collection_Vector<Asura_ClientContainerInstance *> &GetChildCollection() const;
    Asura_ClientContainerInstance *GetChild(unsigned int uIndex) { if (m_xChildCollection.IsIndexValid(uIndex)) { return m_xChildCollection[uIndex]; } else { return NULL; } } // match: 0x00E9E7F0
    const Asura_ClientContainerInstance *GetChild(unsigned int uIndex) const { return const_cast<Asura_ClientContainerInstance_Collection *>(this)->GetChild(uIndex); } // match: 0x00E9EDA0
    const Asura_Container_Collection &GetContainer() const { return static_cast<const Asura_Container_Collection &>(m_xContainer); } // match: 0x00EA6920
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    virtual void OnDisableInstance();
    virtual void OnEnableInstance();
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent);
    virtual void OnStateChange();
    void OnChildSpatialPropertiesChange();
    void OnChildExternalMovement(const Asura_ClientContainerInstance *pxChildThatChanged);
    void OnAnimFinished(const Asura_ClientContainerInstance_Mesh &xMesh);
    void OnAnimFinishedNotifyServer(const Asura_ClientContainerInstance_Mesh &xMesh);
    bool ShouldNotifyOnAnimFinished(const Asura_ClientContainerInstance_Mesh &xMesh) const;
    virtual bool HasCachedBoundingBox() const { return true; } // match: 0x00EA6960
    Asura_ClientContainerInstance *GetMeshInstanceAttachedTo() const;
protected:
    Asura_ClientContainerInstance_Collection(const Asura_Container_Collection &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_Collection();
    virtual void SetParam_SharedMeshCachedData(const Asura_Container_SharedMeshCachedData &xData);
    void DeleteAllEvents();
    void DeleteAllChildren();
    void RefreshCachedChildData();
    unsigned int GetSharedMeshIndex() const;
    Asura_ClientContainerInstance *GetInstanceAttachedTo() const;
    virtual void RefreshTraversalFlags(); // vtable +0xA0
public:
protected:
    /* 0x0060 */ Asura_Collection_Vector<Asura_ClientContainerInstance *> m_xChildCollection;
    /* 0x0070 */ Asura_Collection_Vector<Asura_Event::Cache *> m_xEventCacheCollection;
    /* 0x0080 */ bool m_bRenderAABBValid;
    /* 0x0084 */ Asura_Bounding_Box m_xRenderAABB;
    /* 0x009C */ Asura_Container_InputState m_xInputState;
    /* 0x00C0 */ Asura_Container_OverrideFlags m_xStateOverrideFlags;
    /* 0x00C4 */ Asura_ClientContainerInstance_Collection::CachedChildData m_xCachedChildData;
    /* 0x00CC */ Asura_ClientContainerInstance_Collection::CachedAnimTimers m_xCachedAnimTimers;
    /* 0x00D8 */ Asura_Quat m_xSharedOrientQuat;
    /* 0x00E8 */ Asura_Vector_3 m_xSharedPosition_Centre;
    /* 0x00F4 */ Asura_Vector_3 m_xSharedPosition_Pivot;
};
// vtable: 0x0195B8E8
class Asura_ClientContainerInstance_Attachment : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Attachment>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_Attachment ContainerType;
    virtual bool ChangeState(const Asura_Container_InputState &xInputState);
    unsigned int GetMarkerPointHash() const;
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void Render(unsigned int uOverallRenderFlags, const Asura_ContainerTraversalFlags &xTraversalFlags);
    virtual void RegisterShadow(bool bShadowsDisabled, bool bCSMShadowsDisabled);
    virtual void RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, unsigned int uRenderFlags) const;
    virtual bool GetTightBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const;
    virtual bool GetCoarseBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const;
    // match: 0x00EAD270
    virtual bool GetRenderAABB(Asura_Bounding_Box &xAABB) const { return m_pxChild == NULL ? false : m_pxChild->GetRenderAABB(xAABB); }
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    virtual bool FindMarkerPoint(Asura_ClientContainerInstance_Attachment *pxAttachment);
    virtual Asura_ClientContainerInstance *FindByMarker(unsigned int uMarkerHash);
    virtual void SetAttachedToMarkerPoint();
    void SetMarkerData(Asura_ClientContainerInstance_Mesh *pxMeshContainer, int iMarkerIndex, Asura_AnimationAttachment_ContainerInstance_Internal *pxAnimAttachment) { m_pxParentMeshForMarker = pxMeshContainer; m_iMarkerIndex = iMarkerIndex; m_pxAnimAttachment = pxAnimAttachment; } // match: 0x00EA4360
    const Asura_ClientContainerInstance_Mesh *GetParentMeshForMarker() const { return m_pxParentMeshForMarker; } // match: 0x00EAEAC0
    Asura_ClientContainerInstance_Mesh *GetParentMeshForMarker() { return m_pxParentMeshForMarker; } // match: 0x00ED0E20
    int GetMarkerIndex() const { return m_iMarkerIndex; } // match: 0x00EAF200
    const Asura_ClientContainerInstance *GetParentMeshForAttachment(const Asura_ClientContainerInstance *pxParentCollectionSharedMesh) const;
    Asura_ClientContainerInstance *GetChild() const { return m_pxChild; } // match: 0x00B9DC70
    bool ApplyOffset(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOri, Asura_Vector_3 &xNewPosition, Asura_Matrix_3x3 &xNewOri) const;
    virtual Asura_ClientContainerInstance *GetRelevantInstance() { return m_pxChild ? m_pxChild->GetRelevantInstance() : NULL; } // match: 0x00EAD310
    virtual Asura_ClientContainerInstance *FindFromUniqueID_Internal(Asura_Container_UID_Relative xRelativeUID) { return m_pxChild ? m_pxChild->FindFromUniqueID_Internal(xRelativeUID) : NULL; } // match: 0x00EAD3B0
    virtual Asura_ClientContainerInstance *FindFromHash(unsigned int uHash);
    virtual Asura_ClientContainerInstance *FindFromRigidBodyHandle(int iHandle) { return m_pxChild ? m_pxChild->FindFromRigidBodyHandle(iHandle) : NULL; } // match: 0x00EAD450
    bool ShouldAttachToPhysicsObject() const;
    bool GetBasePosOriForAttachment(Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation) const;
    virtual void Traverse(Asura_Container_ClientFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const;
    virtual void Traverse(Asura_Container_ClientFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags);
    const Asura_Container_Attachment &GetContainer() const { return static_cast<const Asura_Container_Attachment &>(m_xContainer); } // match: 0x00B9DCB0
    bool GetCachedData(Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation) const;
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    virtual void OnDisableInstance();
    virtual void OnEnableInstance();
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent);
    virtual void OnStateChange();
    virtual void UpdateCachedBoundingBox() { if (m_pxChild != NULL) { m_pxChild->UpdateCachedBoundingBox(); } } // match: 0x00EAD4F0
    virtual bool HasCachedBoundingBox() const { return m_pxChild ? m_pxChild->HasCachedBoundingBox() : false; } // match: 0x00EAD570
    virtual bool HasOnParentStateChangeEvent() const { return m_pxChild ? m_pxChild->HasOnParentStateChangeEvent() : false; } // match: 0x00EAD610
protected:
    Asura_ClientContainerInstance_Attachment(const Asura_Container_Attachment &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_Attachment();
    void CreateChild();
    void DeleteChild();
    void UnlinkFromParent();
    void RefreshTraversalFlags();
    /* 0x0060 */ Asura_ClientContainerInstance *m_pxChild;
    /* 0x0064 */ Asura_ClientContainerInstance_Mesh *m_pxParentMeshForMarker;
    /* 0x0068 */ unsigned int m_iMarkerIndex;
    /* 0x006C */ Asura_AnimationAttachment_ContainerInstance_Internal *m_pxAnimAttachment;
};
// vtable: 0x0195BC00
class Asura_ClientContainerInstance_PFX : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_PFX>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_PFX ContainerType;
    virtual void SetStrobe(bool bStrobeOn);
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    // match: 0x00EAFA20
    const Asura_Container_PFX &GetContainer() const { return static_cast<const Asura_Container_PFX &>(m_xContainer); }
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    virtual void OnEffectFinished(); // vtable +0xA0
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent);
    virtual void OnTimerExpired(unsigned int uContextHash);
    virtual void OnTick();
protected:
    Asura_ClientContainerInstance_PFX(const Asura_Container_PFX &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_PFX();
    void StartEffect(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void StopEffect(bool bImmediate);
    /* 0x0060 */ unsigned int m_uEffectID;
    /* 0x0064 */ bool m_bTeleport;
};
// vtable: 0x0195BD20
class Asura_ClientContainerInstance_Corona : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Corona>; // guess: its CreateInstance calls the protected constructor
public:
    // vtable: 0x0195BF00
    class PreRenderFunctor : public Asura_CoronaFunctor {
    public:
        PreRenderFunctor(Asura_ClientContainerInstance_Corona &xInstance) : m_xIdentifier(xInstance, 0u) { } // match: 0x00EB1560
        virtual void Execute(Asura_Corona &xCorona);
    private:
        /* 0x0004 */ Asura_ContainerIdentifier_ClientInstance m_xIdentifier;
    };
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_Corona ContainerType;
    virtual void SetStrobe(bool bStrobeOn);
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    const Asura_Container_Corona_Param &GetParam() const;
    const Asura_Container_Corona &GetContainer() const { return static_cast<const Asura_Container_Corona &>(m_xContainer); } // match: 0x00EB0640
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    void UpdateFromGraphColour(Asura_Corona &xCorona);
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent);
protected:
    Asura_ClientContainerInstance_Corona(const Asura_Container_Corona &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_Corona();
public:
protected:
    void UpdateCorona(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void UpdatePosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void CreateCorona();
    void DestroyCorona();
    /* 0x0060 */ int m_iCoronaHandle;
    /* 0x0064 */ Asura_ClientContainerInstance_Corona::PreRenderFunctor *m_pxPreRenderFunctor;
};
// vtable: 0x0195BF18
class Asura_ClientContainerInstance_LightShaft : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_LightShaft>; // guess: its CreateInstance calls the protected constructor
public:
    // vtable: 0x0195C0E8
    class PreRenderFunctor : public Asura_LightShaftFunctor {
    public:
        PreRenderFunctor(Asura_ClientContainerInstance_LightShaft &xInstance) : m_xIdentifier(xInstance, 0u) { } // match: 0x00EB2B00
        virtual void Execute(Asura_LightShaft &xLightShaft);
    private:
        /* 0x0004 */ Asura_ContainerIdentifier_ClientInstance m_xIdentifier;
    };
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_LightShaft ContainerType;
    virtual void SetStrobe(bool bStrobeOn);
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    const Asura_Container_LightShaft_Param &GetParam() const;
    const Asura_Container_Corona_Param &GetCoronaParam() const;
    const Asura_Container_LightShaft &GetContainer() const { return static_cast<const Asura_Container_LightShaft &>(m_xContainer); } // match: 0x00EB1D90
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    void UpdateFromGraphColour(Asura_LightShaft &xLightShaft);
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent);
protected:
    Asura_ClientContainerInstance_LightShaft(const Asura_Container_LightShaft &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_LightShaft();
public:
protected:
    void UpdateLightShaft(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void UpdatePosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void CreateLightShaft();
    void DestroyLightShaft();
    /* 0x0060 */ Asura_LightShaft *m_pxLightShaft;
    /* 0x0064 */ Asura_ClientContainerInstance_LightShaft::PreRenderFunctor *m_pxPreRenderFunctor;
};
// vtable: 0x0195C100
class Asura_ClientContainerInstance_Projector : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Projector>; // guess: its CreateInstance calls the protected constructor
public:
    // vtable: 0x0195C2C4
    class PreRenderFunctor : public Asura_PhotonFunctor {
    public:
        PreRenderFunctor(Asura_ClientContainerInstance_Projector &xInstance) : m_xIdentifier(xInstance, 0u) { } // match: 0x00EB42E0
        virtual void Execute(Asura_Photon &xProjector);
    private:
        /* 0x0004 */ Asura_ContainerIdentifier_ClientInstance m_xIdentifier;
    };
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_Projector ContainerType;
    virtual void SetStrobe(bool bStrobeOn);
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    const Asura_Container_Projector_Param &GetParam() const;
    const Asura_ShadowParameters &GetShadowParam() const;
    const Asura_Photon *GetProjector() const;
    const Asura_Container_Projector &GetContainer() const { return static_cast<const Asura_Container_Projector &>(m_xContainer); } // match: 0x00EB3450
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    void UpdateFromGraphColour(Asura_Photon &xProjector);
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent);
protected:
    Asura_ClientContainerInstance_Projector(const Asura_Container_Projector &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_Projector();
public:
protected:
    void UpdateProjector(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void UpdatePosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void CreateProjector();
    void DestroyProjector();
    /* 0x0060 */ Asura_Photon *m_pxProjector;
    /* 0x0064 */ Asura_ClientContainerInstance_Projector::PreRenderFunctor *m_pxPreRenderFunctor;
};
// vtable: 0x0195C2E8
class Asura_ClientContainerInstance_Photon : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Photon>; // guess: its CreateInstance calls the protected constructor
public:
    // vtable: 0x0195C48C
    class PreRenderFunctor : public Asura_PhotonFunctor {
    public:
        PreRenderFunctor(Asura_ClientContainerInstance_Photon &xInstance) : m_xIdentifier(xInstance, 0u) { } // match: 0x00EB5990
        virtual void Execute(Asura_Photon &xPhoton);
    private:
        /* 0x0004 */ Asura_ContainerIdentifier_ClientInstance m_xIdentifier;
    };
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_Photon ContainerType;
    virtual void SetStrobe(bool bStrobeOn);
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    const Asura_Container_Photon_Param &GetParam() const;
    const Asura_ShadowParameters &GetShadowParam() const;
    const Asura_Photon *GetPhoton() const;
    const Asura_Container_Photon &GetContainer() const { return static_cast<const Asura_Container_Photon &>(m_xContainer); } // match: 0x00EB4BF0
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    void UpdateFromGraphColour(Asura_Photon &xPhoton);
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent);
protected:
    Asura_ClientContainerInstance_Photon(const Asura_Container_Photon &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_Photon();
public:
protected:
    void UpdatePhoton(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void UpdatePosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    void CreatePhoton();
    void DestroyPhoton();
    /* 0x0060 */ Asura_Photon *m_pxPhoton;
    /* 0x0064 */ Asura_ClientContainerInstance_Photon::PreRenderFunctor *m_pxPreRenderFunctor;
};
// vtable: 0x0195C4A0
class Asura_ClientContainerInstance_Strobe : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Strobe>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_Strobe ContainerType;
    // match: 0x00EB5D10
    virtual void SetStrobe(bool bStrobeOn) { }
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    const Asura_Container_Strobe &GetContainer() const { return static_cast<const Asura_Container_Strobe &>(m_xContainer); } // match: 0x00EB6200
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
protected:
    Asura_ClientContainerInstance_Strobe(const Asura_Container_Strobe &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_Strobe();
    virtual void OnTimerExpired(unsigned int uContextHash);
};
// vtable: 0x0195C568
class Asura_ClientContainerInstance_GraphColour : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_GraphColour>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_GraphColour ContainerType;
    const Asura_Container_GraphColour_Param &GetParam() const;
    virtual bool GetGraphColour(Asura_Container_GraphColour_Output &xOutput);
    virtual bool GetGraphColour(Asura_Container_GraphColour_Output &xCurrent, Asura_Container_GraphColour_Output &xMin, Asura_Container_GraphColour_Output &xMax, bool bGetFinalStateMinMax);
    // match: 0x00EB65E0
    const Asura_Container_GraphColour &GetContainer() const { return static_cast<const Asura_Container_GraphColour &>(m_xContainer); }
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
protected:
    Asura_ClientContainerInstance_GraphColour(const Asura_Container_GraphColour &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_GraphColour();
    /* 0x0060 */ float m_fOffset;
    /* 0x0064 */ float m_fGraphStartTime;
    /* 0x0068 */ unsigned int m_uCacheFrameNumber;
    /* 0x006C */ Asura_Container_GraphColour_Output m_xCacheOutput;
};
// vtable: 0x0195C638
class Asura_ClientContainerInstance_Health : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Health>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_Health ContainerType;
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    // match: 0x00EA75A0
    bool IsOff() const { return GetFlag(32u); }
    float GetHealthPercent() const;
    float GetHealth() const { return m_fHealth; } // match: 0x00ECF140
    void SetHealth(float fHealth);
    float GetInitialHealth() const;
    float GetMaxHealth() const;
    bool HasDamageOverrideChanged(float fOldHealthPercent, float fNewHealthPercent) const;
    const Asura_Container_Health &GetContainer() const { return static_cast<const Asura_Container_Health &>(m_xContainer); } // match: 0x00EB7690
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
protected:
    Asura_ClientContainerInstance_Health(const Asura_Container_Health &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_Health() { } // match: 0x00EB7490
    virtual void SetParam_Float(float fValue) { SetHealth(fValue); } // match: 0x00EB73C0
    /* 0x0060 */ float m_fHealth;
};
// vtable: 0x0195C700
class Asura_ClientContainerInstance_Physics : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Physics>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_Physics ContainerType;
    // match: 0x00EA19B0
    const Asura_Container_Physics &GetContainer() const { return static_cast<const Asura_Container_Physics &>(m_xContainer); }
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
protected:
    Asura_ClientContainerInstance_Physics(const Asura_Container_Physics &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_Physics() { } // match: 0x00EB7A90
};
// vtable: 0x0195C7D0
class Asura_ClientContainerInstance_Blueprint : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Blueprint>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_Blueprint ContainerType;
    unsigned int GetBlueprintTypeHash() const;
    unsigned int GetBlueprintHash() const;
    // match: 0x00EABAA0
    const Asura_Container_Blueprint &GetContainer() const { return static_cast<const Asura_Container_Blueprint &>(m_xContainer); }
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
protected:
    Asura_ClientContainerInstance_Blueprint(const Asura_Container_Blueprint &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_Blueprint() { } // match: 0x00EB7C30
};
// vtable: 0x0195C890
class Asura_ClientContainerInstance_RadialForce : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_RadialForce>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_RadialForce ContainerType;
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    // match: 0x00EB80D0
    const Asura_Container_RadialForce &GetContainer() const { return static_cast<const Asura_Container_RadialForce &>(m_xContainer); }
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    virtual void OnTimerExpired(unsigned int uContextHash);
protected:
    Asura_ClientContainerInstance_RadialForce(const Asura_Container_RadialForce &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_RadialForce() { } // match: 0x00EB7F60
};
// vtable: 0x0195C960
class Asura_ClientContainerInstance_LinearForce : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_LinearForce>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_LinearForce ContainerType;
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    // match: 0x00EB8910
    const Asura_Container_LinearForce &GetContainer() const { return static_cast<const Asura_Container_LinearForce &>(m_xContainer); }
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent);
    virtual void OnTimerExpired(unsigned int uContextHash);
protected:
    Asura_ClientContainerInstance_LinearForce(const Asura_Container_LinearForce &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_LinearForce() { } // match: 0x00EB8790
    virtual void ApplyLinearImpulseToContainer(ApplyForceMsg_ImpulseData &xImpulse, Asura_Vector_3 &xDirection, Asura_ServerEntity_Container *pxContainer, Asura_Physics_RigidBodyInstance *pxBody); // vtable +0xA0
    virtual void ApplyLinearImpulseToObject(ApplyForceMsg_ImpulseData &xImpulse, Asura_Vector_3 &xDirection, Asura_ServerEntity_PhysicalObject *pxPhysObject, Asura_Physics_RigidBodyInstance *pxBody); // vtable +0xA4
    /* 0x0060 */ Asura_VolumeGroup m_xAbsoluteVolumeGroup;
    /* 0x0070 */ bool m_bVolumesNeedUpdate;
};
// vtable: 0x0195CA40
class Asura_ClientContainerInstance_BaseConstraint : public Asura_ClientContainerInstance {
public:
    typedef Asura_ClientContainerInstance PARENT;
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    const Asura_Container_BaseConstraint &GetContainer() const;
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
    virtual void OnTimerExpired(unsigned int uContextHash);
    float GetHealth() const;
protected:
    Asura_ClientContainerInstance_BaseConstraint(const Asura_Container_BaseConstraint &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_BaseConstraint();
    bool DestroyConstraint();
    virtual void InitialiseConstraint(const Asura_Vector_3 &, const Asura_Matrix_3x3 &) = 0; // vtable +0xA0
    int GetPhysicsHandle(unsigned int uMeshGroupHash, unsigned int uIndex) const;
    virtual const Asura_Physics_Constraint *FindBaseConstraint() const = 0; // vtable +0xA4
    // match: 0x00EB9DC0
    virtual void SetParam_Float(float fValue) { SetHealth(fValue); }
    void SetHealth(float fHealth);
    /* 0x0060 */ int m_iConstraintHandle;
    /* 0x0064 */ float m_fHealthOnCreation;
};
// vtable: 0x0195CB60
class Asura_ClientContainerInstance_TwoBodyConstraint : public Asura_ClientContainerInstance_BaseConstraint {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_TwoBodyConstraint>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance_BaseConstraint PARENT;
    typedef Asura_Container_TwoBodyConstraint ContainerType;
    // match: 0x00EBAD60
    const Asura_Container_TwoBodyConstraint &GetContainer() const { return static_cast<const Asura_Container_TwoBodyConstraint &>(m_xContainer); }
    Asura_Physics_Constraint_TwoBody *FindConstraint() const;
protected:
    Asura_ClientContainerInstance_TwoBodyConstraint(const Asura_Container_TwoBodyConstraint &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_TwoBodyConstraint() { } // match: 0x00EBA7F0
    void CreateConstraint();
    virtual void InitialiseConstraint(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual const Asura_Physics_Constraint *FindBaseConstraint() const { return FindConstraint(); } // match: 0x00EBA730
    void CopyDataFromServerInstance(Asura_Physics_Constraint_TwoBody *pxConstraint);
};
// vtable: 0x0195CCD0
class Asura_ClientContainerInstance_OneBodyConstraint : public Asura_ClientContainerInstance_BaseConstraint {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_OneBodyConstraint>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance_BaseConstraint PARENT;
    typedef Asura_Container_OneBodyConstraint ContainerType;
    // match: 0x00EBB5A0
    const Asura_Container_OneBodyConstraint &GetContainer() const { return static_cast<const Asura_Container_OneBodyConstraint &>(m_xContainer); }
    Asura_Physics_Constraint_OneBody *FindConstraint() const;
protected:
    Asura_ClientContainerInstance_OneBodyConstraint(const Asura_Container_OneBodyConstraint &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    virtual ~Asura_ClientContainerInstance_OneBodyConstraint() { } // match: 0x00EBB1B0
    void CreateConstraint();
    virtual void InitialiseConstraint(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual const Asura_Physics_Constraint *FindBaseConstraint() const { return FindConstraint(); } // match: 0x00EBB0F0
};
// vtable: 0x0195CDA0
class Asura_ClientContainerInstance_WaypointBlocker : public Asura_ClientContainerInstance {
    friend class Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_WaypointBlocker>; // guess: its CreateInstance calls the protected constructor
public:
    typedef Asura_ClientContainerInstance PARENT;
    typedef Asura_Container_WaypointBlocker ContainerType;
    virtual void Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData);
    virtual void TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation);
    virtual void OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, bool bInformParent);
    // match: 0x00EBBA90
    const Asura_Container_WaypointBlocker &GetContainer() const { return static_cast<const Asura_Container_WaypointBlocker &>(m_xContainer); }
    const Asura_VolumeGroup &GetWorldSpaceVolumeGroup();
    virtual void DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const;
protected:
    Asura_ClientContainerInstance_WaypointBlocker(const Asura_Container_WaypointBlocker &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent);
    // match: 0x00EBB6E0
    virtual ~Asura_ClientContainerInstance_WaypointBlocker() { }
    void UpdateVolumePosition();
    /* 0x0060 */ Asura_VolumeGroup m_xAbsoluteVolumeGroup;
    /* 0x0070 */ bool m_bVolumesNeedUpdate;
};
// pdbx: 0x12632, 52 bytes
class Asura_ContainerInterface_ClientInstance {
public:
    Asura_ContainerInterface_ClientInstance();
private:
    Asura_ContainerInterface_ClientInstance(const Asura_ContainerInterface_ClientInstance &);
public:
    ~Asura_ContainerInterface_ClientInstance();
    bool RegisterForHandleEvents(Asura_ClientContainerInstance_Collection &xCollection, bool bIncludeParent, bool bIncludeChildren);
    bool UnregisterForHandleEvents(const Asura_ClientContainerInstance_Collection &xCollection);
    bool RegisterMesh(Asura_ClientContainerInstance &xMesh);
    bool UnregisterMesh(const Asura_ClientContainerInstance &xMesh);
    Asura_ClientContainerInstance *FindFromUniqueID(unsigned int uUniqueID);
    const Asura_ClientContainerInstance *FindFromUniqueID(unsigned int uUniqueID) const;
    Asura_ClientContainerInstance *FindFromRigidBodyHandle(int iHandle);
    void HandleEvents(Asura_EventContextCollection &xContexts);
    void SetTexturePriority();
    bool LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput);
    void TraverseMeshes(Asura_Container_ClientFunctor &xFunctor) const;
    void TraverseMeshes(Asura_Container_ClientFunctor_NonConst &xFunctor);
    void DebugRender() const;
    void SetRootInstance(Asura_ClientContainerInstance *pxInstance) { m_pxRootInstance = pxInstance; } // match: 0x00B9FAC0
    Asura_ClientContainerInstance *GetRootInstance();
    const Asura_ClientContainerInstance *GetRootInstance() const;
    void SetEventContext(Asura_EventContextCollection *pxEventContext) { m_pxEventContext = pxEventContext; } // match: 0x00ECAC20
    // match: 0x00EA9250
    Asura_EventContextCollection *GetEventContext() { return m_pxEventContext; }
    void InitialiseEventContext();
    void SetClientEntity(Asura_ClientEntity_Container *pxClientEntity) { m_pxClientEntity = pxClientEntity; } // match: 0x00ECAC70
    Asura_Container_Handle GetHandle() const { return m_xHandle; } // match: 0x00BA01C0
    unsigned int GetEntityGuid() const;
    bool IsExternallyControlled() const;
    void SetExternallyControlled(bool bSet);
    bool IsToolsEntity() const;
    void SetToolsEntity(bool);
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > HandleEventInstanceCollection;
    typedef Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > MeshInstanceCollection;
private:
    /* 0x0000 */ Asura_ClientContainerInstance *m_pxRootInstance;
    /* 0x0004 */ Asura_EventContextCollection *m_pxEventContext;
    /* 0x0008 */ Asura_ClientEntity_Container *m_pxClientEntity;
    /* 0x000C */ Asura_Container_Handle m_xHandle;
    /* 0x0010 */ Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > m_xHandleEventInstances;
    /* 0x0020 */ Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> > m_xMeshInstances;
    /* 0x0030 */ bool m_bExternallyControlled;
    /* 0x0031 */ bool m_bIsToolsEntity;
    Asura_ContainerInterface_ClientInstance &operator=(const Asura_ContainerInterface_ClientInstance &);
};










































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// vtable: 0x0196381C
class Asura_Container_ClientFunctor_GetBlockedLinks : public Asura_Container_ClientFunctor_NonConst {
public:
    // match: 0x00F2C6F0
    Asura_Container_ClientFunctor_GetBlockedLinks(Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > &xLinks) : m_xLinks(xLinks), m_uEntityGuid(999u), m_uContainerUID(0xFFFFFFFF), m_pxPhysicsObject(NULL), m_pxVolumeGroup(NULL) { }
    // match: 0x00F2C790
    virtual void Process(Asura_ClientContainerInstance *pxEntry)
    {
        m_uEntityGuid = pxEntry->GetOwnerGuid();
        m_uContainerUID = pxEntry->GetUniqueID();
        m_pxPhysicsObject = NULL;
        m_pxVolumeGroup = NULL;

        if (pxEntry->GetClassification() == AsuraContainerClass_Mesh)
        {
            ProcessMesh(static_cast<const Asura_ClientContainerInstance_Mesh *>(pxEntry));
        }
        else if (pxEntry->GetClassification() == AsuraContainerClass_WaypointBlocker)
        {
            ProcessWaypointBlocker(static_cast<Asura_ClientContainerInstance_WaypointBlocker *>(pxEntry));
        }
    }

    // match: 0x00F32D10
    void VisitNode(unsigned int uWaypointIndex)
    {
        ASURA_ASSERT(m_pxPhysicsObject || m_pxVolumeGroup, "Expected Mesh or WaypointBlocker container element.");
        if (m_pxPhysicsObject)
        {
            VisitNode_Mesh(uWaypointIndex);
        }
        else if (m_pxVolumeGroup)
        {
            VisitNode_WaypointBlocker(uWaypointIndex);
        }
    }
protected:
    // match: 0x00F2C860
    void ProcessWaypointBlocker(Asura_ClientContainerInstance_WaypointBlocker *pxBlocker)
    {
        const Asura_Container_WaypointBlocker &xContainer = pxBlocker->GetContainer();
        if (!xContainer.ShouldBlockWaypointLinks())
        {
            return;
        }

        const Asura_VolumeGroup &xVolumeGroup = pxBlocker->GetWorldSpaceVolumeGroup();


        xVolumeGroup.GetEncompassingAABB(m_xEnclosingAABB);

        Asura_Bounding_Box xEnlargedBB = m_xEnclosingAABB;
        xEnlargedBB.Grow(Asura_AI_Navigation_System::GetMaxWaypointRadius() * 1.5f);


        m_pxVolumeGroup = &xVolumeGroup;
        Asura_AI_Navigation_System::SearchWaypoints(xEnlargedBB, *this);
    }
    // match: 0x00F2C9B0
    void ProcessMesh(const Asura_ClientContainerInstance_Mesh *const pxMesh)
    {
        const Asura_Container_Mesh &xContainerMesh = pxMesh->GetContainer();
        if (!xContainerMesh.ShouldBlockWaypointLinks() && !xContainerMesh.ShouldBlockWaypointLinksAtRuntime())
        {
            return;
        }
        if (xContainerMesh.HasNoCollisions())
        {
            return;
        }

        const Asura_Animation *const pxAnimation = pxMesh->GetAnimation();
        if (!pxAnimation) return;

        const Asura_Physics_Object *const pxPhysicsObject = pxMesh->GetPhysicsObject();
        if (!pxPhysicsObject) return;

        const Asura_Collision_Object *const pxCollObj = pxPhysicsObject->GetCollisionObject();
        if (!pxCollObj) return;


        Asura_Bounding_Box xEnlargedBB = pxPhysicsObject->GetBoundingBox();
        xEnlargedBB.Grow(Asura_AI_Navigation_System::GetMaxWaypointRadius() * 1.5f);


        m_pxPhysicsObject = pxPhysicsObject;
        Asura_AI_Navigation_System::SearchWaypoints(xEnlargedBB, *this);
    }
    // match: 0x00F33240
    void AddLinkToBlock(const unsigned int uUniqueID, const unsigned int uWPID, const unsigned int uLinkIndex)
    {
        Asura_WaypointBlockerLink xData;
        xData.m_uUniqueID = uUniqueID;
        xData.m_xLink.m_usWaypointIndex = static_cast<unsigned short>(uWPID);
        xData.m_xLink.m_usConnectionIndex = static_cast<unsigned short>(uLinkIndex);

        if (m_xLinks.IsFull())
        {
            unsigned int uNewSize = m_xLinks.GetSize() + 1;
            m_xLinks.Reserve(uNewSize);
        }

        m_xLinks.Insert(xData);
    }

    // match: 0x00F32E00
    void VisitNode_Mesh(unsigned int uWaypointIndex)
    {
        ASURA_ASSERT(m_pxPhysicsObject, "Null physics object!");
        if (!m_pxPhysicsObject) return;

        const Asura_AI_NavVertex *pxWP = Asura_AI_Navigation_System::GetWaypoint(uWaypointIndex);
        ASURA_ASSERT(pxWP, "Null waypoint pointer!");
        if (!pxWP) return;

        for (unsigned int uLink = 0; uLink < pxWP->GetNumLinks(); uLink++)
        {
            const Asura_AI_NavConnection &xLink = pxWP->GetLink(uLink);
            const unsigned int uTargetWPIndex = xLink.GetIndex();
            const Asura_AI_NavVertex *pxTargetWP = Asura_AI_Navigation_System::GetWaypoint(uTargetWPIndex);
            ASURA_ASSERT(pxTargetWP, "Null target waypoint");
            if (!pxTargetWP) continue;

            for (float fOffset = 0.0f; fOffset < 0.51f; fOffset += 0.5f)
            {
                Asura_Vector_3 xAlpha = pxWP->m_xPosition + pxWP->GetNormal() * fOffset;
                xAlpha -= m_pxPhysicsObject->GetPosition();
                xAlpha = m_pxPhysicsObject->GetOrientation().ApplyTranspose(xAlpha);

                Asura_Vector_3 xBeta = pxTargetWP->m_xPosition - pxWP->m_xPosition;
                const float fMaxDist = xBeta.Magnitude();
                if (fMaxDist == 0.0f) continue;

                xBeta *= 1.0f / fMaxDist;
                xBeta = m_pxPhysicsObject->GetOrientation().ApplyTranspose(xBeta);

                float fCollisionDist;
                if (Asura_Maths::RayIntersectsBoundingBox(xAlpha, xBeta, m_pxPhysicsObject->GetCollisionObject()->GetBoundingBox(), &fCollisionDist, NULL, NULL, NULL))
                {
                    if (fCollisionDist <= fMaxDist)
                    {
                        AddLinkToBlock(m_uContainerUID, uWaypointIndex, uLink);





                        break;
                    }
                }
            }
        }
    }

    // match: 0x00F33340
    void VisitNode_WaypointBlocker(unsigned int uWaypointIndex)
    {
        ASURA_ASSERT(m_pxVolumeGroup, "Null volume group!");
        if (!m_pxVolumeGroup) return;

        const Asura_AI_NavVertex *pxWP = Asura_AI_Navigation_System::GetWaypoint(uWaypointIndex);
        ASURA_ASSERT(pxWP, "Null waypoint pointer!");
        if (!pxWP) return;


        for (unsigned int uLink = 0; uLink < pxWP->GetNumLinks(); uLink++)
        {
            const Asura_AI_NavConnection &xLink = pxWP->GetLink(uLink);
            const unsigned int uTargetWPIndex = xLink.GetIndex();
            const Asura_AI_NavVertex *pxTargetWP = Asura_AI_Navigation_System::GetWaypoint(uTargetWPIndex);
            ASURA_ASSERT(pxTargetWP, "Null target waypoint");
            if (!pxTargetWP) continue;

            Asura_Vector_3 xBeta = pxTargetWP->GetPosition() - pxWP->GetPosition();
            const float fMaxDist = xBeta.Normalise();
            if (fMaxDist == 0.0f) continue;


            for (float fOffset = 0.0f; fOffset < 1.51f; fOffset += 0.5f)
            {
                Asura_Vector_3 xAlpha = pxWP->GetPosition() + pxWP->GetNormal() * fOffset;


                float fCollisionDist = 0.0f;
                const bool bIntersectsAABB = Asura_Maths::RayIntersectsBoundingBox(xAlpha, xBeta, m_xEnclosingAABB, &fCollisionDist, NULL, NULL, NULL);
                if (!bIntersectsAABB || fCollisionDist > fMaxDist)
                {
                    continue;
                }


                const bool bIntersects = m_pxVolumeGroup->RayIntersects(xAlpha, xBeta, &fCollisionDist, NULL, NULL, NULL);
                if (!bIntersects || fCollisionDist > fMaxDist)
                {
                    continue;
                }




                AddLinkToBlock(m_uContainerUID, uWaypointIndex, uLink);


                break;
            }
        }
    }
private:
    /* 0x0008 */ Asura_Collection_SortedVector<Asura_WaypointBlockerLink,Asura_WaypointBlockerLink,Asura_GeneralPurposeFunctors::LessThan<Asura_WaypointBlockerLink> > &m_xLinks;
    /* 0x000C */ unsigned int m_uEntityGuid;
    /* 0x0010 */ unsigned int m_uContainerUID;
    /* 0x0014 */ const Asura_Physics_Object *m_pxPhysicsObject;
    /* 0x0018 */ const Asura_VolumeGroup *m_pxVolumeGroup;
    /* 0x001C */ Asura_Bounding_Box m_xEnclosingAABB;
};
// guess: Asura_Container_ClientFunctor_SetIgnorePhysics: out-of-line functions in Asura_ClientContainerInstance.cpp (4)
// vtable: 0x0195ACA8
class Asura_Container_ClientFunctor_SetIgnorePhysics : public Asura_Container_ClientFunctor_NonConst {
public:
    Asura_Container_ClientFunctor_SetIgnorePhysics(bool bIgnore);
    virtual void Process(Asura_ClientContainerInstance *pxEntry);
    virtual void GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const;
private:
    void ProcessMesh(Asura_ClientContainerInstance_Mesh *const pxMesh);
    /* 0x0008 */ bool m_bIgnore;
};

// Asura_PFX_Effect_PostCreateFunctor_Container (pdbx 0x1F1EB) is defined in Asura_ClientContainerInstance.cpp (L5741): its 34 readers do not all read asura_pfx_effect.h.
