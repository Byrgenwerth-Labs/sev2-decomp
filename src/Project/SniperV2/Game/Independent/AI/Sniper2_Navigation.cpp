#include "AI/Sniper2_Navigation.h"
#include "AI/Sniper2_Nav_Types.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Camera/Asura_Camera.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_System.h"
#include "Debugging/Asura_DebugLineRender.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Blackboard/Asura_Blackboard_System.h"

























// data: 0x01E6A5EC
Sniper2_AttractorWaypointData Sniper2_Navigation_System::s_xAttractorWaypointData;


// match: 0x017A2C40
Asura_AI_Navigation_System *Asura_AI_Navigation_System::Project_CreateSystem() { return new Sniper2_Navigation_System; }








// match: 0x017A2CE0
Sniper2_AttractorWaypointData::Sniper2_AttractorWaypointData()
    : m_xAttractorWaypointList(6u, false)
{
}
// match: 0x017A2E20
void Sniper2_AttractorWaypointData::DestroyLookupData()
{
    Asura_Hashed_List_Deleter_It<WaypointAndNodes> xListIter(&m_xAttractorWaypointList);
    while (!xListIter.Done())
    {
        WaypointAndNodes *pxToDelete = xListIter.GetCurrent();
        xListIter.DeleteCurrent();
        delete pxToDelete;
    }
}
// match: 0x017A2F00
Asura_Blueprint *Sniper2_AttractorWaypointData::GetBlueprintFromWPIndex(const unsigned short usWPIndex)
{
    const WaypointAndNodes *pxWPnNode = m_xAttractorWaypointList.FindEntity(usWPIndex, true);
    if (pxWPnNode != NULL && pxWPnNode->m_uBlueprintHashID != 0u)
    {
        return Asura_Blueprint_System::GetBlueprintByHashID(0xC06926BDu, pxWPnNode->m_uBlueprintHashID);
    }
    else
    {
        return NULL;
    }
}
// match: 0x017A2FA0
void Sniper2_AttractorWaypointData::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion = 0u;
    xStream >> uVersion;
    if (uVersion == 0u)
    {
        int iNumEntries = 0;
        xStream >> iNumEntries;
        for (int i = 0; i < iNumEntries; ++i)
        {



            WaypointAndNodes *pxWPnNode = new WaypointAndNodes;
            xStream >> pxWPnNode->m_usWPID;
            xStream >> pxWPnNode->m_uBlueprintHashID;
            m_xAttractorWaypointList.AddToList(pxWPnNode, true);
        }
    }
    else
    {
        ASURA_ASSERT(false, "ReadFromChunkStream() - unhandled chunk version.");
    }
}






































































// match: 0x017A3170
Sniper2_Navigation_System::Sniper2_Navigation_System()
{
}
// match: 0x017A3240
Sniper2_Navigation_System::~Sniper2_Navigation_System()
{
}





































// match: 0x017A32A0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Asura_Navigation::NavigationFunctorParams *Sniper2_Navigation_System::CreateNavigationFunctorParams(const int iType)
{
    switch (iType)
    {

    case Asura_Navigation::SNIPER2_NAVFUNCTORPARAMS_FROMTOWITHTHREATLOF:
        return new Asura_Navigation::Sniper2FromToWithThreatLOFNFParams;



    case Asura_Navigation::SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFATRANGE:
        return new Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_NFParams(Asura_Navigation::SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFATRANGE);



    case Asura_Navigation::SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFINDIRECTIONATRANGE:
        return new Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_NFParams(Asura_Navigation::SNIPER2_NAVFUNCTORPARAMS_BREADTHFIRST_WITHLOFINDIRECTIONATRANGE);
    default:
        return PARENT::CreateNavigationFunctorParams(iType);
    }
}




// match: 0x017A3470
unsigned int Sniper2_Navigation_System::DetermineLargestNavigationFunctorSize()
{
    unsigned int uLargestNavigationFunctorSize = PARENT::DetermineLargestNavigationFunctorSize();
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor))
    {
        uLargestNavigationFunctorSize = sizeof(Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor);
    }
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::Sniper2PositionEvalFunctor))
    {
        uLargestNavigationFunctorSize = sizeof(Asura_Navigation::Sniper2PositionEvalFunctor);
    }
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::Sniper2FindLeastExposureFunctor))
    {
        uLargestNavigationFunctorSize = sizeof(Asura_Navigation::Sniper2FindLeastExposureFunctor);
    }
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor))
    {
        uLargestNavigationFunctorSize = sizeof(Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor);
    }
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor))
    {
        uLargestNavigationFunctorSize = sizeof(Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor);
    }
    if (uLargestNavigationFunctorSize < sizeof(Asura_Navigation::Sniper2_BreadthFirst_PositionSelector_Functor))
    {
        uLargestNavigationFunctorSize = sizeof(Asura_Navigation::Sniper2_BreadthFirst_PositionSelector_Functor);
    }
    return uLargestNavigationFunctorSize;
}
#include "Core/Asura_MemoryManagement_DebugOff.h"

// match: 0x017A3530
Asura_Navigation::NavigationFunctor *Sniper2_Navigation_System::CreateNavigationFunctorHere(const int iType, void *pMemory) {
    switch (iType)
    {
    case Asura_Navigation::SNIPER2_SEARCHFUNCTOR_POSITIONEVALUATION:
        return new (pMemory) Asura_Navigation::Sniper2PositionEvalFunctor;
    case Asura_Navigation::SNIPER2_SEARCHFUNCTOR_FROMTO_WITH_THREAT_LOFDATAPATHFIND:
        return new (pMemory) Asura_Navigation::Sniper2FromToWithThreatLOFDataPathFindFunctor;
    case Asura_Navigation::SNIPER2_SEARCHFUNCTOR_FIND_LEAST_EXPOSURE_FROM_TARGET:
        return new (pMemory) Asura_Navigation::Sniper2FindLeastExposureFunctor;
    case Asura_Navigation::SNIPER2_SEARCHFUNCTOR_BREADTHFIRST_WITHLOFATRANGE:
        return new (pMemory) Asura_Navigation::Sniper2_BreadthFirst_WithLOFAtRange_Functor;
    case Asura_Navigation::SNIPER2_SEARCHFUNCTOR_BREADTHFIRST_WITHLOFINDIRECTIONATRANGE:
        return new (pMemory) Asura_Navigation::Sniper2_BreadthFirst_WithLOFInDirectionAtRange_Functor;
    case Asura_Navigation::SNIPER2_SEARCHFUNCTOR_BREADTHFIRSTPOSITION_BASE:
        return new (pMemory) Asura_Navigation::Sniper2_BreadthFirst_PositionSelector_Functor;
    default:
        return PARENT::CreateNavigationFunctorHere(iType, pMemory);
    }
}
#include "Core/Asura_MemoryManagement_DebugOn.h"
// match: 0x017A37F0
void Sniper2_Navigation_System::ThisRenderWaypoints(const unsigned int uColour, const unsigned int uNumSegments, const unsigned int uNumSlices)
{
    Asura_DebugLineRender_OneShotLineSet xLineSet(1024u);
    unsigned short usNumWaypoints = static_cast<unsigned short>(Asura_AI_Navigation_System::GetNumberOfWaypoints());
    for (unsigned short us = 0; us < usNumWaypoints; ++us)
    {
        const Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(us);
        if ((pxWaypoint->m_xPosition - Asura_Camera::GetCameraData(0u).m_xPosition).MagnitudeSquared() > Axon_System::GetRenderNavRangeSQ())
        {
            continue;
        }
        Asura_DebugLineRender::AddSphere(pxWaypoint->m_xPosition, pxWaypoint->GetRadius(), uColour, uNumSegments, uNumSlices);
    }
    xLineSet.Render();
}
// match: 0x017A3AD0
unsigned int Sniper2_Navigation_System::GetProximityScore(const Sniper2_ServerEntity_Actor *pxActor, const unsigned int uWaypointId, const float fEvaluationRange, const float fScoreModifer)
{
    float fScore = 0.0f;
    if (pxActor != NULL)
    {
        Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(uWaypointId);
        const Asura_Vector_3 &xOurPos = pxActor->GetPosition();
        if (pxWaypoint == NULL)
        {
            return 0u;
        }
        float fDistanceToWP = (pxWaypoint->m_xPosition - xOurPos).Magnitude();
        fScore = fDistanceToWP / fEvaluationRange;
        fScore = (fEvaluationRange - fScore) * 0.5f * fScoreModifer;
        if (fScore < 0.0f)
        {
            fScore = 0.0f;
        }
    }
    return static_cast<unsigned int>(fScore);
}



// match: 0x017A3CF0
unsigned int Sniper2_Navigation_System::GetWaypointLOFToThreatScore(const Sniper2_ServerEntity_Actor *pxActor, const unsigned int uWaypointID, const unsigned int uScoreIfInLOF)
{
    if (pxActor != NULL)
    {
        if (pxActor->IsEntityActive())
        {
            Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(uWaypointID);
            if (pxWaypoint == NULL)
            {
                return 0u;
            }
            Asura_Vector_3 xWaypointToThreatDirection = pxActor->GetPosition() - pxWaypoint->m_xPosition;
            float fWaypointToThreatDistance = xWaypointToThreatDirection.MagnitudeSquared();
            float fMinDistanceToCover = Asura_AI_Navigation_System::GetLOFData()->GetMinLOFValue(uWaypointID, xWaypointToThreatDirection);
            if (fMinDistanceToCover * fMinDistanceToCover > fWaypointToThreatDistance)
            {
                return uScoreIfInLOF;
            }
        }
    }
    return 0u;
}










// match: 0x017A3E70
unsigned int Sniper2_Navigation_System::GetWaypointIsNotBeyondActorScore(const Sniper2_ServerEntity_Actor *pxActor1, const Sniper2_ServerEntity_Actor *pxActor2, const unsigned int uWaypointID, const unsigned int uScore)
{
    if (pxActor1 != NULL && pxActor2 != NULL)
    {
        if (pxActor2->IsEntityActive() && pxActor1->IsEntityActive())
        {
            Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(uWaypointID);
            if (pxWaypoint == NULL)
            {
                return 0u;
            }
            Asura_Vector_3 xDirFromThreat = pxActor1->GetPosition() - pxActor2->GetPosition();
            float fDistanceToTarget = xDirFromThreat.Normalise();
            Asura_Vector_3 xDirThreatToWP = pxWaypoint->m_xPosition - pxActor2->GetPosition();
            float fHeight = (xDirThreatToWP.y > 0.0f) ? xDirThreatToWP.y : -xDirThreatToWP.y;
            if (fHeight > 3.0f)
            {
                return 0u;
            }
            float fDistanceToWP = xDirThreatToWP.Normalise();
            float fDot = xDirFromThreat * xDirThreatToWP;
            if (fDot >= 0.707f)
            {
                if (fDistanceToTarget > fDistanceToWP - 2.0f)
                {
                    return 0u;
                }
            }
            else
            {
                return 0u;
            }
            return uScore;
        }
    }
    return 0u;
}












// match: 0x017A4150
unsigned int Sniper2_Navigation_System::GetPreferredFightingRangeScore(const Sniper2_ServerEntity_Actor *pxActor, const unsigned int uWaypointID, const float fMinRange, float fMaxRange, const unsigned int uScore)
{
    if (pxActor != NULL)
    {
        if (pxActor->IsEntityActive())
        {
            Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(uWaypointID);
            if (pxWaypoint == NULL)
            {
                return 0u;
            }
            Asura_Vector_3 xDirThreatToWP = pxActor->GetPosition() - pxWaypoint->m_xPosition;
            float fHeight = (xDirThreatToWP.y > 0.0f) ? xDirThreatToWP.y : -xDirThreatToWP.y;
            if (fHeight > 3.0f)
            {
                return 0u;
            }
            float fDistToThreatSq = xDirThreatToWP.MagnitudeSquared();
            const float fMinRangeSq = fMinRange * fMinRange;
            const float fMaxRangeSq = fMaxRange * fMaxRange;
            if (fDistToThreatSq >= fMinRangeSq && fDistToThreatSq <= fMaxRangeSq)
            {
                return uScore;
            }
        }
    }
    return 0u;
}







// match: 0x017A4340
unsigned int Sniper2_Navigation_System::GetWaypointLOFToPositionScore(const Asura_Vector_3 &xPosition, const unsigned int uWaypointID, const unsigned int uScoreIfInLOF)
{
    Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(uWaypointID);
    if (pxWaypoint == NULL)
    {
        return 0u;
    }
    Asura_Vector_3 xWaypointToThreatDirection = xPosition - pxWaypoint->m_xPosition;
    float fWaypointToThreatDistance = xWaypointToThreatDirection.MagnitudeSquared();
    float fMinDistanceToCover = Asura_AI_Navigation_System::GetLOFData()->GetMinLOFValue(uWaypointID, xWaypointToThreatDirection);
    if (fMinDistanceToCover * fMinDistanceToCover > fWaypointToThreatDistance)
    {
        return uScoreIfInLOF;
    }
    return 0u;
}







// match: 0x017A4450
unsigned int Sniper2_Navigation_System::GetExposureScore(const unsigned int uWaypointID, const float fThreshold, const unsigned int uScore)
{
    float fMaxRange = 50.0f;
    float fMaxResult = fMaxRange * 8.0f;
    float fTotalRanges = 0.0f;
    for (unsigned int uSector = 0; uSector != 8u; ++uSector)
    {
        float fValue = Asura_AI_Navigation_System::GetLOFData()->GetMaxLOFValue(uWaypointID, uSector);
        if (fValue > fMaxRange)
        {
            fValue = fMaxRange;
        }
        fTotalRanges += fValue;
    }
    float fExposure = (100.0f / fMaxResult) * fTotalRanges;
    if (fExposure >= fThreshold)
    {
        return uScore + static_cast<unsigned int>(fExposure);
    }
    return 0u;
}









// match: 0x017A45B0
unsigned int Sniper2_Navigation_System::GetPreferredRangeScore(const Asura_Vector_3 &xPosition, const unsigned int uWaypointID, const float fMinRange, float fMaxRange, const unsigned int uScore)
{
    Asura_AI_NavVertex *pxWaypoint = Asura_AI_Navigation_System::GetWaypoint(uWaypointID);
    if (pxWaypoint == NULL)
    {
        return 0u;
    }
    Asura_Vector_3 xWaypointPosition(pxWaypoint->m_xPosition);
    xWaypointPosition.y = xPosition.y;
    Asura_Vector_3 xDirThreatToWP = xPosition - pxWaypoint->m_xPosition;
    float fDistToThreatSq = xDirThreatToWP.MagnitudeSquared();
    const float fMinRangeSq = fMinRange * fMinRange;
    const float fMaxRangeSq = fMaxRange * fMaxRange;
    if (fDistToThreatSq >= fMinRangeSq && fDistToThreatSq <= fMaxRangeSq)
    {
        return uScore;
    }
    return 0u;
}








// match: 0x017A4700
unsigned int Sniper2_Navigation_System::GetProvidesCoverFromScore(const unsigned int uTargetWPID, const unsigned int uWaypointID, const unsigned int uScore)
{
    const Asura_AI_LOFData *pxLOFData = Asura_AI_Navigation_System::GetLOFData();
    if (pxLOFData != NULL && pxLOFData->HasCoverFrom(uWaypointID, uTargetWPID))
    {
        return uScore;
    }
    return 0u;
}
