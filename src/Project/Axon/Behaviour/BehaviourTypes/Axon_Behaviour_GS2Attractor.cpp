#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Attractor.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_GS2Actor.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Behaviour/BehaviourParamsTypes/Axon_BehaviourParams_GS2AttractorEnRoute.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/AttractorNode/Asura_ServerNode_GS2Attractor.h"
#include "Rendering/Asura_Font_System.h"

// data: 0x01A3AF20
const char *Axon_Behaviour_GS2AttractorEnRoute::s_pszStateStrings[4] = {
    "UNSET",
    "MOVING_TO_ATTRACTOR",
    "FINAL_LERPING",
    "FINISHED",
};























// match: 0x01804030
Axon_Behaviour_GS2AttractorEnRoute::Axon_Behaviour_GS2AttractorEnRoute(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_GS2_ATTRACTOR_EN_ROUTE, xBrain)
    , m_iState(UNSET)
    , m_fDestinationOffset(0.0f)
    , m_xTargetPosition(Asura_Maths::ZeroVector3)
    , m_iNumMovementAttemptsBeforeTeleport(1)
{
}
// match: 0x018044A0
bool Axon_Behaviour_GS2AttractorEnRoute::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_GS2_ATTRACTOR_EN_ROUTE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}














// match: 0x01804520
void Axon_Behaviour_GS2AttractorEnRoute::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_GS2AttractorEnRoute::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    Axon_Behaviour::ReadFromChunkStream(xStream);

    if (uVersion == 5) {

        xStream >> m_iState;
        xStream >> m_fDestinationOffset;
        xStream >> m_xTargetPosition;
        xStream >> m_iNumMovementAttemptsBeforeTeleport;

    } else if (uVersion == 4) {

        xStream >> m_iState;
        xStream >> m_fDestinationOffset;
        xStream >> m_xTargetPosition;

    } else if (uVersion == 3) {

        xStream >> m_iState;
        unsigned int uAnimSet;
        xStream >> uAnimSet;
        xStream >> m_fDestinationOffset;
        xStream >> m_xTargetPosition;








































































    } else {

        ASURA_ASSERTF(false, "Axon_Behaviour_GS2AttractorEnRoute::ReadFromChunkStream - chunk version %u is now only handled in tools", uVersion);
    }
}
// match: 0x018047E0
void Axon_Behaviour_GS2AttractorEnRoute::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_Behaviour::WriteToChunkStream(xStream);

    xStream << m_iState;
    xStream << m_fDestinationOffset;
    xStream << m_xTargetPosition;
    xStream << m_iNumMovementAttemptsBeforeTeleport;
}
// match: 0x018048A0
void Axon_Behaviour_GS2AttractorEnRoute::HandleParams(const Axon_BehaviourParams *pxParams)
{
    Axon_Behaviour::HandleParams(pxParams);

    ASURA_ASSERT(pxParams->IsBaseOrDerivativeOf( AXON_BP_TYPE_GS2_ATTRACTOR_ENROUTE ), "Axon_Behaviour_GS2AttractorEnRoute::HandleParams - unexpected params type");
    if (pxParams->IsBaseOrDerivativeOf(AXON_BP_TYPE_GS2_ATTRACTOR_ENROUTE)) {

        const Axon_BehaviourParams_GS2AttractorEnRoute *pxAttrParams = static_cast<const Axon_BehaviourParams_GS2AttractorEnRoute *>(pxParams);
        m_fDestinationOffset = pxAttrParams->m_fDestinationOffset;
        m_iNumMovementAttemptsBeforeTeleport = pxAttrParams->m_iNumMovementAttemptsBeforeTeleport;


        SetRequestUpdateOnFinish(pxParams->ShouldRequestUpdateOnFinish());
    }
}
// match: 0x01804A20
bool Axon_Behaviour_GS2AttractorEnRoute::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    if (GetGSActorBehaviour()) {

        SwitchToState(MOVING_TO_ATTRACTOR);
        return true;

    } else {

        SetInError(true);
        return false;
    }
}
// match: 0x01804AB0
void Axon_Behaviour_GS2AttractorEnRoute::Deactivate()
{
    SwitchToState(FINISHED);
    Axon_Behaviour::Deactivate();
}
// match: 0x01804B10
void Axon_Behaviour_GS2AttractorEnRoute::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    if (IsInError() || IsFinished()) { return; }

    switch (m_iState) {

    case MOVING_TO_ATTRACTOR:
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






                const Asura_ServerNode_GS2Attractor *pxAttractor = Asura_ServerNode_GS2Attractor::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid(), true);
                if (pxAttractor != NULL) {



                    Asura_Matrix_3x3 xAttractorOrient;
                    pxAttractor->GetOrientation(xAttractorOrient);
                    GetBrain().TeleportTo(m_xTargetPosition, xAttractorOrient, true);
                    SwitchToState(FINISHED);

                } else {


                    SetInError(true);
                    SwitchToState(FINISHED);
                }

            } else if (bShouldRetry) {



                SwitchToState(MOVING_TO_ATTRACTOR);

            } else if (bShouldFinish) {



                SwitchToState(FINISHED);
            }
        }



        break;
    case UNSET:
    case FINAL_LERPING:
    case FINISHED:
    default:
        break;
    }
}











// match: 0x01804E30
void Axon_Behaviour_GS2AttractorEnRoute::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "GS2 Attractor En Route: %s", s_pszStateStrings[m_iState]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x01804F10
void Axon_Behaviour_GS2AttractorEnRoute::SwitchToState(const int iState)
{

    switch (m_iState) {




    case MOVING_TO_ATTRACTOR:
        DestroyChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, true, false);
        break;





    case FINISHED:
        SetFinished(false);







        break;
    case UNSET:
    case FINAL_LERPING:
    default:
        break;
    }
    m_iState = iState;
    switch (m_iState) {



    case MOVING_TO_ATTRACTOR:
        {
            Asura_ServerNode_GS2Attractor *pxAttractor = Asura_ServerNode_GS2Attractor::FindEntity(GetGSActorBehaviour()->GetCurrentEntityGuid(), true);
            if (pxAttractor != NULL) {


                m_xTargetPosition = pxAttractor->GetPosition();
                Asura_Matrix_3x3 xTargetOrient;
                pxAttractor->GetOrientation(xTargetOrient);

                if (m_fDestinationOffset > 0.0f) {



                    Asura_Vector_3 xRandomVector(0.0f, 0.0f, Asura_Random::GetFloat(0.0f, m_fDestinationOffset));
                    Asura_Quat xQYAxisRotation;
                    xQYAxisRotation.FromRotation(Asura_Random::GetFloat(-Pi, Pi), Asura_Vector_3(0.0f, 1.0f, 0.0f));
                    xRandomVector = xQYAxisRotation.RotateVector(xRandomVector);

                    Asura_Quat xQNodeOrient;
                    pxAttractor->GetOrientation(xQNodeOrient);
                    xRandomVector = xQNodeOrient.RotateVector(xRandomVector);

                    m_xTargetPosition += xRandomVector;
                }

                if (pxAttractor->ShouldFollowSurface(false)) {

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
                    { // RULE-EXCEPTION: R17, compiled-out body: the $LN labels count this block, the lines 420..434 leave its gap and the CRC is exact only with it

                    }
                }
                else
                { // RULE-EXCEPTION: R17, compiled-out body: the $LN labels count this block, the lines 420..434 leave its gap and the CRC is exact only with it

                }
            }
            else
            { // RULE-EXCEPTION: R17, compiled-out body: the $LN labels count this block, the lines 420..434 leave its gap and the CRC is exact only with it

            }


            break;
        }




    case FINISHED:
        SetFinished(true);





        break;
    case UNSET:
    case FINAL_LERPING:
    default:
        break;
    }
}
