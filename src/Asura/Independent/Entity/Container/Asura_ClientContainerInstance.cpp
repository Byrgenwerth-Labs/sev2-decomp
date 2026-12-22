#include "Entity/Container/Asura_ClientContainerInstance.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Entity/Container/Asura_ServerContainerInstance.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Entity/Container/Asura_Container_Messages.h"
#include "Entity/Container/Asura_ContainerRegistry.h"
#include "Entity/Container/Asura_ContainerState.h"
#include "Entity/Container/Asura_ContainerEventContext.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Entity/Container/Asura_Container_System.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Physics/Constraints/Asura_Physics_Constraint_List.h"
#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics_Object.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Camera/Asura_Camera.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Texture_Streaming.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_Time_System.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Debugging/Asura_ScreenShot_System.h"
#include "Entity/PhysicalObject/Asura_ApplyForce_Messages.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "SpecialFX/Asura_LightShaft_System.h"
#include "SpecialFX/PFX/Asura_PFX_Effect.h"
#include "SpecialFX/PFX/Asura_PFX_System.h"












































































// data: 0x01BA46C8
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Mesh> xRegisterClientMesh(false); // dynamic initializer 0x018C2E90
// data: 0x01BA46C9
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_SoundEvent> xRegisterClientSoundEvent(false); // dynamic initializer 0x018C2EE0
// data: 0x01BA46CA
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Collection> xRegisterClientCollection(false); // dynamic initializer 0x018C2F30
// data: 0x01BA46CB
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Attachment> xRegisterClientAttachment(false); // dynamic initializer 0x018C2F80
// data: 0x01BA46CC
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_PFX> xRegisterClientPFX(false); // dynamic initializer 0x018C2FD0
// data: 0x01BA46CD
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Corona> xRegisterClientCorona(false); // dynamic initializer 0x018C3020
// data: 0x01BA46CE
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_LightShaft> xRegisterClientLightShaft(false); // dynamic initializer 0x018C3070
// data: 0x01BA46CF
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Projector> xRegisterClientProjector(false); // dynamic initializer 0x018C30C0
// data: 0x01BA46D0
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Photon> xRegisterClientPhoton(false); // dynamic initializer 0x018C3110
// data: 0x01BA46D1
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Strobe> xRegisterClientStrobe(false); // dynamic initializer 0x018C3160
// data: 0x01BA46D2
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_GraphColour> xRegisterClientGraphColour(false); // dynamic initializer 0x018C31B0
// data: 0x01BA46D3
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Health> xRegisterClientHealth(false); // dynamic initializer 0x018C3200
// data: 0x01BA46D4
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Physics> xRegisterClientPhysics(false); // dynamic initializer 0x018C3250
// data: 0x01BA46D5
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_Blueprint> xRegisterClientBlueprint(false); // dynamic initializer 0x018C32A0
// data: 0x01BA46D6
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_RadialForce> xRegisterClientRadialForce(false); // dynamic initializer 0x018C32F0
// data: 0x01BA46D7
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_LinearForce> xRegisterClientLinearForce(false); // dynamic initializer 0x018C3340
// data: 0x01BA46D8
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_TwoBodyConstraint> xRegisterClientTwoBody(false); // dynamic initializer 0x018C3390
// data: 0x01BA46D9
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_OneBodyConstraint> xRegisterClientOneBody(false); // dynamic initializer 0x018C33E0
// data: 0x01BA46DA
Asura_ContainerRegisterClientInstance<Asura_ClientContainerInstance_WaypointBlocker> xRegisterClientWaypointBlocker(false); // dynamic initializer 0x018C3430



























































// match: 0x00E9BE70
Asura_ContainerIdentifier_ClientInstance::Asura_ContainerIdentifier_ClientInstance(const Asura_ClientContainerInstance &xInstance, const unsigned int uContextHash)
    : m_uUniqueID(xInstance.GetUniqueID()), m_uContextHash(uContextHash)
{
    xInstance.GetInterface().GetHandle();


    ASURA_ASSERT(m_xHandle.IsValid(), "Creating an identifier with an invalid interface-handle.");
    ASURA_ASSERT((m_uUniqueID != uASURA_CONTAINER_UNIQUE_ID_INVALID), "Creating an identifier with an invalid unique-ID.");
}

// match: 0x00E9C050
Asura_ContainerIdentifier_ClientInstance::Asura_ContainerIdentifier_ClientInstance(const Asura_Container_Handle &xHandle, const unsigned int uUniqueID, const unsigned int uContextHash)
    : m_xHandle(xHandle), m_uUniqueID(uUniqueID), m_uContextHash(uContextHash)
{



    ASURA_ASSERT(m_xHandle.IsValid(), "Creating an identifier with an invalid interface-handle.");
    ASURA_ASSERT((m_uUniqueID != uASURA_CONTAINER_UNIQUE_ID_INVALID), "Creating an identifier with an invalid unique-ID.");
}









// match: 0x00E9C2D0
Asura_ClientContainerInstance *Asura_ContainerIdentifier_ClientInstance::GetInstance() const
{
    Asura_ContainerInterface_ClientInstance *pxInterface = Asura_Container_System::FindClientInstanceInterface(m_xHandle);
    if (pxInterface == NULL) {
        return NULL;
    }
    Asura_ClientContainerInstance *pxInstance = pxInterface->FindFromUniqueID(m_uUniqueID);
    return pxInstance;
}






















// match: 0x00E9C350
bool Asura_ContainerInstance_Properties::AddDynamicPhysics(Asura_Physics_Object *pxPhysics, const unsigned int uUniqueID_Storage, const unsigned int uUniqueID_Mesh, bool bShouldInitFromShared, bool bCullingAllowed)
{
    bool bInitialisedPosOri = false;
    if (m_pxOwner != NULL) {
        bInitialisedPosOri = m_pxOwner->AddDynamicPhysics(pxPhysics, uUniqueID_Storage, uUniqueID_Mesh, bShouldInitFromShared, bCullingAllowed);
    }
    m_iNumDynamicPhysics += 1;
    return bInitialisedPosOri;
}

















// match: 0x00E9C3F0
Asura_ClientContainerInstance::Asura_ClientContainerInstance(const Asura_Container &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ContainerInstance(xContainer, 4u), m_uOwnerGuid(999u), m_xInterface(xInterface), m_pxParentCollection(NULL), m_uLastFramePositionChanged(0u), m_xCachedPosition(Asura_Maths::ZeroVector3), m_xCachedOrientation(Asura_Maths::IdentityMatrix3x3)
{
    m_uLastFrameRendered = Asura_Timers::GetFrameNumber();
}


// match: 0x00E9CEC0
unsigned int Asura_ClientContainerInstance::GetContainerHash() const
{
    return m_xContainer.GetHash();
}
// match: 0x00E9CF60
unsigned int Asura_ClientContainerInstance::GetClassification() const
{
    return m_xContainer.GetClassification();
}














// match: 0x00E9D040
void Asura_ClientContainerInstance::SetStrobe(bool bStrobeOn)
{
    if (bStrobeOn) {
        SetFlag(4u);
        return;
    }
    ResetFlag(4u);
}








// match: 0x00E9D100
void Asura_ClientContainerInstance::SetTexturePriority()
{
    ASURA_ASSERTF(0, "SetTexturePriority not implemented for client container instance (class = %u)", GetClassification());
}





// match: 0x00E9D1D0
bool Asura_ClientContainerInstance::LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
{
    ASURA_ASSERTF(0, "LOSTest not implemented for client container instance (class = %u)", GetClassification());
    return false;
}















// match: 0x00E9D2A0
void Asura_ClientContainerInstance::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    EndInitialisation();
}







// match: 0x00E9D310
void Asura_ClientContainerInstance::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    m_uLastFramePositionChanged = Asura_Timers::GetFrameNumber();
    m_xCachedPosition = xPosition;
    m_xCachedOrientation = xOrientation;
    SetFlag(512u);
}








// match: 0x00E9D3A0
void Asura_ClientContainerInstance::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    OnPositionChange(xPosition, xOrientation, true);
}





















// match: 0x00E9D410
bool Asura_ClientContainerInstance::GetGraphColourFromCollection(Asura_Container_GraphColour_Output &xOutput)
{
    if (m_pxParentCollection != NULL) {
        if (m_pxParentCollection->GetGraphColour(xOutput)) {
            SetFlag(8u);
            return true;
        } else {
            if (GetFlag(8u)) {
                ResetFlag(8u);
                return true;
            }
        }
    }
    return false;
}










// match: 0x00E9D520
bool Asura_ClientContainerInstance::HasPositionChanged(const Asura_Vector_3 &xNewPos, const Asura_Matrix_3x3 &xNewOri) const
{
    if (xNewPos.ApproximatelyEquals(m_xCachedPosition, 9.99999997e-07f)) {
    }
    return !xNewOri.ApproximatelyEquals(m_xCachedOrientation, 9.99999997e-07f);
}


// match: 0x00E9D5E0
bool Asura_ClientContainerInstance::HasPositionChangedThisFrame() const
{
    const unsigned int uFrameNumber = Asura_Timers::GetFrameNumber();
    return uFrameNumber == m_uLastFramePositionChanged;
}




// match: 0x00E9D650
void Asura_ClientContainerInstance::OnDisableInstance()
{
}



// match: 0x00E9D690
void Asura_ClientContainerInstance::OnEnableInstance()
{
    m_uLastFrameRendered = Asura_Timers::GetFrameNumber();
}









// match: 0x00E9D6F0
void Asura_ClientContainerInstance::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    m_uLastFramePositionChanged = Asura_Timers::GetFrameNumber();
    m_xCachedPosition = xPosition;
    m_xCachedOrientation = xOrientation;
    if (bInformParent && m_pxParentCollection != NULL) {
        if (HasCachedBoundingBox()) {
            m_pxParentCollection->OnChildSpatialPropertiesChange();
        }
    }
}













// match: 0x00E9D7C0
void Asura_ClientContainerInstance::OnStateChange()
{
    ASURA_ASSERTF(false, "OnStateChanged(): Unexpected call - shouldn't be called from this instance (classification %d).", GetClassification());
}



// match: 0x00E9D890
void Asura_ClientContainerInstance::OnTick()
{
    ASURA_ASSERTF(false, "OnTick(): Unexpected call - shouldn't be called from this instance (classification %d).", GetClassification());
}



// match: 0x00E9D960
void Asura_ClientContainerInstance::OnTimerExpired(const unsigned int uContextHash)
{
    ASURA_ASSERTF(false, "OnTimerExpired(): Unhandled context-hash %08X (classification %d)", uContextHash, GetClassification());
}



// match: 0x00E9DA30
bool Asura_ClientContainerInstance::RegisterRender()
{
    m_xTraversalFlags.AddFlags(2u);
    return true;
}




// match: 0x00E9DAF0
bool Asura_ClientContainerInstance::UnregisterRender()
{
    m_xTraversalFlags.RemoveFlags(2u);
    return true;
}




// match: 0x00E9DBB0
bool Asura_ClientContainerInstance::CanIgnoreEventRegistration() const
{
    return false;
}












// match: 0x00E9DBF0
bool Asura_ClientContainerInstance::RegisterEvent_OnTimerExpired(const float fDuration, const unsigned int uContextHash)
{
    if (CanIgnoreEventRegistration()) {
        return false;
    }
    Asura_ContainerIdentifier_ClientInstance xIdentifier(*this, uContextHash);
    return Asura_Container_System::RegisterTimer(fDuration, xIdentifier);
}










// match: 0x00E9DCC0
bool Asura_ClientContainerInstance::RegisterEvent_OnTick()
{
    if (CanIgnoreEventRegistration()) {
        return false;
    }
    Asura_ContainerIdentifier_ClientInstance xIdentifier(*this, 0u);
    return Asura_Container_System::RegisterTick(xIdentifier);
}









// match: 0x00E9DD80
bool Asura_ClientContainerInstance::UnregisterEvent_OnTick()
{
    Asura_ContainerIdentifier_ClientInstance xIdentifier(*this, 0u);
    return Asura_Container_System::UnregisterTick(xIdentifier);
}




// match: 0x00E9DE30
bool Asura_ClientContainerInstance::IsRegisteredForEvent_OnTick()
{
    Asura_ContainerIdentifier_ClientInstance xIdentifier(*this, 0u);
    return Asura_Container_System::IsInTickRegister(xIdentifier);
}




// match: 0x00E9DEE0
bool Asura_ClientContainerInstance::RegisterEvent_OnExternalMovement()
{
    if (CanIgnoreEventRegistration()) {
        return false;
    }
    Asura_ContainerIdentifier_ClientInstance xIdentifier(*this, 0u);
    return Asura_Container_System::RegisterExternalMovement(xIdentifier);
}









// match: 0x00E9DFA0
bool Asura_ClientContainerInstance::UnregisterEvent_OnExternalMovement()
{
    Asura_ContainerIdentifier_ClientInstance xIdentifier(*this, 0u);
    return Asura_Container_System::UnregisterExternalMovement(xIdentifier);
}










































// match: 0x00E9E150
void Asura_ClientContainerInstance::BeginInitialisation(Asura_ClientContainerInstance_Collection *pxParentCollection, const Asura_ContainerInstance_Properties &xData)
{
    m_pxParentCollection = pxParentCollection;
    m_uOwnerGuid = xData.GetOwnerGuid();
}



// match: 0x00E9E200
void Asura_ClientContainerInstance::EndInitialisation()
{
    SetFlag(256u);
}











































// match: 0x00E9E520
bool Asura_ClientContainerInstance::GetGraphColourCurrentMinMaxFromCollection(Asura_Container_GraphColour_Output &xCurrent, Asura_Container_GraphColour_Output &xMin, Asura_Container_GraphColour_Output &xMax, bool bGetFinalStateMinMax) const
{
    if (GetFlag(8u) && m_pxParentCollection != NULL) {
        return m_pxParentCollection->GetGraphColour(xCurrent, xMin, xMax, bGetFinalStateMinMax);
    }
    return false;
}











// match: 0x00E9E5D0
bool Asura_ClientContainerInstance::IsStrobeEnabledForCollection() const
{
    if (m_pxParentCollection != NULL) {
    } else {
    }
    return false;
}

// match: 0x00E9E650
Asura_ClientContainerInstance *Asura_ClientContainerInstance::GetParent()
{
    if (m_pxParentCollection != NULL) {
        const unsigned int uChildNum = Asura_Container_UID_Helper::GetChildNumberFromUniqueID(GetUniqueID());
        Asura_ClientContainerInstance *pxChild = m_pxParentCollection->GetChild(uChildNum);
        if (pxChild != NULL && pxChild != this) {
            if (pxChild->GetClassification() == 4u) {




                ASURA_ASSERT(pxChild->GetUniqueID() == GetUniqueID(), "Wrong attachment child container.");
                return pxChild;
            }
        }
    }
    return m_pxParentCollection;
}




// match: 0x00E9E870
void Asura_ClientContainerInstance::Traverse(Asura_Container_ClientFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags)
{
    xFunctor.Process(this);
}

// match: 0x00E9E8E0
void Asura_ClientContainerInstance::Traverse(Asura_Container_ClientFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const
{
    xFunctor.Process(this);
}




// match: 0x00EC05F0
template <typename T>
T *Asura_Container_Cast(Asura_ClientContainerInstance *pxInstance)
{
    if (pxInstance != NULL && pxInstance->GetClassification() == T::ContainerType::s_uClassification) {

        return static_cast<T *>(pxInstance);
    }

    return NULL;
}
// match: 0x00EC0650
template <typename T>
T *Asura_Container_Cast(const Asura_ClientContainerInstance *pxInstance)
{
    if (pxInstance != NULL && pxInstance->GetClassification() == T::ContainerType::s_uClassification) {

        return static_cast<T *>(pxInstance);
    }
    return NULL;
}



// match: 0x00E9E950
Asura_ClientContainerInstance_Mesh *Asura_ClientContainerInstance::FindFromUniqueID_Mesh(unsigned int uUniqueID)
{
    return Asura_Container_Cast<Asura_ClientContainerInstance_Mesh>(FindFromUniqueID(uUniqueID));
}
// match: 0x00E9EAB0
const Asura_ClientContainerInstance_Mesh *Asura_ClientContainerInstance::FindFromUniqueID_Mesh(unsigned int uUniqueID) const
{
    return Asura_Container_Cast<Asura_ClientContainerInstance_Mesh const >(FindFromUniqueID(uUniqueID));
}




// match: 0x00E9EB90
Asura_ClientContainerInstance_Collection *Asura_ClientContainerInstance::FindFromUniqueID_Collection(unsigned int uUniqueID)
{
    return Asura_Container_Cast<Asura_ClientContainerInstance_Collection>(FindFromUniqueID(uUniqueID));
}
// match: 0x00E9EC00
const Asura_ClientContainerInstance_Collection *Asura_ClientContainerInstance::FindFromUniqueID_Collection(unsigned int uUniqueID) const
{
    return Asura_Container_Cast<Asura_ClientContainerInstance_Collection const >(FindFromUniqueID(uUniqueID));
}





































// match: 0x00E9EE00
Asura_ClientContainerInstance_Health *Asura_ClientContainerInstance::FindFromUniqueID_Health(unsigned int uUniqueID)
{
    return Asura_Container_Cast<Asura_ClientContainerInstance_Health>(FindFromUniqueID(uUniqueID));
}
// match: 0x00E9EE70
const Asura_ClientContainerInstance_Health *Asura_ClientContainerInstance::FindFromUniqueID_Health(unsigned int uUniqueID) const
{
    return Asura_Container_Cast<Asura_ClientContainerInstance_Health const >(FindFromUniqueID(uUniqueID));
}












// match: 0x00E9F000
Asura_Container_ClientFunctor_SetIgnorePhysics::Asura_Container_ClientFunctor_SetIgnorePhysics(bool bIgnore)
    : m_bIgnore(bIgnore)
{ }








// match: 0x00E9F1B0
void Asura_Container_ClientFunctor_SetIgnorePhysics::GetTraversalFlags(Asura_ContainerTraversalFlags &xFlags) const
{
    xFlags.Reset(AsuraContainerClass_Mesh);
}

// match: 0x00E9F290
void Asura_Container_ClientFunctor_SetIgnorePhysics::ProcessMesh(Asura_ClientContainerInstance_Mesh *const pxMesh)
{
    pxMesh->SetIgnorePhysicsFlag(m_bIgnore);
}




// match: 0x00E9EF50
void Asura_ClientContainerInstance::SetIgnorePhysics(bool bIgnore)
{
    Asura_Container_ClientFunctor_SetIgnorePhysics xFunctor(bIgnore);
    Traverse(xFunctor);
}













// match: 0x00E9F3B0
Asura_ClientContainerInstance_Mesh::Asura_ClientContainerInstance_Mesh(const Asura_Container_Mesh &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_pxAnimation(NULL), m_pxPhysicsObject(NULL), m_bAABBValid(false), m_uAnimationControllerHash(0u)
{
    m_fInitialAnimTimer = 0.0f;
    m_fCreatedLocalTime = Asura_Timers::GetLocalScaledTime();
    m_ePhysicsTypeBeforeExternalControl = NUM_ASURA_PHYSICS_OBJECT_TYPES;
}
// match: 0x00E9F5E0
Asura_ClientContainerInstance_Mesh::~Asura_ClientContainerInstance_Mesh()
{
    if (Asura_Container_System::IsDoingStateChange() && m_pxParentCollection != NULL && m_pxAnimation != NULL) {
        const Asura_Container_Mesh &xContainerMesh = GetContainer();
        const unsigned int uMeshGroupHash = xContainerMesh.GetMeshGroupHash();
        if (uMeshGroupHash != 0u) {
            const unsigned int uAnimID = xContainerMesh.GetAnimHash();
            const Asura_AnimationController_Animation *pxAnimController = m_pxAnimation->GetControllerAnimationFromHash(GetAnimationControllerHash());
            if (pxAnimController != NULL) {
            } else {
            }
            const float fTimer = 0.0f;
            const int iAnimFlags = xContainerMesh.GetAnimFlags();
            m_pxParentCollection->StoreAnimTimer(uAnimID, uMeshGroupHash, fTimer, iAnimFlags);
        }
    }
    if (m_pxAnimation != NULL) {
        m_pxAnimation->~Asura_Animation();
        // unrec +0x012E: mov dword ptr [ebp - 0x130], eax
    } else {
    }
    m_pxAnimation = NULL;
    DestroyPhysicsObject();
    m_xInterface.UnregisterMesh(*this);
}








// match: 0x00E9F940
bool Asura_ClientContainerInstance_Mesh::ShouldFreezeAnimation() const
{
    if (Asura_ScreenShot_System::ShouldFreezeFrame()) {
        return true;
    }
    return false;
}















// match: 0x00E9FA20
bool Asura_ClientContainerInstance_Mesh::IsIgnoreForDamage() const
{
    const Asura_Container_Mesh &xContainerMesh = GetContainer();
    return xContainerMesh.IsIgnoreForDamage();
}
























































// match: 0x00E9FCC0
void Asura_ClientContainerInstance_Mesh::UpdateCachedBoundingBox()
{
    if (m_pxAnimation != NULL) {
        m_pxAnimation->GetCoarseBoundingBox(m_xAABB);
        m_bAABBValid = ValidateBoundingBox(m_xAABB);
        return;
    }
    m_bAABBValid = false;
}







// match: 0x00E9FD50
void Asura_ClientContainerInstance_Mesh::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (m_pxPhysicsObject != NULL) {
        ASURA_PHYSICS_OBJECT_TYPE eType = m_pxPhysicsObject->GetType();
        if (eType != ASURA_PHYSICS_OBJECT_STATIC) {
            if (eType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL) {
                m_pxPhysicsObject->TeleportTo(xPosition);
                m_pxPhysicsObject->SetOrientation(xOrientation, false);
            }
            Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
        }
    }
}








// match: 0x00E9FE00
bool Asura_ClientContainerInstance_Mesh::ShouldNotifyParentOnAnimFinished() const
{
    if (m_pxParentCollection != NULL) {
        return m_pxParentCollection->ShouldNotifyOnAnimFinished(*this);
    }
    return false;
}

















































































































































































































































































































// match: 0x00EA1390
void Asura_ClientContainerInstance_Mesh::CopyPhysicsProperties()
{
    if (m_pxParentCollection != NULL && m_pxPhysicsObject != NULL) {
        if (GetFlag(2u)) {
            const Asura_ClientContainerInstance_Physics *const pxProperties = m_pxParentCollection->FindPhysics();
            if (pxProperties != NULL) {
                const Asura_Container_Physics &xContainer = pxProperties->GetContainer();
                // unrec +0x007D: push ecx
                // unrec +0x007E: fstp dword ptr [esp]
                // unrec +0x0087: call 0xb01281
                // unrec +0x0094: push ecx
                // unrec +0x0095: fstp dword ptr [esp]
                // unrec +0x009E: call 0xb15605
                // unrec +0x00AB: push ecx
                // unrec +0x00AC: fstp dword ptr [esp]
                // unrec +0x00B5: call 0xb10d17
                // unrec +0x00C2: push ecx
                // unrec +0x00C3: fstp dword ptr [esp]
                // unrec +0x00CC: call 0xb1ed86
                // unrec +0x00D9: push ecx
                // unrec +0x00DA: fstp dword ptr [esp]
                // unrec +0x00E3: call 0xb0486e
                if (m_pxPhysicsObject->GetInvMass(false) != xContainer.GetInvMass()) {
                    // unrec +0x011B: push ecx
                    // unrec +0x011C: fstp dword ptr [esp]
                    // unrec +0x0125: call 0xae0e19
                }
            }
        }
    }
}
// match: 0x00EA19F0
void Asura_ClientContainerInstance_Mesh::DestroyPhysicsObject()
{
    if (m_pxPhysicsObject != NULL) {
        Asura_Physics_Object::Destroy(m_pxPhysicsObject);
        m_pxPhysicsObject = NULL;
        ResetFlag(2u);
    }
}





































































// match: 0x00EA1CF0
void Asura_ClientContainerInstance_Mesh::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    const Asura_Container_Mesh &xContainerMesh = GetContainer();
    ResetFlag(0x10000);
    ResetFlag(16u);
    ResetFlag(64u);
    ResetFlag(0x40000);
    CreateAnimation(&xContainerMesh);
    if (m_pxAnimation != NULL) {
        if (IsForcedOff()) {
            DestroyPhysicsObject();
        } else {
            if (m_pxPhysicsObject == NULL) {
                CreatePhysicsObject(&xContainerMesh);
            } else {
                CopyPhysicsProperties();
            }
        }
    }
    const bool bOwnPhysics = xContainerMesh.HasOwnPhysicsObject();
    const bool bHasPhysics = xContainerMesh.IsPhysicsObject();
    const bool bNoCollisions = xContainerMesh.HasNoCollisions();
    if (!bOwnPhysics && bHasPhysics && !bNoCollisions) {
        if (m_pxPhysicsObject == NULL) {
            if (IsForcedOff()) {
                SetFlag(16u);
            }
            if (!bOwnPhysics) {
                SetFlag(64u);
            }
            if (m_pxPhysicsObject != NULL) {
                m_pxPhysicsObject->SetAssociatedEntityGuid(GetOwnerGuid());
                xData.m_iNumPhysics += 1;
                if (GetFlag(2u)) {
                    unsigned int uID = GetUniqueID();
                    if (!bOwnPhysics) {
                        uID = Asura_Container_UID_Helper::GetParentUniqueID(uID);
                    }
                    const bool bShouldInitFromShared = xContainerMesh.ShouldInitFromSharedPhysicsObject();
                    const bool bCullingAllowed = xContainerMesh.IsPhysicsObjectCullingAllowed();
                    const bool bInitialisedPosOri = xData.AddDynamicPhysics(m_pxPhysicsObject, uID, GetUniqueID(), bShouldInitFromShared, bCullingAllowed);
                    if (bInitialisedPosOri) {
                        SetFlag(0x10000);
                    } else {
                        if (xContainerMesh.ShouldDetachPhysicsFromAttachment()) {
                            SetFlag(0x40000);
                        }
                    }
                }
            }
            if (m_pxAnimation != NULL) {
                if (IsForcedOff()) {
                    UnregisterRender();
                    m_xInterface.UnregisterMesh(*this);
                } else {
                    RegisterRender();
                    m_xInterface.RegisterMesh(*this);
                }
                if (xContainerMesh.HasShadow()) {
                    if (!IsForcedOff()) {
                        if (!IsDisabled()) {
                            xData.m_iNumRenderShadow += 1;
                        }
                    }
                }
                if (!xContainerMesh.IsIgnoreForLOS()) {
                    if (!IsForcedOff()) {
                        xData.m_iNumLOS += 1;
                    }
                }
            }
            if (GetFlag(0x80000)) {
                if (GetFlag(2u)) {
                    ResetFlag(2u);
                    if (m_pxPhysicsObject != NULL) {
                        m_pxPhysicsObject->ChangeType(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);
                    }
                }
            }
            EndInitialisation();
        }
    }
}















































































// match: 0x00EA2410
void Asura_ClientContainerInstance_Mesh::BlockLinks(const Asura_Container_Mesh &xContainerMesh, const bool bBlock)
{
    if (xContainerMesh.ShouldBlockWaypointLinksAtRuntime()) {
        Asura_ServerEntity_Container *pxServerContainer = Asura_ServerEntity_Container::FindEntity(GetOwnerGuid(), true);
        if (pxServerContainer != NULL) {
            Asura_ServerContainerInstance *pxServerInstance = pxServerContainer->FindFromUniqueID(GetUniqueID());
            if (pxServerInstance != NULL) {
                pxServerInstance->BlockLinkAtRuntime(bBlock);
            }
        }
    }
}





































// match: 0x00EA26D0
bool Asura_ClientContainerInstance_Mesh::GetDontRenderFlag() const
{
    const Asura_Container_Mesh &xContainerMesh = GetContainer();
    bool bDontRender = xContainerMesh.IsDontRender();
    if (xContainerMesh.GetInitialDelayDontRender() + m_fCreatedLocalTime > Asura_Timers::GetLocalScaledTime()) {
        bDontRender = bDontRender == 0;
    }
    return bDontRender;
}









































































































// match: 0x00EA2B40
void Asura_ClientContainerInstance_Mesh::RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const
{
    if (m_pxAnimation == NULL) {
        return;
    }
    if (IsDisabled()) {
        return;
    }
    if (IsForcedOff()) {
        return;
    }
    if (bShadow) {
        const Asura_Container_Mesh &xContainerMesh = GetContainer();
        if (!xContainerMesh.HasShadow()) {
            return;
        }
        const bool bDontRender = GetDontRenderFlag();
        if (bDontRender) {
            return;
        }
    }












    ASURA_ASSERT(m_pxAnimation->GetCoarseBoundingSphereRadius() > 0.0f, "Animation is not initialised");
    xCB.CB(*m_pxAnimation, uRenderFlags);
}




// match: 0x00EA2CB0
void Asura_ClientContainerInstance_Mesh::SetTexturePriority()
{
    if (m_pxAnimation != NULL) {
        Asura_Texture_Streaming_System::SetTexturePriority(m_pxAnimation, 1.0f);
    }
}


























































// match: 0x00EA2F50
bool Asura_ClientContainerInstance_Mesh::GetRenderAABB(Asura_Bounding_Box &xAABB) const
{
    if (m_bAABBValid) {
        xAABB = m_xAABB;
        return true;
    }
    return false;
}









// match: 0x00EA2FE0
void Asura_ClientContainerInstance_Mesh::OnExternalMovement()
{
    if (m_pxPhysicsObject != NULL) {
        if (GetFlag(2u)) {
            if (!GetFlag(0x40000)) {
                const Asura_Vector_3 &xPosition = m_pxPhysicsObject->GetPosition();
                const Asura_Matrix_3x3 &xOrientation = m_pxPhysicsObject->GetOrientation();
                if (HasPositionChanged(xPosition, xOrientation)) {
                    OnPositionChange(xPosition, xOrientation, false);
                    if (m_pxParentCollection != NULL) {
                        m_pxParentCollection->OnChildExternalMovement(this);
                        m_pxParentCollection->OnChildSpatialPropertiesChange();
                    }
                }
            }
        }
    }
}





































































// match: 0x00EA3340
void Asura_ClientContainerInstance_Mesh::OnTick()
{
    Asura_Bounding_Box xNewAABB;
    if (m_pxAnimation == NULL) {
        m_bAABBValid = false;
        return;
    }
    const Asura_Container_Mesh &xContainerMesh = GetContainer();
    float fTimeStep = -1.0f;
    if (ShouldFreezeAnimation()) {
        fTimeStep = 0.0f;
    } else {
        if (xContainerMesh.IsUsingAnimTimeScaleOverride()) {
            // unrec +0x0084: fxch st(1)
            // unrec +0x0086: fcompi st(1)
            // unrec +0x0088: fstp st(0)
            // unrec +0x008A: jbe 0xea33f9
            fTimeStep = Asura_Timers::GetGameTimeSlice() * (xContainerMesh.GetAnimTimeScaleOverride() / Asura_Timers::GetGameTimeScale());
        }
    }
    if (xContainerMesh.ShouldAlwaysUpdateBones()) {
        if (m_pxAnimation->GetCachedControllerData().GetBonesUpdateStamp() < m_pxAnimation->GetCachedControllerData().GetTimerUpdateStamp()) {
        }
    }
    m_pxAnimation->Update(fTimeStep, true);
    if (xContainerMesh.UseMovementOffset()) {
        Asura_Vector_3 xPosOffset;
        Asura_Quat xQuatOffset;
        if (m_pxAnimation->GetMovementOffset(&xPosOffset, &xQuatOffset)) {
            Asura_Vector_3 xNewPos;
            Asura_Matrix_3x3 xNewMat;
            Asura_Matrix_3x3 xMatOffset;
            xQuatOffset.ToMatrix(xMatOffset);
            xNewPos = m_xCachedPosition + xPosOffset * m_xCachedOrientation;
            xNewMat = m_xCachedOrientation * xMatOffset;
            if (GetFlag(2u)) {
                if (GetFlag(0x40000)) {
                    MovePhysics(xNewPos, xNewMat);
                    m_pxAnimation->SetPositionAndOrientation(xNewPos, xNewMat);
                }
                m_pxAnimation->GetCoarseBoundingBox(xNewAABB);
                const bool bChanged = m_xAABB != xNewAABB;
                if (bChanged) {
                    m_xAABB.MinX = xNewAABB.MinX;
                    m_xAABB.MaxX = xNewAABB.MaxX;
                    m_xAABB.MinY = xNewAABB.MinY;
                    m_xAABB.MaxY = xNewAABB.MaxY;
                    m_xAABB.MinZ = xNewAABB.MinZ;
                    m_xAABB.MaxZ = xNewAABB.MaxZ;
                    m_bAABBValid = ValidateBoundingBox(m_xAABB);
                    if (m_pxParentCollection != NULL) {
                        m_pxParentCollection->OnChildSpatialPropertiesChange();
                    }
                }
            }
        }
    }
}






























// match: 0x00EA3A20
void Asura_ClientContainerInstance_Mesh::UpdateFromGraphColour()
{
    if (m_pxAnimation == NULL) {
        return;
    }
    const Asura_Container_Mesh &xContainerMesh = GetContainer();
    if (!xContainerMesh.HasSelfIllumination()) {
        return;
    }
    if (!GetFlag(4u)) {
        if (xContainerMesh.IsUsingStrobeForSelfIllumination()) {
            m_pxAnimation->SetSelfIlluminationEnable(false);
            return;
        }
    }
    Asura_RGBA xColour(1.0f, 1.0f, 1.0f, 0.0f);
    float fContribution = xContainerMesh.GetSelfIlluminationContribution();
    float fColourise = 0.0f;
    const bool bUseFlicker = xContainerMesh.IsUsingGraphFlickerForSelfIllumination();
    const bool bUseColour = xContainerMesh.IsUsingGraphColourForSelfIllumination();
    if (!bUseFlicker) {
        if (bUseColour) {
            Asura_Container_GraphColour_Output xOutput;
            if (GetGraphColourFromCollection(xOutput)) {
                if (!GetFlag(8u)) {
                    m_pxAnimation->SetSelfIlluminationEnable(false);
                    return;
                }
                if (bUseFlicker) {
                    fContribution *= xOutput.m_fIntensity;
                }
                if (bUseColour) {
                    xColour.m_fR *= xOutput.m_xColour.m_fR;
                    xColour.m_fG *= xOutput.m_xColour.m_fG;
                    xColour.m_fB *= xOutput.m_xColour.m_fB;
                    fColourise = xContainerMesh.GetSelfIlluminationColourise();
                }
                m_pxAnimation->SetSelfIllumination(fContribution, fColourise, xColour);
            }
        }
    }
}














// match: 0x00EA4010
bool Asura_ClientContainerInstance_Mesh::LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
{
    if (m_pxAnimation == NULL) {
        return false;
    }
    const Asura_Container_Mesh &xContainerMesh = GetContainer();
    if (!xContainerMesh.IsIgnoreForLOS()) {
        if (!IsForcedOff()) {
            if (IsDisabled()) {
                return false;
            }
            if (pxInput->GetIgnoreNonStaticContainers()) {
                if (GetPhysicsObject()) {
                    if (GetPhysicsObject()->GetType()) {
                        return false;
                    }
                    if (m_pxAnimation->LOSTest(m_pxAnimation->GetPosition(), m_pxAnimation->GetOrientation(), pxInput, pxOutput)) {
                        pxOutput->m_iHitAttachmentID = GetUniqueID();
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

























































// match: 0x00EA43C0
Asura_ClientContainerInstance *Asura_ClientContainerInstance_Mesh::FindByMarker(unsigned int uMarkerHash)
{
    if (m_pxAnimation != NULL) {
        const Asura_Hierarchy_Skin *const pxSkin = m_pxAnimation->GetSkin(0u);
        if (pxSkin != NULL) {
            int iMarkerIndex = -1;
            if (pxSkin->GetMarkerPointIndex(uMarkerHash, iMarkerIndex)) {
                return this;
            }
        }
    }
    return NULL;
}








// match: 0x00EA44A0
void Asura_ClientContainerInstance_Mesh::SetAttachedToMarkerPoint()
{
    const Asura_Container_Mesh &xContainerMesh = GetContainer();
    if (xContainerMesh.ShouldDetachPhysicsFromAttachment()) {
        return;
    }
    SetFlag(1u);
    if (m_pxPhysicsObject != NULL) {
        m_pxPhysicsObject->ChangeType(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);
        ResetFlag(2u);
        UpdatePhysicsFlags();
    }
}







// match: 0x00EA4550
void Asura_ClientContainerInstance_Mesh::OnAttachedTo()
{
    if (!IsRegisteredForEvent_OnTick()) {
        RegisterEvent_OnTick();
    }
}













































// match: 0x00EA4770
void Asura_ClientContainerInstance_Mesh::SetIgnorePhysicsFlag(bool bIgnore)
{
    if (bIgnore) {
        SetFlag(0x20000);
    } else {
        ResetFlag(0x20000);
    }
    if (m_pxPhysicsObject != NULL) {
        const bool bOldIgnore = m_pxPhysicsObject->IsIgnore();
        if (bOldIgnore != bIgnore) {
            m_pxPhysicsObject->SetIgnore(bIgnore);
        }
    }
}









// match: 0x00EA4830
void Asura_ClientContainerInstance_Mesh::SetExternallyControlled(const bool bSet)
{
    const bool bWasExternallyControlled = IsExternallyControlled();
    if (bWasExternallyControlled != bSet) {
        if (bSet) {
            if (m_pxPhysicsObject != NULL) {
                m_ePhysicsTypeBeforeExternalControl = m_pxPhysicsObject->GetType();
                m_pxPhysicsObject->ChangeType(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);
            }
        } else {
            if (m_pxPhysicsObject != NULL) {
                m_pxPhysicsObject->ChangeType(m_ePhysicsTypeBeforeExternalControl);
            }
            m_ePhysicsTypeBeforeExternalControl = NUM_ASURA_PHYSICS_OBJECT_TYPES;
        }
        CopyPhysicsProperties();
        UpdatePhysicsFlags();
    }
}






















































// match: 0x00EA4B20
bool Asura_ClientContainerInstance_Mesh::GetTightBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const
{
    if (m_pxAnimation != NULL) {
        const float fTempRadius = m_pxAnimation->GetTightBoundingSphereRadius();
        if (fTempRadius > 0.0f) {
            fRadius = fTempRadius;
            xCentre = m_pxAnimation->GetBoundingSphereCentre();
            return true;
        }
    }
    return false;
}


// match: 0x00EA4BD0
bool Asura_ClientContainerInstance_Mesh::GetCoarseBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const
{
    if (m_pxAnimation != NULL) {
        const float fTempRadius = m_pxAnimation->GetCoarseBoundingSphereRadius();
        if (fTempRadius > 0.0f) {
            fRadius = fTempRadius;
            xCentre = m_pxAnimation->GetBoundingSphereCentre();
            return true;
        }
    }
    return false;
}



















































// match: 0x00EA4F40
void Asura_ClientContainerInstance_Mesh::ApplyRotationalImpulse(const Asura_Euler_3 &xImpulse, bool bIgnoreMass)
{
    if (!Asura_Network::IsServer()) {
        return;
    }
    if (m_pxPhysicsObject != NULL) {
        if (m_pxPhysicsObject->GetType() == ASURA_PHYSICS_OBJECT_DYNAMIC) {
            m_pxPhysicsObject->ApplyRotationalImpulse(xImpulse, bIgnoreMass);
        }
    }
}


// match: 0x00EA4FE0
Asura_ClientContainerInstance *Asura_ClientContainerInstance_Mesh::FindFromRigidBodyHandle(int iHandle)
{
    if (m_pxPhysicsObject != NULL) {
        if (m_pxPhysicsObject->GetHandle() == iHandle) {
            return this;
        }
    }
    return NULL;
}





// match: 0x00EA5050
bool Asura_ClientContainerInstance_Mesh::GetBasePosOriForAttachment(const bool bUseCentreOfObject, Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation) const
{
    if (!GetFlag(64u)) {
        return false;
    }
    if (m_pxPhysicsObject != NULL) {
        if (bUseCentreOfObject) {
        } else {
        }
        xPosition = m_pxPhysicsObject->GetPosition();
        xOrientation = m_pxPhysicsObject->GetOrientation();
        return true;
    } else {
        if (m_pxAnimation != NULL) {
            if (bUseCentreOfObject) {
            } else {
            }
            xPosition = m_pxAnimation->GetPosition();
            const Asura_Quat &xQuat = m_pxAnimation->GetOrientQuat();
            xQuat.ToMatrix(xOrientation);
            return true;
        }
    }
    return false;
}





// match: 0x00EA51E0
bool Asura_ClientContainerInstance_Mesh::GetBasePosOriForAttachmentCache(Asura_Vector_3 &xPosition_Centre, Asura_Vector_3 &xPosition_Pivot, Asura_Quat &xOrientQuat) const
{
    if (!GetFlag(64u)) {
        return false;
    }
    if (m_pxPhysicsObject != NULL) {
        xPosition_Centre = Asura_Vector_3(m_pxPhysicsObject->GetCentreOfMass());
        xPosition_Pivot = m_pxPhysicsObject->GetPosition();
        xOrientQuat.FromMatrix(m_pxPhysicsObject->GetOrientation());
        return true;
    } else {
        if (m_pxAnimation != NULL) {
            xPosition_Centre = m_pxAnimation->GetBoundingSphereCentre();
            xPosition_Pivot = m_pxAnimation->GetPosition();
            xOrientQuat = m_pxAnimation->GetOrientQuat();
            m_pxAnimation->GetOrientQuat();
            return true;
        }
    }
    return false;
}








// match: 0x00EA5330
void Asura_ClientContainerInstance_Mesh::SetAnimTimer(float fAnimTimer)
{
    m_fInitialAnimTimer = fAnimTimer;
}








// match: 0x00EA5380
Asura_ClientContainerInstance_SoundEvent::Asura_ClientContainerInstance_SoundEvent(const Asura_Container_SoundEvent &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_iSoundEventHandle(-1)
{
    if (Asura_Container_System::IsDoingCreateOrActivate()) {
        if (xContainer.IsTransitionOnly()) {
            DisableInstance();
        }
    }
}

// match: 0x00EA5750
Asura_ClientContainerInstance_SoundEvent::~Asura_ClientContainerInstance_SoundEvent()
{
    if (m_iSoundEventHandle != -1) {
        const float fVolume = Asura_Sound_Event_System::GetVolumeScale(m_iSoundEventHandle);
        const bool bAllowFadeAndOutro = fVolume > 0.0f;
        if (bAllowFadeAndOutro) {
        } else {
        }
        const float fFadeOutTime = -1.0f;
        Asura_Sound_Event_System::Stop(m_iSoundEventHandle, fFadeOutTime, bAllowFadeAndOutro);
    }
}
// match: 0x00EA5870
void Asura_ClientContainerInstance_SoundEvent::SetStrobe(bool bStrobeOn)
{
    Asura_ClientContainerInstance::SetStrobe(bStrobeOn);
    const Asura_Container_SoundEvent &xContainer = GetContainer();
    if (!xContainer.IsUsingStrobe()) {
        return;
    }
    const bool bInvert = xContainer.IsInvertingStrobe();
    if (bInvert) {
        bStrobeOn = bStrobeOn == 0;
    }
    if (xContainer.IsTriggerOnStrobe()) {
        if (bStrobeOn) {
            const float fFadeOutTime = 0.25f;
            Asura_Sound_Event_System::Stop(m_iSoundEventHandle, fFadeOutTime, true);










            ASURA_ASSERT(m_iSoundEventHandle == ASURA_INVALID_HANDLE, "Sound handle still in use!");
            CreateSound(false);
        }
        return;
    }
    if (IsEnabled()) {
        if (Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle)) {
            if (bStrobeOn) {
            } else {
            }
            const float fVolumeScale = 0.0f;
            Asura_Sound_Event_System::SetVolumeScale(m_iSoundEventHandle, fVolumeScale);
        }
    }
}






























// match: 0x00EA5F30
void Asura_ClientContainerInstance_SoundEvent::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (IsEnabled() && m_iSoundEventHandle != -1) {
        if (Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle)) {
            Asura_Sound_Event_System::UpdatePosition(m_iSoundEventHandle, xPosition);
        }
    }
    Asura_ClientContainerInstance::TeleportAndInitialise(xPosition, xOrientation);
}














// match: 0x00EA5FE0
void Asura_ClientContainerInstance_SoundEvent::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle)) {
        Asura_Sound_Event_System::UpdatePosition(m_iSoundEventHandle, xPosition);
    }
    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}






// match: 0x00EA6070
void Asura_ClientContainerInstance_SoundEvent::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    if (!GetFlag(256u)) {
        const Asura_Container_SoundEvent &xContainer = GetContainer();
        if (IsEnabled()) {
            RegisterEvent_OnTimerExpired(0.0f, 0x77B959A);
            RegisterEvent_OnTick();
        } else {
            if (xContainer.IsUsingStrobe()) {
                if (xContainer.IsTriggerOnStrobe()) {
                    RegisterEvent_OnTick();
                }
            }
        }
    }
    EndInitialisation();
}









// match: 0x00EA6170
void Asura_ClientContainerInstance_SoundEvent::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    if (m_iSoundEventHandle != -1) {
        if (IsAttachedToMarker()) {
            if (Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle)) {
                Asura_Sound_Event_System::UpdatePosition(m_iSoundEventHandle, xPosition);
            }
        }
    }
    Asura_ClientContainerInstance::OnPositionChange(xPosition, xOrientation, bInformParent);
}






// match: 0x00EA6230
void Asura_ClientContainerInstance_SoundEvent::OnEventFinished()
{
    Asura_Sound_Event_System::FinishedWithHandle(m_iSoundEventHandle);
    DisableInstance();
}



// match: 0x00EA62A0
void Asura_ClientContainerInstance_SoundEvent::OnTick()
{
    if (m_iSoundEventHandle != -1) {
        if (!Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle)) {
            OnEventFinished();
        }
    }
}

































// match: 0x00EA63F0
void Asura_ClientContainerInstance_SoundEvent::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "SoundEvent");
}







































// match: 0x00EA6BA0
Asura_ClientContainerInstance_Collection::~Asura_ClientContainerInstance_Collection()
{
    DeleteAllChildren();
    DeleteAllEvents();
}




// match: 0x00EA6CA0
bool Asura_ClientContainerInstance_Collection::ChangeState(const Asura_Container_InputState &xInputState)
{
    bool bStateChanged = Asura_Container_InputStateWithOverride::ChangeState(m_xInputState, m_xStateOverrideFlags, xInputState);
    if (IsForcedOff()) {
        m_xInputState.SetOff();
    }
    if (!m_xChildCollection.IsEmpty()) {
        const Asura_ClientContainerInstance_Health *const pxHealth = FindHealth(false);
        if (pxHealth != NULL) {
        } else {
        }
        const float fHealthPercent = 100.0f;
        const Asura_Container_Collection &xCollection = GetContainer();








        ASURA_ASSERT(xCollection.GetNumInputs() == xInputState.GetNumInputs(), "Mismatch in number of state inputs");
        Asura_Container_OutputState xOutputState;
        xCollection.ConvertState(m_xInputState, fHealthPercent, xOutputState);
        int i = m_xChildCollection.GetSize() - 1;
        for (; i >= 0; i = i - 1) {
            const unsigned int u = i;
            const unsigned int uChildContainerHash = xCollection.GetChildContainerHash(u);
            Asura_Container_InputState xChildInputState;
            xOutputState.GetChildInputState(uChildContainerHash, xChildInputState);
            const bool bTurnOff = xChildInputState.IsOff();
            if (m_xChildCollection[u] != NULL) {
                m_xChildCollection[u];
                const unsigned int uClass = m_xChildCollection[u]->GetClassificationSkipAttachment();
                const bool bIsBaseClass = Asura_Container_System::IsBaseClassification(uClass, m_xInterface);
                if (bIsBaseClass) {
                    if (bTurnOff) {
                        m_xChildCollection[u];
                        m_xChildCollection[u]->DisableInstance();
                    } else {
                        m_xChildCollection[u];
                        m_xChildCollection[u]->EnableInstance();
                    }
                }
                if (bTurnOff) {
                    if (!bIsBaseClass) {
                        Asura_ClientContainerInstance *const pxToDestroy = m_xChildCollection[u];
                        m_xChildCollection[u];
                        m_xChildCollection[u] = NULL;
                        m_xChildCollection[u];
                        Asura_Container_System::DestroyClientInstance(pxToDestroy);
                    }
                    bStateChanged = true;
                }
            } else {
                if (!bTurnOff) {
                    m_xChildCollection[u] = Asura_Container_System::CreateClientInstance(uChildContainerHash, m_xInterface, this);
                    m_xChildCollection[u];
                    bStateChanged = true;
                }
            }
            if (m_xChildCollection[u] != NULL) {
                m_xChildCollection[u];
                if (m_xChildCollection[u]->ChangeState(xChildInputState)) {
                    bStateChanged = true;
                }
            }
        }
        RefreshCachedChildData();
    }
    if (bStateChanged) {
        OnStateChange();
        return true;
    }
    return false;
}














































// match: 0x00EA7460
const Asura_ClientContainerInstance_Health *Asura_ClientContainerInstance_Collection::FindHealth(bool bEnabledOnly) const
{
    const Asura_Container_Collection &xCollection = GetContainer();
    const int iIndex = xCollection.FindHealthIndex();
    if (m_xChildCollection.IsIndexValid(iIndex)) {
        m_xChildCollection[iIndex];
        const Asura_ClientContainerInstance_Health *pxHealth = Asura_Container_Cast<Asura_ClientContainerInstance_Health const >(m_xChildCollection[iIndex]);
        if (pxHealth != NULL) {
            if (bEnabledOnly) {
                if (!pxHealth->IsOff()) {
                    return pxHealth;
                }




                ASURA_ASSERT(pxHealth, "Couldn't find the health container.");
            }
        }
    }
    return NULL;
}



// match: 0x00EA7600
bool Asura_ClientContainerInstance_Collection::HasDamageOverrideChanged(float fOldHealthPercent, float fNewHealthPercent) const
{
    const Asura_Container_Collection &xCollection = GetContainer();
    return xCollection.HasDamageOverrideChanged(m_xInputState, fOldHealthPercent, fNewHealthPercent);
}





// match: 0x00EA76F0
void Asura_ClientContainerInstance_Collection::SetStrobe(bool bStrobeOn)
{
    Asura_ClientContainerInstance::SetStrobe(bStrobeOn);
    if (IsOff()) {
        return;
    }
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xIterator.GetData();
        Asura_ClientContainerInstance *pxChild = Asura_ClientContainerInstance::ConvertChild(xIterator.GetData());
        if (pxChild != NULL) {
            pxChild->SetStrobe(bStrobeOn);
        }
    }
}







// match: 0x00EA7900
void Asura_ClientContainerInstance_Collection::DeleteAllChildren()
{
    if (!m_xChildCollection.IsEmpty()) {
        int i = m_xChildCollection.GetSize() - 1;
        for (; i >= 0; i = i - 1) {
            Asura_ClientContainerInstance *const pxToDestroy = m_xChildCollection[i];
            m_xChildCollection[i];
            m_xChildCollection[i] = NULL;
            m_xChildCollection[i];
            if (pxToDestroy != NULL) {
                if (pxToDestroy->GetUniqueID() == -1) {
                    const unsigned int uNextID = Asura_Container_UID_Helper::GetUniqueIDForChild(m_uUniqueID, i);
                    pxToDestroy->SetUniqueID(uNextID);
                }
            }
            Asura_Container_System::DestroyClientInstance(pxToDestroy);
        }
        m_xChildCollection.Clear();
    }
    RefreshCachedChildData();
    RefreshTraversalFlags();
}














// match: 0x00EA7B00
void Asura_ClientContainerInstance_Collection::DeleteAllEvents()
{
    if (!m_xEventCacheCollection.IsEmpty()) {
        m_xInterface.UnregisterForHandleEvents(*this);
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Event::Cache *> > xIterator = m_xEventCacheCollection.BeginIteration();
        for (; xIterator.IsIterating(); xIterator.Next()) {
            xIterator.GetData();
            Asura_Event::Cache *pxCache = xIterator.GetData();
            Asura_Event::DestroyCache(pxCache);
        }
        m_xEventCacheCollection.Clear();
    }
    RefreshTraversalFlags();
}













































































// match: 0x00EA8000
void Asura_ClientContainerInstance_Collection::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (!IsOff()) {
        if (IsEnabled()) {
            Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
            for (; xIterator.IsIterating(); xIterator.Next()) {
                xIterator.GetData();
                Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
                if (pxChildInstance != NULL) {
                    pxChildInstance->TeleportTo(xPosition, xOrientation);
                }
            }
        }
    }
    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}







// match: 0x00EA8130
void Asura_ClientContainerInstance_Collection::Render(unsigned int uOverallRenderFlags, const Asura_ContainerTraversalFlags &xTraversalFlags)
{
    if (!IsOff()) {
        if (IsEnabled()) {
            if (CanRender()) {
                Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
                for (; xIterator.IsIterating(); xIterator.Next()) {
                    xIterator.GetData();
                    Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
                    if (pxChildInstance != NULL) {
                        if (pxChildInstance->CanTraverse(xTraversalFlags)) {
                            pxChildInstance->Render(uOverallRenderFlags, xTraversalFlags);
                        }
                    }
                }
            }
        }
    }
}































// match: 0x00EA8340
void Asura_ClientContainerInstance_Collection::RegisterShadow(bool bShadowsDisabled, bool bCSMShadowsDisabled)
{
    if (!IsOff()) {
        if (IsEnabled()) {
            Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
            for (; xIterator.IsIterating(); xIterator.Next()) {
                xIterator.GetData();
                Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
                if (pxChildInstance != NULL) {
                    const bool bCanTraverse = pxChildInstance->CanTraverse(Asura_ContainerTraversalFlags(2u));
                    if (bCanTraverse) {
                        pxChildInstance->RegisterShadow(bShadowsDisabled, bCSMShadowsDisabled);
                    }
                }
            }
        }
    }
}

// match: 0x00EA8490
void Asura_ClientContainerInstance_Collection::RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const
{
    if (!IsOff()) {
        if (IsEnabled()) {
            Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
            for (; xIterator.IsIterating(); xIterator.Next()) {
                xIterator.GetData();
                const Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
                if (pxChildInstance != NULL) {
                    pxChildInstance->RenderWithCallback(xCB, bShadow, uRenderFlags);
                }
            }
        }
    }
}




// match: 0x00EA85B0
bool Asura_ClientContainerInstance_Collection::GetRenderAABB(Asura_Bounding_Box &xAABB) const
{
    if (m_bRenderAABBValid) {
        if (!IsOff()) {
            if (IsEnabled()) {
                xAABB = m_xRenderAABB;
                return true;
            }
        }
    }
    return false;
}



// match: 0x00EA8670
void Asura_ClientContainerInstance_Collection::OnChildSpatialPropertiesChange()
{
    Asura_Bounding_Box xTemp;
    m_bRenderAABBValid = false;
    if (!IsOff()) {
        if (IsEnabled()) {
            m_xRenderAABB.Reset();
            Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
            for (; xIterator.IsIterating(); xIterator.Next()) {
                xIterator.GetData();
                Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
                if (pxChildInstance != NULL) {
                    if (pxChildInstance->GetRenderAABB(xTemp)) {
                        m_xRenderAABB.Set(xTemp);
                        m_bRenderAABBValid = ValidateBoundingBox(m_xRenderAABB);
                    }
                }
            }
        }
    }
    if (m_pxParentCollection != NULL) {
        m_pxParentCollection->OnChildSpatialPropertiesChange();
    }
}
















// match: 0x00EA8820
void Asura_ClientContainerInstance_Collection::OnDisableInstance()
{
    Asura_ClientContainerInstance::OnDisableInstance();
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xIterator.GetData();
        Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
        if (pxChildInstance != NULL) {
            pxChildInstance->DisableInstance();
        }
    }
}







// match: 0x00EA8910
void Asura_ClientContainerInstance_Collection::OnEnableInstance()
{
    Asura_ClientContainerInstance::OnEnableInstance();
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xIterator.GetData();
        Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
        if (pxChildInstance != NULL) {
            pxChildInstance->EnableInstance();
        }
    }
}









// match: 0x00EA8A00
void Asura_ClientContainerInstance_Collection::OnChildExternalMovement(const Asura_ClientContainerInstance *pxChildThatChanged)
{
    if (!IsOff()) {
        if (IsEnabled()) {
            Asura_ClientContainerInstance *const pxInstanceAttachedTo = GetInstanceAttachedTo();
            const Asura_ClientContainerInstance *const pxSharedMesh = Asura_ClientContainerInstance::ConvertChild(pxInstanceAttachedTo);



            ASURA_ASSERT(!pxSharedMesh || pxSharedMesh->GetClassification() == AsuraContainerClass_Mesh, "Expected a container mesh instance!");
            const bool bSharedPhysicsChanged = pxSharedMesh == pxChildThatChanged;
            if (bSharedPhysicsChanged) {
                if (GetBasePosOriForAttachmentCache(m_xSharedPosition_Centre, m_xSharedPosition_Pivot, m_xSharedOrientQuat)) {
                    SetFlag(0x20000);
                }
            }
            Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.GetBegin();
            for (; xIterator.IsIterating(); xIterator.Next()) {
                xIterator.GetData();
                Asura_ClientContainerInstance_Attachment *pxAttachment = Asura_Container_Cast<Asura_ClientContainerInstance_Attachment>(xIterator.GetData());
                if (pxAttachment == NULL) {
                    continue;
                }
                const Asura_ClientContainerInstance *const pxAttachmentChild = pxAttachment->GetChild();
                if (pxAttachmentChild == pxChildThatChanged) {
                    continue;
                }
                const Asura_ClientContainerInstance *const pxParentMesh = pxAttachment->GetParentMeshForAttachment(pxSharedMesh);
















                ASURA_ASSERT(!pxParentMesh || pxParentMesh->GetClassification() == AsuraContainerClass_Mesh, "Expected a container mesh instance!");
                if (pxParentMesh == pxChildThatChanged) {
                    pxAttachment->OnPositionChange(m_xCachedPosition, m_xCachedOrientation, false);
                }
            }
        }
    }
}








// match: 0x00EA8CE0
void Asura_ClientContainerInstance_Collection::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    Asura_Bounding_Box xTemp;
    m_bRenderAABBValid = false;
    if (!IsOff()) {
        if (IsEnabled()) {
            Asura_ClientContainerInstance *pxInstanceAttachedTo = GetInstanceAttachedTo();
            m_xRenderAABB.Reset();
            if (pxInstanceAttachedTo != NULL) {
                pxInstanceAttachedTo->OnPositionChange(xPosition, xOrientation, false);
            }
            Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.GetBegin();
            for (; xIterator.IsIterating(); xIterator.Next()) {
                xIterator.GetData();
                Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
                if (pxChildInstance != NULL) {
                    if (pxInstanceAttachedTo != pxChildInstance) {
                        pxChildInstance->OnPositionChange(xPosition, xOrientation, false);
                    }
                    if (pxChildInstance->GetRenderAABB(xTemp)) {
                        m_xRenderAABB.Set(xTemp);
                        m_bRenderAABBValid = ValidateBoundingBox(m_xRenderAABB);
                    }
                }
            }
            if (GetBasePosOriForAttachmentCache(m_xSharedPosition_Centre, m_xSharedPosition_Pivot, m_xSharedOrientQuat)) {
                SetFlag(0x20000);
            }
        }
    }
    Asura_ClientContainerInstance::OnPositionChange(xPosition, xOrientation, bInformParent);
}

























// match: 0x00EA8F50
void Asura_ClientContainerInstance_Collection::OnStateChange()
{
    const unsigned int uUniqueID = GetUniqueID();
    if (uUniqueID != -1) {
        m_xInterface.RegisterForHandleEvents(*this, true, true);
    }
}






// match: 0x00EA8FD0
void Asura_ClientContainerInstance_Collection::OnAnimFinished(const Asura_ClientContainerInstance_Mesh &xMesh)
{
    const bool bHasOnAnimFinishEvents = GetContainer().HasMeshOnAnimFinishEvent();
    if (bHasOnAnimFinishEvents) {
        if (!m_xEventCacheCollection.IsEmpty()) {
            const Asura_Collection_Vector<unsigned int> &xMeshList = GetContainer().GetMeshOnAnimFinishEvent();
            const unsigned int uMeshContainerHash = xMesh.GetContainerHash();
            if (xMeshList.Contains(uMeshContainerHash)) {
                Asura_EventContextCollection *pxContext = m_xInterface.GetEventContext();
                if (pxContext != NULL) {
                    if (pxContext->IsEmpty()) {
                        m_xInterface.InitialiseEventContext();
                    }
                    Asura_EventContext_Container_MeshAnimFinished *pxContext_MeshContainerHash = NULL;
                    if (pxContext->Find<Asura_EventContext_Container_MeshAnimFinished>(pxContext_MeshContainerHash)) {
                        pxContext_MeshContainerHash->SetMeshContainerHash(uMeshContainerHash);
                    }
                    HandleEvents(*pxContext);
                    if (pxContext_MeshContainerHash != NULL) {
                        pxContext_MeshContainerHash->SetMeshContainerHash(0u);
                    }
                }
            }
        }
    }
    if (m_pxParentCollection != NULL) {
        if (m_pxParentCollection->GetFlag(0x80000)) {
            m_pxParentCollection->OnAnimFinished(xMesh);
        }
    }
}


















// match: 0x00EA92E0
void Asura_ClientContainerInstance_Collection::OnAnimFinishedNotifyServer(const Asura_ClientContainerInstance_Mesh &xMesh)
{
    if (Asura_Network::IsServer()) {
        Asura_ServerEntity_Container *pxServerEntity = Asura_ServerEntity_Container::FindEntity(GetOwnerGuid(), true);
        if (pxServerEntity != NULL) {
            Asura_ServerContainerInstance *pxRoot = pxServerEntity->GetServerInstanceRootNonConst();
            if (pxRoot != NULL) {
                Asura_ServerContainerInstance_Collection *pxServerThis = pxRoot->FindFromUniqueID_Collection(GetUniqueID());
                if (pxServerThis != NULL) {
                    pxServerThis->OnAnimFinished(xMesh);
                }
            }
        }
    }
}









// match: 0x00EA93E0
bool Asura_ClientContainerInstance_Collection::ShouldNotifyOnAnimFinished(const Asura_ClientContainerInstance_Mesh &xMesh) const
{
    if (!GetFlag(0x80000)) {
        return false;
    }
    const bool bHasOnAnimFinishEvents = GetContainer().HasMeshOnAnimFinishEvent();
    if (bHasOnAnimFinishEvents) {
        const Asura_Collection_Vector<unsigned int> &xMeshList = GetContainer().GetMeshOnAnimFinishEvent();
        if (xMeshList.Contains(xMesh.GetContainerHash())) {
            return true;
        }
    }
    if (m_pxParentCollection != NULL) {
        return m_pxParentCollection->ShouldNotifyOnAnimFinished(xMesh);
    }
    return false;
}



























































































































































// match: 0x00EA9C60
Asura_ClientContainerInstance *Asura_ClientContainerInstance_Collection::FindFromUniqueID_Internal(Asura_Container_UID_Relative xRelativeUID)
{
    if (xRelativeUID.IsInvalid()) {
        return NULL;
    }
    if (xRelativeUID.IsThisNode()) {
        return this;
    }
    const unsigned int uChild = xRelativeUID.GetNextChildIndex();
    if (uChild >= m_xChildCollection.GetSize()) {
        ASURA_ASSERTF(0, "Invalid child ID, ContainerCollection owner Guid:%u, has %u children but trying to access child %u", m_uOwnerGuid, m_xChildCollection.GetSize(), uChild);
        return NULL;
    }
    if (m_xChildCollection[uChild] != NULL) {
        Asura_Container_UID_Relative xNextRelativeUID(xRelativeUID);
        xNextRelativeUID.MoveToNextNode();
        // unrec +0x0126: mov ecx, esp
        // unrec +0x012C: call 0xb15fce
        // unrec +0x0142: call eax
        // unrec +0x0144: jmp 0xea9da8
    }
    return NULL;
}

// match: 0x00EAA090
Asura_ClientContainerInstance *Asura_ClientContainerInstance_Collection::FindFromHash(const unsigned int uHash)
{
    Asura_ClientContainerInstance *pxFoundInstance = Asura_ClientContainerInstance::FindFromHash(uHash);
    if (pxFoundInstance == NULL) {
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
        for (; xIterator.IsIterating() && pxFoundInstance == NULL; xIterator.Next()) {
            xIterator.GetData();
            Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
            if (pxChildInstance != NULL) {
                pxFoundInstance = pxChildInstance->FindFromHash(uHash);
            }
        }
    }
    return pxFoundInstance;
}








// match: 0x00EAA1B0
bool Asura_ClientContainerInstance_Collection::FindMarkerPoint(Asura_ClientContainerInstance_Attachment *pxAttachment)
{
    if (IsOff()) {
        return false;
    }
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xIterator.GetData();
        Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
        if (pxChildInstance != NULL) {
            const bool bFound = pxChildInstance->FindMarkerPoint(pxAttachment);
            if (bFound) {
                return true;
            }
        }
    }
    return false;
}



// match: 0x00EAA2D0
Asura_ClientContainerInstance *Asura_ClientContainerInstance_Collection::FindByMarker(unsigned int uMarkerHash)
{
    if (IsOff()) {
        return NULL;
    }
    Asura_ClientContainerInstance *pxFound = NULL;
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
    for (; xIterator.IsIterating() && pxFound == NULL; xIterator.Next()) {
        xIterator.GetData();
        Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
        if (pxChildInstance != NULL) {
            pxFound = pxChildInstance->FindByMarker(uMarkerHash);
        }
    }
    return pxFound;
}







// match: 0x00EAA3F0
void Asura_ClientContainerInstance_Collection::SetAttachedToMarkerPoint()
{
    SetFlag(1u);
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xIterator.GetData();
        Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
        if (pxChildInstance != NULL) {
            pxChildInstance->SetAttachedToMarkerPoint();
        }
    }
}










































































// match: 0x00EAA700
bool Asura_ClientContainerInstance_Collection::GetTightBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const
{
    float fNewRadius;
    if (IsOff()) {
        return false;
    }
    bool bSet = false;
    Asura_Vector_3 xNewCentre;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xIterator.GetData();
        const Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
        if (pxChildInstance != NULL) {
            if (pxChildInstance->GetTightBoundingSphere(fNewRadius, xNewCentre)) {
                if (!bSet) {
                    fRadius = fNewRadius;
                    xCentre = xNewCentre;
                    bSet = true;
                } else {
                    Asura_Vector_3 xDiff = xNewCentre - xCentre;
                    if (xDiff.ApproximatelyEquals(Asura_Maths::ZeroVector3, 9.99999997e-07f)) {
                    } else {
                    }
                    const float fCentreDiff = xDiff.Normalise();
                    const float fMaxRadius = fCentreDiff + fNewRadius;
                    if (fMaxRadius > fRadius) {
                        const float fCentreDisp = (fMaxRadius - fRadius) * 0.5f;
                        xCentre += xDiff * fCentreDisp;
                        fRadius += fCentreDisp;
                    }
                }
            }
        }
    }
    return bSet;
}









// match: 0x00EAA9C0
bool Asura_ClientContainerInstance_Collection::GetCoarseBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const
{
    float fNewRadius;
    if (IsOff()) {
        return false;
    }
    bool bSet = false;
    Asura_Vector_3 xNewCentre;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xIterator.GetData();
        const Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
        if (pxChildInstance != NULL) {
            if (pxChildInstance->GetCoarseBoundingSphere(fNewRadius, xNewCentre)) {
                if (!bSet) {
                    fRadius = fNewRadius;
                    xCentre = xNewCentre;
                    bSet = true;
                } else {
                    Asura_Vector_3 xDiff = xNewCentre - xCentre;
                    if (xDiff.ApproximatelyEquals(Asura_Maths::ZeroVector3, 9.99999997e-07f)) {
                    } else {
                    }
                    const float fCentreDiff = xDiff.Normalise();
                    const float fMaxRadius = fCentreDiff + fNewRadius;
                    if (fMaxRadius > fRadius) {
                        const float fCentreDisp = (fMaxRadius - fRadius) * 0.5f;
                        xCentre += xDiff * fCentreDisp;
                        fRadius += fCentreDisp;
                    }
                }
            }
        }
    }
    return bSet;
}










// match: 0x00EAAC80
void Asura_ClientContainerInstance_Collection::HandleEvents(Asura_EventContextCollection &xContexts)
{
    Asura_EventContext_ContainerInstance_UniqueID *pxContext_UniqueID = NULL;
    if (xContexts.Find<Asura_EventContext_ContainerInstance_UniqueID>(pxContext_UniqueID)) {
        pxContext_UniqueID->SetUniqueID(GetUniqueID());
    }
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Event::Cache *> > xIterator = m_xEventCacheCollection.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xIterator.GetData();
        Asura_Event::Cache *pxCache = xIterator.GetData();
        if (pxCache != NULL) {
            pxCache->Handle(xContexts);
        }
    }
}













// match: 0x00EAAE10
void Asura_ClientContainerInstance_Collection::RefreshCachedChildData()
{
    m_xCachedChildData.Reset();
    ResetFlag(0x10000);
    if (IsOff()) {
        m_xCachedChildData.m_ucNumGraphColours = 0;
        return;
    }
    bool bFailed = false;
    unsigned int uIndex = 0u;
    unsigned int uNumGraphs = 0u;
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator(m_xChildCollection.BeginIteration());
    // unrec +0x0089: jmp 0xeaaeac
    xIterator.Next();
    uIndex += 1;
    while (xIterator.IsIterating()) {
        xIterator.GetData();
        const Asura_ClientContainerInstance *pxChild = Asura_ClientContainerInstance::ConvertChild(xIterator.GetData());
        if (pxChild == NULL) {
            continue;
        }
        const unsigned int uClassification = pxChild->GetClassification();
        if (uClassification == 11u) {
            if (uIndex > 255u) {
                bFailed = true;
                break;
            }
            if (uNumGraphs >= 4u) {
                bFailed = true;
                continue;
            }
            // unrec +0x0102: mov byte ptr [eax + 0xc4], cl
            uNumGraphs += 1;
        } else {
            if (uClassification == 13u) {
                if (uIndex < 255u) {
                    m_xCachedChildData.m_ucPhysics = static_cast<unsigned char>(uIndex);
                }
            } else {
                if (uClassification == 10u) {
                    SetFlag(0x10000);
                }
            }
        }
    }
    if (bFailed) {
        m_xCachedChildData.ResetColourGraphs();
        return;
    }
    m_xCachedChildData.m_ucNumGraphColours = static_cast<unsigned char>(uNumGraphs);
}




















// match: 0x00EAB030
void Asura_ClientContainerInstance_Collection::RefreshTraversalFlags()
{
    const unsigned int uInitialFlags = !m_xEventCacheCollection.IsEmpty();
    ResetTraversalFlags(AsuraContainerClass_Collection, uInitialFlags);
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator(m_xChildCollection.BeginIteration());
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xIterator.GetData();
        const Asura_ClientContainerInstance *pxChild = xIterator.GetData();
        if (pxChild != NULL) {
            Asura_ContainerTraversalFlags uChildTraversalFlags(pxChild->GetTraversalFlags());
            MergeTraversalFlags(uChildTraversalFlags);
        }
    }
}











































































































































































// match: 0x00EABAE0
Asura_ClientContainerInstance *Asura_ClientContainerInstance_Collection::FindFromRigidBodyHandle(int iHandle)
{
    if (iHandle == -1) {
        return NULL;
    }
    if (IsOff()) {
        return NULL;
    }
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        xIterator.GetData();
        Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
        if (pxChildInstance != NULL) {
            Asura_ClientContainerInstance *pxResult = pxChildInstance->FindFromRigidBodyHandle(iHandle);
            if (pxResult != NULL) {
                return pxResult;
            }
        }
    }
    return NULL;
}


































































// match: 0x00EABE70
void Asura_ClientContainerInstance_Collection::SetParam_SharedMeshCachedData(const Asura_Container_SharedMeshCachedData &xData)
{
    if (!GetFlag(0x20000)) {
        m_xSharedOrientQuat = xData.m_xSharedOrientQuat;
        m_xSharedPosition_Centre = xData.m_xSharedPosition_Centre;
        m_xSharedPosition_Pivot = xData.m_xSharedPosition_Pivot;
        SetFlag(0x20000);
    }
}




























// match: 0x00EAC020
void Asura_ClientContainerInstance_Collection::Traverse(Asura_Container_ClientFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const
{
    xFunctor.Process(this);
    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
    for (; xIterator.IsIterating() && !xFunctor.IsDone(); xIterator.Next()) {
        xIterator.GetData();
        const Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
        if (pxChildInstance != NULL) {
            if (pxChildInstance->CanTraverse(xFlags)) {
                pxChildInstance->Traverse(xFunctor, xFlags);
            }
        }
    }
}

// match: 0x00EAC1B0
void Asura_ClientContainerInstance_Collection::Traverse(Asura_Container_ClientFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags)
{
    xFunctor.Process(this);
    Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
    for (; xIterator.IsIterating() && !xFunctor.IsDone(); xIterator.Next()) {
        xIterator.GetData();
        Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
        if (pxChildInstance != NULL) {
            if (pxChildInstance->CanTraverse(xFlags)) {
                pxChildInstance->Traverse(xFunctor, xFlags);
            }
        }
    }
}







// match: 0x00EAC300
void Asura_ClientContainerInstance_Collection::StoreAnimTimer(unsigned int uAnimHash, unsigned int uMeshGroupHash, float fTimer, int iAnimFlags)
{
    if (uAnimHash != 0u && uMeshGroupHash != 0u) {
        const bool bStored = m_xCachedAnimTimers.StoreAnimTimer(uAnimHash, uMeshGroupHash, fTimer, iAnimFlags);





        ASURA_ASSERT(bStored, "Couldn't store the animation timer in the container collection.");
    }
}








// match: 0x00EAC3F0
float Asura_ClientContainerInstance_Collection::RestoreAnimTimer(unsigned int uAnimHash, unsigned int uMeshGroupHash, bool bRestore, bool bRandomise, float fSavedTime)
{
    if (uAnimHash != 0u) {
        if (bRestore && uMeshGroupHash != 0u) {
            float fReturnTimer = 0.0f;
            if (m_xCachedAnimTimers.GetAnimTimer(uAnimHash, uMeshGroupHash, fReturnTimer)) {
                return fReturnTimer;
            }
        }
        if (fSavedTime != 0.0f) {
            return fSavedTime;
        }
        if (bRandomise) {
            return Asura_Random::GetFloat();
        }
    }
    return 0.0f;
}


























// match: 0x00EAC510
bool Asura_ClientContainerInstance_Collection::GetTweenData(unsigned int uAnimHash, unsigned int uMeshGroupHash, unsigned int &uOldAnimHash, float &fOldAnimTime, int &iOldAnimFlags) const
{
    if (uAnimHash != 0u && uMeshGroupHash != 0u) {
        const Asura_ClientContainerInstance_Collection::MeshGroupAnimData *pxData = m_xCachedAnimTimers.GetMeshGroup(uMeshGroupHash);
        if (pxData != NULL && pxData->m_uAnimHash != uAnimHash) {
            uOldAnimHash = pxData->m_uAnimHash;
            fOldAnimTime = pxData->m_fParametricTimer;
            iOldAnimFlags = pxData->m_iAnimFlags;
            return true;
        }
    }
    return false;
}

























// match: 0x00EAC660
Asura_ClientContainerInstance *Asura_ClientContainerInstance_Collection::GetInstanceAttachedTo() const
{
    const unsigned int uIndex = GetSharedMeshIndex();
    if (m_xChildCollection.IsIndexValid(uIndex)) {
        m_xChildCollection[uIndex];
        return m_xChildCollection[uIndex];
    }
    return NULL;
}

















































































































// match: 0x00EACEF0
void Asura_ClientContainerInstance_Collection::CachedAnimTimers::Reset()
{
    m_xList.Clear();
}

































































// match: 0x00EAD1C0
Asura_ClientContainerInstance_Attachment::Asura_ClientContainerInstance_Attachment(const Asura_Container_Attachment &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_pxChild(NULL), m_pxParentMeshForMarker(NULL), m_iMarkerIndex(0u), m_pxAnimAttachment(NULL)
{
    CreateChild();
}



// match: 0x00EAD720
Asura_ClientContainerInstance_Attachment::~Asura_ClientContainerInstance_Attachment()
{
    UnlinkFromParent();
    DeleteChild();
}



// match: 0x00EAD790
void Asura_ClientContainerInstance_Attachment::UnlinkFromParent()
{
    if (m_pxAnimAttachment != NULL) {
        m_pxAnimAttachment->UnlinkAttachment();
        m_pxAnimAttachment = NULL;
    }
    if (m_pxParentMeshForMarker != NULL) {
        m_pxParentMeshForMarker = NULL;
        m_iMarkerIndex = 0u;
    }
}

























// match: 0x00EAD8C0
bool Asura_ClientContainerInstance_Attachment::ChangeState(const Asura_Container_InputState &xInputState)
{
    bool bStateChanged = false;
    UnlinkFromParent();
    if (m_pxChild == NULL) {
        if (!IsForcedOff()) {
            if (GetMarkerPointHash()) {
                CreateChild();
                if (m_pxChild != NULL) {
                    bStateChanged = true;
                }
            }
        }
    }
    if (m_pxChild != NULL) {
        if (m_pxChild->ChangeState(xInputState)) {
            bStateChanged = true;
        }
        RefreshTraversalFlags();
    }
    if (bStateChanged) {
        OnStateChange();
        return true;
    }
    return false;
}





















// match: 0x00EAD9E0
void Asura_ClientContainerInstance_Attachment::CreateChild()
{
    if (m_pxChild == NULL) {
        const Asura_Container_Attachment &xContainer = GetContainer();
        const unsigned int uChildContainerHash = xContainer.GetChildContainerHash();
        m_pxChild = Asura_Container_System::CreateClientInstance(uChildContainerHash, m_xInterface, this);
        RefreshTraversalFlags();
    }
}







// match: 0x00EADAC0
void Asura_ClientContainerInstance_Attachment::DeleteChild()
{
    if (m_pxChild != NULL) {
        Asura_ClientContainerInstance *const pxToDestroy = m_pxChild;
        m_pxChild = NULL;
        if (pxToDestroy != NULL) {
            if (pxToDestroy->GetUniqueID() == -1) {
                pxToDestroy->SetUniqueID(GetUniqueID());
            }
        }
        Asura_Container_System::DestroyClientInstance(pxToDestroy);
        RefreshTraversalFlags();
    }
}











// match: 0x00EADB70
void Asura_ClientContainerInstance_Attachment::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    Asura_Matrix_3x3 xNewOri;
    Asura_Vector_3 xNewPos;
    if (ApplyOffset(xPosition, xOrientation, xNewPos, xNewOri)) {
        if (m_pxChild != NULL) {
            m_pxChild->TeleportAndInitialise(xNewPos, xNewOri);
        }
    } else {
        if (m_pxChild != NULL) {
            m_pxChild->TeleportAndInitialise(xPosition, xOrientation);
        }
    }
    Asura_ClientContainerInstance::TeleportAndInitialise(xPosition, xOrientation);
    SetFlag(0x10000);
}

















// match: 0x00EADCE0
void Asura_ClientContainerInstance_Attachment::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    Asura_Vector_3 xNewPos;
    Asura_Matrix_3x3 xNewOri;
    if (ApplyOffset(xPosition, xOrientation, xNewPos, xNewOri)) {
        if (m_pxChild != NULL) {
            m_pxChild->TeleportTo(xNewPos, xNewOri);
        }
    } else {
        if (m_pxChild != NULL) {
            m_pxChild->TeleportTo(xPosition, xOrientation);
        }
    }
    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}

















// match: 0x00EADE40
void Asura_ClientContainerInstance_Attachment::Render(unsigned int uOverallRenderFlags, const Asura_ContainerTraversalFlags &xTraversalFlags)
{
    if (m_pxParentMeshForMarker == NULL) {
        if (CanRender() && m_pxChild != NULL) {
            if (m_pxChild->CanTraverse(xTraversalFlags)) {
                m_pxChild->Render(uOverallRenderFlags, xTraversalFlags);
            }
        }
    }
}



// match: 0x00EADF00
void Asura_ClientContainerInstance_Attachment::RegisterShadow(bool bShadowsDisabled, bool bCSMShadowsDisabled)
{
    if (m_pxParentMeshForMarker == NULL && m_pxChild != NULL) {
        const bool bCanTraverse = m_pxChild->CanTraverse(Asura_ContainerTraversalFlags(2u));
        if (bCanTraverse) {
            m_pxChild->RegisterShadow(bShadowsDisabled, bCSMShadowsDisabled);
        }
    }
}



// match: 0x00EADFC0
void Asura_ClientContainerInstance_Attachment::RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const
{
    if (m_pxParentMeshForMarker == NULL && m_pxChild != NULL) {
        m_pxChild->RenderWithCallback(xCB, bShadow, uRenderFlags);
    }
}



















// match: 0x00EAE060
void Asura_ClientContainerInstance_Attachment::OnDisableInstance()
{
    Asura_ClientContainerInstance::OnDisableInstance();
    if (m_pxChild != NULL) {
        m_pxChild->DisableInstance();
    }
}







// match: 0x00EAE0D0
void Asura_ClientContainerInstance_Attachment::OnEnableInstance()
{
    Asura_ClientContainerInstance::OnEnableInstance();
    if (m_pxChild != NULL) {
        m_pxChild->EnableInstance();
    }
}









// match: 0x00EAE140
void Asura_ClientContainerInstance_Attachment::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    Asura_Vector_3 xNewPos;
    Asura_Matrix_3x3 xNewOri;
    if (ApplyOffset(xPosition, xOrientation, xNewPos, xNewOri)) {
        if (m_pxChild != NULL) {
            m_pxChild->OnPositionChange(xNewPos, xNewOri, false);
        }
    } else {
        if (m_pxChild != NULL) {
            m_pxChild->OnPositionChange(xPosition, xOrientation, false);
        }
    }
    Asura_ClientContainerInstance::OnPositionChange(xPosition, xOrientation, bInformParent);
    SetFlag(0x10000);
}






















// match: 0x00EAE2C0
void Asura_ClientContainerInstance_Attachment::OnStateChange()
{
}





// match: 0x00EAE300
void Asura_ClientContainerInstance_Attachment::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    ResetFlag(16u);
    ResetFlag(64u);


    ASURA_ASSERT(m_pxParentMeshForMarker==0, "Parent mesh should have been cleared before calling Initialise.");
    bool bAttachedToMarkerOrPhysics = false;
    if (m_pxChild != NULL) {
        const unsigned int uMarkerHash = GetMarkerPointHash();
        if (uMarkerHash != 0u) {
            if (pxParentCollection != NULL) {
                const bool bFound = pxParentCollection->FindMarkerPoint(this);
                if (!bFound) {
                    const bool bOk = IsDisabled();













                    ASURA_ASSERTF(bOk, "Couldn't find container attachment marker point (0x%08x) for entity %u, attachment 0x%08X.", uMarkerHash, GetOwnerGuid(), GetContainerHash());
                    if (bFound) {
                        SetFlag(1u);
                        m_pxChild->SetAttachedToMarkerPoint();
                        bAttachedToMarkerOrPhysics = true;
                    } else {
                        DeleteChild();
                    }
                    // unrec +0x01C4: jmp 0xeae501
                    if (ShouldAttachToPhysicsObject()) {
                        SetFlag(1u);
                        m_pxChild->SetAttachedToMarkerPoint();
                        bAttachedToMarkerOrPhysics = true;
                    }
                    if (m_pxChild != NULL) {
                        m_pxChild->SetUniqueID(GetUniqueID());
                        m_pxChild->Initialise(pxParentCollection, xData);
                        if (!bAttachedToMarkerOrPhysics) {
                            if (m_pxChild->GetClassification() != 3u) {
                                if (m_pxChild->GetFlag(16u)) {
                                    SetFlag(16u);
                                }
                                if (m_pxChild->GetFlag(64u)) {
                                    SetFlag(64u);
                                }
                            }
                        }
                    }
                    RefreshTraversalFlags();
                    EndInitialisation();
                }
            }
        }
    }
}















































































































// match: 0x00EAEB00
const Asura_ClientContainerInstance *Asura_ClientContainerInstance_Attachment::GetParentMeshForAttachment(const Asura_ClientContainerInstance *pxParentCollectionSharedMesh) const
{
    if (ShouldAttachToPhysicsObject()) {
        return pxParentCollectionSharedMesh;
    } else {
        if (m_pxParentMeshForMarker != NULL) {
            return m_pxParentMeshForMarker;
        }
    }
    return NULL;
}








// match: 0x00EAEB80
unsigned int Asura_ClientContainerInstance_Attachment::GetMarkerPointHash() const
{
    const Asura_Container_Attachment &xContainer = GetContainer();
    return xContainer.GetMarkerPointHash();
}





// match: 0x00EAEBE0
bool Asura_ClientContainerInstance_Attachment::FindMarkerPoint(Asura_ClientContainerInstance_Attachment *pxAttachment)
{
    if (pxAttachment == this) {
        return false;
    }
    if (m_pxChild != NULL) {
        if (!GetMarkerPointHash()) {
            return m_pxChild->FindMarkerPoint(pxAttachment);
        }
    }
    return false;
}










// match: 0x00EAEC80
Asura_ClientContainerInstance *Asura_ClientContainerInstance_Attachment::FindByMarker(unsigned int uMarkerHash)
{
    if (m_pxChild != NULL) {
        return m_pxChild->FindByMarker(uMarkerHash);
    }
    return NULL;
}







// match: 0x00EAED10
bool Asura_ClientContainerInstance_Attachment::GetTightBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const
{
    if (m_pxChild != NULL) {
        return m_pxChild->GetTightBoundingSphere(fRadius, xCentre);
    }
    return false;
}

// match: 0x00EAEDA0
bool Asura_ClientContainerInstance_Attachment::GetCoarseBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const
{
    if (m_pxChild != NULL) {
        return m_pxChild->GetCoarseBoundingSphere(fRadius, xCentre);
    }
    return false;
}




// match: 0x00EAEE30
void Asura_ClientContainerInstance_Attachment::SetAttachedToMarkerPoint()
{
    SetFlag(1u);
    if (m_pxChild != NULL) {
        m_pxChild->SetAttachedToMarkerPoint();
    }
}





// match: 0x00EAEEC0
Asura_ClientContainerInstance *Asura_ClientContainerInstance_Attachment::FindFromHash(const unsigned int uHash)
{
    Asura_ClientContainerInstance *pxFoundInstance = Asura_ClientContainerInstance::FindFromHash(uHash);
    if (pxFoundInstance == NULL) {
        if (m_pxChild == NULL) {
            return NULL;
        } else {
            return m_pxChild->FindFromHash(uHash);
        }
    }
    return pxFoundInstance;
}











// match: 0x00EAEF70
bool Asura_ClientContainerInstance_Attachment::ShouldAttachToPhysicsObject() const
{
    const Asura_Container_Attachment &xAttachment = GetContainer();
    return xAttachment.ShouldAttachToPhysicsObject();
}






// match: 0x00EAEFD0
bool Asura_ClientContainerInstance_Attachment::GetBasePosOriForAttachment(Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation) const
{
    const Asura_Container_Attachment &xAttachment = GetContainer();
    if (xAttachment.ShouldAttachToPhysicsObject()) {



        ASURA_ASSERT(m_pxParentCollection, "Null parent pointer");
        if (m_pxParentCollection != NULL) {
            const bool bUseCentreOfObject = xAttachment.IsPositionTakenFromCentreOfObject();
            return m_pxParentCollection->GetBasePosOriForAttachment(bUseCentreOfObject, xPosition, xOrientation);
        }
    } else {
        if (m_pxParentMeshForMarker != NULL) {
            Asura_Animation *const pxAnim = m_pxParentMeshForMarker->GetAnimation();




            ASURA_ASSERT(pxAnim, "Null animation pointer");
            if (pxAnim != NULL) {
                return pxAnim->GetMarkerLocation(GetMarkerIndex(), 0, &xPosition, &xOrientation, true);
            }
        }
    }
    return false;
}




// match: 0x00EAF240
bool Asura_ClientContainerInstance_Attachment::GetCachedData(Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation) const
{
    if (GetFlag(0x10000)) {
        xPosition = m_xCachedPosition;
        xOrientation = m_xCachedOrientation;
        return true;
    }
    return false;
}













































// match: 0x00EAF3F0
void Asura_ClientContainerInstance_Attachment::Traverse(Asura_Container_ClientFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const
{
    xFunctor.Process(this);
    if (m_pxChild != NULL) {
        if (!xFunctor.IsDone()) {
            if (m_pxChild->CanTraverse(xFlags)) {
                m_pxChild->Traverse(xFunctor, xFlags);
            }
        }
    }
}
// match: 0x00EAF4C0
void Asura_ClientContainerInstance_Attachment::Traverse(Asura_Container_ClientFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags)
{
    xFunctor.Process(this);
    if (m_pxChild != NULL) {
        if (!xFunctor.IsDone()) {
            if (m_pxChild->CanTraverse(xFlags)) {
                m_pxChild->Traverse(xFunctor, xFlags);
            }
        }
    }
}







// match: 0x00EAF590
Asura_ClientContainerInstance_PFX::Asura_ClientContainerInstance_PFX(const Asura_Container_PFX &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_uEffectID(0u), m_bTeleport(true)
{
    if (Asura_Container_System::IsDoingCreateOrActivate()) {
        if (xContainer.IsTransitionOnly()) {
            DisableInstance();
        }
    }
}

// match: 0x00EAF700
Asura_ClientContainerInstance_PFX::~Asura_ClientContainerInstance_PFX()
{
    const bool bImmediate = Asura_Container_System::IsDoingStateChange() == Asura_Container_System::IsDoingStateChange();
    StopEffect(bImmediate);
}




























































































// match: 0x00EAFD20
void Asura_ClientContainerInstance_PFX::StopEffect(bool bImmediate)
{
    if (m_uEffectID != 0u) {
        if (Asura_PFX_System::DoesEffectExist(m_uEffectID)) {
            Asura_PFX_System::StopEffect(m_uEffectID, bImmediate);
            if (bImmediate) {
                OnEffectFinished();
            }
            return;
        }
        OnEffectFinished();
    }
}










// match: 0x00EAFE00
void Asura_ClientContainerInstance_PFX::SetStrobe(bool bStrobeOn)
{
    Asura_ClientContainerInstance::SetStrobe(bStrobeOn);
    if (m_uEffectID != 0u) {
        const Asura_Container_PFX &xContainer = GetContainer();
        if (xContainer.IsUsingStrobe()) {
            if (Asura_PFX_System::DoesEffectExist(m_uEffectID)) {
                Asura_PFX_System::SetEffectInvisibleByAttachment(m_uEffectID, bStrobeOn == bStrobeOn);
            }
        }
    }
}









// match: 0x00EAFF20
void Asura_ClientContainerInstance_PFX::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    m_bTeleport = true;
    Asura_ClientContainerInstance::TeleportAndInitialise(xPosition, xOrientation);
}














// match: 0x00EAFF90
void Asura_ClientContainerInstance_PFX::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    m_bTeleport = true;
    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}






// match: 0x00EB0000
void Asura_ClientContainerInstance_PFX::OnEffectFinished()
{
    UnregisterEvent_OnTick();
    m_uEffectID = 0u;
}








// match: 0x00EB0060
void Asura_ClientContainerInstance_PFX::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    if (!m_bTeleport) {
        if (!HasPositionChanged(xPosition, xOrientation)) {
            return;
        }
    }
    if (IsAttachedToMarker()) {
        Asura_PFX_System::SetEffectPosition(m_uEffectID, xPosition, xOrientation, m_bTeleport);
    }
    m_bTeleport = false;
    Asura_ClientContainerInstance::OnPositionChange(xPosition, xOrientation, bInformParent);
}











// match: 0x00EB0130
void Asura_ClientContainerInstance_PFX::OnTick()
{
    if (m_uEffectID != 0u) {
        if (!Asura_PFX_System::DoesEffectExist(m_uEffectID)) {
            OnEffectFinished();
        }
    }
}




// match: 0x00EB01C0
void Asura_ClientContainerInstance_PFX::OnTimerExpired(const unsigned int uContextHash)
{
    if (uContextHash != 0xF6681123) {
    } else {
        const Asura_Container_PFX &xContainer = GetContainer();
        const Asura_Entity_PFX_Effect_Data &xData = xContainer.GetPFXData();
        StartEffect(m_xCachedPosition, m_xCachedOrientation);
        if (xData.m_fMaxRetriggerTime > 0.0f) {
            const float fDuration = Asura_Random::GetFloat(xData.m_fMinRetriggerTime, xData.m_fMaxRetriggerTime);
            RegisterEvent_OnTimerExpired(fDuration, 0xF6681123);
        }
        return;
    }
    Asura_ClientContainerInstance::OnTimerExpired(uContextHash);
}

















// match: 0x00EB02D0
void Asura_ClientContainerInstance_PFX::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    if (!GetFlag(256u)) {
        const Asura_Container_PFX &xContainer = GetContainer();
        const float fDuration = xContainer.GetInitialDelay();
        RegisterEvent_OnTimerExpired(fDuration, 0xF6681123);
    }
    EndInitialisation();
}












// match: 0x00EB03D0
void Asura_ClientContainerInstance_PFX::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "PFX");
}










// match: 0x00EB0430
Asura_ClientContainerInstance_Corona::Asura_ClientContainerInstance_Corona(const Asura_Container_Corona &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_iCoronaHandle(-1), m_pxPreRenderFunctor(NULL)
{
}
// match: 0x00EB0530
Asura_ClientContainerInstance_Corona::~Asura_ClientContainerInstance_Corona()
{
    DestroyCorona();
}



// match: 0x00EB05A0
const Asura_Container_Corona_Param &Asura_ClientContainerInstance_Corona::GetParam() const
{
    const Asura_Container_Corona &xContainer = GetContainer();
    return xContainer.GetParam();
}






// match: 0x00EB0680
void Asura_ClientContainerInstance_Corona::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    if (IsAttachedToMarker()) {
        UpdatePosition(xPosition, xOrientation);
    }
    Asura_ClientContainerInstance::OnPositionChange(xPosition, xOrientation, bInformParent);
}









// match: 0x00EB0710
void Asura_ClientContainerInstance_Corona::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "Corona");
}






// match: 0x00EB0770
void Asura_ClientContainerInstance_Corona::SetStrobe(bool bStrobeOn)
{
    Asura_ClientContainerInstance::SetStrobe(bStrobeOn);
    if (m_iCoronaHandle != -1) {
        const Asura_Container_Corona &xContainer = GetContainer();
        if (xContainer.IsUsingStrobe()) {
            Asura_Corona_System::SetFlag_Hidden(m_iCoronaHandle, bStrobeOn == bStrobeOn);
        }
    }
}






// match: 0x00EB08D0
void Asura_ClientContainerInstance_Corona::UpdateCorona(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (m_iCoronaHandle != -1) {
        const Asura_Container_Corona &xContainer = GetContainer();
        UpdatePosition(xPosition, xOrientation);
        const int iTextureIndex = Asura_Texture_Management::GetIndexFromHashID(xContainer.GetTextureHash());
        Asura_Corona_System::SetTextureIndex(m_iCoronaHandle, iTextureIndex);
        // unrec +0x007A: push ecx
        // unrec +0x007B: fstp dword ptr [esp]
        // unrec +0x0085: call 0xafa490
        // unrec +0x0095: push ecx
        // unrec +0x0096: fstp dword ptr [esp]
        // unrec +0x00A0: call 0xb0338d
        Asura_Corona_System::SetFlag_DontFadeWithDistance(m_iCoronaHandle, xContainer.HasNoDistanceFadeOut());
        Asura_Vector_3 xDir(xOrientation.e13, xOrientation.e23, xOrientation.e33);
        Asura_Corona_System::SetDirection(m_iCoronaHandle, xDir);
        Asura_Corona_System::SetFlag_UseDirectionEffect(m_iCoronaHandle, xContainer.IsUsingDirectionFadeout());
        const Asura_RGBA &xCoronaColour = xContainer.GetColour();
        const float fColourScale = 1.0f;
        const float fColourMax = 100.0f;
        const float fRed = Asura_Maths::ClampToRange<float>(xCoronaColour.m_fR * fColourScale, 0.0f, fColourMax);
        const float fGreen = Asura_Maths::ClampToRange<float>(xCoronaColour.m_fG * fColourScale, 0.0f, fColourMax);
        const float fBlue = Asura_Maths::ClampToRange<float>(xCoronaColour.m_fB * fColourScale, 0.0f, fColourMax);
        Asura_Corona_System::SetColour(m_iCoronaHandle, fRed, fGreen, fBlue);
        if (!GetFlag(4u)) {
            SetStrobe(false);
        }
    }
}













// match: 0x00EB0F10
void Asura_ClientContainerInstance_Corona::UpdateFromGraphColour(Asura_Corona &xCorona)
{
    const Asura_Container_Corona_Param &xParam = GetParam();

    ASURA_ASSERT((&xCorona == Asura_Corona_System::GetCoronaPointer(m_iCoronaHandle)), "UpdateFromGraphColour(): Mismatch between corona pointers.");
    if (xParam.IsUsingGraph()) {
        Asura_Container_GraphColour_Output xOutput;
        if (GetGraphColourFromCollection(xOutput)) {
            Asura_RGBA xColour(xParam.m_xCoronaColour);
            if (xParam.IsUsingGraphFlicker()) {
            }
            if (xParam.IsUsingGraphColour()) {
                xColour.m_fR *= xOutput.m_xColour.m_fR;
                xColour.m_fG *= xOutput.m_xColour.m_fG;
                xColour.m_fB *= xOutput.m_xColour.m_fB;
            }
            xCorona.SetColour(xColour);
        }
        return;
    }














    ASURA_ASSERT(false, "Shouldn't be calling \"UpdateFromGraphColour()\" since the corona doesn't use it.");
}




// match: 0x00EB1320
void Asura_ClientContainerInstance_Corona::CreateCorona()
{
    const int iHandle = Asura_Corona_System::CreateCorona();
    Asura_Corona *pxCorona = Asura_Corona_System::GetCoronaPointer(iHandle);
    if (pxCorona == NULL) {


        ASURA_ASSERT(0, "Failed to create corona");
        return;
    }
    const Asura_Container_Corona_Param &xParam = GetParam();
    m_iCoronaHandle = iHandle;
    if (xParam.IsUsingGraph()) {
        if (m_pxPreRenderFunctor != NULL) {
        } else {
        }
        m_pxPreRenderFunctor = new Asura_ClientContainerInstance_Corona::PreRenderFunctor(*this);
        pxCorona->SetPreRenderFunctor(m_pxPreRenderFunctor);
    }
}








// match: 0x00EB17A0
void Asura_ClientContainerInstance_Corona::DestroyCorona()
{
    Asura_Corona_System::DestroyCorona(m_iCoronaHandle);
    m_iCoronaHandle = -1;
    if (m_pxPreRenderFunctor != NULL) {
    } else {
    }
    m_pxPreRenderFunctor = NULL;
}


// match: 0x00EB1880
void Asura_ClientContainerInstance_Corona::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    UpdateCorona(xPosition, xOrientation);
    Asura_ClientContainerInstance::TeleportAndInitialise(xPosition, xOrientation);
}






// match: 0x00EB18F0
void Asura_ClientContainerInstance_Corona::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    UpdatePosition(xPosition, xOrientation);
    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}







// match: 0x00EB1960
void Asura_ClientContainerInstance_Corona::UpdatePosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (m_iCoronaHandle == -1) {
        return;
    }
    Asura_Vector_3 xForwards(xOrientation.e13, xOrientation.e23, xOrientation.e33);
    Asura_Corona_System::SetPosition(m_iCoronaHandle, xPosition);
    Asura_Corona_System::SetDirection(m_iCoronaHandle, xForwards);
}




// match: 0x00EB1A60
void Asura_ClientContainerInstance_Corona::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    if (!GetFlag(256u)) {
        CreateCorona();
    }
    EndInitialisation();
}




























// match: 0x00EB1B80
Asura_ClientContainerInstance_LightShaft::Asura_ClientContainerInstance_LightShaft(const Asura_Container_LightShaft &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_pxLightShaft(NULL), m_pxPreRenderFunctor(NULL)
{
}
// match: 0x00EB1C80
Asura_ClientContainerInstance_LightShaft::~Asura_ClientContainerInstance_LightShaft()
{
    DestroyLightShaft();
}



// match: 0x00EB1CF0
const Asura_Container_LightShaft_Param &Asura_ClientContainerInstance_LightShaft::GetParam() const
{
    const Asura_Container_LightShaft &xContainer = GetContainer();
    return xContainer.GetParam();
}




// match: 0x00EB1DD0
const Asura_Container_Corona_Param &Asura_ClientContainerInstance_LightShaft::GetCoronaParam() const
{
    const Asura_Container_LightShaft &xContainer = GetContainer();
    return xContainer.GetCoronaParam();
}






// match: 0x00EB1E70
void Asura_ClientContainerInstance_LightShaft::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    if (IsAttachedToMarker()) {
        UpdatePosition(xPosition, xOrientation);
    }
    Asura_ClientContainerInstance::OnPositionChange(xPosition, xOrientation, bInformParent);
}









// match: 0x00EB1F00
void Asura_ClientContainerInstance_LightShaft::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "LightShaft");
}






// match: 0x00EB1F60
void Asura_ClientContainerInstance_LightShaft::SetStrobe(bool bStrobeOn)
{
    Asura_ClientContainerInstance::SetStrobe(bStrobeOn);
    if (m_pxLightShaft != NULL) {
        const Asura_Container_LightShaft &xContainer = GetContainer();
        if (xContainer.IsUsingStrobe()) {
            m_pxLightShaft->SetEnable(bStrobeOn);
        }
    }
}







// match: 0x00EB2060
void Asura_ClientContainerInstance_LightShaft::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    UpdateLightShaft(xPosition, xOrientation);
    Asura_ClientContainerInstance::TeleportAndInitialise(xPosition, xOrientation);
}






// match: 0x00EB20D0
void Asura_ClientContainerInstance_LightShaft::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    UpdatePosition(xPosition, xOrientation);
    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}








// match: 0x00EB2140
void Asura_ClientContainerInstance_LightShaft::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    if (!GetFlag(256u)) {
        CreateLightShaft();
    }
    EndInitialisation();
}






































































































































































// match: 0x00EB2D40
void Asura_ClientContainerInstance_LightShaft::DestroyLightShaft()
{
    Asura_LightShaft_System::DestroyLightShaft(m_pxLightShaft);
    m_pxLightShaft = NULL;
    if (m_pxPreRenderFunctor != NULL) {
    } else {
    }
    m_pxPreRenderFunctor = NULL;
}






















// match: 0x00EB2EB0
Asura_ClientContainerInstance_Projector::Asura_ClientContainerInstance_Projector(const Asura_Container_Projector &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_pxProjector(NULL), m_pxPreRenderFunctor(NULL)
{
}
// match: 0x00EB2FB0
Asura_ClientContainerInstance_Projector::~Asura_ClientContainerInstance_Projector()
{
    DestroyProjector();
}
// match: 0x00EB3020
void Asura_ClientContainerInstance_Projector::SetStrobe(bool bStrobeOn)
{
    Asura_ClientContainerInstance::SetStrobe(bStrobeOn);
    if (m_pxProjector == NULL) {
        return;
    }
    const Asura_Container_Projector_Param &xParam = GetParam();
    if (xParam.IsUsingStrobe()) {
        if (bStrobeOn) {
            m_pxProjector->SetDistanceFade(true, xParam.m_fDistFadeStart, xParam.m_fDistFadeRange);
            m_pxProjector->SetShadowParameters(GetShadowParam());
            return;
        }
        m_pxProjector->SetDistanceFade(false, 0.0f, 0.0f);
        m_pxProjector->SetShadowParameters(Asura_ShadowParameters(0u, 1.0f, 0.0f, 1.0f));
    }
}











// match: 0x00EB31B0
void Asura_ClientContainerInstance_Projector::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    UpdateProjector(xPosition, xOrientation);
    Asura_ClientContainerInstance::TeleportAndInitialise(xPosition, xOrientation);
}






// match: 0x00EB3220
void Asura_ClientContainerInstance_Projector::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    UpdatePosition(xPosition, xOrientation);
    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}








// match: 0x00EB3290
void Asura_ClientContainerInstance_Projector::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    if (IsAttachedToMarker()) {
        UpdatePosition(xPosition, xOrientation);
    }
    Asura_ClientContainerInstance::OnPositionChange(xPosition, xOrientation, bInformParent);
}









// match: 0x00EB3320
void Asura_ClientContainerInstance_Projector::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    if (!GetFlag(256u)) {
        CreateProjector();
    }
    EndInitialisation();
}







// match: 0x00EB33B0
const Asura_Container_Projector_Param &Asura_ClientContainerInstance_Projector::GetParam() const
{
    const Asura_Container_Projector &xProjector = GetContainer();
    return xProjector.GetParam();
}




// match: 0x00EB3490
const Asura_ShadowParameters &Asura_ClientContainerInstance_Projector::GetShadowParam() const
{
    const Asura_Container_Projector &xProjector = GetContainer();
    return xProjector.GetShadowParam();
}






















































































































































































// match: 0x00EB4020
void Asura_ClientContainerInstance_Projector::CreateProjector()
{
    Asura_Photon_System::DestroyPhoton(m_pxProjector);
    m_pxProjector = Asura_Photon_System::CreatePhoton();
    if (m_pxProjector == NULL) {


        ASURA_ASSERT(0, "Failed to create projector");
        return;
    }
    m_pxProjector->SetIsProjector(true);
    const Asura_Container_Projector_Param &xParam = GetParam();
    if (xParam.IsUsingGraph()) {
        if (m_pxPreRenderFunctor != NULL) {
        } else {
        }
        m_pxPreRenderFunctor = new Asura_ClientContainerInstance_Projector::PreRenderFunctor(*this);
        m_pxProjector->SetPreRenderFunctor(m_pxPreRenderFunctor);
    }
}







// match: 0x00EB4520
void Asura_ClientContainerInstance_Projector::DestroyProjector()
{
    Asura_Photon_System::DestroyPhoton(m_pxProjector);
    m_pxProjector = NULL;
    if (m_pxPreRenderFunctor != NULL) {
    } else {
    }
    m_pxPreRenderFunctor = NULL;
}



















// match: 0x00EB4690
void Asura_ClientContainerInstance_Projector::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "Projector");
}










// match: 0x00EB46F0
Asura_ClientContainerInstance_Photon::Asura_ClientContainerInstance_Photon(const Asura_Container_Photon &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_pxPhoton(NULL), m_pxPreRenderFunctor(NULL)
{
}
// match: 0x00EB47F0
Asura_ClientContainerInstance_Photon::~Asura_ClientContainerInstance_Photon()
{
    DestroyPhoton();
}
// match: 0x00EB4860
void Asura_ClientContainerInstance_Photon::SetStrobe(bool bStrobeOn)
{
    Asura_ClientContainerInstance::SetStrobe(bStrobeOn);
    if (m_pxPhoton != NULL) {
        if (GetParam().IsUsingStrobe()) {
            m_pxPhoton->SetAsActive(bStrobeOn);
        }
    }
}



// match: 0x00EB4950
void Asura_ClientContainerInstance_Photon::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    UpdatePhoton(xPosition, xOrientation);
    Asura_ClientContainerInstance::TeleportAndInitialise(xPosition, xOrientation);
}






// match: 0x00EB49C0
void Asura_ClientContainerInstance_Photon::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    UpdatePosition(xPosition, xOrientation);
    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}








// match: 0x00EB4A30
void Asura_ClientContainerInstance_Photon::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    if (IsAttachedToMarker()) {
        UpdatePosition(xPosition, xOrientation);
    }
    Asura_ClientContainerInstance::OnPositionChange(xPosition, xOrientation, bInformParent);
}









// match: 0x00EB4AC0
void Asura_ClientContainerInstance_Photon::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    if (!GetFlag(256u)) {
        CreatePhoton();
    }
    EndInitialisation();
}







// match: 0x00EB4B50
const Asura_Container_Photon_Param &Asura_ClientContainerInstance_Photon::GetParam() const
{
    const Asura_Container_Photon &xPhoton = GetContainer();
    return xPhoton.GetParam();
}




// match: 0x00EB4C30
const Asura_ShadowParameters &Asura_ClientContainerInstance_Photon::GetShadowParam() const
{
    const Asura_Container_Photon &xPhoton = GetContainer();
    return xPhoton.GetShadowParam();
}




// match: 0x00EB4CD0
void Asura_ClientContainerInstance_Photon::UpdatePhoton(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    Asura_Bounding_Box xBB;
    if (m_pxPhoton != NULL) {
        const Asura_Container_Photon_Param &xParam = GetParam();
        m_pxPhoton->SetAsActive(true);
        m_pxPhoton->SetIsDirectional(false);
        m_pxPhoton->SetColours(xParam.m_afRGB[0], xParam.m_afRGB[1], xParam.m_afRGB[2]);
        m_pxPhoton->SetRange(0.0f, xParam.m_fPhotonRange);
        const bool bUseLightVolume = xParam.IsUsingLightVolume();
        m_pxPhoton->SetCustomLightVolumeEnable(bUseLightVolume);
        if (bUseLightVolume) {
            xBB.MinX = xParam.m_xLightVolume.MinX;
            xBB.MaxX = xParam.m_xLightVolume.MaxX;
            xBB.MinY = xParam.m_xLightVolume.MinY;
            xBB.MaxY = xParam.m_xLightVolume.MaxY;
            xBB.MinZ = xParam.m_xLightVolume.MinZ;
            xBB.MaxZ = xParam.m_xLightVolume.MaxZ;
            xBB.Displace(xPosition);
            m_pxPhoton->SetCustomLightVolume(xBB);
            Asura_Quat xTempQuat(xOrientation);
            m_pxPhoton->SetCustomLightVolumeOrient(xTempQuat * xParam.m_xLightVolumeOrient);
        }
        if (xParam.IsUsingLimitingAngles()) {
            m_pxPhoton->SetLimitAnglesEnabled(true);
            m_pxPhoton->SetAngularFalloff(xParam.m_fLimitingAngleInner, xParam.m_fLimitingAngleOuter);
            m_pxPhoton->SetFOV(xParam.m_fLimitingAngleOuter);
        } else {
            m_pxPhoton->SetLimitAnglesEnabled(false);
        }
        const int iProjCubeTexture = Asura_Texture_Management::GetIndexFromHashID(xParam.m_uProjCubeTextureHash);
        m_pxPhoton->SetProjCubeTextureIndex(iProjCubeTexture);
        const int iProjCubeBlurredTexture = Asura_Texture_Management::GetIndexFromHashID(xParam.m_uProjCubeBlurredTextureHash);
        m_pxPhoton->SetProjCubeBlurredTextureIndex(iProjCubeBlurredTexture);
        m_pxPhoton->SetProjCubeLerpDist(xParam.m_fProjCubeLerpDist);
        m_pxPhoton->SetFalloffPower(xParam.m_fFalloffPower);
        if (xParam.m_fFalloffInnerRatio >= 0.99000001f) {
            m_pxPhoton->SetFalloffScale(100.0f);
        } else {
            m_pxPhoton->SetFalloffScale(1.0f / (1.0f - xParam.m_fFalloffInnerRatio));
        }
        m_pxPhoton->SetDistanceFade(true, xParam.m_fDistFadeStart, xParam.m_fDistFadeRange);
        m_pxPhoton->SetShadowParameters(GetShadowParam());
        m_pxPhoton->SetPosition(xPosition);
        m_pxPhoton->SetOrientation(xOrientation);
        if (!GetFlag(4u)) {
            SetStrobe(false);
        }
    }
}




















































































// match: 0x00EB5590
void Asura_ClientContainerInstance_Photon::UpdatePosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    Asura_Bounding_Box xBB;
    if (m_pxPhoton != NULL) {
        const bool bMoved = xPosition.ApproximatelyEquals(m_pxPhoton->GetPosition(), 9.99999997e-07f) == xPosition.ApproximatelyEquals(m_pxPhoton->GetPosition(), 9.99999997e-07f);
        if (bMoved) {
            m_pxPhoton->SetPosition(xPosition);
        }
        const bool bRotated = xOrientation.ApproximatelyEquals(m_pxPhoton->GetOrientation(), 9.99999997e-07f) == xOrientation.ApproximatelyEquals(m_pxPhoton->GetOrientation(), 9.99999997e-07f);
        if (bRotated) {
            m_pxPhoton->SetOrientation(xOrientation);
        }
        const Asura_Container_Photon_Param &xParam = GetParam();
        if (xParam.IsUsingLightVolume()) {
            if (bMoved) {
                xBB.MinX = xParam.m_xLightVolume.MinX;
                xBB.MaxX = xParam.m_xLightVolume.MaxX;
                xBB.MinY = xParam.m_xLightVolume.MinY;
                xBB.MaxY = xParam.m_xLightVolume.MaxY;
                xBB.MinZ = xParam.m_xLightVolume.MinZ;
                xBB.MaxZ = xParam.m_xLightVolume.MaxZ;
                xBB.Displace(xPosition);
                m_pxPhoton->SetCustomLightVolume(xBB);
            }
            if (bRotated) {
                Asura_Quat xTempQuat(xOrientation);
                m_pxPhoton->SetCustomLightVolumeOrient(xTempQuat * xParam.m_xLightVolumeOrient);
            }
        }
    }
}





// match: 0x00EB57A0
void Asura_ClientContainerInstance_Photon::CreatePhoton()
{
    Asura_Photon_System::DestroyPhoton(m_pxPhoton);
    m_pxPhoton = Asura_Photon_System::CreatePhoton();
    if (m_pxPhoton == NULL) {


        ASURA_ASSERT(0, "Failed to create photon");
        return;
    }
    const Asura_Container_Photon_Param &xParam = GetParam();
    if (xParam.IsUsingGraph()) {
        if (m_pxPreRenderFunctor != NULL) {
        } else {
        }
        m_pxPreRenderFunctor = new Asura_ClientContainerInstance_Photon::PreRenderFunctor(*this);
        m_pxPhoton->SetPreRenderFunctor(m_pxPreRenderFunctor);
    }
}






// match: 0x00EB5AD0
void Asura_ClientContainerInstance_Photon::DestroyPhoton()
{
    Asura_Photon_System::DestroyPhoton(m_pxPhoton);
    m_pxPhoton = NULL;
    if (m_pxPreRenderFunctor != NULL) {
    } else {
    }
    m_pxPreRenderFunctor = NULL;
}



















// match: 0x00EB5C40
void Asura_ClientContainerInstance_Photon::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "Photon");
}











// match: 0x00EB5CA0
Asura_ClientContainerInstance_Strobe::Asura_ClientContainerInstance_Strobe(const Asura_Container_Strobe &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent)
{
}
// match: 0x00EB5DC0
Asura_ClientContainerInstance_Strobe::~Asura_ClientContainerInstance_Strobe()
{
    const bool bStateChange = Asura_Container_System::IsDoingStateChange();
    if (bStateChange) {
        const bool bStrobeOn = GetFlag(4u);
        if (!bStrobeOn && m_pxParentCollection != NULL) {
            m_pxParentCollection->SetStrobe(true);
        }
    }
}


















































































// match: 0x00EB6360
void Asura_ClientContainerInstance_Strobe::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "Strobe");
}












// match: 0x00EB63C0
Asura_ClientContainerInstance_GraphColour::Asura_ClientContainerInstance_GraphColour(const Asura_Container_GraphColour &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent)
{
    m_fOffset = Asura_Random::GetFloat();
    m_fGraphStartTime = Asura_Timers::GetLocalScaledTime();
    m_uCacheFrameNumber = 0xFFFFFFFF;
}
// match: 0x00EB64E0
Asura_ClientContainerInstance_GraphColour::~Asura_ClientContainerInstance_GraphColour()
{
}
// match: 0x00EB6540
const Asura_Container_GraphColour_Param &Asura_ClientContainerInstance_GraphColour::GetParam() const
{
    const Asura_Container_GraphColour &xContainer = GetContainer();
    return xContainer.GetParam();
}






// match: 0x00EB6620
bool Asura_ClientContainerInstance_GraphColour::GetGraphColour(Asura_Container_GraphColour_Output &xOutput)
{
    const Asura_Container_GraphColour_Param &xParam = GetParam();
    if (!xParam.IsColourEnabled()) {
        const bool bColourRangeEnabled = xParam.IsRangeEnabled();
        if (!bColourRangeEnabled) {
            if (!xParam.IsFlickerEnabled()) {
                m_uCacheFrameNumber = 0xFFFFFFFF;
                return false;
            }
        }
        if (m_uCacheFrameNumber == Asura_Timers::GetFrameNumber()) {
            xOutput *= m_xCacheOutput;
            return true;
        }
        m_xCacheOutput.Reset();
        const float fDuration = xParam.m_fGraphDuration;
        float fTimer = m_fOffset;
        if (fDuration > 0.0f) {
            const float fBaseTime = Asura_Timers::GetLocalScaledTime() - m_fGraphStartTime;
            if (xParam.IsLooped()) {
                fTimer = Asura_Maths::FloatMod(fBaseTime / fDuration + m_fOffset, 1.0f);
            } else {
                fTimer = Asura_Maths::ClampToRange<float>(fBaseTime / fDuration, 0.0f, 1.0f);
            }
        }
        if (bColourRangeEnabled) {
            Asura_RGBA xRGBA = xParam.m_xColourRangeGraph.GetValueAtTime(fTimer);
            if (xParam.IsColourEnabled()) {
                m_xCacheOutput.m_xColour.m_fR = xRGBA.m_fR;
                m_xCacheOutput.m_xColour.m_fG = xRGBA.m_fG;
                m_xCacheOutput.m_xColour.m_fB = xRGBA.m_fB;
            }
            if (xParam.IsRangeEnabled()) {
                m_xCacheOutput.m_xColour.m_fA = xRGBA.m_fA;
            }
        }
        if (xParam.IsFlickerEnabled()) {
            const float fFlickerAmount = Asura_Timers::GetGameTimeScale() * xParam.m_xFlickerGraph.GetValueAtTime(fTimer);
            const float fMin = Asura_Maths::ClampToRange<float>(1.0f - fFlickerAmount, 0.0f, 1.0f);
            m_xCacheOutput.m_fIntensity = Asura_Random::GetFloat(fMin, 1.0f);
        }
        m_uCacheFrameNumber = Asura_Timers::GetFrameNumber();
        xOutput *= m_xCacheOutput;
    }
    return true;
}































































































































// match: 0x00EB7270
void Asura_ClientContainerInstance_GraphColour::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "GraphColour");
}











// match: 0x00EB72D0
Asura_ClientContainerInstance_Health::Asura_ClientContainerInstance_Health(const Asura_Container_Health &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent)
{
    m_fHealth = xContainer.GetInitialHealth();
}



// match: 0x00EB74F0
void Asura_ClientContainerInstance_Health::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    xData.m_uNumHealthInstances += 1;
    EndInitialisation();
}





// match: 0x00EB7570
void Asura_ClientContainerInstance_Health::SetHealth(float fHealth)
{
    const Asura_Container_Health &xContainer = GetContainer();
    m_fHealth = Asura_Maths::ClampToRange<float>(fHealth, 0.0f, xContainer.GetMaxHealth());
}





// match: 0x00EB76D0
float Asura_ClientContainerInstance_Health::GetHealthPercent() const
{
    const Asura_Container_Health &xContainer = GetContainer();
    const float fMax = xContainer.GetMaxHealth();
    if (fMax > 0.0f && m_fHealth != fMax) {
        const float fPercent = 100.0f * m_fHealth / fMax;
        return Asura_Maths::ClampToRange<float>(fPercent, 0.0f, 100.0f);
    }
    return 100.0f;
}










// match: 0x00EB7810
float Asura_ClientContainerInstance_Health::GetInitialHealth() const
{
    const Asura_Container_Health &xContainer = GetContainer();
    return xContainer.GetInitialHealth();
}





// match: 0x00EB7870
float Asura_ClientContainerInstance_Health::GetMaxHealth() const
{
    const Asura_Container_Health &xContainer = GetContainer();
    return xContainer.GetMaxHealth();
}






// match: 0x00EB78D0
bool Asura_ClientContainerInstance_Health::HasDamageOverrideChanged(float fOldHealthPercent, float fNewHealthPercent) const
{
    if (m_pxParentCollection == NULL) {
        return false;
    }
    return m_pxParentCollection->HasDamageOverrideChanged(fOldHealthPercent, fNewHealthPercent);
}




// match: 0x00EB7950
void Asura_ClientContainerInstance_Health::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "Health");
}









// match: 0x00EB79B0
Asura_ClientContainerInstance_Physics::Asura_ClientContainerInstance_Physics(const Asura_Container_Physics &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent)
{
}





// match: 0x00EB7AF0
void Asura_ClientContainerInstance_Physics::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "Physics");
}









// match: 0x00EB7B50
Asura_ClientContainerInstance_Blueprint::Asura_ClientContainerInstance_Blueprint(const Asura_Container_Blueprint &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent)
{
}
// match: 0x00EB7C90
unsigned int Asura_ClientContainerInstance_Blueprint::GetBlueprintTypeHash() const
{
    const Asura_Container_Blueprint &xBPContainer = GetContainer();
    return xBPContainer.GetBlueprintTypeHash();
}

// match: 0x00EB7D00
unsigned int Asura_ClientContainerInstance_Blueprint::GetBlueprintHash() const
{
    const Asura_Container_Blueprint &xBPContainer = GetContainer();
    return xBPContainer.GetBlueprintHash();
}






// match: 0x00EB7DA0
void Asura_ClientContainerInstance_Blueprint::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "Blueprint");
}











// match: 0x00EB7E00
Asura_ClientContainerInstance_RadialForce::Asura_ClientContainerInstance_RadialForce(const Asura_Container_RadialForce &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent)
{
    if (Asura_Container_System::IsDoingCreateOrActivate()) {
        if (xContainer.IsTransitionOnly()) {
            DisableInstance();
        }
    }
}


// match: 0x00EB7FC0
void Asura_ClientContainerInstance_RadialForce::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    if (!GetFlag(256u)) {
        if (Asura_Network::IsServer()) {
            const Asura_Container_RadialForce &xContainer = GetContainer();
            const float fDuration = xContainer.GetInitialDelay();
            RegisterEvent_OnTimerExpired(fDuration, 0x8A547FE);
        }
    }
    EndInitialisation();
}

























































































































// match: 0x00EB8610
Asura_ClientContainerInstance_LinearForce::Asura_ClientContainerInstance_LinearForce(const Asura_Container_LinearForce &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_bVolumesNeedUpdate(true)
{
    if (Asura_Container_System::IsDoingCreateOrActivate()) {
        if (xContainer.IsTransitionOnly()) {
            DisableInstance();
        }
    }
}


// match: 0x00EB8800
void Asura_ClientContainerInstance_LinearForce::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    if (!GetFlag(256u)) {
        if (Asura_Network::IsServer()) {
            const Asura_Container_LinearForce &xContainer = GetContainer();
            const float fDuration = xContainer.GetInitialDelay();
            RegisterEvent_OnTimerExpired(fDuration, 0x666307F6);
        }
    }
    EndInitialisation();
}




// match: 0x00EB8950
void Asura_ClientContainerInstance_LinearForce::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (HasPositionChanged(xPosition, xOrientation)) {
        m_bVolumesNeedUpdate = true;
    }
    Asura_ClientContainerInstance::TeleportAndInitialise(xPosition, xOrientation);
}





// match: 0x00EB89D0
void Asura_ClientContainerInstance_LinearForce::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (HasPositionChanged(xPosition, xOrientation)) {
        m_bVolumesNeedUpdate = true;
    }
    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}






// match: 0x00EB8A50
void Asura_ClientContainerInstance_LinearForce::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    if (HasPositionChanged(xPosition, xOrientation)) {
        m_bVolumesNeedUpdate = true;
    }
    Asura_ClientContainerInstance::OnPositionChange(xPosition, xOrientation, bInformParent);
}



















































































































































































































// match: 0x00EB9930
void Asura_ClientContainerInstance_LinearForce::ApplyLinearImpulseToContainer(ApplyForceMsg_ImpulseData &xImpulse, Asura_Vector_3 &xDirection, Asura_ServerEntity_Container *pxContainer, Asura_Physics_RigidBodyInstance *pxBody)
{
    Asura_Vector_3 xDirectionToCOM = Asura_Vector_3(pxBody->GetCentreOfMass()) - m_xCachedPosition;
    float fDistance = xDirectionToCOM.Magnitude();
    Asura_Vector_3 xPoition = Asura_Vector_3(pxBody->GetCentreOfMass()) - xDirection * fDistance;
    pxContainer->OnApplyLinearImpulseFromMsg(xPoition, Asura_Vector_3(0.0f, 0.0f, 0.0f), Asura_Vector_3(0.0f, 0.0f, 0.0f), xImpulse, 999u, pxBody->GetHandle());
}
// match: 0x00EB9B20
void Asura_ClientContainerInstance_LinearForce::ApplyLinearImpulseToObject(ApplyForceMsg_ImpulseData &xImpulse, Asura_Vector_3 &xDirection, Asura_ServerEntity_PhysicalObject *pxPhysObject, Asura_Physics_RigidBodyInstance *pxBody)
{
    Asura_Vector_3 xDirectionToCOM = Asura_Vector_3(pxBody->GetCentreOfMass()) - m_xCachedPosition;
    float fDistance = xDirectionToCOM.Magnitude();
    Asura_Vector_3 xPoition = Asura_Vector_3(pxBody->GetCentreOfMass()) - xDirection * fDistance;
    pxPhysObject->OnApplyLinearImpulseFromMsg(xPoition, Asura_Vector_3(0.0f, 0.0f, 0.0f), xImpulse, 999u);
}









// match: 0x00EB9CA0
Asura_ClientContainerInstance_BaseConstraint::Asura_ClientContainerInstance_BaseConstraint(const Asura_Container_BaseConstraint &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_iConstraintHandle(-1)
{
    m_fHealthOnCreation = xContainer.GetParam().GetHealth();
}
// match: 0x00EB9E90
Asura_ClientContainerInstance_BaseConstraint::~Asura_ClientContainerInstance_BaseConstraint()
{
    DestroyConstraint();
}


// match: 0x00EB9F00
bool Asura_ClientContainerInstance_BaseConstraint::DestroyConstraint()
{
    if (m_iConstraintHandle != -1) {
        if (Asura_Physics_Constraint_System::Erase(m_iConstraintHandle)) {
            m_iConstraintHandle = -1;
            return true;
        }
    }
    return false;
}





// match: 0x00EB9F80
void Asura_ClientContainerInstance_BaseConstraint::SetHealth(float fHealth)
{
    m_fHealthOnCreation = fHealth;
}






// match: 0x00EB9FD0
float Asura_ClientContainerInstance_BaseConstraint::GetHealth() const
{
    const Asura_Physics_Constraint *pxConstraint = FindBaseConstraint();
    if (pxConstraint != NULL) {
        if (pxConstraint->IsDestroyed()) {
        } else {
        }
        return pxConstraint->GetHealth();
    }
    return -1.0f;
}



// match: 0x00EBA110
int Asura_ClientContainerInstance_BaseConstraint::GetPhysicsHandle(unsigned int uMeshGroupHash, unsigned int uIndex) const
{
    Asura_Container_ClientFunctor_FindPhysicsHandle xFunctor(uMeshGroupHash);
    m_xInterface.TraverseMeshes(xFunctor);
    return xFunctor.GetHandle(uIndex);
}





// match: 0x00EBA410
void Asura_ClientContainerInstance_BaseConstraint::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    EndInitialisation();
}







// match: 0x00EBA480
void Asura_ClientContainerInstance_BaseConstraint::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    Asura_ClientContainerInstance::TeleportAndInitialise(xPosition, xOrientation);
    if (Asura_Network::IsServer()) {
        RegisterEvent_OnTimerExpired(0.0f, 0x7D70446D);
    }
}







// match: 0x00EBA510
void Asura_ClientContainerInstance_BaseConstraint::OnTimerExpired(const unsigned int uContextHash)
{
    if (uContextHash != 0x7D70446D) {
    } else {
        InitialiseConstraint(m_xCachedPosition, m_xCachedOrientation);
        return;
    }
    Asura_ClientContainerInstance::OnTimerExpired(uContextHash);
}










































// match: 0x00EBA6B0
Asura_ClientContainerInstance_TwoBodyConstraint::Asura_ClientContainerInstance_TwoBodyConstraint(const Asura_Container_TwoBodyConstraint &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance_BaseConstraint(xContainer, xInterface, pxParent)
{
    CreateConstraint();
}



// match: 0x00EBA850
void Asura_ClientContainerInstance_TwoBodyConstraint::CreateConstraint()
{
    if (!Asura_Network::IsServer()) {
        return;
    }
    DestroyConstraint();


    ASURA_ASSERT(m_iConstraintHandle == ASURA_INVALID_HANDLE, "Failed to destroy existing constraint");
    if (m_iConstraintHandle == -1) {
        m_iConstraintHandle = Asura_Physics_Constraint_System::Insert(Asura_Physics_Constraint_TwoBody());
    }
}




// match: 0x00EBA960
Asura_Physics_Constraint_TwoBody *Asura_ClientContainerInstance_TwoBodyConstraint::FindConstraint() const
{
    return Asura_Physics_Constraint_System::FindTwoBodyConstraint(m_iConstraintHandle);
}




// match: 0x00EBA9C0
void Asura_ClientContainerInstance_TwoBodyConstraint::InitialiseConstraint(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    Asura_Physics_Constraint_TwoBody *pxConstraint = FindConstraint();
    if (pxConstraint != NULL) {
        const Asura_Container_TwoBodyConstraint &xContainer = GetContainer();
        const int iHandleA = GetPhysicsHandle(xContainer.GetMeshGroupAHash(), 0u);
        const int iHandleB = GetPhysicsHandle(xContainer.GetMeshGroupBHash(), 1u);
        if (iHandleA != -1 && iHandleB != -1) {
        } else {
        }
        const bool bValid = false;
        if (!pxConstraint->IsValid()) {
            if (bValid) {
                if (bValid) {
                    if (!GetFlag(0x10000)) {
                        SetFlag(0x10000);









                        ASURA_ASSERTF(iHandleA != iHandleB, "Same physics handle (%d) for 2-body constraint (container 0x%08x)!", iHandleA, xContainer.GetHash());
                        Asura_AVector3 xAlignedPosition(xPosition);
                        Asura_AMatrix3x3 xAlignedOri(xOrientation);
                        pxConstraint->Initialise(xAlignedPosition, xAlignedOri, iHandleA, iHandleB);
                        CopyDataFromServerInstance(pxConstraint);
                        xContainer.GetParam().CopyToConstraint(pxConstraint, m_fHealthOnCreation);
                    } else {
                        pxConstraint->SetHandleA(iHandleA);
                        pxConstraint->SetHandleB(iHandleB);
                    }
                    pxConstraint->WakeUp();
                }
            }
        }
    }
}





















































// match: 0x00EBB070
Asura_ClientContainerInstance_OneBodyConstraint::Asura_ClientContainerInstance_OneBodyConstraint(const Asura_Container_OneBodyConstraint &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance_BaseConstraint(xContainer, xInterface, pxParent)
{
    CreateConstraint();
}



// match: 0x00EBB210
void Asura_ClientContainerInstance_OneBodyConstraint::CreateConstraint()
{
    if (!Asura_Network::IsServer()) {
        return;
    }
    DestroyConstraint();


    ASURA_ASSERT(m_iConstraintHandle == ASURA_INVALID_HANDLE, "Failed to destroy existing constraint");
    if (m_iConstraintHandle == -1) {
        m_iConstraintHandle = Asura_Physics_Constraint_System::Insert(Asura_Physics_Constraint_OneBody());
    }
}




// match: 0x00EBB320
Asura_Physics_Constraint_OneBody *Asura_ClientContainerInstance_OneBodyConstraint::FindConstraint() const
{
    return Asura_Physics_Constraint_System::FindOneBodyConstraint(m_iConstraintHandle);
}




// match: 0x00EBB380
void Asura_ClientContainerInstance_OneBodyConstraint::InitialiseConstraint(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    Asura_Physics_Constraint_OneBody *pxConstraint = FindConstraint();
    if (pxConstraint != NULL) {
        const Asura_Container_OneBodyConstraint &xContainer = GetContainer();
        const int iHandleA = GetPhysicsHandle(xContainer.GetMeshGroupHash(), 0u);
        const bool bValid = iHandleA != -1;
        if (!pxConstraint->IsValid()) {
            if (bValid) {
                if (bValid) {
                    if (!GetFlag(0x10000)) {
                        SetFlag(0x10000);
                        Asura_AVector3 xAlignedPosition(xPosition);
                        Asura_AMatrix3x3 xAlignedOri(xOrientation);
                        pxConstraint->Initialise(xAlignedPosition, xAlignedOri, iHandleA);
                        xContainer.GetParam().CopyToConstraint(pxConstraint, m_fHealthOnCreation);
                    } else {
                        pxConstraint->SetHandle(iHandleA);
                    }
                    pxConstraint->WakeUp();
                }
            }
        }
    }
}
























// match: 0x00EBB5E0
Asura_ClientContainerInstance_WaypointBlocker::Asura_ClientContainerInstance_WaypointBlocker(const Asura_Container_WaypointBlocker &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_bVolumesNeedUpdate(true)
{
}

// match: 0x00EBB750
void Asura_ClientContainerInstance_WaypointBlocker::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    EndInitialisation();
}




// match: 0x00EBB7C0
void Asura_ClientContainerInstance_WaypointBlocker::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (!m_bVolumesNeedUpdate) {
        if (HasPositionChanged(xPosition, xOrientation)) {
            m_bVolumesNeedUpdate = true;
        }
    }
    Asura_ClientContainerInstance::TeleportAndInitialise(xPosition, xOrientation);
}



// match: 0x00EBB850
void Asura_ClientContainerInstance_WaypointBlocker::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (!m_bVolumesNeedUpdate) {
        if (HasPositionChanged(xPosition, xOrientation)) {
            m_bVolumesNeedUpdate = true;
        }
    }
    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}




// match: 0x00EBB8E0
void Asura_ClientContainerInstance_WaypointBlocker::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    if (!m_bVolumesNeedUpdate) {
        if (HasPositionChanged(xPosition, xOrientation)) {
            m_bVolumesNeedUpdate = true;
        }
    }
    Asura_ClientContainerInstance::OnPositionChange(xPosition, xOrientation, bInformParent);
}



// match: 0x00EBB980
void Asura_ClientContainerInstance_WaypointBlocker::UpdateVolumePosition()
{
    if (!m_bVolumesNeedUpdate) {
        return;
    }
    const Asura_Container_WaypointBlocker &xContainer = GetContainer();
    m_xAbsoluteVolumeGroup.Clear();
    m_xAbsoluteVolumeGroup.Copy(&xContainer.GetVolumeGroup());
    m_xAbsoluteVolumeGroup.RotateVolumesAbout(Asura_Maths::ZeroVector3, m_xCachedOrientation);
    m_xAbsoluteVolumeGroup.DisplaceVolumes(m_xCachedPosition);
    m_bVolumesNeedUpdate = false;
}





// match: 0x00EBBAD0
const Asura_VolumeGroup &Asura_ClientContainerInstance_WaypointBlocker::GetWorldSpaceVolumeGroup()
{
    UpdateVolumePosition();
    return m_xAbsoluteVolumeGroup;
}



































// match: 0x00EBBBF0
Asura_ContainerInterface_ClientInstance::Asura_ContainerInterface_ClientInstance()
    : m_pxRootInstance(NULL), m_pxEventContext(NULL), m_pxClientEntity(NULL), m_xHandleEventInstances(NULL), m_xMeshInstances(NULL), m_bExternallyControlled(false), m_bIsToolsEntity(false)
{
    m_xHandle = Asura_Container_System::RegisterClientInstanceInterface(*this);
}



// match: 0x00EBBD70
Asura_ContainerInterface_ClientInstance::~Asura_ContainerInterface_ClientInstance()
{
    // unrec +0x0029: push ecx
    // unrec +0x002A: mov ecx, esp
    // unrec +0x002C: push eax
    // unrec +0x002D: call 0xb17734
    // unrec +0x0032: call 0xaed605
}


// match: 0x00EBBDF0
bool Asura_ContainerInterface_ClientInstance::RegisterForHandleEvents(Asura_ClientContainerInstance_Collection &xCollection, const bool bIncludeParent, const bool bIncludeChildren)
{
    const unsigned int uUniqueID = xCollection.GetUniqueID();
    Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance_Collection> > xFoundIterator(m_xHandleEventInstances.FindIterator(uUniqueID));
    if (bIncludeParent) {
        Asura_ClientContainerInstance_Collection *pxParentCollection = xCollection.GetParentCollection();
        if (pxParentCollection != NULL) {
            RegisterForHandleEvents(*pxParentCollection, true, false);
        }
    }
    if (bIncludeChildren) {
        if (xCollection.GetContainer().ShouldRegisterChildEvents()) {
            Asura_Collection_Vector<Asura_ClientContainerInstance *> &xChildren = xCollection.GetChildCollection();
            Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = xChildren.BeginIteration();
            for (; xIterator.IsIterating(); xIterator.Next()) {
                xIterator.GetData();
                Asura_ClientContainerInstance *pxChild = xIterator.GetData();
                if (pxChild != NULL) {
                    if (pxChild->HasOnParentStateChangeEvent()) {
                        Asura_ClientContainerInstance_Attachment *pxChildAttachment = Asura_Container_Cast<Asura_ClientContainerInstance_Attachment>(pxChild);
                        if (pxChildAttachment != NULL) {
                            pxChild = pxChildAttachment->GetChild();
                        }
                        Asura_ClientContainerInstance_Collection *pxChildCollection = Asura_Container_Cast<Asura_ClientContainerInstance_Collection>(pxChild);
                        if (pxChildCollection != NULL) {
                            RegisterForHandleEvents(*pxChildCollection, false, false);
                        }
                    }
                }
            }
        }
    }
    if (xCollection.HasEvents()) {
        Asura_Container_System::RegisterClientEntityForHandleEvents(xCollection.GetOwnerGuid());
        if (xFoundIterator.IsValid()) {
            const Asura_ClientContainerInstance_Collection &xFoundCollection = xFoundIterator.GetData().operator Asura_ClientContainerInstance_Collection const &();
            return &xFoundCollection == &xCollection;
        } else {
            return m_xHandleEventInstances.Insert(uUniqueID, Asura_ReferenceWrapper<Asura_ClientContainerInstance_Collection>(xCollection));
        }
    }
    return false;
}































// match: 0x00EBC250
bool Asura_ContainerInterface_ClientInstance::UnregisterForHandleEvents(const Asura_ClientContainerInstance_Collection &xCollection)
{
    const unsigned int uUniqueID = xCollection.GetUniqueID();
    return m_xHandleEventInstances.Erase(uUniqueID);
}










































// match: 0x00EBC4C0
bool Asura_ContainerInterface_ClientInstance::UnregisterMesh(const Asura_ClientContainerInstance &xMesh)
{
    const unsigned int uUniqueID = xMesh.GetUniqueID();
    return m_xMeshInstances.Erase(uUniqueID);
}



// match: 0x00EBC530
Asura_ClientContainerInstance *Asura_ContainerInterface_ClientInstance::FindFromUniqueID(const unsigned int uUniqueID)
{
    if (m_pxRootInstance == NULL) {
        return NULL;
    }
    return m_pxRootInstance->FindFromUniqueID(uUniqueID);
}




// match: 0x00EBC5A0
const Asura_ClientContainerInstance *Asura_ContainerInterface_ClientInstance::FindFromUniqueID(const unsigned int uUniqueID) const
{
    if (m_pxRootInstance == NULL) {
        return NULL;
    }
    return m_pxRootInstance->FindFromUniqueID(uUniqueID);
}








// match: 0x00EBC610
void Asura_ContainerInterface_ClientInstance::HandleEvents(Asura_EventContextCollection &xContexts)
{
    Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance_Collection> > xIterator = m_xHandleEventInstances.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        Asura_ClientContainerInstance_Collection &xCollection = xIterator.GetData().operator Asura_ClientContainerInstance_Collection &();
        xCollection.HandleEvents(xContexts);
    }
    m_xHandleEventInstances.Clear();
}








// match: 0x00EBC720
void Asura_ContainerInterface_ClientInstance::InitialiseEventContext()
{
    if (m_pxEventContext != NULL) {
        if (m_pxEventContext->IsEmpty() && m_pxClientEntity != NULL) {
            m_pxClientEntity->InitialiseEventContext();
        }
    }
}





// match: 0x00EBC7A0
void Asura_ContainerInterface_ClientInstance::SetTexturePriority()
{
    Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance> > xIterator = m_xMeshInstances.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        Asura_ClientContainerInstance &xMesh = xIterator.GetData().operator Asura_ClientContainerInstance &();
        xMesh.SetTexturePriority();
    }
}




// match: 0x00EBC8B0
bool Asura_ContainerInterface_ClientInstance::LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput)
{
    bool bHit = false;
    Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance> > xIterator = m_xMeshInstances.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        Asura_ClientContainerInstance &xMesh = xIterator.GetData().operator Asura_ClientContainerInstance &();
        if (xMesh.LOSTest(pxInput, pxOutput)) {
            bHit = true;
        }
    }
    return bHit;
}



























// match: 0x00EBC9E0
void Asura_ContainerInterface_ClientInstance::TraverseMeshes(Asura_Container_ClientFunctor &xFunctor) const
{
    Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance> > xIterator = m_xMeshInstances.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        const Asura_ClientContainerInstance &xMesh = xIterator.GetData().operator Asura_ClientContainerInstance const &();
        xFunctor.Process(&xMesh);
    }
}
// match: 0x00EBCAF0
void Asura_ContainerInterface_ClientInstance::TraverseMeshes(Asura_Container_ClientFunctor_NonConst &xFunctor)
{
    Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance> > xIterator = m_xMeshInstances.BeginIteration();
    for (; xIterator.IsIterating(); xIterator.Next()) {
        Asura_ClientContainerInstance &xMesh = xIterator.GetData().operator Asura_ClientContainerInstance &();
        xFunctor.Process(&xMesh);
    }
}




// match: 0x00EBCC00
Asura_ClientContainerInstance *Asura_ContainerInterface_ClientInstance::FindFromRigidBodyHandle(int iHandle)
{
    if (iHandle != -1) {
        Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance> > xIterator = m_xMeshInstances.BeginIteration();
        for (; xIterator.IsIterating(); xIterator.Next()) {
            Asura_ClientContainerInstance &xMesh = xIterator.GetData().operator Asura_ClientContainerInstance &();
            if (xMesh.FindFromRigidBodyHandle(iHandle)) {
                return &xMesh;
            }
        }
    }
    return NULL;
}








// match: 0x00EBCD30
unsigned int Asura_ContainerInterface_ClientInstance::GetEntityGuid() const
{
    if (m_pxClientEntity != NULL) {
        // unrec +0x003E: mov ecx, dword ptr [eax + 4]
        // unrec +0x0041: mov edx, dword ptr [ecx + 4]
        // unrec +0x004A: lea ecx, [eax + edx + 4]
        // unrec +0x004E: call 0xb249d4
        // unrec +0x0053: mov dword ptr [ebp - 0xd4], eax
    } else {
    }
    return 999u;
}



































// match: 0x00EBD050
void Asura_ContainerInterface_ClientInstance::SetExternallyControlled(const bool bSet)
{
    if (m_bExternallyControlled != bSet) {
        Asura_Container_ClientFunctor_SetExternallyControlled xFunctor(bSet);
        TraverseMeshes(xFunctor);
        m_bExternallyControlled = bSet;
    }
}
