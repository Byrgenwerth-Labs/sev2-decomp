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
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_Ragdoll.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_AnimationAttachment.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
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
#include "Sound/Asura_Sound_Event.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "SpecialFX/Asura_LightShaft_System.h"
#include "SpecialFX/PFX/Asura_PFX_Effect.h"
#include "SpecialFX/PFX/Asura_PFX_System.h"

























































#define ASURA_CONTAINER_INSTANCE_FLAG_SHARED_PHYSICS 0x10u // guess: only the name is known (an assert string)
static float dbg_fRadiusThresholdForNoCollisionOnClientMachines = 1.0f;
static const float g_fDebugIndent_Instance = 40.0f;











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






// match: 0x00E9BBE0
void Asura_ContainerInstance::DebugRender_DefaultBase(Asura_Vector_2 &xTextPosition, const char *szElementName, bool bOff) const
{

    if (Asura_Container_System::GetDebugRenderInstanceStates() && szElementName != NULL) {

        const unsigned int uTraversalFlags = m_xTraversalFlags.GetFlags();
        const unsigned int uTraversalClassificationBits = m_xTraversalFlags.GetClassificationBits();
        const unsigned int uTextColour = bOff ? 0xFFFF0000 : 0xFFFFFFFF;


        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uTextColour, "+ %08X - %s (Trv: %08X/%08X)", m_uUniqueID, szElementName, uTraversalFlags, uTraversalClassificationBits);

        xTextPosition[1] += 14.0f;
    }

}












// match: 0x00E9BDF0
void Asura_Container_ClientFunctor_SetExternallyControlled::Process(Asura_ClientContainerInstance *pxEntry)
{
    if (pxEntry != NULL && pxEntry->GetClassification() == Asura_Container_Mesh::s_uClassification) {

        Asura_ClientContainerInstance_Mesh &xMeshInstance = static_cast<Asura_ClientContainerInstance_Mesh &>(*pxEntry);

        xMeshInstance.SetExternallyControlled(m_bExternallyControlled);
    }
}












// match: 0x00E9BE70
Asura_ContainerIdentifier_ClientInstance::Asura_ContainerIdentifier_ClientInstance(const Asura_ClientContainerInstance &xInstance, const unsigned int uContextHash)
    : m_xHandle(xInstance.GetInterface().GetHandle())
    , m_uUniqueID(xInstance.GetUniqueID())
    , m_uContextHash(uContextHash)
{
    ASURA_ASSERT(m_xHandle.IsValid(), "Creating an identifier with an invalid interface-handle.");
    ASURA_ASSERT((m_uUniqueID != uASURA_CONTAINER_UNIQUE_ID_INVALID), "Creating an identifier with an invalid unique-ID.");
}


// match: 0x00E9C050
Asura_ContainerIdentifier_ClientInstance::Asura_ContainerIdentifier_ClientInstance(const Asura_Container_Handle &xHandle, const unsigned int uUniqueID, const unsigned int uContextHash)
    : m_xHandle(xHandle)
    , m_uUniqueID(uUniqueID)
    , m_uContextHash(uContextHash)
{
    ASURA_ASSERT(m_xHandle.IsValid(), "Creating an identifier with an invalid interface-handle.");
    ASURA_ASSERT((m_uUniqueID != uASURA_CONTAINER_UNIQUE_ID_INVALID), "Creating an identifier with an invalid unique-ID.");
}
// match: 0x00E9C190
Asura_ContainerIdentifier_ClientInstance::Asura_ContainerIdentifier_ClientInstance(const Asura_ContainerIdentifier_ClientInstance &xOther)
    : m_xHandle(xOther.m_xHandle)
    , m_uUniqueID(xOther.m_uUniqueID)
    , m_uContextHash(xOther.m_uContextHash)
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
    } else {
        Asura_ClientContainerInstance *pxInstance = pxInterface->FindFromUniqueID(m_uUniqueID);
        return pxInstance;
    }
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

// match: 0x00E9CFC0
unsigned int Asura_ClientContainerInstance::GetClassificationSkipAttachment() const
{
    unsigned int uClass = GetClassification();

    if (uClass == Asura_Container_Attachment::s_uClassification) {

        const Asura_Container_Attachment &xAttachment = static_cast<const Asura_Container_Attachment &>(m_xContainer);
        uClass = xAttachment.GetChildClassification();
    }

    return uClass;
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

    return !xNewPos.ApproximatelyEquals(m_xCachedPosition, 0.000001f) || !xNewOri.ApproximatelyEquals(m_xCachedOrientation, 0.000001f);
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
    } else {
        Asura_ContainerIdentifier_ClientInstance xIdentifier(*this, uContextHash);
        return Asura_Container_System::RegisterTimer(fDuration, xIdentifier);
    }
}









// match: 0x00E9DCC0
bool Asura_ClientContainerInstance::RegisterEvent_OnTick()
{
    if (CanIgnoreEventRegistration()) {
        return false;
    } else {
        Asura_ContainerIdentifier_ClientInstance xIdentifier(*this, 0u);
        return Asura_Container_System::RegisterTick(xIdentifier);
    }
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
    } else {
        Asura_ContainerIdentifier_ClientInstance xIdentifier(*this, 0u);
        return Asura_Container_System::RegisterExternalMovement(xIdentifier);
    }
}








// match: 0x00E9DFA0
bool Asura_ClientContainerInstance::UnregisterEvent_OnExternalMovement()
{
    Asura_ContainerIdentifier_ClientInstance xIdentifier(*this, 0u);

    return Asura_Container_System::UnregisterExternalMovement(xIdentifier);
}





// match: 0x00E9E050
bool Asura_ClientContainerInstance::CanRender() const
{
    Asura_Bounding_Box xAABB;
    if (GetRenderAABB(xAABB)) {
        if (Asura_Camera::IsAABBInFrustum(xAABB)) {
            const unsigned int uFrameNumber = Asura_Timers::GetFrameNumber();
            m_uLastFrameRendered = uFrameNumber;
            if (m_pxParentCollection != NULL) {
                m_pxParentCollection->m_uLastFrameRendered = uFrameNumber;
            }
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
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





// match: 0x00E9E260
bool Asura_ClientContainerInstance::ValidateBoundingBox(const Asura_Bounding_Box &xBB) const
{
    if (xBB.MaxX >= xBB.MinX && xBB.MaxY >= xBB.MinY && xBB.MaxZ >= xBB.MinZ) {
        if (xBB.MinX == 0.0f && xBB.MaxX == 0.0f && xBB.MinY == 0.0f && xBB.MaxY == 0.0f && xBB.MinZ == 0.0f && xBB.MaxZ == 0.0f) {







            ASURA_ASSERT(false, "Bounding-box is set to zero position and size - something's wrong.");
            return true;
        } else {
            return true;
        }
    } else {




        ASURA_ASSERTF(false, "Bounding-box is invalid (%.3f, %.3f, %.3f, %.3f, %.3f, %.3f) - something's wrong.", xBB.MinX, xBB.MaxX, xBB.MinY, xBB.MaxY, xBB.MinZ, xBB.MaxZ);
        return true;
    }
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
    return m_pxParentCollection ? m_pxParentCollection->GetFlag(0x10000) : false;
}




// match: 0x00E9E650
Asura_ClientContainerInstance *Asura_ClientContainerInstance::GetParent()
{

    if (m_pxParentCollection != NULL) {



        const unsigned int uChildNum = Asura_Container_UID_Helper::GetChildNumberFromUniqueID(GetUniqueID());
        Asura_ClientContainerInstance *pxChild = m_pxParentCollection->GetChild(uChildNum);
        if (pxChild != NULL && pxChild != this && pxChild->GetClassification() == 4u) {

            ASURA_ASSERT(pxChild->GetUniqueID() == GetUniqueID(), "Wrong attachment child container.");
            return pxChild;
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





// match: 0x00E9EC70
const Asura_ClientContainerInstance_Collection *Asura_ClientContainerInstance::FindFromUniqueID_CollectionOrParent(unsigned int uUniqueID) const
{
    const unsigned int uChildNum = Asura_Container_UID_Helper::GetChildNumberFromUniqueID(uUniqueID);
    if (uChildNum == 0xFFFFFFFF) {


        return FindFromUniqueID_Collection(uUniqueID);
    }


    const unsigned int uParentUniqueID = Asura_Container_UID_Helper::GetParentUniqueID(uUniqueID);
    const Asura_ClientContainerInstance_Collection *pxParent = FindFromUniqueID_Collection(uParentUniqueID);
    if (pxParent != NULL) {



        const Asura_ClientContainerInstance *const pxChild = pxParent->GetChild(uChildNum);
        if (pxChild != NULL && pxChild->GetClassification() == Asura_Container_Collection::s_uClassification) {


            return static_cast<const Asura_ClientContainerInstance_Collection *>(pxChild);
        }
    }


    return pxParent;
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



// match: 0x00E9EEE0
Asura_ClientContainerInstance *Asura_ClientContainerInstance::FindFromHash(const unsigned int uHash)
{
    const unsigned int uContainerHash = m_xContainer.GetHash();

    return (uContainerHash == uHash) ? this : NULL;
}


// match: 0x00E9F000
Asura_Container_ClientFunctor_SetIgnorePhysics::Asura_Container_ClientFunctor_SetIgnorePhysics(bool bIgnore)
    : m_bIgnore(bIgnore)
{ }
// match: 0x00E9F140
void Asura_Container_ClientFunctor_SetIgnorePhysics::Process(Asura_ClientContainerInstance *pxEntry)
{
    if (pxEntry->GetClassification() == Asura_Container_Mesh::s_uClassification) {

        ProcessMesh(static_cast<Asura_ClientContainerInstance_Mesh *>(pxEntry));
    }
}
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
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_pxAnimation(NULL), m_pxPhysicsObject(NULL), m_bAABBValid(false), m_uAnimationControllerHash(0u), m_fInitialAnimTimer(0.0f), m_fCreatedLocalTime(Asura_Timers::GetLocalScaledTime()), m_ePhysicsTypeBeforeExternalControl(NUM_ASURA_PHYSICS_OBJECT_TYPES)
{
}
// match: 0x00E9F5E0
Asura_ClientContainerInstance_Mesh::~Asura_ClientContainerInstance_Mesh()
{
    if (Asura_Container_System::IsDoingStateChange()) {


        if (m_pxParentCollection != NULL && m_pxAnimation != NULL) {

            const Asura_Container_Mesh &xContainerMesh = GetContainer();
            const unsigned int uMeshGroupHash = xContainerMesh.GetMeshGroupHash();


            if (uMeshGroupHash != 0) {

                const unsigned int uAnimID = xContainerMesh.GetAnimHash();

                const Asura_AnimationController_Animation *pxAnimController = m_pxAnimation->GetControllerAnimationFromHash(GetAnimationControllerHash());
                const float fTimer = pxAnimController ? pxAnimController->GetParametricTimer() : 0.0f;
                const int iAnimFlags = xContainerMesh.GetAnimFlags();
                m_pxParentCollection->StoreAnimTimer(uAnimID, uMeshGroupHash, fTimer, iAnimFlags);
            }
        }
    }


    delete m_pxAnimation;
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





// match: 0x00E9FAD0
void Asura_ClientContainerInstance_Mesh::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    Asura_Vector_3 xNewPos;
    Asura_Matrix_3x3 xNewOri;
    if (m_pxPhysicsObject == NULL) {
        xNewPos = xPosition;
        xNewOri = xOrientation;
    } else if (GetFlag(0x10000)) {
        xNewPos = m_pxPhysicsObject->GetPosition();
        xNewOri = m_pxPhysicsObject->GetOrientation();
        ResetFlag(0x10000);
    } else {
        xNewPos = xPosition;
        xNewOri = xOrientation;
        MovePhysics(xPosition, xOrientation);
    }
    if (m_pxAnimation != NULL) {
        m_pxAnimation->SetPositionAndOrientation(xNewPos, xNewOri);
    }
    Asura_ClientContainerInstance::TeleportAndInitialise(xNewPos, xNewOri);
    const Asura_Container_Mesh &xMeshContainer = GetContainer();
    if (xMeshContainer.ShouldBlockWaypointLinksAtRuntime()) {
        BlockLinks(xMeshContainer, true);
    }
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


        if (eType == ASURA_PHYSICS_OBJECT_STATIC || eType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL) {

            m_pxPhysicsObject->TeleportTo(xPosition);
            m_pxPhysicsObject->SetOrientation(xOrientation, false);
        }
    }


    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}



// match: 0x00E9FE00
bool Asura_ClientContainerInstance_Mesh::ShouldNotifyParentOnAnimFinished() const
{
    if (m_pxParentCollection != NULL) {

        return m_pxParentCollection->ShouldNotifyOnAnimFinished(*this);
    }
    return false;
}








// match: 0x00E9FE70
void Asura_ClientContainerInstance_Mesh::CreateAnimation(const Asura_Container_Mesh *pxContainer)
{
    if (pxContainer != NULL && m_pxAnimation == NULL) {
        const unsigned int uSkinID = pxContainer->GetSkinHash();
        Asura_Hierarchy_Skin *pxNewSkin = uSkinID ? Asura_Animation_System::GetSkinByHash(uSkinID) : NULL;
        if (pxNewSkin != NULL) {






            m_pxAnimation = new Asura_Animation(uSkinID);
            if (m_pxAnimation != NULL) {
                const unsigned int uAnimID = pxContainer->GetAnimHash();
                const unsigned int uMeshGroupHash = pxContainer->GetMeshGroupHash();
                const int iAnimFlags = pxContainer->GetAnimFlags();
                float fInitialParametricTime = 0.0f;
                float fTweenDuration = 0.0f;
                if (m_pxParentCollection != NULL && uAnimID != 0) {
                    const bool bTweenFlagSet = pxContainer->ShouldTween();
                    const bool bRequestTween = bTweenFlagSet && uMeshGroupHash != 0;
                    const bool bRandomise = pxContainer->ShouldRandomiseAnimTimer();
                    const bool bRestore = bRequestTween || pxContainer->ShouldPreserveAnimTimer();
                    const bool bSave = pxContainer->ShouldSaveAnimTimer();
                    const float fSavedInitTime = bSave ? m_fInitialAnimTimer : 0.0f;
                    fInitialParametricTime = m_pxParentCollection->RestoreAnimTimer(uAnimID, uMeshGroupHash, bRestore, bRandomise, fSavedInitTime);
                    if (bRequestTween) {
                        unsigned int uOldAnimID = 0;
                        float fOldAnimTime = 0.0f;
                        int iOldAnimFlags = 0;
                        const bool bDoTween = m_pxParentCollection->GetTweenData(uAnimID, uMeshGroupHash, uOldAnimID, fOldAnimTime, iOldAnimFlags);
                        if (bDoTween) {






























                            Asura_AnimationBlend *pxBlend = new Asura_AnimationBlend_Tween(0.0f, false);
                            if (pxBlend != NULL) { pxBlend->SetWeight(1.0f); }





                            Asura_AnimationController_Animation *pxAnimController = m_pxAnimation->CreateControllerAnimation(iOldAnimFlags, 0, uOldAnimID, pxBlend, NULL);
                            SetAnimationControllerHash(pxAnimController ? pxAnimController->GetControllerHash() : 0);
                            if (pxAnimController != NULL) {
                                if (fOldAnimTime != 0.0f) {
                                    pxAnimController->SetParametricTimer(fOldAnimTime, true);
                                }
                                pxAnimController->Play();
                            }
                            fTweenDuration = pxContainer->GetTweenDuration();
                        }
                    }
                } else if (pxNewSkin->HasTextureAnimations(m_pxAnimation->GetRespectMaterialOverrides())) {
                    RegisterEvent_OnTick();
                }
                if (uAnimID != 0) {
                    Asura_AnimationBlend *pxBlend = NULL;
                    if (fTweenDuration > 0.0f) {
                        if (pxContainer->ShouldAnimateTween()) {












                            pxBlend = new Asura_AnimationBlend_AnimatedTween(fTweenDuration, false);
                        } else {


                            pxBlend = new Asura_AnimationBlend_Tween(fTweenDuration, false);
                        }
                    } else {


                        pxBlend = new Asura_AnimationBlend_Tween(0.0f, false);
                        if (pxBlend != NULL) { pxBlend->SetWeight(1.0f); }
                    }






                    Asura_AnimationController_Animation *pxAnimController = m_pxAnimation->CreateControllerAnimation(iAnimFlags, 0, uAnimID, pxBlend, NULL);
                    SetAnimationControllerHash(pxAnimController ? pxAnimController->GetControllerHash() : 0);
                    if (pxAnimController != NULL) {
                        if (fInitialParametricTime != 0.0f) {
                            pxAnimController->SetParametricTimer(fInitialParametricTime, true);
                        }
                        pxAnimController->Play();
                        RegisterEvent_OnTick();








                        float fTimeToFinish = pxAnimController->GetTimeUntilFinished();
                        if (fTimeToFinish < LargeFloat) {
                            if (fTweenDuration > 0.0f && !pxContainer->ShouldAnimateTween()) {
                                fTimeToFinish += fTweenDuration;
                            }
                            if (fTimeToFinish > 0.0f) {
                                if (pxContainer->ShouldPlayAnimBeforePhysics()) {
                                    RegisterEvent_OnTimerExpired(fTimeToFinish, 0x17821C57);
                                    SetFlag(0x80000);
                                }
                                if (ShouldNotifyParentOnAnimFinished()) {
                                    RegisterEvent_OnTimerExpired(fTimeToFinish, 0x3C2DECAA);
                                }
                            }
                        }














                        m_pxAnimation->Update(0.0001f, true);
                    }
                }
                SetParamFromContainer(pxContainer);
            }
        }
    }
}





// match: 0x00EA0C20
void Asura_ClientContainerInstance_Mesh::CreatePhysicsObject(const Asura_Container_Mesh *pxContainer)
{
    if (pxContainer == NULL) return;
    if (pxContainer->HasNoCollisions())
        return;
    DestroyPhysicsObject();
    ASURA_PHYSICS_OBJECT_TYPE eType = IsExternallyControlled() ? ASURA_PHYSICS_OBJECT_EXTERNALCONTROL : ASURA_PHYSICS_OBJECT_STATIC;
    if (IsAttachedToMarker() && pxContainer->ShouldDetachPhysicsFromAttachment()) {
        ResetFlag(1);
    }
    if (IsAttachedToMarker()) {
        eType = ASURA_PHYSICS_OBJECT_EXTERNALCONTROL;
    } else if (pxContainer->IsPhysicsObject()) {
        SetFlag(2);
        if (Asura_Network::IsServer()) {
            eType = ASURA_PHYSICS_OBJECT_DYNAMIC;
        } else {
            eType = ASURA_PHYSICS_OBJECT_EXTERNALCONTROL;
        }
    } else if (pxContainer->UseMovementOffset()) {
        eType = ASURA_PHYSICS_OBJECT_EXTERNALCONTROL;
    }
    m_pxPhysicsObject = Asura_Physics_Object::Create(eType);























    ASURA_ASSERT(m_pxPhysicsObject, "Failed to create physics object.");
    if (m_pxPhysicsObject == NULL) {
        return;
    }
    Asura_Physics_Object::COLLISION_PROXY eCollisionProxy = static_cast<Asura_Physics_Object::COLLISION_PROXY>(pxContainer->GetCollisionProxy());
    m_pxPhysicsObject->SetCollisionProxy(eCollisionProxy);
    const unsigned int uCollisionGroupFlags = pxContainer->GetCollisionGroupFlags();
    const unsigned int uCollideWithGroupFlags = pxContainer->GetCollideWithGroupFlags();
    m_pxPhysicsObject->SetCollisionGroups(uCollisionGroupFlags);
    m_pxPhysicsObject->SetCollisionGroupsToCollideWith(uCollideWithGroupFlags);
    if (m_pxAnimation != NULL) {
        const Asura_Hierarchy_Skin *pxSkin = m_pxAnimation->GetSkin(0);
        if (pxSkin != NULL) {
            const Asura_Collision_Object *pxCollObject = pxSkin->GetCollisionObject();
            if (pxCollObject != NULL) {
                m_pxPhysicsObject->SetCollisionObject(pxCollObject);
                if (eCollisionProxy == Asura_Physics_Object::COLLISION_PROXY_POLYGONAL && !pxCollObject->GetMesh()) {
                    m_pxPhysicsObject->SetCollisionProxy(Asura_Physics_Object::COLLISION_PROXY_OBB);
                }
            }
        }
    }
    if (pxContainer->IsMeshFlagSet(0x100000)) {
        m_pxPhysicsObject->SetIgnoreExternalControlObjects(true);
    }
    if (pxContainer->IsMeshFlagSet(0x200000)) {
        m_pxPhysicsObject->SetIgnoreDynamicObjects(true);
    }
    if (pxContainer->IsMeshFlagSet(0x2000000)) {
        m_pxPhysicsObject->SetUseAsRestFrame(true);
    }
    if (Asura_Container_System::GetReportObjectCollisions()) {
        m_pxPhysicsObject->SetReportObjectCollisions(true);
    }
    if (Asura_Container_System::GetReportEnvironmentCollisions()) {
        m_pxPhysicsObject->SetReportEnvironmentCollisions(true);
    }
    if (Asura_Container_System::GetReportObjectCollisionFX()) {
        m_pxPhysicsObject->SetReportObjectCollisionFX(true);
    }
    if (Asura_Container_System::GetReportEnvironmentCollisionFX()) {
        m_pxPhysicsObject->SetReportEnvironmentCollisionFX(true);
    }
    CopyPhysicsProperties();
    UpdatePhysicsFlags();
}


























// match: 0x00EA1390
void Asura_ClientContainerInstance_Mesh::CopyPhysicsProperties()
{

    if (m_pxParentCollection != NULL && m_pxPhysicsObject != NULL && GetFlag(2)) {

        const Asura_ClientContainerInstance_Physics *const pxProperties = m_pxParentCollection->FindPhysics();
        if (pxProperties != NULL) {

            const Asura_Container_Physics &xContainer = pxProperties->GetContainer();

            m_pxPhysicsObject->SetGravityScale(xContainer.GetGravityScale());
            m_pxPhysicsObject->SetElasticity(xContainer.GetElasticity());
            m_pxPhysicsObject->SetFriction(xContainer.GetFriction());
            m_pxPhysicsObject->SetDrag(xContainer.GetDrag());
            m_pxPhysicsObject->SetAngularDrag(xContainer.GetAngularDrag());

            if (m_pxPhysicsObject->GetInvMass(false) != xContainer.GetInvMass()) {

                m_pxPhysicsObject->SetInvMass(xContainer.GetInvMass());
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



// match: 0x00EA1A70
void Asura_ClientContainerInstance_Mesh::OnTimerExpired(const unsigned int uContextHash)
{
    switch (uContextHash) {
    case 0x17821C57: {



        ResetFlag(0x80000);


        if (!GetFlag(2) && !GetFlag(1)) {

            SetFlag(2);



            ASURA_PHYSICS_OBJECT_TYPE eType = Asura_Network::IsServer() ? ASURA_PHYSICS_OBJECT_DYNAMIC : ASURA_PHYSICS_OBJECT_EXTERNALCONTROL;

            if (m_pxPhysicsObject != NULL) {

                m_pxPhysicsObject->ChangeType(eType);
            }

            CopyPhysicsProperties();
            UpdatePhysicsFlags();


            if (m_pxAnimation != NULL && Asura_Network::IsServer()) {
                Asura_Vector_3 xLinVel;
                if (m_pxAnimation->GetVelocity(&xLinVel)) {
                    Asura_Vector_3 xNewLinVel = xLinVel * m_xCachedOrientation;

                    Asura_Vector_3 xAngVel(0.0f, 0.0f, 0.0f);


                    m_pxPhysicsObject->SetVelocities(xNewLinVel, xAngVel);
                }
            }
        }
    } break;
    case 0x3C2DECAA: {
        if (m_pxParentCollection != NULL && m_pxParentCollection->GetFlag(0x80000)) {






            m_pxParentCollection->OnAnimFinished(*this);

            m_pxParentCollection->OnAnimFinishedNotifyServer(*this);
        }
    } break;
    default: {
        Asura_ClientContainerInstance::OnTimerExpired(uContextHash);



    } break;
    }


}






// match: 0x00EA1CF0
void Asura_ClientContainerInstance_Mesh::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{


























    BeginInitialisation(pxParentCollection, xData);
    {
        const Asura_Container_Mesh &xContainerMesh = GetContainer();

        ResetFlag(0x10000);
        ResetFlag(16);
        ResetFlag(64);
        ResetFlag(0x40000);


        CreateAnimation(&xContainerMesh);

        if (m_pxAnimation != NULL) {

            if (IsForcedOff()) {

                DestroyPhysicsObject();

            } else if (m_pxPhysicsObject == NULL) {

                CreatePhysicsObject(&xContainerMesh);

            } else {

                CopyPhysicsProperties();
            }
        }

        const bool bOwnPhysics = xContainerMesh.HasOwnPhysicsObject();
        const bool bHasPhysics = xContainerMesh.IsPhysicsObject();
        const bool bNoCollisions = xContainerMesh.HasNoCollisions();

        if (!bOwnPhysics && bHasPhysics && !bNoCollisions && (m_pxPhysicsObject != NULL || IsForcedOff())) {


            SetFlag(16);
        }

        if (!bOwnPhysics) {


            SetFlag(64);
        }


        if (m_pxPhysicsObject != NULL) {

            m_pxPhysicsObject->SetAssociatedEntityGuid(GetOwnerGuid());

            xData.m_iNumPhysics += 1;

            if (GetFlag(2)) {



                unsigned int uID = GetUniqueID();
                if (!bOwnPhysics) {


                    uID = Asura_Container_UID_Helper::GetParentUniqueID(uID);
                }




                const bool bShouldInitFromShared = xContainerMesh.ShouldInitFromSharedPhysicsObject();
                const bool bCullingAllowed = xContainerMesh.IsPhysicsObjectCullingAllowed();


                const bool bInitialisedPosOri = xData.AddDynamicPhysics(m_pxPhysicsObject, uID, GetUniqueID(), bShouldInitFromShared, bCullingAllowed);
                if (bInitialisedPosOri) {



                    SetFlag(0x10000);

                } else if (xContainerMesh.ShouldDetachPhysicsFromAttachment()) {


                    SetFlag(0x40000);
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

            if (xContainerMesh.HasShadow() && !IsForcedOff() && !IsDisabled()) {

                xData.m_iNumRenderShadow += 1;
            }

            if (!xContainerMesh.IsIgnoreForLOS() && !IsForcedOff()) {

                xData.m_iNumLOS += 1;
            }
        }
    }



    if (GetFlag(0x80000) && GetFlag(2)) {

        ResetFlag(2);

        if (m_pxPhysicsObject != NULL) {

            m_pxPhysicsObject->ChangeType(ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);
        }
    }
    EndInitialisation();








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




// match: 0x00EA24D0
void Asura_ClientContainerInstance_Mesh::SetParamFromContainer(const Asura_Container_Mesh *pxContainer)
{
    if (m_pxAnimation == NULL) {
        return;
    }
    if (pxContainer == NULL) {
        return;
    }
    const float fAlpha = pxContainer->GetAlpha();
    if (fAlpha != 1.0f) {
        m_pxAnimation->SetAlpha(fAlpha, true);
    }
    const unsigned int uRenderFlags = pxContainer->GetRenderFlags();
    if (pxContainer->IsFullBright()) {
        m_pxAnimation->SetRGB(0.5f, 0.5f, 0.5f, false);
    } else if (uRenderFlags & 0x4000000) {
        const unsigned int uRGB = 0;
        m_pxAnimation->SetRGB((uRGB & 0xFF) / 255.0f, (uRGB & 0xFF) / 255.0f, (uRGB & 0xFF) / 255.0f, true); // guess: how uRGB is used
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




// match: 0x00EA2810
void Asura_ClientContainerInstance_Mesh::Render(unsigned int uOverallRenderFlags, const Asura_ContainerTraversalFlags &xTraversalFlags)
{
    if (m_pxAnimation != NULL && IsEnabled() && CanRender()) {

        const Asura_Container_Mesh &xContainerMesh = GetContainer();
        unsigned int uRenderFlags = xContainerMesh.GetRenderFlags() | uOverallRenderFlags;
        bool bDontRender = GetDontRenderFlag();
        if (IsForcedOff()) {

            bDontRender = true;
        }


        if (xContainerMesh.IsFullBright()) {

            uRenderFlags |= 0x4000000;
        }
        if (bDontRender) {

            uRenderFlags |= 0x2000000;
        }


        UpdateFromGraphColour();














        const unsigned int uCamVisFlags = 0xFFFFFFFF;



        m_pxAnimation->Render(uRenderFlags, uCamVisFlags);






        const bool bResetDetachingFlag = true;


        if (bResetDetachingFlag) {

            ResetFlag(0x40000);
        }
    }
}



// match: 0x00EA29C0
void Asura_ClientContainerInstance_Mesh::RegisterShadow(bool bShadowsDisabled, bool bCSMShadowsDisabled)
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
    const Asura_Container_Mesh &xContainerMesh = GetContainer();
    bShadowsDisabled = bShadowsDisabled || (xContainerMesh.GetRenderFlags() & 0x40000000) != 0;
    bCSMShadowsDisabled = bCSMShadowsDisabled || (xContainerMesh.GetRenderFlags() & 0x20000000) != 0;
    if (bShadowsDisabled && bCSMShadowsDisabled) {
        return;
    }
    const bool bDontRender = GetDontRenderFlag();
    if (bDontRender) {
        return;
    }
    m_pxAnimation->RegisterShadow((bShadowsDisabled << 30) | (bCSMShadowsDisabled << 29));
}














// match: 0x00EA2B40
void Asura_ClientContainerInstance_Mesh::RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const
{
    if (m_pxAnimation == NULL) return;
    if (IsDisabled()) {
        return;
    }
    if (IsForcedOff()) {
        return;
    }
    if (bShadow) {
        const Asura_Container_Mesh &xContainerMesh = GetContainer();
        if (!xContainerMesh.HasShadow()) return;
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




// match: 0x00EA2D20
void Asura_ClientContainerInstance_Mesh::MovePhysics(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (m_pxPhysicsObject != NULL) {
        if (!xPosition.ApproximatelyEquals(m_pxPhysicsObject->GetPosition(), 0.000001f)) {
            const float fMAX_CONTAINER_MOVE_DISTANCE = 15.0f;
            const float fDistanceMoved = (xPosition - m_pxPhysicsObject->GetPosition()).Magnitude();
            if (GetFlag(0x200) && fDistanceMoved < fMAX_CONTAINER_MOVE_DISTANCE && m_pxPhysicsObject->GetPosition() != Asura_Maths::ZeroVector3) {
                m_pxPhysicsObject->SetPosition(xPosition);
            } else {
                m_pxPhysicsObject->TeleportTo(xPosition);
            }
        }
        if (!xOrientation.ApproximatelyEquals(m_pxPhysicsObject->GetOrientation(), 0.000001f)) {
            m_pxPhysicsObject->SetOrientation(xOrientation, false);
        }
    }
}

































// match: 0x00EA2F50
bool Asura_ClientContainerInstance_Mesh::GetRenderAABB(Asura_Bounding_Box &xAABB) const
{
    if (m_bAABBValid) {
        xAABB = m_xAABB;
        return true;
    } else {
        return false;
    }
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













// match: 0x00EA3100
void Asura_ClientContainerInstance_Mesh::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{
    Asura_Vector_3 xNewPos;
    Asura_Matrix_3x3 xNewOri;
    if (m_pxPhysicsObject == NULL) {
        xNewPos = xPosition;
        xNewOri = xOrientation;
    } else if (GetFlag(2) && !GetFlag(0x40000)) {
        xNewPos = m_pxPhysicsObject->GetPosition();
        xNewOri = m_pxPhysicsObject->GetOrientation();
    } else {
        if (!GetFlag(0x80000)) {
            MovePhysics(xPosition, xOrientation);
        }
        xNewPos = xPosition;
        xNewOri = xOrientation;
    }
    if (m_pxAnimation == NULL) {
        m_bAABBValid = false;
    } else {
        const Asura_Container_Mesh &xMeshContainer = GetContainer();
        if (!xMeshContainer.UseMovementOffset() || GetFlag(2)) {
            m_pxAnimation->SetPositionAndOrientation(xNewPos, xNewOri);
        }
        m_pxAnimation->GetCoarseBoundingBox(m_xAABB);
        m_bAABBValid = ValidateBoundingBox(m_xAABB);
    }
    Asura_ClientContainerInstance::OnPositionChange(xNewPos, xNewOri, bInformParent);
}

























// match: 0x00EA3340
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ClientContainerInstance_Mesh::OnTick()
{
    if (m_pxAnimation == NULL) {
        m_bAABBValid = false;
    } else {
        const Asura_Container_Mesh &xContainerMesh = GetContainer();
        float fTimeStep = -1.0f;
        if (ShouldFreezeAnimation()) {
            fTimeStep = 0.0f;
        } else if (xContainerMesh.IsUsingAnimTimeScaleOverride()) {
            if (Asura_Timers::GetGameTimeScale() > 0.0f) {
                fTimeStep = (xContainerMesh.GetAnimTimeScaleOverride() / Asura_Timers::GetGameTimeScale()) * Asura_Timers::GetGameTimeSlice();
            }
        }
        if (xContainerMesh.ShouldAlwaysUpdateBones()) {
            if (m_pxAnimation->GetCachedControllerData().GetBonesUpdateStamp() < m_pxAnimation->GetCachedControllerData().GetTimerUpdateStamp()) {
                m_pxAnimation->GetTightBoundingSphereRadius();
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
                if (!GetFlag(2) || GetFlag(0x40000)) {
                    MovePhysics(xNewPos, xNewMat);
                    m_pxAnimation->SetPositionAndOrientation(xNewPos, xNewMat);
                }
            }
        }
        Asura_Bounding_Box xNewAABB;
        m_pxAnimation->GetCoarseBoundingBox(xNewAABB);
        const bool bChanged = m_xAABB != xNewAABB;
        if (bChanged) {
            m_xAABB = xNewAABB;
            m_bAABBValid = ValidateBoundingBox(m_xAABB);
            if (m_pxParentCollection != NULL) {
                m_pxParentCollection->OnChildSpatialPropertiesChange();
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

    if (!GetFlag(4) && xContainerMesh.IsUsingStrobeForSelfIllumination()) {
        m_pxAnimation->SetSelfIlluminationEnable(false);


        return;
    }
    Asura_RGBA xColour(1.0f, 1.0f, 1.0f, 0.0f);
    float fContribution = xContainerMesh.GetSelfIlluminationContribution();
    float fColourise = 0.0f;
    const bool bUseFlicker = xContainerMesh.IsUsingGraphFlickerForSelfIllumination();

    const bool bUseColour = xContainerMesh.IsUsingGraphColourForSelfIllumination();


    if (bUseFlicker || bUseColour) {
        Asura_Container_GraphColour_Output xOutput;
        if (!GetGraphColourFromCollection(xOutput) || !GetFlag(8)) {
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
    }

    m_pxAnimation->SetSelfIllumination(fContribution, fColourise, xColour);
}



// match: 0x00EA4010
bool Asura_ClientContainerInstance_Mesh::LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
{
    if (m_pxAnimation == NULL) {

        return false;
    }

    const Asura_Container_Mesh &xContainerMesh = GetContainer();
    if (xContainerMesh.IsIgnoreForLOS() || IsForcedOff() || IsDisabled()) {

        return false;
    }

    if (pxInput->GetIgnoreNonStaticContainers() && (!GetPhysicsObject() || GetPhysicsObject()->GetType() != ASURA_PHYSICS_OBJECT_STATIC)) {

        return false;
    }

    if (m_pxAnimation->LOSTest(m_pxAnimation->GetPosition(), m_pxAnimation->GetOrientation(), pxInput, pxOutput)) {


        pxOutput->m_iHitAttachmentID = GetUniqueID();
        return true;
    }

    return false;
}































// match: 0x00EA41A0
bool Asura_ClientContainerInstance_Mesh::FindMarkerPoint(Asura_ClientContainerInstance_Attachment *pxAttachment)
{
    if (pxAttachment != NULL && m_pxAnimation != NULL) {

        const Asura_Hierarchy_Skin *const pxSkin = m_pxAnimation->GetSkin(0u);
        if (pxSkin != NULL) {

            const unsigned int uMarkerHash = pxAttachment->GetMarkerPointHash();

            int iMarkerIndex = -1;
            const bool bFound = pxSkin->GetMarkerPointIndex(uMarkerHash, iMarkerIndex);
            if (bFound) {

                Asura_AnimationAttachment_ContainerInstance_Internal *pxAnimAttach = new Asura_AnimationAttachment_ContainerInstance_Internal(pxAttachment);
                pxAttachment->SetMarkerData(this, iMarkerIndex, pxAnimAttach);
                pxAnimAttach->LinkAttachment(m_pxAnimation, uMarkerHash, true);
            }

            return bFound;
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





// match: 0x00EA45C0
void Asura_ClientContainerInstance_Mesh::UpdatePhysicsFlags()
{















    if (!Asura_Network::IsServer() && m_pxPhysicsObject != NULL) {

        const bool bOldIgnore = m_pxPhysicsObject->IsIgnore();

        const Asura_Collision_Object *pxCollisionObject = m_pxPhysicsObject->GetCollisionObject();
        const float fCollisionRadius = pxCollisionObject ? pxCollisionObject->GetBoundingRadius() : 0.0f;






        const bool bNewIgnore = (m_pxPhysicsObject->GetType() == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL && GetFlag(2) && fCollisionRadius < dbg_fRadiusThresholdForNoCollisionOnClientMachines) || GetFlag(0x20000);

        if (bOldIgnore != bNewIgnore) {

            m_pxPhysicsObject->SetIgnore(bNewIgnore);
        }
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














// match: 0x00EA4920
void Asura_ClientContainerInstance_Mesh::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{

    Asura_Primitive_Render::DrawBoundingBoxWorld(m_xAABB, Asura_Maths::ZeroVector3, Asura_Maths::IdentityQuat, 0x80FFFFFF);




    {
        const Asura_AnimationController_Animation *pxAnimationController = m_pxAnimation == NULL ? NULL : m_pxAnimation->GetControllerAnimationFromHash(m_uAnimationControllerHash);
        Asura_Vector_3 xPosition = m_xAABB.CalculateCentre();


        if (pxAnimationController == NULL) {

            Asura_Primitive_Render::DrawTextWorld(xPosition, 0xFFFFFFFF, "%08X (Mesh)", m_uUniqueID);

        } else {

            Asura_Primitive_Render::DrawTextWorld(xPosition, 0xFFFFFFFF, "%08X (Mesh w/anim), timer = %.3f", m_uUniqueID, pxAnimationController->GetParametricTimer());
        }


        if (Asura_Container_System::GetDebugRenderInstanceStates()) {

            const unsigned int uTraversalFlags = m_xTraversalFlags.GetFlags();
            const unsigned int uTraversalClassificationBits = m_xTraversalFlags.GetClassificationBits();


            Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "+ %08X - Mesh (Trv: %08X/%08X)", m_uUniqueID, uTraversalFlags, uTraversalClassificationBits);
            xTextPosition[1] += 14.0f;
        }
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






// match: 0x00EA4C80
void Asura_ClientContainerInstance_Mesh::ApplyImpulse(const Asura_Vector_3 &xImpulse, const Asura_Vector_3 &xPosition, bool bIgnoreMass)
{
    if (!Asura_Network::IsServer()) {

        return;
    }

    if (m_pxPhysicsObject != NULL && m_pxPhysicsObject->GetType() == ASURA_PHYSICS_OBJECT_DYNAMIC) {


        const float fDuration = Asura_Container_System::GetRenderLinearImpulseDuration();

        if (fDuration > 0.0f) {
            const unsigned int uCategoryHash = Asura_Container_System::GetPrimitiveRenderCategory();
            Asura_Vector_3 xDirection(xImpulse);
            const float fImpulseMagnitude = xDirection.Normalise();


            const unsigned int g_uDebugTextDefaultColour = 0xFFFFFFFF;
            Asura_Primitive_Render::SetRenderParams(fDuration, uCategoryHash, true);

            Asura_Primitive_Render::DrawArrowWorld(xPosition - xDirection, xPosition, g_uDebugTextDefaultColour, 0.125f, 0.0f);

            if (bIgnoreMass) {

                Asura_Primitive_Render::DrawTextWorld(xPosition, g_uDebugTextDefaultColour, "UniqueID = %d, Imp = %.3f (ignoring mass)", m_uUniqueID, fImpulseMagnitude);
            } else {
                const float fInvMass = m_pxPhysicsObject->GetInvMass(true);
                const float fVelocity = fImpulseMagnitude * fInvMass;

                Asura_Primitive_Render::DrawTextWorld(xPosition, g_uDebugTextDefaultColour, "UniqueID = %d, Imp = %.3f, 1/m = %.3f (v = %.3f)", m_uUniqueID, fImpulseMagnitude, fInvMass, fVelocity);
            }
        }


        m_pxPhysicsObject->ApplyImpulse(xImpulse, xPosition, bIgnoreMass);
    }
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
    if (!GetFlag(64)) {


        return false;
    }

    if (m_pxPhysicsObject != NULL) {

        xPosition = bUseCentreOfObject ? Asura_Vector_3(m_pxPhysicsObject->GetCentreOfMass()) : m_pxPhysicsObject->GetPosition();
        xOrientation = m_pxPhysicsObject->GetOrientation();
        return true;

    } else if (m_pxAnimation != NULL) {

        xPosition = bUseCentreOfObject ? m_pxAnimation->GetBoundingSphereCentre() : m_pxAnimation->GetPosition();
        const Asura_Quat &xQuat = m_pxAnimation->GetOrientQuat();
        xQuat.ToMatrix(xOrientation);
        return true;
    }

    return false;
}






// match: 0x00EA51E0
bool Asura_ClientContainerInstance_Mesh::GetBasePosOriForAttachmentCache(Asura_Vector_3 &xPosition_Centre, Asura_Vector_3 &xPosition_Pivot, Asura_Quat &xOrientQuat) const
{
    if (!GetFlag(64)) {


        return false;
    }

    if (m_pxPhysicsObject != NULL) {

        xPosition_Centre = Asura_Vector_3(m_pxPhysicsObject->GetCentreOfMass());
        xPosition_Pivot = m_pxPhysicsObject->GetPosition();
        xOrientQuat.FromMatrix(m_pxPhysicsObject->GetOrientation());
        return true;

    } else if (m_pxAnimation != NULL) {

        xPosition_Centre = m_pxAnimation->GetBoundingSphereCentre();
        xPosition_Pivot = m_pxAnimation->GetPosition();
        xOrientQuat = m_pxAnimation->GetOrientQuat();
        return true;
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
    if (m_iSoundEventHandle != ASURA_INVALID_HANDLE) {


        const float fVolume = Asura_Sound_Event_System::GetVolumeScale(m_iSoundEventHandle);
        const bool bAllowFadeAndOutro = fVolume > 0.0f;
        const float fFadeOutTime = bAllowFadeAndOutro ? 0.25f : -1.0f;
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
        bStrobeOn = !bStrobeOn;
    }
    if (xContainer.IsTriggerOnStrobe()) {
        if (bStrobeOn) {
            const float fFadeOutTime = 0.25f;
            Asura_Sound_Event_System::Stop(m_iSoundEventHandle, fFadeOutTime, true);











            ASURA_ASSERT(m_iSoundEventHandle == ASURA_INVALID_HANDLE, "Sound handle still in use!");
            CreateSound(false);
        }
    } else if (IsEnabled() && Asura_Sound_Event_System::IsPlaying(m_iSoundEventHandle)) {
        const float fVolumeScale = bStrobeOn ? 1.0f : 0.0f;
        Asura_Sound_Event_System::SetVolumeScale(m_iSoundEventHandle, fVolumeScale);
    }
}













// match: 0x00EA5C00
void Asura_ClientContainerInstance_SoundEvent::CreateSound(bool bUpdateStrobe)
{
    const Asura_Container_SoundEvent &xContainerSE = GetContainer();
    const unsigned int uSEHash = xContainerSE.GetSoundEventHash();
    if (uSEHash != 0u) {

        const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uSEHash);
        ASURA_ASSERTF(pxEvent, "Failed to find sound event (0x%08x) for container entity %u", uSEHash, GetOwnerGuid());
        if (pxEvent != NULL) {

            Asura_Sound_Event_System::PlayEvent(pxEvent, &m_iSoundEventHandle, &m_xCachedPosition, 1.0f, GetOwnerGuid(), 1.0f);

            if (bUpdateStrobe) {


                SetStrobe(GetFlag(4u));
            }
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




// match: 0x00EA6330
void Asura_ClientContainerInstance_SoundEvent::OnTimerExpired(const unsigned int uContextHash)
{
    switch (uContextHash) {
    case 0x077B959A: {


        const Asura_Container_SoundEvent &xContainerSE = GetContainer();


        if (!xContainerSE.IsUsingStrobe() || !xContainerSE.IsTriggerOnStrobe()) {

            CreateSound(true);
        }
        break;
    }
    default: {


        Asura_ClientContainerInstance::OnTimerExpired(uContextHash);
    } break;
    }

}





// match: 0x00EA63F0
void Asura_ClientContainerInstance_SoundEvent::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{

    DebugRender_Default(xTextPosition, "SoundEvent");

}












// match: 0x00EA64C0
Asura_ClientContainerInstance_Collection::Asura_ClientContainerInstance_Collection(const Asura_Container_Collection &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_bRenderAABBValid(false), m_xSharedOrientQuat(Asura_Maths::IdentityQuat), m_xSharedPosition_Centre(Asura_Maths::ZeroVector3), m_xSharedPosition_Pivot(Asura_Maths::ZeroVector3)
{
    m_xInputState.Reset();

    const unsigned int uNumChildren = xContainer.GetNumChildren();

    if (uNumChildren > 0) {





        m_xChildCollection.Reserve(uNumChildren);

        for (unsigned int u = 0; u < uNumChildren; u++) {

            const unsigned int uChildContainerHash = xContainer.GetChildContainerHash(u);


            m_xChildCollection.PushBack(Asura_Container_System::CreateClientInstanceBase(uChildContainerHash, xInterface, pxParent));
        }
    }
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
        const float fHealthPercent = pxHealth ? pxHealth->GetHealthPercent() : 100.0f;
        const Asura_Container_Collection &xCollection = GetContainer();











        ASURA_ASSERT(xCollection.GetNumInputs() == xInputState.GetNumInputs(), "Mismatch in number of state inputs");
        Asura_Container_OutputState xOutputState;
        xCollection.ConvertState(m_xInputState, fHealthPercent, xOutputState);
        for (int i = m_xChildCollection.GetSize() - 1; i >= 0; i--) {
            const unsigned int u = i;
            const unsigned int uChildContainerHash = xCollection.GetChildContainerHash(u);
            Asura_Container_InputState xChildInputState;
            xOutputState.GetChildInputState(uChildContainerHash, xChildInputState);
            const bool bTurnOff = xChildInputState.IsOff();
            if (m_xChildCollection[u] != NULL) {
                const unsigned int uClass = m_xChildCollection[u]->GetClassificationSkipAttachment();
                const bool bIsBaseClass = Asura_Container_System::IsBaseClassification(uClass, m_xInterface);
                if (bIsBaseClass) {
                    if (bTurnOff) {
                        m_xChildCollection[u]->DisableInstance();
                    } else {
                        m_xChildCollection[u]->EnableInstance();
                    }
                }
                if (bTurnOff) {
                    if (!bIsBaseClass) {
                        Asura_ClientContainerInstance *const pxToDestroy = m_xChildCollection[u];
                        m_xChildCollection[u] = NULL;
                        Asura_Container_System::DestroyClientInstance(pxToDestroy);
                    }
                    bStateChanged = true;
                }
            } else if (!bTurnOff) {
                m_xChildCollection[u] = Asura_Container_System::CreateClientInstance(uChildContainerHash, m_xInterface, this);
                bStateChanged = true;
            }
            if (m_xChildCollection[u] != NULL) {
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
    } else {
        return false;
    }
}












































// match: 0x00EA7360
void Asura_ClientContainerInstance_Collection::SetInputStateOverride(const Asura_Container_InputStateWithOverride &xNewInputState)
{

    m_xInputState = xNewInputState.GetState();
    m_xStateOverrideFlags = xNewInputState.GetFlags();
}




// match: 0x00EA7460
const Asura_ClientContainerInstance_Health *Asura_ClientContainerInstance_Collection::FindHealth(bool bEnabledOnly) const
{
    const Asura_Container_Collection &xCollection = GetContainer();
    const int iIndex = xCollection.FindHealthIndex();

    if (m_xChildCollection.IsIndexValid(iIndex)) {

        const Asura_ClientContainerInstance_Health *pxHealth = Asura_Container_Cast<Asura_ClientContainerInstance_Health const>(m_xChildCollection[iIndex]);
        if (pxHealth != NULL) {

            if (!bEnabledOnly || !pxHealth->IsOff()) {

                return pxHealth;
            }
        }

        ASURA_ASSERT(pxHealth, "Couldn't find the health container.");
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

    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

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
        for (int i = m_xChildCollection.GetSize() - 1; i >= 0; i--) {
            Asura_ClientContainerInstance *const pxToDestroy = m_xChildCollection[i];
            m_xChildCollection[i] = NULL;
            if (pxToDestroy != NULL && pxToDestroy->GetUniqueID() == uASURA_CONTAINER_UNIQUE_ID_INVALID) {
                const unsigned int uNextID = Asura_Container_UID_Helper::GetUniqueIDForChild(m_uUniqueID, i);
                pxToDestroy->SetUniqueID(uNextID);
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


        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Event::Cache *> > xIterator = m_xEventCacheCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

            Asura_Event::Cache *pxCache = xIterator.GetData();

            Asura_Event::DestroyCache(pxCache);
        }

        m_xEventCacheCollection.Clear();
    }


    RefreshTraversalFlags();
}




// match: 0x00EA7D60
void Asura_ClientContainerInstance_Collection::TeleportAndInitialise(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{

    m_bRenderAABBValid = false;








    if (!IsOff() && IsEnabled()) {
        Asura_Bounding_Box xTemp;


        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {

            Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
            if (pxChildInstance != NULL) {


                pxChildInstance->TeleportAndInitialise(xPosition, xOrientation);
            }
        }




        m_xRenderAABB.Reset();




        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {

            Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();
            if (pxChildInstance != NULL) {

                pxChildInstance->UpdateCachedBoundingBox();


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


    Asura_ClientContainerInstance::TeleportAndInitialise(xPosition, xOrientation);
}



// match: 0x00EA8000
void Asura_ClientContainerInstance_Collection::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{

    if (!IsOff() && IsEnabled()) {

        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();

        for (; xIterator.IsIterating(); xIterator.Next()) {

            Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();

            if (pxChildInstance != NULL) {

                pxChildInstance->TeleportTo(xPosition, xOrientation);
            }
        }
    }
    Asura_ClientContainerInstance::TeleportTo(xPosition, xOrientation);
}




// match: 0x00EA8130
void Asura_ClientContainerInstance_Collection::Render(unsigned int uOverallRenderFlags, const Asura_ContainerTraversalFlags &xTraversalFlags)
{

    if (!IsOff() && IsEnabled() && CanRender()) {

        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();

        for (; xIterator.IsIterating(); xIterator.Next()) {

            Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();

            if (pxChildInstance != NULL && pxChildInstance->CanTraverse(xTraversalFlags)) {

                pxChildInstance->Render(uOverallRenderFlags, xTraversalFlags);
            }
        }
    }
}






















// match: 0x00EA8280
void Asura_ClientContainerInstance_Collection::SetTexturePriority()
{

    ASURA_ASSERT(GetUniqueID() == uASURA_CONTAINER_UNIQUE_ID_ROOT, "Should only call SetTexturePriority on root collection");
    m_xInterface.SetTexturePriority();
}



// match: 0x00EA8340
void Asura_ClientContainerInstance_Collection::RegisterShadow(bool bShadowsDisabled, bool bCSMShadowsDisabled)
{
    if (!IsOff() && IsEnabled()) {
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
        for (; xIterator.IsIterating(); xIterator.Next()) {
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




// match: 0x00EA8490
void Asura_ClientContainerInstance_Collection::RenderWithCallback(Asura_AnimationAttachment_RenderCB &xCB, bool bShadow, const unsigned int uRenderFlags) const
{

    if (!IsOff() && IsEnabled()) {

        Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();

        for (; xIterator.IsIterating(); xIterator.Next()) {

            const Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();

            if (pxChildInstance != NULL) {

                pxChildInstance->RenderWithCallback(xCB, bShadow, uRenderFlags);
            }
        }
    }
}

// match: 0x00EA85B0
bool Asura_ClientContainerInstance_Collection::GetRenderAABB(Asura_Bounding_Box &xAABB) const
{
    if (m_bRenderAABBValid && !IsOff() && IsEnabled()) {
        xAABB = m_xRenderAABB;
        return true;
    } else {
        return false;
    }
}






// match: 0x00EA8670
void Asura_ClientContainerInstance_Collection::OnChildSpatialPropertiesChange()
{

    m_bRenderAABBValid = false;


    if (!IsOff() && IsEnabled()) {
        Asura_Bounding_Box xTemp;



        m_xRenderAABB.Reset();


        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

            Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();

            if (pxChildInstance != NULL) {


                if (pxChildInstance->GetRenderAABB(xTemp)) {

                    m_xRenderAABB.Set(xTemp);
                    m_bRenderAABBValid = ValidateBoundingBox(m_xRenderAABB);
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


    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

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


    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();

        if (pxChildInstance != NULL) {

            pxChildInstance->EnableInstance();
        }
    }
}





// match: 0x00EA8A00
void Asura_ClientContainerInstance_Collection::OnChildExternalMovement(const Asura_ClientContainerInstance *pxChildThatChanged)
{

    if (!IsOff() && IsEnabled()) {

        Asura_ClientContainerInstance *const pxInstanceAttachedTo = GetInstanceAttachedTo();
        const Asura_ClientContainerInstance *const pxSharedMesh = Asura_ClientContainerInstance::ConvertChild(pxInstanceAttachedTo);


        ASURA_ASSERT(!pxSharedMesh || pxSharedMesh->GetClassification() == AsuraContainerClass_Mesh, "Expected a container mesh instance!");


        const bool bSharedPhysicsChanged = pxSharedMesh == pxChildThatChanged;




        if (bSharedPhysicsChanged && GetBasePosOriForAttachmentCache(m_xSharedPosition_Centre, m_xSharedPosition_Pivot, m_xSharedOrientQuat)) {


            SetFlag(0x20000);
        }


        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {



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





// match: 0x00EA8CE0
void Asura_ClientContainerInstance_Collection::OnPositionChange(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformParent)
{

    m_bRenderAABBValid = false;


    if (!IsOff() && IsEnabled()) {

        Asura_ClientContainerInstance *pxInstanceAttachedTo = GetInstanceAttachedTo();
        Asura_Bounding_Box xTemp;


        m_xRenderAABB.Reset();


        if (pxInstanceAttachedTo != NULL) {

            pxInstanceAttachedTo->OnPositionChange(xPosition, xOrientation, false);
        }


        for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {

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
    if (bHasOnAnimFinishEvents && !m_xEventCacheCollection.IsEmpty()) {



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



    if (m_pxParentCollection != NULL && m_pxParentCollection->GetFlag(0x80000)) {

        m_pxParentCollection->OnAnimFinished(xMesh);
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



// match: 0x00EA94D0
bool Asura_ClientContainerInstance_Collection::LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput) const
{

    ASURA_ASSERT(GetUniqueID() == uASURA_CONTAINER_UNIQUE_ID_ROOT, "Should only call LOSTest on root collection");
    return m_xInterface.LOSTest(pxInput, pxOutput);
}
















// match: 0x00EA95A0
// stop: relocation CRC only: bytes identical; the scope number of the second assert's ucIgnore is one higher in the target, source of the extra scope not found
void Asura_ClientContainerInstance_Collection::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    {
        ResetFlag(0x10);


        if (GetContainer().HasMeshOnAnimFinishEvent()) {

            SetFlag(0x80000);

        } else {
            if (m_pxParentCollection != NULL && m_pxParentCollection->GetFlag(0x80000)) {

                SetFlag(0x80000);
            }
        }

        if (pxParentCollection == NULL) {

            m_uUniqueID = 0;
        }

        unsigned int uIndex = 0;
        for (ChildIterator xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next(), uIndex++) {

            Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();

            if (pxChildInstance == NULL) {

                continue;
            }

            const unsigned int uNextID = Asura_Container_UID_Helper::GetUniqueIDForChild(m_uUniqueID, uIndex);

            ASURA_ASSERTF(uNextID != uASURA_CONTAINER_UNIQUE_ID_INVALID, "Invalid Unique ID generated for container instance (0x%08x), entity %u.", GetContainerHash(), GetOwnerGuid());

            pxChildInstance->SetUniqueID(uNextID);
            pxChildInstance->Initialise(this, xData);



            if (pxChildInstance->GetClassification() != Asura_Container_Collection::s_uClassification && pxChildInstance->GetFlag(0x10)) {



                ASURA_ASSERTF(GetFlag(ASURA_CONTAINER_INSTANCE_FLAG_SHARED_PHYSICS) == false, "More than one shared physics object in the collection (0x%08x)!", GetContainerHash());



                SetFlag(0x10);
                if (uIndex < 255) {

                    m_xCachedChildData.m_ucSharedPhysics = static_cast<unsigned char>(uIndex);
                    m_xCachedChildData.m_ucMeshAttach = static_cast<unsigned char>(uIndex);
                }
            }



            if (pxChildInstance->GetFlag(0x40)) {


                if (m_xCachedChildData.m_ucMeshAttach == 255 && uIndex < 255) {

                    m_xCachedChildData.m_ucMeshAttach = static_cast<unsigned char>(uIndex);
                }
            }
        }

        const Asura_Container_Collection &xContainerCollection = GetContainer();
        const Asura_Collection_Vector<Asura_Event> &xEventCollection = xContainerCollection.GetEventCollection();








        if (!xEventCollection.IsEmpty() && m_xEventCacheCollection.IsEmpty()) {
            Asura_EventContext_ClientContainerInstance_Collection *pxNewContext;

            Asura_EventContextCollection xContexts(2);


            m_xEventCacheCollection.Reserve(xEventCollection.GetSize());


            if (xContexts.Create(pxNewContext)) {

                pxNewContext->SetInstance(this);
            }


            for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_Event> > xIterator = xEventCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

                const Asura_Event &xEvent = xIterator.GetData();

                if (xEvent.CanCreateCache(xContexts)) {

                    Asura_Event::Cache *pxNewCache = xEvent.CreateCache(xContexts);

                    m_xEventCacheCollection.PushBack(pxNewCache);
                }
            }
        }


        RefreshTraversalFlags();
    }
    EndInitialisation();
}




// match: 0x00EA9C60
Asura_ClientContainerInstance *Asura_ClientContainerInstance_Collection::FindFromUniqueID_Internal(Asura_Container_UID_Relative xRelativeUID)
{
    if (xRelativeUID.IsInvalid()) return NULL;
    if (xRelativeUID.IsThisNode()) return this;

    const unsigned int uChild = xRelativeUID.GetNextChildIndex();
    if (uChild >= m_xChildCollection.GetSize()) {

        ASURA_ASSERTF(0, "Invalid child ID, ContainerCollection owner Guid:%u, has %u children but trying to access child %u", m_uOwnerGuid, m_xChildCollection.GetSize(), uChild);
        return NULL;
    }

    if (m_xChildCollection[uChild] != NULL) {

        Asura_Container_UID_Relative xNextRelativeUID(xRelativeUID);
        xNextRelativeUID.MoveToNextNode();
        return m_xChildCollection[uChild]->FindFromUniqueID_Internal(xNextRelativeUID);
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
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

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
    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating() && pxFound == NULL; xIterator.Next()) {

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

    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();

        if (pxChildInstance != NULL) {

            pxChildInstance->SetAttachedToMarkerPoint();
        }
    }
}



// match: 0x00EAA4F0
unsigned int Asura_ClientContainerInstance_Collection::WakeUpPhysics()
{
    unsigned int uNumWokenUp = 0;


    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        Asura_ClientContainerInstance *pxChild = xIterator.GetData();


        while (pxChild != NULL) {

            switch (pxChild->GetClassification()) {
            case Asura_Container_Attachment::s_uClassification: {


                Asura_ClientContainerInstance_Attachment *pxChildAttachment = static_cast<Asura_ClientContainerInstance_Attachment *>(pxChild);


                pxChild = pxChildAttachment->GetChild();
                break;
            }
            case Asura_Container_Collection::s_uClassification: {


                Asura_ClientContainerInstance_Collection *pxChildCollection = static_cast<Asura_ClientContainerInstance_Collection *>(pxChild);


                uNumWokenUp += pxChildCollection->WakeUpPhysics();


                pxChild = NULL;
                break;
            }
            case Asura_Container_Mesh::s_uClassification: {


                Asura_ClientContainerInstance_Mesh *pxMesh = static_cast<Asura_ClientContainerInstance_Mesh *>(pxChild);
                Asura_Physics_Object *pxPhysicsObject = pxMesh->GetPhysicsObject();


                if (pxPhysicsObject != NULL && pxPhysicsObject->GetType() == ASURA_PHYSICS_OBJECT_DYNAMIC && !pxPhysicsObject->IsIgnore()) {

                    pxPhysicsObject->WakeUp();
                    uNumWokenUp++;
                }


                pxChild = NULL;
                break;
            }
            default: {



                pxChild = NULL;
            } break;
            }

        }
    }

    return uNumWokenUp;
}




// match: 0x00EAA700
bool Asura_ClientContainerInstance_Collection::GetTightBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const
{

    if (IsOff()) {

        return false;
    }

    bool bSet = false;
    float fNewRadius;

    Asura_Vector_3 xNewCentre;

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();

        if (pxChildInstance != NULL && pxChildInstance->GetTightBoundingSphere(fNewRadius, xNewCentre)) {

            if (!bSet) {


                fRadius = fNewRadius;
                xCentre = xNewCentre;
                bSet = true;

            } else {


                Asura_Vector_3 xDiff = xNewCentre - xCentre;
                const float fCentreDiff = xDiff.ApproximatelyEquals(Asura_Maths::ZeroVector3, 0.000001f) ? 0.0f : xDiff.Normalise();
                const float fMaxRadius = fCentreDiff + fNewRadius;

                if (fMaxRadius > fRadius) {

                    const float fCentreDisp = (fMaxRadius - fRadius) * 0.5f;
                    xCentre += xDiff * fCentreDisp;
                    fRadius += fCentreDisp;
                }
            }
        }
    }

    return bSet;
}
// match: 0x00EAA9C0
bool Asura_ClientContainerInstance_Collection::GetCoarseBoundingSphere(float &fRadius, Asura_Vector_3 &xCentre) const
{

    if (IsOff()) {

        return false;
    }

    bool bSet = false;
    float fNewRadius;

    Asura_Vector_3 xNewCentre;

    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();

        if (pxChildInstance != NULL && pxChildInstance->GetCoarseBoundingSphere(fNewRadius, xNewCentre)) {

            if (!bSet) {


                fRadius = fNewRadius;
                xCentre = xNewCentre;
                bSet = true;

            } else {


                Asura_Vector_3 xDiff = xNewCentre - xCentre;
                const float fCentreDiff = xDiff.ApproximatelyEquals(Asura_Maths::ZeroVector3, 0.000001f) ? 0.0f : xDiff.Normalise();
                const float fMaxRadius = fCentreDiff + fNewRadius;

                if (fMaxRadius > fRadius) {

                    const float fCentreDisp = (fMaxRadius - fRadius) * 0.5f;
                    xCentre += xDiff * fCentreDisp;
                    fRadius += fCentreDisp;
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


    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Event::Cache *> > xIterator = m_xEventCacheCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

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
    unsigned int uIndex = 0;
    unsigned int uNumGraphs = 0;
    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator(m_xChildCollection.BeginIteration()); xIterator.IsIterating(); xIterator.Next(), uIndex++) {
        const Asura_ClientContainerInstance *pxChild = Asura_ClientContainerInstance::ConvertChild(xIterator.GetData());
        if (pxChild == NULL) {
            continue;
        }
        const unsigned int uClassification = pxChild->GetClassification();
        if (uClassification == Asura_Container_GraphColour::s_uClassification) {
            if (uIndex > 255) {
                bFailed = true;
                break;
            }
            if (uNumGraphs >= 4) {
                bFailed = true;
                continue;
            }
            m_xCachedChildData.m_aucGraph[uNumGraphs] = static_cast<unsigned char>(uIndex);
            uNumGraphs++;
        } else if (uClassification == Asura_Container_Physics::s_uClassification) {
            if (uIndex < 255) {
                m_xCachedChildData.m_ucPhysics = static_cast<unsigned char>(uIndex);
            }
        } else if (uClassification == Asura_Container_Strobe::s_uClassification) {
            SetFlag(0x10000);
        }
    }
    if (bFailed) {
        m_xCachedChildData.ResetColourGraphs();
    } else {
        m_xCachedChildData.m_ucNumGraphColours = static_cast<unsigned char>(uNumGraphs);
    }
}





























// match: 0x00EAB030
void Asura_ClientContainerInstance_Collection::RefreshTraversalFlags()
{
    const unsigned int uInitialFlags = !m_xEventCacheCollection.IsEmpty();


    ResetTraversalFlags(AsuraContainerClass_Collection, uInitialFlags);


    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator(m_xChildCollection.BeginIteration()); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ClientContainerInstance *pxChild = xIterator.GetData();

        if (pxChild != NULL) {

            Asura_ContainerTraversalFlags uChildTraversalFlags(pxChild->GetTraversalFlags());

            MergeTraversalFlags(uChildTraversalFlags);
        }
    }
}





// match: 0x00EAB320
bool Asura_ClientContainerInstance_Collection::GetGraphColour(Asura_Container_GraphColour_Output &xOutput)
{
    const unsigned int uNumGraphColours = m_xCachedChildData.m_ucNumGraphColours;
    if (uNumGraphColours == 0) {
        return false;
    }
    bool bFound = false;
    if (uNumGraphColours > 4) {
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
        for (; xIterator.IsIterating(); xIterator.Next()) {
            Asura_ClientContainerInstance *pxChild = Asura_ClientContainerInstance::ConvertChild(xIterator.GetData());
            if (pxChild != NULL && pxChild->GetGraphColour(xOutput)) {
                bFound = true;
            }
        }
    } else {
        for (unsigned int u = 0; u < uNumGraphColours; u++) {
            const unsigned int uIndex = m_xCachedChildData.m_aucGraph[u];













            ASURA_ASSERTF(m_xChildCollection.IsIndexValid(uIndex), "Out of range index (%u)", uIndex);
            Asura_ClientContainerInstance *pxChild = Asura_ClientContainerInstance::ConvertChild(m_xChildCollection[uIndex]);
            if (pxChild != NULL && pxChild->GetGraphColour(xOutput)) {
                bFound = true;
            }
        }
    }
    return bFound;
}








// match: 0x00EAB590
bool Asura_ClientContainerInstance_Collection::GetGraphColour(Asura_Container_GraphColour_Output &xCurrent, Asura_Container_GraphColour_Output &xMin, Asura_Container_GraphColour_Output &xMax, bool bGetFinalStateMinMax)
{
    const unsigned int uNumGraphColours = m_xCachedChildData.m_ucNumGraphColours;
    if (uNumGraphColours == 0) {
        return false;
    }
    bool bFound = false;
    if (uNumGraphColours > 4) {
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();
        for (; xIterator.IsIterating(); xIterator.Next()) {
            Asura_ClientContainerInstance *pxChild = Asura_ClientContainerInstance::ConvertChild(xIterator.GetData());
            if (pxChild != NULL && pxChild->GetGraphColour(xCurrent, xMin, xMax, bGetFinalStateMinMax)) {
                bFound = true;
            }
        }
    } else {
        for (unsigned int u = 0; u < uNumGraphColours; u++) {
            const unsigned int uIndex = m_xCachedChildData.m_aucGraph[u];













            ASURA_ASSERTF(m_xChildCollection.IsIndexValid(uIndex), "Out of range index (%u)", uIndex);
            Asura_ClientContainerInstance *pxChild = Asura_ClientContainerInstance::ConvertChild(m_xChildCollection[uIndex]);
            if (pxChild != NULL && pxChild->GetGraphColour(xCurrent, xMin, xMax, bGetFinalStateMinMax)) {
                bFound = true;
            }
        }
    }
    return bFound;
}







// match: 0x00EAB820
const Asura_ClientContainerInstance_Physics *Asura_ClientContainerInstance_Collection::FindPhysics() const
{
    const unsigned int uIndex = m_xCachedChildData.m_ucPhysics;

    if (uIndex != 255 && m_xChildCollection.IsIndexValid(uIndex)) {

        Asura_ClientContainerInstance *pxChild = ConvertChild(m_xChildCollection[uIndex]);
        if (pxChild != NULL && pxChild->GetClassification() == Asura_Container_Physics::s_uClassification) {

            return static_cast<const Asura_ClientContainerInstance_Physics *>(pxChild);
        }
    }
    return NULL;
}







// match: 0x00EAB8E0
const Asura_Container_Blueprint *Asura_ClientContainerInstance_Collection::FindBlueprint(unsigned int uBlueprintTypeHash, bool bIncludeDisabled) const
{
    const Asura_Container_Collection &xCollection = GetContainer();
    if (bIncludeDisabled) {
        return xCollection.FindBlueprintContainer(uBlueprintTypeHash);
    }
    unsigned int uFirst = 0;
    unsigned int uLast = 0;
    if (!xCollection.FindBlueprintIndices(uFirst, uLast) || m_xChildCollection.IsEmpty()) {
        return NULL;
    }
    for (unsigned int u = uFirst; u <= uLast; u++) {
        if (m_xChildCollection[u] != NULL && m_xChildCollection[u]->GetClassification() == Asura_Container_Blueprint::s_uClassification) {
            const Asura_ClientContainerInstance_Blueprint *const pxBPInstance = static_cast<const Asura_ClientContainerInstance_Blueprint *>(m_xChildCollection[u]);
            if (uBlueprintTypeHash == 0 || uBlueprintTypeHash == pxBPInstance->GetBlueprintTypeHash()) {
                const Asura_Container_Blueprint &xContainer = pxBPInstance->GetContainer();
                return &xContainer;
            }
        }
    }
    return NULL;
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

    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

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






// match: 0x00EABC10
bool Asura_ClientContainerInstance_Collection::GetBasePosOriForAttachment(const bool bUseCentreOfObject, Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation)
{
    const unsigned int uIndex = m_xCachedChildData.m_ucMeshAttach;

    if (uIndex != 255 && m_xChildCollection.IsIndexValid(uIndex)) {

        Asura_ClientContainerInstance *pxChild = ConvertChild(m_xChildCollection[uIndex]);
        if (pxChild != NULL && pxChild->GetClassification() == Asura_Container_Mesh::s_uClassification) {

            const Asura_ClientContainerInstance_Mesh *const pxMesh = static_cast<const Asura_ClientContainerInstance_Mesh *>(pxChild);
            return pxMesh->GetBasePosOriForAttachment(bUseCentreOfObject, xPosition, xOrientation);
        }
    }


    if (GetFlag(0x20000)) {


        SetFlag(0x40000);
        xPosition = bUseCentreOfObject ? m_xSharedPosition_Centre : m_xSharedPosition_Pivot;
        m_xSharedOrientQuat.ToMatrix(xOrientation);
        return true;
    }

    return false;
}







// match: 0x00EABD90
bool Asura_ClientContainerInstance_Collection::GetBasePosOriForAttachmentCache(Asura_Vector_3 &xPosition_Centre, Asura_Vector_3 &xPosition_Pivot, Asura_Quat &xOrientQuat) const
{
    const unsigned int uIndex = m_xCachedChildData.m_ucMeshAttach;

    if (uIndex != 255 && m_xChildCollection.IsIndexValid(uIndex)) {

        Asura_ClientContainerInstance *pxChild = ConvertChild(m_xChildCollection[uIndex]);
        if (pxChild != NULL && pxChild->GetClassification() == Asura_Container_Mesh::s_uClassification) {

            const Asura_ClientContainerInstance_Mesh *const pxMesh = static_cast<const Asura_ClientContainerInstance_Mesh *>(pxChild);
            return pxMesh->GetBasePosOriForAttachmentCache(xPosition_Centre, xPosition_Pivot, xOrientQuat);
        }
    }

    return false;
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




// match: 0x00EABF50
Asura_ClientContainerInstance_Mesh *Asura_ClientContainerInstance_Collection::FindSharedPhysicsMesh()
{
    const unsigned int uIndex = m_xCachedChildData.m_ucSharedPhysics;

    if (uIndex != 255 && m_xChildCollection.IsIndexValid(uIndex)) {

        Asura_ClientContainerInstance *pxChild = ConvertChild(m_xChildCollection[uIndex]);
        if (pxChild != NULL && pxChild->GetClassification() == Asura_Container_Mesh::s_uClassification) {

            Asura_ClientContainerInstance_Mesh *pxMesh = static_cast<Asura_ClientContainerInstance_Mesh *>(pxChild);
            return pxMesh;
        }
    }

    return NULL;
}




// match: 0x00EAC020
void Asura_ClientContainerInstance_Collection::Traverse(Asura_Container_ClientFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const
{
    xFunctor.Process(this);

    Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration();

    for (; xIterator.IsIterating() && !xFunctor.IsDone(); xIterator.Next()) {

        const Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();

        if (pxChildInstance != NULL && pxChildInstance->CanTraverse(xFlags)) {
            pxChildInstance->Traverse(xFunctor, xFlags);
        }
    }
}
// match: 0x00EAC1B0
void Asura_ClientContainerInstance_Collection::Traverse(Asura_Container_ClientFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags)
{
    xFunctor.Process(this);

    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating() && !xFunctor.IsDone(); xIterator.Next()) {

        Asura_ClientContainerInstance *pxChildInstance = xIterator.GetData();

        if (pxChildInstance != NULL && pxChildInstance->CanTraverse(xFlags)) {

            pxChildInstance->Traverse(xFunctor, xFlags);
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



// match: 0x00EAC5D0
unsigned int Asura_ClientContainerInstance_Collection::GetSharedMeshIndex() const
{

    if (m_xCachedChildData.m_ucSharedPhysics != 0xFF) {

        return m_xCachedChildData.m_ucSharedPhysics;

    } else if (m_xCachedChildData.m_ucMeshAttach != 0xFF) {

        return m_xCachedChildData.m_ucMeshAttach;
    }


    return 0xFFFFFFFF;
}



// match: 0x00EAC660
Asura_ClientContainerInstance *Asura_ClientContainerInstance_Collection::GetInstanceAttachedTo() const
{
    const unsigned int uIndex = GetSharedMeshIndex();


    if (m_xChildCollection.IsIndexValid(uIndex)) {

        return m_xChildCollection[uIndex];
    }

    return NULL;
}





// match: 0x00EAC6F0
void Asura_ClientContainerInstance_Collection::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{



    if (Asura_Container_System::GetDebugRenderInstanceStates()) {

        const unsigned int uTextColour = IsOff() ? 0xFFFF0000 : 0xFFFFFFFF;
        const unsigned int uNumEvents = m_xEventCacheCollection.GetSize();
        const unsigned int uNumInputs = m_xInputState.GetNumInputs();
        const unsigned int uTraversalFlags = m_xTraversalFlags.GetFlags();
        const unsigned int uTraversalClassificationBits = m_xTraversalFlags.GetClassificationBits();
        const Asura_ClientContainerInstance_Health *pxHealthInstance = FindHealth(false);
        const float fHealthPercentage = pxHealthInstance == NULL ? 100.0f : pxHealthInstance->GetHealthPercent();
        const Asura_Container_Collection &xCollection = GetContainer();
        const Asura_ContainerStateMachine &xStateMachine = xCollection.GetStateMachine();


        if (uNumEvents > 0) {

            Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uTextColour, "+ %08X - Collection (%d input(s), %d event(s), Trv: %08X/%08X)", m_uUniqueID, uNumInputs, uNumEvents, uTraversalFlags, uTraversalClassificationBits);

        } else {

            Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uTextColour, "+ %08X - Collection (%d input(s), Trv: %08X/%08X)", m_uUniqueID, uNumInputs, uTraversalFlags, uTraversalClassificationBits);
        }
        xTextPosition[1] += 14.0f;


        xTextPosition[0] += g_fDebugIndent_Instance;


        if (uNumInputs == 1) {


            Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, uTextColour, "> I/P State = %08X, O/P State = %08X", m_xInputState.GetStateHash(0), xStateMachine.GetDamageOverrideState(m_xInputState, fHealthPercentage, 0));
            xTextPosition[1] += 14.0f;

        } else {

            Asura_Vector_2 xTextPositionInputState(xTextPosition);
            Asura_Vector_2 xTextPositionOutputState(xTextPosition[0], xTextPosition[1] + 14.0f);


            Asura_Primitive_Render::DrawTextScreenAbs(xTextPositionInputState, uTextColour, "> I/P State(s) = %08X", m_xInputState.GetStateHash(0));
            Asura_Primitive_Render::DrawTextScreenAbs(xTextPositionOutputState, uTextColour, "> O/P State(s) = %08X", xStateMachine.GetDamageOverrideState(m_xInputState, fHealthPercentage, 0));
            xTextPositionInputState[0] += 294.0f;
            xTextPositionOutputState[0] += 294.0f;

            for (unsigned int u = 1; u < uNumInputs; u++) {

                Asura_Primitive_Render::DrawTextScreenAbs(xTextPositionInputState, uTextColour, ", %08X", m_xInputState.GetStateHash(u));
                Asura_Primitive_Render::DrawTextScreenAbs(xTextPositionOutputState, uTextColour, ", %08X", xStateMachine.GetDamageOverrideState(m_xInputState, fHealthPercentage, u));
                xTextPositionInputState[0] += 140.0f;
                xTextPositionOutputState[0] += 140.0f;
            }
            xTextPosition[1] += 28.0f;
        }
    }




    if (m_bRenderAABBValid) {

        Asura_Primitive_Render::DrawBoundingBoxWorld(m_xRenderAABB, Asura_Maths::ZeroVector3, Asura_Maths::IdentityQuat, 0x8000FF00);
    }


    for (Asura_ConstIterator_RandomAccess<Asura_Collection_Vector<Asura_ClientContainerInstance *> > xIterator = m_xChildCollection.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        const Asura_ClientContainerInstance *pxInstance = xIterator.GetData();


        if (pxInstance != NULL && (!IsOff() || Asura_Container_System::GetDebugRenderOffInstances())) {


            pxInstance->DebugRender(uDepthLeftToDisplay, xTextPosition);
        }
    }


    if (Asura_Container_System::GetDebugRenderInstanceStates()) {


        xTextPosition[0] -= g_fDebugIndent_Instance;
    }









}







// match: 0x00EACEF0
void Asura_ClientContainerInstance_Collection::CachedAnimTimers::Reset()
{
    m_xList.Clear();
}





// match: 0x00EACF40
bool Asura_ClientContainerInstance_Collection::CachedAnimTimers::GetAnimTimer(unsigned int uAnimHash, unsigned int uMeshGroupHash, float &fTimer) const
{
    Asura_ListElt<MeshGroupAnimData> *pxNode = m_xList.FindByGuid(uMeshGroupHash);
    if (pxNode != NULL && pxNode->Data().m_uAnimHash == uAnimHash) {

        fTimer = pxNode->Data().m_fParametricTimer;
        return true;
    }
    return false;
}



// match: 0x00EACFD0
const Asura_ClientContainerInstance_Collection::MeshGroupAnimData *Asura_ClientContainerInstance_Collection::CachedAnimTimers::GetMeshGroup(unsigned int uMeshGroupHash) const
{
    Asura_ListElt<Asura_ClientContainerInstance_Collection::MeshGroupAnimData> *pxNode = m_xList.FindByGuid(uMeshGroupHash);
    if (pxNode != NULL) {

        return &pxNode->Data();
    }
    return NULL;
}





// match: 0x00EAD040
bool Asura_ClientContainerInstance_Collection::CachedAnimTimers::StoreAnimTimer(unsigned int uAnimHash, unsigned int uMeshGroupHash, float fTimer, int iAnimFlags)
{
    Asura_ListElt<Asura_ClientContainerInstance_Collection::MeshGroupAnimData> *pxNode = m_xList.FindByGuid(uMeshGroupHash);
    if (pxNode == NULL) {
        Asura_ClientContainerInstance_Collection::MeshGroupAnimData xTemp;
        pxNode = m_xList.Push_Front(xTemp);
    }
    if (pxNode != NULL) {
        pxNode->Data().m_uAnimHash = uAnimHash;
        pxNode->Data().m_uMeshGroupHash = uMeshGroupHash;
        pxNode->Data().m_fParametricTimer = fTimer;
        pxNode->Data().m_iAnimFlags = iAnimFlags;
        return true;
    }
    return false;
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



// match: 0x00EAD840
void Asura_ClientContainerInstance_Attachment::RefreshTraversalFlags()
{
    const unsigned int uInitialFlags = 2u;


    ResetTraversalFlags(AsuraContainerClass_Attachment, uInitialFlags);


    if (m_pxChild != NULL) {

        MergeTraversalFlags(m_pxChild->GetTraversalFlags());
    }
}




// match: 0x00EAD8C0
bool Asura_ClientContainerInstance_Attachment::ChangeState(const Asura_Container_InputState &xInputState)
{
    bool bStateChanged = false;
    UnlinkFromParent();
    if (m_pxChild == NULL && !IsForcedOff() && GetMarkerPointHash()) {
        CreateChild();
        if (m_pxChild != NULL) {
            bStateChanged = true;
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
    } else {
        return false;
    }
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
    Asura_Vector_3 xNewPos;
    Asura_Matrix_3x3 xNewOri;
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
// stop: relocation CRC only: bytes identical; the scope numbers of both asserts' ucIgnore are one higher in the target, source of the extra scope not found
void Asura_ClientContainerInstance_Attachment::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);
    {
        ResetFlag(16);
        ResetFlag(64);

        ASURA_ASSERT(m_pxParentMeshForMarker==0, "Parent mesh should have been cleared before calling Initialise.");

        bool bAttachedToMarkerOrPhysics = false;

        if (m_pxChild != NULL) {

            const unsigned int uMarkerHash = GetMarkerPointHash();
            if (uMarkerHash != 0) {


                if (pxParentCollection != NULL) {

                    const bool bFound = pxParentCollection->FindMarkerPoint(this);






                    const bool bOk = bFound || IsDisabled();


                    ASURA_ASSERTF(bOk, "Couldn't find container attachment marker point (0x%08x) for entity %u, attachment 0x%08X.", uMarkerHash, GetOwnerGuid(), GetContainerHash());


                    if (bFound) {

                        SetFlag(1);
                        m_pxChild->SetAttachedToMarkerPoint();
                        bAttachedToMarkerOrPhysics = true;

                    } else {



                        DeleteChild();
                    }

                }
            } else if (ShouldAttachToPhysicsObject()) {

                SetFlag(1);
                m_pxChild->SetAttachedToMarkerPoint();
                bAttachedToMarkerOrPhysics = true;
            }
        }

        if (m_pxChild != NULL) {


            m_pxChild->SetUniqueID(GetUniqueID());
            m_pxChild->Initialise(pxParentCollection, xData);




            if (!bAttachedToMarkerOrPhysics && m_pxChild->GetClassification() != Asura_Container_Collection::s_uClassification) {

                if (m_pxChild->GetFlag(16)) {

                    SetFlag(16);
                }
                if (m_pxChild->GetFlag(64)) {

                    SetFlag(64);
                }
            }
        }


        Asura_ClientContainerInstance_Attachment::RefreshTraversalFlags();
    }
    EndInitialisation();
}







// match: 0x00EAE670
// stop: relocation CRC only: bytes identical; the scope numbers of both asserts' ucIgnore are one higher in the target, source of the extra scope not found
bool Asura_ClientContainerInstance_Attachment::ApplyOffset(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOri, Asura_Vector_3 &xNewPosition, Asura_Matrix_3x3 &xNewOri) const
{
    const Asura_Container_Attachment &xContainer = GetContainer();
    bool bFailed = false;
    const Asura_ClientContainerInstance_Mesh *const pxMesh = GetParentMeshForMarker();
    if (pxMesh != NULL || xContainer.ShouldAttachToPhysicsObject()) {


        if (xContainer.HasOffset()) {

            Asura_Vector_3 xMarkerPos;
            Asura_Matrix_3x3 xMarkerOri;

            const bool bOk = GetBasePosOriForAttachment(xMarkerPos, xMarkerOri);
            if (bOk) {


                xContainer.ApplyOffset(xMarkerPos, xMarkerOri, xNewPosition, xNewOri);
                return true;
            }

        } else {

            const bool bOk = GetBasePosOriForAttachment(xNewPosition, xNewOri);
            if (bOk) {

                return true;
            }
        }


        bFailed = true;


        {
            const unsigned int uContainerHash = xContainer.GetHash();
            const unsigned int uMarkerPointHash = xContainer.GetMarkerPointHash();
            const unsigned int uGuid = GetOwnerGuid();



            const bool bChildDisabled = m_pxChild == NULL || m_pxChild->IsDisabled();












            if (!bChildDisabled) {

                ASURA_ASSERTF(pxMesh == NULL, "Failed to get marker (0x%08X) location for GUID %d, unique-ID %d (container 0x%08X)", uMarkerPointHash, uGuid, m_uUniqueID, uContainerHash);
                ASURA_ASSERTF(!xContainer.ShouldAttachToPhysicsObject(), "Failed to find shared dynamic physics object for GUID %d, unique-ID %d (container 0x%08X)", uGuid, m_uUniqueID, uContainerHash);
            }
        }
    }



    if (!bFailed && xContainer.HasOffset()) {


        xContainer.ApplyOffset(xPosition, xOri, xNewPosition, xNewOri);

    } else {



        xNewPosition = xPosition;
        xNewOri = xOri;
    }

    return !bFailed;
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
    } else {
        return NULL;
    }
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
    } else {
        return pxFoundInstance;
    }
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
    } else if (m_pxParentMeshForMarker != NULL) {
        Asura_Animation *const pxAnim = m_pxParentMeshForMarker->GetAnimation();





        ASURA_ASSERT(pxAnim, "Null animation pointer");
        if (pxAnim != NULL) {
            return pxAnim->GetMarkerLocation(GetMarkerIndex(), 0, &xPosition, &xOrientation, true);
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
    } else {
        return false;
    }
}








// match: 0x00EAF2D0
void Asura_ClientContainerInstance_Attachment::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{

    DebugRender_Default(xTextPosition, "Attachment");
    if (Asura_Container_System::GetDebugRenderInstanceStates()) {

        xTextPosition[0] += g_fDebugIndent_Instance;
    }


    if (m_pxChild != NULL) {

        m_pxChild->DebugRender(uDepthLeftToDisplay, xTextPosition);
    }


    if (Asura_Container_System::GetDebugRenderInstanceStates()) {


        xTextPosition[0] -= g_fDebugIndent_Instance;
    }








}





// match: 0x00EAF3F0
void Asura_ClientContainerInstance_Attachment::Traverse(Asura_Container_ClientFunctor &xFunctor, const Asura_ContainerTraversalFlags &xFlags) const
{
    xFunctor.Process(this);
    if (m_pxChild != NULL && !xFunctor.IsDone() && m_pxChild->CanTraverse(xFlags)) {

        m_pxChild->Traverse(xFunctor, xFlags);
    }
}


// match: 0x00EAF4C0
void Asura_ClientContainerInstance_Attachment::Traverse(Asura_Container_ClientFunctor_NonConst &xFunctor, const Asura_ContainerTraversalFlags &xFlags)
{
    xFunctor.Process(this);
    if (m_pxChild != NULL && !xFunctor.IsDone() && m_pxChild->CanTraverse(xFlags)) {

        m_pxChild->Traverse(xFunctor, xFlags);
    }
}
// vtable: 0x0195BD10
class Asura_PFX_Effect_PostCreateFunctor_Container : public Asura_PFX_Effect_PostCreateFunctor {
public:
    Asura_PFX_Effect_PostCreateFunctor_Container(const Asura_Entity_PFX_Effect_Data &xData, const unsigned int uOwnerGuid);
    virtual void PostCreate(Asura_PFX_Effect *pxEffect);
private:
    /* 0x0004 */ const Asura_Entity_PFX_Effect_Data &m_xData;
    /* 0x0008 */ unsigned int m_uOwnerGuid;
};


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
    const bool bImmediate = Asura_Container_System::IsDoingStateChange() == false;
    StopEffect(bImmediate);
}






// match: 0x00EAFA60
Asura_PFX_Effect_PostCreateFunctor_Container::Asura_PFX_Effect_PostCreateFunctor_Container(const Asura_Entity_PFX_Effect_Data &xData, const unsigned int uOwnerGuid)
    : m_xData(xData), m_uOwnerGuid(uOwnerGuid)
{ }
// match: 0x00EAFAE0
void Asura_PFX_Effect_PostCreateFunctor_Container::PostCreate(Asura_PFX_Effect *pxEffect)
{
    const Asura_ClientEntity_Container *pxEntity = Asura_ClientEntity_Container::FindEntity(m_uOwnerGuid);
    if (pxEntity != NULL) {

        pxEffect->SetCollisionPlane(pxEntity->GetPFXCollisionPlaneNormal(), pxEntity->GetPFXCollisionPlaneOffset());
    }
    if (m_xData.m_bSkyboxEffect) {

        pxEffect->SetRenderType(ASURA_PFX_RENDER_SKYBOX);

    } else if (m_xData.m_bWaterDistorterEffect) {

        pxEffect->SetRenderType(ASURA_PFX_RENDER_WATER_DISTORTER);
    }
    if (m_xData.m_bUsesSpline) {

        pxEffect->SetSpline(m_xData.m_pxSpline, false);
    }
}









// match: 0x00EAF780
void Asura_ClientContainerInstance_PFX::StartEffect(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    const bool bEnabled = IsEnabled();
    if (m_uEffectID != 0u) {
        StopEffect(true);
    }
    if (bEnabled) {
        const Asura_Container_PFX &xContainer = GetContainer();
        const Asura_Entity_PFX_Effect_Data &xData = xContainer.GetPFXData();
        const unsigned int uEffectTemplateHash = xData.m_uEffectTemplateHash;
        if (uEffectTemplateHash != 0u) {
            const unsigned int uOwnerGuid = GetOwnerGuid();
            const bool bPointSource = xData.m_xSourceVolume.m_eType == ASURA_PFX_VOLUME_POINT;
            const Asura_PFX_Volume *pxVolOverride = bPointSource ? NULL : &xData.m_xSourceVolume;
            Asura_PFX_Effect_PostCreateFunctor_Container xFunctor(xData, uOwnerGuid);
            m_uEffectID = Asura_PFX_Effect::Create(xPosition, xOrientation, uEffectTemplateHash, pxVolOverride, 15, uOwnerGuid, &xFunctor);
            if (m_uEffectID == 0u) {













                ASURA_ASSERTF(false, "Failed to create PFX effect (0x%08x) for container entity %d", uEffectTemplateHash, GetOwnerGuid());
            } else {
                if (!GetFlag(4)) {
                    SetStrobe(false);
                }
                RegisterEvent_OnTick();
            }
        }
    }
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
        if (xContainer.IsUsingStrobe() && Asura_PFX_System::DoesEffectExist(m_uEffectID)) {
            Asura_PFX_System::SetEffectInvisibleByAttachment(m_uEffectID, bStrobeOn == false);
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
    switch (uContextHash) {
    case 0xF6681123: {


        const Asura_Container_PFX &xContainer = GetContainer();
        const Asura_Entity_PFX_Effect_Data &xData = xContainer.GetPFXData();


        StartEffect(m_xCachedPosition, m_xCachedOrientation);


        if (xData.m_fMaxRetriggerTime > 0.0f) {

            const float fDuration = Asura_Random::GetFloat(xData.m_fMinRetriggerTime, xData.m_fMaxRetriggerTime);


            RegisterEvent_OnTimerExpired(fDuration, 0xF6681123);
        }
        break;
    }
    default: {


        Asura_ClientContainerInstance::OnTimerExpired(uContextHash);
    } break;
    }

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

            Asura_Corona_System::SetFlag_Hidden(m_iCoronaHandle, bStrobeOn == false);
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
        Asura_Corona_System::SetRadius(m_iCoronaHandle, xContainer.GetRadius());
        Asura_Corona_System::SetVolumetricDepthScale(m_iCoronaHandle, xContainer.GetDepth());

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
                xColour *= xOutput.m_fIntensity;
            }
            if (xParam.IsUsingGraphColour()) {
                xColour.m_fR *= xOutput.m_xColour.m_fR;
                xColour.m_fG *= xOutput.m_xColour.m_fG;
                xColour.m_fB *= xOutput.m_xColour.m_fB;
            }
            xCorona.SetColour(xColour);
        }
    } else {














        ASURA_ASSERT(false, "Shouldn't be calling \"UpdateFromGraphColour()\" since the corona doesn't use it.");
    }
}



// match: 0x00EB1320
void Asura_ClientContainerInstance_Corona::CreateCorona()
{
    const int iHandle = Asura_Corona_System::CreateCorona();
    Asura_Corona *pxCorona = Asura_Corona_System::GetCoronaPointer(iHandle);

    if (pxCorona == NULL)
    {
        ASURA_ASSERT(0, "Failed to create corona");
    }
    else
    {
        const Asura_Container_Corona_Param &xParam = GetParam();


        m_iCoronaHandle = iHandle;


        if (xParam.IsUsingGraph()) {

            delete m_pxPreRenderFunctor;
            m_pxPreRenderFunctor = new PreRenderFunctor(*this);
            pxCorona->SetPreRenderFunctor(m_pxPreRenderFunctor);
        }
    }
}



// match: 0x00EB17A0
void Asura_ClientContainerInstance_Corona::DestroyCorona()
{
    Asura_Corona_System::DestroyCorona(m_iCoronaHandle);
    m_iCoronaHandle = -1;

    delete m_pxPreRenderFunctor;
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




// match: 0x00EB1AF0
void Asura_ClientContainerInstance_Corona::PreRenderFunctor::Execute(Asura_Corona &xCorona)
{
    Asura_ClientContainerInstance *pxInstance = m_xIdentifier.GetInstance();

    if (pxInstance != NULL && pxInstance->GetClassification() == Asura_Container_Corona::s_uClassification) {

        Asura_ClientContainerInstance_Corona *pxCoronaInstance = static_cast<Asura_ClientContainerInstance_Corona *>(pxInstance);

        pxCoronaInstance->UpdateFromGraphColour(xCorona);
    }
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



// match: 0x00EB21D0
void Asura_ClientContainerInstance_LightShaft::UpdateLightShaft(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (m_pxLightShaft != NULL) {
        const Asura_Container_LightShaft &xLightShaft = GetContainer();
        const Asura_Container_LightShaft_Param &xParam = xLightShaft.GetParam();
        for (unsigned int u = 0; u < 2; u++) {
            m_pxLightShaft->m_afDistances[u] = xParam.m_afDistance[u];
            m_pxLightShaft->m_afRadii[u] = xParam.m_afRadius[u];
            m_pxLightShaft->m_axColours[u] = xParam.m_axColour[u];
        }
        for (unsigned int u = 0; u < 2; u++) {
            const int iTex = Asura_Texture_Management::GetIndexFromHashID(xParam.m_auTextureHash[u]);
            m_pxLightShaft->m_aiTextureIndices[u] = static_cast<ASURA_TEXTURE_ID>(iTex);
            m_pxLightShaft->m_afTextureScrollRates[u] = xParam.m_afTextureScrollRate[u];
            m_pxLightShaft->m_afTextureUScales[u] = xParam.m_afTextureUScale[u];
        }
        m_pxLightShaft->m_fDistFadeRange = xParam.m_fDistFadeRange;
        m_pxLightShaft->m_fDistFadeStart = xParam.m_fDistFadeStart;
        m_pxLightShaft->m_fCloseFadeRange = xParam.m_fCloseFadeRange;
        m_pxLightShaft->m_fCloseFadeStart = xParam.m_fCloseFadeStart;
        const Asura_Container_Corona_Param &xCoronaParam = xParam.m_xCoronaParam;
        const int iTex = Asura_Texture_Management::GetIndexFromHashID(xCoronaParam.m_uCoronaTextureHash);
        m_pxLightShaft->m_iCoronaTextureIndex = static_cast<ASURA_TEXTURE_ID>(iTex);
        m_pxLightShaft->m_fCoronaAngleRange = xParam.m_fCoronaAngleRange;
        m_pxLightShaft->m_fCoronaSize = xCoronaParam.m_fCoronaSize;
        m_pxLightShaft->m_fCoronaDepth = xCoronaParam.m_fCoronaDepth;
        m_pxLightShaft->m_xCoronaColour = xCoronaParam.m_xCoronaColour;
        UpdatePosition(xPosition, xOrientation);
        if (!GetFlag(4)) {
            SetStrobe(false);
        }
    }
}



















// match: 0x00EB2490
void Asura_ClientContainerInstance_LightShaft::UpdateFromGraphColour(Asura_LightShaft &xLightShaft)
{
    const Asura_Container_Corona_Param &xCoronaParam = GetCoronaParam();

    ASURA_ASSERT((&xLightShaft == m_pxLightShaft), "UpdateFromGraphColour(): Mismatch between light-shaft pointers.");
    if (xCoronaParam.IsUsingGraph()) {
        Asura_Container_GraphColour_Output xOutput;
        if (GetGraphColourFromCollection(xOutput)) {
            const float fIntensity = xCoronaParam.IsUsingGraphFlicker() ? xOutput.m_fIntensity : 1.0f;
            Asura_RGBA xColour(fIntensity, fIntensity, fIntensity, 1.0f);
            if (xCoronaParam.IsUsingGraphColour()) {
                xColour.m_fR *= xOutput.m_xColour.m_fR;
                xColour.m_fG *= xOutput.m_xColour.m_fG;
                xColour.m_fB *= xOutput.m_xColour.m_fB;
            }
            xLightShaft.SetInheritedColour(xColour);
            if (xLightShaft.m_iCoronaTextureIndex > 0) {
                xColour.m_fR *= xCoronaParam.m_xCoronaColour.m_fR;
                xColour.m_fG *= xCoronaParam.m_xCoronaColour.m_fG;
                xColour.m_fB *= xCoronaParam.m_xCoronaColour.m_fB;
                xLightShaft.m_xCoronaColour = xColour;
            }
        }
    } else {
















        ASURA_ASSERT(false, "Shouldn't be calling \"UpdateFromGraphColour()\" since the light-shaft doesn't use it.");
    }
}




// match: 0x00EB2790
void Asura_ClientContainerInstance_LightShaft::UpdatePosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (m_pxLightShaft != NULL) {


        bool bMoved = false;
        if (!xPosition.ApproximatelyEquals(m_pxLightShaft->m_xPos, 0.000001f)) {

            m_pxLightShaft->m_xPos = xPosition;
            bMoved = true;
        }

        if (bMoved || !xOrientation.ApproximatelyEquals(m_pxLightShaft->m_xOrient, 0.000001f)) {

            m_pxLightShaft->m_xOrient = xOrientation;
            bMoved = true;
        }

        if (bMoved) {

            m_pxLightShaft->UpdateBoundingBox();
        }
    }
}



// match: 0x00EB28A0
void Asura_ClientContainerInstance_LightShaft::CreateLightShaft()
{
    Asura_LightShaft_System::DestroyLightShaft(m_pxLightShaft);
    m_pxLightShaft = Asura_LightShaft_System::CreateLightShaft();

    if (m_pxLightShaft == NULL)
    {
        ASURA_ASSERT(0, "Failed to create light shaft");
    }
    else
    {
        const Asura_Container_Corona_Param &xParam = GetCoronaParam();


        m_pxLightShaft->m_xBB.SetToPoint(Asura_Maths::ZeroVector3);
        m_pxLightShaft->SetEnable(true);


        if (xParam.IsUsingGraph()) {

            delete m_pxPreRenderFunctor;
            m_pxPreRenderFunctor = new PreRenderFunctor(*this);
            m_pxLightShaft->SetPreRenderFunctor(m_pxPreRenderFunctor);
        }
    }
}



// match: 0x00EB2D40
void Asura_ClientContainerInstance_LightShaft::DestroyLightShaft()
{
    Asura_LightShaft_System::DestroyLightShaft(m_pxLightShaft);
    m_pxLightShaft = NULL;

    delete m_pxPreRenderFunctor;
    m_pxPreRenderFunctor = NULL;
}




// match: 0x00EB2E20
void Asura_ClientContainerInstance_LightShaft::PreRenderFunctor::Execute(Asura_LightShaft &xLightShaft)
{
    Asura_ClientContainerInstance *pxInstance = m_xIdentifier.GetInstance();

    if (pxInstance != NULL && pxInstance->GetClassification() == Asura_Container_LightShaft::s_uClassification) {

        Asura_ClientContainerInstance_LightShaft *pxLightShaftInstance = static_cast<Asura_ClientContainerInstance_LightShaft *>(pxInstance);

        pxLightShaftInstance->UpdateFromGraphColour(xLightShaft);
    }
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



// match: 0x00EB3530
void Asura_ClientContainerInstance_Projector::UpdateProjector(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (m_pxProjector != NULL) {
        const Asura_Container_Projector_Param &xParam = GetParam();
        m_pxProjector->m_iTextureIndex = Asura_Texture_Management::GetIndexFromHashID(xParam.m_uTextureHash);
        m_pxProjector->m_iDetailTextureIndex = Asura_Texture_Management::GetIndexFromHashID(xParam.m_uDetailTextureHash);
        m_pxProjector->m_fFoV = xParam.m_fFoV;
        m_pxProjector->m_fMinRange = xParam.m_fMinRange;
        m_pxProjector->m_fMaxRange = xParam.m_fMaxRange;
        m_pxProjector->m_fScale = xParam.m_fParallelScale;
        m_pxProjector->m_fIntensity = 1.0f;
        m_pxProjector->m_afRGB[0] = xParam.m_afRGB[0];
        m_pxProjector->m_afRGB[1] = xParam.m_afRGB[1];
        m_pxProjector->m_afRGB[2] = xParam.m_afRGB[2];
        if (xParam.m_fFalloffInnerRatio >= 0.99f) {
            m_pxProjector->m_fFalloffScale = 100.0f;
        } else {
            m_pxProjector->m_fFalloffScale = 1.0f / (1.0f - xParam.m_fFalloffInnerRatio);
        }
        m_pxProjector->m_fFalloffPower = xParam.m_fFalloffPower;
        m_pxProjector->m_fUScrollSpeed = xParam.m_fUScrollSpeed;
        m_pxProjector->m_fVScrollSpeed = xParam.m_fVScrollSpeed;
        m_pxProjector->m_fUScrollRange = xParam.m_fUScrollRange;
        m_pxProjector->m_fVScrollRange = xParam.m_fVScrollRange;
        m_pxProjector->m_fDetailTextureScaleX = xParam.m_fDetailTextureScaleX;
        m_pxProjector->m_fDetailTextureScaleY = xParam.m_fDetailTextureScaleY;
        m_pxProjector->m_fUVAspect = xParam.m_fUVAspect;
        const unsigned int uFlags = xParam.m_uFlags;
        m_pxProjector->m_bIsSpotlight = (uFlags & 2) != 0;
        const bool bParallel = (uFlags & 0x100) != 0;
        m_pxProjector->m_bIsDirectional = bParallel;
        if (m_pxProjector->m_bIsSpotlight) {
            m_pxProjector->SetAngularFalloff(xParam.m_fInnerFoV, xParam.m_fFoV);
        } else {
            m_pxProjector->m_fAngularFalloffOffset = 0.0f;
            m_pxProjector->m_fAngularFalloffScale = 1.0f;
        }
        m_pxProjector->m_fDistanceFadeDist = xParam.m_fDistFadeRange;
        m_pxProjector->m_fDistanceFadeStart = xParam.m_fDistFadeStart;
        m_pxProjector->SetShadowParameters(GetShadowParam());
        m_pxProjector->m_xPosition = xPosition;
        m_pxProjector->m_xOrient = xOrientation;
        m_pxProjector->UpdateVertices();
        if (!GetFlag(4)) {
            SetStrobe(false);
        }
    }
}







































// match: 0x00EB3930
void Asura_ClientContainerInstance_Projector::UpdateFromGraphColour(Asura_Photon &xProjector)
{
    const Asura_Container_Projector_Param &xParam = GetParam();

    ASURA_ASSERT((&xProjector == m_pxProjector), "UpdateFromGraphColour(): Mismatch between projector pointers.");
    if (xParam.IsUsingGraph()) {
        Asura_Container_GraphColour_Output xOutput;
        if (GetGraphColourFromCollection(xOutput)) {
            if (xParam.IsUsingGraphColour()) {
                Asura_RGBA xColour(xParam.m_afRGB[0], xParam.m_afRGB[1], xParam.m_afRGB[2], 1.0f);
                xColour.m_fR *= xOutput.m_xColour.m_fR;
                xColour.m_fG *= xOutput.m_xColour.m_fG;
                xColour.m_fB *= xOutput.m_xColour.m_fB;
                xProjector.SetColours(xColour.m_fR, xColour.m_fG, xColour.m_fB);
            }
            if (xParam.IsUsingGraphFlicker()) {
                xProjector.SetIntensity(xOutput.m_fIntensity);
            }
            if (xParam.IsUsingGraphRange()) {
                const float fScale = xOutput.m_xColour.m_fA;
                const float fNewFoV = Asura_Maths::ClampToRange<float>(xParam.m_fFoV * fScale, 0.0f, Asura_Maths::DegToRad(150.0f));
                const float fTolerance = 0.001f;
                if (Asura_Maths::Abs(m_pxProjector->m_fFoV - fNewFoV) > fTolerance) {
                    xProjector.m_fFoV = fNewFoV;
                    if (xProjector.m_bIsSpotlight) {
                        xProjector.SetAngularFalloff(xParam.m_fInnerFoV * fScale, fNewFoV);
                    }
                    xProjector.UpdateVertices();
                }
            }
        }
    } else {






















        ASURA_ASSERT(false, "Shouldn't be calling \"UpdateFromGraphColour()\" since the projector doesn't use it.");
    }
}




// match: 0x00EB3F10
void Asura_ClientContainerInstance_Projector::UpdatePosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (m_pxProjector != NULL) {


        bool bMoved = false;
        if (!xPosition.ApproximatelyEquals(m_pxProjector->m_xPosition, 0.000001f)) {

            m_pxProjector->m_xPosition = xPosition;
            bMoved = true;
        }

        if (bMoved || !xOrientation.ApproximatelyEquals(m_pxProjector->m_xOrient, 0.000001f)) {

            m_pxProjector->m_xOrient = xOrientation;
            bMoved = true;
        }

        if (bMoved) {

            m_pxProjector->UpdateVertices();
        }
    }
}



// match: 0x00EB4020
void Asura_ClientContainerInstance_Projector::CreateProjector()
{
    Asura_Photon_System::DestroyPhoton(m_pxProjector);
    m_pxProjector = Asura_Photon_System::CreatePhoton();

    if (m_pxProjector == NULL)
    {
        ASURA_ASSERT(0, "Failed to create projector");
    }
    else
    {
        m_pxProjector->SetIsProjector(true);

        const Asura_Container_Projector_Param &xParam = GetParam();


        if (xParam.IsUsingGraph()) {

            delete m_pxPreRenderFunctor;
            m_pxPreRenderFunctor = new PreRenderFunctor(*this);
            m_pxProjector->SetPreRenderFunctor(m_pxPreRenderFunctor);
        }
    }
}



// match: 0x00EB4520
void Asura_ClientContainerInstance_Projector::DestroyProjector()
{
    Asura_Photon_System::DestroyPhoton(m_pxProjector);
    m_pxProjector = NULL;

    delete m_pxPreRenderFunctor;
    m_pxPreRenderFunctor = NULL;
}



// match: 0x00EB4600
void Asura_ClientContainerInstance_Projector::PreRenderFunctor::Execute(Asura_Photon &xProjector)
{
    Asura_ClientContainerInstance *pxInstance = m_xIdentifier.GetInstance();

    if (pxInstance != NULL && pxInstance->GetClassification() == Asura_Container_Projector::s_uClassification) {

        Asura_ClientContainerInstance_Projector *pxProjectorInstance = static_cast<Asura_ClientContainerInstance_Projector *>(pxInstance);

        pxProjectorInstance->UpdateFromGraphColour(xProjector);
    }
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
    if (m_pxPhoton != NULL) {
        const Asura_Container_Photon_Param &xParam = GetParam();
        m_pxPhoton->SetAsActive(true);
        m_pxPhoton->SetIsDirectional(false);
        m_pxPhoton->SetColours(xParam.m_afRGB[0], xParam.m_afRGB[1], xParam.m_afRGB[2]);
        m_pxPhoton->SetRange(0.0f, xParam.m_fPhotonRange);
        const bool bUseLightVolume = xParam.IsUsingLightVolume();
        m_pxPhoton->SetCustomLightVolumeEnable(bUseLightVolume);
        if (bUseLightVolume) {
            Asura_Bounding_Box xBB = xParam.m_xLightVolume;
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
        if (xParam.m_fFalloffInnerRatio >= 0.99f) {
            m_pxPhoton->SetFalloffScale(100.0f);
        } else {
            m_pxPhoton->SetFalloffScale(1.0f / (1.0f - xParam.m_fFalloffInnerRatio));
        }
        m_pxPhoton->SetDistanceFade(true, xParam.m_fDistFadeStart, xParam.m_fDistFadeRange);
        m_pxPhoton->SetShadowParameters(GetShadowParam());
        m_pxPhoton->SetPosition(xPosition);
        m_pxPhoton->SetOrientation(xOrientation);
        if (!GetFlag(4)) {
            SetStrobe(false);
        }
    }
}







































// match: 0x00EB5160
void Asura_ClientContainerInstance_Photon::UpdateFromGraphColour(Asura_Photon &xPhoton)
{
    const Asura_Container_Photon_Param &xParam = GetParam();

    ASURA_ASSERT((&xPhoton == m_pxPhoton), "UpdateFromGraphColour(): Mismatch between photon pointers.");
    if (xParam.IsUsingGraph()) {
        Asura_Container_GraphColour_Output xOutput;
        if (GetGraphColourFromCollection(xOutput)) {
            if (xParam.IsUsingGraphRange()) {
                xPhoton.SetRange(0.0f, xParam.m_fPhotonRange * xOutput.m_xColour.m_fA);
            }
            if (xParam.IsUsingGraphColour() || xParam.IsUsingGraphFlicker()) {
                Asura_RGBA xColour(xParam.m_afRGB[0], xParam.m_afRGB[1], xParam.m_afRGB[2], 1.0f);
                if (xParam.IsUsingGraphFlicker()) {
                    xColour *= xOutput.m_fIntensity;
                }
                if (xParam.IsUsingGraphColour()) {
                    xColour.m_fR *= xOutput.m_xColour.m_fR;
                    xColour.m_fG *= xOutput.m_xColour.m_fG;
                    xColour.m_fB *= xOutput.m_xColour.m_fB;
                }
                xPhoton.SetColours(xColour.m_fR, xColour.m_fG, xColour.m_fB);
            }
        }
    } else {


















        ASURA_ASSERT(false, "Shouldn't be calling \"UpdateFromGraphColour()\" since the photon doesn't use it.");
    }
}




// match: 0x00EB5590
void Asura_ClientContainerInstance_Photon::UpdatePosition(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation)
{
    if (m_pxPhoton != NULL) {

        const bool bMoved = xPosition.ApproximatelyEquals(m_pxPhoton->GetPosition(), 0.000001f) == false;
        if (bMoved) {

            m_pxPhoton->SetPosition(xPosition);
        }
        const bool bRotated = xOrientation.ApproximatelyEquals(m_pxPhoton->GetOrientation(), 0.000001f) == false;
        if (bRotated) {

            m_pxPhoton->SetOrientation(xOrientation);
        }

        const Asura_Container_Photon_Param &xParam = GetParam();
        if (xParam.IsUsingLightVolume()) {

            if (bMoved) {

                Asura_Bounding_Box xBB = xParam.m_xLightVolume;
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

    if (m_pxPhoton == NULL)
    {
        ASURA_ASSERT(0, "Failed to create photon");
    }
    else
    {
        const Asura_Container_Photon_Param &xParam = GetParam();


        if (xParam.IsUsingGraph()) {

            delete m_pxPreRenderFunctor;
            m_pxPreRenderFunctor = new PreRenderFunctor(*this);
            m_pxPhoton->SetPreRenderFunctor(m_pxPreRenderFunctor);
        }
    }
}



// match: 0x00EB5AD0
void Asura_ClientContainerInstance_Photon::DestroyPhoton()
{
    Asura_Photon_System::DestroyPhoton(m_pxPhoton);
    m_pxPhoton = NULL;

    delete m_pxPreRenderFunctor;
    m_pxPreRenderFunctor = NULL;
}



// match: 0x00EB5BB0
void Asura_ClientContainerInstance_Photon::PreRenderFunctor::Execute(Asura_Photon &xPhoton)
{
    Asura_ClientContainerInstance *pxInstance = m_xIdentifier.GetInstance();

    if (pxInstance != NULL && pxInstance->GetClassification() == Asura_Container_Photon::s_uClassification) {

        Asura_ClientContainerInstance_Photon *pxPhotonInstance = static_cast<Asura_ClientContainerInstance_Photon *>(pxInstance);

        pxPhotonInstance->UpdateFromGraphColour(xPhoton);
    }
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



// match: 0x00EB5E80
void Asura_ClientContainerInstance_Strobe::OnTimerExpired(const unsigned int uContextHash)
{
    switch (uContextHash) {
        case 0x50AE6C11: {


            const Asura_Container_Strobe &xStrobe = GetContainer();


            ToggleFlag(4);

            const bool bStrobeOn = GetFlag(4);


            const float fDuration = bStrobeOn ? Asura_Random::GetFloat(xStrobe.GetMinTimeOn(), xStrobe.GetMaxTimeOn()) : Asura_Random::GetFloat(xStrobe.GetMinTimeOff(), xStrobe.GetMaxTimeOff());


            RegisterEvent_OnTimerExpired(fDuration, 0x50AE6C11);


            if (m_pxParentCollection != NULL) {

                m_pxParentCollection->SetStrobe(bStrobeOn);
            }
            break;
        }
        default: {


            Asura_ClientContainerInstance::OnTimerExpired(uContextHash);
        } break;
    }

}


// match: 0x00EB6240
void Asura_ClientContainerInstance_Strobe::Initialise(Asura_ClientContainerInstance_Collection *pxParentCollection, Asura_ContainerInstance_Properties &xData)
{
    BeginInitialisation(pxParentCollection, xData);


    if (!GetFlag(0x100)) {

        const Asura_Container_Strobe &xStrobe = GetContainer();
        const float fDuration = Asura_Random::GetFloat(xStrobe.GetMinTimeOn(), xStrobe.GetMaxTimeOn());


        RegisterEvent_OnTimerExpired(fDuration, 0x50AE6C11);
    }



    if (m_pxParentCollection != NULL) {

            const bool bStrobeOn = GetFlag(4);
            if (!bStrobeOn) {




                m_pxParentCollection->SetStrobe(bStrobeOn);
        }
    }

    EndInitialisation();
}





// match: 0x00EB6360
void Asura_ClientContainerInstance_Strobe::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{

    DebugRender_Default(xTextPosition, "Strobe");

}







// match: 0x00EB63C0
Asura_ClientContainerInstance_GraphColour::Asura_ClientContainerInstance_GraphColour(const Asura_Container_GraphColour &xContainer, Asura_ContainerInterface_ClientInstance &xInterface, Asura_ClientContainerInstance *pxParent)
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent)
    , m_fOffset(Asura_Random::GetFloat())
    , m_fGraphStartTime(Asura_Timers::GetLocalScaledTime())
    , m_uCacheFrameNumber(0xFFFFFFFF)
{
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
    const bool bColourRangeEnabled = xParam.IsColourEnabled() || xParam.IsRangeEnabled();
    if (!bColourRangeEnabled && !xParam.IsFlickerEnabled()) {
        m_uCacheFrameNumber = 0xFFFFFFFF;
        return false;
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
        const float fFlickerAmount = xParam.m_xFlickerGraph.GetValueAtTime(fTimer) * Asura_Timers::GetGameTimeScale();
        const float fMin = Asura_Maths::ClampToRange<float>(1.0f - fFlickerAmount, 0.0f, 1.0f);
        m_xCacheOutput.m_fIntensity = Asura_Random::GetFloat(fMin, 1.0f);
    }
    m_uCacheFrameNumber = Asura_Timers::GetFrameNumber();
    xOutput *= m_xCacheOutput;
    return true;
}


































// match: 0x00EB6CD0
// stop: 1 byte: the name of the xMin/xMax temporary is $S1 here, $S4 in the target (the TU's $S counter, as in other units that read Asura_Camera.h)
bool GetMinMaxValuesFromGraph(const Asura_Graph<Asura_RGBA> &xGraph, Asura_RGBA &xMin, Asura_RGBA &xMax, bool bGetFinalGraphValue)
{
    const unsigned int uNum = xGraph.GetNumDiscreteSamples();
    if (uNum == 0) {
        return false;
    }
    const unsigned int uLastVal = uNum - 1;
    xMin = xGraph.GetDiscreteSample(uLastVal);

    xMax = xMin;

    if (!bGetFinalGraphValue) {

        for (unsigned int u = 0; u < uLastVal; u++) {

            const Asura_RGBA &xSample = xGraph.GetDiscreteSample(u);
            xMin.m_fR = Asura_Maths::Min(xMin.m_fR, xSample.m_fR);
            xMin.m_fG = Asura_Maths::Min(xMin.m_fG, xSample.m_fG);
            xMin.m_fB = Asura_Maths::Min(xMin.m_fB, xSample.m_fB);

            xMin.m_fA = Asura_Maths::Min(xMin.m_fA, xSample.m_fA);
            xMax.m_fR = Asura_Maths::Max(xMax.m_fR, xSample.m_fR);
            xMax.m_fG = Asura_Maths::Max(xMax.m_fG, xSample.m_fG);
            xMax.m_fB = Asura_Maths::Max(xMax.m_fB, xSample.m_fB);
            xMax.m_fA = Asura_Maths::Max(xMax.m_fA, xSample.m_fA);
        }
    }
    return true;
}






// match: 0x00EB6F00
bool Asura_ClientContainerInstance_GraphColour::GetGraphColour(Asura_Container_GraphColour_Output &xCurrent, Asura_Container_GraphColour_Output &xMin, Asura_Container_GraphColour_Output &xMax, bool bGetFinalStateMinMax)
{
    if (!GetGraphColour(xCurrent)) {
        return false;
    }
    Asura_Container_GraphColour_Output xOutputMin;
    Asura_Container_GraphColour_Output xOutputMax;
    const Asura_Container_GraphColour_Param &xParam = GetParam();
    const bool bColourRangeEnabled = xParam.IsColourEnabled() || xParam.IsRangeEnabled();
    const bool bGetFinalGraphValue = bGetFinalStateMinMax && !xParam.IsLooped();
    if (bColourRangeEnabled) {
        Asura_RGBA xRGBAMin;
        Asura_RGBA xRGBAMax;
        if (GetMinMaxValuesFromGraph(xParam.m_xColourRangeGraph, xRGBAMin, xRGBAMax, bGetFinalGraphValue)) {
            if (xParam.IsColourEnabled()) {
                xOutputMin.m_xColour = xRGBAMin;
                xOutputMin.m_xColour.m_fA = 1.0f;
                xOutputMax.m_xColour = xRGBAMax;
                xOutputMax.m_xColour.m_fA = 1.0f;
            }
            if (xParam.IsRangeEnabled()) {
                xOutputMin.m_xColour.m_fA = xRGBAMin.m_fA;
                xOutputMax.m_xColour.m_fA = xRGBAMax.m_fA;
            }
        }
    }
    if (xParam.IsFlickerEnabled()) {
        const float fFlickerAmountMax = xParam.m_xFlickerGraph.GetMaxDiscreteValue(1.0f) * Asura_Timers::GetGameTimeScale();
        const float fMinMin = Asura_Maths::ClampToRange<float>(1.0f - fFlickerAmountMax, 0.0f, 1.0f);
        xOutputMin.m_fIntensity = fMinMin;
    }
    xMin *= xOutputMin;
    xMax *= xOutputMax;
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
    } else {
        return 100.0f;
    }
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



// match: 0x00EB8110
void Asura_ClientContainerInstance_RadialForce::OnTimerExpired(const unsigned int uContextHash)
{
    switch (uContextHash) {
        case 0x8A547FE: {


            if (IsEnabled()) {

                const Asura_Container_RadialForce &xContainer = GetContainer();


                if (xContainer.GetRepeatInterval() <= 0.0f) {

                    DisableInstance();
                } else {
                    const float fDuration = xContainer.GetRepeatInterval();

                    RegisterEvent_OnTimerExpired(fDuration, 0x8A547FE);
                }
                if (xContainer.ShouldApplyToThisEntity() || xContainer.ShouldApplyToOtherEntities()) {


                    const unsigned int uBlueprintHash = xContainer.GetBlueprintHash();


                    const unsigned int uSourceGuid = GetOwnerGuid();
                    Asura_Message *pxMessage = Asura_Network::CreateMessage(0xC9, sizeof(Asura_Msg_ApplyForce_Radial_Extended), 0x53, 0);


                    if (pxMessage != NULL) {
                        pxMessage->SetToGuid(0);

                        pxMessage->SetFromGuid(uSourceGuid);
                        Asura_Msg_ApplyForce_Radial_Extended *pxData = NULL;

                        pxMessage->GetData(&pxData);
                        if (pxData != NULL) {

                            pxData->SetDefaults();

                            pxData->m_xSourcePosition = m_xCachedPosition;

                            pxData->m_uExtraInfoBPHash = uBlueprintHash;
                            if (!xContainer.ShouldApplyToThisEntity()) {

                                pxData->m_uIgnoreGuid = uSourceGuid;
                            }

                            if (!xContainer.ShouldApplyToOtherEntities()) {


                                pxData->m_uTargetGuid = uSourceGuid;
                            }
                        }
                        Asura_Network::Send(pxMessage, true, true);
                    }
                }
            }


        } break;
        default: {


            Asura_ClientContainerInstance::OnTimerExpired(uContextHash);




        } break;
    }


}





// match: 0x00EB8430
void Asura_ClientContainerInstance_RadialForce::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{
    DebugRender_Default(xTextPosition, "RadialForce");
    if (Asura_Container_System::GetDebugRenderLinearForceVolumes() && IsEnabled()) {
            const Asura_Container_RadialForce &xContainer = GetContainer();
            const unsigned int uBlueprintHash = xContainer.GetBlueprintHash();
            const Asura_Blueprint *pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(0xB45FD2E8, uBlueprintHash);
            if (pxBlueprint != NULL) {
                Asura_Value xValue;
                const float fFarRadius = pxBlueprint->GetParameterValueByHashID(0xD321C6E6, xValue) ? xValue.GetFloatValue() : 0.0f;
                const unsigned int uColour = 0xFFFFFFFF;
                Asura_Primitive_Render::DrawSphereWorld(m_xCachedPosition, fFarRadius, uColour, 16, 8);
            }
        }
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
// match: 0x00EB8AE0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_ClientContainerInstance_LinearForce::OnTimerExpired(const unsigned int uContextHash) {
    switch (uContextHash) {
        case 0x666307F6: {
            if (IsEnabled()) {
                const Asura_Container_LinearForce &xContainer = GetContainer();
                if (xContainer.GetRepeatInterval() <= 0.0f) {
                    DisableInstance();
                } else {
                    const float fDuration = xContainer.GetRepeatInterval();
                    RegisterEvent_OnTimerExpired(fDuration, 0x666307F6);
                }
                if (xContainer.ShouldApplyToThisEntity() || xContainer.ShouldApplyToOtherEntities()) {
                    const unsigned int uBlueprintHash = xContainer.GetBlueprintHash();
                    ApplyForceMsg_ImpulseData xImpulseData;
                    xImpulseData.FillFromBlueprint(uBlueprintHash);
                    bool bUsingVolumes = xContainer.GetUsingVolumeGroup();
                    if (bUsingVolumes && m_bVolumesNeedUpdate) {
                        m_xAbsoluteVolumeGroup.Clear();
                        m_xAbsoluteVolumeGroup.Copy(&xContainer.GetVolumeGroup());
                        m_xAbsoluteVolumeGroup.RotateVolumesAbout(Asura_Maths::ZeroVector3, m_xCachedOrientation);
                        m_xAbsoluteVolumeGroup.DisplaceVolumes(m_xCachedPosition);
                    }
                    m_bVolumesNeedUpdate = false;
                    float fSphereRadius = xContainer.GetSphereRadius();
                    Asura_Vector_3 xForward(m_xCachedOrientation.e13, m_xCachedOrientation.e23, m_xCachedOrientation.e33);
                    Asura_Bounding_Box xTestAABB;
                    if (bUsingVolumes) {
                        m_xAbsoluteVolumeGroup.GetEncompassingAABB(xTestAABB);
                    } else {
                        xTestAABB.SetToPoint(m_xCachedPosition);
                        xTestAABB.Grow(fSphereRadius);
                    }
                    Asura_Physics_Broadphase_Query xQuery;
                    xQuery.MakeQuery(xTestAABB, false, false, true, true);
                    for (const Asura_Physics_Broadphase_Entry *pxEntry = xQuery.GetFirstEntry(); pxEntry != NULL; pxEntry = pxEntry->GetNextEntry()) {
                        Asura_Physics_RigidBodyInstance *pxBody = pxEntry->GetInstance();
                        unsigned int uBodyGuid = pxBody->GetAssociatedEntityGuid();
                        if (!xContainer.ShouldApplyToThisEntity() && uBodyGuid == GetOwnerGuid()) {
                            continue;
                        }
                        if (!xContainer.ShouldApplyToOtherEntities() && uBodyGuid != GetOwnerGuid()) {
                            continue;
                        }
                        if (bUsingVolumes) {
                            Asura_OBB xBodyOBB(pxBody->GetHalfExtents(), pxBody->GetCollisionMeshCentre(), pxBody->GetOrientation());
                            Asura_VolumeGroup xAABBVolumeGroup;
                            xAABBVolumeGroup.Copy(&m_xAbsoluteVolumeGroup);
                            xAABBVolumeGroup.DisplaceVolumes(Asura_Vector_3(-xBodyOBB.GetCentre()));
                            Asura_Matrix_3x3 xTranposeOri;
                            xBodyOBB.GetOrientation().ToMat3(xTranposeOri);
                            xTranposeOri.Transpose();
                            xAABBVolumeGroup.RotateVolumesAbout(Asura_Maths::ZeroVector3, xTranposeOri);
                            Asura_Bounding_Box xBodyAABB;
                            xBodyAABB.Zero();
                            xBodyAABB.Set(Asura_Vector_3(xBodyOBB.GetHalfExtents()));
                            if (!xAABBVolumeGroup.Overlaps(xBodyAABB)) {
                                continue;
                            }
                        } else if ((Asura_Vector_3(pxBody->GetCollisionMeshCentre()) - m_xCachedPosition).MagnitudeSquared() > fSphereRadius * fSphereRadius) {
                            continue;
                        }
                        Asura_ServerEntity_Container *pxContainer = Asura_ServerEntity_Container::FindEntity(uBodyGuid, true);
                        if (pxContainer != NULL) {
                            ApplyLinearImpulseToContainer(xImpulseData, xForward, pxContainer, pxBody);
                            continue;
                        }
                        Asura_ServerEntity_PhysicalObject *pxPhysObject = Asura_ServerEntity_PhysicalObject::FindEntity(uBodyGuid);
                        if (pxPhysObject != NULL) {
                            ApplyLinearImpulseToObject(xImpulseData, xForward, pxPhysObject, pxBody);
                        }
                    }
                    Asura_Ragdoll_Broadphase_Query xRagdollQuery;
                    xRagdollQuery.MakeQuery(xTestAABB);
                    for (Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_Physics_Ragdoll *> > xIter = xRagdollQuery.GetIterator(); xIter.IsIterating(); xIter.Next()) {
                        Asura_Physics_Ragdoll *pxRagdoll = xIter.GetData();
                        if (pxRagdoll == NULL) {
                            continue;
                        }
                        const Asura_Bounding_Box &xRagdollAABB = pxRagdoll->GetBoundingBox();
                        if (bUsingVolumes) {
                            if (!m_xAbsoluteVolumeGroup.Overlaps(xRagdollAABB)) {
                                continue;
                            }
                        } else if (!xRagdollAABB.IntersectsSphere(m_xCachedPosition, fSphereRadius)) {
                            continue;
                        }
                        Asura_Vector_3 xRagdollPosition;
                        pxRagdoll->GetRenderingPosition(xRagdollPosition);
                        Asura_Vector_3 xDirectionToCOM = Asura_Vector_3(xRagdollPosition) - m_xCachedPosition;
                        float fDistance = xDirectionToCOM.Magnitude();
                        float fForce = xImpulseData.CalculateImpulsePower(fDistance);
                        pxRagdoll->ApplyImpulseToAll(xForward * fForce, false);
                    }
                }
            }
        } break;
        default: {
            Asura_ClientContainerInstance::OnTimerExpired(uContextHash);
        } break;
    }
}








































































// match: 0x00EB97F0
void Asura_ClientContainerInstance_LinearForce::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{

    DebugRender_Default(xTextPosition, "LinearForce");



    if (Asura_Container_System::GetDebugRenderLinearForceVolumes()) {


        static Asura_DebugLineRender_LineSet *pxLineSet = NULL;

        if (pxLineSet == NULL) {


            pxLineSet = Asura_DebugLineRender::CreateOneShotLineSet(128);
        }
        if (m_xAbsoluteVolumeGroup.GetNumberOfVolumes() == 0) {


            const Asura_Container_LinearForce &xContainer = GetContainer();

            pxLineSet->AddSphere(m_xCachedPosition, xContainer.GetSphereRadius(), 0xFFFFFFFF, 8, 4);
        } else {
            m_xAbsoluteVolumeGroup.AddToLineSet(0xFFFFFFFF, *pxLineSet);
        }
    }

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
    : Asura_ClientContainerInstance(xContainer, xInterface, pxParent), m_iConstraintHandle(-1), m_fHealthOnCreation(xContainer.GetParam().GetHealth())
{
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

        return pxConstraint->IsDestroyed() ? -1.0f : pxConstraint->GetHealth();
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
    switch (uContextHash) {
        case 0x7D70446D: {
            InitialiseConstraint(m_xCachedPosition, m_xCachedOrientation);
        } break;
        default: {
            Asura_ClientContainerInstance::OnTimerExpired(uContextHash);
        } break;
    }
}













// match: 0x00EBA5C0
void Asura_ClientContainerInstance_BaseConstraint::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{



    if (Asura_Container_System::GetDebugRenderInstanceStates()) {

        const unsigned int uTraversalFlags = m_xTraversalFlags.GetFlags();
        const unsigned int uTraversalBits = m_xTraversalFlags.GetClassificationBits();


        Asura_Primitive_Render::DrawTextScreenAbs(xTextPosition, 0xFFFFFFFF, "+ %08X - Constraint, health = %.1f (Trv: %08X/%08X)", m_uUniqueID, GetHealth(), uTraversalFlags, uTraversalBits);
        xTextPosition[1] += 14.0f;
    }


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
        const bool bValid = iHandleA != -1 && iHandleB != -1;
        if (pxConstraint->IsValid() || bValid) {
            if (bValid && !GetFlag(0x10000)) {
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
















// match: 0x00EBADA0
void Asura_ClientContainerInstance_TwoBodyConstraint::CopyDataFromServerInstance(Asura_Physics_Constraint_TwoBody *pxConstraint)
{
    if (pxConstraint == NULL) {

        return;
    }
    const Asura_ServerEntity_Container *pxServerEntity = Asura_ServerEntity_Container::FindEntity(GetOwnerGuid(), true);
    if (pxServerEntity == NULL) {
        return;
    }

    const Asura_ServerContainerInstance *pxServerInstance = pxServerEntity->FindFromUniqueID(GetUniqueID());

    if (pxServerInstance != NULL && pxServerInstance->GetClassification() == Asura_Container_TwoBodyConstraint::s_uClassification) {
        const Asura_ServerContainerInstance_TwoBodyConstraint *pxServerConstraint = static_cast<const Asura_ServerContainerInstance_TwoBodyConstraint *>(pxServerInstance);
        Asura_Container_PosOrient xBodyA;
        Asura_Container_PosOrient xBodyB;
        const bool bValid = pxServerConstraint->GetRelativePosOri(xBodyA, xBodyB);
        if (bValid) {
            Asura_AVector3 xAlignedPosA(xBodyA.m_xPosition);
            pxConstraint->m_xBodyA.SetRelativePosition(xAlignedPosA);

            Asura_AVector3 xAlignedPosB(xBodyB.m_xPosition);
            pxConstraint->m_xBodyB.SetRelativePosition(xAlignedPosB);

            pxConstraint->m_xBodyA.SetRelativeJointSpace(xBodyA.m_xOrient);
            pxConstraint->m_xBodyB.SetRelativeJointSpace(xBodyB.m_xOrient);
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
        if (pxConstraint->IsValid() || bValid) {
            if (bValid && !GetFlag(0x10000)) {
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


// match: 0x00EBBB30
// stop: relocation CRC only: the guard of pxLineSet is $S2 here, $S5 in the target (the TU's $S counter, as in other units that read Asura_Camera.h)
void Asura_ClientContainerInstance_WaypointBlocker::DebugRender(const unsigned int uDepthLeftToDisplay, Asura_Vector_2 &xTextPosition) const
{

    DebugRender_Default(xTextPosition, "WaypointBlocker");



    {
        static Asura_DebugLineRender_LineSet *pxLineSet = Asura_DebugLineRender::CreateOneShotLineSet(1024);
        m_xAbsoluteVolumeGroup.AddToLineSet(0xFFFFFFFF, *pxLineSet);
    }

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
    Asura_Container_System::UnregisterClientInstanceInterface(m_xHandle);
}






// match: 0x00EBBDF0
bool Asura_ContainerInterface_ClientInstance::RegisterForHandleEvents(Asura_ClientContainerInstance_Collection &xCollection, const bool bIncludeParent, const bool bIncludeChildren)
{
    const unsigned int uUniqueID = xCollection.GetUniqueID();
    HandleEventInstanceCollection::ConstIterator xFoundIterator(m_xHandleEventInstances.FindIterator(uUniqueID));
    if (bIncludeParent) {
        Asura_ClientContainerInstance_Collection *pxParentCollection = xCollection.GetParentCollection();
        if (pxParentCollection != NULL) {
            RegisterForHandleEvents(*pxParentCollection, true, false);
        }
    }
    if (bIncludeChildren && xCollection.GetContainer().ShouldRegisterChildEvents()) {
            Asura_ClientContainerInstance_Collection::ChildCollection &xChildren = xCollection.GetChildCollection();
            for (Asura_ClientContainerInstance_Collection::ChildIterator xIterator = xChildren.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {
                Asura_ClientContainerInstance *pxChild = xIterator.GetData();
                if (pxChild != NULL && pxChild->HasOnParentStateChangeEvent()) {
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
    if (xCollection.HasEvents()) {
        Asura_Container_System::RegisterClientEntityForHandleEvents(xCollection.GetOwnerGuid());
        if (xFoundIterator.IsValid()) {
            const Asura_ClientContainerInstance_Collection &xFoundCollection = xFoundIterator.GetData();
            return &xFoundCollection == &xCollection;
        } else {
            return m_xHandleEventInstances.Insert(uUniqueID, xCollection);
        }
    } else {
        return false;
    }
}




































// match: 0x00EBC250
bool Asura_ContainerInterface_ClientInstance::UnregisterForHandleEvents(const Asura_ClientContainerInstance_Collection &xCollection)
{
    const unsigned int uUniqueID = xCollection.GetUniqueID();

    return m_xHandleEventInstances.Erase(uUniqueID);
}







// match: 0x00EBC2C0
bool Asura_ContainerInterface_ClientInstance::RegisterMesh(Asura_ClientContainerInstance &xMesh)
{

    if (xMesh.GetClassification() == 3u) {

        ASURA_ASSERT(0, "Can't register container collections as mesh instances!");
        return false;
    }

    const unsigned int uUniqueID = xMesh.GetUniqueID();
    Asura_ConstIterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance> > xFoundIterator(m_xMeshInstances.FindIterator(uUniqueID));


    if (xFoundIterator.IsValid()) {


        const Asura_ClientContainerInstance &xFoundInstance = xFoundIterator.GetData().operator Asura_ClientContainerInstance const &();
        return &xFoundInstance == &xMesh;
    }


    if (m_bExternallyControlled && xMesh.GetClassification() == 1u) {

            Asura_ClientContainerInstance_Mesh &xMeshInstance = static_cast<Asura_ClientContainerInstance_Mesh &>(xMesh);
            xMeshInstance.SetExternallyControlled(m_bExternallyControlled);
    }


    return m_xMeshInstances.Insert(uUniqueID, xMesh);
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
    } else {
        return m_pxRootInstance->FindFromUniqueID(uUniqueID);
    }
}



// match: 0x00EBC5A0
const Asura_ClientContainerInstance *Asura_ContainerInterface_ClientInstance::FindFromUniqueID(const unsigned int uUniqueID) const
{
    if (m_pxRootInstance == NULL) {
        return NULL;
    } else {
        return m_pxRootInstance->FindFromUniqueID(uUniqueID);
    }
}







// match: 0x00EBC610
void Asura_ContainerInterface_ClientInstance::HandleEvents(Asura_EventContextCollection &xContexts)
{

    for (Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance_Collection>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance_Collection> > xIterator = m_xHandleEventInstances.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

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

    for (Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance> > xIterator = m_xMeshInstances.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

        Asura_ClientContainerInstance &xMesh = xIterator.GetData().operator Asura_ClientContainerInstance &();
        xMesh.SetTexturePriority();
    }
}



// match: 0x00EBC8B0
bool Asura_ContainerInterface_ClientInstance::LOSTest(const Asura_LOS_InputData *pxInput, Asura_LOS_OutputData *pxOutput)
{
    bool bHit = false;
    for (Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance> > xIterator = m_xMeshInstances.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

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
    for (Asura_Iterator_BinaryTree<Asura_Collection_BinaryTree<unsigned int,Asura_ReferenceWrapper<Asura_ClientContainerInstance>,Asura_GeneralPurposeFunctors::LessThan<unsigned int> >,Asura_ReferenceWrapper<Asura_ClientContainerInstance> > xIterator = m_xMeshInstances.BeginIteration(); xIterator.IsIterating(); xIterator.Next()) {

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
    return m_pxClientEntity != NULL ? m_pxClientEntity->GetGuid() : 999;
}




// match: 0x00EBCDD0
void Asura_ContainerInterface_ClientInstance::DebugRender() const
{
    if (m_pxRootInstance != NULL) {

        const unsigned int uColour = 0xFFFFFFFF;
        Asura_Vector_3 xWorldPosition(m_pxRootInstance->GetCachedPosition());


        Asura_Primitive_Render::DrawTextWorld(xWorldPosition, uColour, "%d: Client-Interface", m_xHandle.GetValue());


        Asura_Primitive_Render::SetRenderParams(0.0f, Asura_Container_System::GetPrimitiveRenderCategory(), 0);
        {
            Asura_Vector_2 xPosition(Asura_Primitive_Render::GetDebugFontWidth(), Asura_Primitive_Render::GetDebugFontHeight());


            Asura_Primitive_Render::DrawTextScreenAbs(xPosition, uColour, "%d: Client-Interface", m_xHandle.GetValue());
            xPosition[1] += Asura_Primitive_Render::GetDebugFontHeight();

            if (m_pxRootInstance != NULL) {

                const unsigned int uDepthLeftToDisplay = 0xFFFFFFFF;


                xPosition[0] += Asura_Primitive_Render::GetDebugFontWidth() * 2.0f;
                m_pxRootInstance->DebugRender(uDepthLeftToDisplay, xPosition);
            }
        }

        Asura_Primitive_Render::UseDefaultRenderParams();
    }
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
