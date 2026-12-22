#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Movement_Traversal.h"
#include "AI/Asura_AI_Navigation.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_ModifyPathFind.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Physics/Asura_Physics_Object.h"
#include "Rendering/Asura_Font_System.h"








































// data: 0x01A3AF80
const char *Axon_Behaviour_Movement::s_pszStateStrings[4] = {
    "IDLE",
    "FINDING_ROUTE",
    "REFINING_ROUTE",
    "TRAVERSING_ROUTE"
};
// match: 0x0180B4E0
Axon_Behaviour_Movement::Axon_Behaviour_Movement(Axon_Brain &xBrain)
    : Axon_Behaviour(AXON_BEHAVIOUR_TYPE_MOVEMENT, xBrain), m_iState(IDLE), m_pxCurrPathPointElt(NULL), m_xTraversers(NULL), m_pxCurrTraverser(NULL), m_pxAStarFunctor(NULL), m_pxRefineFunctor(NULL), m_eSearchStatus(Asura_Navigation::NavigationFunctor::STATUS_OK), m_fArrivalRange(0.2f), m_uConnectionGeneration(0u), m_uFlags(0u) {
}
// match: 0x0180B660
bool Axon_Behaviour_Movement::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_MOVEMENT) ? true : Axon_Behaviour::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0180B6E0
void Axon_Behaviour_Movement::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_Movement::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    Axon_Behaviour::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION) {

        unsigned int uPathSize;
        xStream >> uPathSize;
        for (unsigned int u = 0; u < uPathSize; ++u) {

            Asura_Navigation::PathPoint xPathPoint;
            xPathPoint.ReadFromChunkStream(xStream);
            m_xOriginalPath.PushBack(xPathPoint);
        }

        xStream >> uPathSize;
        for (unsigned int u = 0; u < uPathSize; ++u) {

            Asura_Navigation::PathPoint xPathPoint;
            xPathPoint.ReadFromChunkStream(xStream);
            m_xPath.PushBack(xPathPoint);
        }

        unsigned int uIndex;
        xStream >> uIndex;
        if (uIndex != 0xFFFFFFFF) {

            m_pxCurrPathPointElt = m_xPath[uIndex];
        }

        xStream >> m_iState;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
        xStream >> xBitfield;

        xStream >> m_fArrivalRange;

        xStream >> m_uConnectionGeneration;
    }































































































































    if (m_iState == FINDING_ROUTE || m_iState == REFINING_ROUTE) {

        m_iState = IDLE;
    }


    m_bWeOwnFunctors = false;
    m_bCurrPathPointChanged = false;
}
// match: 0x0180BA40
void Axon_Behaviour_Movement::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Axon_Behaviour::WriteToChunkStream(xStream);

    xStream << m_xOriginalPath.Size();
    for (Asura_LinkList_ConstIt<Asura_Navigation::PathPoint> xPathIter(m_xOriginalPath, NULL); !xPathIter.Done(); xPathIter.Next()) {

        xPathIter.GetCurrent()->WriteToChunkStream(xStream);
    }

    xStream << m_xPath.Size();
    unsigned int uCurrentPointIndex = 0xFFFFFFFF;
    unsigned int uIndex = 0u;
    for (Asura_LinkList_ConstIt<Asura_Navigation::PathPoint> xPathIter(m_xPath, NULL); !xPathIter.Done(); xPathIter.Next(), ++uIndex) {

        xPathIter.GetCurrent()->WriteToChunkStream(xStream);

        if (m_pxCurrPathPointElt != NULL && &m_pxCurrPathPointElt->Data() == xPathIter.GetCurrent()) {

            uCurrentPointIndex = uIndex;
        }
    }

    xStream << uCurrentPointIndex;

    xStream << m_iState;

    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
    xBitfield.Add(m_bAtFinalDestination, 1u);


    xBitfield.Add(m_bWeOwnFunctors, 1u);
    xBitfield.Add(m_bCurrPathPointChanged, 1u);
    xBitfield.Add(m_bDontForceIdleAtEnd, 1u);
    xStream << xBitfield;

    xStream << m_fArrivalRange;

    xStream << m_uConnectionGeneration;
}
// match: 0x0180BD10
void Axon_Behaviour_Movement::PostLoadInitialise()
{
    Axon_Behaviour::PostLoadInitialise();


    if (m_iState == TRAVERSING_ROUTE) {

        StartTraversingRoute();
    }
}
// match: 0x0180BD80
void Axon_Behaviour_Movement::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    switch (m_iState) {
    case IDLE:
    {

        break;
    }
    case TRAVERSING_ROUTE:
    {

        UpdateTraversingRoute(fTimeslice);

        break;
    }
    case FINDING_ROUTE:
    {

        if (m_pxAStarFunctor != NULL) {

            m_eSearchStatus = m_pxAStarFunctor->GetStatus();
            if (m_eSearchStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {

                SwitchToState(REFINING_ROUTE);

            } else if (m_eSearchStatus == Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR) {

                SwitchToState(IDLE);
            }

        } else {

            m_eSearchStatus = Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR;
            SwitchToState(IDLE);
        }

        break;
    }
    case REFINING_ROUTE:
    {

        if (m_pxRefineFunctor != NULL) {

            m_eSearchStatus = m_pxRefineFunctor->GetStatus();
            if (m_eSearchStatus != Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

                SwitchToState(IDLE);
            }

        } else {

            SwitchToState(IDLE);
        }

        break;
    }
    default:
    {

        ASURA_ASSERTF(false, "PerFrameUpdate() - invalid state %u", m_iState);
        SwitchToState(IDLE);
        break;
    }
    }

}





















// match: 0x0180C010
bool Axon_Behaviour_Movement::StartPathTraversal()
{
    if (m_iState == IDLE) {

        SwitchToState(TRAVERSING_ROUTE);
        return true;

    } else {

        return false;
    }
}
// match: 0x0180C090
bool Axon_Behaviour_Movement::StopPathTraversal()
{
    if (m_iState == TRAVERSING_ROUTE) {

        SwitchToState(IDLE);
    }

    return true;
}
// match: 0x0180C110
bool Axon_Behaviour_Movement::FindPathTo(const Asura_Vector_3 &xDestPos)
{

    if (GetSearchStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

        if (!m_bWeOwnFunctors) {

            ASURA_ASSERT(false, "Axon_Behaviour_Movement::FindPathTo - search still in progress");
            return false;
        }
    }

    AsynchStopWork();


    m_xOriginalPath.Clear();
    m_xPath.Clear();
    m_pxCurrPathPointElt = NULL;


    SetInError(false);
    SetFinished(false);
    m_bAtFinalDestination = false;
    SwitchToState(IDLE);


    Asura_Navigation::FromToPathFindFunctor *pxFromToFunctor = NULL;
    const Axon_BehaviourParams_BTD_ModifyPathFind *pxModifyPathFindParams = GetBrain().GetModifyPathFindParams(*this);
    if (pxModifyPathFindParams != NULL) {



        pxFromToFunctor = static_cast<Asura_Navigation::FromToPathFindFunctor *>(GetBrain().CreateNavigationFunctor(pxModifyPathFindParams->m_iPathFindFunctorType));
        if (pxFromToFunctor != NULL && pxModifyPathFindParams->m_pxPFFParams != NULL) {

            pxFromToFunctor->SetNFParams(*this, *pxModifyPathFindParams->m_pxPFFParams);
        }
    }
    if (pxFromToFunctor == NULL) {



        pxFromToFunctor = static_cast<Asura_Navigation::FromToPathFindFunctor *>(GetBrain().CreateNavigationFunctor(Asura_Navigation::AXON_SEARCHFUNCTOR_PATHFIND_FROMTO));
    }
    if (pxFromToFunctor == NULL) {

        return false;
    }


    pxFromToFunctor->SetTestParams(GetBrain().GetTestParams());
    pxFromToFunctor->SetAPParams(GetBrain().GetAPParams());
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    pxFromToFunctor->SetFromToPos(xOwnerPosition, xDestPos);
    pxFromToFunctor->SetOutputBuffer(m_xOriginalPath);

    Asura_Navigation::NavigationFunctor::Status eStatus = pxFromToFunctor->Search();


    unsigned int uConnectionGeneration = pxFromToFunctor->GetConnectionGeneration();

    GetBrain().DestroyNavigationFunctor(pxFromToFunctor);

    if (eStatus != Asura_Navigation::NavigationFunctor::STATUS_OK) {


        return false;
    }


    m_xPath = m_xOriginalPath;


    Asura_Navigation::PathSmoothFunctor *pxRefineFunctor = NULL;
    if (pxModifyPathFindParams != NULL) {


        pxRefineFunctor = static_cast<Asura_Navigation::PathSmoothFunctor *>(GetBrain().CreateNavigationFunctor(pxModifyPathFindParams->m_iRefineFunctorType));
    }
    if (pxRefineFunctor == NULL) {


        pxRefineFunctor = static_cast<Asura_Navigation::PathSmoothFunctor *>(GetBrain().CreateNavigationFunctor(Asura_Navigation::AXON_REFINEFUNCTOR_SMOOTH));
    }
    if (pxRefineFunctor != NULL) {

        pxRefineFunctor->SetTestParams(GetBrain().GetTestParams());
        pxRefineFunctor->SetAPParams(GetBrain().GetAPParams());
        pxRefineFunctor->SetWorkingBuffer(m_xPath);

        if (pxRefineFunctor->Refine() != Asura_Navigation::NavigationFunctor::STATUS_OK) {


            m_xPath = m_xOriginalPath;
        }

        GetBrain().DestroyNavigationFunctor(pxRefineFunctor);
    }

    m_uConnectionGeneration = uConnectionGeneration;
    m_pxCurrPathPointElt = m_xPath.Front();

    OnPathChanged();

    return true;
}
// match: 0x0180C860
bool Axon_Behaviour_Movement::FindPathToWithOri(const Asura_Vector_3 &xDestPos, const Asura_Matrix_3x3 &xDestOri)
{

    return FindPathTo(xDestPos);
}
// match: 0x0180C8D0
bool Axon_Behaviour_Movement::FindPathAwayFrom(const Asura_Vector_3 &xAvoidPos, const float fAvoidDistance)
{

    if (GetSearchStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

        if (!m_bWeOwnFunctors) {

            ASURA_ASSERT(false, "Axon_Behaviour_Movement::FindPathAwayFrom - search still in progress");
            return false;
        }
    }

    AsynchStopWork();


    m_xOriginalPath.Clear();
    m_xPath.Clear();
    m_pxCurrPathPointElt = NULL;


    SetInError(false);
    SetFinished(false);
    m_bAtFinalDestination = false;
    SwitchToState(IDLE);




    Asura_Navigation::AwayFromPathFindFunctor *pxAwayFromFunctor = static_cast<Asura_Navigation::AwayFromPathFindFunctor *>(GetBrain().CreateNavigationFunctor(Asura_Navigation::AXON_SEARCHFUNCTOR_PATHFIND_AWAYFROM_COMBINED));
    if (pxAwayFromFunctor == NULL) {

        return false;
    }


    pxAwayFromFunctor->SetTestParams(GetBrain().GetTestParams());
    pxAwayFromFunctor->SetAPParams(GetBrain().GetAPParams());
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    pxAwayFromFunctor->SetFromPos(xOwnerPosition);
    pxAwayFromFunctor->SetAvoidPosAndDistance(xAvoidPos, fAvoidDistance);
    pxAwayFromFunctor->SetOutputBuffer(m_xOriginalPath);

    Asura_Navigation::NavigationFunctor::Status eStatus = pxAwayFromFunctor->Search();
    GetBrain().DestroyNavigationFunctor(pxAwayFromFunctor);

    if (eStatus != Asura_Navigation::NavigationFunctor::STATUS_OK) {


        return false;
    }


    m_xPath = m_xOriginalPath;




    Asura_Navigation::PathStripAndSmoothFunctor *pxRefineFunctor = static_cast<Asura_Navigation::PathStripAndSmoothFunctor *>(GetBrain().CreateNavigationFunctor(Asura_Navigation::AXON_REFINEFUNCTOR_SMOOTH));
    if (pxRefineFunctor != NULL) {

        pxRefineFunctor->SetTestParams(GetBrain().GetTestParams());
        pxRefineFunctor->SetAPParams(GetBrain().GetAPParams());
        pxRefineFunctor->SetWorkingBuffer(m_xPath);

        if (pxRefineFunctor->Refine() != Asura_Navigation::NavigationFunctor::STATUS_OK) {


            m_xPath = m_xOriginalPath;
        }

        GetBrain().DestroyNavigationFunctor(pxRefineFunctor);
    }

    m_pxCurrPathPointElt = m_xPath.Front();

    OnPathChanged();

    return true;
}
// match: 0x0180CE00
bool Axon_Behaviour_Movement::FindPath(Asura_Navigation::AStarFunctor &xAStarFunctor, Asura_Navigation::PathRefineFunctor *pxRefineFunctor)
{

    if (GetSearchStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

        if (!m_bWeOwnFunctors) {

            ASURA_ASSERT(false, "Axon_Behaviour_Movement::FindPath - search still in progress");
            return false;
        }
    }

    AsynchStopWork();


    m_xOriginalPath.Clear();
    m_xPath.Clear();
    m_pxCurrPathPointElt = NULL;


    SetInError(false);
    SetFinished(false);
    m_bAtFinalDestination = false;
    SwitchToState(IDLE);


    xAStarFunctor.SetOutputBuffer(m_xOriginalPath);
    if (xAStarFunctor.Search() != Asura_Navigation::NavigationFunctor::STATUS_OK) {


        return false;
    }


    m_xPath = m_xOriginalPath;


    if (pxRefineFunctor != NULL) {

        pxRefineFunctor->SetWorkingBuffer(m_xPath);

        if (pxRefineFunctor->Refine() != Asura_Navigation::NavigationFunctor::STATUS_OK) {


            m_xPath = m_xOriginalPath;
        }
    }

    m_pxCurrPathPointElt = m_xPath.Front();

    OnPathChanged();

    return true;
}
// match: 0x0180D060
Asura_Navigation::NavigationFunctor::Status Axon_Behaviour_Movement::AsynchFindPathTo(const Asura_Vector_3 &xDestPos)
{

    if (GetSearchStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

        if (!m_bWeOwnFunctors) {

            ASURA_ASSERT(false, "Axon_Behaviour_Movement::AsynchFindPathTo - search still in progress");
            return Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR;
        }
    }

    AsynchStopWork();


    SetInError(false);
    SetFinished(false);
    m_bAtFinalDestination = false;
    SwitchToState(IDLE);


    m_xOriginalPath.Clear();
    m_xPath.Clear();
    m_pxCurrPathPointElt = NULL;


    Asura_Navigation::FromToPathFindFunctor *pxFromToFunctor = NULL;
    const Axon_BehaviourParams_BTD_ModifyPathFind *pxModifyPathFindParams = GetBrain().GetModifyPathFindParams(*this);
    if (pxModifyPathFindParams != NULL) {



        pxFromToFunctor = static_cast<Asura_Navigation::FromToPathFindFunctor *>(GetBrain().CreateNavigationFunctor(pxModifyPathFindParams->m_iPathFindFunctorType));
        if (pxFromToFunctor != NULL && pxModifyPathFindParams->m_pxPFFParams != NULL) {

            pxFromToFunctor->SetNFParams(*this, *pxModifyPathFindParams->m_pxPFFParams);
        }
    }
    if (pxFromToFunctor == NULL) {



        pxFromToFunctor = static_cast<Asura_Navigation::FromToPathFindFunctor *>(GetBrain().CreateNavigationFunctor(Asura_Navigation::AXON_SEARCHFUNCTOR_PATHFIND_FROMTO));
    }
    if (pxFromToFunctor == NULL) {

        return Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR;
    }

    pxFromToFunctor->SetTestParams(GetBrain().GetTestParams());
    pxFromToFunctor->SetAPParams(GetBrain().GetAPParams());
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    pxFromToFunctor->SetFromToPos(xOwnerPosition, xDestPos);
    pxFromToFunctor->SetOutputBuffer(m_xOriginalPath);

    m_pxAStarFunctor = pxFromToFunctor;
    m_bWeOwnFunctors = true;


    Asura_Navigation::PathSmoothFunctor *pxRefineFunctor = NULL;
    if (pxModifyPathFindParams != NULL) {


        pxRefineFunctor = static_cast<Asura_Navigation::PathSmoothFunctor *>(GetBrain().CreateNavigationFunctor(pxModifyPathFindParams->m_iRefineFunctorType));
    }
    if (pxRefineFunctor == NULL) {


        pxRefineFunctor = static_cast<Asura_Navigation::PathSmoothFunctor *>(GetBrain().CreateNavigationFunctor(Asura_Navigation::AXON_REFINEFUNCTOR_SMOOTH));
    }
    if (pxRefineFunctor != NULL) {

        pxRefineFunctor->SetTestParams(GetBrain().GetTestParams());
        pxRefineFunctor->SetAPParams(GetBrain().GetAPParams());
        pxRefineFunctor->SetWorkingBuffer(m_xPath);
    }

    m_pxRefineFunctor = pxRefineFunctor;

    SwitchToState(FINDING_ROUTE);
    return GetSearchStatus();
}

// match: 0x0180D5F0
Asura_Navigation::NavigationFunctor::Status Axon_Behaviour_Movement::AsynchFindPathToWithOri(const Asura_Vector_3 &xDestPos, const Asura_Matrix_3x3 &xDestOri)
{

    return AsynchFindPathTo(xDestPos);
}

// match: 0x0180D660
Asura_Navigation::NavigationFunctor::Status Axon_Behaviour_Movement::AsynchFindPathAwayFrom(const Asura_Vector_3 &xAvoidPos, const float fAvoidDistance)
{

    if (GetSearchStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

        if (!m_bWeOwnFunctors) {

            ASURA_ASSERT(false, "Axon_Behaviour_Movement::AsynchFindPathAwayFrom - search still in progress");
            return Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR;
        }
    }

    AsynchStopWork();


    SetInError(false);
    SetFinished(false);
    m_bAtFinalDestination = false;
    SwitchToState(IDLE);


    m_xOriginalPath.Clear();
    m_xPath.Clear();
    m_pxCurrPathPointElt = NULL;




    Asura_Navigation::AwayFromPathFindFunctor *pxAwayFromFunctor = static_cast<Asura_Navigation::AwayFromPathFindFunctor *>(GetBrain().CreateNavigationFunctor(Asura_Navigation::AXON_SEARCHFUNCTOR_PATHFIND_AWAYFROM_COMBINED));
    if (pxAwayFromFunctor == NULL) {

        return Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR;
    }

    pxAwayFromFunctor->SetTestParams(GetBrain().GetTestParams());
    pxAwayFromFunctor->SetAPParams(GetBrain().GetAPParams());
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    pxAwayFromFunctor->SetFromPos(xOwnerPosition);
    pxAwayFromFunctor->SetAvoidPosAndDistance(xAvoidPos, fAvoidDistance);
    pxAwayFromFunctor->SetOutputBuffer(m_xOriginalPath);

    m_pxAStarFunctor = pxAwayFromFunctor;
    m_bWeOwnFunctors = true;




    Asura_Navigation::PathStripAndSmoothFunctor *pxRefineFunctor = static_cast<Asura_Navigation::PathStripAndSmoothFunctor *>(GetBrain().CreateNavigationFunctor(Asura_Navigation::AXON_REFINEFUNCTOR_SMOOTH));
    if (pxRefineFunctor != NULL) {

        pxRefineFunctor->SetTestParams(GetBrain().GetTestParams());
        pxRefineFunctor->SetAPParams(GetBrain().GetAPParams());
        pxRefineFunctor->SetWorkingBuffer(m_xPath);
    }

    m_pxRefineFunctor = pxRefineFunctor;

    SwitchToState(FINDING_ROUTE);
    return GetSearchStatus();
}

// match: 0x0180DAC0
Asura_Navigation::NavigationFunctor::Status Axon_Behaviour_Movement::AsynchFindPath(Asura_Navigation::AStarFunctor &xAStarFunctor, Asura_Navigation::PathRefineFunctor *pxRefineFunctor)
{

    if (GetSearchStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

        if (!m_bWeOwnFunctors) {

            ASURA_ASSERT(false, "Axon_Behaviour_Movement::AsynchFindPath - search still in progress");
            return Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR;
        }
    }

    AsynchStopWork();


    SetInError(false);
    SetFinished(false);
    m_bAtFinalDestination = false;
    SwitchToState(IDLE);


    m_xOriginalPath.Clear();
    m_xPath.Clear();
    m_pxCurrPathPointElt = NULL;


    xAStarFunctor.SetOutputBuffer(m_xOriginalPath);

    m_pxAStarFunctor = &xAStarFunctor;
    m_bWeOwnFunctors = false;

    if (pxRefineFunctor != NULL) {

        pxRefineFunctor->SetWorkingBuffer(m_xPath);
    }

    m_pxRefineFunctor = pxRefineFunctor;

    SwitchToState(FINDING_ROUTE);
    return GetSearchStatus();
}
// match: 0x0180DCE0
void Axon_Behaviour_Movement::AsynchStopWork()
{
    if (m_iState == FINDING_ROUTE) {


        ASURA_ASSERT(!m_pxRefineFunctor || m_pxRefineFunctor->GetStatus() != Asura_Navigation::NavigationFunctor::STATUS_WORKING, "Axon_Behaviour_Movement::AsynchStopWork - algorithm error");

        if (m_pxAStarFunctor != NULL && m_pxAStarFunctor->GetStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

            Asura_AI_Navigation_System::AsynchStopSearchingWaypoints(*m_pxAStarFunctor);
        }
    }
    else if (m_iState == REFINING_ROUTE) {


        ASURA_ASSERT(m_pxAStarFunctor && m_pxAStarFunctor->GetStatus() != Asura_Navigation::NavigationFunctor::STATUS_WORKING, "Axon_Behaviour_Movement::AsynchStopWork - algorithm error");
        if (m_pxRefineFunctor != NULL && m_pxRefineFunctor->GetStatus() == Asura_Navigation::NavigationFunctor::STATUS_WORKING) {

            Asura_AI_Navigation_System::AsynchStopRefiningRoute(*m_pxRefineFunctor);
        }
    }

    if (m_bWeOwnFunctors) {

        if (m_pxAStarFunctor != NULL) {

            GetBrain().DestroyNavigationFunctor(m_pxAStarFunctor);
        }
        if (m_pxRefineFunctor != NULL) {

            GetBrain().DestroyNavigationFunctor(m_pxRefineFunctor);
        }
    }

    m_pxAStarFunctor = NULL;
    m_pxRefineFunctor = NULL;
    m_eSearchStatus = Asura_Navigation::NavigationFunctor::STATUS_OK;
}
// match: 0x0180DF70
void Axon_Behaviour_Movement::SetCurrentPathPoint(const Asura_ListElt<Asura_Navigation::PathPoint> *pxPathPointElt)
{

    if (m_pxCurrPathPointElt != NULL) {


        bool bOk = false;
        const Asura_ListElt<Asura_Navigation::PathPoint> *pxTestElt = m_pxCurrPathPointElt;
        while (pxTestElt != NULL && !bOk) {

            bOk = pxTestElt == pxPathPointElt;
            pxTestElt = pxTestElt->Next();
        }
        ASURA_ASSERT(bOk, "Axon_Behaviour_Movement::SetCurrentPathPoint - path point on different path");
    }


    m_bCurrPathPointChanged = true;
    m_pxCurrPathPointElt = pxPathPointElt;
}
// match: 0x0180E090
void Axon_Behaviour_Movement::IncrementCurrentPathPoint()
{
    m_bCurrPathPointChanged = true;
    if (m_pxCurrPathPointElt != NULL) {

        m_pxCurrPathPointElt = m_pxCurrPathPointElt->Next();
    }
}
// match: 0x0180E110
float Axon_Behaviour_Movement::GetPathRemainingLength() const
{
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);
    return Asura_Navigation::GetPathLengthAfter(m_pxCurrPathPointElt, xOwnerPosition);
}

// match: 0x0180E200
float Axon_Behaviour_Movement::GetPathLength() const
{
    return Asura_Navigation::GetPathLength(m_xPath);
}











// match: 0x0180E260
void Axon_Behaviour_Movement::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "Movement: %s", s_pszStateStrings[m_iState]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;

    Asura_Navigation::RenderPath(m_xPath, 0u);

    if (m_pxCurrTraverser != NULL) {

        m_pxCurrTraverser->RenderDebugInfo(xTextPos);
    }
}

// match: 0x0180E390
void Axon_Behaviour_Movement::Deactivate()
{
    AsynchStopWork();
    StopPathTraversal();

    SetInError(false);
    SetFinished(false);
    SwitchToState(IDLE);

    m_xOriginalPath.Clear();
    m_xPath.Clear();
    m_pxCurrPathPointElt = NULL;
    m_iState = IDLE;

    m_uFlags = 0u;

    Axon_Behaviour::Deactivate();
}
// match: 0x0180E4A0
void Axon_Behaviour_Movement::SwitchToState(int iNextState)
{

    switch (m_iState) {
    case FINDING_ROUTE:


        if (m_pxAStarFunctor != NULL) {

            if (m_bWeOwnFunctors) {

                GetBrain().DestroyNavigationFunctor(m_pxAStarFunctor);
            }
            m_pxAStarFunctor = NULL;
        }

        if (iNextState == IDLE) {


            if (m_pxRefineFunctor != NULL) {

                if (m_bWeOwnFunctors) {

                    GetBrain().DestroyNavigationFunctor(m_pxRefineFunctor);
                }
                m_pxRefineFunctor = NULL;
            }

            m_bWeOwnFunctors = false;
        }

        break;
    case REFINING_ROUTE:



        if (m_pxRefineFunctor != NULL) {

            if (m_bWeOwnFunctors) {

                GetBrain().DestroyNavigationFunctor(m_pxRefineFunctor);
            }
            m_pxRefineFunctor = NULL;
        }

        m_bWeOwnFunctors = false;

        m_pxCurrPathPointElt = m_xPath.Front();

        OnPathChanged();

        break;
    case TRAVERSING_ROUTE:



        if (m_pxCurrTraverser != NULL) {

            m_pxCurrTraverser->Stop();
            m_pxCurrTraverser = NULL;
        }

        if (!m_bDontForceIdleAtEnd) {

            GetBrain().SetVelocity(Asura_Maths::ZeroVector3, Axon_Brain::SetParams(false, 1u));
        }

        GetBrain().PopOwnerPhysicsObjectType();
        break;
    }








    m_iState = iNextState;


    switch (m_iState) {
    case TRAVERSING_ROUTE:



        GetBrain().PushOwnerPhysicsObjectType(ASURA_PHYSICS_OBJECT_ACTOR);


        StartTraversingRoute();

        break;
    case FINDING_ROUTE:



        if (m_pxAStarFunctor != NULL) {


            m_eSearchStatus = Asura_AI_Navigation_System::AsynchSearchWaypoints(*m_pxAStarFunctor);
            m_uConnectionGeneration = m_pxAStarFunctor->GetConnectionGeneration();
            if (m_eSearchStatus == Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR) {

                SwitchToState(IDLE);

            } else if (m_eSearchStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {

                SwitchToState(REFINING_ROUTE);
            }

        } else {


            m_eSearchStatus = Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR;
            SwitchToState(IDLE);
        }

        break;
    case REFINING_ROUTE:




        m_xPath = m_xOriginalPath;


        if (m_pxRefineFunctor != NULL) {


            m_eSearchStatus = Asura_AI_Navigation_System::AsynchRefineRoute(*m_pxRefineFunctor);
            if (m_eSearchStatus == Asura_Navigation::NavigationFunctor::STATUS_IN_ERROR) {


                m_xPath = m_xOriginalPath;
                SwitchToState(IDLE);

            } else if (m_eSearchStatus == Asura_Navigation::NavigationFunctor::STATUS_OK) {

                SwitchToState(IDLE);
            }

        } else {


            SwitchToState(IDLE);
        }
        break;
    }








}
// match: 0x0180E9E0
void Axon_Behaviour_Movement::StartTraversingRoute()
{
    m_pxCurrTraverser = FindNextTraverser();
    if (m_pxCurrTraverser != NULL) {

        m_pxCurrTraverser->Start();
        if (m_pxCurrTraverser->IsInError()) {

            SetInError(true);
            SetFinished(true);
            SwitchToState(IDLE);
        }

    } else {

        SetInError(true);
        SetFinished(true);
        SwitchToState(IDLE);
    }
}
// match: 0x0180EB50
void Axon_Behaviour_Movement::CalculateIsAtFinalDestination()
{
    Asura_Vector_3 xOwnerPosition;
    GetBrain().GetPosition(xOwnerPosition, 0u);

    Asura_Navigation::APParams xAPParams(GetBrain().GetAPParams());
    xAPParams.m_fMaxCoplanarOffset = m_fArrivalRange;


    if (m_xPath.Back() == NULL || Asura_AI_Navigation_System::AtPosition(xOwnerPosition, m_xPath.Back()->Data().m_xPosition, xAPParams)) {

        SetIsAtFinalDestination();
    }
}
// match: 0x0180ECF0
bool Axon_Behaviour_Movement::CanTerminate() const
{
    if (!Axon_Behaviour::CanTerminate()) {

        return false;
    }

    if (GetCurrentTraverser() && !GetCurrentTraverser()->CanBeInterrupted()) {

        return false;
    }

    return true;
}
// match: 0x0180EDA0
void Axon_Behaviour_Movement::RegisterTraverser(Axon_LinkTraverser *pxTraverser)
{
    pxTraverser->SetMovement(*this);
    m_xTraversers.PushBack(pxTraverser);
}
// match: 0x0180EE60
void Axon_Behaviour_Movement::RegisterTraverserBefore(const Axon_LinkTraverser *pxTraverser, Axon_LinkTraverser *pxTraverserToRegister)
{
    pxTraverserToRegister->SetMovement(*this);

    Asura_Collection_LinkedList<Axon_LinkTraverser *>::Iterator xIter = m_xTraversers.FindIterator(const_cast<Axon_LinkTraverser *>(pxTraverser));
    if (!xIter.IsDone()) {

        m_xTraversers.Insert(xIter, pxTraverserToRegister);

    } else {


        m_xTraversers.PushBack(pxTraverserToRegister);
    }
}
// match: 0x0180EF50
void Axon_Behaviour_Movement::RegisterTraverserAfter(const Axon_LinkTraverser *pxTraverser, Axon_LinkTraverser *pxTraverserToRegister)
{
    pxTraverserToRegister->SetMovement(*this);

    Asura_Collection_LinkedList<Axon_LinkTraverser *>::Iterator xIter = m_xTraversers.FindIterator(const_cast<Axon_LinkTraverser *>(pxTraverser));
    if (!xIter.IsDone()) {

        xIter.Next();
        m_xTraversers.Insert(xIter, pxTraverserToRegister);

    } else {


        m_xTraversers.PushBack(pxTraverserToRegister);
    }
}
// match: 0x0180F040
void Axon_Behaviour_Movement::UnregisterTraverser(Axon_LinkTraverser *pxTraverser)
{
    m_xTraversers.FindAndErase(pxTraverser);
}
// match: 0x0180F0A0
bool Axon_Behaviour_Movement::PathIsBlocked() const
{
    if (m_uConnectionGeneration == Asura_AI_Navigation_System::GetConnectionGeneration()) {

        return false;
    }

    Asura_LinkList_ConstIt<Asura_Navigation::PathPoint> xIter(m_xOriginalPath, NULL);
    xIter.Next();

    for (; !xIter.Done(); xIter.Next()) {

        const Asura_Navigation::PathPoint &xCurrPoint = xIter.GetCurrentNode()->Prev()->Data();
        const Asura_Navigation::PathPoint &xNextPoint = xIter.GetCurrentNode()->Data();

        if (xCurrPoint.m_ucLinkIndex == 255) {

            continue;
        }


        const Asura_AI_NavConnection *pxLink = Asura_AI_Navigation_System::GetWaypointLink(xCurrPoint.m_usWPID, xNextPoint.m_usWPID);

        if (pxLink == NULL) {

            continue;
        }

        if (pxLink->GetFlags() & 1) {

            return true;
        }
    }

    return false;
}

// match: 0x0180F210
void Axon_Behaviour_Movement::UpdateTraversingRoute(const float fTimeslice)
{
    if (m_pxCurrPathPointElt == NULL || m_xPath.Size() == 0) {

        SetFinished(true);
        SwitchToState(IDLE);
        return;
    }


    if (PathIsBlocked()) {

        SetInError(true);
        SetFinished(true);
        SwitchToState(IDLE);
        return;
    }


    if (m_pxCurrTraverser != NULL) {

        m_pxCurrTraverser->PerFrameUpdate(fTimeslice);
        if (m_pxCurrTraverser->IsInError()) {

            SetInError(true);
            SetFinished(true);
            SwitchToState(IDLE);
            return;

        } else if (m_pxCurrTraverser->IsStuck()) {











            SetInError(true);
            SetFinished(true);
            SwitchToState(IDLE);
            return;

        } else if (m_pxCurrTraverser->IsFinished()) {

            m_pxCurrTraverser->Stop();
            m_pxCurrTraverser = NULL;
        }
    }


    CalculateIsAtFinalDestination();
    if (GetIsAtFinalDestination() && (m_pxCurrTraverser == NULL || m_pxCurrTraverser->CanBeInterrupted())) {

        SetFinished(true);
        SwitchToState(IDLE);
        return;
    }


    if (m_pxCurrTraverser == NULL || m_pxCurrTraverser->CanBeInterrupted()) {

        m_bCurrPathPointChanged = false;

        Axon_LinkTraverser *pxNextTraverser = FindNextTraverser();
        if (pxNextTraverser != NULL && pxNextTraverser != m_pxCurrTraverser) {

            if (m_pxCurrTraverser != NULL && m_pxCurrTraverser->CanBeInterrupted()) {

                m_pxCurrTraverser->Stop();
                m_pxCurrTraverser = NULL;
            }
            if (m_pxCurrTraverser == NULL) {

                m_pxCurrTraverser = pxNextTraverser;
                m_pxCurrTraverser->Start();
            }
            if (m_pxCurrTraverser->IsInError()) {

                SetInError(true);
                SetFinished(true);
                SwitchToState(IDLE);
            }
        }
    }


    if (m_pxCurrTraverser == NULL) {

        SetInError(true);
        SetFinished(true);
        SwitchToState(IDLE);
    }
}
// match: 0x0180F770
Axon_LinkTraverser *Axon_Behaviour_Movement::FindNextTraverser()
{
    for (Asura_Collection_LinkedList<Axon_LinkTraverser *>::Iterator xTravIter = m_xTraversers.BeginIteration(); !xTravIter.IsDone(); xTravIter.Next()) {

        if (xTravIter.GetData()->ShouldStart()) {

            return xTravIter.GetData();
        }
    }

    return NULL;
}
