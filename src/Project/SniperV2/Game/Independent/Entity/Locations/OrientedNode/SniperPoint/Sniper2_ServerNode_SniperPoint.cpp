#include "Entity/Locations/OrientedNode/SniperPoint/Sniper2_ServerNode_SniperPoint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_Enum_Wrapper.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_LOS.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Network/Asura_Guid.h"
// data: 0x01A3635C
static float dbg_fOverLoadTimeout = 3.0f;
// data: 0x01A36360
static float dbg_fTestRange = 15.0f;
// data: 0x01A36364
static float dbg_fStandHeightMod = 1.6f;
// data: 0x01A36368
static float dbg_fCrouchHeightMod = 1.3f;
// data: 0x01A3636C
static float dbg_fProneHeightMod = 0.5f;
// data: 0x01A36370
static float dbg_fMaxDistanceToTarget = 200.0f;









// data: 0x01E65E40
Asura_Hashed_List<Sniper2_ServerNode_SniperPoint> Sniper2_ServerNode_SniperPoint::s_xList(2, false);













// match: 0x0161BC20
// Sniper2_ServerNode_SniperPoint::Sniper2_ServerNode_SniperPoint
Sniper2_ServerNode_SniperPoint::Sniper2_ServerNode_SniperPoint(unsigned int uGuid)
    : Asura_ServerNode_OrientedNode(SNIPER2_ENTITYCLASS_SNIPERPOINT, uGuid), m_uNumberOfKillsAtThisPoint(0), m_uNumberOfBotDeathsAtThisPoint(0), m_fBaseScore(20.0f), m_fExposure(0.0f), m_fDesirablity(0.0f), m_fEffectRadius(0.0f), m_uWaypointID(65535u), m_bUserDisabledSectors(false)
{
    Sniper2_ServerNode_SniperPoint::s_xList.AddToList(this, true);

    for (int i = 0; i != 8; ++i)
    {
        m_bDisableSector[i] = false;
    }

    for (int i = 0; i != 3; ++i)
    {
        m_bDisablePosture[i] = false;
    }

    for (int i = 0; i != 10; ++i)
    {
        m_uLinkedPointsGuid[i] = ASURA_GUID_UNREGISTERED;
    }
}
// match: 0x0161BEB0
Sniper2_ServerNode_SniperPoint::~Sniper2_ServerNode_SniperPoint()
{
    Sniper2_ServerNode_SniperPoint::s_xList.RemoveFromList(this);
}
// match: 0x0161BF20
void Sniper2_ServerNode_SniperPoint::CreateFromChunkStream(unsigned int uGUID, Asura_Chunk_Stream &xStream)
{
    Sniper2_ServerNode_SniperPoint *pxNode = new Sniper2_ServerNode_SniperPoint(uGUID);
    if (pxNode != NULL)
    {
        pxNode->ReadFromChunkStream(xStream);
    }
}
// match: 0x0161C000
void Sniper2_ServerNode_SniperPoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{

    xStream << uCURRENT_CHUNK_VERSION;


    Asura_ServerNode_OrientedNode::WriteToChunkStream(xStream);

    xStream << m_fExposure;
    xStream << m_fBaseScore;

    for (int iPosture = 0; iPosture != NUMBER_OF_FOV_POSTURES; ++iPosture)
    {
        for (int iSector = 0; iSector != MAX_SNIPER_FOV_SECTORS; ++iSector)
        {
            xStream << m_xSectors[iPosture][iSector].iSectorNo;
            xStream << m_xSectors[iPosture][iSector].xFOVDir1;
            xStream << m_xSectors[iPosture][iSector].xFOVDir2;
            xStream << m_xSectors[iPosture][iSector].bActive;
        }
    }

    xStream << m_bUserDisabledSectors;

    for (int i = 0; i != MAX_SNIPER_FOV_SECTORS; ++i)
    {
        xStream << m_bDisableSector[i];
    }

    int iMaxNoOfPoints = 10;
    xStream << iMaxNoOfPoints;

    for (int i = 0; i != iMaxNoOfPoints; ++i)
    {
        xStream << m_uLinkedPointsGuid[i];
    }

    for (int i = 0; i != NUMBER_OF_FOV_POSTURES; ++i)
    {
        xStream << m_bDisablePosture[i];
    }
}
// match: 0x0161C260
void Sniper2_ServerNode_SniperPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{

    unsigned int uVersion = 11u;
    xStream >> uVersion;


    Asura_ServerNode_OrientedNode::ReadFromChunkStream(xStream);

    if (uVersion >= 3u)
    {
        xStream >> m_fExposure;
    }

    if (uVersion >= 8u)
    {
        xStream >> m_fBaseScore;
    }


    if (uVersion < 9u)
    {
        m_fBaseScore = 20.0f;
    }


    if (uVersion < 4u)
    {
        CalculateFOVSectors(SNIPER_FOV_STAND, GetPosition());
        CalculateFOVSectors(SNIPER_FOV_CROUCH, GetPosition());
        CalculateFOVSectors(SNIPER_FOV_PRONE, GetPosition());
    }

    if (uVersion == 4u)
    {
        for (int i = 0; i != MAX_SNIPER_FOV_SECTORS; ++i)
        {
            xStream >> m_xSectors[SNIPER_FOV_STAND][i].iSectorNo;
            xStream >> m_xSectors[SNIPER_FOV_STAND][i].xFOVDir1;
            xStream >> m_xSectors[SNIPER_FOV_STAND][i].xFOVDir2;
            xStream >> m_xSectors[SNIPER_FOV_STAND][i].bActive;
        }

        CalculateFOVSectors(SNIPER_FOV_STAND, GetPosition());
        CalculateFOVSectors(SNIPER_FOV_CROUCH, GetPosition());
        CalculateFOVSectors(SNIPER_FOV_PRONE, GetPosition());
    }


    if (uVersion >= 5u)
    {
        for (int iPosture = 0; iPosture != NUMBER_OF_FOV_POSTURES; ++iPosture)
        {
            for (int iSector = 0; iSector != MAX_SNIPER_FOV_SECTORS; ++iSector)
            {
                xStream >> m_xSectors[iPosture][iSector].iSectorNo;
                xStream >> m_xSectors[iPosture][iSector].xFOVDir1;
                xStream >> m_xSectors[iPosture][iSector].xFOVDir2;
                xStream >> m_xSectors[iPosture][iSector].bActive;
            }
        }
    }

    if (uVersion >= 6u)
    {
        xStream >> m_bUserDisabledSectors;

        for (int i = 0; i != MAX_SNIPER_FOV_SECTORS; ++i)
        {
            xStream >> m_bDisableSector[i];
        }
    }

    if (uVersion >= 7u)
    {
        int iMaxNoOfPoints = 10;
        xStream >> iMaxNoOfPoints;

        unsigned int uCount = 0u;
        for (int i = 0; i != iMaxNoOfPoints; ++i)
        {
            unsigned int uGuid = ASURA_GUID_UNREGISTERED;
            xStream >> uGuid;

            if (uGuid != ASURA_GUID_UNREGISTERED)
            {
                m_uLinkedPointsGuid[uCount] = uGuid;
                uCount = uCount + 1;
            }
        }
    }

    if (uVersion >= 10u)
    {
        for (int i = 0; i != NUMBER_OF_FOV_POSTURES; ++i)
        {
            xStream >> m_bDisablePosture[i];
        }
    }

    CalculateFOVSectors(SNIPER_FOV_STAND, GetPosition());
    CalculateFOVSectors(SNIPER_FOV_CROUCH, GetPosition());
    CalculateFOVSectors(SNIPER_FOV_PRONE, GetPosition());
}
// match: 0x0161C730
bool Sniper2_ServerNode_SniperPoint::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (uProperty == 0x333ABD65)
    {
        SNIPER_FOV_SECTOR_POSTURE eLowestPostureInStartSector = GetLowestPostureInStartSector();

        Asura_Enum_Wrapper xEnumWrapper;
        if (eLowestPostureInStartSector == NUMBER_OF_FOV_POSTURES)
        {
            xEnumWrapper.m_iValue = SNIPER2_STAND;
        }
        else
        {
            xEnumWrapper.m_iValue = Sniper2_ServerNode_SniperPoint::GetActorStanceEnumFromSniperPointPosture(eLowestPostureInStartSector);
        }

        xEnumWrapper.m_uTypeHashID = 0x3E341F83;
        xValue = xEnumWrapper;

        return true;
    }
    else
    {
        return Asura_ServerNode_OrientedNode::GetProperty(uProperty, xValue, xAdditionalData);
    }
}

// match: 0x0161C840
void Sniper2_ServerNode_SniperPoint::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{


    xEnumerator.Enumerate(0x333ABD65, Asura_Enum_Wrapper(0, 0x3E341F83), 3u, 1u, "Sniper Point Start Stance", "The lowest available stance to enter at initial Sniper Point orientation");

    Asura_ServerNode_OrientedNode::EnumerateProperties(xEnumerator);
}

// match: 0x0161C950
SNIPER_FOV_SECTOR_POSTURE Sniper2_ServerNode_SniperPoint::GetLowestPostureInStartSector() const
{
    Asura_Matrix_3x3 xSniperPointOriMat;
    GetOrientation(xSniperPointOriMat);
    Asura_Vector_3 xSniperPointStartOriVec = xSniperPointOriMat.GetColumn2();
    SNIPER_FOV_SECTOR_POSTURE eLowestPostureInStartSector;
    eLowestPostureInStartSector = NUMBER_OF_FOV_POSTURES;

    for (int iPosture = 2; iPosture >= 0; iPosture--)
    {
        SNIPER_FOV_SECTOR_POSTURE ePostureToCheck = static_cast<SNIPER_FOV_SECTOR_POSTURE>(iPosture);
        SNIPER_FOV_SECTOR eFoundFOVSector;
        if (HasPostureForSectorWithThisDirection(ePostureToCheck, xSniperPointStartOriVec, eFoundFOVSector))
        {
            eLowestPostureInStartSector = ePostureToCheck;
            break;
        }
    }

    return eLowestPostureInStartSector;
}
// match: 0x0161CB60
Sniper2_ActorStance Sniper2_ServerNode_SniperPoint::GetActorStanceEnumFromSniperPointPosture(SNIPER_FOV_SECTOR_POSTURE ePosture)
{
    switch (ePosture)
    {
    case SNIPER_FOV_STAND:
    {
        return SNIPER2_STAND;
    }
    case SNIPER_FOV_CROUCH:
    {
        return SNIPER2_CROUCH;
    }
    case SNIPER_FOV_PRONE:
    {
        return SNIPER2_PRONE;
    }
    default:
    {
        ASURA_ASSERT(false, "Sniper2_ServerNode_SniperPoint::GetActorStanceEnumFromSniperPointPosture - Trying to convert from Invalid Sniper Point Posture");
        return SNIPER2_STAND;
    }
    }
}
// match: 0x0161CC50
SNIPER_FOV_SECTOR_POSTURE Sniper2_ServerNode_SniperPoint::GetSniperPointPostureFromActorStanceEnum(Sniper2_ActorStance eStance)
{
    switch (eStance)
    {
    case SNIPER2_STAND:
    {
        return SNIPER_FOV_STAND;
    }
    case SNIPER2_CROUCH:
    {
        return SNIPER_FOV_CROUCH;
    }
    case SNIPER2_PRONE:
    {
        return SNIPER_FOV_PRONE;
    }
    default:
    {
        ASURA_ASSERT(false, "Sniper2_ServerNode_SniperPoint::GetSniperPointPostureFromActorStanceEnum - Trying to convert from Invalid Actor Stance");
        return SNIPER_FOV_STAND;
    }
    }
}
// match: 0x0161CD40
float Sniper2_ServerNode_SniperPoint::GetHeightModForPosture(SNIPER_FOV_SECTOR_POSTURE ePosture) const
{
    switch (ePosture)
    {
    case SNIPER_FOV_STAND:
    {
        return dbg_fStandHeightMod;
    }
    case SNIPER_FOV_CROUCH:
    {
        return dbg_fCrouchHeightMod;
    }
    case SNIPER_FOV_PRONE:
    {
        return dbg_fProneHeightMod;
    }
    default:
    {
        return dbg_fStandHeightMod;
    }
    }
}
// match: 0x0161CDD0
bool Sniper2_ServerNode_SniperPoint::CanUsePostureInSector(SNIPER_FOV_SECTOR_POSTURE ePosture, const int iSectorNo) const
{
    return m_xSectors[ePosture][iSectorNo].bActive;
}
// match: 0x0161CE30
bool Sniper2_ServerNode_SniperPoint::HasActiveSectorsForPosture(SNIPER_FOV_SECTOR_POSTURE ePosture) const
{
    for (unsigned int u = 0; u < MAX_SNIPER_FOV_SECTORS; ++u)
    {
        if (m_xSectors[ePosture][u].bActive)
        {
            return true;
        }
    }

    return false;
}
// match: 0x0161CEC0
bool Sniper2_ServerNode_SniperPoint::GetRandomDirectionInSector(SNIPER_FOV_SECTOR_POSTURE ePosture, const int iSectorNo, Asura_Vector_3 &xDirection)
{
    if (iSectorNo >= 0 && iSectorNo < MAX_SNIPER_FOV_SECTORS)
    {
        if (m_xSectors[ePosture][iSectorNo].bActive)
        {

            float fMinX = m_xSectors[ePosture][iSectorNo].xFOVDir1.x;
            float fMaxX = m_xSectors[ePosture][iSectorNo].xFOVDir2.x;

            float fMinZ = m_xSectors[ePosture][iSectorNo].xFOVDir1.z;
            float fMaxZ = m_xSectors[ePosture][iSectorNo].xFOVDir2.z;

            if (m_xSectors[ePosture][iSectorNo].xFOVDir1.x > m_xSectors[ePosture][iSectorNo].xFOVDir2.x)
            {
                fMaxX = m_xSectors[ePosture][iSectorNo].xFOVDir1.x;
                fMinX = m_xSectors[ePosture][iSectorNo].xFOVDir2.x;
            }

            if (m_xSectors[ePosture][iSectorNo].xFOVDir1.z > m_xSectors[ePosture][iSectorNo].xFOVDir2.z)
            {
                fMaxZ = m_xSectors[ePosture][iSectorNo].xFOVDir1.z;
                fMinZ = m_xSectors[ePosture][iSectorNo].xFOVDir2.z;
            }

            xDirection.x = Asura_Random::GetFloat(fMinX, fMaxX);
            xDirection.y = 0.0f;
            xDirection.z = Asura_Random::GetFloat(fMinZ, fMaxZ);

            xDirection.Normalise();

            return true;
        }
    }

    return false;
}
// match: 0x0161D160
SNIPER_FOV_SECTOR Sniper2_ServerNode_SniperPoint::GetRandomActiveSector(SNIPER_FOV_SECTOR_POSTURE ePosture, const Asura_Vector_3 &xDirection) const
{
    SNIPER_FOV_SECTOR aeActiveSectors[8];
    int uNumOfActiveSectors;
    uNumOfActiveSectors = 0;
    SNIPER_FOV_SECTOR eFacingSector;
    aeActiveSectors[0] = MAX_SNIPER_FOV_SECTORS;
    eFacingSector = MAX_SNIPER_FOV_SECTORS;


    for (unsigned int uSector = 0; uSector < MAX_SNIPER_FOV_SECTORS; ++uSector)
    {
        if (eFacingSector == MAX_SNIPER_FOV_SECTORS)
        {
            float fSectorAngle = m_xSectors[ePosture][uSector].xFOVDir1 * m_xSectors[ePosture][uSector].xFOVDir2;
            float fAngleToDirection = m_xSectors[ePosture][uSector].xFOVDir1 * xDirection;

            if (fAngleToDirection > fSectorAngle)
            {

                if (m_xSectors[ePosture][uSector].bActive)
                {
                    eFacingSector = static_cast<SNIPER_FOV_SECTOR>(uSector);
                }
            }
        }

        if (m_xSectors[ePosture][uSector].bActive)
        {
            aeActiveSectors[uNumOfActiveSectors++] = static_cast<SNIPER_FOV_SECTOR>(uSector);
        }
    }


    if (uNumOfActiveSectors > 1)
    {
        const int iRandIndex = Asura_Random::GetInt(0, uNumOfActiveSectors - 1);
        const int iRandomSector = aeActiveSectors[iRandIndex];
        const int iFacingSector = eFacingSector;

        const int iSectorDiff = Asura_Maths::Abs(iFacingSector - iRandomSector);

        if (iSectorDiff > 2)
        {
            return eFacingSector;
        }
        else
        {
            return static_cast<SNIPER_FOV_SECTOR>(iRandomSector);
        }
    }


    return aeActiveSectors[0];
}
// match: 0x0161D3F0
bool Sniper2_ServerNode_SniperPoint::HasPostureForSectorWithThisDirection(SNIPER_FOV_SECTOR_POSTURE ePosture, const Asura_Vector_3 &xDirection, SNIPER_FOV_SECTOR &eSector) const
{
    Asura_Vector_3 xDirectionZeroYComponent(xDirection);
    xDirectionZeroYComponent.SetY(0.0f);
    xDirectionZeroYComponent.Normalise();


    for (unsigned int uSector = 0; uSector < MAX_SNIPER_FOV_SECTORS; ++uSector)
    {
        if (m_xSectors[ePosture][uSector].bActive)
        {
            float fSectorAngle = m_xSectors[ePosture][uSector].xFOVDir1 * m_xSectors[ePosture][uSector].xFOVDir2;
            float fAngleToDirection = m_xSectors[ePosture][uSector].xFOVDir1 * xDirectionZeroYComponent;

            if (fAngleToDirection > fSectorAngle)
            {
                eSector = static_cast<SNIPER_FOV_SECTOR>(uSector);
                return true;
            }
        }
    }

    return false;
}
// match: 0x0161D590
SNIPER_FOV_SECTOR Sniper2_ServerNode_SniperPoint::IsTargetPositionWithinActiveSector(SNIPER_FOV_SECTOR_POSTURE ePosture, const Asura_Vector_3 &xTargetPosition) const
{
    Asura_Vector_3 xSniperPointToTargetVec = xTargetPosition - GetPosition();
    xSniperPointToTargetVec.SetY(0.0f);
    xSniperPointToTargetVec.Normalise();


    for (unsigned int uSector = 0; uSector < MAX_SNIPER_FOV_SECTORS; ++uSector)
    {
        if (m_xSectors[ePosture][uSector].bActive)
        {
            const float fSectorAngle = m_xSectors[ePosture][uSector].xFOVDir1 * m_xSectors[ePosture][uSector].xFOVDir2;
            const float fAngleToTarget = m_xSectors[ePosture][uSector].xFOVDir1 * xSniperPointToTargetVec;

            if (fAngleToTarget > fSectorAngle)
            {
                return static_cast<SNIPER_FOV_SECTOR>(uSector);
            }
        }
    }

    return MAX_SNIPER_FOV_SECTORS;
}



// match: 0x0161D740
bool Sniper2_ServerNode_SniperPoint::IsTargetVisibleFromThisSniperPoint(const unsigned int uTargetGuid, const unsigned int uOccupierGuid, SNIPER_FOV_SECTOR &eSector, SNIPER_FOV_SECTOR_POSTURE &ePosture) const
{
    const Sniper2_ServerEntity_Actor *pxTargetActor = Sniper2_ServerEntity_Actor::FindEntity(uTargetGuid);

    if (pxTargetActor == NULL)
    {
        return false;
    }

    eSector = MAX_SNIPER_FOV_SECTORS;
    ePosture = NUMBER_OF_FOV_POSTURES;

    Asura_Vector_3 xTargetChestPosition;
    pxTargetActor->GetChestPosition(xTargetChestPosition, true);


    if ((GetPosition() - xTargetChestPosition).MagnitudeSquared() > dbg_fMaxDistanceToTarget * dbg_fMaxDistanceToTarget)
    {
        return false;
    }


    for (int iPosture = 2; iPosture >= 0; iPosture--)
    {
        SNIPER_FOV_SECTOR_POSTURE ePostureToCheck = static_cast<SNIPER_FOV_SECTOR_POSTURE>(iPosture);
        SNIPER_FOV_SECTOR eTargetInSector;
        eTargetInSector = IsTargetPositionWithinActiveSector(ePostureToCheck, xTargetChestPosition);


        if (eTargetInSector != MAX_SNIPER_FOV_SECTORS)
        {

            Asura_Vector_3 xSniperPointAdjustPos(GetPosition());
            xSniperPointAdjustPos.y = xSniperPointAdjustPos.y - GetHeightModForPosture(ePostureToCheck);


            Asura_Vector_3 xLOSDirection = xTargetChestPosition - xSniperPointAdjustPos;
            const float fDistance = xLOSDirection.Normalise();

            const unsigned int uNoEntityToIgnore = 0u;
            const unsigned int uEntityToIgnore = (uOccupierGuid == ASURA_GUID_UNREGISTERED) ? uNoEntityToIgnore : uOccupierGuid;
            Asura_LOS_InputData xInputData(xSniperPointAdjustPos, xLOSDirection, uEntityToIgnore, fDistance, true);
            const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);


            if (!pxOutputData->m_bHitEnvironment && pxOutputData->m_uHitEntity == uTargetGuid)
            {
                eSector = eTargetInSector;
                ePosture = ePostureToCheck;
                return true;
            }
        }
    }

    return false;
}
// match: 0x0161DA30
bool Sniper2_ServerNode_SniperPoint::IsTargetVisibleFromLinkedSniperPoint(const unsigned int uTargetGuid, unsigned int &uLinkedSniperPointGuid, SNIPER_FOV_SECTOR &eSector, SNIPER_FOV_SECTOR_POSTURE &ePosture) const
{
    const Sniper2_ServerEntity_Actor *pxTargetActor = Sniper2_ServerEntity_Actor::FindEntity(uTargetGuid);

    if (pxTargetActor == NULL)
    {
        return false;
    }

    uLinkedSniperPointGuid = ASURA_GUID_UNREGISTERED;
    eSector = MAX_SNIPER_FOV_SECTORS;
    ePosture = NUMBER_OF_FOV_POSTURES;

    Asura_Vector_3 xTargetChestPosition;
    pxTargetActor->GetChestPosition(xTargetChestPosition, true);

    for (unsigned int u = 0; u < 10u; ++u)
    {
        if (m_uLinkedPointsGuid[u] == ASURA_GUID_UNREGISTERED) { continue; }

        const Sniper2_ServerNode_SniperPoint *pxSniperpoint = Sniper2_ServerNode_SniperPoint::FindEntity(m_uLinkedPointsGuid[u]);

        if (pxSniperpoint != NULL && pxSniperpoint->IsEntityActive() && !pxSniperpoint->IsOccupied())
        {

            if ((pxSniperpoint->GetPosition() - xTargetChestPosition).MagnitudeSquared() > dbg_fMaxDistanceToTarget * dbg_fMaxDistanceToTarget)
            {
                continue;
            }


            for (int iPosture = 2; iPosture >= 0; iPosture--)
            {
                SNIPER_FOV_SECTOR_POSTURE ePostureToCheck = static_cast<SNIPER_FOV_SECTOR_POSTURE>(iPosture);
                SNIPER_FOV_SECTOR eTargetInSector;
                eTargetInSector = IsTargetPositionWithinActiveSector(ePostureToCheck, xTargetChestPosition);


                if (eTargetInSector != MAX_SNIPER_FOV_SECTORS)
                {

                    Asura_Vector_3 xSniperPointAdjustPos(pxSniperpoint->GetPosition());
                    xSniperPointAdjustPos.y = xSniperPointAdjustPos.y - GetHeightModForPosture(ePostureToCheck);


                    Asura_Vector_3 xLOSDirection = xTargetChestPosition - xSniperPointAdjustPos;
                    const float fDistance = xLOSDirection.Normalise();

                    Asura_LOS_InputData xInputData(xSniperPointAdjustPos, xLOSDirection, 0u, fDistance, true);
                    const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);


                    if (!pxOutputData->m_bHitEnvironment && pxOutputData->m_uHitEntity == uTargetGuid)
                    {

                        if (ePosture == NUMBER_OF_FOV_POSTURES || ePostureToCheck > ePosture)
                        {
                            uLinkedSniperPointGuid = m_uLinkedPointsGuid[u];
                            eSector = eTargetInSector;
                            ePosture = ePostureToCheck;


                            break;
                        }
                    }
                }
            }
        }
    }

    return uLinkedSniperPointGuid != ASURA_GUID_UNREGISTERED;
}

// match: 0x0161DDF0
void Sniper2_ServerNode_SniperPoint::GenerateSectors(Sniper_Point_FOV_Sector *pxSector, const bool bPostureActive)
{
    const float fCosAngle = Asura_Maths::Cosine(Asura_Maths::DegToRad(45.0f));

    for (int i = 0; i != MAX_SNIPER_FOV_SECTORS; ++i)
    {
        const bool bSectorActive = m_bUserDisabledSectors ? !m_bDisableSector[i] : true;
        pxSector[i].bActive = bSectorActive && bPostureActive;
    }


    pxSector[0].iSectorNo = 0;
    pxSector[0].xFOVDir1 = Asura_Vector_3(0.0f, 0.0f, 1.0f);
    pxSector[0].xFOVDir2 = Asura_Vector_3(fCosAngle, 0.0f, fCosAngle);


    pxSector[1].iSectorNo = 1;
    pxSector[1].xFOVDir1 = Asura_Vector_3(fCosAngle, 0.0f, fCosAngle);
    pxSector[1].xFOVDir2 = Asura_Vector_3(1.0f, 0.0f, 0.0f);


    pxSector[2].iSectorNo = 2;
    pxSector[2].xFOVDir1 = Asura_Vector_3(1.0f, 0.0f, 0.0f);
    pxSector[2].xFOVDir2 = Asura_Vector_3(fCosAngle, 0.0f, -fCosAngle);


    pxSector[3].iSectorNo = 3;
    pxSector[3].xFOVDir1 = Asura_Vector_3(fCosAngle, 0.0f, -fCosAngle);
    pxSector[3].xFOVDir2 = Asura_Vector_3(0.0f, 0.0f, -1.0f);


    pxSector[4].iSectorNo = 4;
    pxSector[4].xFOVDir1 = Asura_Vector_3(0.0f, 0.0f, -1.0f);
    pxSector[4].xFOVDir2 = Asura_Vector_3(-fCosAngle, 0.0f, -fCosAngle);


    pxSector[5].iSectorNo = 5;
    pxSector[5].xFOVDir1 = Asura_Vector_3(-fCosAngle, 0.0f, -fCosAngle);
    pxSector[5].xFOVDir2 = Asura_Vector_3(-1.0f, 0.0f, 0.0f);


    pxSector[6].iSectorNo = 6;
    pxSector[6].xFOVDir1 = Asura_Vector_3(-1.0f, 0.0f, 0.0f);
    pxSector[6].xFOVDir2 = Asura_Vector_3(-fCosAngle, 0.0f, fCosAngle);


    pxSector[7].iSectorNo = 7;
    pxSector[7].xFOVDir1 = Asura_Vector_3(-fCosAngle, 0.0f, fCosAngle);
    pxSector[7].xFOVDir2 = Asura_Vector_3(0.0f, 0.0f, 1.0f);
}

// match: 0x0161E410
void Sniper2_ServerNode_SniperPoint::CalculateFOVSectors(SNIPER_FOV_SECTOR_POSTURE ePosture, const Asura_Vector_3 &xPosition)
{
    Asura_Vector_3 xEyePos(xPosition);

    xEyePos.y = xEyePos.y - GetHeightModForPosture(ePosture);

    GenerateSectors(m_xSectors[ePosture], !m_bDisablePosture[ePosture]);

    for (int i = 0; i != MAX_SNIPER_FOV_SECTORS; ++i)
    {
        if (!m_xSectors[ePosture][i].bActive) { continue; }

        bool bFOV1Blocked = false;
        bool bFOV2Blocked = false;


        Asura_LOS_InputData xInputData(xEyePos, m_xSectors[ePosture][i].xFOVDir1, 0u, dbg_fTestRange, true);
        const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);

        if (pxOutputData->m_bHitEnvironment || pxOutputData->m_uHitEntity != 0u)
        {
            bFOV1Blocked = true;
        }

        xInputData = Asura_LOS_InputData(xEyePos, m_xSectors[ePosture][i].xFOVDir2, 0u, dbg_fTestRange, true);
        pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);

        if (pxOutputData->m_bHitEnvironment || pxOutputData->m_uHitEntity != 0u)
        {
            bFOV2Blocked = true;
        }

        if (bFOV1Blocked && bFOV2Blocked)
        {
            m_xSectors[ePosture][i].bActive = false;
            continue;
        }

        if (!bFOV1Blocked && !bFOV2Blocked)
        {
            continue;
        }

        bool m_bCanAdjust = false;
        if (bFOV1Blocked)
        {

            Asura_Vector_3 xNewDir(Asura_Maths::ZeroVector3);
            for (int iAngle = 0; iAngle > -45; iAngle -= 2)
            {
                if (AdjustFeildOfView(ePosture, iAngle, m_xSectors[ePosture][i].xFOVDir1))
                {
                    float f10Degs = 0.98480773f;
                    float fAngle = m_xSectors[ePosture][i].xFOVDir1 * m_xSectors[ePosture][i].xFOVDir2;

                    if (fAngle > f10Degs)
                    {
                        m_xSectors[ePosture][i].bActive = false;
                    }

                    m_bCanAdjust = true;
                    break;
                }

            }
        }

        if (bFOV2Blocked)
        {

            for (int iAngle = 0; iAngle < 45; iAngle += 2)
            {
                if (AdjustFeildOfView(ePosture, iAngle, m_xSectors[ePosture][i].xFOVDir2))
                {
                    float f10Degs = 0.98480773f;
                    float fAngle = m_xSectors[ePosture][i].xFOVDir1 * m_xSectors[ePosture][i].xFOVDir2;

                    if (fAngle > f10Degs)
                    {
                        m_xSectors[ePosture][i].bActive = false;
                    }

                    m_bCanAdjust = true;
                    break;
                }
            }
        }

        if (!m_bCanAdjust)
        {
            m_xSectors[ePosture][i].bActive = false;
        }
    }
}
// match: 0x0161EA40
bool Sniper2_ServerNode_SniperPoint::AdjustFeildOfView(SNIPER_FOV_SECTOR_POSTURE ePosture, const int iAngle, Asura_Vector_3 &xAdjustDir)
{
    Asura_Vector_3 xEyePos(GetPosition());
    xEyePos.y = xEyePos.y - GetHeightModForPosture(ePosture);

    Asura_Vector_3 xNewDir(xAdjustDir);

    float fAng = Asura_Maths::DegToRad(static_cast<float>(iAngle));
    float fSin = 0.0f;
    float fCos = 0.0f;
    Asura_Maths::SinCos(fAng, fSin, fCos);

    xNewDir.x = fCos * xAdjustDir.x - fSin * xAdjustDir.z;
    xNewDir.z = fCos * xAdjustDir.z + fSin * xAdjustDir.x;

    Asura_LOS_InputData xInputData(xEyePos, xNewDir, 0u, dbg_fTestRange, true);
    const Asura_LOS_OutputData *pxOutputData = Asura_LOS::TestAgainstEverything(&xInputData);

    if (!pxOutputData->m_bHitEnvironment || pxOutputData->m_uHitEntity != 0u)
    {
        xAdjustDir = xNewDir;
        return true;
    }

    return false;
}
// match: 0x0161ED00
bool Sniper2_ServerNode_SniperPoint::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    if (usClassification == SNIPER2_ENTITYCLASS_SNIPERPOINT)
    {
        return true;
    }
    return Asura_ServerNode_OrientedNode::IsBaseOrDerivativeOf(usClassification);
}
// match: 0x0161ED70
float Sniper2_ServerNode_SniperPoint::GetScore() const
{
    const float fScore = static_cast<float>(m_uNumberOfKillsAtThisPoint) * 10.0f + m_fBaseScore - static_cast<float>(m_uNumberOfBotDeathsAtThisPoint) * 10.0f;

    if (fScore > 100.0f)
    {
        return 100.0f;
    }
    else if (-100.0f > fScore)
    {
        return -100.0f;
    }

    return fScore;
}
// match: 0x0161EE20
unsigned int Sniper2_ServerNode_SniperPoint::GetNumLinkedSniperPoints() const
{
    unsigned int uNumLinkedSniperPoints = 0u;
    for (unsigned int u = 0; u < 10u; ++u)
    {
        if (m_uLinkedPointsGuid[u] != ASURA_GUID_UNREGISTERED)
        {
            uNumLinkedSniperPoints = uNumLinkedSniperPoints + 1;
        }
    }

    return uNumLinkedSniperPoints;
}
// match: 0x0161EEB0
unsigned int Sniper2_ServerNode_SniperPoint::GetLinkedSniperPointGuid(const unsigned int uIndex) const
{
    if (uIndex < 10u)
    {
        return m_uLinkedPointsGuid[uIndex];
    }

    return ASURA_GUID_UNREGISTERED;
}
