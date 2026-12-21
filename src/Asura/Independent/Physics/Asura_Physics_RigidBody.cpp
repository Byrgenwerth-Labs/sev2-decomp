#include "Physics/Asura_Physics_RigidBody.h"
#include "Physics/Asura_Physics_RigidBodyDefinition.h"
#include "Physics/Asura_Physics.h"
#include "Physics/Asura_Physics_Pairing.h"
#include "Physics/Asura_Physics_RestFrame.h"
#include "Physics/Asura_Physics_Environment.h"
#include "Physics/Asura_Physics_Broadphase.h"
#include "Physics/Asura_Physics_MovementQuery.h"
#include "Physics/Asura_Physics_CollisionReport.h"
#include "Physics/Asura_Physics_CollisionFX_Report.h"
#include "Physics/Asura_Physics_CCD.h"
#include "Physics/Constraints/Asura_Physics_Constraint.h"
#include "Dynamics/Asura_Collision_Object.h"
#include "Entity/Asura_Entity_System.h"
#include "Camera/Asura_Camera.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_MaterialResponse_System.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Primitive_Render.h"













































































































































































































































































































































































































































































// match: 0x0111D100
// Asura_Physics_RigidBodyInstance::Initialise
void Asura_Physics_RigidBodyInstance::Initialise()
{
    Asura_Physics_RigidBodyInstance::s_pxDynamicList = NULL;
    Asura_Physics_RigidBodyInstance::s_pxExternallyControlledList = NULL;
    Asura_Physics_RigidBodyInstance::s_pxStaticList = NULL;
}
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::Reset is line 492, but line 489 is the first free one
// match: 0x0111D160
// Asura_Physics_RigidBodyInstance::Reset
void Asura_Physics_RigidBodyInstance::Reset()
{
    ASURA_ASSERT(s_pxDynamicList == 0, "Code bug: list error");
    ASURA_ASSERT(s_pxExternallyControlledList == 0, "Code bug: list error");
    ASURA_ASSERT(s_pxStaticList == 0, "Code bug: list error");
    Asura_Physics_RigidBodyInstance::s_xInstancePool.Reset();
    Asura_Physics_RigidBodyInstance::s_pxDynamicList = NULL;
    Asura_Physics_RigidBodyInstance::s_pxExternallyControlledList = NULL;
    Asura_Physics_RigidBodyInstance::s_pxStaticList = NULL;

    Asura_Physics_RigidBodyInstance::ResetAllCollisionReports();
}
// match: 0x0111D300
// Asura_Physics_RigidBodyInstance::Shutdown
void Asura_Physics_RigidBodyInstance::Shutdown()
{
    Asura_Physics_RigidBodyInstance::Reset();
}
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::ResetAllCollisionReports is line 513, but line 510 is the first free one







// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::InitialiseInstanceAfterCreation is line 520, but line 518 is the first free one















































































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetInvMass is line 633, but line 630 is the first free one



















// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CalculateInvInertiaTensorDiagonal is line 640, but line 650 is the first free one
























































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CalculateWorldInvInertiaTensor is line 742, but line 739 is the first free one




























// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::UpdateGameTimeScaledDrag is line 764, but line 768 is the first free one
















// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CalculateGameTimeScaledLinearDrag is line 780, but line 785 is the first free one
// match: 0x0111E420
// Asura_Physics_RigidBodyInstance::CalculateGameTimeScaledLinearDrag
void Asura_Physics_RigidBodyInstance::CalculateGameTimeScaledLinearDrag(float fGameTimeScale)
{
    // pdbx: partial lift (4 of 11 instructions unrecognised)
    // unrec +0x0032: push ecx
    // unrec +0x0033: fstp dword ptr [esp]
    // unrec +0x0036: call 0x111e4a0
    // unrec +0x0041: fstp dword ptr [eax + 0x11c]
} // pdbx: the closing brace's line entry is line 782
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CalculateGameTimeScaledAngularDrag is line 785, but line 796 is the first free one
// match: 0x0111E500
// Asura_Physics_RigidBodyInstance::CalculateGameTimeScaledAngularDrag
void Asura_Physics_RigidBodyInstance::CalculateGameTimeScaledAngularDrag(float fGameTimeScale)
{
    // pdbx: partial lift (4 of 11 instructions unrecognised)
    // unrec +0x0032: push ecx
    // unrec +0x0033: fstp dword ptr [esp]
    // unrec +0x0036: call 0x111e4a0
    // unrec +0x0041: fstp dword ptr [eax + 0x120]
} // pdbx: the closing brace's line entry is line 787
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetInvInertiaTensorDiagonal is line 792, but line 807 is the first free one
// match: 0x0111E580
// Asura_Physics_RigidBodyInstance::GetInvInertiaTensorDiagonal
const Asura_AMatrix3x3 &Asura_Physics_RigidBodyInstance::GetInvInertiaTensorDiagonal() const
{
    return m_xBodyState.m_xWorldInvInertiaTensor;
} // pdbx: the closing brace's line entry is line 794
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetRestFrameDisplacement is line 797, but line 814 is the first free one
// match: 0x0111E5C0
// Asura_Physics_RigidBodyInstance::GetRestFrameDisplacement
void Asura_Physics_RigidBodyInstance::GetRestFrameDisplacement(Asura_Vector_3 &xDisplacement) const
{
    if (m_pxRestFrame != NULL) {
        m_pxRestFrame->GetDisplacement(xDisplacement);
        return;
    }
    xDisplacement = Asura_Maths::ZeroVector3;
} // pdbx: the closing brace's line entry is line 806
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CreateDynamicInstance is line 809, but line 825 is the first free one
// match: 0x0111E640
// Asura_Physics_RigidBodyInstance::CreateDynamicInstance
int Asura_Physics_RigidBodyInstance::CreateDynamicInstance()
{
    // pdbx: partial lift (2 of 44 instructions unrecognised)
    Asura_Physics_RigidBodyInstance *pxInstance;
    int iHandle;
    iHandle = Asura_Physics_RigidBodyInstance::s_xInstancePool.Allocate();
    if (iHandle == -1) {
        return iHandle;
    }
    pxInstance = Asura_Physics_RigidBodyInstance::s_xInstancePool.GetPointer(iHandle);
    if (pxInstance == NULL) {
        ASURA_ASSERT(pxInstance, "Out of memory?");
        // unrec +0x009A: or eax, 0xffffffff
        // unrec +0x009D: jmp 0x111e6fb
    }
    pxInstance->AddToList(&Asura_Physics_RigidBodyInstance::s_pxDynamicList);
    pxInstance->InitialiseInstanceAfterCreation(iHandle);
    return iHandle;
} // pdbx: the closing brace's line entry is line 830
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CreateStaticInstance is line 833, but line 847 is the first free one
// match: 0x0111E750
// Asura_Physics_RigidBodyInstance::CreateStaticInstance
int Asura_Physics_RigidBodyInstance::CreateStaticInstance()
{
    // pdbx: partial lift (2 of 50 instructions unrecognised)
    Asura_Physics_RigidBodyInstance *pxInstance;
    int iHandle;
    iHandle = Asura_Physics_RigidBodyInstance::s_xInstancePool.Allocate();
    if (iHandle == -1) {
        return iHandle;
    }
    pxInstance = Asura_Physics_RigidBodyInstance::s_xInstancePool.GetPointer(iHandle);
    if (pxInstance == NULL) {
        ASURA_ASSERT(pxInstance, "Out of memory?");
        // unrec +0x009A: or eax, 0xffffffff
        // unrec +0x009D: jmp 0x111e825
    }
    pxInstance->AddToList(&Asura_Physics_RigidBodyInstance::s_pxStaticList);
    pxInstance->InitialiseInstanceAfterCreation(iHandle);
    pxInstance->m_uAllBitFlags = pxInstance->m_uAllBitFlags | 32;
    Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();
    return iHandle;
} // pdbx: the closing brace's line entry is line 859
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CreateExternallyControlledInstance is line 862, but line 871 is the first free one
// match: 0x0111E880
// Asura_Physics_RigidBodyInstance::CreateExternallyControlledInstance
int Asura_Physics_RigidBodyInstance::CreateExternallyControlledInstance()
{
    // pdbx: partial lift (2 of 49 instructions unrecognised)
    Asura_Physics_RigidBodyInstance *pxInstance;
    int iHandle;
    iHandle = Asura_Physics_RigidBodyInstance::s_xInstancePool.Allocate();
    if (iHandle == -1) {
        return iHandle;
    }
    pxInstance = Asura_Physics_RigidBodyInstance::s_xInstancePool.GetPointer(iHandle);
    if (pxInstance == NULL) {
        ASURA_ASSERT(pxInstance, "Out of memory?");
        // unrec +0x009A: or eax, 0xffffffff
        // unrec +0x009D: jmp 0x111e950
    }
    pxInstance->AddToList(&Asura_Physics_RigidBodyInstance::s_pxExternallyControlledList);
    pxInstance->InitialiseInstanceAfterCreation(iHandle);
    pxInstance->m_uAllBitFlags = pxInstance->m_uAllBitFlags | 64;
    return iHandle;
} // pdbx: the closing brace's line entry is line 885
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CreateVehicle is line 889, but line 894 is the first free one








// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::Destroy is line 895, but line 903 is the first free one
// match: 0x0111EA50
// Asura_Physics_RigidBodyInstance::Destroy
void Asura_Physics_RigidBodyInstance::Destroy(const int iHandle)
{
    Asura_Physics_RigidBodyInstance *pxInstance;
    pxInstance = Asura_Physics_RigidBodyInstance::GetInstancePointer(iHandle);
    if (pxInstance == NULL) {
        return;
    }
    pxInstance->RemoveFromCurrentList();
    if (pxInstance->m_pxRestFrame != NULL) {
        if (pxInstance->HasOwnRestFrame()) {
            Asura_Physics_RestFrame::Destroy(pxInstance->m_pxRestFrame);
        } else {
            pxInstance->UnlinkFromRestFrame();
        }
    }
    Asura_Physics_Pairing::RemovePairingsUsingInstance(pxInstance);
    if (pxInstance->m_pxDefinition != NULL) {

        if (pxInstance->m_pxDefinition != NULL) {
        } else {
        }
        pxInstance->m_pxDefinition = NULL;
    }

    operator delete[](pxInstance->m_pxObjectVertexPosition);
    operator delete[](pxInstance->m_pxObjectVertexPrevPosition);

    pxInstance->m_pxObjectVertexPosition = NULL;
    pxInstance->m_pxObjectVertexPrevPosition = NULL;


    if (pxInstance->IsStatic()) {


        Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();
    }


    pxInstance->m_xConstraintList.Clear();






    Asura_Physics_RigidBodyInstance::s_xInstancePool.Deallocate(iHandle);

}
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::FlushCachedData is line 957, but line 954 is the first free one
// match: 0x0111EC80
// Asura_Physics_RigidBodyInstance::FlushCachedData
void Asura_Physics_RigidBodyInstance::FlushCachedData()
{
    m_xContactClusterList.Reset();
    m_xEnvironmentCache.Flush();


    ClearCollisionReports();
}
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::FlushCachedDataForAllInstances is line 968, but line 965 is the first free one
// match: 0x0111ED00
// Asura_Physics_RigidBodyInstance::FlushCachedDataForAllInstances
void Asura_Physics_RigidBodyInstance::FlushCachedDataForAllInstances()
{
    Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance> xIt = Asura_Physics_RigidBodyInstance::s_xInstancePool.GetIterator();
    xIt.Begin();
    for (; !xIt.End(); xIt.Next()) {
        xIt.GetCurrentPointer()->FlushCachedData();
    }
} // pdbx: the closing brace's line entry is line 974
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetHalfExtents is line 977, but line 976 is the first free one
















// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetSupportFeature is line 984, but line 993 is the first free one



















































































































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::InitialiseFromDefinition is line 1113, but line 1141 is the first free one




























// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetVelocitiesOfBody is line 1153, but line 1170 is the first free one
// match: 0x01120350
// Asura_Physics_RigidBodyInstance::GetVelocitiesOfBody
void Asura_Physics_RigidBodyInstance::GetVelocitiesOfBody(Asura_AVector3 &xLinearVelocity, Asura_AVector3 &xAngularVelocity) const
{
    xLinearVelocity = m_xBodyState.m_xLinearVelocity;
    xAngularVelocity = m_xBodyState.m_xAngularVelocity;
} // pdbx: the closing brace's line entry is line 1156
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CalculateVelocityOfPointOnBody is line 1159, but line 1178 is the first free one














// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetVelocitiesOfBody is line 1164, but line 1193 is the first free one
// match: 0x01120510
// Asura_Physics_RigidBodyInstance::SetVelocitiesOfBody
void Asura_Physics_RigidBodyInstance::SetVelocitiesOfBody(const Asura_AVector3 &xLinearVelocity, const Asura_AVector3 &xAngularVelocity)
{
    m_xBodyState.m_xLinearVelocity = xLinearVelocity;
    m_xBodyState.m_xAngularVelocity = xAngularVelocity;
} // pdbx: the closing brace's line entry is line 1167
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetAngularVelocityOfBody is line 1170, but line 1201 is the first free one
// match: 0x01120590
// Asura_Physics_RigidBodyInstance::SetAngularVelocityOfBody
void Asura_Physics_RigidBodyInstance::SetAngularVelocityOfBody(const Asura_AVector3 &xAngularVelocity)
{
    m_xBodyState.m_xAngularVelocity = xAngularVelocity;
} // pdbx: the closing brace's line entry is line 1172
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetLinearVelocityOfBody is line 1175, but line 1208 is the first free one
// match: 0x011205F0
// Asura_Physics_RigidBodyInstance::SetLinearVelocityOfBody
void Asura_Physics_RigidBodyInstance::SetLinearVelocityOfBody(const Asura_AVector3 &xLinearVelocity)
{
    m_xBodyState.m_xLinearVelocity = xLinearVelocity;
} // pdbx: the closing brace's line entry is line 1177
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::ZeroMomentum is line 1181, but line 1215 is the first free one
// match: 0x01120650
// Asura_Physics_RigidBodyInstance::ZeroMomentum
void Asura_Physics_RigidBodyInstance::ZeroMomentum()
{
    m_xBodyState.m_xLinearVelocity.Zero();
    m_xBodyState.m_xAngularVelocity.Zero();
    m_xJumpVelocity.Zero();
} // pdbx: the closing brace's line entry is line 1186
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::ZeroAngularMomentum is line 1189, but line 1224 is the first free one
// match: 0x011206D0
// Asura_Physics_RigidBodyInstance::ZeroAngularMomentum
void Asura_Physics_RigidBodyInstance::ZeroAngularMomentum()
{
    Asura_AVector3 xZeroVector;
    xZeroVector.Zero();
    SetAngularVelocityOfBody(xZeroVector);
} // pdbx: the closing brace's line entry is line 1193
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::ZeroLinearMomentum is line 1196, but line 1233 is the first free one
// match: 0x01120780
// Asura_Physics_RigidBodyInstance::ZeroLinearMomentum
void Asura_Physics_RigidBodyInstance::ZeroLinearMomentum()
{
    Asura_AVector3 xZeroVector;
    xZeroVector.Zero();
    SetLinearVelocityOfBody(xZeroVector);
} // pdbx: the closing brace's line entry is line 1200
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetGravityScale is line 1203, but line 1242 is the first free one
// match: 0x01120830
// Asura_Physics_RigidBodyInstance::GetGravityScale
float Asura_Physics_RigidBodyInstance::GetGravityScale() const
{
    return m_fGravityScale;
} // pdbx: the closing brace's line entry is line 1205
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetGravityScale is line 1207, but line 1249 is the first free one
// match: 0x01120870
// Asura_Physics_RigidBodyInstance::SetGravityScale
void Asura_Physics_RigidBodyInstance::SetGravityScale(float fGravityScale)
{
    m_fGravityScale = fGravityScale;
} // pdbx: the closing brace's line entry is line 1209
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetGravityDirection is line 1212, but line 1256 is the first free one









// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetOwnGravityDirection is line 1224, but line 1266 is the first free one
// match: 0x01120930
// Asura_Physics_RigidBodyInstance::GetOwnGravityDirection
const Asura_AVector3 &Asura_Physics_RigidBodyInstance::GetOwnGravityDirection() const
{
    return m_xOwnGravityDirection;
} // pdbx: the closing brace's line entry is line 1226
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetOwnGravityDirection is line 1229, but line 1273 is the first free one
// match: 0x01120970
// Asura_Physics_RigidBodyInstance::SetOwnGravityDirection
void Asura_Physics_RigidBodyInstance::SetOwnGravityDirection(const Asura_AVector3 &xDirection)
{
    m_xOwnGravityDirection = xDirection;
    m_xOwnGravityDirection.Normalise();
} // pdbx: the closing brace's line entry is line 1233
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetDrag is line 1236, but line 1281 is the first free one










// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetAngularDrag is line 1255, but line 1292 is the first free one










// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::MoveBase is line 1274, but line 1303 is the first free one




























































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::Integrate is line 1399, but line 1396 is the first free one
// match: 0x01121310
// Asura_Physics_RigidBodyInstance::Integrate
void Asura_Physics_RigidBodyInstance::Integrate(const Asura_AVector3 &xLinearVelocity, const Asura_AVector3 &xAngularVelocity)
{
    m_xBodyState.m_xCentreOfMass += xLinearVelocity;
    Asura_AMatrix3x3 xDelta;
    xDelta.Tilde(xAngularVelocity);
    xDelta = m_xBodyState.m_xOrientation * xDelta;
    m_xBodyState.m_xOrientation.Add(xDelta);
    m_xBodyState.m_xOrientation.Orthogonalise();
    HandleOrientationConstraints();

    CalculateWorldInvInertiaTensor();
}
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::PreMoveActor is line 1414, but line 1411 is the first free one























// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::MoveActor is line 1438, but line 1435 is the first free one




















































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetOrientation is line 2550, but line 2576 is the first free one
// match: 0x01125760
// Asura_Physics_RigidBodyInstance::SetOrientation
void Asura_Physics_RigidBodyInstance::SetOrientation(const Asura_AMatrix3x3 &xNewOrientation, bool bRotateAroundCentreOfMass)
{
    if (IsStatic()) {
        Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();
    } else {
        if (IsExternallyControlled()) {
            WakeUp();
        }
    }
    if (bRotateAroundCentreOfMass) {
        m_xBodyState.m_xOrientation = xNewOrientation;
        CalculateRenderingPosition();
        CalculateWorldInvInertiaTensor();
        if (m_pxDefinition == NULL) {
            return;
        }
    } else {
        CalculateRenderingPosition();
        m_xBodyState.m_xOrientation = xNewOrientation;
        CalculateWorldInvInertiaTensor();
        if (m_pxDefinition == NULL) {
            return;
        }
        Asura_AVector3 xOldOffset = m_xBodyState.m_xPreviousCentreOfMass - m_xBodyState.m_xCentreOfMass;
        m_xBodyState.m_xCentreOfMass = m_xInstancePosition + m_pxDefinition->GetOBBCentreOffset() * m_xBodyState.m_xOrientation;
        m_xBodyState.m_xPreviousCentreOfMass = xOldOffset + m_xBodyState.m_xCentreOfMass;
    }
    SetCollisionTestAABB(false);
} // pdbx: the closing brace's line entry is line 2590
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetPosition is line 2593, but line 2608 is the first free one























































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::TeleportTo is line 2670, but line 2696 is the first free one

































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::WakeUp is line 2727, but line 2730 is the first free one
// match: 0x01126050
// Asura_Physics_RigidBodyInstance::WakeUp
void Asura_Physics_RigidBodyInstance::WakeUp()
{
    Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *> *pxConstraintNode;
    if (IsStatic()) {
        return;
    }
    m_uAllBitFlags = m_uAllBitFlags & 0xFFFFFFFD;
    m_fTimeMotionless = 0.0f;
    pxConstraintNode = m_xConstraintList.GetFirstNode();
    for (; pxConstraintNode != NULL; pxConstraintNode = pxConstraintNode->GetNext()) {
        pxConstraintNode->GetData();
        pxConstraintNode->GetData()->WakeUp();
    }
} // pdbx: the closing brace's line entry is line 2742
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::HasContacts is line 2747, but line 2747 is the first free one
// match: 0x01126120
// Asura_Physics_RigidBodyInstance::HasContacts
bool Asura_Physics_RigidBodyInstance::HasContacts() const
{
    return false;
} // pdbx: the closing brace's line entry is line 2749
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::TestForNewContacts is line 2754, but line 2754 is the first free one






































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::TestForNewContacts_OBB is line 2796, but line 2793 is the first free one




















































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::TestForNewContacts_SphereStack is line 2849, but line 2846 is the first free one


























































































































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::TestForNewContacts_ObjectVertices is line 3004, but line 3001 is the first free one









































































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::TestForNewContacts_Edges is line 3110, but line 3107 is the first free one








































































































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::TestForNewContacts_EnvironmentVertices is line 3233, but line 3244 is the first free one































































































































































































































































































































































































































































































































































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CalculateAllCollisionResponses is line 3823, but line 3820 is the first free one






































































































































































































































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::AddContactPosition is line 4086, but line 4083 is the first free one
// match: 0x0112A170
// Asura_Physics_RigidBodyInstance::AddContactPosition
void Asura_Physics_RigidBodyInstance::AddContactPosition(const Asura_AVector3 &xPosition, const Asura_AVector3 &xNormal, float fPenetration)
{
    // pdbx: partial lift (1 of 21 instructions unrecognised)
    // unrec +0x002F: je 0x112a1d1
    RegisterCollision(xNormal);
    m_xContactClusterList.AddContactPosition(m_xBodyState.m_xCentreOfMass, xPosition, xNormal, fPenetration);
}

















// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::ClearObstructionFlags is line 4113, but line 4110 is the first free one
// match: 0x0112A2F0
// Asura_Physics_RigidBodyInstance::ClearObstructionFlags
void Asura_Physics_RigidBodyInstance::ClearObstructionFlags()
{
    if (Asura_Physics_System::IsFirstUpdateThisFrame()) {
        m_uAllBitFlags = m_uAllBitFlags & 0xF7FFFFFF;
        m_uAllBitFlags = m_uAllBitFlags & 0xEFFFFFFF;
        m_uAllBitFlags = m_uAllBitFlags & 0xDFFFFFFF;
        m_uAllBitFlags = m_uAllBitFlags & 0xFDFFFFFF | (m_uAllBitFlags >> 26 & 1 & 1) << 25;
        m_uAllBitFlags = m_uAllBitFlags & 0xFBFFFFFF;
    }
}
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::HandleOrientationConstraints is line 4126, but line 4123 is the first free one




















































































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetCollisionTestAABB is line 4242, but line 4240 is the first free one

























































































































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CalculateRenderingPosition is line 4311, but line 4362 is the first free one









// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::IsWideAwake is line 4318, but line 4372 is the first free one














// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CheckSleepStatus is line 4328, but line 4387 is the first free one




































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetPositionOnInstanceFace is line 4392, but line 4424 is the first free one














// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetInstanceFaceNormal is line 4396, but line 4439 is the first free one
// match: 0x0112B960
// Asura_Physics_RigidBodyInstance::GetInstanceFaceNormal
void Asura_Physics_RigidBodyInstance::GetInstanceFaceNormal(Asura_AVector3 &xNormal, const unsigned int uFace)
{
    xNormal = m_pxDefinition->m_pxObjectMesh->GetFaceNormal(uFace) * m_xBodyState.m_xOrientation;
} // pdbx: the closing brace's line entry is line 4398
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetExtentsAlongAxis is line 4401, but line 4446 is the first free one


















































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetCentreAndHalfExtentAlongAxis is line 4414, but line 4497 is the first free one
// match: 0x0112BC00
// Asura_Physics_RigidBodyInstance::GetCentreAndHalfExtentAlongAxis
void Asura_Physics_RigidBodyInstance::GetCentreAndHalfExtentAlongAxis(const Asura_AVector3 &xAxis, float &fCentre, float &fHalfExtent) const
{
    // pdbx: partial lift (39 of 71 instructions unrecognised)
    // unrec +0x0054: push ecx
    // unrec +0x0055: fstp dword ptr [esp]
    // unrec +0x0058: call 0x111e3c0
    // unrec +0x0063: fstp dword ptr [ebp - 0x128]
    // unrec +0x0069: call 0xaf6ddb
    // unrec +0x006E: mov ecx, eax
    // unrec +0x0070: call 0xb1e796
    // unrec +0x0075: fmul dword ptr [ebp - 0x128]
    // unrec +0x0085: fstp dword ptr [ebp - 0x12c]
    // unrec +0x008B: call 0xb1ca72
    // unrec +0x0090: mov ecx, eax
    // unrec +0x0092: call 0xb0062e
    // unrec +0x0097: push eax
    // unrec +0x009B: call 0xb0b227
    // unrec +0x00A0: push ecx
    // unrec +0x00A1: fstp dword ptr [esp]
    // unrec +0x00A4: call 0x111e3c0
    // unrec +0x00AF: fstp dword ptr [ebp - 0x130]
    // unrec +0x00B5: call 0xaf6ddb
    // unrec +0x00BA: mov ecx, eax
    // unrec +0x00BC: call 0xaeae0f
    // unrec +0x00C1: fmul dword ptr [ebp - 0x130]
    // unrec +0x00C7: fadd dword ptr [ebp - 0x12c]
    // unrec +0x00D7: fstp dword ptr [ebp - 0x134]
    // unrec +0x00DD: call 0xb1ca72
    // unrec +0x00E2: mov ecx, eax
    // unrec +0x00E4: call 0xae972b
    // unrec +0x00E9: push eax
    // unrec +0x00ED: call 0xb0b227
    // unrec +0x00F2: push ecx
    // unrec +0x00F3: fstp dword ptr [esp]
    // unrec +0x00F6: call 0x111e3c0
    // unrec +0x0101: fstp dword ptr [ebp - 0x138]
    // unrec +0x0107: call 0xaf6ddb
    // unrec +0x010C: mov ecx, eax
    // unrec +0x010E: call 0xb1f2d1
    // unrec +0x0113: fmul dword ptr [ebp - 0x138]
    // unrec +0x0119: fadd dword ptr [ebp - 0x134]
    // unrec +0x0122: fstp dword ptr [eax]
    fCentre = GetCollisionMeshCentre() * xAxis;
} // pdbx: the closing brace's line entry is line 4421
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetIgnore is line 4424, but line 4544 is the first free one
// match: 0x0112BDA0
// Asura_Physics_RigidBodyInstance::SetIgnore
void Asura_Physics_RigidBodyInstance::SetIgnore(bool bIgnore)
{
    m_uAllBitFlags = m_uAllBitFlags & 0xFFFFFFFB | (bIgnore & 1) << 2;
    if (bIgnore) {
        FlushCachedData();
    }
    if (IsStatic()) {
        Asura_Physics_Broadphase_System::NotifyOfChangeToStaticObjects();
    }
} // pdbx: the closing brace's line entry is line 4440
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::SetUseAsRestFrame is line 4443, but line 4557 is the first free one
// match: 0x0112BE40
// Asura_Physics_RigidBodyInstance::SetUseAsRestFrame
void Asura_Physics_RigidBodyInstance::SetUseAsRestFrame(bool bUseAsRestFrame)
{
    // pdbx: partial lift (3 of 21 instructions unrecognised)
    if (bUseAsRestFrame) {
        // unrec +0x003A: je 0x112be7e
        // unrec +0x003C: jmp 0x112be8e
        UnlinkFromRestFrame();
        CreateOwnRestFrame();
        return;
    }
    // unrec +0x005F: je 0x112bea9
    DestroyOwnRestFrame();
} // pdbx: the closing brace's line entry is line 4467
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::LinkToRestFrame is line 4469, but line 4573 is the first free one
// match: 0x0112BEE0
// Asura_Physics_RigidBodyInstance::LinkToRestFrame
void Asura_Physics_RigidBodyInstance::LinkToRestFrame(Asura_Physics_RestFrame *pxRestFrame)
{
    if (m_pxRestFrame == pxRestFrame) {
        return;
    }
    UnlinkFromRestFrame();
    pxRestFrame->Link();
    m_pxRestFrame = pxRestFrame;
} // pdbx: the closing brace's line entry is line 4476
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::UnlinkFromRestFrame is line 4479, but line 4585 is the first free one
// match: 0x0112BF60
// Asura_Physics_RigidBodyInstance::UnlinkFromRestFrame
void Asura_Physics_RigidBodyInstance::UnlinkFromRestFrame()
{
    if (m_pxRestFrame != NULL) {
        if (!HasOwnRestFrame()) {
            m_pxRestFrame->Unlink();
            m_pxRestFrame = NULL;
        }
    }
} // pdbx: the closing brace's line entry is line 4485
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::MoveWithRestFrame is line 4488, but line 4597 is the first free one
// match: 0x0112BFF0
// Asura_Physics_RigidBodyInstance::MoveWithRestFrame
void Asura_Physics_RigidBodyInstance::MoveWithRestFrame()
{
    if (m_pxRestFrame != NULL) {
        if (HasOwnRestFrame()) {
            return;
        }
        if (Asura_Physics_System::IsFirstUpdateThisFrame()) {
            m_pxRestFrame->TransformPosition(m_xBodyState.m_xCentreOfMass);
            m_pxRestFrame->TransformOrientation(m_xBodyState.m_xOrientation);
        }
        UnlinkFromRestFrame();
    }
} // pdbx: the closing brace's line entry is line 4501
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CreateOwnRestFrame is line 4504, but line 4613 is the first free one
// match: 0x0112C0B0
// Asura_Physics_RigidBodyInstance::CreateOwnRestFrame
void Asura_Physics_RigidBodyInstance::CreateOwnRestFrame()
{
    m_pxRestFrame = Asura_Physics_RestFrame::Create(this);
    m_uAllBitFlags = m_uAllBitFlags | 1024;
} // pdbx: the closing brace's line entry is line 4507
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::DestroyOwnRestFrame is line 4510, but line 4621 is the first free one
// match: 0x0112C130
// Asura_Physics_RigidBodyInstance::DestroyOwnRestFrame
void Asura_Physics_RigidBodyInstance::DestroyOwnRestFrame()
{
    Asura_Physics_RestFrame::Destroy(m_pxRestFrame);
    m_pxRestFrame = NULL;
    m_uAllBitFlags = m_uAllBitFlags & 0xFFFFFBFF;
} // pdbx: the closing brace's line entry is line 4514
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::HasRestFrameFrom is line 4517, but line 4630 is the first free one
// match: 0x0112C1C0
// Asura_Physics_RigidBodyInstance::HasRestFrameFrom
bool Asura_Physics_RigidBodyInstance::HasRestFrameFrom(const Asura_Physics_RigidBodyInstance *pxOtherInstance) const
{
    // pdbx: partial lift (1 of 53 instructions unrecognised)
    ASURA_ASSERT(pxOtherInstance, "Asura_Physics_RigidBodyInstance::HasRestFrameFrom - other instance is null");
    if (pxOtherInstance == this && pxOtherInstance != this) {
        return true;
    }
    // unrec +0x0099: jne 0x112c296
    if (m_pxRestFrame != NULL && pxOtherInstance != NULL && pxOtherInstance != NULL && pxOtherInstance->m_pxRestFrame == m_pxRestFrame) {
        return true;
    }
    return false;
} // pdbx: the closing brace's line entry is line 4531
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::GetOwnedRestFrame is line 4534, but line 4646 is the first free one
// match: 0x0112C2F0
// Asura_Physics_RigidBodyInstance::GetOwnedRestFrame
Asura_Physics_RestFrame *Asura_Physics_RigidBodyInstance::GetOwnedRestFrame() const
{
    // pdbx: partial lift (2 of 11 instructions unrecognised)
    // unrec +0x0032: je 0x112c335
    // unrec +0x0043: jmp 0x112c33f
    return NULL;
} // pdbx: the closing brace's line entry is line 4536
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::HasMatchingRestFrame is line 4539, but line 4656 is the first free one
// match: 0x0112C370
// Asura_Physics_RigidBodyInstance::HasMatchingRestFrame
bool Asura_Physics_RigidBodyInstance::HasMatchingRestFrame(const Asura_Physics_RestFrame *pxRestFrame) const
{
    ASURA_ASSERT(pxRestFrame, "Asura_Physics_RigidBodyInstance::HasMatchingRestFrame - rest frame is null");
    if (pxRestFrame != NULL && pxRestFrame == m_pxRestFrame) {
    } else {
    }
    return false;
} // pdbx: the closing brace's line entry is line 4543
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::ClearCollisionReports is line 4548, but line 4667 is the first free one
// match: 0x0112C450
// Asura_Physics_RigidBodyInstance::ClearCollisionReports
void Asura_Physics_RigidBodyInstance::ClearCollisionReports()
{
    m_pxObjectCollisionReports = NULL;
    m_pxEnvironmentCollisionReports = NULL;
    m_uAllBitFlags = m_uAllBitFlags & 0xFFF7FFFF;
} // pdbx: the closing brace's line entry is line 4554
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::AddObjectCollisionReport is line 4557, but line 4676 is the first free one



























// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::AddEnvironmentCollisionReport is line 4599, but line 4704 is the first free one









































// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::AddConstraint is line 4657, but line 4746 is the first free one
// match: 0x0112CA00
// Asura_Physics_RigidBodyInstance::AddConstraint
void Asura_Physics_RigidBodyInstance::AddConstraint(Asura_Physics_Constraint *const pxConstraint)
{
    m_xConstraintList.PushFront(pxConstraint);
} // pdbx: the closing brace's line entry is line 4659
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::RemoveConstraint is line 4662, but line 4753 is the first free one
// match: 0x0112CA60
// Asura_Physics_RigidBodyInstance::RemoveConstraint
void Asura_Physics_RigidBodyInstance::RemoveConstraint(const Asura_Physics_Constraint *const pxConstraint)
{
    Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *> *pxItr;
    pxItr = m_xConstraintList.GetFirstNode();
    for (; pxItr != NULL; pxItr = pxItr->GetNext()) {
        pxItr->GetData();
        if (pxItr->GetData() == pxConstraint) {
            m_xConstraintList.Erase(pxItr);
            return;
        }
    }
} // pdbx: the closing brace's line entry is line 4671
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::ClearConstraints is line 4674, but line 4768 is the first free one
// match: 0x0112CB10
// Asura_Physics_RigidBodyInstance::ClearConstraints
void Asura_Physics_RigidBodyInstance::ClearConstraints()
{
    m_xConstraintList.Clear();
} // pdbx: the closing brace's line entry is line 4676
// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::CalculateCollisionResponseCentreOfMass is line 4679, but line 4775 is the first free one
// match: 0x0112CB70
// Asura_Physics_RigidBodyInstance::CalculateCollisionResponseCentreOfMass
void Asura_Physics_RigidBodyInstance::CalculateCollisionResponseCentreOfMass(Asura_AVector3 &xCentreOfMass) const
{
    // pdbx: partial lift (13 of 61 instructions unrecognised)
    if (IsActor()) {
        if (GetActorMoveAsVehicle()) {
            CalculateRenderingPosition();
            // unrec +0x0077: push ecx
            // unrec +0x0078: fstp dword ptr [esp]
            // unrec +0x0096: call 0xafc22c
            // unrec +0x009B: push eax
            // unrec +0x00B1: push ecx
            // unrec +0x00B2: fstp dword ptr [esp]
            // unrec +0x00D0: call 0xafc22c
            // unrec +0x00D5: push eax
            // unrec +0x00E3: call 0xae315a
            // unrec +0x00E8: mov ecx, eax
            // unrec +0x00EA: call 0xae315a
            // unrec +0x00EF: push eax
            // unrec +0x00F3: call 0xb1030d
            return;
        }
    }
    xCentreOfMass = m_xBodyState.m_xCentreOfMass;
} // pdbx: the closing brace's line entry is line 4694
// pdbx: overlap: the first line entry of RenderBoundingBox is line 4698, but line 4802 is the first free one





// pdbx: overlap: the first line entry of Asura_Physics_RigidBodyInstance::DebuggingRender is line 4708, but line 4808 is the first free one






































































































































































































// pdbx: overlap: the first line entry of Asura_Physics_EnvironmentCollisionReport::GetPolyFlags is line 5009, but line 5007 is the first free one
// match: 0x0112E410
// Asura_Physics_EnvironmentCollisionReport::GetPolyFlags
unsigned short Asura_Physics_EnvironmentCollisionReport::GetPolyFlags() const
{
    return Asura_Physics_Environment::GetFaceFlags(m_uFaceID);
} // pdbx: the closing brace's line entry is line 5011



















































































































































// pdbx: globals the PDB places in Asura_Physics_RigidBody.obj (their lines are not recorded):
//   0x01994AB4  const float fTWIST_FRICTION_SCALE;
//   0x01994AB8  const float fMOTIONLESS_SPEED_THRESHOLD;
//   0x01994ABC  const float fMOTIONLESS_ANGULAR_SPEED_THRESHOLD;
//   0x01994AC0  const float fMOTIONLESS_TIME_THRESHOLD;
//   0x01994AC4  const float fAXIALLYALIGNED_DIST_THRESHOLD;
//   0x01994AC8  const float fAXIALLYALIGNED_MOVEMENT_THRESHOLD;
//   0x01994ACC  const float fPRECOLLISION_MOVEMENT_THRESHOLD;
//   0x01994AD0  const float fPOSTCOLLISION_MOVEMENT_THRESHOLD;
//   0x01994AD4  const float fVERTICAL_BOUNDARY;
//   0x01994AD8  const float fEDGE_AS_FLOOR_THRESHOLD;
//   0x01994ADC  const float fDEFAULT_AIR_DRAG;
//   0x01994AE0  const float fDEFAULT_ELASTICITY;
//   0x01994AE4  const float fDEFAULT_FRICTION;
//   0x01994AE8  const float fDEFAULT_ANGULAR_DRAG;
//   0x01994AEC  const float fSELF_RIGHTING_CONSTRAINT;
//   0x01994AF0  const float fASURA_PHYSICS_ACTOR_MOVEMENT_DEADZONE;
//   0x01994AF4  const float fACTOR_SLIDE_OFF_MOVEMENT_OVERRIDE_SPEED;
//   0x01994AF8  const float fACTOR_SLIDE_OFF_JUMP_SPEED_LIMIT;
//   0x01994B00  const float LargeFloat;
//   0x01994B04  const float Pi;
//   0x01A2FC3C  bool dbg_bDrawEdges;
//   0x01A2FC3D  bool dbg_bPhysicsCullDebugRender;
//   0x01A2FC40  float dbg_fActorVehicle_MaxSquareExtent;
//   0x01A2FC44  float dbg_fActorVehicle_AngularVelModifier;
//   0x01A2FC48  float dbg_fActorVehicle_CoMDistanceShift;
//   0x01A2FC4C  float dbg_fActorVehicle_GroundingSpeed;
//   0x01A2FC50  float dbg_fActorVehicle_GroundTestDistanceModifier;
//   0x01A2FC54  float dbg_fActorVehicle_GroundTestDistanceDelta;
//   0x01A2FC58  float dbg_fActorVehicle_GroundAlignmentDeadZone;
//   0x01A2FC5C  float dbg_fActorVehicle_UpDistance;
//   0x01A2FC60  float dbg_fActorVehicle_DownDistance;
//   0x01A2FC64  float dbg_fActorVehicle_AngleTestX;
//   0x01A2FC68  float dbg_fActorVehicle_AngleTestZ;
//   0x01A2FC6C  float dbg_fActorVehicle_CoMDistanceShiftZ;
//   0x01A2FC70  float dbg_fActorVehicle_SelfRightingDeltaAng;
//   0x01A2FC74  float dbg_fActorVehicle_SelfRightingCosine;
//   0x01A2FC78  float dbg_fActorVehicle_SelfRightingSine;
//   0x01A2FC7C  float dbg_fPhysicsMaxDebugRenderDist;
//   0x01BD17E8  bool dbg_bOnlyUseLinearProjection;
//   0x01BD17EC  float dbg_fActorVehicle_CoMDistanceShiftY;
//   0x01BD17F0  Asura_Physics_RigidBodyInstance *Asura_Physics_RigidBodyInstance::s_pxDynamicList;
//   0x01BD17F4  Asura_Physics_RigidBodyInstance *Asura_Physics_RigidBodyInstance::s_pxExternallyControlledList;
//   0x01BD17F8  Asura_Physics_RigidBodyInstance *Asura_Physics_RigidBodyInstance::s_pxStaticList;
//   0x01BD1810  const float Deg180;
//   0x01BD1814  const float Deg360;

// pdbx: functions the PDB places in Asura_Physics_RigidBody.obj whose lines are in other files (or that have none):
//   0x018C7F30  Asura_Maths::`dynamic initializer for 'Deg180''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:163
//   0x018C7F80  Asura_Maths::`dynamic initializer for 'Deg360''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:165
//   0x0112F500  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:707
//   0x0112F840  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:730
//   0x0112F130  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::~Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:738
//   0x0112F280  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::Allocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:745
//   0x0112F340  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::Deallocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:757
//   0x0112F0B0  Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>::Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:813
//   0x0112EB70  Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>::Begin  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:828
//   0x0112ECB0  Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>::End  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:856
//   0x0112ED40  Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>::Next  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:861
//   0x0112EE40  Asura_TrackingHandlePool_Iterator<Asura_Physics_RigidBodyInstance>::GetCurrentPointer  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:885
//   0x0112FF70  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:908
//   0x0112FFD0  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::~Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:917
//   0x0112E7B0  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::GetIterator  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:922
//   0x0112E810  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::Reset  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:927
//   0x0112E8B0  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::Allocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:933
//   0x0112E960  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::Deallocate  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:963
//   0x0112EF70  Asura_TrackingHandlePool<Asura_Physics_RigidBodyInstance>::AddANewPool  c:\sourcecode\asura_root\asura\independent\core\asura_mempool.h:1040
//   0x011255F0  Asura_Physics_System::GetUseNewVehicleMethod  c:\sourcecode\asura_root\asura\independent\physics\asura_physics.h:55
//   0x0112D980  Asura_Physics_System::GetDisplayDebugEnvCaches  c:\sourcecode\asura_root\asura\independent\physics\asura_physics.h:71
//   0x0112D9C0  Asura_Physics_System::GetDisplayBroadPhaseBBs  c:\sourcecode\asura_root\asura\independent\physics\asura_physics.h:76
//   0x0112C670  Asura_Physics_ObjectCollisionReport::GetPhysicsHandle  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionreport.h:32
//   0x0112C6B0  Asura_Physics_ObjectCollisionReport::GetNextReport  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionreport.h:37
//   0x0112C980  Asura_Physics_EnvironmentCollisionReport::GetFaceID  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionreport.h:61
//   0x0112C9C0  Asura_Physics_EnvironmentCollisionReport::GetNextReport  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_collisionreport.h:82
//   0x011291A0  Asura_Physics_ContactCluster::GetNumberOfContacts  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:25
//   0x011291E0  Asura_Physics_ContactCluster::GetContactNormal  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:30
//   0x01129220  Asura_Physics_ContactCluster::GetContactPosition  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:35
//   0x01129AB0  Asura_Physics_ContactCluster::GetNextCluster  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:55
//   0x0112A130  Asura_Physics_ContactCluster::GetPlanePenetrationConstant  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_contactcluster.h:60
//   0x01125630  Asura_Physics_VehicleQuery_Results::GetDistanceAllowed  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_movementquery.h:227
//   0x01125670  Asura_Physics_VehicleQuery_Results::GetLastCollisionNormal  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_movementquery.h:228
//   0x0112EAA0  Asura_MempoolHashListTemplate<Asura_Physics_Pairing>::RemoveNodesUsingInstance  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_pairing.h:159
//   0x0111EC30  Asura_Physics_Pairing::RemovePairingsUsingInstance  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_pairing.h:245
//   0x011211E0  Asura_Physics_RigidBodyInstance::GetForceEffect  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbody.h:134
//   0x01121220  Asura_Physics_RigidBodyInstance::GetGameTimeScaledDrag  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbody.h:304
//   0x01121260  Asura_Physics_RigidBodyInstance::GetGameTimeScaledAngularDrag  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbody.h:305
//   0x0112F760  Asura_Physics_RigidBodyInstance::Asura_Physics_RigidBodyInstance  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbody.h:828
//   0x0112F480  Asura_Physics_RigidBodyInstance::~Asura_Physics_RigidBodyInstance  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbody.h:829
//   0x01128150  Asura_Physics_RigidBody_ObjectEdge::GetNormal  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:26
//   0x01128190  Asura_Physics_RigidBody_ObjectEdge::GetFirstVertexIndex  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:31
//   0x011281D0  Asura_Physics_RigidBody_ObjectEdge::GetSecondVertexIndex  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:36
//   0x01120280  Asura_Physics_RigidBody_ObjectMesh::GetNumberOfVertices  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:80
//   0x011202C0  Asura_Physics_RigidBody_ObjectMesh::GetVertexPosition  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:85
//   0x01127970  Asura_Physics_RigidBody_ObjectMesh::GetVertexNormal  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:90
//   0x01128210  Asura_Physics_RigidBody_ObjectMesh::GetNumberOfEdges  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:97
//   0x01128250  Asura_Physics_RigidBody_ObjectMesh::GetEdge  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:102
//   0x011285B0  Asura_Physics_RigidBody_ObjectMesh::GetNumberOfFaces  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:109
//   0x0112B910  Asura_Physics_RigidBody_ObjectMesh::GetVertexIndexOnFace  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:114
//   0x0112B9F0  Asura_Physics_RigidBody_ObjectMesh::GetFaceNormal  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:119
//   0x01120310  Asura_Physics_RigidBodyDefinition::GetOBBCentreOffset  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:200
//   0x0112D930  Asura_Physics_RigidBodyDefinition::HasCollisionMesh  c:\sourcecode\asura_root\asura\independent\physics\asura_physics_rigidbodydefinition.h:204
//   0x0112FD50  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:34
//   0x0112EE80  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::GetData  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:36
//   0x0112EEC0  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::GetNext  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:37
//   0x0112FDB0  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::GetPrev  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:38
//   0x0112FDF0  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::SetNext  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:40
//   0x0112FE40  Asura_Physics_Constraint_ListNode<Asura_Physics_Constraint *>::SetPrev  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:41
//   0x0112E720  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::GetFirstNode  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:67
//   0x0112E760  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::IsEmpty  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:78
//   0x0112F8A0  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::Asura_Physics_Constraint_List<Asura_Physics_Constraint *>  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:91
//   0x0112F8F0  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::~Asura_Physics_Constraint_List<Asura_Physics_Constraint *>  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:105
//   0x0112F940  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::PushFront  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:126
//   0x0112FA50  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::Erase  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:178
//   0x0112FEF0  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::Find  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:207
//   0x0112FE90  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::Contains  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:217
//   0x0112FBE0  Asura_Physics_Constraint_List<Asura_Physics_Constraint *>::Clear  c:\sourcecode\asura_root\asura\independent\physics\constraints\asura_physics_constraint_list.h:223
//   0x0112DA00  Asura_Render::GetWireframe  c:\sourcecode\asura_root\asura\independent\rendering\asura_render.h:383
//   0x0111FDA0  _mm_asura_hadd3_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:74
//   0x0111DB20  _mm_asura_zero_ps  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:92
//   0x0111DBA0  Asura_AMatrix3x3::Zero  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:818
//   0x01129E10  Asura_AMatrix3x3::operator*  c:\sourcecode\asura_root\asura\pc\core\asura_pc_vectormaths.h:938
//   0x0111E4A0  Asura_Maths::Power  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:38
//   0x011203D0  Asura_Maths::Max<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x011212A0  Asura_Maths::Min<float>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x0112FCE0  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x0111E3C0  Asura_Maths::Abs  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:68
//   0x0111FD30  Asura_Maths::Sign  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:85
//   0x0112DEC0  Asura_Maths::Sine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:189
//   0x0112DF20  Asura_Maths::Cosine  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:194
//   0x0112AD60  Asura_Maths::Sqrt  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:249
//   0x01125DE0  Asura_Maths::FtoD  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:305
//   0x011256B0  Asura_Physics_CollisionData::Asura_Physics_CollisionData  (no line entries)
//   0x01125710  Asura_Physics_VehicleQuery::~Asura_Physics_VehicleQuery  (no line entries)
//   0x011292E0  VelocityContact::VelocityContact  (no line entries)
//   0x0112EF00  Asura_TrackingHandlePool_Node<Asura_Physics_RigidBodyInstance>::`scalar deleting destructor'  (no line entries)
//   0x0112F3C0  Asura_Physics_RigidBodyInstance::`vector deleting destructor'  (no line entries)
//   0x019006D0  `dynamic atexit destructor for 'Asura_Physics_RigidBodyInstance::s_xInstancePool''  (no line entries)
//   0x01900720  `dynamic atexit destructor for 'g_xObjectCollisionReportsPool''  (no line entries)
//   0x01900770  `dynamic atexit destructor for 'g_xEnvironmentCollisionReportsPool''  (no line entries)
