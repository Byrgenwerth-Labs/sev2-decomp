#include "Entity/Locations/SpawnController/Sniper2_ServerNode_SpawnController.h"
#include "Blueprint/Asura_Blueprint.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Enum_Wrapper.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Timers.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Locations/OrientedNode/SpawnPoint/Sniper2_ServerNode_SpawnPoint.h"
#include "Entity/StaticMessages/Spawners/Sniper2_Message_Spawn.h"
#include "Network/Asura_Guid.h"
#include "Network/Asura_Message.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
#include "Entity/PhysicalObject/Sniper2_ServerEntity_PhysicalObject.h"










// data: 0x01E65EE4
Asura_Hashed_List<Sniper2_ServerNode_SpawnController> Sniper2_ServerNode_SpawnController::s_xList(5, false);






// match: 0x01622C10
void Sniper2_SpawnTypeBlueprintAndWeight::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Asura_SpawnTypeBlueprintAndWeight::WriteToChunkStream(xStream);

    m_xAlertState.WriteToChunkStream(xStream);
    xStream << m_bPlayerKnowledge;
}
// match: 0x01622CA0
void Sniper2_SpawnTypeBlueprintAndWeight::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uLookAheadVersion = xStream.PeekUInt();
    if (uLookAheadVersion < 1000u) {


        Asura_SpawnTypeBlueprintAndWeight::ReadFromChunkStream(xStream);
        return;
    }

    Asura_Chunk_Stream_ReadHelper<1000> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_SpawnTypeBlueprintAndWeight::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    Asura_SpawnTypeBlueprintAndWeight::ReadFromChunkStream(xStream);

    xReadHelper.Read<Asura_Any_Type>(1000u, m_xAlertState);
    xReadHelper.Read<bool>(1001u, m_bPlayerKnowledge);
}
// match: 0x01622E50
void Sniper2_SpawnTypeBlueprintAndWeight::Reset()
{
    Asura_SpawnTypeBlueprintAndWeight::Reset();
    m_xAlertState = Asura_Enum_Wrapper(0, 0xD36B84F3);
    m_bPlayerKnowledge = true;
}
// match: 0x01622ED0
void Sniper2_SpawnTypeBlueprintAndWeight::CopyFrom(const Asura_SpawnTypeBlueprintAndWeight *pxFrom)
{
    Asura_SpawnTypeBlueprintAndWeight::CopyFrom(pxFrom);

    const Sniper2_SpawnTypeBlueprintAndWeight *pxSniper2From = static_cast<const Sniper2_SpawnTypeBlueprintAndWeight *>(pxFrom);

    m_xAlertState = pxSniper2From->m_xAlertState;
    m_bPlayerKnowledge = pxSniper2From->m_bPlayerKnowledge;
}







// match: 0x01622F60
Sniper2_SpawnEntityCreationData::Sniper2_SpawnEntityCreationData()
    : m_bPlayerKnowledge(true)
{
}





// match: 0x016230B0
Sniper2_ServerNode_SpawnController::Sniper2_ServerNode_SpawnController(unsigned short usClassification,
    const unsigned int uGuid)
    : Asura_ServerNode_SpawnController(usClassification, uGuid)
    , m_uSquadGuid(ASURA_GUID_UNREGISTERED)
    , m_uAnchorGuid(ASURA_GUID_UNREGISTERED)
    , m_iMaxInPlay_Coop(3)
    , m_iMaxToSpawn_Coop(6)
    , m_iNumSpawnInWave_Coop(1)
    , m_bUseCoopSpawnValues(false)
    , m_fSpawnDelayMin(0.0f)
    , m_fSpawnDelayMax(0.0f)
    , m_fSpawnDelayTimer(0.0f)
{
    s_xList.AddToList(this, true);
}
// match: 0x016233A0
Sniper2_ServerNode_SpawnController::~Sniper2_ServerNode_SpawnController()
{
    s_xList.RemoveFromList(this);
}
// match: 0x01623410
void Sniper2_ServerNode_SpawnController::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    Asura_ServerNode_SpawnController::WriteToChunkStream(xStream);

    xStream << m_uSquadGuid;
    xStream << m_uAnchorGuid;
    xStream << m_iMaxInPlay_Coop;
    xStream << m_iMaxToSpawn_Coop;
    xStream << m_iNumSpawnInWave_Coop;
    xStream << m_bUseCoopSpawnValues;
    xStream << m_fSpawnDelayMin;
    xStream << m_fSpawnDelayMax;
    xStream << m_fSpawnDelayTimer;
}

// match: 0x01623550
void Sniper2_ServerNode_SpawnController::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uLookAheadVersion = xStream.PeekUInt();
    if (uLookAheadVersion < 1000u) {



        Asura_ServerNode_SpawnController::ReadFromChunkStream(xStream);
        return;
    }

    unsigned int uVersion;
    xStream >> uVersion;

    Asura_ServerNode_SpawnController::ReadFromChunkStream(xStream);

    if (uVersion == 1000u)
    { // RULE-EXCEPTION: R17, compiled-out block of version 1000, the one version of the chain without code: the scope numbers and $LN labels count it, the lines 156..162 leave its gap and the CRC is exact only with it
    }

    if (uVersion == 1001u) {

        xStream >> m_uSquadGuid;
    }

    if (uVersion == 1002u) {

        xStream >> m_uSquadGuid;
        xStream >> m_uAnchorGuid;
    }

    if (uVersion == 1003u) {

        xStream >> m_uSquadGuid;
        xStream >> m_uAnchorGuid;
        xStream >> m_iMaxInPlay_Coop;
        xStream >> m_iMaxToSpawn_Coop;
        m_bUseCoopSpawnValues = true;
    }

    if (uVersion == 1004u) {

        xStream >> m_uSquadGuid;
        xStream >> m_uAnchorGuid;
        xStream >> m_iMaxInPlay_Coop;
        xStream >> m_iMaxToSpawn_Coop;
        xStream >> m_iNumSpawnInWave_Coop;
        xStream >> m_bUseCoopSpawnValues;
    }

    if (uVersion == 1005u) {

        xStream >> m_uSquadGuid;
        xStream >> m_uAnchorGuid;
        xStream >> m_iMaxInPlay_Coop;
        xStream >> m_iMaxToSpawn_Coop;
        xStream >> m_iNumSpawnInWave_Coop;
        xStream >> m_bUseCoopSpawnValues;
        xStream >> m_fSpawnDelayMin;
        xStream >> m_fSpawnDelayMax;
        xStream >> m_fSpawnDelayTimer;
    }

    if (uVersion < 1000u && uVersion > 1005u) {

        ASURA_ASSERTF(false, "Asura_ServerNode_SpawnController::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}
// match: 0x016238D0
void Sniper2_ServerNode_SpawnController::Update()
{
    Asura_ServerNode_SpawnController::Update();


    if (Asura_ServerNode_SpawnController::IsReadyToSpawn()) {

        m_fSpawnDelayTimer -= Asura_Timers::GetGameTimeSlice();
    }
}
// match: 0x01623950
Asura_Entity *Sniper2_ServerNode_SpawnController::Create(const unsigned int uGuid)
{
    return new Sniper2_ServerNode_SpawnController(AsuraEntityClass_SpawnController, uGuid);
}
// match: 0x01623A00
bool Sniper2_ServerNode_SpawnController::FillEntityCreationData(Asura_SpawnEntityCreationData &xData)
{
    Sniper2_SpawnEntityCreationData &xSniper2Data = static_cast<Sniper2_SpawnEntityCreationData &>(xData);

    xSniper2Data.m_pxController = this;

    unsigned int uChosenSpawnTypeIndex = 0;
    if (!ChooseBlueprintType(xSniper2Data.m_pxBlueprint, xSniper2Data.m_uBPTypeHashID, uChosenSpawnTypeIndex)) {

        return false;
    }
    xSniper2Data.m_uBPHashID = xSniper2Data.m_pxBlueprint->GetHashID();
    xSniper2Data.m_uBTHashID = GetSniper2SpawnType(uChosenSpawnTypeIndex)->m_uBTHashID;
    xSniper2Data.m_xAlertState = GetSniper2SpawnType(uChosenSpawnTypeIndex)->m_xAlertState;
    xSniper2Data.m_bPlayerKnowledge = GetSniper2SpawnType(uChosenSpawnTypeIndex)->m_bPlayerKnowledge;


    unsigned int uChosenSpawnPointIndex = 0;
    if (PickFunctorAndScoreSpawnPoints(xSniper2Data.m_pxBlueprint) && ChooseSpawner(uChosenSpawnPointIndex)) {

        xSniper2Data.m_pxSpawnPoint = Asura_ServerNode_SpawnPoint::FindEntity(GetSpawnPointData(uChosenSpawnPointIndex)->m_uSpawnerGuid);
    }
    if (xSniper2Data.m_pxSpawnPoint == NULL) {


        return false;
    }

    return true;
}

// match: 0x01623C00
bool Sniper2_ServerNode_SpawnController::FillEntityCreationDataFromMsg(Asura_SpawnEntityCreationData &xData, const Asura_Message &xMessage)
{
    if (!Asura_ServerNode_SpawnController::FillEntityCreationDataFromMsg(xData, xMessage)) {

        return false;
    }

    Sniper2_SpawnEntityCreationData &xSniper2Data = static_cast<Sniper2_SpawnEntityCreationData &>(xData);
    const Sniper2_Message_Spawn *pxSniper2SpawnMsg = static_cast<const Sniper2_Message_Spawn *>(xMessage.GetData());

    xSniper2Data.m_xAlertState = Asura_Enum_Wrapper(pxSniper2SpawnMsg->GetAlertState(), 0xD36B84F3);
    xSniper2Data.m_bPlayerKnowledge = pxSniper2SpawnMsg->IsPlayerKnowledge();

    return true;
}
// match: 0x01623CC0
void Sniper2_ServerNode_SpawnController::UpdateDataAfterSpawn(Asura_ServerEntity_PhysicalObject &xPhyObj)
{
    Asura_ServerNode_SpawnController::UpdateDataAfterSpawn(xPhyObj);


    m_fSpawnDelayTimer = Asura_Random::GetFloat(m_fSpawnDelayMin, m_fSpawnDelayMax);
}
// match: 0x01623D50
bool Sniper2_ServerNode_SpawnController::IsReadyToSpawn() const
{

    if (GetTotalSpawnedCount() >= GetMaxInPlay()) {


        return Asura_ServerNode_SpawnController::IsReadyToSpawn() && 0.0f >= m_fSpawnDelayTimer;
    }


    return Asura_ServerNode_SpawnController::IsReadyToSpawn();
}
// match: 0x01623E60
Asura_SpawnTypeBlueprintAndWeight *Sniper2_ServerNode_SpawnController::CreateSpawnTypeEntry()
{
    return new Sniper2_SpawnTypeBlueprintAndWeight;
}
// match: 0x01623F10
const Sniper2_SpawnTypeBlueprintAndWeight *Sniper2_ServerNode_SpawnController::GetSniper2SpawnType(const unsigned int uIndex) const
{
    return static_cast<const Sniper2_SpawnTypeBlueprintAndWeight *>(GetSpawnType(uIndex));
}
// match: 0x01623FC0
Sniper2_SpawnTypeBlueprintAndWeight *Sniper2_ServerNode_SpawnController::GetSniper2SpawnType(const unsigned int uIndex)
{
    return static_cast<Sniper2_SpawnTypeBlueprintAndWeight *>(GetSpawnType(uIndex));
}
// match: 0x01624020
bool Sniper2_ServerNode_SpawnController::UseCoopParams() const
{







    return m_bUseCoopSpawnValues && Sniper2_Settings::IsCoop();
}
// match: 0x016240B0
int Sniper2_ServerNode_SpawnController::GetMaxInPlay() const
{
    if (UseCoopParams()) {

        return m_iMaxInPlay_Coop;
    }
    return Asura_ServerNode_SpawnController::GetMaxInPlay();
}
// match: 0x01624120
int Sniper2_ServerNode_SpawnController::GetNumToSpawnInWave() const
{
    if (UseCoopParams()) {

        return m_iNumSpawnInWave_Coop;
    }
    return Asura_ServerNode_SpawnController::GetNumToSpawnInWave();
}
// match: 0x01624190
int Sniper2_ServerNode_SpawnController::GetMaxToSpawn() const
{
    if (UseCoopParams()) {

        return m_iMaxToSpawn_Coop;
    }
    return Asura_ServerNode_SpawnController::GetMaxToSpawn();
}
// match: 0x01624200
void Sniper2_ServerNode_SpawnController::SetMaxInPlay(int iMaxInPlay)
{
    if (UseCoopParams()) {

        m_iMaxInPlay_Coop = iMaxInPlay;
        return;
    }
    Asura_ServerNode_SpawnController::SetMaxInPlay(iMaxInPlay);
}
// match: 0x01624280
void Sniper2_ServerNode_SpawnController::SetMaxToSpawn(int iMaxToSpawn)
{
    if (UseCoopParams()) {

        m_iMaxToSpawn_Coop = iMaxToSpawn;
        return;
    }
    Asura_ServerNode_SpawnController::SetMaxToSpawn(iMaxToSpawn);
}
