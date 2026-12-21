#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_Wander.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_Wander.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Core/Axon_Brain.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Core/Asura_Scheduler.h"
// data: 0x01A3B0C8
static const char *s_aszStateStrings[3] = {
    "WAITING_AT_POSITION",
    "MOVING_TO_POSITION",
    "MOVING_INTO_RANGE"
};
#include "Core/MetaElements/Asura_MetaTag_ReferenceList.h"
#include "Rendering/Asura_Overlay_Quad.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Core/Axon_System.h"




















// match: 0x01826920
Axon_Behaviour_BTA_Wander::Axon_Behaviour_BTA_Wander(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_WANDER, xBrain)
    , m_xCentralWanderPosition(Asura_Maths::ZeroVector3)
    , m_fWanderRange(0.0f)
    , m_fMinWaitTime(0.0f)
    , m_fMaxWaitTime(0.0f)
    , m_iState(WAITING_AT_POSITION)
    , m_fStateTimer(0.0f)
    , m_fWaitAtPositionTimer(0.0f)
    , m_uWanderFlags(0)
{
}
// match: 0x01826B40
bool Axon_Behaviour_BTA_Wander::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_WANDER) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01826BC0
void Axon_Behaviour_BTA_Wander::PostLoadInitialise()
{
    Axon_Behaviour::PostLoadInitialise();

    if (m_iState != WAITING_AT_POSITION) {

        UpdateIsInRange();

        if (m_bInRange) {

            SwitchToState(MOVING_TO_POSITION);

        } else {

            SwitchToState(MOVING_INTO_RANGE);
        }
    }
}
// match: 0x01826C70
void Axon_Behaviour_BTA_Wander::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_Wander::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2) {

        xStream >> m_fWanderRange;
        xStream >> m_iState;
        xStream >> m_fMinWaitTime;
        xStream >> m_fMaxWaitTime;
    }
    else if (uVersion == 1) {
        float fDummy;

        xStream >> m_fWanderRange;
        xStream >> fDummy;
        xStream >> fDummy;
        xStream >> m_iState;
        xStream >> m_fMinWaitTime;
        xStream >> m_fMaxWaitTime;
    }
    else if (uVersion == 0) {
        float fDummy;

        xStream.Skip(sizeof(Asura_Vector_3));
        xStream >> m_fWanderRange;
        xStream >> fDummy;
        xStream >> fDummy;
        xStream >> m_iState;
    }
}
// match: 0x01826F00
void Axon_Behaviour_BTA_Wander::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_fWanderRange;
    xStream << m_iState;
    xStream << m_fMinWaitTime;
    xStream << m_fMaxWaitTime;
}
// match: 0x01826FC0
bool Axon_Behaviour_BTA_Wander::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    m_iState = WAITING_AT_POSITION;
    m_fStateTimer = 0.0f;
    m_fWaitAtPositionTimer = 0.0f;

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_WANDER)) {

        return false;
    }

    const Axon_BehaviourParams_BTA_Wander &xWParams = static_cast<const Axon_BehaviourParams_BTA_Wander &>(xParams);
    Asura_Any_Type xAnyType;
    if (!xWParams.m_xBasePosition.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo(m_xCentralWanderPosition)) {






        GetBrain().GetPosition(m_xCentralWanderPosition, 0);
    }

    m_fWanderRange = xWParams.m_fRadius;
    m_fMinWaitTime = xWParams.m_fMinWaitTime;
    m_fMaxWaitTime = xWParams.m_fMaxWaitTime;

    UpdateIsInRange();
    if (m_bInRange) {

        SwitchToState(MOVING_TO_POSITION);

    } else {

        SwitchToState(MOVING_INTO_RANGE);
    }

    return true;
}
// match: 0x01827210
void Axon_Behaviour_BTA_Wander::Deactivate()
{
    DestroyChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, true, false);
    Axon_Behaviour::Deactivate();
}


































// match: 0x01827270
void Axon_Behaviour_BTA_Wander::UpdateIsInRange()
{
    Asura_Vector_3 xPosition;
    GetBrain().GetPosition(xPosition, 0);

    const float fDistToCenterSQ = (xPosition - m_xCentralWanderPosition).MagnitudeSquared();
    m_bInRange = fDistToCenterSQ < m_fWanderRange * m_fWanderRange;
}
// match: 0x018273C0
void Axon_Behaviour_BTA_Wander::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    m_fStateTimer += fTimeslice;

    UpdateIsInRange();

    switch (m_iState) {


    case WAITING_AT_POSITION:
        if (m_fStateTimer > m_fWaitAtPositionTimer) {

            if (m_bInRange) {

                SwitchToState(MOVING_TO_POSITION);

            } else {

                SwitchToState(MOVING_INTO_RANGE);
            }
        }
        break;



    case MOVING_TO_POSITION: {
        Axon_Behaviour_Movement *pxMovement = static_cast<Axon_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));
        if (pxMovement == NULL || pxMovement->IsFinished() || pxMovement->IsInError()) {

            SwitchToState(WAITING_AT_POSITION);


            if (m_fStateTimer >= m_fWaitAtPositionTimer) {

                SwitchToState(MOVING_TO_POSITION);
            }
        }
        break;
    }


    case MOVING_INTO_RANGE: {
        Axon_Behaviour_Movement *pxMovement = static_cast<Axon_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));
        if (pxMovement == NULL || pxMovement->IsFinished() || pxMovement->IsInError()) {

            SwitchToState(WAITING_AT_POSITION);
        }
        else if (m_bInRange) {


            SwitchToState(MOVING_TO_POSITION);
        }
    }
    }




}
// match: 0x01827610
void Axon_Behaviour_BTA_Wander::SetWaitAtPositionTimer()
{
    m_fWaitAtPositionTimer = Asura_Random::GetFloat(m_fMinWaitTime, m_fMaxWaitTime);
}
// match: 0x01827680
bool Axon_Behaviour_BTA_Wander::StartWanderMove()
{
    ASURA_ASSERT(Asura_AI_Navigation_System::GetInstance(), "Navigation System instance missing!\n");

    Axon_Behaviour_Movement *pxMovement = static_cast<Axon_Behaviour_Movement *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, NULL, true));
    if (pxMovement != NULL) {


        Asura_Navigation::AwayFromInRangePathFindFunctor *pxAFIRPFFunctor = static_cast<Asura_Navigation::AwayFromInRangePathFindFunctor *>(GetBrain().CreateNavigationFunctor(53));

        pxAFIRPFFunctor->SetTestParams(GetBrain().GetTestParams());
        pxAFIRPFFunctor->SetAPParams(GetBrain().GetAPParams());
        Asura_Vector_3 xOurPosition;
        GetBrain().GetPosition(xOurPosition, 0);
        pxAFIRPFFunctor->SetFromPos(xOurPosition);
        pxAFIRPFFunctor->SetMaxDistanceFromCenter(m_fWanderRange);
        pxAFIRPFFunctor->SetCentralPosition(m_xCentralWanderPosition);
        pxAFIRPFFunctor->SetAvoidPosAndDistance(xOurPosition, Asura_Random::GetFloat(m_fWanderRange * 0.25f, m_fWanderRange * 0.75f));

        Asura_Navigation::PathSmoothFunctor *pxRefineFunctor = static_cast<Asura_Navigation::PathSmoothFunctor *>(GetBrain().CreateNavigationFunctor(510));
        pxRefineFunctor->SetTestParams(GetBrain().GetTestParams());
        pxRefineFunctor->SetAPParams(GetBrain().GetAPParams());

        if (pxMovement->FindPath(*pxAFIRPFFunctor, pxRefineFunctor)) {

            pxMovement->StartPathTraversal();
            GetBrain().DestroyNavigationFunctor(pxAFIRPFFunctor);
            GetBrain().DestroyNavigationFunctor(pxRefineFunctor);
            return true;
        }
        else {

            GetBrain().DestroyNavigationFunctor(pxAFIRPFFunctor);
            GetBrain().DestroyNavigationFunctor(pxRefineFunctor);
        }
    }
    return false;
}
// match: 0x01827BF0
bool Axon_Behaviour_BTA_Wander::StartMoveIntoRange()
{
    Axon_Behaviour_Movement *pxMovement = static_cast<Axon_Behaviour_Movement *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, NULL, true));
    if (pxMovement != NULL) {


        if (pxMovement->FindPathTo(m_xCentralWanderPosition)) {

            pxMovement->StartPathTraversal();
            return true;
        }
    }







    return false;
}
// match: 0x01827CB0
void Axon_Behaviour_BTA_Wander::SwitchToState(int iNextState)
{
    switch (m_iState) {


    case WAITING_AT_POSITION:
        break;



    case MOVING_TO_POSITION:
    case MOVING_INTO_RANGE:
        DestroyAllChildren();

    }





    m_iState = iNextState;
    m_fStateTimer = 0.0f;
    switch (m_iState) {


    case WAITING_AT_POSITION:
        StartWaitAtPosition();
        break;



    case MOVING_TO_POSITION:
        if (!StartWanderMove()) {

            SwitchToState(WAITING_AT_POSITION);
        }
        break;



    case MOVING_INTO_RANGE:
        if (!StartMoveIntoRange()) {

            SwitchToState(WAITING_AT_POSITION);
        }

    }




}

// match: 0x01827E30
void Axon_Behaviour_BTA_Wander::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    if (HasActivateBeenCalled()) {

        Asura_DebugLineRender::AddSphere(m_xCentralWanderPosition, m_fWanderRange, 0xFF99FF33, 12, 8);

        Asura_Vector_3 xOurPosition;
        GetBrain().GetPosition(xOurPosition, 0);
        Asura_Vector_3 xUpVec(0.0f, -0.1f, 0.0f);
        Asura_DebugLineRender::AddLine(m_xCentralWanderPosition + xUpVec, xOurPosition + xUpVec, 0xFFCC0033);
    }



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "A: %s: %s", GetParams().GetName(), s_aszStateStrings[m_iState]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
