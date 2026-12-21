#include "Entity/Container/Asura_Container_BrainInterface.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Axon_Brain.h"
#include "Entity/Container/Asura_ClientEntity_Container.h"
#include "Entity/Container/Asura_ServerEntity_Container.h"
#include "Physics/Asura_Physics_Object.h"




























// match: 0x00EE7D00
Asura_Container_BrainInterface::Asura_Container_BrainInterface(Asura_ServerEntity_Container &xContainer)
    : m_xContainer(xContainer)
{

    m_pxOwnerEntity = &xContainer;

}
// match: 0x00EE8000
void Asura_Container_BrainInterface::GetGuid(unsigned int &uGuid) const
{
    uGuid = m_xContainer.GetGuid();
}
// match: 0x00EE8060
void Asura_Container_BrainInterface::CanUpdateBehaviours(bool &bCanUpdate) const
{
    if (m_xContainer.IsDestroyed()) {


        bCanUpdate = false;

    } else if (m_xContainer.IsInClientUpdateLists()) {


        bCanUpdate = Asura_ClientEntity_Container::FindEntity(m_xContainer.GetGuid()) != NULL;

    } else {


        bCanUpdate = true;
    }
}
// match: 0x00EE8110
void Asura_Container_BrainInterface::GetBlueprintRef(Asura_Blueprint_Reference &xBPRef) const
{
    xBPRef.m_uBPTypeHashID = m_xContainer.GetBlueprintTypeHashID();
    xBPRef.m_uBPHashID = m_xContainer.GetBlueprintHashID();
}

// match: 0x00EE8180
void Asura_Container_BrainInterface::GetPosition(Asura_Vector_3 &xPosition, const unsigned int uMarkerHashID) const
{
    xPosition = m_xContainer.GetPosition();
}

// match: 0x00EE81E0
bool Asura_Container_BrainInterface::SetPosition(const Asura_Vector_3 &xPosition, bool bShouldIgnoreCollisions)
{


    Asura_Matrix_3x3 xContainerOrientM;
    m_xContainer.GetOrientationQuat().ToMatrix(xContainerOrientM);
    m_xContainer.TeleportTo(xPosition, xContainerOrientM, true);
    return true;
}
// match: 0x00EE82F0
void Asura_Container_BrainInterface::GetLookDirection(Asura_Vector_3 &xDirection) const
{
    xDirection = Asura_Maths::ZeroVector3;
}
// match: 0x00EE8350
void Asura_Container_BrainInterface::GetVelocity(Asura_Vector_3 &xLinVelocity) const
{
    if (m_xContainer.HasPendingVelocityData()) {

        Asura_Vector_3 xAngVelocity;
        m_xContainer.GetStoredPhysicsVelocity(0xFFFFFFFFu, xLinVelocity, xAngVelocity, true);

    } else {

        xLinVelocity = Asura_Maths::ZeroVector3;
    }
}
// match: 0x00EE8430
void Asura_Container_BrainInterface::SetVelocity(const Asura_Vector_3 &xLinVelocity, const Asura_Vector_3 &xAngVelocity)
{
    m_xContainer.SetPendingVelocity(xLinVelocity, xAngVelocity);
}
// match: 0x00EE8490
void Asura_Container_BrainInterface::GetOrientation(Asura_Matrix_3x3 &xOrientation) const
{
    m_xContainer.GetOrientationQuat().ToMatrix(xOrientation);
}
// match: 0x00EE8500
void Asura_Container_BrainInterface::SetOrientation(const Asura_Matrix_3x3 &xOrientation)
{
    m_xContainer.TeleportTo(m_xContainer.GetPosition(), xOrientation, true);
}


// match: 0x00EE8570
void Asura_Container_BrainInterface::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients)
{
    m_xContainer.TeleportTo(xPosition, xOrientation, bInformClients);
}
// match: 0x00EE85E0
void Asura_Container_BrainInterface::FetchCurrentMetaTagContext(Asura_MetaTag_Query &xMetaTagContext) const
{
}
// match: 0x00EE8620
bool Asura_Container_BrainInterface::GetAnimLinearVelocity(Asura_Vector_3 &xVelocity) const
{
    xVelocity = Asura_Maths::ZeroVector3;
    return false;
}
// match: 0x00EE8680
bool Asura_Container_BrainInterface::GetAnimAngularVelocity(Asura_Vector_3 &xAxis, float &fAngle) const
{
    xAxis = Asura_Maths::ZeroVector3;
    fAngle = 0.0f;
    return false;
}
// match: 0x00EE86F0
bool Asura_Container_BrainInterface::GetAnimMovementOffset(Asura_Vector_3 &xPosition, Asura_Quat &xOrientQ) const
{
    xPosition = Asura_Maths::ZeroVector3;
    xOrientQ = Asura_Maths::IdentityQuat;
    return false;
}
// match: 0x00EE8780
void Asura_Container_BrainInterface::GetPhysicsObjectType(int &iType) const
{
    iType = m_xContainer.IsExternallyControlled() ? ASURA_PHYSICS_OBJECT_EXTERNALCONTROL : NUM_ASURA_PHYSICS_OBJECT_TYPES;
}
// match: 0x00EE8840
void Asura_Container_BrainInterface::SetPhysicsObjectType(const int iType)
{
    m_xContainer.SetExternallyControlled(iType == ASURA_PHYSICS_OBJECT_EXTERNALCONTROL);
}
// match: 0x00EE88B0
bool Asura_Container_BrainInterface::GetBoundingBox(Asura_Bounding_Box &xBB) const
{
    xBB.Zero();
    return false;
}
// match: 0x00EE8910
bool Asura_Container_BrainInterface::GetPhysicsObjectData(Axon_PhysicsObjectData &xData) const
{
    xData.m_iCollisionProxyType = 0;
    return false;
}

// match: 0x00EE8960
void Asura_Container_BrainInterface::GetName(Asura_String &xName) const
{








    xName.Append(m_xContainer.GetGuid(), "%u");


}
