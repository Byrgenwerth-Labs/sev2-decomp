#include "Behaviour/BehaviourTypes/Sniper2_Behaviour_Movement.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Sniper2_Navigation.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_ModifyTraversal.h"
#include "Behaviour/BehaviourTypes/BT/Decorators/Sniper2_Behaviour_BTD_ModifyTraversal.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Timers.h"
#include "Core/Axon_Project_System.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Core/Sniper2_CollisionAvoidance_Controller.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PhysicalObject/Moves/Asura_Movement_System.h"
#include "Entity/PhysicalObject/Moves/Sniper2_Moves_AI.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"
#include "Animation/Asura_Animation_BlendError_LogEntry.h"
const unsigned int Sniper2_Behaviour_Movement::uCURRENT_CHUNK_VERSION = 1000;

// data: 0x019CA344
static const float s_fCos45 = 0.707f;

// data: 0x01A3190C
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A31910
static float dbg_fWalkDistance = 30.0f;
// data: 0x01A31914
static float dbg_fDistanceFromTargetForWalk = 2.0f;
// data: 0x01A31918
static float dbg_fDistanceFromTargetForRun = 4.5f;
// data: 0x01A3191C
static float dbg_fDistanceToNerfOrientation = 2.0f;
// data: 0x01A31920
static float dbg_fLengthOfPathToTestForCollisions = 5.0f;
// data: 0x01A31924
static float dbg_fSpeedSquaredForReresolve = 0.001f;
// data: 0x01A31928
static float dbg_fCollisionAvoidLookAheadBoost = 2.0f;
// data: 0x01A31938
static float dbg_fHeightDownTest = 2.5f;
#include "Animation/Asura_Animation_BoneDataModifier.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Animation/Asura_AnimationController.h"
#include "Animation/Asura_AnimationController_Animation.h"
#include "Animation/Asura_AnimationController_Group.h"
#include "Animation/IK/Asura_Animation_IK_Solver.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Collections/Asura_Collection_ArrayWrapper.h"
#include "Core/Asura_AABB_Tree.h"
#include "Core/Asura_Graph.h"
#include "Core/Asura_Graph_Store.h"
#include "Core/Asura_KDTree.h"
#include "Core/Asura_MaterialFlags.h"
#include "Core/Asura_Scheduler.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/MetaElements/Asura_MetaTag_ReferenceList.h"
#include "Entity/Asura_Entity_StaticMessageBlock.h"
#include "Entity/Asura_StaticMessage_System.h"
#include "Entity/Asura_StaticMessageBlock.h"
#include "Entity/Container/Asura_Container_UID.h"
#include "Entity/Locations/Asura_ServerEntity_Node.h"
#include "Entity/Locations/OrientedNode/Asura_ServerNode_OrientedNode.h"
#include "Entity/PhysicalObject/Asura_PhysicalObject_BrainInterface.h"
#include "Mesh/Asura_Mesh.h"
// match: 0x01467960
Sniper2_LinkTraverser_Standard::Sniper2_LinkTraverser_Standard()
{
}
// match: 0x01467EF0
void Sniper2_LinkTraverser_Standard::UpdateStuckDetection(const float fTimeslice)
{
    Axon_Project_Brain &xProjBrain = static_cast<Axon_Project_Brain &>(GetBrain());
    const Sniper2_ClientEntity_Actor *pxClient = xProjBrain.GetClientActor();
    if (pxClient && pxClient->GetMovementSystem() && pxClient->GetMovementSystem()->GetCurrentMove()) {
        m_fStuckDetectionScore = 0.0f;
        return;
    }
    Axon_LinkTraverser_Standard::UpdateStuckDetection(fTimeslice);
}








// match: 0x01468010
Sniper2_Behaviour_Movement &Sniper2_LinkTraverser_Standard::GetSniper2Movement()
{
    return static_cast<Sniper2_Behaviour_Movement &>(GetMovement());
}
// match: 0x01468110
// stop: CRC relocation CRC only (data CRC exact, 0 of 656 lines differ; RTC $LN label numbering)
void Sniper2_LinkTraverser_Standard::ApplyVelocity()
{
    Sniper2_Behaviour_Movement &xMovement = static_cast<Sniper2_Behaviour_Movement &>(GetMovement());
    Axon_Project_Brain &xProjBrain = static_cast<Axon_Project_Brain &>(GetBrain());
    Sniper2_MovementSpeed eMoveSpeed = GetSniper2Movement().GetActorBrain().GetActor().GetMovementSpeed();

    bool bTurningMoveActive = false;
    bool bOtherMoveActive = false;
    const Sniper2_ClientEntity_Actor *pxClient = Sniper2_ClientEntity_Actor::FindEntity(xProjBrain.GetOwnerGuid());
    if (pxClient && pxClient->GetMovementSystem() && pxClient->GetMovementSystem()->GetCurrentMove()) {
        if (pxClient->GetMovementSystem()->GetCurrentMove()->GetHash() == Sniper2_Move_AITurn::GetStaticHash()) {
            bTurningMoveActive = true;
        } else {
            bOtherMoveActive = true;
        }
    }

    if (eMoveSpeed == SNIPER2_MOVESPEED_BEGIN && !xMovement.m_bTurnRequested && !bTurningMoveActive && !bOtherMoveActive) {
        bool bValidToPlayTurn = true;
        const Sniper2_BehaviourParams_BTD_ModifyTraversal *pxMTParams = xProjBrain.GetModifyTraversalParams(xMovement);
        if (pxMTParams) {
            Asura_Any_Type xAny;
            if (!pxMTParams->m_xShouldPlayTurnAnims.ResolveToValue(xMovement, xAny, Asura_Any_Type::s_xEmpty) || !xAny.CopyTo<bool>(bValidToPlayTurn)) {
                bValidToPlayTurn = true;
            }
        }
        if (bValidToPlayTurn) {
            Asura_Vector_3 xFwd = GetSniper2Movement().GetActorBrain().GetActor().GetOrientation().GetColumn2();
            xFwd.Normalise();
            Asura_Vector_3 xDir = m_xFollowPoint - xProjBrain.GetActor().GetPosition();
            xDir.Normalise();
            float fDot = xFwd * xDir;
            fDot = Asura_Maths::ClampToRange(fDot, -1.0f, 1.0f);
            if (fDot < 0.4f) {
                float fAngle = Asura_Maths::ArcCosine(fDot);
                Asura_Vector_3 xLeft = xProjBrain.GetActor().GetOrientation().GetColumn0();
                Asura_Vector_3 xRight = -xLeft;
                float fDotLeft = xLeft * m_xVelocity;
                float fDotRight = xRight * m_xVelocity;
                if (fDotRight > fDotLeft) {
                    fAngle = -fAngle;
                }
                Asura_Message *pxMessage = Asura_Network::CreateMessage(ASURA_MSG_MOVE_START, sizeof(Sniper2_Msg_MoveStart_AITurn), 0, NULL);
                if (pxMessage) {
                    Sniper2_Msg_MoveStart_AITurn *pxMsgData = static_cast<Sniper2_Msg_MoveStart_AITurn *>(pxMessage->GetData());
                    if (pxMsgData) {
                        pxMsgData->SetTurnAngle(fAngle);
                        pxMsgData->ClearFlags();
                        pxMsgData->SetMoveID(Sniper2_Move_AITurn::GetStaticHash());
                    }
                    pxMessage->SetToGuid(2u);
                    pxMessage->SetFromGuid(xProjBrain.GetOwnerGuid());
                }
                xMovement.m_bTurnRequested = true;
                GetSniper2Movement().GetActorBrain().GetActor().SetMovementSpeed(SNIPER2_MOVESPEED_BEGIN);
                Asura_Network::Send(pxMessage, true, true);
                return;
            }
        }
    }

    if (bTurningMoveActive || bOtherMoveActive) {
        return;
    }

    bool bShouldForce = xMovement.m_bForceMoveDir;
    xMovement.SetShouldForceMoveDirection(false);
    if (m_xVelocity.Magnitude() > 0.00001f) {
        Asura_Matrix_3x3 xOrientM;
        GetBrain().GetOrientation(xOrientM);
        Asura_Vector_3 xPlaneVelocity;
        Asura_Maths::ResolveToPlane(-xOrientM.GetColumn1(), m_xVelocity, xPlaneVelocity);
        GetBrain().SetOrientation(xPlaneVelocity, Axon_Brain::SetParams(false, 1u));
        GetBrain().SetLookDirection(m_xVelocity, Axon_Brain::SetParams(false, 1u));
    }
    xMovement.m_bTurnRequested = false;
    GetBrain().SetVelocity(m_xVelocity, Axon_Brain::SetParams(bShouldForce, 1u));

    Sniper2_MovementSpeed eDesiredMovementSpeed = SNIPER2_MOVESPEED_BEGIN;
    const float fDesiredSpeedFraction = GetBrain().GetDesiredMovementSpeedFraction(GetSniper2Movement());
    if (fDesiredSpeedFraction < 0.05f) {
        eDesiredMovementSpeed = SNIPER2_MOVESPEED_SLOW;
    } else if (fDesiredSpeedFraction > 0.95f) {
        eDesiredMovementSpeed = SNIPER2_MOVESPEED_FAST;
    } else {
        eDesiredMovementSpeed = SNIPER2_MOVESPEED_MEDIUM;
    }

    const float fPathRemainingLength = xMovement.GetPathRemainingLength();
    bool bValidToSlowDown = true;
    const Sniper2_BehaviourParams_BTD_ModifyTraversal *pxMTParams = xProjBrain.GetModifyTraversalParams(xMovement);
    if (pxMTParams) {
        Asura_Any_Type xAny;
        if (!pxMTParams->m_xShouldSlowDown.ResolveToValue(xMovement, xAny, Asura_Any_Type::s_xEmpty) || !xAny.CopyTo<bool>(bValidToSlowDown)) {
            bValidToSlowDown = true;
        }
    }
    if (bValidToSlowDown) {
        if (eDesiredMovementSpeed >= SNIPER2_MOVESPEED_MEDIUM) {
            if (GetSniper2Movement().GetActorBrain().GetActor().GetIsIndoors()) {
                eDesiredMovementSpeed = SNIPER2_MOVESPEED_SLOW;
            }
        }
        if (eDesiredMovementSpeed == SNIPER2_MOVESPEED_FAST && fPathRemainingLength < dbg_fDistanceFromTargetForRun) {
            eDesiredMovementSpeed = SNIPER2_MOVESPEED_MEDIUM;
        }
        if (fPathRemainingLength < dbg_fDistanceFromTargetForWalk) {
            eDesiredMovementSpeed = SNIPER2_MOVESPEED_SLOW;
        }
    }

    if (xMovement.m_bStopWithOrientationRequired && fPathRemainingLength < dbg_fDistanceToNerfOrientation) {
        bool bValidToOrientToDestination = true;
        if (pxMTParams) {
            Asura_Any_Type xAny;
            if (!pxMTParams->m_xShouldOrientToDestination.ResolveToValue(xMovement, xAny, Asura_Any_Type::s_xEmpty) || !xAny.CopyTo<bool>(bValidToOrientToDestination)) {
                bValidToOrientToDestination = true;
            }
        }
        if (bValidToOrientToDestination) {
            GetBrain().SetOrientation(xMovement.m_xStopOrientation.GetColumn2(), Axon_Brain::SetParams(false, 1u));
            GetBrain().SetLookDirection(xMovement.m_xStopOrientation.GetColumn2(), Axon_Brain::SetParams(false, 1u));
        }
    }

    if (eDesiredMovementSpeed > SNIPER2_MOVESPEED_BEGIN) {
        if (GetSniper2Movement().GetActorBrain().GetActor().IsIncapacitated()) {
            eDesiredMovementSpeed = SNIPER2_MOVESPEED_BEGIN;
        }
    }
    GetSniper2Movement().GetActorBrain().GetActor().SetMovementSpeed(eDesiredMovementSpeed);
}






























































// match: 0x014691F0
Sniper2_LinkTraverser_EnvHook::Sniper2_LinkTraverser_EnvHook()
    : Axon_LinkTraverser(3u)
    , m_bUsedHook(false)
    , m_pxPathPointEltToStart(NULL)
    , m_pxPathPointEltToEnd(NULL)
{
}
// match: 0x014693B0
bool Sniper2_LinkTraverser_EnvHook::IsValidLinkToTraverse(const Asura_AI_NavConnection *)
{
    return false;
}







// match: 0x014693F0
bool Sniper2_LinkTraverser_EnvHook::IsValidPathPointToTraverse(const Asura_ListElt<Asura_Navigation::PathPoint> *)
{
    return false;
}









// match: 0x01469430
void Sniper2_LinkTraverser_EnvHook::UpdateFollowPoint(const Asura_ListElt<Asura_Navigation::PathPoint> **ppxFollowPoint)
{
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    bool bAtDestination = false;
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxCurrentPP = GetMovement().GetCurrentPathPoint();
    Asura_Navigation::GetNearestPositionOnPath(pxCurrentPP, xOwnerPosition, GetBrain().GetLookAheadDistance(), m_xFollowPoint, bAtDestination, ppxFollowPoint);
}







// match: 0x014695A0
bool Sniper2_LinkTraverser_EnvHook::TestFollowPointForEnvHook(const Asura_ListElt<Asura_Navigation::PathPoint> *pxFollowPoint)
{
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxTmpPoint = GetMovement().GetCurrentPathPoint();
    while (pxTmpPoint) {
        if (IsValidPathPointToTraverse(pxTmpPoint)) {
            if (pxTmpPoint->Next()) {
                if (IsValidLinkToTraverse(Asura_AI_Navigation_System::GetWaypointLink(pxTmpPoint->Data().m_usWPID, pxTmpPoint->Next()->Data().m_usWPID))) {
                    m_pxPathPointEltToStart = pxTmpPoint;
                    m_pxPathPointEltToEnd = pxTmpPoint->Next();
                    Asura_Vector_3 xPosStart(m_pxPathPointEltToStart->Data().m_xPosition);
                    Asura_Vector_3 xPosEnd(m_pxPathPointEltToEnd->Data().m_xPosition);
                    float fHeight = xPosEnd.y - xPosStart.y;
                    if (fHeight > 0.05f) {
                        return false;
                    }
                    return true;
                }
            }
        }
        if (pxTmpPoint == pxFollowPoint) {
            break;
        }
        pxTmpPoint = pxTmpPoint->Next();
    }
    return false;
}














// match: 0x014697A0
bool Sniper2_LinkTraverser_EnvHook::ShouldStart()
{
    if (Axon_LinkTraverser::ShouldStart()) {
        return true;
    }
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxFollowPoint = NULL;
    UpdateFollowPoint(&pxFollowPoint);
    if (TestFollowPointForEnvHook(pxFollowPoint)) {
        const Asura_ListElt<Asura_Navigation::PathPoint> *pxCurrentPathPoint = GetMovement().GetCurrentPathPoint();
        if (m_pxPathPointEltToStart == pxCurrentPathPoint) {
            return true;
        }
        Asura_Vector_3 xOwnerPosition;
        GetBrain().GetPosition(xOwnerPosition, 0u);
        bool bAtDestination = false;
        const Asura_ListElt<Asura_Navigation::PathPoint> *pxLookAheadPathPointElt = NULL;
        Asura_Vector_3 xLookAheadPos(Asura_Maths::ZeroVector3);
        Asura_Navigation::GetNearestPositionOnPath(GetMovement().GetCurrentPathPoint(), xOwnerPosition, CalculateLookAheadDistance(), xLookAheadPos, bAtDestination, &pxLookAheadPathPointElt);
        if (pxLookAheadPathPointElt == m_pxPathPointEltToStart) {
            return true;
        } else {
            if (pxCurrentPathPoint) {
                if (pxCurrentPathPoint->Data().m_usWPID == m_pxPathPointEltToStart->Data().m_usWPID) {
                    return true;
                }
            }
        }
    }
    return false;
}




















// match: 0x01469A30
float Sniper2_LinkTraverser_EnvHook::CalculateLookAheadDistance()
{
    Asura_Vector_3 xAnimVelocity;
    if (GetBrain().GetAnimVelocity(xAnimVelocity)) {
        static float s_fMinLookAheadDistance = 1.0f;
        static float s_fMaxLookAheadDistance = 4.0f;
        static float s_fMaxCharSpeed = 10.0f;
        const float fSpeed = xAnimVelocity.Magnitude();
        const float fLookAheadDistance = fSpeed / s_fMaxCharSpeed * s_fMaxLookAheadDistance;
        return Asura_Maths::ClampToRange(fLookAheadDistance, s_fMinLookAheadDistance, s_fMaxLookAheadDistance);
    } else {
        return 2.0f;
    }
}




// match: 0x01469B90
void Sniper2_LinkTraverser_EnvHook::Start()
{
    Axon_LinkTraverser::Start();
    Asura_Vector_3 xMyPosition;
    GetBrain().GetPosition(xMyPosition, 0u);
    Asura_Vector_3 xDesiredPosition(m_pxPathPointEltToStart->Data().m_xPosition);
    Asura_Vector_3 xDir = xDesiredPosition - xMyPosition;
    GetActorBrain().SetMovementDirection(xDir);
    if (m_pxPathPointEltToStart && m_pxPathPointEltToEnd) {
        Asura_Vector_3 xPos1(m_pxPathPointEltToStart->Data().m_xPosition);
        Asura_Vector_3 xPos2(m_pxPathPointEltToEnd->Data().m_xPosition);
        Asura_Vector_3 xFaceDir = xPos2 - xPos1;
        xFaceDir.Normalise();
        GetActorBrain().SetOrientation(xFaceDir, Axon_Brain::SetParams(false, 1u));
        GetMovement().SetCurrentPathPoint(m_pxPathPointEltToStart);
        UseEnvHook();
    } else {
        SetInError(true);
    }
}










// match: 0x01469EA0
void Sniper2_LinkTraverser_EnvHook::PerFrameUpdate(const float fTimeslice)
{
    Axon_LinkTraverser::PerFrameUpdate(fTimeslice);
    if (m_bUsedHook) {
        Sniper2_ClientEntity_Actor *pxClientOwner = Sniper2_ClientEntity_Actor::FindEntity(GetBrain().GetOwnerGuid());
        if (!pxClientOwner || !pxClientOwner->GetMovementSystem() || !pxClientOwner->GetMovementSystem()->IsMoveInProgress()) {
            SetFinished(true);
            GetMovement().SetCurrentPathPoint(m_pxPathPointEltToEnd);
            m_bUsedHook = false;
            return;
        }
    }
    if (!m_bUsedHook) {
        Asura_Vector_3 xMyPosition;
        GetBrain().GetPosition(xMyPosition, 0u);
        Asura_Vector_3 xDesiredPosition(m_pxPathPointEltToStart->Data().m_xPosition);
        Asura_Vector_3 xDir = xDesiredPosition - xMyPosition;
        float fDist = xDir.Normalise();
        if (fDist > 1.0f) {
            GetActorBrain().SetMovementDirection(xDir);
        }
        if (m_pxPathPointEltToStart && m_pxPathPointEltToEnd) {
            Asura_Vector_3 xPos1(m_pxPathPointEltToStart->Data().m_xPosition);
            Asura_Vector_3 xPos2(m_pxPathPointEltToEnd->Data().m_xPosition);
            Asura_Vector_3 xFaceDir = xPos2 - xPos1;
            xFaceDir.Normalise();
            GetActorBrain().SetOrientation(xFaceDir, Axon_Brain::s_xStandardSetParams);
            Sniper2_Behaviour_Movement &xMovement = static_cast<Sniper2_Behaviour_Movement &>(GetMovement());
            xMovement.SetMovementMode(Sniper2_Behaviour_Movement::MOVEMENT_ENV_HOOK);
        }
        UseEnvHook();
    }
}















// match: 0x0146A2F0
void Sniper2_LinkTraverser_EnvHook::Stop()
{
    Sniper2_Behaviour_Movement &xMovement = static_cast<Sniper2_Behaviour_Movement &>(GetMovement());
    xMovement.SetMovementMode(Sniper2_Behaviour_Movement::MOVEMENT_MOVING);
    Axon_LinkTraverser::Stop();
}

// match: 0x0146A360
void Sniper2_LinkTraverser_EnvHook::UseEnvHook()
{
    unsigned int uBPHash = FindAttractorBP();
    if (!uBPHash) {
        return;
    }
    Sniper2_Behaviour_Movement &xMovement = static_cast<Sniper2_Behaviour_Movement &>(GetMovement());
    xMovement.SetMovementMode(Sniper2_Behaviour_Movement::MOVEMENT_ENV_HOOK);
}



// match: 0x0146A3F0
unsigned int Sniper2_LinkTraverser_EnvHook::FindAttractorBP()
{
    Asura_Blueprint *pxAttractorBP = Sniper2_Navigation_System::GetAttractorWaypointData().GetBlueprintFromWPIndex(m_pxPathPointEltToStart->Data().m_usWPID);
    if (!pxAttractorBP) {
        return 0;
    }
    return pxAttractorBP->GetHashID();
}






// match: 0x0146A4E0
void Sniper2_LinkTraverser_EnvHook::RenderDebugInfo(Asura_Vector_2 &xTextPos) const
{
    Axon_LinkTraverser::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, 0xFFFFFFFF, 4098u, "EnvHook LinkTraverser");
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}




// match: 0x0146A590
Axon_Project_Brain &Sniper2_LinkTraverser_EnvHook::GetActorBrain() const
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}






// match: 0x0146A5E0
Sniper2_Behaviour_Movement::Sniper2_Behaviour_Movement(Axon_Project_Brain &xBrain)
    : PARENT(xBrain)
    , m_eMovementMode(MOVEMENT_IDLE)
    , m_bForceMoveDir(true)
    , m_bTurnRequested(false)
    , m_bStopWithOrientationRequired(false)
    , m_xStopOrientation(Asura_Maths::IdentityMatrix3x3)
    , m_bAvoidingCollision(false)
    , m_uEntityBeingAvoided(999u)
    , m_xEntityPosition(Asura_Maths::ZeroVector3)
    , m_pxPathPointOfAvoidance(NULL)
    , s_xDebugRenderList(NULL)
{
    RegisterTraverserBefore(&GetStandardTraverser(), &m_xEnvHookTraverser);
}
// match: 0x0146AAB0
void Sniper2_Behaviour_Movement::MakeCollisionOBB(const Asura_Vector_3 &xStartPosition, const Asura_Vector_3 &xEndPosition, const Asura_Bounding_Box &xBoundingBox, Asura_OBB &xCollisionOBB)
{
    Asura_Bounding_Box xOurBB(xBoundingBox);
    xOurBB.Scale(Asura_Vector_3(1.2f, 1.2f, 1.0f));
    const float fOrigBBLength = Asura_Maths::Abs(xOurBB.MaxZ - xOurBB.MinZ);
    Asura_Vector_3 xUsToFollowPoint = xEndPosition - xStartPosition;
    float fDistanceToEnd = xUsToFollowPoint.Normalise();
    Asura_Vector_3 xCollisionStartPosition = xStartPosition + xUsToFollowPoint * (-fOrigBBLength * 0.5f);
    Asura_Vector_3 xCollisionEndPosition = xCollisionStartPosition + xUsToFollowPoint * (fOrigBBLength + fDistanceToEnd);
    Asura_Vector_3 xStartPosToEndPos = xCollisionEndPosition - xCollisionStartPosition;
    float fStartPosToEndPosDist = xStartPosToEndPos.Magnitude();
    Asura_Matrix_3x3 xOriMat;
    Asura_Bounding_Box xBB;
    xBB.Reset();
    xBB.MinX = xOurBB.MinX;
    xBB.MaxX = xOurBB.MaxX;
    xBB.MinY = xOurBB.MinY;
    xBB.MaxY = xOurBB.MaxY;
    xBB.MinZ = -(fStartPosToEndPosDist * 0.5f);
    xBB.MaxZ = fStartPosToEndPosDist * 0.5f;
    Asura_Maths::OrientationFromDirection(xOriMat, xUsToFollowPoint);
    Asura_AMatrix3x3 xOriAMat;
    xOriAMat.FromMat3(xOriMat);
    Asura_OBB xOBB(xBB, xOriAMat);
    Asura_Vector_3 xCenterPosVec = xCollisionStartPosition + xStartPosToEndPos * 0.5f;
    Asura_AVector3 xCenterPosAVec(xCenterPosVec);
    xOBB.SetCentre(xCenterPosAVec);
    xCollisionOBB = xOBB;
}










// match: 0x0146B0B0
void Sniper2_Behaviour_Movement::ResetCollisionAvoidanceIfRequired()
{
    bool bReset = false;
    if (m_bAvoidingCollision) {
        Asura_Iterator_List<Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData>, Sniper2_CollisionAvoider::AvoidanceData, Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_CollisionAvoider::AvoidanceData> > xCurrentThingToAvoidIt = GetActorBrain().GetCollisionAvoider().GetPassiveAvoidanceList().BeginIteration();
        while (xCurrentThingToAvoidIt.IsValid() && xCurrentThingToAvoidIt.GetData().m_uEntity != m_uEntityBeingAvoided) {
            xCurrentThingToAvoidIt.Next();
        }
        if (xCurrentThingToAvoidIt.IsValid()) {
            if (!m_pxPathPointOfAvoidance && !m_xEntityPosition.ApproximatelyEquals(xCurrentThingToAvoidIt.GetData().m_xAABB.CalculateCentre(), 0.1f)) {
                bReset = true;
            } else if (m_pxPathPointOfAvoidance && m_pxPathPointOfAvoidance->Next() && m_pxPathPointOfAvoidance->Prev()) {
                Asura_Bounding_Box xOurBB;
                GetActorBrain().GetBoundingBox(xOurBB);
                Asura_OBB xReturnToNonAvoidanceOBB;
                MakeCollisionOBB(m_pxPathPointOfAvoidance->Prev()->Data().m_xPosition, m_pxPathPointOfAvoidance->Next()->Data().m_xPosition, xOurBB, xReturnToNonAvoidanceOBB);
                Sniper2_ServerEntity_Actor *pxActorToAvoid = Sniper2_ServerEntity_Actor::FindEntity(m_uEntityBeingAvoided);
                if (pxActorToAvoid) {
                    xCurrentThingToAvoidIt.GetData().m_xOBB = pxActorToAvoid->GetCollisionAvoidanceOBB();
                    if (!xReturnToNonAvoidanceOBB.Intersects(pxActorToAvoid->GetCollisionAvoidanceOBB())) {
                        bReset = true;
                    }
                }
            }
        }
    }
    if (bReset) {
        m_uEntityBeingAvoided = 999u;
        m_bAvoidingCollision = false;
        if (m_pxPathPointOfAvoidance) {
            if (GetCurrentPathPoint() == m_pxPathPointOfAvoidance) {
                m_bCurrPathPointChanged = true;
                m_pxCurrPathPointElt = m_pxPathPointOfAvoidance->Prev();
            }
















            ASURA_ASSERT(Asura_Navigation::IsPointInPath( GetPath(), m_pxPathPointOfAvoidance ), "Trying to remove avoidance path point, but it's not in the path.\n");
            GetPath().Remove(m_pxPathPointOfAvoidance);
            m_pxPathPointOfAvoidance = NULL;
        }
    }
}
// match: 0x0146B6E0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Sniper2_Behaviour_Movement::ExtrudeAvoidPositions(unsigned int &uNumberOfAvoidPositions, Asura_AVector3 *pxPositions)
{
    if (uNumberOfAvoidPositions == 2u) {
        Asura_AVector3 xBetweenPositions = pxPositions[0] - pxPositions[1];
        xBetweenPositions.Normalise();
        Asura_AVector3 xRight = xBetweenPositions ^ Asura_AVector3(0.0f, -1.0f, 0.0f);
        uNumberOfAvoidPositions = 4u;
        pxPositions[2] = pxPositions[0] - xRight + xBetweenPositions;
        pxPositions[3] = pxPositions[1] - xRight - xBetweenPositions;
        pxPositions[0] = pxPositions[0] + xRight + xBetweenPositions;
        pxPositions[1] = pxPositions[1] + xRight - xBetweenPositions;
    } else if (uNumberOfAvoidPositions == 4u) {
        Asura_AVector3 axNewPositions[4];
        for (unsigned int u = 0; u < uNumberOfAvoidPositions; ++u) {
            Asura_AVector3 xVector1 = pxPositions[u] - pxPositions[(u + 1) % uNumberOfAvoidPositions];
            Asura_AVector3 xVector2 = pxPositions[u] - pxPositions[(u + 2) % uNumberOfAvoidPositions];
            Asura_AVector3 xVector3 = pxPositions[u] - pxPositions[(u + 3) % uNumberOfAvoidPositions];
            Asura_AVector3 xPushVec1;
            Asura_AVector3 xPushVec2;
            float fLength1 = xVector1.NormaliseReturningMagnitude();
            float fLength2 = xVector2.NormaliseReturningMagnitude();
            float fLength3 = xVector3.NormaliseReturningMagnitude();
            float fMax = Asura_Maths::Max(fLength1, Asura_Maths::Max(fLength2, fLength3));
            axNewPositions[u] = pxPositions[u];
            if (fLength1 < fMax) {
                axNewPositions[u] += xVector1;
            }
            if (fLength2 < fMax) {
                axNewPositions[u] += xVector2;
            }
            if (fLength3 < fMax) {
                axNewPositions[u] += xVector3;
            }
        }
        for (unsigned int v = 0; v < uNumberOfAvoidPositions; ++v) {
            pxPositions[v] = axNewPositions[v];
        }
    }
}












// match: 0x0146BCF0
bool Sniper2_Behaviour_Movement::ValidatePoint(const Asura_Vector_3 &xPosition, const Asura_Bounding_Box &xActorBB)
{
    if (IsPointInWaypointedSpace(xPosition)) {
        Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData>, Sniper2_CollisionAvoider::AvoidanceData, Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_CollisionAvoider::AvoidanceData> > xPassiveIt(GetActorBrain().GetCollisionAvoider().GetPassiveAvoidanceList().BeginIteration());
        while (xPassiveIt.IsIterating()) {
            if (ActorAtPointInOBB(xPosition, xActorBB, xPassiveIt.GetData().m_xOBB)) {
                return false;
            }
            xPassiveIt.Next();
        }
        return true;
    }
    return false;
}




// match: 0x0146BE20
bool Sniper2_Behaviour_Movement::ActorAtPointInOBB(const Asura_Vector_3 &xPosition, const Asura_Bounding_Box &xActorBB, const Asura_OBB &xOBBToTest)
{
    Asura_Bounding_Box xBoundingBox(xActorBB);
    xBoundingBox.Displace(xPosition);
    return xOBBToTest.Intersects(Asura_OBB(xBoundingBox));
}
// match: 0x0146BF10
void Sniper2_Behaviour_Movement::StringPull(Asura_ListElt<Asura_Navigation::PathPoint> *pxStartPoint, Asura_ListElt<Asura_Navigation::PathPoint> *pxEndPoint, const Asura_Bounding_Box &xActorBB)
{
    if (!pxStartPoint || !pxEndPoint) {
        return;
    }
    Asura_ListElt<Asura_Navigation::PathPoint> *pxBeginningOfLink = pxStartPoint;
    Asura_ListElt<Asura_Navigation::PathPoint> *pxEndOfLink = pxStartPoint->Next();
    while (pxEndOfLink && pxEndOfLink != pxEndPoint) {
        if (pxEndOfLink->Next()) {
            if (TestLink(pxBeginningOfLink->Data().m_xPosition, pxEndOfLink->Next()->Data().m_xPosition, xActorBB)) {
                GetPath().Remove(pxEndOfLink);
                pxEndOfLink = pxBeginningOfLink;
            }
        }
        pxBeginningOfLink = pxEndOfLink;
        pxEndOfLink = pxEndOfLink->Next();
    }
}


// match: 0x0146C020
bool Sniper2_Behaviour_Movement::TestLink(const Asura_Vector_3 &xStartOfLink, const Asura_Vector_3 &xEndOfLink, const Asura_Bounding_Box &xActorBB)
{
    if (Asura_AI_Navigation_System::LineSegmentIsInWaypointSpace(xStartOfLink, xEndOfLink, GetBrain().GetTestParams())) {
        Asura_OBB xCollisionOBB;
        MakeCollisionOBB(xStartOfLink, xEndOfLink, xActorBB, xCollisionOBB);
        Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData>, Sniper2_CollisionAvoider::AvoidanceData, Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_CollisionAvoider::AvoidanceData> > xPassiveIt(GetActorBrain().GetCollisionAvoider().GetPassiveAvoidanceList().BeginIteration());
        while (xPassiveIt.IsIterating()) {
            if (xCollisionOBB.Intersects(xPassiveIt.GetData().m_xOBB)) {
                return false;
            }
            xPassiveIt.Next();
        }
        return true;
    }
    return false;
}








// match: 0x0146C1E0
void Sniper2_Behaviour_Movement::Update(const float fTimeslice)
{
    DoCollisionAvoidance();
    Axon_Behaviour::Update(fTimeslice);
}

// match: 0x0146C250
void Sniper2_Behaviour_Movement::OnPathChanged()
{
    Axon_Behaviour_Movement::OnPathChanged();
    DoCollisionAvoidance();
}
// match: 0x0146C2F0
// stop: temp layout: $T wrap (48 of 8490 bytes, all temporary [ebp-0x790..-0xa80] frame offsets)
void Sniper2_Behaviour_Movement::DoCollisionAvoidance()
{
    s_xDebugRenderList.Clear();
    if (!GetCurrentPathPoint() || !GetPath().Front()) {
        return;
    }
    if (!GetCurrentTraverser() || GetCurrentTraverser()->GetType() != 1u) {
        return;
    }
    bool bValidPath = Asura_Navigation::ValidatePath(GetPath());

    ASURA_ASSERT(bValidPath, "Path not valid before collision avoidance begins; aborting.\n");
    if (!bValidPath) {
        return;
    }
    ResetCollisionAvoidanceIfRequired();
    ASURA_ASSERT(Asura_Navigation::ValidatePath( GetPath() ), "Path invalidated by collision avoidance reset... this is probably bad!\n");

    Asura_OBB xCollisionOBB(GetActorBrain().GetActor().GetCollisionAvoidanceOBB());
    Asura_Bounding_Box xOurBB;
    GetActorBrain().GetBoundingBox(xOurBB);
    Asura_Vector_3 xOurPosition;
    GetActorBrain().GetPosition(xOurPosition, 0u);
    Asura_Vector_3 xOurVelocity;
    GetActorBrain().GetVelocity(xOurVelocity);
    xOurVelocity.Normalise();
    Asura_Bounding_Box xEnclosingAABB;
    xCollisionOBB.CalculateEnclosingAABB(xEnclosingAABB);

    Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData> xThingsWeCareAbout(NULL);
    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData>, Sniper2_CollisionAvoider::AvoidanceData, Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_CollisionAvoider::AvoidanceData> > xBestThingToAvoid(xThingsWeCareAbout.GetEnd());
    float fBestDistanceSq = LargeFloat;
    Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPointBeforeObstacle = NULL;
    Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPointAfterObstacle = NULL;
    Asura_OBB xPathOBB;
    Asura_Bounding_Box xCoarseTest;
    const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPoint = GetCurrentPathPoint();





























    ASURA_ASSERT(Asura_Navigation::IsPointInPath( GetPath(), pxPathPoint ), "Current path point isn't a valid point in the path!\n");
    if (pxPathPoint) {
        pxPathPoint = pxPathPoint->Next();
    }
    Asura_Vector_3 xStartPosition(xOurPosition);
    float fTotalDistanceTested = 0.0f;
    Asura_Vector_3 xDestination;
    GetDestinationPosition(xDestination);
    while (pxPathPoint && fTotalDistanceTested < dbg_fLengthOfPathToTestForCollisions) {




        ASURA_ASSERT(Asura_Navigation::IsPointInPath( GetPath(), pxPathPoint ), "Pathpoint we're testing for collision avoidance has somehow left the path!\n");
        MakeCollisionOBB(xStartPosition, pxPathPoint->Data().m_xPosition, xOurBB, xPathOBB);
        xPathOBB.CalculateEnclosingAABB(xCoarseTest);
        s_xDebugRenderList.PushBack(OBBAndColour(xPathOBB, 0xFF00FF00));
        Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData>, Sniper2_CollisionAvoider::AvoidanceData, Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_CollisionAvoider::AvoidanceData> > xPassiveIt(GetActorBrain().GetCollisionAvoider().GetPassiveAvoidanceList().BeginIteration());
        while (xPassiveIt.IsIterating()) {
            if (xPassiveIt.GetData().m_uEntity != GetActorBrain().GetOwnerGuid()) {
                if (xPassiveIt.GetData().m_xAABB.Intersects(xCoarseTest)) {
                    if (xPathOBB.Intersects(xPassiveIt.GetData().m_xOBB)) {
                        bool bValid = true;
                        if (xPassiveIt.GetData().m_bActor && xPassiveIt.GetData().m_bSphereStack && !GetActorBrain().GetKnowledgeOfActor(xPassiveIt.GetData().m_uEntity)) {
                            bValid = false;
                        }
                        if (xPassiveIt.GetData().m_uEntity == GetActorBrain().GetTurretToMountGuid()) {
                            bValid = false;
                        }
                        if (xPassiveIt.GetData().m_uEntity == GetActorBrain().GetActorToRescueGuid()) {
                            bValid = false;
                        }
                        if (bValid) {
                            xThingsWeCareAbout.PushBack(xPassiveIt.GetData());
                            if (!pxPathPointBeforeObstacle) {
                                pxPathPointBeforeObstacle = pxPathPoint->Prev();
                            }
                        }
                    }
                }
            }
            xPassiveIt.Next();
        }
        if (pxPathPointBeforeObstacle) {
            break;
        }
        fTotalDistanceTested += xPathOBB.GetHalfExtentZ() * 2.0f;
        xStartPosition = pxPathPoint->Data().m_xPosition;
        pxPathPoint = pxPathPoint->Next();
    }

    Asura_ConstIterator_List<Asura_Collection_LinkedList<Sniper2_CollisionAvoider::AvoidanceData>, Sniper2_CollisionAvoider::AvoidanceData, Asura_CollectionNode_DoublyLinkedList_Base<Sniper2_CollisionAvoider::AvoidanceData> > xIt(xThingsWeCareAbout.BeginIteration());
    while (xIt.IsIterating()) {
        if (!xBestThingToAvoid.IsValid()) {
            xBestThingToAvoid = xIt;
            fBestDistanceSq = (xOurPosition - xIt.GetData().m_xAABB.CalculateCentre()).MagnitudeSquared();
        } else {
            float fNewDistanceSq = (xOurPosition - xIt.GetData().m_xAABB.CalculateCentre()).MagnitudeSquared();
            if (fNewDistanceSq < fBestDistanceSq) {
                xBestThingToAvoid = xIt;
                fBestDistanceSq = (xOurPosition - xIt.GetData().m_xAABB.CalculateCentre()).MagnitudeSquared();
            }
        }
        xIt.Next();
    }

    if (xBestThingToAvoid.IsValid()) {
        if (m_uEntityBeingAvoided == xBestThingToAvoid.GetData().m_uEntity) {
            if (xBestThingToAvoid.GetData().m_xVelocity.MagnitudeSquared() < dbg_fSpeedSquaredForReresolve) {
                const Sniper2_LinkTraverser_Standard *pxTraverser = static_cast<const Sniper2_LinkTraverser_Standard *>(GetCurrentTraverser());
                if (pxTraverser) {
                    if (ActorAtPointInOBB(pxTraverser->GetFollowPoint(), xOurBB, xBestThingToAvoid.GetData().m_xOBB)) {
                        if (!GetBrain().IsOnGamescene()) {
                            StopPathTraversal();
                            SetInError(true);
                            SetFinished(true);
                        }
                    }
                }
                return;
            }
        }
    }

    if (m_bAvoidingCollision && xBestThingToAvoid.IsValid() && m_uEntityBeingAvoided != xBestThingToAvoid.GetData().m_uEntity) {
        if (m_pxPathPointOfAvoidance) {
            if (GetCurrentPathPoint() == m_pxPathPointOfAvoidance) {
                m_bCurrPathPointChanged = true;
                m_pxCurrPathPointElt = m_pxPathPointOfAvoidance->Prev();
            }
            if (pxPathPointBeforeObstacle == m_pxPathPointOfAvoidance) {
                pxPathPointBeforeObstacle = m_pxPathPointOfAvoidance->Prev();
            }

























































            ASURA_ASSERT(Asura_Navigation::IsPointInPath( GetPath(), m_pxPathPointOfAvoidance ), "Trying to remove path-point of avoidance, but not in path!\n");
            GetPath().Remove(m_pxPathPointOfAvoidance);
            m_pxPathPointOfAvoidance = NULL;
        }
    }

    if (xBestThingToAvoid.IsValid()) {
        s_xDebugRenderList.PushBack(OBBAndColour(xBestThingToAvoid.GetData().m_xOBB, 0xFFFF0000));
        Asura_DebugLineRender_LineSet *pxLineSet = Asura_DebugLineRender::CreateTimedLineSet(16u, 0.5f, 0.5f);













        ASURA_ASSERT(pxPathPointBeforeObstacle != NULL, "Dodgy collision avoidance? Path points are screwed up!");

        ASURA_ASSERT(Asura_Navigation::ValidatePath( GetPath() ), "Bad path at start of insert.\n");
        ASURA_ASSERT(Asura_Navigation::IsPointInPath( GetPath(), pxPathPointBeforeObstacle ), "Path point before obstacle invalid at start of insert.\n");

        if (xBestThingToAvoid.GetData().m_xVelocity.MagnitudeSquared() > dbg_fSpeedSquaredForReresolve || (xBestThingToAvoid.GetData().m_bActor && !xBestThingToAvoid.GetData().m_bMoveAsVehicle)) {
            Sniper2_ServerEntity_Actor *pxActorToAvoid = Sniper2_ServerEntity_Actor::FindEntity(xBestThingToAvoid.GetData().m_uEntity);
            if (pxActorToAvoid && pxPathPointBeforeObstacle && pxPathPointBeforeObstacle->Next()) {
                Asura_Vector_3 xActorCurrentVelocity(pxActorToAvoid->GetVelocity());
                Asura_Vector_3 xActorNormalisedVelocity(xActorCurrentVelocity);
                xActorNormalisedVelocity.Normalise();
                Asura_Vector_3 xActorCurrentPosition(pxActorToAvoid->GetPosition());
                if (xActorNormalisedVelocity * xOurVelocity < s_fCos45) {
                    Asura_Matrix_3x3 xActorCurrentOrientation(pxActorToAvoid->GetOrientation());
                    Asura_Vector_3 xOriRight = xActorCurrentOrientation.GetColumn0();
                    xOriRight.Normalise();
                    Asura_Vector_3 axTentativePositionsToTest[2] = {
                        xActorCurrentPosition + xOriRight,
                        xActorCurrentPosition - xOriRight
                    };
                    Asura_Vector_3 axPositionsToTest[2] = {
                        axTentativePositionsToTest[0],
                        axTentativePositionsToTest[1]
                    };
                    UpdateDestinationPositionForActor(axTentativePositionsToTest[0], axPositionsToTest[0]);
                    UpdateDestinationPositionForActor(axTentativePositionsToTest[1], axPositionsToTest[1]);
                    if (Axon_Project_System::GetRenderCollisionAvoidance()) {
                        pxLineSet->AddCross(axPositionsToTest[0], 0xFFFFFF00, 1.5f);
                        pxLineSet->AddCross(axPositionsToTest[1], 0xFFFFFF00, 1.5f);
                    }
                    bool bSuccess = true;
                    Asura_Vector_3 xNewPosition(Asura_Maths::ZeroVector3);
                    if (ValidatePoint(axPositionsToTest[0], xOurBB)) {
                        xNewPosition = axPositionsToTest[0];
                    } else if (ValidatePoint(axPositionsToTest[1], xOurBB)) {
                        xNewPosition = axPositionsToTest[1];
                    } else {
                        bSuccess = false;
                    }
                    if (bSuccess) {
                        if (m_pxPathPointOfAvoidance) {
                            m_pxPathPointOfAvoidance->Data().m_xPosition = xNewPosition;
                        } else {
                            Asura_Navigation::PathPoint xPoint;
                            xPoint.Initialise();
                            xPoint.m_xPosition = xNewPosition;
                            GetPath().Insert_After(pxPathPointBeforeObstacle, xPoint);
                            m_pxPathPointOfAvoidance = pxPathPointBeforeObstacle->Next();
                        }
                        m_bAvoidingCollision = true;
                        m_uEntityBeingAvoided = xBestThingToAvoid.GetData().m_uEntity;
                    } else if (m_pxPathPointOfAvoidance) {
                        if (GetCurrentPathPoint() == m_pxPathPointOfAvoidance) {
                            m_bCurrPathPointChanged = true;
                            m_pxCurrPathPointElt = m_pxPathPointOfAvoidance->Prev();
                        }
                        if (pxPathPointBeforeObstacle == m_pxPathPointOfAvoidance) {
                            pxPathPointBeforeObstacle = m_pxPathPointOfAvoidance->Prev();
                        }
                        GetPath().Remove(m_pxPathPointOfAvoidance);
                        m_pxPathPointOfAvoidance = NULL;
                        m_bAvoidingCollision = false;
                        m_uEntityBeingAvoided = 999u;
                    }
                }
            }
        } else {
            Asura_AMatrix3x3 xAMat = xBestThingToAvoid.GetData().m_xOBB.GetOrientation();
            Asura_Matrix_3x3 xOri;
            xAMat.ToMat3(xOri);
            Asura_Vector_3 xOBBRight(xOri.e11, xOri.e21, xOri.e31);
            xOBBRight.Normalise();
            Asura_Vector_3 xObjectAABBCenter = xBestThingToAvoid.GetData().m_xAABB.CalculateCentre();

            Asura_AVector3 axAvoidPositions[4];
            Asura_AVector3 *pxSupportPoints = axAvoidPositions;
            bool abValidPosition[4];
            const Asura_OBB &xOBBOfObjectToAvoid = xBestThingToAvoid.GetData().m_xOBB;
            unsigned int uNumberOfSupportPositions = xOBBOfObjectToAvoid.GetSupportFeature(pxSupportPoints, Asura_AVector3(0.0f, -1.0f, 0.0f));
            if (uNumberOfSupportPositions <= 1u) {
                return;
            }
            ExtrudeAvoidPositions(uNumberOfSupportPositions, pxSupportPoints);

            int iNumValidPositions = 0;
            for (int b = 0; b < static_cast<int>(uNumberOfSupportPositions); ++b) {
                abValidPosition[b] = false;
                Asura_Vector_3 xTentativePositionToTest(axAvoidPositions[b]);
                Asura_Vector_3 xPositionToTest;
                UpdateDestinationPositionForActor(xTentativePositionToTest, xPositionToTest);
                if (ValidatePoint(xPositionToTest, xOurBB)) {
                    axAvoidPositions[b] = Asura_AVector3(xPositionToTest);
                    abValidPosition[b] = true;
                    ++iNumValidPositions;
                    if (Axon_Project_System::GetRenderCollisionAvoidance()) {
                        pxLineSet->AddCross(Asura_Vector_3(axAvoidPositions[b]), 0xFF00FFFF, 1.5f);
                    }
                }
            }

            if (iNumValidPositions >= 2) {
                Asura_AVector3 xUsToObjectCenter = xOBBOfObjectToAvoid.GetCentre() - Asura_AVector3(xOurPosition);
                xUsToObjectCenter.Normalise();
                Asura_AVector3 xUsToObjectCenterRight = xUsToObjectCenter ^ Asura_AVector3(0.0f, -1.0f, 0.0f);

                int aiLeftPoints[4] = { -1, -1, -1, -1 };
                int iLeftPointIndex = 0;
                int aiRightPoints[4] = { -1, -1, -1, -1 };
                int iRightPointIndex = 0;
                float fDistanceSqToNearestPoint = LargeFloat;
                for (int c = 0; c < static_cast<int>(uNumberOfSupportPositions); ++c) {
                    if (abValidPosition[c]) {
                        Asura_AVector3 xUsToPoint = axAvoidPositions[c] - Asura_AVector3(xOurPosition);
                        xUsToPoint.Normalise();
                        float fDot = xUsToPoint * xUsToObjectCenterRight;
                        if (fDot > 0.0f) {
                            aiRightPoints[iRightPointIndex++] = c;
                        } else {
                            aiLeftPoints[iLeftPointIndex++] = c;
                        }
                    }
                }

                bool bLeftValid = false;
                if (iLeftPointIndex > 1) {
                    bLeftValid = true;
                }
                bool bRightValid = false;
                if (iRightPointIndex > 1) {
                    bRightValid = true;
                }

                Asura_AVector3 xPositionToTestClosestTo(xOurPosition);
                if (pxPathPointBeforeObstacle) {
                    xPositionToTestClosestTo = pxPathPointBeforeObstacle->Data().m_xPosition;
                }
                int iNearestValidPosition = -1;
                if (bRightValid && bLeftValid) {
                    for (int c = 0; c < static_cast<int>(uNumberOfSupportPositions); ++c) {
                        if (abValidPosition[c]) {
                            float fNewDistanceSq = (xPositionToTestClosestTo - axAvoidPositions[c]).MagnitudeSquared();
                            if (fNewDistanceSq < fDistanceSqToNearestPoint) {
                                iNearestValidPosition = c;
                                fDistanceSqToNearestPoint = fNewDistanceSq;
                            }
                        }
                    }
                    if (iNearestValidPosition == aiRightPoints[0] || iNearestValidPosition == aiRightPoints[1] || iNearestValidPosition == aiRightPoints[2] || iNearestValidPosition == aiRightPoints[3]) {
                        bLeftValid = false;
                    }
                    if (iNearestValidPosition == aiLeftPoints[0] || iNearestValidPosition == aiLeftPoints[1] || iNearestValidPosition == aiLeftPoints[2] || iNearestValidPosition == aiLeftPoints[3]) {
                        bRightValid = false;
                    }
                }

                Asura_Vector_3 axSafeAvoidLocation[2] = { Asura_Maths::ZeroVector3, Asura_Maths::ZeroVector3 };
                if (bRightValid) {
                    if (iNearestValidPosition == -1) {
                        for (int c = 0; c < 2; ++c) {
                            float fNewDistanceSq = (xPositionToTestClosestTo - axAvoidPositions[aiRightPoints[c]]).MagnitudeSquared();
                            if (fNewDistanceSq < fDistanceSqToNearestPoint) {
                                iNearestValidPosition = aiRightPoints[c];
                                fDistanceSqToNearestPoint = fNewDistanceSq;
                            }
                        }
                    }
                    if (iNearestValidPosition == aiRightPoints[0]) {
                        axSafeAvoidLocation[0] = Asura_Vector_3(axAvoidPositions[aiRightPoints[0]]);
                        axSafeAvoidLocation[1] = Asura_Vector_3(axAvoidPositions[aiRightPoints[1]]);
                        m_bAvoidingCollision = true;
                    } else if (iNearestValidPosition == aiRightPoints[1]) {
                        axSafeAvoidLocation[0] = Asura_Vector_3(axAvoidPositions[aiRightPoints[1]]);
                        axSafeAvoidLocation[1] = Asura_Vector_3(axAvoidPositions[aiRightPoints[0]]);
                        m_bAvoidingCollision = true;
                    }
                } else if (bLeftValid) {
                    if (iNearestValidPosition == -1) {
                        for (int c = 0; c < 2; ++c) {
                            float fNewDistanceSq = (xPositionToTestClosestTo - axAvoidPositions[aiLeftPoints[c]]).MagnitudeSquared();
                            if (fNewDistanceSq < fDistanceSqToNearestPoint) {
                                iNearestValidPosition = aiLeftPoints[c];
                                fDistanceSqToNearestPoint = fNewDistanceSq;
                            }
                        }
                    }
                    if (iNearestValidPosition == aiLeftPoints[0]) {
                        axSafeAvoidLocation[0] = Asura_Vector_3(axAvoidPositions[aiLeftPoints[0]]);
                        axSafeAvoidLocation[1] = Asura_Vector_3(axAvoidPositions[aiLeftPoints[1]]);
                        m_bAvoidingCollision = true;
                    } else if (iNearestValidPosition == aiLeftPoints[1]) {
                        axSafeAvoidLocation[0] = Asura_Vector_3(axAvoidPositions[aiLeftPoints[1]]);
                        axSafeAvoidLocation[1] = Asura_Vector_3(axAvoidPositions[aiLeftPoints[0]]);
                        m_bAvoidingCollision = true;
                    }
                }

                if (m_bAvoidingCollision) {
                    m_uEntityBeingAvoided = xBestThingToAvoid.GetData().m_uEntity;
                    m_xEntityPosition = xObjectAABBCenter;
                    if (!pxPathPointBeforeObstacle && GetCurrentPathPoint()) {
                        pxPathPointBeforeObstacle = GetPath().Front();
                        while (pxPathPointBeforeObstacle && pxPathPointBeforeObstacle != GetCurrentPathPoint()) {
                            pxPathPointBeforeObstacle = pxPathPointBeforeObstacle->Next();
                        }
                    }
                    if (!pxPathPointAfterObstacle && pxPathPointBeforeObstacle) {
                        pxPathPointAfterObstacle = pxPathPointBeforeObstacle->Next();
                        while (pxPathPointAfterObstacle) {
                            Asura_Vector_3 xPointToTest(pxPathPointAfterObstacle->Data().m_xPosition.x, pxPathPointAfterObstacle->Data().m_xPosition.y - 0.3f, pxPathPointAfterObstacle->Data().m_xPosition.z);
                            if (ActorAtPointInOBB(xPointToTest, xOurBB, xBestThingToAvoid.GetData().m_xOBB)) {
                                pxPathPointAfterObstacle = pxPathPointAfterObstacle->Next();
                            } else {
                                break;
                            }
                        }
                    }
                    if (pxPathPointBeforeObstacle && pxPathPointAfterObstacle) {
                        const Asura_ListElt<Asura_Navigation::PathPoint> *pxTestPoint = pxPathPointBeforeObstacle;
                        while (pxTestPoint && pxTestPoint != pxPathPointAfterObstacle) {
                            pxTestPoint = pxTestPoint->Next();
                        }
                        if (pxTestPoint && pxTestPoint == pxPathPointAfterObstacle && pxTestPoint != pxPathPointBeforeObstacle) {
                            Asura_ListElt<Asura_Navigation::PathPoint> *pxRemoveTestPoint = pxPathPointBeforeObstacle->Next();
                            while (pxRemoveTestPoint != pxPathPointAfterObstacle) {


























































































































                         ASURA_ASSERT(pxRemoveTestPoint != GetCurrentPathPoint(), "Attempting to remove the current path point... this will probably be bad!");
                                Asura_ListElt<Asura_Navigation::PathPoint> *pxThis = pxRemoveTestPoint;
                                pxRemoveTestPoint = pxRemoveTestPoint->Next();
                                GetPath().Remove(pxThis);
                            }
                        }
                        Asura_Navigation::PathPoint xNewPoint1;
                        xNewPoint1.m_usWPID = 0xFFFF;
                        xNewPoint1.m_ucLinkIndex = 0xFF;
                        xNewPoint1.m_ucFlags = 1;
                        xNewPoint1.m_xPosition = axSafeAvoidLocation[0];
                        Asura_Navigation::PathPoint xNewPoint2;
                        xNewPoint2.m_usWPID = 0xFFFF;
                        xNewPoint2.m_ucLinkIndex = 0xFF;
                        xNewPoint2.m_ucFlags = 1;
                        xNewPoint2.m_xPosition = axSafeAvoidLocation[1];
                        GetPath().InsertAfter(pxPathPointBeforeObstacle, xNewPoint2);
                        GetPath().InsertAfter(pxPathPointBeforeObstacle, xNewPoint1);
                    } else {
                        m_bAvoidingCollision = false;
                    }
                }
            }
























            ASURA_ASSERT(Asura_Navigation::ValidatePath( GetPath() ), "Invalid path at end of collision avoidance\n");
        }
    }
}







// match: 0x0146EE80
void Sniper2_Behaviour_Movement::PerFrameUpdate(const float fTimeslice)
{
    if (m_bAvoidingCollision && m_pxPathPointOfAvoidance && m_uEntityBeingAvoided != 999u) {
        Sniper2_ServerEntity_Actor *pxActorToAvoid = Sniper2_ServerEntity_Actor::FindEntity(m_uEntityBeingAvoided);
        if (pxActorToAvoid) { // RULE-EXCEPTION: R17, empty if branch required for target je+jmp at +0x71
        } else {
            if (GetCurrentPathPoint() == m_pxPathPointOfAvoidance) {
                m_bCurrPathPointChanged = true;
                m_pxCurrPathPointElt = m_pxPathPointOfAvoidance->Prev();
            }







            ASURA_ASSERT(Asura_Navigation::IsPointInPath( GetPath(), m_pxPathPointOfAvoidance ), "Attempting to remove avoidance path-point, but already not in path; this will almost certainly result in current path-point being screwed up.\n");
            GetPath().Remove(m_pxPathPointOfAvoidance);
            m_pxPathPointOfAvoidance = NULL;
            m_bAvoidingCollision = false;
            m_uEntityBeingAvoided = 999u;
        }
    }
    Axon_Behaviour_Movement::PerFrameUpdate(fTimeslice);
}




// match: 0x0146F060
void Sniper2_Behaviour_Movement::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    if (xStream.PeekUInt() < 1000u) {
        Axon_Behaviour_Movement::ReadFromChunkStream(xStream);
        return;
    }
    Asura_Chunk_Stream_ReadHelper<1000> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION, 0xFFFFFFFFu)) {



        ASURA_ASSERTF(0, "Invalid chunk version %d\n", xReadHelper.GetVersion());
        return;
    }
    Axon_Behaviour_Movement::ReadFromChunkStream(xStream);
    Asura_ReadFromStream_Enum_Wrapper<MOVEMENT_MODE> xMovementModeWrapper(m_eMovementMode);
    xReadHelper.Read(1000u, xMovementModeWrapper);
    xReadHelper.Read(1000u, m_bForceMoveDir);
    xReadHelper.Read(1000u, m_bTurnRequested);
    xReadHelper.Read(1000u, m_bStopWithOrientationRequired);
    xReadHelper.Read(1000u, m_xStopOrientation);
}


// match: 0x0146F2A0
void Sniper2_Behaviour_Movement::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Axon_Behaviour_Movement::WriteToChunkStream(xStream);
    Asura_WriteToStream_Enum_Wrapper<MOVEMENT_MODE> xMovementModeWrapper(m_eMovementMode);
    xStream << xMovementModeWrapper;
    xStream << m_bForceMoveDir;
    xStream << m_bTurnRequested;
    xStream << m_bStopWithOrientationRequired;
    xStream << m_xStopOrientation;
}


// match: 0x0146F3E0
bool Sniper2_Behaviour_Movement::StartPathTraversal()
{
    bool bOk = Axon_Behaviour_Movement::StartPathTraversal();
    PerFrameUpdate(Asura_Timers::GetGameTimeSlice());
    SetMovementMode(MOVEMENT_MOVING);
    GetActorBrain().SetMaxMoveDirAngularVelocity(Pi * 20.0f);
    m_bForceMoveDir = true;
    m_bAvoidingCollision = false;
    m_uEntityBeingAvoided = 999u;
    m_pxPathPointOfAvoidance = NULL;
    return bOk;
}
















// match: 0x0146F530
bool Sniper2_Behaviour_Movement::StopPathTraversal()
{
    bool bOk = Axon_Behaviour_Movement::StopPathTraversal();
    GetActorBrain().GetActor().SetMovementSpeed(SNIPER2_MOVESPEED_BEGIN);
    m_bTurnRequested = false;
    m_bStopWithOrientationRequired = false;
    m_xStopOrientation = Asura_Maths::IdentityMatrix3x3;
    m_bAvoidingCollision = false;
    m_uEntityBeingAvoided = 999u;
    if (m_pxPathPointOfAvoidance) {
        if (m_pxPathPointOfAvoidance == GetCurrentPathPoint()) {
            m_bCurrPathPointChanged = true;
            m_pxCurrPathPointElt = m_pxPathPointOfAvoidance->Prev();
        }





        ASURA_ASSERT(Asura_Navigation::IsPointInPath( GetPath(), m_pxPathPointOfAvoidance ), "Avoidance pathpoint isn't actually in the path... this seems worrying.\n");
    }
    m_pxPathPointOfAvoidance = NULL;
    GetActorBrain().SetMaxMoveDirAngularVelocity(Pi * 20.0f);
    GetActorBrain().ForceVelocity(Asura_Maths::ZeroVector3);
    SetMovementMode(MOVEMENT_IDLE);
    return bOk;
}




// match: 0x0146F730
bool Sniper2_Behaviour_Movement::FindPathToWithOri(const Asura_Vector_3 &xDestPos, const Asura_Matrix_3x3 &xDestOri)
{
    if (Axon_Behaviour_Movement::FindPathToWithOri(xDestPos, xDestOri)) {
        m_bStopWithOrientationRequired = true;
        m_xStopOrientation = xDestOri;
        return true;
    }
    return false;
}




// match: 0x0146F7C0
Asura_Navigation::NavigationFunctor::Status Sniper2_Behaviour_Movement::AsynchFindPathTo(const Asura_Vector_3 &xDestPos)
{
    Asura_Vector_3 xNewDestPos;
    UpdateDestinationPositionForActor(xDestPos, xNewDestPos);
    return Axon_Behaviour_Movement::AsynchFindPathTo(xNewDestPos);
}


// match: 0x0146F880
void Sniper2_Behaviour_Movement::UpdateDestinationPositionForActor(const Asura_Vector_3 &xDestPos, Asura_Vector_3 &xNewDestPos)
{
    xNewDestPos = xDestPos;
    Asura_Vector_3 xDown(0.0f, 1.0f, 0.0f);
    Asura_LOS_InputData xLOSInput(xDestPos + Asura_Vector_3(0.0f, -0.1f, 0.0f), xDown, 0u, dbg_fHeightDownTest);
    const Asura_LOS_OutputData *pxLOSOutput = Asura_LOS::TestAgainstEnvironment(&xLOSInput);
    if (pxLOSOutput->m_bHitEnvironment) {
        xNewDestPos = xDown * (pxLOSOutput->m_fDistanceToIntersection - 0.1f) + xDestPos;
    }
}




// match: 0x0146FA20
void Sniper2_Behaviour_Movement::CalculateIsAtFinalDestination()
{
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    const float fToPathEnd = Asura_Navigation::GetPathLengthAfter(GetCurrentPathPoint(), xOwnerPosition);
    Asura_Vector_3 xDestination;
    GetDestinationPosition(xDestination);
    const float fLinearDistanceSq = (xOwnerPosition - xDestination).MagnitudeSquared();
    if (fToPathEnd <= GetArrivalRange() || (m_bAvoidingCollision && fLinearDistanceSq <= GetArrivalRange() * GetArrivalRange())) {
        Asura_Vector_3 xDestinationPosition;
        GetDestinationPosition(xDestinationPosition);
        if (GetActorBrain().WillOrbitPosition(xDestinationPosition)) {
            GetActorBrain().SetMaxMoveDirAngularVelocity(Pi * 20.0f);
        }
        if (m_eMovementMode != MOVEMENT_ENV_HOOK) {
            SetIsAtFinalDestination();
        }
    }
}














// match: 0x0146FD00
void Sniper2_Behaviour_Movement::GetDestinationPosition(Asura_Vector_3 &xDestPos)
{
    xDestPos = Asura_Maths::ZeroVector3;
    Asura_ListElt<Asura_Navigation::PathPoint> *pxLastPoint = GetPath().Back();
    if (pxLastPoint) {
        xDestPos = pxLastPoint->Data().m_xPosition;
    }
}



// match: 0x0146FD90
void Sniper2_Behaviour_Movement::SetMovementType()
{
    GetActorBrain().GetActor().SetMovementSpeed(SNIPER2_MOVESPEED_BEGIN);
}
// match: 0x0146FE00
Axon_Project_Brain &Sniper2_Behaviour_Movement::GetActorBrain() const
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}
// match: 0x0146FF60
Sniper2TestTreeFunctor::Sniper2TestTreeFunctor(const Asura_Vector_3 &xPos, const Asura_Navigation::TestParams &xTestParams)
    : m_xTestPosition(xPos)
    , m_xTestParams(xTestParams)
    , m_bValid(false)
{
}
// match: 0x01472280
void Sniper2TestTreeFunctor::VisitNode(const unsigned int uNodeIndex)
{
    const Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(uNodeIndex);
    if (pxWaypoint) {
        if (pxWaypoint->Contains(m_xTestPosition, NULL)) {
            if (m_xTestParams.IsValidWaypoint(*pxWaypoint)) {
                m_bValid = true;
            }
        }
    }
}



// match: 0x0146FE50
bool Sniper2_Behaviour_Movement::IsPointInWaypointedSpace(const Asura_Vector_3 &xPoint)
{
    Sniper2TestTreeFunctor xFunctor(xPoint, GetBrain().GetTestParams());
    Asura_Bounding_Box xBB;
    xBB.SetToPoint(xPoint);
    Asura_AI_Navigation_System::SearchWaypoints(xBB, xFunctor);
    return xFunctor.m_bValid;
}



// match: 0x0146FFC0
void Sniper2_Behaviour_Movement::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour_Movement::RenderDebugInfo(xTextPos);
    Asura_Vector_3 xCurrentDirection(Asura_Maths::ZeroVector3);
    Asura_Vector_3 xPosition(Asura_Maths::ZeroVector3);
    GetBrain().GetPosition(xPosition, 0u);
    xCurrentDirection = GetActorBrain().GetMovementDirection();
    Asura_DebugLineRender::AddLine(xPosition, xPosition + xCurrentDirection * 2.0f, 0xFF00FF00);
    Asura_Vector_3 xDestinationPosition;
    GetDestinationPosition(xDestinationPosition);
    Asura_DebugLineRender::AddSphere(xDestinationPosition, 0.2f, 0xFFFF0000, 4u, 2u);
    if (Axon_Project_System::GetRenderCollisionAvoidance()) {
        if (!s_xDebugRenderList.IsEmpty()) {
            Asura_ConstIterator_List<Asura_Collection_LinkedList<OBBAndColour>, OBBAndColour, Asura_CollectionNode_DoublyLinkedList_Base<OBBAndColour> > xIt(s_xDebugRenderList.BeginIteration());
            while (xIt.IsIterating()) {
                Asura_DebugLineRender::AddOBB(xIt.GetData().m_xOBB, xIt.GetData().m_uColour);
                xIt.Next();
            }
        }
    }
}
