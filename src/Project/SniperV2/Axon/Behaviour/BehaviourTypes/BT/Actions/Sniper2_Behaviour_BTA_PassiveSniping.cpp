#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_PassiveSniping.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Maths.h"
#include "Core/Axon_Brain.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/Asura_Entity.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Network/Asura_Guid.h"
#include "Rendering/Asura_Font_System.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"




















// match: 0x0148C9B0
// Sniper2_Behaviour_BTA_PassiveSniping::Sniper2_Behaviour_BTA_PassiveSniping
Sniper2_Behaviour_BTA_PassiveSniping::Sniper2_Behaviour_BTA_PassiveSniping(Axon_Project_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_PASSIVESNIPING, xBrain)
    , m_eCurrentFOVSector(MAX_SNIPER_FOV_SECTORS)
    , m_eDesiredFOVSector(MAX_SNIPER_FOV_SECTORS)
    , m_eCurrentPosture(NUMBER_OF_FOV_POSTURES)
    , m_eDesiredPosture(NUMBER_OF_FOV_POSTURES)
    , m_uCurrentSniperPoint(ASURA_GUID_UNREGISTERED)
    , m_pxCurrentSniperPoint(NULL)
    , m_fChangeLookDirectionTimer(0.0f)
    , m_xDesiredLookDirection(Asura_Maths::ZeroVector3)
{

}


// match: 0x0148CB50
bool Sniper2_Behaviour_BTA_PassiveSniping::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_PASSIVESNIPING) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}


// match: 0x0148CBD0
void Sniper2_Behaviour_BTA_PassiveSniping::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_PassiveSniping::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x0148CD00
void Sniper2_Behaviour_BTA_PassiveSniping::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}


// match: 0x0148CD70
bool Sniper2_Behaviour_BTA_PassiveSniping::Activate()
{
    bool bOk = Axon_Behaviour::Activate();

    if (bOk) {

        m_uCurrentSniperPoint = GetProjectBrain().GetCurrentSniperPointGuid();
        m_pxCurrentSniperPoint = Sniper2_ServerNode_SniperPoint::FindEntity(m_uCurrentSniperPoint);

        if (!IsCurrentSniperPointOk() || !GetInitialSnipingSectorAndPostureFromActor()) {

            bOk = false;
        }
        else {

            ResetChangeLookDirectionTimer();
        }
    }

    if (!bOk) {

        SetFinished(true);
        SetInError(true);
    }

    return bOk;
}


// match: 0x0148CEB0
void Sniper2_Behaviour_BTA_PassiveSniping::Deactivate()
{
    Axon_Behaviour::Deactivate();
}
// match: 0x0148CF00
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Behaviour_BTA_PassiveSniping::GetInitialSnipingSectorAndPostureFromActor() {
    if (m_pxCurrentSniperPoint == NULL) {

        return false;
    }

    Asura_Vector_3 xDesiredOriVec;


    Asura_Matrix_3x3 xActorOriMat(GetProjectBrain().GetActor().GetOrientation());
    Asura_Vector_3 xActorOriVec = xActorOriMat.GetColumn2();

    SNIPER_FOV_SECTOR eFoundFOVSector = MAX_SNIPER_FOV_SECTORS;

    m_eCurrentPosture = Sniper2_ServerNode_SniperPoint::GetSniperPointPostureFromActorStanceEnum(GetProjectBrain().GetActor().GetStance());

    if (m_pxCurrentSniperPoint->HasPostureForSectorWithThisDirection(m_eCurrentPosture, xActorOriVec, eFoundFOVSector)) {

        m_eDesiredFOVSector = eFoundFOVSector;
        m_eDesiredPosture = m_eCurrentPosture;

        m_xDesiredLookDirection = xActorOriVec;
    }
    else {


        Asura_Matrix_3x3 xSniperPointOriMat;
        m_pxCurrentSniperPoint->GetOrientation(xSniperPointOriMat);
        Asura_Vector_3 xSniperPointOriVec = xSniperPointOriMat.GetColumn2();

        for (int iPosture = NUMBER_OF_FOV_POSTURES - 1; iPosture >= 0; --iPosture) {

            SNIPER_FOV_SECTOR_POSTURE ePostureToCheck = static_cast<SNIPER_FOV_SECTOR_POSTURE>(iPosture);

            if (m_pxCurrentSniperPoint->HasPostureForSectorWithThisDirection(ePostureToCheck, xSniperPointOriVec, eFoundFOVSector)) {


                m_eDesiredFOVSector = eFoundFOVSector;
                m_eDesiredPosture = ePostureToCheck;

                m_xDesiredLookDirection = xSniperPointOriVec;
                break;
            }
        }
    }


    if (m_eDesiredFOVSector == MAX_SNIPER_FOV_SECTORS) {

        return false;
    }

    GetBrain().SetLookDirection(m_xDesiredLookDirection, Axon_Brain::SetParams(false, 1u));

    m_eCurrentFOVSector = m_eDesiredFOVSector;

    if (m_eCurrentPosture != m_eDesiredPosture) {

        GetProjectBrain().GetActor().SetStance(Sniper2_ServerNode_SniperPoint::GetActorStanceEnumFromSniperPointPosture(m_eDesiredPosture), NULL, false);
        m_eCurrentPosture = m_eDesiredPosture;
    }

    return true;
}
// match: 0x0148D3B0
bool Sniper2_Behaviour_BTA_PassiveSniping::IsCurrentSniperPointOk()
{

    if (m_uCurrentSniperPoint != GetProjectBrain().GetCurrentSniperPointGuid()) {

        SetInError(true);
        return false;
    }


    if (m_pxCurrentSniperPoint == NULL || !m_pxCurrentSniperPoint->IsEntityActive()) {

        GetProjectBrain().SetCurrentSniperPointGuid(ASURA_GUID_UNREGISTERED);
        return false;
    }

    return true;
}
// match: 0x0148D470
void Sniper2_Behaviour_BTA_PassiveSniping::ResetChangeLookDirectionTimer()
{
    m_fChangeLookDirectionTimer = Asura_Random::GetFloat(5.0f, 9.0f);
}
// match: 0x0148D4E0
void Sniper2_Behaviour_BTA_PassiveSniping::UpdateLookForTarget(const float fTimeslice)
{
    m_fChangeLookDirectionTimer -= fTimeslice;

    if (0.0f > m_fChangeLookDirectionTimer && m_pxCurrentSniperPoint != NULL) {

        bool bFoundNewFOVSectorOk = false;

        Asura_Vector_3 xCurrentLookDirection;
        GetBrain().GetLookDirection(xCurrentLookDirection);


        SNIPER_FOV_SECTOR eNewFOVSector = m_pxCurrentSniperPoint->GetRandomActiveSector(m_eCurrentPosture, xCurrentLookDirection);

        if (eNewFOVSector != MAX_SNIPER_FOV_SECTORS) {

            bFoundNewFOVSectorOk = m_pxCurrentSniperPoint->GetRandomDirectionInSector(m_eCurrentPosture, eNewFOVSector, m_xDesiredLookDirection);
            if (bFoundNewFOVSectorOk) {

                GetBrain().SetLookDirection(m_xDesiredLookDirection, Axon_Brain::SetParams(false, 1u));
                ResetChangeLookDirectionTimer();
            }
        }

        if (!bFoundNewFOVSectorOk) {


            SetFinished(true);
            SetInError(true);
        }
    }
}
// match: 0x0148D6E0
void Sniper2_Behaviour_BTA_PassiveSniping::PerFrameUpdate(const float fTimeslice)
{

    if (!IsCurrentSniperPointOk()) {

        SetFinished(true);
    }

    UpdateLookForTarget(fTimeslice);

    if (GetProjectBrain().ShouldSniperDoGlint()) {

        GetProjectBrain().SniperDoGlint();
    }

    Axon_Behaviour::PerFrameUpdate(fTimeslice);
}

// match: 0x0148D7A0
void Sniper2_Behaviour_BTA_PassiveSniping::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);










    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s", GetParams().GetName());

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
