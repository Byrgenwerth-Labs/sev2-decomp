#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Spline.h"

#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2Node.h"
#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2Spline.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Actor.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Core/Asura_Spline.h"
#include "Core/Axon_Brain.h"
#include "Network/Asura_Message.h"
#include "Entity/Locations/OrientedNode/GameSceneNode/Asura_ServerNode_GS2Node.h"
#include "Entity/Locations/Spline/GameSceneSpline/Asura_ServerNode_GS2Spline.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_Anim_Change.h"
#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_ExitGamescene.h"
#include "Rendering/Asura_Font_System.h"



// data: 0x01A3AF54
const char *Axon_Behaviour_GS2Spline::s_pszStateStrings[NUM_STATES] = {
    "UNSET",
    "FINISHED",
    "AM_MOVING",
    "SPAS_MOVING",
    "SPSS_MOVING",
    "FM_MOVING"
};





















// match: 0x018073E0
Axon_Behaviour_GS2Spline::Axon_Behaviour_GS2Spline(Axon_Brain &xBrain)
    : Axon_Behaviour_GS2Interface(AXON_BEHAVIOUR_TYPE_GS2_SPLINE, xBrain),
      m_iState(UNSET),
      m_uAnimSet(0xFFFFFFFFu),
      m_iTraverseMode(1),
      m_bPreserveMomentumPostGS2(false),
      m_bMoveExactlyToDestination(false),
      m_fDestinationOffset(0.0f),
      m_iNumMovementAttemptsBeforeTeleport(1),
      m_fRemainingTimeslice(0.0f),
      m_uSplineEventIndex(0u),
      m_fAnimSetDuration(0.0f),
      m_xOffsetError(Asura_Maths::ZeroVector3),
      m_fDistanceAlongSpline(0.0f),
      m_fTimeAlongSpline(0.0f),
      m_fPrevFollowSurfaceDistance(LargeFloat),
      m_xTargetPosition(Asura_Maths::ZeroVector3),
      m_xPrevVelocity(Asura_Maths::ZeroVector3)
{
}
// match: 0x018076D0
Axon_Behaviour_GS2Spline::Axon_Behaviour_GS2Spline(const unsigned int uBehaviourType, Axon_Brain &xBrain)
    : Axon_Behaviour_GS2Interface(uBehaviourType, xBrain),
      m_iState(UNSET),
      m_uAnimSet(0xFFFFFFFFu),
      m_iTraverseMode(1),
      m_bPreserveMomentumPostGS2(false),
      m_bMoveExactlyToDestination(false),
      m_fDestinationOffset(0.0f),
      m_iNumMovementAttemptsBeforeTeleport(1),
      m_fRemainingTimeslice(0.0f),
      m_uSplineEventIndex(0u),
      m_fAnimSetDuration(0.0f),
      m_xOffsetError(Asura_Maths::ZeroVector3),
      m_fDistanceAlongSpline(0.0f),
      m_fTimeAlongSpline(0.0f),
      m_fPrevFollowSurfaceDistance(LargeFloat),
      m_xTargetPosition(Asura_Maths::ZeroVector3),
      m_xPrevVelocity(Asura_Maths::ZeroVector3)
{
}
// match: 0x01807840
bool Axon_Behaviour_GS2Spline::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_GS2_SPLINE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}



























// match: 0x018078C0
void Axon_Behaviour_GS2Spline::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "GS2 Spline: %s", s_pszStateStrings[m_iState]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x018079A0
void Axon_Behaviour_GS2Spline::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {



        ASURA_ASSERTF(false, "Axon_Behaviour_GS2Spline::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }
    if (xReadHelper.GetVersion() < 2u) {


        return;
    }

    Axon_Behaviour::ReadFromChunkStream(xStream);

    xReadHelper.Read<int>(0u, m_iState);
    xReadHelper.Read<float>(0u, m_fTimeInState);
    xReadHelper.Read<unsigned int>(0u, m_uAnimSet);
    xReadHelper.Read<int>(0u, m_iTraverseMode);
    xReadHelper.Read<bool>(7u, m_bPreserveMomentumPostGS2);
    xReadHelper.Read<float>(0u, m_fDestinationOffset);
    xReadHelper.Read<int>(8u, m_iNumMovementAttemptsBeforeTeleport);
    xReadHelper.Read<unsigned int>(0u, m_uSplineEventIndex);

    xReadHelper.SkipOld(0u, 5u, 4u);

    xReadHelper.Read<float>(0u, m_fAnimSetDuration);

    xReadHelper.SkipOld(0u, 6u, 12u);
    xReadHelper.SkipOld(0u, 6u, 16u);
    xReadHelper.SkipOld(0u, 6u, 12u);
    xReadHelper.SkipOld(0u, 6u, 16u);

    xReadHelper.Read<Asura_Vector_3>(4u, m_xOffsetError);
    xReadHelper.Read<float>(0u, m_fDistanceAlongSpline);
    xReadHelper.Read<float>(0u, m_fTimeAlongSpline);
    xReadHelper.Read<float>(0u, m_fPrevFollowSurfaceDistance);

    xReadHelper.SkipOld(0u, 3u, 1u);

    xReadHelper.Read<Asura_Vector_3>(3u, m_xTargetPosition);
    xReadHelper.Read<bool>(9u, m_bMoveExactlyToDestination, false);

    xReadHelper.Read<Asura_Vector_3>(10u, m_xPrevVelocity);
}
// match: 0x01807CC0
void Axon_Behaviour_GS2Spline::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_Behaviour::WriteToChunkStream(xStream);

    xStream << m_iState;
    xStream << m_fTimeInState;
    xStream << m_uAnimSet;
    xStream << m_iTraverseMode;
    xStream << m_bPreserveMomentumPostGS2;
    xStream << m_fDestinationOffset;
    xStream << m_iNumMovementAttemptsBeforeTeleport;
    xStream << m_uSplineEventIndex;

    xStream << m_fAnimSetDuration;

    xStream << m_xOffsetError;
    xStream << m_fDistanceAlongSpline;
    xStream << m_fTimeAlongSpline;
    xStream << m_fPrevFollowSurfaceDistance;

    xStream << m_xTargetPosition;
    xStream << m_bMoveExactlyToDestination;

    xStream << m_xPrevVelocity;
}
// match: 0x01807E70
bool Axon_Behaviour_GS2Spline::HandleMessage(const Asura_Message *pxMessage)
{
    switch (pxMessage->GetMsgID()) {


    case 103:
        if (m_iState == SPAS_MOVING || m_iState == SPSS_MOVING) {



            const Axon_Msg_GS2_Anim_Change *pxAnimChangeMsg = static_cast<const Axon_Msg_GS2_Anim_Change *>(pxMessage->GetData());
            GetBrain().PlayAnimTemplate(pxAnimChangeMsg->GetAnimSet(), false, Asura_Vector_3(LargeFloat, LargeFloat, LargeFloat), Asura_Maths::IdentityMatrix3x3);
        }







        return true;





    case 101:
        if (m_iState != FINISHED) {

            const Axon_Msg_GS2_ExitGamescene *pxEGMsg = static_cast<const Axon_Msg_GS2_ExitGamescene *>(pxMessage->GetData());



            if (pxEGMsg != NULL && pxEGMsg->ShouldPreserveMomentum() && m_iState != FM_MOVING) {

                GetBrain().SetVelocity(m_xPrevVelocity, Axon_Brain::SetParams(false, 2u));
            }

            SwitchToState(FINISHED);
        }

        return true;


    default:
        return Axon_Behaviour::HandleMessage(pxMessage);
    }
}
// match: 0x01808030
void Axon_Behaviour_GS2Spline::HandleParams(const Axon_BehaviourParams *pxParams)
{
    Axon_Behaviour::HandleParams(pxParams);

    ASURA_ASSERT(pxParams->IsBaseOrDerivativeOf( AXON_BP_TYPE_GS2_SPLINE ), "Axon_Behaviour_GS2Spline::HandleParams - unexpected params type");
    if (pxParams->IsBaseOrDerivativeOf(AXON_BP_TYPE_GS2_SPLINE)) {

        const Axon_BehaviourParams_GS2Spline *pxSplineParams = static_cast<const Axon_BehaviourParams_GS2Spline *>(pxParams);
        m_uAnimSet = pxSplineParams->GetAnimSet();
        m_iTraverseMode = pxSplineParams->GetTraverseMode();
        m_fDestinationOffset = pxSplineParams->GetDestinationOffset();
        m_iNumMovementAttemptsBeforeTeleport = pxSplineParams->GetNumMovementAttemptsBeforeTeleport();
        m_bPreserveMomentumPostGS2 = pxSplineParams->ShouldPreserveMomentumPostGS2();
        m_bMoveExactlyToDestination = pxSplineParams->ShouldMoveExactlyToDestination();


        SetRequestUpdateOnFinish(pxParams->ShouldRequestUpdateOnFinish());
    }
}
// match: 0x01808380
bool Axon_Behaviour_GS2Spline::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    if (GetGSActorBehaviour()) {

        const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid());
        if (pxLink != NULL) {

            GetBrain().EnableOwnerPhysicsCollisions(pxLink->ShouldTestForCollisions());

            VerifyPreserveMomentumParameter(*pxLink);

            switch (m_iTraverseMode) {

            case 0: SwitchToState(AM_MOVING); break;
            case 1: SwitchToState(SPAS_MOVING); break;
            case 2: SwitchToState(SPSS_MOVING); break;
            case 3: SwitchToState(FM_MOVING); break;





            default:
                SetInError(true);
                SwitchToState(FINISHED);


                break;
            }
        } else {

            SetInError(true);
        }

    } else {

        SetInError(true);
    }

    return !IsInError();
}
// match: 0x018085A0
void Axon_Behaviour_GS2Spline::Deactivate()
{
    SwitchToState(FINISHED);
    Axon_Behaviour::Deactivate();
}
// match: 0x01808600
void Axon_Behaviour_GS2Spline::PerFrameUpdate(const float fTimeslice)
{
    m_fRemainingTimeslice = fTimeslice;

    if (IsInError() || IsFinished()) {

        return;
    }

    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    m_fTimeInState += fTimeslice;

    switch (m_iState) {

    case UNSET:
        {
            return;
        }

    case AM_MOVING:
        {
            m_fRemainingTimeslice = UpdateAnimMovement(fTimeslice);
            return;
        }

    case SPAS_MOVING:
        {
            m_fRemainingTimeslice = UpdateSPASMovement(fTimeslice);
            return;
        }

    case SPSS_MOVING:
        {
            m_fRemainingTimeslice = UpdateSPSSMovement(fTimeslice);
            return;
        }

    case FM_MOVING:
        {
            UpdateFreeMovement();
            m_fRemainingTimeslice = 0.0f;
            return;
        }

    case FINISHED:
        {
            break;
        }

    default:
        {
            ASURA_ASSERTF(false, "Axon_Behaviour_GS2Spline::PerFrameUpdate - bad state (%d)", m_iState);
            SetInError(true);
            SwitchToState(FINISHED);
            break;
        }
    }
}
// match: 0x01808830
void Axon_Behaviour_GS2Spline::SwitchToState(const int iState)
{
    ExitState(m_iState, iState);
    m_iState = iState;
    m_fTimeInState = 0.0f;
    EnterState(m_iState);
}
// match: 0x018088D0
void Axon_Behaviour_GS2Spline::ExitState(const int iCurrentState, const int iNextState)
{
    switch (iCurrentState)  // RULE-EXCEPTION: R17, the target loads the switched value here; its labels count these cases, their debug output compiled out

    {
    case UNSET: break;
    case FINISHED: break;
    case AM_MOVING: break;
    case SPAS_MOVING: break;
    case SPSS_MOVING: break;
    case FM_MOVING: break;
    default: break;
    }
    switch (iCurrentState) {


    case FM_MOVING:
        DestroyChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, true, false);
        if (iNextState == FM_MOVING) {


            return;
        }
        // fall through
    case AM_MOVING:
    case SPAS_MOVING:
    case SPSS_MOVING:
        {
            const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid());
            if (pxLink != NULL) {


                while (m_uSplineEventIndex < pxLink->GetNumSplineEvents()) {

                    pxLink->SendMessagesForSplineEvent(m_uSplineEventIndex);
                    m_uSplineEventIndex++;
                }
            }
            GetBrain().StopCurrentAnimTemplate();
            return;
        }


    case FINISHED:
        SetFinished(false);





        break;
    default:
        break;
    }
}
// match: 0x01808A20
void Axon_Behaviour_GS2Spline::EnterState(const int iState)
{
    switch (iState)  // RULE-EXCEPTION: R17, the target loads the switched value here; its labels count these cases, their debug output compiled out

    {
    case UNSET: break;
    case FINISHED: break;
    case AM_MOVING: break;
    case SPAS_MOVING: break;
    case SPSS_MOVING: break;
    case FM_MOVING: break;
    default: break;
    }
    switch (iState) {

    case AM_MOVING:
        {
            bool bOk = false;

            const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid());
            if (pxLink != NULL) {

                const Asura_ServerNode_GS2Node *pxTargetNode = Asura_ServerNode_GS2Node::FindEntity(pxLink->GetTargetGuid());
                if (pxTargetNode != NULL) {

                    Asura_Vector_3 xAnimDestPos(pxTargetNode->GetPosition());
                    Asura_Matrix_3x3 xAnimDestOri;
                    pxTargetNode->GetOrientation(xAnimDestOri);

                    GetBrain().PlayAnimTemplate(m_uAnimSet, true, xAnimDestPos, xAnimDestOri);

                    bOk = true;
                }
            }

            m_fAnimSetDuration = GetBrain().GetAnimTemplateDuration(m_uAnimSet);

            bOk &= (m_fAnimSetDuration > 0.0f && m_fAnimSetDuration < LargeFloat);
            if (!bOk) {





                SetInError(true);
                SwitchToState(FINISHED);
            }

            break;
        }

    case FM_MOVING:
        {
            Asura_ServerNode_GS2Spline *pxCurrentSpline = Asura_ServerNode_GS2Spline::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid());
            Asura_ServerNode_GS2Node *pxTargetNode = NULL;
            if (pxCurrentSpline != NULL) {

                pxTargetNode = Asura_ServerNode_GS2Node::FindEntity(pxCurrentSpline->GetTargetGuid());
            }
            if (pxTargetNode != NULL) {


                m_xTargetPosition = pxTargetNode->GetPosition();
                Asura_Matrix_3x3 xTargetOrient;
                pxTargetNode->GetOrientation(xTargetOrient);

                if (m_fDestinationOffset > 0.0f) {



                    Asura_Vector_3 xRandomVector(0.0f, 0.0f, Asura_Random::GetFloat(0.0f, m_fDestinationOffset));
                    Asura_Quat xQYAxisRotation;
                    xQYAxisRotation.FromRotation(Asura_Random::GetFloat(-Pi, Pi), Asura_Vector_3(0.0f, 1.0f, 0.0f));
                    xRandomVector = xQYAxisRotation.RotateVector(xRandomVector);

                    Asura_Quat xQNodeOrient;
                    pxTargetNode->GetOrientation(xQNodeOrient);
                    xRandomVector = xQNodeOrient.RotateVector(xRandomVector);

                    m_xTargetPosition += xRandomVector;
                }

                if (pxTargetNode->ShouldFollowSurface(false)) {

                    Asura_Vector_3 xDown = Asura_Vector_3(0.0f, 1.0f, 0.0f) * xTargetOrient;

                    float fDistanceToIntersection = 0.0f;
                    Asura_Vector_3 xSurfaceNormal(Asura_Maths::ZeroVector3);
                    if (Axon_Behaviour_GS2Actor::FollowSurfaceTest(m_xTargetPosition, xDown, fDistanceToIntersection, xSurfaceNormal)) {

                        m_xTargetPosition += xDown * fDistanceToIntersection;
                    }
                }

                Axon_Behaviour_Movement *pxMovementBehaviour = static_cast<Axon_Behaviour_Movement *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, NULL, true));
                if (pxMovementBehaviour != NULL) {

                    if (pxMovementBehaviour->FindPathToWithOri(m_xTargetPosition, xTargetOrient)) {

                        pxMovementBehaviour->StartPathTraversal();
                    }
                    else
                    { // RULE-EXCEPTION: R17, compiled-out body: the $LN labels count this block, the lines 558..582 leave its gap and the CRC is exact only with it
                        { } // RULE-EXCEPTION: R17, the braces of the macro compiled out: the scope numbers count one scope in each of the three blocks



                    }
                }
                else
                { // RULE-EXCEPTION: R17, compiled-out body: the $LN labels count this block, the lines 558..582 leave its gap and the CRC is exact only with it
                    { } // RULE-EXCEPTION: R17, the braces of the macro compiled out: the scope numbers count one scope in each of the three blocks



                }
            }
            else
            { // RULE-EXCEPTION: R17, compiled-out body: the $LN labels count this block, the lines 558..582 leave its gap and the CRC is exact only with it
                { } // RULE-EXCEPTION: R17, the braces of the macro compiled out: the scope numbers count one scope in each of the three blocks



            }


            break;
        }

    case SPAS_MOVING:
    case SPSS_MOVING:
        {
            Asura_Vector_3 xSourcePosition;

            bool bOk = false;
            const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid());
            if (pxLink != NULL) {

                const Asura_ServerNode_GS2Node *pxSourceNode = Asura_ServerNode_GS2Node::FindEntity(pxLink->GetSourceGuid());
                if (pxSourceNode != NULL) {

                    xSourcePosition = pxSourceNode->GetPosition();
                    bOk = true;
                }
            }

            if (bOk) {


                Asura_Vector_3 xOwnerPosition;
                GetBrain().GetPosition(xOwnerPosition, 0u);
                m_xOffsetError = xOwnerPosition - xSourcePosition;

                GetBrain().PlayAnimTemplate(m_uAnimSet, false, Asura_Vector_3(LargeFloat, LargeFloat, LargeFloat), Asura_Maths::IdentityMatrix3x3);

            } else {





                SetInError(true);
                SwitchToState(FINISHED);
            }

            break;
        }


    case UNSET:
    case FINISHED:
        SetFinished(true);
        break;



    default:
        ASURA_ASSERTF(false, "Axon_Behaviour_GS2Spline::EnterState - switching to bad state (%d)", m_iState);

        break;
    }
}
// match: 0x018094C0
float Axon_Behaviour_GS2Spline::UpdateAnimMovement(const float fTimeslice)
{
    if (fTimeslice == 0.0f) { return 0.0f; }

    const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid());
    if (pxLink == NULL) {






        SetInError(true);
        SwitchToState(FINISHED);
        return 0.0f;
    }

    m_fTimeAlongSpline += fTimeslice;
    const float fProportionThroughAnimSet = m_fTimeAlongSpline / m_fAnimSetDuration;
    m_fDistanceAlongSpline = pxLink->GetTotalLength() * fProportionThroughAnimSet;

    if (GetBrain().GetAnimVelocity(m_xPrevVelocity)) {


        Asura_Matrix_3x3 xOrientM;
        GetBrain().GetOrientation(xOrientM);
        m_xPrevVelocity = m_xPrevVelocity * xOrientM;
    }


    if (m_uSplineEventIndex < pxLink->GetNumSplineEvents() && m_fDistanceAlongSpline >= pxLink->GetSplineEventDistance(m_uSplineEventIndex)) {

        pxLink->SendMessagesForSplineEvent(m_uSplineEventIndex);
        m_uSplineEventIndex++;
    }

    const float fRemainingTimeslice = Asura_Maths::Max<float>(m_fTimeAlongSpline - m_fAnimSetDuration, 0.0f);
    if (fRemainingTimeslice > 0.0f) {



        if (m_bPreserveMomentumPostGS2) {




            GetBrain().SetVelocity(m_xPrevVelocity, Axon_Brain::SetParams(false, 2u));
        }


        SwitchToState(FINISHED);
    }
    return fRemainingTimeslice;
}
// match: 0x01809860
float Axon_Behaviour_GS2Spline::UpdateSPASMovement(const float fTimeslice)
{
    if (fTimeslice == 0.0f) { return 0.0f; }

    const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid());
    if (pxLink == NULL) {






        SetInError(true);
        SwitchToState(FINISHED);
        return 0.0f;
    }

    Asura_Vector_3 xPosition;
    Asura_Quat xQOrientation;

    if (GetBrain().GetAnimVelocity(m_xPrevVelocity)) {


        Asura_Matrix_3x3 xOrientM;
        GetBrain().GetOrientation(xOrientM);
        m_xPrevVelocity = m_xPrevVelocity * xOrientM;

    } else if (m_fTimeInState > 0.25f) {







        SetInError(true);
        SwitchToState(FINISHED);
        return 0.0f;
    }
    const float fMovementSpeed = m_xPrevVelocity.Magnitude();
    const float fRequiredDistance = m_fDistanceAlongSpline + fMovementSpeed * fTimeslice;
    const float fActualDistance = pxLink->GetPositionFromDistance(fRequiredDistance, xPosition, &xQOrientation);


    if (m_fTimeInState <= 1.0f) {

        Asura_Vector_3 xOffsetError = m_xOffsetError * (1.0f - m_fTimeInState);
        xPosition += xOffsetError;
    }


    Asura_Vector_3 xSurfaceNormal(0.0f, -1.0f, 0.0f);
    if (pxLink->ShouldFollowSurface(false)) {

        Asura_Vector_3 xDown(0.0f, 1.0f, 0.0f);
        xDown = xQOrientation.RotateVector(xDown);

        float fDistanceToIntersection = LargeFloat;
        if (Axon_Behaviour_GS2Actor::FollowSurfaceTest(xPosition, xDown, fDistanceToIntersection, xSurfaceNormal)) {

            m_fPrevFollowSurfaceDistance = fDistanceToIntersection;

        } else {

            fDistanceToIntersection = m_fPrevFollowSurfaceDistance;
        }

        if (fDistanceToIntersection != LargeFloat) {

            xPosition += xDown * fDistanceToIntersection;
        }
    }


    if (GetBrain().SetPosition(xPosition, pxLink->ShouldIgnoreCollisions())) {

        if (pxLink->ShouldUsePointOrientation()) {

            Asura_Matrix_3x3 xOrientation;
            xQOrientation.ToMatrix(xOrientation);
            GetBrain().SetOrientation(xOrientation, Axon_Brain::SetParams(false, 2u));
            GetBrain().SetLookDirection(xOrientation.GetColumn2(), Axon_Brain::SetParams(false, 2u));

        } else {


            Asura_Vector_3 xTangent;
            pxLink->GetTangentFromDistance(fRequiredDistance, xTangent);
            if (xTangent.ApproximatelyEquals(Asura_Maths::ZeroVector3, 1e-6f)) { // RULE-EXCEPTION: R17, empty if-branch needed for exact branch layout



            } else if (pxLink->ShouldFollowSurface(false)) {


                xTangent.Normalise();

                Asura_Vector_3 xYVector = -xSurfaceNormal;
                Asura_Vector_3 xXVector = xYVector ^ xTangent;
                xXVector.Normalise();
                xTangent = xYVector ^ -xXVector;

                Asura_Matrix_3x3 xOrientation;
                xOrientation.SetColumn0(xXVector);
                xOrientation.SetColumn1(xYVector);
                xOrientation.SetColumn2(xTangent);

                GetBrain().SetOrientation(xOrientation, Axon_Brain::SetParams(false, 2u));
                GetBrain().SetLookDirection(xOrientation.GetColumn2(), Axon_Brain::SetParams(false, 2u));

            } else {


                xTangent.Normalise();

                Asura_Matrix_3x3 xOrientation;
                GetBrain().GetOrientation(xOrientation);

                Asura_Vector_3 xYVector = xOrientation.GetColumn1();
                Asura_Vector_3 xXVector = xYVector ^ xTangent;
                xXVector.Normalise();
                xYVector = -xXVector ^ xTangent;

                xOrientation.SetColumn0(xXVector);
                xOrientation.SetColumn1(xYVector);
                xOrientation.SetColumn2(xTangent);

                GetBrain().SetOrientation(xOrientation, Axon_Brain::SetParams(false, 2u));
                GetBrain().SetLookDirection(xOrientation.GetColumn2(), Axon_Brain::SetParams(false, 2u));
            }
        }
        m_fDistanceAlongSpline = fActualDistance;


        if (m_uSplineEventIndex < pxLink->GetNumSplineEvents() && m_fDistanceAlongSpline >= pxLink->GetSplineEventDistance(m_uSplineEventIndex)) {

            pxLink->SendMessagesForSplineEvent(m_uSplineEventIndex);
            m_uSplineEventIndex++;
        }



        const float fRemainingTimeslice = (fRequiredDistance - fActualDistance) / fMovementSpeed;
        if (fRemainingTimeslice > 0.0f) {



            if (m_bPreserveMomentumPostGS2) {




                GetBrain().SetVelocity(m_xPrevVelocity, Axon_Brain::SetParams(false, 2u));
            }


            SwitchToState(FINISHED);
        }
        return fRemainingTimeslice;

    } else {

        return 0.0f;
    }
}
// match: 0x0180A590
float Axon_Behaviour_GS2Spline::UpdateSPSSMovement(const float fTimeslice)
{
    if (fTimeslice == 0.0f) { return 0.0f; }

    const Asura_ServerNode_GS2Spline *pxLink = Asura_ServerNode_GS2Spline::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid());
    if (pxLink == NULL) {






        SetInError(true);
        SwitchToState(FINISHED);
        return 0.0f;
    }

    Asura_Vector_3 xPosition;
    Asura_Quat xQOrientation;

    const float fRequiredTime = m_fTimeAlongSpline + fTimeslice;
    const float fExcessTime = pxLink->GetPositionFromTime(fRequiredTime, xPosition, &xQOrientation);


    if (m_fTimeInState <= 1.0f) {

        Asura_Vector_3 xOffsetError = m_xOffsetError * (1.0f - m_fTimeInState);
        xPosition += xOffsetError;
    }


    Asura_Vector_3 xSurfaceNormal(0.0f, -1.0f, 0.0f);
    if (pxLink->ShouldFollowSurface(false)) {

        Asura_Vector_3 xDown(0.0f, 1.0f, 0.0f);
        xDown = xQOrientation.RotateVector(xDown);

        float fDistanceToIntersection = LargeFloat;
        if (Axon_Behaviour_GS2Actor::FollowSurfaceTest(xPosition, xDown, fDistanceToIntersection, xSurfaceNormal)) {

            m_fPrevFollowSurfaceDistance = fDistanceToIntersection;

        } else {

            fDistanceToIntersection = m_fPrevFollowSurfaceDistance;
        }

        if (fDistanceToIntersection != LargeFloat) {

            xPosition += xDown * fDistanceToIntersection;
        }
    }

    Asura_Vector_3 xPrevPosition;
    GetBrain().GetPosition(xPrevPosition, 0u);

    if (GetBrain().SetPosition(xPosition, pxLink->ShouldIgnoreCollisions())) {

        if (pxLink->ShouldUsePointOrientation()) {

            Asura_Matrix_3x3 xOrientation;
            xQOrientation.ToMatrix(xOrientation);
            GetBrain().SetOrientation(xOrientation, Axon_Brain::SetParams(false, 2u));
            GetBrain().SetLookDirection(xOrientation.GetColumn2(), Axon_Brain::SetParams(false, 2u));

        } else {


            Asura_Vector_3 xTangent;
            pxLink->GetTangentFromTime(fRequiredTime, xTangent);
            if (xTangent.ApproximatelyEquals(Asura_Maths::ZeroVector3, 1e-6f)) { // RULE-EXCEPTION: R17, empty if-branch needed for exact branch layout



            } else if (pxLink->ShouldFollowSurface(false)) {


                xTangent.Normalise();

                Asura_Vector_3 xYVector = -xSurfaceNormal;
                Asura_Vector_3 xXVector = xYVector ^ xTangent;
                xXVector.Normalise();
                xTangent = xYVector ^ -xXVector;

                Asura_Matrix_3x3 xOrientation;
                xOrientation.SetColumn0(xXVector);
                xOrientation.SetColumn1(xYVector);
                xOrientation.SetColumn2(xTangent);

                GetBrain().SetOrientation(xOrientation, Axon_Brain::SetParams(false, 2u));
                GetBrain().SetLookDirection(xOrientation.GetColumn2(), Axon_Brain::SetParams(false, 2u));

            } else {


                xTangent.Normalise();

                Asura_Matrix_3x3 xOrientation;
                GetBrain().GetOrientation(xOrientation);

                Asura_Vector_3 xYVector = xOrientation.GetColumn1();
                Asura_Vector_3 xXVector = xYVector ^ xTangent;
                xXVector.Normalise();
                xYVector = -xXVector ^ xTangent;

                xOrientation.SetColumn0(xXVector);
                xOrientation.SetColumn1(xYVector);
                xOrientation.SetColumn2(xTangent);

                GetBrain().SetOrientation(xOrientation, Axon_Brain::SetParams(false, 2u));
                GetBrain().SetLookDirection(xOrientation.GetColumn2(), Axon_Brain::SetParams(false, 2u));
            }
        }

        const float fRemainingTimeslice = fExcessTime;
        const float fTimesliceUsed = fTimeslice - fRemainingTimeslice;

        m_xPrevVelocity = (xPosition - xPrevPosition) / fTimesliceUsed;

        m_fTimeAlongSpline += fTimesliceUsed;
        const float fProportionAlongSpline = pxLink->GetProportionFromTime(m_fTimeAlongSpline);
        m_fDistanceAlongSpline = pxLink->GetTotalLength() * fProportionAlongSpline;


        if (m_uSplineEventIndex < pxLink->GetNumSplineEvents() && m_fDistanceAlongSpline >= pxLink->GetSplineEventDistance(m_uSplineEventIndex)) {

            pxLink->SendMessagesForSplineEvent(m_uSplineEventIndex);
            m_uSplineEventIndex++;
        }

        if (fRemainingTimeslice > 0.0f) {



            if (m_bPreserveMomentumPostGS2) {




                GetBrain().SetVelocity(m_xPrevVelocity, Axon_Brain::SetParams(false, 2u));
            }


            SwitchToState(FINISHED);
        }
        return fRemainingTimeslice;

    } else {

        return 0.0f;
    }
}
// match: 0x0180B140
void Axon_Behaviour_GS2Spline::UpdateFreeMovement()
{
    Axon_Behaviour *pxMovementBehaviour = Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false);
    bool bShouldTeleport = false;
    bool bShouldRetry = false;
    bool bShouldFinish = false;
    if (pxMovementBehaviour == NULL) {

        bShouldTeleport = true;

    } else if (pxMovementBehaviour->IsInError()) {

        if (--m_iNumMovementAttemptsBeforeTeleport == 0) {

            bShouldTeleport = true;

        } else {

            bShouldRetry = true;
        }

    } else if (pxMovementBehaviour->IsFinished()) {

        bShouldFinish = true;
    }

    if (bShouldTeleport) {







        Asura_ServerNode_GS2Spline *pxCurrentSpline = Asura_ServerNode_GS2Spline::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid());
        Asura_ServerNode_GS2Node *pxTargetNode = NULL;
        if (pxCurrentSpline != NULL) {

            pxTargetNode = Asura_ServerNode_GS2Node::FindEntity(pxCurrentSpline->GetTargetGuid());
        }
        if (pxTargetNode != NULL) {



            Asura_Matrix_3x3 xTargetOrient;
            pxTargetNode->GetOrientation(xTargetOrient);
            GetBrain().TeleportTo(m_xTargetPosition, xTargetOrient, true);
            SwitchToState(FINISHED);

        } else {





            SetInError(true);
            SwitchToState(FINISHED);
        }

    } else if (bShouldRetry) {


        SwitchToState(FM_MOVING);

    } else if (bShouldFinish) {


        SwitchToState(FINISHED);
    }
}
// match: 0x0180B370
void Axon_Behaviour_GS2Spline::VerifyPreserveMomentumParameter(const Asura_ServerNode_GS2Spline &xLink)
{



    if (m_iTraverseMode == 3) {

        m_bPreserveMomentumPostGS2 = false;
        return;
    }



    const Asura_ServerNode_GS2Node *pxTargetNode = Asura_ServerNode_GS2Node::FindEntity(xLink.GetTargetGuid());
    if (pxTargetNode == NULL || pxTargetNode->GetNumberLinks() > 0) {

        m_bPreserveMomentumPostGS2 = false;
        return;
    }


    if (!pxTargetNode->GetBespokeBTParams()) {

        return;
    }


    if (pxTargetNode->GetBespokeBTParams()->GetParamsType() != 2u) {

        m_bPreserveMomentumPostGS2 = false;
        return;
    }


    const Axon_BehaviourParams_GS2Node *pxNodeParams = static_cast<const Axon_BehaviourParams_GS2Node *>(pxTargetNode->GetBespokeBTParams());
    if (pxNodeParams->m_bStopHere) {

        m_bPreserveMomentumPostGS2 = false;
    }
}
