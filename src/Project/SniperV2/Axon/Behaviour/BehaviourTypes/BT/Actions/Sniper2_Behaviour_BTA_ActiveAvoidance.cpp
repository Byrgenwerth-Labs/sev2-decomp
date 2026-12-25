#include "Sniper2_Behaviour_BTA_ActiveAvoidance.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/Sniper2_Behaviour_Movement.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Project_System.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Core/Sniper2_CollisionAvoidance_Controller.h"
#include "Core/Sniper2_Maths.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Font_System.h"
































// match: 0x0147FE70
Sniper2_Behaviour_BTA_ActiveAvoidance::Sniper2_Behaviour_BTA_ActiveAvoidance(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_ACTIVEAVOIDANCE, xBrain)
    , m_xPositionToReach(Asura_Maths::ZeroVector3)
    , m_pxAStarFunctor(NULL)
    , m_pxRefineFunctor(NULL)
{
}
// match: 0x0147FFD0
bool Sniper2_Behaviour_BTA_ActiveAvoidance::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_ACTIVEAVOIDANCE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x01480050
void Sniper2_Behaviour_BTA_ActiveAvoidance::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_ActiveAvoidance::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x01480190
void Sniper2_Behaviour_BTA_ActiveAvoidance::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x01480200
bool Sniper2_Behaviour_BTA_ActiveAvoidance::Activate()
{
    bool bOk = Axon_Behaviour::Activate();
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(SNIPER2_BEHAVIOUR_TYPE_BTA_ACTIVEAVOIDANCE)) {
        return false;
    }
    if (!bOk) {
        SetFinished(true);
        SetInError(true);
    }
    return bOk;
}






// match: 0x014802D0
void Sniper2_Behaviour_BTA_ActiveAvoidance::Deactivate()
{
    Axon_Behaviour::Deactivate();
    Sniper2_Behaviour_Movement *pxMovement = static_cast<Sniper2_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));
    if (pxMovement != NULL) {
        pxMovement->AsynchStopWork();
    }
    Cleanup();
}





// match: 0x01480370
void Sniper2_Behaviour_BTA_ActiveAvoidance::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);
    if (IsFinished()) {
        return;
    }

    bool bIncapacitated = GetProjectBrain().GetActor().GetStance() == SNIPER2_INCAPACITATED;
    if (bIncapacitated) {
        return;
    }

    const Sniper2_CollisionAvoider::AvoidanceData *pxData = GetProjectBrain().GetCollisionAvoider().GetActiveAvoidanceList().GetFront();
    unsigned int uEntityToAvoid = pxData != NULL ? pxData->m_uEntity : ASURA_GUID_UNREGISTERED;
    bool bOk = false;

    if (uEntityToAvoid != ASURA_GUID_UNREGISTERED) {
        Asura_Bounding_Box xBB;
        GetProjectBrain().GetBoundingBox(xBB);
        Asura_Vector_3 xPosition;
        GetProjectBrain().GetPosition(xPosition, 0u);
        xBB.Displace(xPosition);

        if (!pxData->m_xOBB.Intersects(Asura_OBB(xBB))) {
            GetProjectBrain().GetCollisionAvoider().AvoidanceComplete(uEntityToAvoid);
            Cleanup();
        } else {
            if (Sniper2_Maths::PointInOBB(m_xPositionToReach, pxData->m_xOBB)) {
                Cleanup();
                if (FindPositionToReach()) {
                    GetProjectBrain().SetActiveAvoidance(true);
                    bOk = true;
                }
            } else {
                Sniper2_Behaviour_Movement *pxMovement = static_cast<Sniper2_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));
                if (pxMovement == NULL) {
                    if (FindPositionToReach()) {
                        GetProjectBrain().SetActiveAvoidance(true);
                        bOk = true;
                    }
                } else {
                    bOk = true;
                }
            }
        }
    } else {
        Cleanup();
    }

    if (bOk) {
        Run(fTimeslice);
    }

    if (Axon_Project_System::GetRenderCollisionAvoidance()) {
        const Sniper2_CollisionAvoider::AvoidanceData *pxRenderData = GetProjectBrain().GetCollisionAvoider().GetActiveAvoidanceList().GetFront();
        if (pxRenderData != NULL) {
            Asura_DebugLineRender::AddOBB(pxRenderData->m_xOBB, 0xFFFF00FF);
            Asura_DebugLineRender::AddBoundingBox(pxRenderData->m_xAABB, Asura_Maths::ZeroVector3, Asura_Maths::IdentityMatrix3x3, 0xFF00FFFF);
            if (!m_xPositionToReach.ApproximatelyEquals(Asura_Maths::ZeroVector3, 1e-6f)) {
                Asura_DebugLineRender::AddCross(m_xPositionToReach, 0xFFFF00FF, 1.5f);
            }
        }
    }
}


















// match: 0x01480AE0
Axon_Project_Brain &Sniper2_Behaviour_BTA_ActiveAvoidance::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}

// match: 0x01480B30
void Sniper2_Behaviour_BTA_ActiveAvoidance::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}













// match: 0x01480C80
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Behaviour_BTA_ActiveAvoidance::FindPositionToReach()
{
    const Sniper2_CollisionAvoider::AvoidanceData *pxData = GetProjectBrain().GetCollisionAvoider().GetActiveAvoidanceList().GetFront();
    if (pxData != NULL) {
        Sniper2_ServerEntity_PhysicalObject *pxObjectBeingAvoided = Sniper2_ServerEntity_PhysicalObject::FindEntity(pxData->m_uEntity);
        if (pxObjectBeingAvoided != NULL) {
            Asura_Vector_3 xOurPosition;
            GetProjectBrain().GetPosition(xOurPosition, 0u);
            Asura_Bounding_Box xOurBB;
            GetProjectBrain().GetBoundingBox(xOurBB);
            Asura_Vector_3 xCenterOfAvoidanceBox(pxData->m_xOBB.GetCentre());
            Asura_Vector_3 xPositionOfObjectToAvoid(pxObjectBeingAvoided->GetPosition());

            Asura_Vector_3 xObjectToCenter = xCenterOfAvoidanceBox - xPositionOfObjectToAvoid;
            xObjectToCenter.Normalise();
            Asura_Vector_3 xObjectToUs = xOurPosition - xPositionOfObjectToAvoid;
            xObjectToUs.Normalise();
            Asura_Vector_3 xRight = xObjectToCenter ^ Asura_Vector_3(0.0f, -1.0f, 0.0f);
            xRight.y = 0.0f;
            xRight.Normalise();

            Asura_Vector_3 xVectorOfRaycast;
            float fDot = xObjectToUs * xRight;
            if (fDot > 0.0f) {
                xVectorOfRaycast = xRight;
            } else {
                xVectorOfRaycast = -xRight;
            }

            Asura_Vector_3 xCenterToUs = xOurPosition - xCenterOfAvoidanceBox;
            xCenterToUs.Normalise();
            Asura_AVector3 xAExitPosition;
            Asura_AVector3 xAVectorOfRaycast(xVectorOfRaycast);

            if (Sniper2_Maths::RayIntersectsOBB_AllowInside(Asura_AVector3(xOurPosition), xAVectorOfRaycast, pxData->m_xOBB, NULL, &xAExitPosition, NULL, NULL)) {
                Asura_Vector_3 xExitPosition(xAExitPosition);
                Asura_Vector_3 xUsToExitPosition = xExitPosition - xOurPosition;
                float fDistance = xUsToExitPosition.Normalise();
                fDistance += xOurBB.CalculateRadius();

                Asura_Vector_3 xPositionToTest = xOurPosition + xUsToExitPosition * fDistance;
                const Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetNearestWaypoint(xPositionToTest, GetProjectBrain().GetTestParams());
                if (pxWaypoint != NULL && pxWaypoint->Contains(xPositionToTest, NULL)) {
                    m_xPositionToReach = xPositionToTest;
                    return true;
                } else {
                    float fMidlineDot = xObjectToCenter * xCenterToUs;
                    if (0.0f > fMidlineDot) {
                        if (Sniper2_Maths::RayIntersectsOBB_AllowInside(Asura_AVector3(xCenterOfAvoidanceBox), xAVectorOfRaycast, pxData->m_xOBB, NULL, &xAExitPosition, NULL, NULL)) {
                            Asura_Vector_3 xMidlineExitPosition(xAExitPosition);
                            xUsToExitPosition = xMidlineExitPosition - xOurPosition;
                            fDistance = xUsToExitPosition.Normalise();
                            fDistance += xOurBB.CalculateRadius();

                            xPositionToTest = xOurPosition + xUsToExitPosition * fDistance;
                            pxWaypoint = Asura_AI_Navigation_System::GetNearestWaypoint(xPositionToTest, GetProjectBrain().GetTestParams());
                            if (pxWaypoint != NULL && pxWaypoint->Contains(xPositionToTest, NULL)) {
                                m_xPositionToReach = xPositionToTest;
                                return true;
                            }
                        }
                    }
                }
            }
        }
    }
    return false;
}































// match: 0x014815B0
// stop: relocation CRC: $LN base +1 ($LN21..$LN23 -> $LN22..$LN24); gaps incl. 412..419 after STATUS_OK (remastered +0 throughout), else{if} same $LN; empty else and empty if both give exact CRC
void Sniper2_Behaviour_BTA_ActiveAvoidance::Run(float fTimeslice)
{
    bool bOk = true;
    Sniper2_Behaviour_Movement *pxMovement = static_cast<Sniper2_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));
    if (pxMovement == NULL) {
        pxMovement = static_cast<Sniper2_Behaviour_Movement *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, NULL, true));
        if (pxMovement != NULL) {
            Asura_Navigation::FromToPathFindFunctor *pxFromToFunctor = static_cast<Asura_Navigation::FromToPathFindFunctor *>(GetBrain().CreateNavigationFunctor(11));
            if (pxFromToFunctor != NULL) {
                pxFromToFunctor->SetTestParams(GetBrain().GetTestParams());
                pxFromToFunctor->SetAPParams(GetBrain().GetAPParams());
                Asura_Vector_3 xOwnerPosition;
                GetBrain().GetPosition(xOwnerPosition, 0u);
                pxFromToFunctor->SetFromToPos(xOwnerPosition, m_xPositionToReach);
            } else {
                bOk = false;
            }

            m_pxAStarFunctor = pxFromToFunctor;

            Asura_Navigation::PathStripAndSmoothFunctor *pxRefineFunctor = static_cast<Asura_Navigation::PathStripAndSmoothFunctor *>(GetBrain().CreateNavigationFunctor(511));
            if (pxRefineFunctor != NULL) {
                pxRefineFunctor->SetTestParams(GetBrain().GetTestParams());
                pxRefineFunctor->SetAPParams(GetBrain().GetAPParams());
            }

            m_pxRefineFunctor = pxRefineFunctor;

            if (m_pxAStarFunctor != NULL) {
                pxMovement->AsynchFindPath(*m_pxAStarFunctor, m_pxRefineFunctor);
            }
        }
    }

    if (bOk) {
        bOk = (pxMovement != NULL && !pxMovement->IsInError());
    }

    if (bOk) {
        if (pxMovement->IsMoving()) {
            if (pxMovement->IsFinished() || pxMovement->IsInError()) {
                bOk = false;
            }
        } else {
            Asura_Navigation::NavigationFunctor::Status eStatus = pxMovement->GetSearchStatus();
            if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR) {
                bOk = false;
            } else if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {
                pxMovement->StartPathTraversal();
            }
        }
    }

    if (!bOk) {
        Cleanup();
    }
}





































// match: 0x01481C30
void Sniper2_Behaviour_BTA_ActiveAvoidance::Cleanup()
{
    m_xPositionToReach = Asura_Maths::ZeroVector3;
    GetProjectBrain().SetActiveAvoidance(false);
    DestroyChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, true, false);
    if (m_pxAStarFunctor != NULL) {
        GetBrain().DestroyNavigationFunctor(m_pxAStarFunctor);
        m_pxAStarFunctor = NULL;
    }
    if (m_pxRefineFunctor != NULL) {
        GetBrain().DestroyNavigationFunctor(m_pxRefineFunctor);
        m_pxRefineFunctor = NULL;
    }
}
