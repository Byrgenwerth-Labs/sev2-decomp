#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_CanPathfindBetween.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_CanPathfindBetween.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "AI/Asura_AI_Navigation.h"
#include "AI/Asura_Nav_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Axon_Brain.h"
#include "Rendering/Asura_Font_System.h"

// data: 0x01A3B138
static float dbg_fMinPathfindPeriod = 1.0f;































// match: 0x018330B0
Axon_Behaviour_BTC_CanPathfindBetween::Axon_Behaviour_BTC_CanPathfindBetween(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_CAN_PATHFIND_BETWEEN, xBrain)
    , m_uState(STATE_WAITING)
    , m_fStateTimer(Asura_Random::GetFloat(0.0f, dbg_fMinPathfindPeriod))
    , m_pxFTFunctor(static_cast<Asura_Navigation::FromToPathFindFunctor *>(GetBrain().CreateNavigationFunctor(10)))
    , m_uPathConnectionGeneration(0)
    , m_xPath()
    , m_bHaveEverCheckedPath(false)
    , m_bPathFound(false)
{
    ASURA_ASSERT(m_pxFTFunctor, "Axon_Behaviour_BTC_CanPathfindBetween - could not create navigation functor");
}
// match: 0x01833290
Axon_Behaviour_BTC_CanPathfindBetween::~Axon_Behaviour_BTC_CanPathfindBetween()
{
    if (m_pxFTFunctor != NULL) {

        GetBrain().DestroyNavigationFunctor(m_pxFTFunctor);
        m_pxFTFunctor = NULL;
    }
}
// match: 0x01833350
bool Axon_Behaviour_BTC_CanPathfindBetween::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_CAN_PATHFIND_BETWEEN) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x018333D0
void Axon_Behaviour_BTC_CanPathfindBetween::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_CanPathfindBetween::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 2) {

        xStream >> m_fStateTimer;
        xStream >> m_uPathConnectionGeneration;
        xStream >> m_bHaveEverCheckedPath;
        xStream >> m_bPathFound;

    } else if (uVersion == 1) {

        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
        xMetaValue.ReadFromChunkStream(xStream);

        xStream >> m_fStateTimer;
        xStream >> m_uPathConnectionGeneration;
        xStream >> m_bHaveEverCheckedPath;
        xStream >> m_bPathFound;
    }
    else if (uVersion == 0) {

        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
        xMetaValue.ReadFromChunkStream(xStream);

        xStream >> m_fStateTimer;
        xStream >> m_bHaveEverCheckedPath;
        xStream >> m_bPathFound;
    }
}
// match: 0x01833690
void Axon_Behaviour_BTC_CanPathfindBetween::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_fStateTimer;
    xStream << m_uPathConnectionGeneration;
    xStream << m_bHaveEverCheckedPath;
    xStream << m_bPathFound;
}
// match: 0x01833750
void Axon_Behaviour_BTC_CanPathfindBetween::PostLoadInitialise()
{
    Axon_Behaviour::PostLoadInitialise();


    if (m_fStateTimer <= 0.0f) {

        m_fStateTimer = Asura_Random::GetFloat(0.0f, dbg_fMinPathfindPeriod);
    }
}

// match: 0x018337E0
void Axon_Behaviour_BTC_CanPathfindBetween::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}















































// match: 0x018338E0
void Axon_Behaviour_BTC_CanPathfindBetween::Deactivate()
{

    if (m_pxFTFunctor != NULL && m_pxFTFunctor->GetStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

        Asura_AI_Navigation_System::AsynchStopSearchingWaypoints(*m_pxFTFunctor);
    }

    Axon_Behaviour::Deactivate();
}
// match: 0x01833960
bool Axon_Behaviour_BTC_CanPathfindBetween::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    if (m_pxFTFunctor == NULL) {

        return false;
    }
    bool bSynchronousCheckRequired;
    bSynchronousCheckRequired = true;













    if (bSynchronousCheckRequired) {


        Asura_Navigation::FromToPathFindFunctor xFTF;
        Asura_LinkList<Asura_Navigation::PathPoint> xPath;

        if (InitialiseSearch(xFTF, xPath)) {

            m_bHaveEverCheckedPath = true;


            m_bPathFound = (xFTF.Search() == Asura_Navigation::NavigationFunctor::STATUS_OK) && (xPath.Size() > 0);
            m_uPathConnectionGeneration = xFTF.GetConnectionGeneration();
        }
        else {

            m_bPathFound = false;
        }
    }

    return m_bPathFound;
}
// match: 0x01833AE0
void Axon_Behaviour_BTC_CanPathfindBetween::SwitchToState(const unsigned int uNextState)
{

    switch (m_uState) {
    case STATE_WAITING:
    case STATE_SEARCHING:
    default:
        break;
    }







    m_uState = uNextState;
    m_fStateTimer = 0.0f;
    switch (m_uState) {
    case STATE_WAITING: {


        const float fMaxUpdatePeriod = Asura_Maths::Max<float>(dbg_fMinPathfindPeriod, GetConditionCheckPeriod());



        m_fStateTimer += Asura_Random::GetFloat(0.0f, Asura_Random::GetFloat(fMaxUpdatePeriod * -0.1f, fMaxUpdatePeriod * 0.1f) + fMaxUpdatePeriod);
        break;
    }
    case STATE_SEARCHING: {

        bool bSwitchBackToWaiting;
        bSwitchBackToWaiting = true;

        if (m_pxFTFunctor != NULL && InitialiseSearch(*m_pxFTFunctor, m_xPath)) {

            Asura_Navigation::NavigationFunctor::Status eStatus = Asura_AI_Navigation_System::AsynchSearchWaypoints(*m_pxFTFunctor);
            if (eStatus == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

                bSwitchBackToWaiting = false;
            }
            else {

                m_uPathConnectionGeneration = m_pxFTFunctor->GetConnectionGeneration();
                m_bHaveEverCheckedPath = true;


                m_bPathFound = (eStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) && (m_xPath.Size() > 0);
                bSwitchBackToWaiting = true;
            }
        }

        if (bSwitchBackToWaiting) {

            SwitchToState(STATE_WAITING);
        }
    }
    break;
    }



}

// match: 0x01833D00
bool Axon_Behaviour_BTC_CanPathfindBetween::InitialiseSearch(Asura_Navigation::FromToPathFindFunctor &xFTFunctor, Asura_LinkList<Asura_Navigation::PathPoint> &xPath)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTC_CAN_PATHFIND_BETWEEN)) {

        return false;
    }

    const Axon_BehaviourParams_BTC_CanPathfindBetween &xCPBParams = static_cast<const Axon_BehaviourParams_BTC_CanPathfindBetween &>(xParams);


    Asura_Any_Type xP1AnyType;
    Asura_Vector_3 xPositionFrom;
    if (!(xCPBParams.m_xPositionFrom.ResolveToValue(*this, xP1AnyType, Asura_Any_Type::s_xEmpty) && xP1AnyType.CopyTo<Asura_Vector_3>(xPositionFrom))) {


        SwitchToState(STATE_WAITING);
        return false;
    }

    Asura_Any_Type xP2AnyType;
    Asura_Vector_3 xPositionTo;
    if (!(xCPBParams.m_xPositionTo.ResolveToValue(*this, xP2AnyType, Asura_Any_Type::s_xEmpty) && xP2AnyType.CopyTo<Asura_Vector_3>(xPositionTo))) {


        SwitchToState(STATE_WAITING);
        return false;
    }


    xPath.Clear();


    xFTFunctor.SetTestParams(GetBrain().GetTestParams());
    xFTFunctor.SetAPParams(GetBrain().GetAPParams());
    xFTFunctor.SetFromToPos(xPositionFrom, xPositionTo);
    xFTFunctor.SetOutputBuffer(xPath);

    return true;
}
