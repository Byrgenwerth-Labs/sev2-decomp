#include "Entity/Locations/OrientedNode/SpawnPoint/Sniper2_ServerNode_SpawnPoint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_HashedList.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/AnchorPoint/Sniper2_ServerNode_AnchorPoint.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Locations/SpawnController/Sniper2_ServerNode_SpawnController.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/StaticMessages/Spawners/Sniper2_Message_Spawn.h"
#include "Network/Asura_Message.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"






























// data: 0x01E65E80
Asura_Hashed_List<Sniper2_ServerNode_SpawnPoint> Sniper2_ServerNode_SpawnPoint::s_xList(5, false);

// match: 0x0161F690
Sniper2_ServerNode_SpawnPoint::Sniper2_ServerNode_SpawnPoint(unsigned short usClassification, const unsigned int uGuid)
    : Asura_ServerNode_SpawnPoint(usClassification, uGuid)
    , m_uSquadGuid(ASURA_GUID_UNREGISTERED)
    , m_uAnchorGuid(ASURA_GUID_UNREGISTERED)
{
    s_xList.AddToList(this, true);
}
// match: 0x0161F7E0
Sniper2_ServerNode_SpawnPoint::~Sniper2_ServerNode_SpawnPoint()
{
    s_xList.RemoveFromList(this);
}
// match: 0x0161F850
Asura_Entity *Sniper2_ServerNode_SpawnPoint::Create(unsigned int uGUID)
{
    Sniper2_ServerNode_SpawnPoint *pxSpawnPoint = new Sniper2_ServerNode_SpawnPoint(90, uGUID);
    return pxSpawnPoint;
}
// match: 0x0161F900
void Sniper2_ServerNode_SpawnPoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    Asura_ServerNode_SpawnPoint::WriteToChunkStream(xStream);
    xStream << m_uSquadGuid;
    xStream << m_uAnchorGuid;
}



// match: 0x0161F9A0
void Sniper2_ServerNode_SpawnPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uLookAheadVersion = xStream.PeekUInt();
    if (uLookAheadVersion < 1000) {
        Asura_ServerNode_SpawnPoint::ReadFromChunkStream(xStream);
        return;
    }

    unsigned int uVersion;
    xStream >> uVersion;
    Asura_ServerNode_SpawnPoint::ReadFromChunkStream(xStream);

    if (uVersion == 1000)
    { // RULE-EXCEPTION: R17, compiled-out block of version 1000, the one version of the chain without code: the scope numbers and $LN labels count it, the lines 91..98 leave its gap and the CRC is exact only with it
    }

    if (uVersion == 1001) {
        xStream >> m_uSquadGuid;
    }

    if (uVersion == 1002) {
        xStream >> m_uSquadGuid;
        xStream >> m_uAnchorGuid;
    }

    if (uVersion < 1000 && uVersion > 1002) {









        ASURA_ASSERTF(false, "Sniper2_ServerNode_SpawnPoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}
// match: 0x0161FB60
Asura_SpawnEntityCreationData *Sniper2_ServerNode_SpawnPoint::CreateEntityCreationData()
{
    return new Sniper2_SpawnEntityCreationData;
}
// match: 0x0161FC10
void Sniper2_ServerNode_SpawnPoint::DestroyEntityCreationData(Asura_SpawnEntityCreationData *pxData)
{
    delete pxData;
}
// match: 0x0161FCC0
bool Sniper2_ServerNode_SpawnPoint::FillEntityCreationDataFromMsg(Asura_SpawnEntityCreationData &xData, const Asura_Message &xMessage)
{
    Sniper2_SpawnEntityCreationData &xSniper2Data = static_cast<Sniper2_SpawnEntityCreationData &>(xData);
    const Sniper2_Message_Spawn *pxSniper2SpawnMsg = static_cast<const Sniper2_Message_Spawn *>(xMessage.GetData());
    if (pxSniper2SpawnMsg->IsBlueprintSet()) {
        xSniper2Data.m_uBPTypeHashID = pxSniper2SpawnMsg->GetBlueprintTypeHashID();
        xSniper2Data.m_uBPHashID = pxSniper2SpawnMsg->GetBlueprintHashID();
        xSniper2Data.m_pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(xSniper2Data.m_uBPTypeHashID, xSniper2Data.m_uBPHashID);
        if (xSniper2Data.m_pxBlueprint == NULL) {







            ASURA_ASSERTF(false, "FillEntityCreationDataFromMsg - failed to get blueprint from (TypeHash:0x%x), (BPHash:0x%x)", xSniper2Data.m_uBPTypeHashID, xSniper2Data.m_uBPHashID);
            return false;
        }

        xSniper2Data.m_uBTHashID = pxSniper2SpawnMsg->GetBTHash();
        xSniper2Data.m_xAlertState = pxSniper2SpawnMsg->GetAlertState();
        xSniper2Data.m_bPlayerKnowledge = pxSniper2SpawnMsg->IsPlayerKnowledge();
        if (GetVerifySpawnMessageToTypes()) {
            if (CanSpawnBPHash(xSniper2Data.m_pxBlueprint)) {
                return true;
            } else {








                ASURA_ASSERT(false, "FillEntityCreationDataFromMsg - requested blueprint does not match the blueprints on the SpawnPoint");
                return false;
            }
        } else {
            return true;
        }
    } else {
        if (!GetNumSpawnTypes()) {









            ASURA_ASSERT(false, "FillEntityCreationDataFromMsg - no blueprint set and SpawnPoint has no Types to Spawn");
            return false;
        }
        if (!CreateSpawnTypeSchemeFunctor()) {
            return false;
        }
        unsigned int uIndex = 0u;
        if (!m_pxSpawnTypeSchemeFunctor->PickBlueprintType(GetNumSpawnTypes(), GetSpawnTypes(), uIndex)) {
            return false;
        }
        xSniper2Data.m_uBPTypeHashID = GetSniper2SpawnType(uIndex)->m_uBPTypeHashID;
        xSniper2Data.m_uBPHashID = GetSniper2SpawnType(uIndex)->m_uBPHashID;
        xSniper2Data.m_xAlertState = GetSniper2SpawnType(uIndex)->m_xAlertState;
        xSniper2Data.m_pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(xSniper2Data.m_uBPTypeHashID, xSniper2Data.m_uBPHashID);
        if (xSniper2Data.m_pxBlueprint == NULL) {
            return false;
        }
        xSniper2Data.m_uBTHashID = GetSniper2SpawnType(uIndex)->m_uBTHashID;
    }

    return true;
}









// match: 0x01620190
void Sniper2_ServerNode_SpawnPoint::InitialiseSpawnedEntity(Asura_ServerEntity_PhysicalObject &xPhyObj, const Asura_SpawnEntityCreationData &xEntityCreationData)
{
    Asura_ServerNode_SpawnPoint::InitialiseSpawnedEntity(xPhyObj, xEntityCreationData);

    const Sniper2_SpawnEntityCreationData &xSniper2Data = static_cast<const Sniper2_SpawnEntityCreationData &>(xEntityCreationData);
    Sniper2_ServerEntity_Actor *pxSpawnActor = Sniper2_ServerEntity_Actor::FindEntity(xPhyObj.GetGuid());
    if (pxSpawnActor != NULL) {
        unsigned int uSquadGuid = ASURA_GUID_UNREGISTERED;
        unsigned int uAnchorGuid = GetAnchorGuid();
        const Sniper2_ServerNode_SpawnController *pxSniper2Controller = static_cast<const Sniper2_ServerNode_SpawnController *>(xSniper2Data.m_pxController);
        if (pxSniper2Controller != NULL) {
            uSquadGuid = pxSniper2Controller->GetSquadGuid();
            if (uAnchorGuid == ASURA_GUID_UNREGISTERED) {
                uAnchorGuid = pxSniper2Controller->GetAnchorGuid();
            }
        } else {
            uSquadGuid = GetSquadGuid();
        }

        if (uSquadGuid != ASURA_GUID_UNREGISTERED) {
            pxSpawnActor->SetSquadGuid(uSquadGuid);
        }

        Sniper2_ServerEntity_AnchorPoint *pxAnchor = Sniper2_ServerEntity_AnchorPoint::FindEntity(uAnchorGuid);
        if (pxAnchor != NULL) {
            pxSpawnActor->AddAnchorPoint(uAnchorGuid);
            pxAnchor->AddActor(pxSpawnActor->GetGuid());
        }

        pxSpawnActor->SetProperty(0x2423AA43, xSniper2Data.m_xAlertState, Asura_Any_Type::s_xEmpty);

        if (pxSpawnActor->GetProjectBrain()) {
            pxSpawnActor->GetProjectBrain()->CreateInitialKnowledge(xSniper2Data.m_bPlayerKnowledge);
        }
    }
}












// match: 0x01620480
Asura_SpawnTypeBlueprintAndWeight *Sniper2_ServerNode_SpawnPoint::CreateSpawnTypeEntry()
{
    return new Sniper2_SpawnTypeBlueprintAndWeight;
}
// match: 0x016206A0
const Sniper2_SpawnTypeBlueprintAndWeight *Sniper2_ServerNode_SpawnPoint::GetSniper2SpawnType(const unsigned int uIndex) const
{
    return static_cast<const Sniper2_SpawnTypeBlueprintAndWeight *>(GetSpawnType(uIndex));
}
// match: 0x01620750
Sniper2_SpawnTypeBlueprintAndWeight *Sniper2_ServerNode_SpawnPoint::GetSniper2SpawnType(const unsigned int uIndex)
{
    return static_cast<Sniper2_SpawnTypeBlueprintAndWeight *>(GetSpawnType(uIndex));
}
