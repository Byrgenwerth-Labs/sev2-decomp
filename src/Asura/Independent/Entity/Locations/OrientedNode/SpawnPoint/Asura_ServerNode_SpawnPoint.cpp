#include "Entity/Locations/OrientedNode/SpawnPoint/Asura_ServerNode_SpawnPoint.h"
#include "Animation/Asura_AnimationBlend.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/Asura_HashedList.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_Timers.h"
#include "Core/Axon_Brain.h"
#include "Debugging/Asura_Assert.h"
#include "Entity/ASURA_ENTITY_EVENT.h"
#include "Entity/Asura_Entity_Classification.h"
#include "Entity/Asura_Entity_Property.h"
#include "Entity/Asura_EntityClass_Registry.h"
#include "Entity/Asura_Entity_System.h"
#include "Entity/Locations/OrientedNode/GamesceneNode/Asura_ServerNode_GS2Node.h"
#include "Entity/Locations/SpawnController/Asura_ServerNode_SpawnController.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Entity/StaticMessages/Spawners/Asura_Message_SetMaxInPlay.h"
#include "Entity/StaticMessages/Spawners/Asura_Message_SetMaxToSpawn.h"
#include "Entity/StaticMessages/Spawners/Asura_Message_Spawn.h"
#include "Network/Asura_Message.h"
#include "Network/Asura_Network.h"
#include "Rendering/Asura_Font_System.h"




























// data: 0x01BA2DEC
Asura_Hashed_List<Asura_ServerNode_SpawnPoint> Asura_ServerNode_SpawnPoint::s_xList(6);
// data: 0x01BA2E00
Asura_Hashed_List<Asura_ServerEntity_PhysicalObject> Asura_ServerNode_SpawnPoint::s_xSpawnedEntityList(4);
















// match: 0x00DEA810
Asura_ServerNode_SpawnPoint::Asura_ServerNode_SpawnPoint(unsigned short usClassification, const unsigned int uGuid)
    : Asura_ServerNode_OrientedNode(usClassification, uGuid), m_pxSpawnTypeSchemeFunctor(NULL), m_uSpawnPointChunkedFlags(0u), m_uGS2NodeGuid(ASURA_GUID_UNREGISTERED), m_uNumSpawnTypes(0u), m_ppxSpawnTypes(NULL),
      m_iMaxToSpawn(-1), m_iMaxInPlay(-1), m_fMinTimeBetweenSpawns(1.0f), m_fLastSpawnTime(Asura_Timers::GetServerAbsoluteTime()), m_iSpawnTypesScheme(0), m_iInPlayArraySize(0), m_iInPlayCount(0), m_iTotalSpawnedCount(0), m_pxInPlayGuids(NULL)
{
    m_bTeleportToInitialGS2Node = true;

    s_xList.AddToList(this, true);
}
// match: 0x00DEAAA0
Asura_ServerNode_SpawnPoint::~Asura_ServerNode_SpawnPoint()
{
    for (unsigned int u = 0u; u < m_uNumSpawnTypes; ++u) {

        delete m_ppxSpawnTypes[u];
    }
    delete[] m_ppxSpawnTypes;

    delete[] m_pxInPlayGuids;
    delete m_pxSpawnTypeSchemeFunctor;
    m_ppxSpawnTypes = NULL;
    m_pxInPlayGuids = NULL;
    m_pxSpawnTypeSchemeFunctor = NULL;

    s_xList.RemoveFromList(this);
}
// match: 0x00DEAC80
void Asura_ServerNode_SpawnPoint::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);


    Asura_WriteToStream_Bitfield_Wrapper<unsigned int> xWrapper(m_uSpawnPointChunkedFlags);
    xWrapper.Add(m_bUseVisibilityTest, 1u);
    xWrapper.Add(m_bLinkedFromController, 1u);
    xWrapper.Add(m_bSentOnAllDeadMessages, 1u);
    xWrapper.Add(m_bSentOnAllSpawnedMessages, 1u);
    xWrapper.Add(m_bTeleportToInitialGS2Node, 1u);
    xStream << xWrapper;

    xStream << m_iMaxToSpawn;
    xStream << m_iMaxInPlay;
    xStream << m_fMinTimeBetweenSpawns;









    {

        const float fTimeDiff = Asura_Timers::GetServerAbsoluteTime() - m_fLastSpawnTime;
        xStream << fTimeDiff;
    }

    xStream << m_uNumSpawnTypes;
    for (unsigned int u = 0u; u < m_uNumSpawnTypes; ++u) {

        m_ppxSpawnTypes[u]->WriteToChunkStream(xStream);
    }

    xStream << m_uGS2NodeGuid;


    xStream << m_iTotalSpawnedCount;
    xStream << m_iInPlayCount;
    for (int i = 0; i < m_iInPlayCount; ++i) {

        xStream << m_pxInPlayGuids[i];
    }

    xStream << m_iSpawnTypesScheme;
}
// match: 0x00DEAF40
void Asura_ServerNode_SpawnPoint::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == uCURRENT_CHUNK_VERSION) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xWrapper(m_uSpawnPointChunkedFlags);
        xStream >> xWrapper;

        xStream >> m_iMaxToSpawn;
        xStream >> m_iMaxInPlay;
        xStream >> m_fMinTimeBetweenSpawns;
        float fTimeDiff;
        xStream >> fTimeDiff;
        m_fLastSpawnTime = Asura_Timers::GetServerAbsoluteTime() - fTimeDiff;

        xStream >> m_uNumSpawnTypes;
        if (m_uNumSpawnTypes > 0u) {

            m_ppxSpawnTypes = CreateSpawnTypeCollective(m_uNumSpawnTypes);
            for (unsigned int u = 0u; u < m_uNumSpawnTypes; ++u) {

                m_ppxSpawnTypes[u] = CreateSpawnTypeEntry();
                m_ppxSpawnTypes[u]->ReadFromChunkStream(xStream);
            }
        }

        xStream >> m_uGS2NodeGuid;


        xStream >> m_iTotalSpawnedCount;
        xStream >> m_iInPlayCount;
        ReallocateSpawneeArray(m_iInPlayCount);
        for (int i = 0; i < m_iInPlayCount; ++i) {

            xStream >> m_pxInPlayGuids[i];
        }

        xStream >> m_iSpawnTypesScheme;
    }
    else if (uVersion == 3u) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xWrapper(m_uSpawnPointChunkedFlags);
        xStream >> xWrapper;
        m_bTeleportToInitialGS2Node = true;

        xStream >> m_iMaxToSpawn;
        xStream >> m_iMaxInPlay;
        xStream >> m_fMinTimeBetweenSpawns;
        float fTimeDiff;
        xStream >> fTimeDiff;
        m_fLastSpawnTime = Asura_Timers::GetServerAbsoluteTime() - fTimeDiff;

        xStream >> m_uNumSpawnTypes;
        if (m_uNumSpawnTypes > 0u) {

            m_ppxSpawnTypes = CreateSpawnTypeCollective(m_uNumSpawnTypes);
            for (unsigned int u = 0u; u < m_uNumSpawnTypes; ++u) {

                m_ppxSpawnTypes[u] = CreateSpawnTypeEntry();
                m_ppxSpawnTypes[u]->ReadFromChunkStream(xStream);
            }
        }

        xStream >> m_uGS2NodeGuid;


        xStream >> m_iTotalSpawnedCount;
        xStream >> m_iInPlayCount;
        ReallocateSpawneeArray(m_iInPlayCount);
        for (int i = 0; i < m_iInPlayCount; ++i) {

            xStream >> m_pxInPlayGuids[i];
        }

        xStream >> m_iSpawnTypesScheme;
    }
    else if (uVersion == 2u) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xWrapper(m_uSpawnPointChunkedFlags);
        xStream >> xWrapper;
        m_bTeleportToInitialGS2Node = true;

        xStream >> m_iMaxToSpawn;
        xStream >> m_iMaxInPlay;
        xStream >> m_fMinTimeBetweenSpawns;
        float fTimeDiff;
        xStream >> fTimeDiff;
        m_fLastSpawnTime = Asura_Timers::GetServerAbsoluteTime() - fTimeDiff;

        xStream >> m_uNumSpawnTypes;
        if (m_uNumSpawnTypes > 0u) {

            m_ppxSpawnTypes = CreateSpawnTypeCollective(m_uNumSpawnTypes);
            for (unsigned int u = 0u; u < m_uNumSpawnTypes; ++u) {

                m_ppxSpawnTypes[u] = CreateSpawnTypeEntry();
                m_ppxSpawnTypes[u]->ReadFromChunkStream(xStream);
            }
        }

        xStream >> m_uGS2NodeGuid;



        int iDummy;
        xStream >> iDummy;
        xStream >> m_iTotalSpawnedCount;
        xStream >> m_iInPlayCount;
        ReallocateSpawneeArray(m_iInPlayCount);
        for (int i = 0; i < m_iInPlayCount; ++i) {

            xStream >> m_pxInPlayGuids[i];
        }

        xStream >> m_iSpawnTypesScheme;
    }
    else if (uVersion == 1u) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xWrapper(m_uSpawnPointChunkedFlags);
        xStream >> xWrapper;
        m_bTeleportToInitialGS2Node = true;

        xStream >> m_iMaxToSpawn;
        xStream >> m_iMaxInPlay;
        xStream >> m_fMinTimeBetweenSpawns;
        float fTimeDiff;
        xStream >> fTimeDiff;
        m_fLastSpawnTime = Asura_Timers::GetServerAbsoluteTime() - fTimeDiff;

        xStream >> m_uNumSpawnTypes;
        if (m_uNumSpawnTypes > 0u) {

            m_ppxSpawnTypes = CreateSpawnTypeCollective(m_uNumSpawnTypes);
            for (unsigned int u = 0u; u < m_uNumSpawnTypes; ++u) {

                m_ppxSpawnTypes[u] = CreateSpawnTypeEntry();
                xStream >> m_ppxSpawnTypes[u]->m_uBPHashID;
                xStream >> m_ppxSpawnTypes[u]->m_uBPTypeHashID;
            }
        }

        xStream >> m_uGS2NodeGuid;


        int iDummy;
        xStream >> iDummy;

        xStream >> m_iTotalSpawnedCount;
        xStream >> m_iInPlayCount;
        ReallocateSpawneeArray(m_iInPlayCount);
        for (int i = 0; i < m_iInPlayCount; ++i) {

            xStream >> m_pxInPlayGuids[i];
        }

        for (unsigned int u = 0u; u < m_uNumSpawnTypes; ++u) {

            xStream >> m_ppxSpawnTypes[u]->m_fWeight;
        }
        xStream >> m_iSpawnTypesScheme;
    }
    else if (uVersion == 0u) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xWrapper(m_uSpawnPointChunkedFlags);
        xStream >> xWrapper;
        m_bTeleportToInitialGS2Node = true;

        xStream >> m_iMaxToSpawn;
        xStream >> m_iMaxInPlay;
        xStream >> m_fMinTimeBetweenSpawns;
        float fTimeDiff;
        xStream >> fTimeDiff;
        m_fLastSpawnTime = Asura_Timers::GetServerAbsoluteTime() - fTimeDiff;

        xStream >> m_uNumSpawnTypes;
        if (m_uNumSpawnTypes > 0u) {

            m_ppxSpawnTypes = CreateSpawnTypeCollective(m_uNumSpawnTypes);
            for (unsigned int u = 0u; u < m_uNumSpawnTypes; ++u) {

                m_ppxSpawnTypes[u] = CreateSpawnTypeEntry();
                xStream >> m_ppxSpawnTypes[u]->m_uBPHashID;
                xStream >> m_ppxSpawnTypes[u]->m_uBPTypeHashID;
            }
        }

        xStream >> m_uGS2NodeGuid;


        int iDummy;
        xStream >> iDummy;

        xStream >> m_iTotalSpawnedCount;
        xStream >> m_iInPlayCount;
        ReallocateSpawneeArray(m_iInPlayCount);
        for (int i = 0; i < m_iInPlayCount; ++i) {

            xStream >> m_pxInPlayGuids[i];
        }
    }
    else {

        ASURA_ASSERTF(false, "Asura_ServerNode_SpawnPoint::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }
}
// match: 0x00DEBD30
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_ServerNode_SpawnPoint::HandleMessage(const Asura_Message *pxMessage) {
    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_SPAWN:
    {

        if (!IsEntityActive()) {

            ASURA_ASSERT(false, "HandleMessage - we are currently inactive");
            return true;
        }

        const Asura_Message_Spawn *pxSpawnMessage = static_cast<const Asura_Message_Spawn *>(pxMessage->GetData());
        const bool bAllowMaxInPlayOverload = pxSpawnMessage != NULL && pxSpawnMessage->AllowMaxInPlayOverload();

        if (!CanSpawn(bAllowMaxInPlayOverload)) {

            ASURA_ASSERT(false, "HandleMessage - reached spawn quota - will not spawn");
            return true;
        }

        Asura_SpawnEntityCreationData *pxECD = CreateEntityCreationData();
        if (pxECD == NULL) {

            ASURA_ASSERT(false, "HandleMessage - could not create EntityCreationData");
            return true;
        }

        Asura_ServerEntity_PhysicalObject *pxPhyObj = NULL;
        if (FillEntityCreationDataFromMsg(*pxECD, *pxMessage)) {

            pxPhyObj = Spawn(*pxECD);

            if (pxPhyObj != NULL) {

                PostSpawn(*pxPhyObj, *pxECD);
            }

        } else {

            ASURA_ASSERT(false, "HandleMessage - could not fill EntityCreationData");
        }

        DestroyEntityCreationData(pxECD);

        return true;
    }
    case ASURA_MSG_SPAWNER_DESTROY_SPAWNED:
    {

        for (int i = 0; i < m_iInPlayCount; ++i) {

            Asura_Message *pxDestructMessage = Asura_Network::CreateMessage(ASURA_MSG_DESTRUCT, 0u, 0, NULL);
            if (pxDestructMessage != NULL) {

                pxDestructMessage->SetToGuid(m_pxInPlayGuids[i]);
                pxDestructMessage->SetFromGuid(GetGuid());
                Asura_Network::Send(pxDestructMessage, true, true);
            }
        }

        return true;
    }
    case ASURA_MSG_SPAWNER_SET_MAX_TO_SPAWN:
    {

        const Asura_Message_SetMaxToSpawn *pxData = static_cast<const Asura_Message_SetMaxToSpawn *>(pxMessage->GetData());
        if (pxData->GetMode() == Asura_Message_SetMaxToSpawn::SET_VALUE) {

            m_iMaxToSpawn = pxData->GetMaxSpawnCount();

        } else {





            const int iNewMaxToSpawn = Asura_Maths::ClampToRange(pxData->GetMaxSpawnCount() + m_iMaxToSpawn, Asura_Message_SetMaxToSpawn::iMAX_TO_SPAWN_MIN, Asura_Message_SetMaxToSpawn::iMAX_TO_SPAWN_MAX);
            m_iMaxToSpawn = iNewMaxToSpawn;
        }

        if (!m_bSentOnAllDeadMessages) {



            const int iMaxToSpawn = m_iMaxToSpawn == -1 ? INT_MAX : m_iMaxToSpawn;
            const int iTotalLeftToSpawn = iMaxToSpawn - m_iTotalSpawnedCount;
            if (iTotalLeftToSpawn <= 0 && m_iInPlayCount == 0) {

                SendMessagesForEvent(ASURA_ENTITY_EVENT_ONALLDEAD);
                m_bSentOnAllDeadMessages = true;
            }
        }

        if (!m_bSentOnAllSpawnedMessages) {



            if (m_iTotalSpawnedCount >= m_iMaxToSpawn) {

                SendMessagesForEvent(ASURA_ENTITY_EVENT_ONALLSPAWNED);
                m_bSentOnAllSpawnedMessages = true;
            }
        }

        return true;
    }
    case ASURA_MSG_SPAWNER_SET_MAX_IN_PLAY:
    {

        const Asura_Message_SetMaxInPlay *pxData = static_cast<const Asura_Message_SetMaxInPlay *>(pxMessage->GetData());
        if (pxData->GetMode() == Asura_Message_SetMaxInPlay::SET_VALUE) {

            m_iMaxInPlay = pxData->GetMaxInPlay();

        } else {





            const int iNewMaxInPlay = Asura_Maths::ClampToRange(pxData->GetMaxInPlay() + m_iMaxInPlay, Asura_Message_SetMaxInPlay::iMAX_IN_PLAY_MIN, Asura_Message_SetMaxInPlay::iMAX_IN_PLAY_MAX);
            m_iMaxInPlay = iNewMaxInPlay;
        }
        return true;
    }
    case ASURA_MSG_SPAWNER_RESET_SPAWN_COUNTER:
    {

        m_iTotalSpawnedCount = 0;

        m_bSentOnAllDeadMessages = false;
        m_bSentOnAllSpawnedMessages = false;
        return true;
    }
    default:
    {

        return PARENT::HandleMessage(pxMessage);
    }
    }
}
// match: 0x00DEC510
void Asura_ServerNode_SpawnPoint::PostLoadInitialise()
{
    PARENT::PostLoadInitialise();


    for (int i = 0; i < m_iInPlayCount; ++i) {

        if (m_pxInPlayGuids[i] != 0u) {


            Asura_ServerEntity_PhysicalObject *pxSpawedPhysObj = Asura_ServerEntity_PhysicalObject::FindEntity(m_pxInPlayGuids[i]);


            ASURA_ASSERTF(pxSpawedPhysObj, "PostLoadInitialise() - can not find PhysObject from InPlayGuid %u", m_pxInPlayGuids[i]);

            if (pxSpawedPhysObj != NULL) {

                s_xSpawnedEntityList.AddToList(pxSpawedPhysObj, true);
            }
        }
    }
}
// match: 0x00DEC670
unsigned int Asura_ServerNode_SpawnPoint::GetInPlayGuid(const int iIndex) const
{
    ASURA_ASSERTF((iIndex >= 0 && iIndex < m_iInPlayCount), "GetInPlayGuid() - iIndex (%d) out of range", iIndex);
    if (iIndex < 0 || iIndex >= m_iInPlayCount) {

        return ASURA_GUID_UNREGISTERED;
    }

    return m_pxInPlayGuids[iIndex];
}
// match: 0x00DEC770
// stop: relocation CRC: ucIgnore scope 11, ours 8; three more scopes before the assert, no PDB block or line entry shows whose
bool Asura_ServerNode_SpawnPoint::CreateSpawnTypeSchemeFunctor() {


    if (m_pxSpawnTypeSchemeFunctor != NULL) { return true; }

    switch (m_iSpawnTypesScheme) {
    case Asura_ServerNode_SpawnController::ASURA_SPAWN_SCHEME_RANDOM:


        m_pxSpawnTypeSchemeFunctor = new Asura_SpawnTypeSchemeRandomFunctor();
        return true;

    case Asura_ServerNode_SpawnController::ASURA_SPAWN_SCHEME_CD_RANDOM:

        m_pxSpawnTypeSchemeFunctor = new Asura_SpawnTypeSchemeCDRandomFunctor(m_uNumSpawnTypes);
        return true;

    case Asura_ServerNode_SpawnController::ASURA_SPAWN_SCHEME_SEQUENTIAL:

        m_pxSpawnTypeSchemeFunctor = new Asura_SpawnTypeSchemeSequentialFunctor();
        return true;

    default:

        ASURA_ASSERT(false, "Unable to Create SpawnTypeScheme Functor");
        return false;
    }

}
// match: 0x00DECD50
Asura_ServerEntity_PhysicalObject *Asura_ServerNode_SpawnPoint::Spawn(const Asura_SpawnEntityCreationData &xEntityCreationData)
{
    Asura_Entity *pxSpawnedEntity = CreateEntityToSpawn(xEntityCreationData.m_pxBlueprint);
    if (pxSpawnedEntity == NULL) { return NULL; }

    pxSpawnedEntity->SetBlueprintHashID(xEntityCreationData.m_uBPHashID);
    pxSpawnedEntity->SetBlueprintTypeHashID(xEntityCreationData.m_uBPTypeHashID);

    Asura_ServerEntity_PhysicalObject *pxPhyObj = Asura_ServerEntity_PhysicalObject::FindEntity(pxSpawnedEntity->GetGuid());
    ASURA_ASSERT(pxPhyObj, "Spawn() - could not get Physical object from Asura_Entity we just spawned. You should not spawn anything that is not a PhysicalObject.");
    if (pxPhyObj == NULL) {


        pxSpawnedEntity->SetAsDestroyed();
        return NULL;
    }


    InitialiseSpawnedEntity(*pxPhyObj, xEntityCreationData);

    UpdateDataAfterSpawn(*pxPhyObj);













    return pxPhyObj;
}

// match: 0x00DECEE0
void Asura_ServerNode_SpawnPoint::PostSpawn(Asura_ServerEntity_PhysicalObject &xSpawnee, const Asura_SpawnEntityCreationData &xEntityCreationData)
{





    const unsigned int uControllerGuid = xEntityCreationData.m_pxController ? xEntityCreationData.m_pxController->GetGuid() : ASURA_GUID_UNREGISTERED;
    xSpawnee.PostSpawnInitialise(uControllerGuid, GetGuid());
    xSpawnee.PostLoadInitialise();
    SendMessagesForEvent(ASURA_ENTITY_EVENT_ONSPAWNED);
}
// match: 0x00DECFE0
Asura_Entity *Asura_ServerNode_SpawnPoint::CreateEntityToSpawn(const Asura_Blueprint *pxBlueprintToSpawn)
{

    unsigned short uClassification = static_cast<unsigned short>(pxBlueprintToSpawn->GetParameterAsUInt(0x16CA33E6, 0u));
    ASURA_ASSERTF(uClassification > 0, "CreateEntityToSpawn() The blueprint (hash:0x%x) you are trying to spawn has no Registry Classification parameter set on it. It can't spawn.", pxBlueprintToSpawn->GetHashID());
    if (uClassification > 0) {

        Asura_Entity *pxSpawnedEntity = Asura_EntityClass_Registry::CreateServerEntity(uClassification, Asura_Entity_System::GetCreatedByGameGuid());
        ASURA_ASSERTF(pxSpawnedEntity, "CreateEntityToSpawn() - Failed to create a new spawned entity from classification (%u).", uClassification);
        return pxSpawnedEntity;
    }
    return NULL;
}
// match: 0x00DED170
Asura_SpawnTypeBlueprintAndWeight *Asura_ServerNode_SpawnPoint::CreateSpawnTypeEntry()
{
    return new Asura_SpawnTypeBlueprintAndWeight();
}
// match: 0x00DED350
Asura_SpawnTypeBlueprintAndWeight **Asura_ServerNode_SpawnPoint::CreateSpawnTypeCollective(const unsigned int uEntries)
{
    return new Asura_SpawnTypeBlueprintAndWeight *[uEntries];
}
// match: 0x00DED3E0
void Asura_ServerNode_SpawnPoint::GetSpawnPosAndOri(Asura_Vector_3 &xPosition, Asura_Matrix_3x3 &xOrientation, const unsigned int uSpawnedFromController) const
{
    const Asura_ServerNode_GS2Node *pxGS2Node = Asura_ServerNode_GS2Node::FindEntity(m_uGS2NodeGuid);
    if (pxGS2Node != NULL && m_bTeleportToInitialGS2Node) {

        xPosition = pxGS2Node->GetPosition();
        pxGS2Node->GetOrientation(xOrientation);

    } else {

        xPosition = GetPosition();
        GetOrientation(xOrientation);
    }
}
// match: 0x00DED5B0
Asura_SpawnEntityCreationData *Asura_ServerNode_SpawnPoint::CreateEntityCreationData()
{
    return new Asura_SpawnEntityCreationData();
}
// match: 0x00DED660
void Asura_ServerNode_SpawnPoint::DestroyEntityCreationData(Asura_SpawnEntityCreationData *pxData)
{
    delete pxData;
}

// match: 0x00DED710
bool Asura_ServerNode_SpawnPoint::FillEntityCreationDataFromMsg(Asura_SpawnEntityCreationData &xData, const Asura_Message &xMessage)
{
    const Asura_Message_Spawn *pxSpawnMsg = static_cast<const Asura_Message_Spawn *>(xMessage.GetData());

    if (pxSpawnMsg->IsBlueprintSet()) {

        xData.m_uBPTypeHashID = pxSpawnMsg->GetBlueprintTypeHashID();
        xData.m_uBPHashID = pxSpawnMsg->GetBlueprintHashID();

        xData.m_pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(xData.m_uBPTypeHashID, xData.m_uBPHashID);
        if (xData.m_pxBlueprint == NULL) {




            ASURA_ASSERTF(false, "FillEntityCreationDataFromMsg - failed to get blueprint from (TypeHash:0x%x), (BPHash:0x%x)", xData.m_uBPTypeHashID, xData.m_uBPHashID);
            return false;
        }

        xData.m_uBTHashID = pxSpawnMsg->GetBTHash();

        if (GetVerifySpawnMessageToTypes()) {


            if (CanSpawnBPHash(xData.m_pxBlueprint)) {

                return true;
            }
            else {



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

        xData.m_uBPTypeHashID = GetSpawnType(uIndex)->m_uBPTypeHashID;
        xData.m_uBPHashID = GetSpawnType(uIndex)->m_uBPHashID;

        xData.m_pxBlueprint = Asura_Blueprint_System::GetBlueprintByHashID(xData.m_uBPTypeHashID, xData.m_uBPHashID);
        if (xData.m_pxBlueprint == NULL) {

            return false;
        }

        xData.m_uBTHashID = GetSpawnType(uIndex)->m_uBTHashID;
    }

    return true;
}

// match: 0x00DEDD00
void Asura_ServerNode_SpawnPoint::InitialiseSpawnedEntity(Asura_ServerEntity_PhysicalObject &xPhyObj, const Asura_SpawnEntityCreationData &xEntityCreationData)
{
    xPhyObj.InitFromBlueprint();


    if (xPhyObj.GetBrain()) {

        xPhyObj.GetBrain()->SetInitialGS2NodeGuid(m_uGS2NodeGuid);
        xPhyObj.GetBrain()->SetTeleportToInitialGS2Node(m_bTeleportToInitialGS2Node);


        if (xEntityCreationData.m_uBTHashID != 0u) {


            xPhyObj.GetBrain()->SetInitialBTHashID(xEntityCreationData.m_uBTHashID);
        }
    }





    const unsigned int uControllerGuid = xEntityCreationData.m_pxController ? xEntityCreationData.m_pxController->GetGuid() : ASURA_GUID_UNREGISTERED;
    Asura_Vector_3 xPosition;
    Asura_Matrix_3x3 xOrientation;
    GetSpawnPosAndOri(xPosition, xOrientation, uControllerGuid);

    xPhyObj.TeleportTo(xPosition, xOrientation, false);
}
// match: 0x00DEE020
void Asura_ServerNode_SpawnPoint::UpdateDataAfterSpawn(Asura_ServerEntity_PhysicalObject &xPhyObj)
{

    ++m_iInPlayCount;
    ++m_iTotalSpawnedCount;
    m_fLastSpawnTime = Asura_Timers::GetServerAbsoluteTime();

    ReallocateSpawneeArray(m_iInPlayCount);
    m_pxInPlayGuids[m_iInPlayCount - 1] = xPhyObj.GetGuid();


    s_xSpawnedEntityList.AddToList(&xPhyObj, true);

    if (!m_bSentOnAllSpawnedMessages && m_iTotalSpawnedCount == m_iMaxToSpawn) {

        SendMessagesForEvent(ASURA_ENTITY_EVENT_ONALLSPAWNED);
        m_bSentOnAllSpawnedMessages = true;
    }
}
// match: 0x00DEE150
bool Asura_ServerNode_SpawnPoint::CanSpawn(const bool bAllowMaxInPlayOverload) const
{
    const bool bMaxInPlayWithinBounds = bAllowMaxInPlayOverload || m_iMaxInPlay == -1 || m_iInPlayCount < m_iMaxInPlay;
    const bool bMaxToSpawnWithinBounds = m_iMaxToSpawn == -1 || m_iTotalSpawnedCount < m_iMaxToSpawn;

    return bMaxInPlayWithinBounds && bMaxToSpawnWithinBounds;
}
// match: 0x00DEE250
bool Asura_ServerNode_SpawnPoint::CanSpawnBPHash(const Asura_Blueprint *pxBlueprint) const
{

    if (m_uNumSpawnTypes == 0u) { return true; }


    for (unsigned int u = 0u; u < m_uNumSpawnTypes; ++u) {


        if (pxBlueprint->GetHashID() == m_ppxSpawnTypes[u]->m_uBPHashID || pxBlueprint->IsChildOf(m_ppxSpawnTypes[u]->m_uBPTypeHashID, m_ppxSpawnTypes[u]->m_uBPHashID, false)) {

            return true;
        }
    }
    return false;
}
// match: 0x00DEE340
Asura_Entity *Asura_ServerNode_SpawnPoint::Create(const unsigned int uGuid)
{
    return new Asura_ServerNode_SpawnPoint(AsuraEntityClass_SpawnPoint, uGuid);
}
// match: 0x00DEE3F0
void Asura_ServerNode_SpawnPoint::ReallocateSpawneeArray(const int iSize)
{
    if (iSize == 0) {

        m_iInPlayArraySize = 0;
        delete[] m_pxInPlayGuids;
        m_pxInPlayGuids = NULL;
        m_iInPlayCount = 0;
    }
    else {



        enum { ARRAY_ROUNDUP_SIZE = 4 };
        const int iRoundedUpSize = (iSize / ARRAY_ROUNDUP_SIZE) * ARRAY_ROUNDUP_SIZE + ARRAY_ROUNDUP_SIZE;
        if (iRoundedUpSize == m_iInPlayArraySize) {

            return;
        }

        unsigned int *pxNewArray = new unsigned int[iRoundedUpSize];

        if (m_pxInPlayGuids != NULL) {

            for (int i = 0; i < m_iInPlayCount && i < iRoundedUpSize; ++i) {

                pxNewArray[i] = m_pxInPlayGuids[i];
            }
        }

        m_iInPlayArraySize = iRoundedUpSize;
        delete[] m_pxInPlayGuids;
        m_pxInPlayGuids = pxNewArray;
        m_iInPlayCount = Asura_Maths::Min(m_iInPlayCount, m_iInPlayArraySize);
    }
}
// match: 0x00DEE5D0
bool Asura_ServerNode_SpawnPoint::DoesTimeAllowForSpawn() const
{
    float fTimeDiff = Asura_Timers::GetServerAbsoluteTime() - m_fLastSpawnTime;
    return fTimeDiff > m_fMinTimeBetweenSpawns;
}
// match: 0x00DEE660
bool Asura_ServerNode_SpawnPoint::IsBaseOrDerivativeOf(unsigned short usClassification) const
{
    return usClassification == AsuraEntityClass_SpawnPoint ? true : PARENT::IsBaseOrDerivativeOf(usClassification);
}
// match: 0x00DEE6E0
bool Asura_ServerNode_SpawnPoint::DoSpawnedEntityOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages)
{



    bool bIgnoreDestroyed = bSendOnDeathMessages;


    for (Asura_Hashed_List_It<Asura_ServerNode_SpawnPoint> pxSpawnPointList(GetList(), bIgnoreDestroyed); !pxSpawnPointList.Done(); pxSpawnPointList.Next()) {

        Asura_ServerNode_SpawnPoint *pxSpawnPoint = pxSpawnPointList.GetCurrent();
        if (pxSpawnPoint && pxSpawnPoint->SpawnedEntityOutOfPlay(uGuid, bSendOnDeathMessages)) {

            return true;
        }
    }
    return false;
}
// match: 0x00DEE860
bool Asura_ServerNode_SpawnPoint::SpawnedEntityOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages)
{
    for (int i = 0; i < m_iInPlayCount; ++i) {

        if (m_pxInPlayGuids[i] == uGuid) {






            m_pxInPlayGuids[i] = m_pxInPlayGuids[--m_iInPlayCount];

            HandleEntityGuidOutOfPlay(uGuid, bSendOnDeathMessages);
            return true;
        }
    }
    return false;
}
// match: 0x00DEE940
void Asura_ServerNode_SpawnPoint::HandleEntityGuidOutOfPlay(const unsigned int uGuid, bool bSendOnDeathMessages)
{

    Asura_ServerEntity_PhysicalObject *pxEntityToRemove = s_xSpawnedEntityList.FindObject(uGuid, false);
    ASURA_ASSERT(pxEntityToRemove, "HandleEntityGuidOutOfPlay() - can't find entity to remove. This is a problem.");
    if (pxEntityToRemove != NULL) {

        s_xSpawnedEntityList.RemoveFromList(pxEntityToRemove);
    }


    if (!IsEntityActive()) { return; }


    const int iMaxToSpawn = m_iMaxToSpawn == -1 ? INT_MAX : m_iMaxToSpawn;
    const int iTotalLeftToSpawn = iMaxToSpawn - m_iTotalSpawnedCount;
    if (iTotalLeftToSpawn <= 0 && m_iInPlayCount == 0) {

        ReallocateSpawneeArray(m_iMaxInPlay);
        if (bSendOnDeathMessages) {

            SendMessagesForEvent(ASURA_ENTITY_EVENT_ONDEATH);
        }
        SendMessagesForEvent(ASURA_ENTITY_EVENT_ONALLDEAD);
        m_bSentOnAllDeadMessages = true;
    }
    else {

        if (bSendOnDeathMessages) {

            SendMessagesForEvent(ASURA_ENTITY_EVENT_ONDEATH);
        }
    }
}

// match: 0x00DEEAF0
void Asura_ServerNode_SpawnPoint::DoRenderDebugInfo()
{

    for (Asura_Hashed_List_It<Asura_ServerNode_SpawnPoint> pxSpawnPointList(GetList(), true); !pxSpawnPointList.Done(); pxSpawnPointList.Next()) {

        Asura_ServerNode_SpawnPoint *pxSpawnPoint = pxSpawnPointList.GetCurrent();
        if (pxSpawnPoint && !pxSpawnPoint->GetLinkedFromContoller() && pxSpawnPoint->IsEntityActive()) {

            pxSpawnPoint->RenderSpawnPointDebugInfo(0xFFFFFFFF);
        }
    }
}
// match: 0x00DEEC60
void Asura_ServerNode_SpawnPoint::RenderSpawnPointDebugInfo(const unsigned int uColour)
{

    RenderDebugInfo();

    if (!DebugTextPosOnScreen()) { return; }


    int iFormat = 12296;


    Asura_Font_System::Print(GetDebugTextPos().x, GetDebugTextPos().y, 0.75f, uColour, iFormat, "GUID (%u)", GetGuid());
    GetDebugTextPos().y += Asura_Font_System::GetFontHeight();


    Asura_Font_System::Print(GetDebugTextPos().x, GetDebugTextPos().y, 0.75f, uColour, iFormat, "InPlay (%d) : MaxInPlay (%d)", m_iInPlayCount, m_iMaxInPlay);
    GetDebugTextPos().y += Asura_Font_System::GetFontHeight();


    Asura_Font_System::Print(GetDebugTextPos().x, GetDebugTextPos().y, 0.75f, uColour, iFormat, "TotalSpawned (%d) : MaxToSpawn (%d)", m_iTotalSpawnedCount, m_iMaxToSpawn);
    GetDebugTextPos().y += Asura_Font_System::GetFontHeight();


    Asura_Font_System::Print(GetDebugTextPos().x, GetDebugTextPos().y, 0.75f, uColour, iFormat, "Time Between Spawns (%0.2f)", m_fMinTimeBetweenSpawns);
    GetDebugTextPos().y += Asura_Font_System::GetFontHeight();

}













// match: 0x00DEEF20
bool Asura_ServerNode_SpawnPoint::GetProperty(const unsigned int uProperty, Asura_Any_Type &xValue, const Asura_Any_Type &xAdditionalData) const
{
    if (uProperty == 0x4C84F67A) {

        xValue = m_iInPlayCount;
        return true;
    }
    else if (uProperty == 0x6AE47A44) {

        xValue = m_iTotalSpawnedCount;
        return true;
    }
    else {

        return PARENT::GetProperty(uProperty, xValue, xAdditionalData);
    }
}

// match: 0x00DEEFD0
void Asura_ServerNode_SpawnPoint::EnumerateProperties(Asura_Ent_Prop_Enumerator &xEnumerator) const
{
    PARENT::EnumerateProperties(xEnumerator);



    xEnumerator.Enumerate(0x4C84F67A, m_iInPlayCount, 3u, 1u, "Num In Play", "The number of spawned entities currently in play.");


    xEnumerator.Enumerate(0x6AE47A44, m_iTotalSpawnedCount, 3u, 1u, "Total Num Spawned", "The total number of entities this object has spawned.");
}
