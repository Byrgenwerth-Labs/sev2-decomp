#include "AI/Sniper2_Nav_Types.h"
#include "AI/Asura_AI_Navigation.h"
#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/AnchorPoint/Sniper2_ServerNode_AnchorPoint.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Rendering/Asura_Font_System.h"

// data: 0x01A3A4A8
static float dbg_fOverLoadTimeout = 3.0f;
















// data: 0x01E6A5A0
Asura_List<Asura_Navigation::Sniper2PositionEvalFunctor::WPInfo> Asura_Navigation::Sniper2PositionEvalFunctor::s_xWPInfoList;
// data: 0x01E6A5AC
Asura_List<Asura_Navigation::Sniper2FindLeastExposureFunctor::WPInfo> Asura_Navigation::Sniper2FindLeastExposureFunctor::s_xFindPositionWPInfoList;








// match: 0x0179DD50
Asura_Navigation::Sniper2_TestParams::Sniper2_TestParams()
    : m_pxActor(NULL), m_pxActorAnchor(NULL)
{

}
// match: 0x0179DF70
bool Asura_Navigation::Sniper2_TestParams::IsValidWaypoint(const Asura_AI_NavVertex &xWP) const
{
    if (m_pxActor != NULL) {

        if (m_pxActor->GetIsInAnchor()) {

            if (m_pxActorAnchor != NULL && m_pxActorAnchor->GetLimitActorPathingToAnchor()) {

                if (!m_pxActorAnchor->Contains(xWP.m_xPosition)) {

                    return false;
                }
            }
        }
    }

    return PARENT::IsValidWaypoint(xWP);
}
// match: 0x0179E050
bool Asura_Navigation::Sniper2_TestParams::IsValidLink(const Asura_AI_NavConnection &xLink) const
{
    if (m_pxActor != NULL) {

        if (m_pxActor->GetIsInAnchor()) {

            if (m_pxActorAnchor != NULL && m_pxActorAnchor->GetLimitActorPathingToAnchor()) {

                Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(xLink.GetIndex());

                if (pxWaypoint != NULL) {

                    if (!m_pxActorAnchor->Contains(pxWaypoint->GetPosition())) {

                        return false;
                    }
                }
            }
        }
    }

    return PARENT::IsValidLink(xLink);
}

// match: 0x0179E150
Asura_Navigation::Sniper2FromToWithThreatLOFNFParams::Sniper2FromToWithThreatLOFNFParams()
    : NavigationFunctorParams(SNIPER2_NAVFUNCTORPARAMS_FROMTOWITHTHREATLOF), m_xLOFAvoidPosition(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
}
// match: 0x0179E2C0
Asura_Navigation::Sniper2FromToWithThreatLOFNFParams &Asura_Navigation::Sniper2FromToWithThreatLOFNFParams::operator=(const Asura_Navigation::Sniper2FromToWithThreatLOFNFParams &xRHS)
{
    PARENT::operator=(*this); // BUG: the original passes *this, so the base assigns itself

    if (this != &xRHS) {

        m_xLOFAvoidPosition = xRHS.m_xLOFAvoidPosition;
    }

    return *this;
}
// match: 0x0179E340
void Asura_Navigation::Sniper2FromToWithThreatLOFNFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    m_xLOFAvoidPosition.ReadFromChunkStream(xStream);
}
// match: 0x0179E420
void Asura_Navigation::Sniper2FromToWithThreatLOFNFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xLOFAvoidPosition.WriteToChunkStream(xStream);
}
// match: 0x0179E4A0
bool Asura_Navigation::Sniper2FromToWithThreatLOFNFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return (iNavFunctorParamsType == SNIPER2_NAVFUNCTORPARAMS_FROMTOWITHTHREATLOF) ? true : PARENT::IsBaseOrDerivativeOf(iNavFunctorParamsType);
}


















































// match: 0x0179E520
Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor::Sniper2FromToWithThreatLOFDataPathFindFunctor()
    : m_usAvoidWaypointID(ASURA_INVALID_WAYPOINT_ID)
{
}
// match: 0x0179E650
bool Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{


    return (iSearchFunctorType == SNIPER2_SEARCHFUNCTOR_FROMTO_WITH_THREAT_LOFDATAPATHFIND) ? true : PARENT::IsBaseOrDerivativeOf(iSearchFunctorType);
}
// match: 0x0179E6D0
void Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams)
{
    PARENT::SetNFParams(xOwnerBehaviour, xParams);

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_NAVFUNCTORPARAMS_FROMTOWITHTHREATLOF)) {


        const Asura_Navigation::Sniper2FromToWithThreatLOFNFParams &xFTWTLOFParams = static_cast<const Asura_Navigation::Sniper2FromToWithThreatLOFNFParams &>(xParams);

        Asura_Any_Type xAnyType;
        Asura_Vector_3 xAvoidPosition;
        if (xFTWTLOFParams.m_xLOFAvoidPosition.ResolveToValue(xOwnerBehaviour, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo<Asura_Vector_3>(xAvoidPosition)) {

            m_usAvoidWaypointID = static_cast<unsigned short>(Asura_AI_Navigation_System::GetNearestWaypointID(xAvoidPosition, GetTestParams()));
        }
    }
}
// match: 0x0179E840
float Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor::CalculateTraversalCost(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData)
{
    float fParentCost = PARENT::CalculateTraversalCost(xData);

    Asura_AI_LOFData *pxLOFData = Asura_AI_Navigation_System::GetLOFData();
    ASURA_ASSERT(pxLOFData, "CalculateTraversalCost() - path find functor that uses LOF Data but we have none. LOF Data needs to be included in Waypoint Generation.");
    if (pxLOFData != NULL) {

        Asura_Vector_3 xDirection = Asura_AI_Navigation_System::GetWaypoint(m_usAvoidWaypointID)->GetPosition() - xData.m_pxNextWP->GetPosition();
        const float fMaxLOFDist = pxLOFData->GetMaxLOFValue(xData.m_uNextWPID, xDirection);
        const float fMinLOFDist = pxLOFData->GetMinLOFValue(xData.m_uNextWPID, xDirection);
        const float fLOFDist = (fMaxLOFDist + fMinLOFDist) * 0.05f;

        const float fDistanceToAvoidTarget = xDirection.Magnitude();

        if (fLOFDist > fDistanceToAvoidTarget) {

            fParentCost *= (fLOFDist - fDistanceToAvoidTarget) * (fLOFDist - fDistanceToAvoidTarget);
        }
    }

    return fParentCost;
}
// match: 0x0179EAD0
float Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor::EstimateCostToGoal(const Asura_Navigation::NavigationFunctor::RunningSearchData &xSearchData)
{
    float fResult = PARENT::EstimateCostToGoal(xSearchData);
    fResult *= 0.25f;
    return fResult;
}
// match: 0x0179EB50
bool Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor::SetLOFAvoidWaypointID(const Asura_Vector_3 &xAvoidPosition)
{
    m_usAvoidWaypointID = static_cast<unsigned short>(Asura_AI_Navigation_System::GetNearestWaypointID(xAvoidPosition, GetTestParams()));
    return m_usAvoidWaypointID != ASURA_INVALID_WAYPOINT_ID;
}
// match: 0x0179EBD0
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(SNIPER2_NAVFUNCTORPARAMS_FROMTOWITHTHREATLOF);
}
// match: 0x0179EC50
void Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    PARENT::FillNFParams(xParams);

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_NAVFUNCTORPARAMS_FROMTOWITHTHREATLOF)) {

        Asura_Navigation::Sniper2FromToWithThreatLOFNFParams &xFTWTLOFParams = static_cast<Asura_Navigation::Sniper2FromToWithThreatLOFNFParams &>(xParams);

        const Asura_AI_NavVertex *pxWP = Asura_AI_Navigation_System::GetWaypoint(m_usAvoidWaypointID);
        if (pxWP != NULL) {

            xFTWTLOFParams.m_xLOFAvoidPosition = pxWP->GetPosition();
        }
    }
}






// match: 0x0179ED10
Asura_Navigation::Sniper2PositionEvalFunctor::Sniper2PositionEvalFunctor()
{
    for (int i = 0; i != MAX_STORED_BEST_WAYPOINTS; ++i)
    {
        m_uBestScores[i] = 0;
        m_uBestWaypoints[i] = ASURA_INVALID_WAYPOINT_ID; }


}



// match: 0x0179EEF0
Asura_Navigation::Sniper2PositionEvalFunctor::Sniper2PositionEvalFunctor(const unsigned int uStartWPID, const float fRange, Asura_Navigation::Sniper2_PosEvalParams xParams, unsigned int (__cdecl *pfnWaypointScoringFn)(Asura_Navigation::Sniper2_PosEvalParams))
    : m_pfnWaypointScoringFn(pfnWaypointScoringFn), m_xPosEvalParams(xParams)
{
    SetStartWPID(uStartWPID);
    SetRange(fRange);

    for (int i = 0; i != MAX_STORED_BEST_WAYPOINTS; ++i) {

        m_uBestScores[i] = 0;
        m_uBestWaypoints[i] = ASURA_INVALID_WAYPOINT_ID;
    }


    DestroyList();

    if (m_xPosEvalParams.m_uActorGuid != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_xPosEvalParams.m_uActorGuid);

        if (pxActor != NULL && pxActor->GetBrain()) {

            Axon_Project_Brain *pxBrain = static_cast<Axon_Project_Brain *>(pxActor->GetBrain());

            if (pxBrain != NULL) {

                pxBrain->DestroyList();
            }
        }
    }



}
// match: 0x0179F1C0
Asura_Navigation::Sniper2PositionEvalFunctor::~Sniper2PositionEvalFunctor()
{

    DestroyList();

}
// match: 0x0179F220
bool Asura_Navigation::Sniper2PositionEvalFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == SNIPER2_SEARCHFUNCTOR_POSITIONEVALUATION) ? true : PARENT::IsBaseOrDerivativeOf(iSearchFunctorType);
}
// match: 0x0179F2A0
void Asura_Navigation::Sniper2PositionEvalFunctor::SetTestParams(Asura_Navigation::Sniper2_PosEvalParams xParams)
{
    m_xPosEvalParams = xParams;


    DestroyList();

    if (m_xPosEvalParams.m_uActorGuid != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_xPosEvalParams.m_uActorGuid);

        if (pxActor != NULL && pxActor->GetBrain()) {

            Axon_Project_Brain *pxBrain = static_cast<Axon_Project_Brain *>(pxActor->GetBrain());

            if (pxBrain != NULL) {

                pxBrain->DestroyList();
            }
        }
    }



}
// match: 0x0179F440
void Asura_Navigation::Sniper2PositionEvalFunctor::SetScoreFunctor(unsigned int (__cdecl *pfnWaypointScoringFn)(Asura_Navigation::Sniper2_PosEvalParams))
{
    m_pfnWaypointScoringFn = pfnWaypointScoringFn;
}
// match: 0x0179F490
bool Asura_Navigation::Sniper2PositionEvalFunctor::VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData)
{
    m_xPosEvalParams.m_uTestWPID = xData.m_uCurrentWPID;

    unsigned int uScore = m_pfnWaypointScoringFn(m_xPosEvalParams);




    WPInfo *pxWPInfo = new WPInfo;
    pxWPInfo->m_uWPID = xData.m_uCurrentWPID;
    pxWPInfo->m_uScore = uScore;
    s_xWPInfoList.AddToList(pxWPInfo, true);

    if (m_xPosEvalParams.m_uActorGuid != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_xPosEvalParams.m_uActorGuid);

        if (pxActor != NULL && pxActor->GetBrain()) {

            Axon_Project_Brain *pxBrain = static_cast<Axon_Project_Brain *>(pxActor->GetBrain());

            if (pxBrain != NULL) {

                Axon_Project_Brain::WPInfo *pxBrainWPInfo = new Axon_Project_Brain::WPInfo;
                pxBrainWPInfo->m_uWPID = xData.m_uCurrentWPID;
                pxBrainWPInfo->m_uScore = uScore;

                pxBrain->m_xWPInfoList.AddToList(pxBrainWPInfo, true);
            }
        }
    }




    for (int i = 0; i != MAX_STORED_BEST_WAYPOINTS; ++i) {

        if (uScore > m_uBestScores[i]) {

            for (int j = MAX_STORED_BEST_WAYPOINTS - 2; j >= i; --j) {

                m_uBestScores[j + 1] = m_uBestScores[j];
                m_uBestWaypoints[j + 1] = m_uBestWaypoints[j];
            }

            m_uBestScores[i] = uScore;
            m_uBestWaypoints[i] = xData.m_uCurrentWPID;
            break;
        }
    }

    return false;
}

// match: 0x0179F700
void Asura_Navigation::Sniper2PositionEvalFunctor::RenderWpInfo()
{
    unsigned int uBestWp = ASURA_INVALID_WAYPOINT_ID;
    unsigned int uBestScore = 0;

    {
        Asura_List_ConstIt<WPInfo> xIt(&s_xWPInfoList);
        while (!xIt.Done()) {

            const WPInfo *pxWPInfo = xIt.GetCurrent();

            if (pxWPInfo->m_uScore > uBestScore) {

                uBestScore = pxWPInfo->m_uScore;
                uBestWp = pxWPInfo->m_uWPID;
            }

            xIt.Next();
        }
    }

    {
        Asura_List_ConstIt<WPInfo> xIt(&s_xWPInfoList);
        while (!xIt.Done()) {

            const WPInfo *pxWPInfo = xIt.GetCurrent();

            if (pxWPInfo->m_uWPID == uBestWp) { xIt.Next(); continue; }
            Asura_AI_NavVertex *pxWp = Asura_AI_Navigation_System::GetWaypoint(pxWPInfo->m_uWPID);
            if (pxWp == NULL) { xIt.Next(); continue; }
            Asura_Vector_3 xOutputPos(pxWp->GetPosition());
            if (!Asura_Camera::ProjectWorldCoordsToScreenSpace(xOutputPos, true) || xOutputPos.z <= 0.0f) { xIt.Next(); continue; }
            Asura_Font_System::Print(xOutputPos.x, xOutputPos.y, 0.5f, 0xFFFF0000, ASURA_TEXTFORMAT_FORMATSTRING | ASURA_TEXTFORMAT_CENTREJUSTIFIED, "WP - %d : S - %d", pxWPInfo->m_uWPID, pxWPInfo->m_uScore);
            xIt.Next();
        }

        {
            Asura_AI_NavVertex *pxWp = Asura_AI_Navigation_System::GetWaypoint(uBestWp);
            if (pxWp != NULL) {

                Asura_Vector_3 xOutputPos(pxWp->GetPosition());
                if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xOutputPos, true) || xOutputPos.z <= 0.0f) { // BUG: a point behind the camera is drawn

                    Asura_Font_System::Print(xOutputPos.x, xOutputPos.y, 0.5f, 0xFFFFFFFF, ASURA_TEXTFORMAT_FORMATSTRING | ASURA_TEXTFORMAT_CENTREJUSTIFIED, "WP - %d : S - %d", uBestWp, uBestScore);
                }
            }
        }
    }
}
// match: 0x0179FA10
void Asura_Navigation::Sniper2PositionEvalFunctor::DestroyList()
{
    while (s_xWPInfoList.GetNumEntries() > 0) {

        delete s_xWPInfoList.PopHeadObject();
    }
}







// match: 0x0179FA90
Asura_Navigation::Sniper2FindLeastExposureFunctor::Sniper2FindLeastExposureFunctor()
{
    for (int i = 0; i != MAX_STORED_BEST_WAYPOINTS; ++i)
    {
        m_uBestScores[i] = 0;
        m_uBestWaypoints[i] = ASURA_INVALID_WAYPOINT_ID; }


}



// match: 0x0179FC60
Asura_Navigation::Sniper2FindLeastExposureFunctor::Sniper2FindLeastExposureFunctor(const unsigned int uStartWPID, const float fRange, Asura_Navigation::Sniper2_FindPositionParams xParams, unsigned int (__cdecl *pfnWaypointScoringFn)(Asura_Navigation::Sniper2_FindPositionParams))
    : m_pfnWaypointScoringFn(pfnWaypointScoringFn), m_xPosEvalParams(xParams)
{
    SetStartWPID(uStartWPID);
    SetRange(fRange);

    for (int i = 0; i != MAX_STORED_BEST_WAYPOINTS; ++i) {

        m_uBestScores[i] = 0;
        m_uBestWaypoints[i] = ASURA_INVALID_WAYPOINT_ID;
    }


    DestroyList();

    if (m_xPosEvalParams.m_uActorGuid != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_xPosEvalParams.m_uActorGuid);

        if (pxActor != NULL && pxActor->GetBrain()) {

            Axon_Project_Brain *pxBrain = static_cast<Axon_Project_Brain *>(pxActor->GetBrain());

            if (pxBrain != NULL) {

                pxBrain->DestroyList();
            }
        }
    }



}
// match: 0x0179FE80
Asura_Navigation::Sniper2FindLeastExposureFunctor::~Sniper2FindLeastExposureFunctor()
{

    DestroyList();

}
// match: 0x0179FEE0
bool Asura_Navigation::Sniper2FindLeastExposureFunctor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{


    return (iSearchFunctorType == SNIPER2_SEARCHFUNCTOR_FIND_LEAST_EXPOSURE_FROM_TARGET) ? true : PARENT::IsBaseOrDerivativeOf(iSearchFunctorType);
}
// match: 0x0179FF60
void Asura_Navigation::Sniper2FindLeastExposureFunctor::SetTestParams(Asura_Navigation::Sniper2_FindPositionParams xParams)
{
    m_xPosEvalParams = xParams;


    DestroyList();

    if (m_xPosEvalParams.m_uActorGuid != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_xPosEvalParams.m_uActorGuid);

        if (pxActor != NULL && pxActor->GetBrain()) {

            Axon_Project_Brain *pxBrain = static_cast<Axon_Project_Brain *>(pxActor->GetBrain());

            if (pxBrain != NULL) {

                pxBrain->DestroyList();
            }
        }
    }



}
// match: 0x017A00F0
void Asura_Navigation::Sniper2FindLeastExposureFunctor::SetScoreFunctor(unsigned int (__cdecl *pfnWaypointScoringFn)(Asura_Navigation::Sniper2_FindPositionParams))
{
    m_pfnWaypointScoringFn = pfnWaypointScoringFn;
}
// match: 0x017A0140
bool Asura_Navigation::Sniper2FindLeastExposureFunctor::VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData)
{
    m_xPosEvalParams.m_uTestWPID = xData.m_uCurrentWPID;

    unsigned int uScore = m_pfnWaypointScoringFn(m_xPosEvalParams);




    WPInfo *pxWPInfo = new WPInfo;
    pxWPInfo->m_uWPID = xData.m_uCurrentWPID;
    pxWPInfo->m_uScore = uScore;
    s_xFindPositionWPInfoList.AddToList(pxWPInfo, true);

    if (m_xPosEvalParams.m_uActorGuid != ASURA_GUID_UNREGISTERED) {

        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(m_xPosEvalParams.m_uActorGuid);

        if (pxActor != NULL && pxActor->GetBrain()) {

            Axon_Project_Brain *pxBrain = static_cast<Axon_Project_Brain *>(pxActor->GetBrain());

            if (pxBrain != NULL) {

                Axon_Project_Brain::WPInfo *pxBrainWPInfo = new Axon_Project_Brain::WPInfo;
                pxBrainWPInfo->m_uWPID = xData.m_uCurrentWPID;
                pxBrainWPInfo->m_uScore = uScore;

                pxBrain->m_xWPInfoList.AddToList(pxBrainWPInfo, true);
            }
        }
    }




    for (int i = 0; i != MAX_STORED_BEST_WAYPOINTS; ++i) {

        if (uScore > m_uBestScores[i]) {

            for (int j = MAX_STORED_BEST_WAYPOINTS - 2; j >= i; --j) {

                m_uBestScores[j + 1] = m_uBestScores[j];
                m_uBestWaypoints[j + 1] = m_uBestWaypoints[j];
            }

            m_uBestScores[i] = uScore;
            m_uBestWaypoints[i] = xData.m_uCurrentWPID;
            break;
        }
    }

    return false;
}


// match: 0x017A03B0
void Asura_Navigation::Sniper2FindLeastExposureFunctor::RenderWpInfo()
{
    unsigned int uBestWp = ASURA_INVALID_WAYPOINT_ID;
    unsigned int uBestScore = 0;

    {
        Asura_List_ConstIt<WPInfo> xIt(&s_xFindPositionWPInfoList);
        while (!xIt.Done()) {

            const WPInfo *pxWPInfo = xIt.GetCurrent();

            if (pxWPInfo->m_uScore > uBestScore) {

                uBestScore = pxWPInfo->m_uScore;
                uBestWp = pxWPInfo->m_uWPID;
            }

            xIt.Next();
        }
    }

    {
        Asura_List_ConstIt<WPInfo> xIt(&s_xFindPositionWPInfoList);
        while (!xIt.Done()) {

            const WPInfo *pxWPInfo = xIt.GetCurrent();

            if (pxWPInfo->m_uWPID == uBestWp) { xIt.Next(); continue; }
            Asura_AI_NavVertex *pxWp = Asura_AI_Navigation_System::GetWaypoint(pxWPInfo->m_uWPID);
            if (pxWp == NULL) { xIt.Next(); continue; }
            Asura_Vector_3 xOutputPos(pxWp->GetPosition());
            if (!Asura_Camera::ProjectWorldCoordsToScreenSpace(xOutputPos, true) || xOutputPos.z <= 0.0f) { xIt.Next(); continue; }
            Asura_Font_System::Print(xOutputPos.x, xOutputPos.y, 0.5f, 0xFFFF0000, ASURA_TEXTFORMAT_FORMATSTRING | ASURA_TEXTFORMAT_CENTREJUSTIFIED, "WP - %d : S - %d", pxWPInfo->m_uWPID, pxWPInfo->m_uScore);
            xIt.Next();
        }

        {
            Asura_AI_NavVertex *pxWp = Asura_AI_Navigation_System::GetWaypoint(uBestWp);
            if (pxWp != NULL) {

                Asura_Vector_3 xOutputPos(pxWp->GetPosition());
                if (Asura_Camera::ProjectWorldCoordsToScreenSpace(xOutputPos, true) || xOutputPos.z <= 0.0f) { // BUG: a point behind the camera is drawn

                    Asura_Font_System::Print(xOutputPos.x, xOutputPos.y, 0.5f, 0xFFFFFFFF, ASURA_TEXTFORMAT_FORMATSTRING | ASURA_TEXTFORMAT_CENTREJUSTIFIED, "WP - %d : S - %d", uBestWp, uBestScore);
                }
            }
        }
    }
}
// match: 0x017A06C0
void Asura_Navigation::Sniper2FindLeastExposureFunctor::DestroyList()
{
    while (s_xFindPositionWPInfoList.GetNumEntries() > 0) {

        delete s_xFindPositionWPInfoList.PopHeadObject();
    }
}





// match: 0x017A0740
bool Asura_Navigation::Sniper2_BreadthFirst_PositionSelector_Functor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == SNIPER2_SEARCHFUNCTOR_BREADTHFIRSTPOSITION_BASE) ? true : PARENT::IsBaseOrDerivativeOf(iSearchFunctorType);
}
// match: 0x017A07C0
bool Asura_Navigation::Sniper2_BreadthFirst_PositionSelector_Functor::SetSearchStartPosition(const Asura_Vector_3 &xStartPosition)
{
    if (SetStartPosition(xStartPosition)) {

        m_xStartPosition = xStartPosition;
        return true;
    }

    return false;
}






// match: 0x017A0840
Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams::Sniper2_BreadthFirst_WithLOFAtRange_NFParams(const int iType)
    : Asura_Navigation::BreadthFirstNFParams(iType), m_bHasLOF(true)
{
}
// match: 0x017A0970
Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams &Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams::operator=(const Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams &xRHS)
{
    PARENT::operator=(xRHS);

    if (this != &xRHS) {

        m_bHasLOF = xRHS.m_bHasLOF;
    }

    return *this;
}
// match: 0x017A09F0
void Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read<bool>(0u, m_bHasLOF);
}
// match: 0x017A0AD0
void Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_bHasLOF;
}
// match: 0x017A0B50
bool Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return iNavFunctorParamsType == SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFATRANGE || PARENT::IsBaseOrDerivativeOf(iNavFunctorParamsType);
}

















// match: 0x017A0BE0
Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams(const int iType)
    : Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams(iType), m_xDirectionSource(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF), m_xDirectionDestination(Asura_Maths::ZeroVector3, Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
{
}
// match: 0x017A0DA0
Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams &Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams::operator=(const Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams &xRHS)
{
    PARENT::operator=(xRHS);

    if (this != &xRHS) {

        m_xDirectionSource = xRHS.m_xDirectionSource;
        m_xDirectionDestination = xRHS.m_xDirectionDestination;
    }

    return *this;
}
// match: 0x017A0E40
void Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read<Axon_MetaValue>(0u, m_xDirectionSource);
    xReadHelper.Read<Axon_MetaValue>(0u, m_xDirectionDestination);
}
// match: 0x017A0F30
void Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xDirectionSource;
    xStream << m_xDirectionDestination;
}
// match: 0x017A0FD0
bool Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams::IsBaseOrDerivativeOf(const int iNavFunctorParamsType) const
{
    return iNavFunctorParamsType == SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFINDIRECTIONATRANGE || PARENT::IsBaseOrDerivativeOf(iNavFunctorParamsType);
}


















































// match: 0x017A1060
Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor::Sniper2_BreadthFirst_WithLOFAtRange_Functor()
    : m_bHasLOF(true), m_uBestWaypointID(ASURA_INVALID_WAYPOINT_ID), m_fBestScore(0.0f)
{
}
// match: 0x017A1330
Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor::~Sniper2_BreadthFirst_WithLOFAtRange_Functor()
{
}
// match: 0x017A1390
bool Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == SNIPER2_SEARCHFUNCTOR_BREADTHFIRST_WITHLOFATRANGE) ? true : PARENT::IsBaseOrDerivativeOf(iSearchFunctorType);
}
// match: 0x017A1410
void Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams)
{
    PARENT::SetNFParams(xOwnerBehaviour, xParams);

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFATRANGE)) {

        const Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams &xBFNFParams = static_cast<const Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams &>(xParams);

        m_bHasLOF = xBFNFParams.m_bHasLOF;
    }
}
// match: 0x017A14B0
bool Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor::VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData)
{
    if (xData.m_pxCurrentAStarNode != NULL && xData.m_pxCurrentAStarNode->m_fCostToHere > m_fBestScore) {


        const Asura_AI_LOFData *pxLOFData = Asura_AI_Navigation_System::GetLOFData();
        if (pxLOFData != NULL) {

            const bool bHasLOF = !pxLOFData->HasCoverFrom(xData.m_uCurrentWPID, GetStartWPID());
            if (m_bHasLOF == bHasLOF) {

                m_fBestScore = xData.m_pxCurrentAStarNode->m_fCostToHere;
                m_uBestWaypointID = xData.m_uCurrentWPID;
                if (Asura_AI_Navigation_System::GetWaypoint(m_uBestWaypointID) != NULL) {

                    m_xBestPosition = Asura_AI_Navigation_System::GetWaypoint(m_uBestWaypointID)->GetPosition();
                }
            }
        }
    }

    return PARENT::VisitNode(xData);
}
// match: 0x017A1630
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFATRANGE);
}
// match: 0x017A16B0
void Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    PARENT::FillNFParams(xParams);

    if (xParams.IsBaseOrDerivativeOf(SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFATRANGE)) {

        Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams &xBFNFParams = static_cast<Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams &>(xParams);

        xBFNFParams.m_bHasLOF = m_bHasLOF;
    }
}




// match: 0x017A1750
Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor()
    : m_xDirection(Asura_Maths::ZeroVector3)
{
}
// match: 0x017A1840
Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor::~Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor()
{
}
// match: 0x017A18A0
bool Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor::IsBaseOrDerivativeOf(const int iSearchFunctorType) const
{
    return (iSearchFunctorType == SNIPER2_SEARCHFUNCTOR_BREADTHFIRST_WITHLOFINDIRECTIONATRANGE) ? true : PARENT::IsBaseOrDerivativeOf(iSearchFunctorType);
}
// match: 0x017A1920
void Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor::SetNFParams(const Axon_Behaviour &xOwnerBehaviour, const Asura_Navigation::NavigationFunctorParams &xParams)
{
    PARENT::SetNFParams(xOwnerBehaviour, xParams);

    m_xDirection = Asura_Maths::ZeroVector3;
    if (xParams.IsBaseOrDerivativeOf(SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFINDIRECTIONATRANGE)) {

        const Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams &xBFNFParams = static_cast<const Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams &>(xParams);

        Asura_Vector_3 xSource, xDestination;
        Asura_Any_Type xAny;
        if (xBFNFParams.m_xDirectionSource.ResolveToValue(xOwnerBehaviour, xAny, Asura_Any_Type::s_xEmpty) && xAny.CopyTo<Asura_Vector_3>(xSource) && xBFNFParams.m_xDirectionDestination.ResolveToValue(xOwnerBehaviour, xAny, Asura_Any_Type::s_xEmpty) && xAny.CopyTo<Asura_Vector_3>(xDestination)) {

            m_xDirection = xDestination - xSource;
            m_xDirection.Normalise();
        }
    }
}
// match: 0x017A1B20
bool Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor::VisitNode(const Asura_Navigation::NavigationFunctor::RunningSearchData &xData)
{
    float fScore = -1.0f;
    if (xData.m_pxCurrentAStarNode != NULL && Asura_AI_Navigation_System::GetWaypoint(xData.m_uCurrentWPID) != NULL) {

        Asura_Vector_3 xNodeDirection = Asura_AI_Navigation_System::GetWaypoint(xData.m_uCurrentWPID)->GetPosition() - m_xStartPosition;
        xNodeDirection.Normalise();

        const float fWeight = xNodeDirection * m_xDirection;
        fScore = xData.m_pxCurrentAStarNode->m_fCostToHere * fWeight;
    }

    if (xData.m_pxCurrentAStarNode != NULL && fScore > m_fBestScore) {


        const Asura_AI_LOFData *pxLOFData = Asura_AI_Navigation_System::GetLOFData();
        if (pxLOFData != NULL) {

            const bool bHasLOF = !pxLOFData->HasCoverFrom(xData.m_uCurrentWPID, GetStartWPID());
            if (m_bHasLOF == bHasLOF) {

                m_fBestScore = xData.m_pxCurrentAStarNode->m_fCostToHere; // BUG: stores the cost, not the fScore it compared
                m_uBestWaypointID = xData.m_uCurrentWPID;
                if (Asura_AI_Navigation_System::GetWaypoint(m_uBestWaypointID) != NULL) {

                    m_xBestPosition = Asura_AI_Navigation_System::GetWaypoint(m_uBestWaypointID)->GetPosition();
                }
            }
        }
    }

    return PARENT::VisitNode(xData);
}
// match: 0x017A1D30
Asura_Navigation::NavigationFunctorParams *Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor::CreateNFParams()
{
    return Asura_AI_Navigation_System::GetInstance()->CreateNavigationFunctorParams(SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFINDIRECTIONATRANGE);
}
// match: 0x017A1DB0
void Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor::FillNFParams(Asura_Navigation::NavigationFunctorParams &xParams)
{
    PARENT::FillNFParams(xParams);

    xParams.IsBaseOrDerivativeOf(SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFINDIRECTIONATRANGE);






}
