#include "Entity/PhysicalObject/Asura_PhysicalObject_BrainInterface.h"
#include "Animation/Asura_Animation.h"
#include "Animation/Asura_Animation_System.h"
#include "Animation/Asura_Hierarchy.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Core/Axon_Brain.h"
#include "Entity/PhysicalObject/Asura_ClientEntity_PhysicalObject.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Physics/Asura_Physics_Object.h"
#include "Animation/Asura_Animation_BlendError_LogEntry.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_MaterialFlags.h"
#include "Core/Asura_TextureFlags.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/MetaElements/Asura_MetaTag_ReferenceList.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Mesh/Asura_Mesh.h"
#include "Mesh/Asura_Mesh_PolygonFlags.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Physics/Constraints/Asura_Physics_Constraint_List.h"

// match: 0x00E29050
Asura_PhysicalObject_BrainInterface::Asura_PhysicalObject_BrainInterface(Asura_ServerEntity_PhysicalObject &xPhyObj)
    : m_pxClient(NULL)
    , m_uClientUpdateFrameStamp(Asura_Timers::GetFrameNumber() - 1)
    , m_xPhyObj(xPhyObj)
{
    m_pxOwnerEntity = &xPhyObj;
}


// match: 0x00E293E0
void Asura_PhysicalObject_BrainInterface::GetGuid(unsigned int &uGuid) const
{
    uGuid = m_xPhyObj.GetGuid();
}
// match: 0x00E29460
void Asura_PhysicalObject_BrainInterface::CanUpdateBehaviours(bool &bCanUpdate) const
{
    if (m_xPhyObj.IsDestroyed()) {
        bCanUpdate = false;
        return;
    }

    if (m_xPhyObj.IsInClientUpdateLists()) {
        bCanUpdate = GetClient() != NULL;
        return;
    }

    bCanUpdate = true;
}




// match: 0x00E295C0
void Asura_PhysicalObject_BrainInterface::GetBlueprintRef(Asura_Blueprint_Reference &xBPRef) const
{
    xBPRef.m_uBPTypeHashID = m_xPhyObj.GetBlueprintTypeHashID();
    xBPRef.m_uBPHashID = m_xPhyObj.GetBlueprintHashID();
}

// match: 0x00E29680
void Asura_PhysicalObject_BrainInterface::GetPosition(Asura_Vector_3 &xPosition, const unsigned int uMarkerHashID) const
{
    xPosition = m_xPhyObj.GetPosition();
    if (uMarkerHashID != 0u) {
        GetMarkerLocationFromHash(uMarkerHashID, &xPosition, NULL, true, -1);
    }
}


// match: 0x00E29720
bool Asura_PhysicalObject_BrainInterface::SetPosition(const Asura_Vector_3 &xPosition, bool bShouldIgnoreCollisions)
{
    if (xPosition.ApproximatelyEquals(m_xPhyObj.GetPosition(), 0.000001f)) {
        bShouldIgnoreCollisions = true;
    }

    bool bShouldSetPosition = true;
    if (!bShouldIgnoreCollisions && m_xPhyObj.GetBB()) {
        Asura_AVector3 xCurrentPosition(m_xPhyObj.GetPosition());
        Asura_AVector3 xTargetPosition(xPosition);
        Asura_AVector3 xDisplacement = xTargetPosition - xCurrentPosition;
        Asura_AMatrix3x3 xOurOrientation(m_xPhyObj.GetOrientation());
        Asura_OBB xOurOBB(*m_xPhyObj.GetBB(), xOurOrientation);
        Asura_Physics_MovementQuery xMovementQuery(xCurrentPosition, xDisplacement, xOurOBB, Asura_Physics_MovementQuery::ASURA_PMQCP_OBB, 65535, true, true, true, true, false, false, 0xFFFFFFFFu, 0xFFFFFFFFu);
        xMovementQuery.SetHandleToIgnore(m_xPhyObj.GetPhysicsObjectHandle());
        Asura_Physics_MovementQuery_Results xResults(xMovementQuery);
        bShouldSetPosition = xResults.GetAllowedDisplacement().ApproximatelyEquals(xDisplacement, 0.000001f);
    }

    if (bShouldSetPosition) {
        m_xPhyObj.SetPosition(xPosition);
        return true;
    } else {
        return false;
    }
}







// match: 0x00E29F10
void Asura_PhysicalObject_BrainInterface::GetLookDirection(Asura_Vector_3 &xDirection) const
{
    xDirection = Asura_Maths::ZeroVector3;
}
// match: 0x00E29F70
void Asura_PhysicalObject_BrainInterface::SetLookDirection(const Asura_Vector_3 &)
{
}
// match: 0x00E29FB0
void Asura_PhysicalObject_BrainInterface::SetLookPosition(const Asura_Vector_3 &)
{
}
// match: 0x00E29FF0
void Asura_PhysicalObject_BrainInterface::GetVelocity(Asura_Vector_3 &xLinVelocity) const
{
    xLinVelocity = m_xPhyObj.GetVelocity();
}
// match: 0x00E2A070
void Asura_PhysicalObject_BrainInterface::SetVelocity(const Asura_Vector_3 &xLinVelocity, const Asura_Vector_3 &)
{
    m_xPhyObj.SetLinVelocity(xLinVelocity);
}
// match: 0x00E2A0E0
void Asura_PhysicalObject_BrainInterface::GetOrientation(Asura_Matrix_3x3 &xOrientation) const
{
    xOrientation = m_xPhyObj.GetOrientation();
}
// match: 0x00E2A160
void Asura_PhysicalObject_BrainInterface::SetOrientation(const Asura_Matrix_3x3 &xOrientation)
{
    m_xPhyObj.SetOrientation(xOrientation);
}


// match: 0x00E2A1D0
void Asura_PhysicalObject_BrainInterface::TeleportTo(const Asura_Vector_3 &xPosition, const Asura_Matrix_3x3 &xOrientation, const bool bInformClients)
{
    m_xPhyObj.TeleportTo(xPosition, xOrientation, bInformClients);
}
// match: 0x00E2A250
void Asura_PhysicalObject_BrainInterface::FetchCurrentMetaTagContext(Asura_MetaTag_Query &xMetaTagContext) const
{
    const Asura_ClientEntity_PhysicalObject *const pxClientPhyObj = GetClient();
    if (pxClientPhyObj != NULL) {
        pxClientPhyObj->FetchCurrentMetaTagContext(xMetaTagContext);
    }
}

// match: 0x00E2A2D0
bool Asura_PhysicalObject_BrainInterface::GetAnimLinearVelocity(Asura_Vector_3 &xVelocity) const
{
    const Asura_ClientEntity_PhysicalObject *const pxClientPhyObj = GetClient();
    if (pxClientPhyObj != NULL && pxClientPhyObj->GetAnimation()) {
        return pxClientPhyObj->GetAnimation()->GetVelocity(&xVelocity);
    } else {
        return false;
    }
}
// match: 0x00E2A380
bool Asura_PhysicalObject_BrainInterface::GetAnimAngularVelocity(Asura_Vector_3 &xAxis, float &fAngle) const
{
    const Asura_ClientEntity_PhysicalObject *const pxClientPhyObj = GetClient();
    if (pxClientPhyObj != NULL && pxClientPhyObj->GetAnimation()) {
        return pxClientPhyObj->GetAnimation()->GetAngularVelocity(&xAxis, &fAngle);
    } else {
        return false;
    }
}
// match: 0x00E2A530
bool Asura_PhysicalObject_BrainInterface::GetAnimMovementOffset(Asura_Vector_3 &xPosition, Asura_Quat &xOrientQ) const
{
    const Asura_ClientEntity_PhysicalObject *const pxClientPhyObj = GetClient();
    if (pxClientPhyObj != NULL && pxClientPhyObj->GetAnimation()) {
        return pxClientPhyObj->GetAnimation()->GetMovementOffset(&xPosition, &xOrientQ);
    } else {
        return false;
    }
}




// match: 0x00E2A5F0
bool Asura_PhysicalObject_BrainInterface::GetMarkerLocationFromHash(const unsigned int uMarkerHash, Asura_Vector_3 *pxPosition, Asura_Matrix_3x3 *pxOrientMat, bool bUseWorldSpace, int iAttachmentID) const
{
    const Asura_ClientEntity_PhysicalObject *const pxClientPhyObj = GetClient();
    if (pxClientPhyObj != NULL) {
        if (pxClientPhyObj->GetAnimation()) {
            return pxClientPhyObj->GetAnimation()->GetCachedMarkerLocationFromHash(uMarkerHash, pxPosition, pxOrientMat, bUseWorldSpace, iAttachmentID);
        } else {
            const unsigned int uSkinHash = pxClientPhyObj->GetSkinInstance().GetSkinHashID();
            const Asura_Hierarchy_Skin *const pxSkin = Asura_Animation_System::GetSkinByHash(uSkinHash);
            if (pxSkin != NULL) {
                if (pxSkin->GetMarkerPositionInRestPose(uMarkerHash, pxPosition, pxOrientMat)) {
                    if (bUseWorldSpace) {
                        if (pxPosition != NULL) {
                            *pxPosition = *pxPosition * GetServer().GetOrientation();
                            *pxPosition += GetServer().GetPosition();
                        }
                        if (pxOrientMat != NULL) {
                            *pxOrientMat = GetServer().GetOrientation() * *pxOrientMat;
                        }
                    }
                    return true;
                }
            }
        }
    }
    return false;
}









// match: 0x00E2A8B0
bool Asura_PhysicalObject_BrainInterface::ShouldReactToEnvironmentCollisions() const
{
    return ShouldReactToEnvironmentCollisions();
}
// match: 0x00E2A910
void Asura_PhysicalObject_BrainInterface::SetShouldReactToEnvironmentCollisions(bool bIgnore)
{
    m_xPhyObj.SetShouldReactToEnvironmentCollisions(bIgnore);
}
// match: 0x00E2A9E0
bool Asura_PhysicalObject_BrainInterface::ShouldReactToObjectCollisions() const
{
    return m_xPhyObj.ShouldReactToObjectCollisions();
}
// match: 0x00E2AAD0
void Asura_PhysicalObject_BrainInterface::SetShouldReactToObjectCollisions(bool bIgnore)
{
    m_xPhyObj.SetShouldReactToObjectCollisions(bIgnore);
}
// match: 0x00E2ABA0
void Asura_PhysicalObject_BrainInterface::GetPhysicsObjectType(int &iType) const
{
    iType = m_xPhyObj.GetPhysicsObjectType();
}
// match: 0x00E2AC80
void Asura_PhysicalObject_BrainInterface::SetPhysicsObjectType(const int iType)
{
    m_xPhyObj.ChangePhysicsObjectType(static_cast<ASURA_PHYSICS_OBJECT_TYPE>(iType), true);
}
// match: 0x00E2ACE0
void Asura_PhysicalObject_BrainInterface::EnablePhysicsCollisions(const bool bEnable)
{
    m_xPhyObj.SetOnlyCollideWithEnvironmentAndStaticObjects(!bEnable);
}

// match: 0x00E2AE30
bool Asura_PhysicalObject_BrainInterface::GetBoundingBox(Asura_Bounding_Box &xBB) const
{
    const Asura_Bounding_Box *pxBB = m_xPhyObj.GetBB();
    if (pxBB != NULL) {
        xBB = *pxBB;
        return true;
    }
    return false;
}


// match: 0x00E2AED0
bool Asura_PhysicalObject_BrainInterface::GetPhysicsObjectData(Axon_PhysicsObjectData &xData) const
{
    xData.m_iCollisionProxyType = m_xPhyObj.GetCollisionProxy();
    xData.m_xPhysicsObjectHandle = m_xPhyObj.GetPhysicsObjectHandle();
    return true;
}
// match: 0x00E2AFD0
void Asura_PhysicalObject_BrainInterface::PlayDialogueEvent(const unsigned int uEventHashID)
{
    m_xPhyObj.PlayDialogue(uEventHashID, false);
}


// match: 0x00E2B030
bool Asura_PhysicalObject_BrainInterface::IsPlayingDialogueEvent(const unsigned int uEventHashID)
{
    const Asura_ClientEntity_PhysicalObject *const pxClientPhyObj = GetClient();
    if (pxClientPhyObj != NULL) {
        return pxClientPhyObj->IsPlayingDialogue(uEventHashID);
    } else {
        return false;
    }
}







// match: 0x00E2B0B0
void Asura_PhysicalObject_BrainInterface::PlaySoundEvent(const unsigned int uEventHashID)
{
    m_xPhyObj.PlaySoundEvent(uEventHashID);
}
// match: 0x00E2B110
bool Asura_PhysicalObject_BrainInterface::IsPlayingSoundEvent(const unsigned int uEventHashID)
{
    const Asura_ClientEntity_PhysicalObject *const pxClientPhyObj = GetClient();
    if (pxClientPhyObj != NULL) {
        return pxClientPhyObj->IsPlayingSoundEvent(uEventHashID);
    } else {
        return false;
    }
}




// match: 0x00E2B190
void Asura_PhysicalObject_BrainInterface::GetName(Asura_String &xName) const
{
    xName.Append(m_xPhyObj.GetGuid(), "%u");
}










// match: 0x00E2B220
void Asura_PhysicalObject_BrainInterface::UpdateClient() const
{
    m_pxClient = Asura_ClientEntity_PhysicalObject::FindEntity(m_xPhyObj.GetGuid());
}
