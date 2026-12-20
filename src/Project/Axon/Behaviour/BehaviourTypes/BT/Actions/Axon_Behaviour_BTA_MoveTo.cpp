#include "Behaviour/BehaviourTypes/BT/Actions/Axon_Behaviour_BTA_MoveTo.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_MoveTo.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Rendering/Asura_Font_System.h"






































// match: 0x0181C810
Axon_Behaviour_BTA_MoveTo::Axon_Behaviour_BTA_MoveTo(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTA_MOVE_TO, xBrain), m_iState(INITIAL), m_xDestinationPos(Asura_Maths::ZeroVector3), m_fDestinationOffsetMin(0.0f), m_fDestinationOffsetMax(0.0f)
{
    SetRequestUpdateOnFinish(true);
}
// match: 0x0181C990
bool Axon_Behaviour_BTA_MoveTo::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_MOVE_TO) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0181CA10
void Axon_Behaviour_BTA_MoveTo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_MoveTo::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 6u || uVersion == 5u) {

        xStream >> m_iState;
        xStream >> m_xDestinationPos;
        xStream >> m_fDestinationOffsetMin;
        xStream >> m_fDestinationOffsetMax;

    } else if (uVersion == 4u) {

        xStream >> m_xDestinationPos;
        xStream >> m_fDestinationOffsetMin;
        xStream >> m_fDestinationOffsetMax;







































    } else {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_MoveTo::ReadFromChunkStream - this version is only handled in tools (%u)", uVersion);
    }

    if (uVersion < 6u) {

        SetRequestUpdateOnFinish(true);
    }
}
// match: 0x0181CC70
void Axon_Behaviour_BTA_MoveTo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_iState;
    xStream << m_xDestinationPos;
    xStream << m_fDestinationOffsetMin;
    xStream << m_fDestinationOffsetMax;
}

// match: 0x0181CD30
void Axon_Behaviour_BTA_MoveTo::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    static const char *
        s_aszStateStrings[3] =
        {
            "INITIAL",
            "FINDING_ROUTE",
            "TRAVERSING_ROUTE"
        };
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    Asura_Vector_3 xDestinationPos(Asura_Maths::ZeroVector3);
    float fArrivalRange = 0.0f;
    Asura_Any_Type xAnyType;
    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_MOVE_TO)) {

        const Axon_BehaviourParams_BTA_MoveTo &xMTParams = static_cast<const Axon_BehaviourParams_BTA_MoveTo &>(xParams);

        if (xMTParams.m_xDestination.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(xDestinationPos) && xMTParams.m_xArrivalRange.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(fArrivalRange)) {




            Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "A: %s: %s ( %0.2f, %0.2f, %0.2f ), %0.2f", GetParams().GetName(), s_aszStateStrings[m_iState], xDestinationPos.x, xDestinationPos.y, xDestinationPos.z, fArrivalRange);
            xTextPos.y = Asura_Font_System::GetFontHeight() * 0.5f + xTextPos.y;

            return;
        }
    }




    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "A: %s: %s error resolving position and/or arrival range", GetParams().GetName(), s_aszStateStrings[m_iState]);
    xTextPos.y = Asura_Font_System::GetFontHeight() * 0.5f + xTextPos.y;
}
































































// match: 0x0181D0D0
bool Axon_Behaviour_BTA_MoveTo::Activate()
{
    bool bOk = Axon_Behaviour::Activate();
    if (!bOk) {

        return false;
    }


    float fArrivalRange = 0.2f;
    Asura_Any_Type xAnyType;
    const Axon_BehaviourParams &xParams = GetParams();
    if (xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTA_MOVE_TO)) {

        const Axon_BehaviourParams_BTA_MoveTo &xMTParams = static_cast<const Axon_BehaviourParams_BTA_MoveTo &>(xParams);
        if (xMTParams.m_xDestination.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(m_xDestinationPos)) { // RULE-EXCEPTION: R17, target emits jmp-over-else from empty if-branch


        } else {





            bOk = false;
        }
        if (xMTParams.m_xDestinationOffsetMin.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(m_fDestinationOffsetMin)) { // RULE-EXCEPTION: R17, target emits jmp-over-else from empty if-branch


        } else {





            bOk = false;
        }
        if (xMTParams.m_xDestinationOffsetMax.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(m_fDestinationOffsetMax)) { // RULE-EXCEPTION: R17, target emits jmp-over-else from empty if-branch


        } else {





            bOk = false;
        }
        if (xMTParams.m_xArrivalRange.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<float>(fArrivalRange)) { // RULE-EXCEPTION: R17, target emits jmp-over-else from empty if-branch


        } else {





            bOk = false;
        }
    }
    else {





        bOk = false;
    }

    if (bOk) {

        ApplyOffsetToDestination();


        Axon_Behaviour_Movement *pxMovementChild = static_cast<Axon_Behaviour_Movement *>(CreateChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, NULL, true));
        if (pxMovementChild != NULL) {

            pxMovementChild->SetArrivalRange(fArrivalRange);

        } else {





            bOk = false;
        }
    }

    if (bOk) {

        FindAndStartRoute();
    }

    return bOk;
}
// match: 0x0181D3D0
void Axon_Behaviour_BTA_MoveTo::Deactivate()
{
    DestroyChildWithType(AXON_BEHAVIOUR_TYPE_MOVEMENT, true, false);

    m_iState = INITIAL;

    Axon_Behaviour::Deactivate();
}
// match: 0x0181D440
void Axon_Behaviour_BTA_MoveTo::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);
    Axon_Behaviour_Movement *pxMovementChild;

    pxMovementChild = static_cast<Axon_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));

    if (pxMovementChild == NULL) {

        SetInError(true);
        SetFinished(true);
        return;
    }
    if (IsFinished()) {

        return;
    }

    switch (m_iState) {
    default: {



        ASURA_ASSERT(false, "PerFrameUpdate() - invalid state INITIAL.");
        break;
    }
    case FINDING_ROUTE: {


        Asura_Navigation::NavigationFunctor::Status eStatus = pxMovementChild->GetSearchStatus();
        if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {

            pxMovementChild->StartPathTraversal();
            m_iState = TRAVERSING_ROUTE;
        } else {
            if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR) {

                SetInError(true);
                SetFinished(true);
            }
        }
        return;
    }



    case TRAVERSING_ROUTE:
        SetInError(pxMovementChild->IsInError());
        SetFinished(pxMovementChild->IsInError() || pxMovementChild->IsFinished());
    }



}
// match: 0x0181D670
void Axon_Behaviour_BTA_MoveTo::FindAndStartRoute()
{
    Axon_Behaviour_Movement *pxMovementChild;
    pxMovementChild = static_cast<Axon_Behaviour_Movement *>(Axon_Behaviour::GetChildWithType(this, AXON_BEHAVIOUR_TYPE_MOVEMENT, false));
    if (pxMovementChild == NULL) {

        SetInError(true);
        SetFinished(true);
        return;
    }

    Asura_Navigation::NavigationFunctor::Status eStatus = pxMovementChild->AsynchFindPathTo(m_xDestinationPos);
    if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {

        pxMovementChild->StartPathTraversal();
        m_iState = TRAVERSING_ROUTE; return;
    }
    if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

        m_iState = FINDING_ROUTE;

        return;
    }
    SetInError(true);
    SetFinished(true);

}
// match: 0x0181D780
void Axon_Behaviour_BTA_MoveTo::ApplyOffsetToDestination()
{
    if (m_fDestinationOffsetMax > 0.0f) {




        Asura_Vector_3 xRandomVector(0.0f, 0.0f, Asura_Random::GetFloat(m_fDestinationOffsetMin, m_fDestinationOffsetMax));
        Asura_Quat xYAxisRotationQ;
        xYAxisRotationQ.FromRotation(Asura_Random::GetFloat(-Pi, Pi), Asura_Vector_3(0.0f, 1.0f, 0.0f));
        xRandomVector = xYAxisRotationQ.RotateVector(xRandomVector);

        m_xDestinationPos += xRandomVector;
    }
}
