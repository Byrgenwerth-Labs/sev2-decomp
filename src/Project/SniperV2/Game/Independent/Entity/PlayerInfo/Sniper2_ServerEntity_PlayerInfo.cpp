




























#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Messages.h"
#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Stats.h"
#include "Core/Sniper2_Game_Core.h"
#include "Entity/Sniper2_Messages.h"
#include "Entity/Sniper2_StaticMessage_Classes.h"
#include "Network/Asura_Network.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Inventory/Items/Weapons/Sniper2_InventoryWeapon_RangedWeapon.h"
// data: 0x01A366AC
unsigned int Sniper2_ServerEntity_PlayerInfo::s_uActionRequestFrom = 999u;
// data: 0x01E65F8C
bool Sniper2_ServerEntity_PlayerInfo::s_bActionRequested = false;

// data: 0x01E65FA8
Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo> Sniper2_ServerEntity_PlayerInfo::s_xList(4, false); // dynamic initializer 0x018ED660


// match: 0x01628A10
// Sniper2_ServerEntity_PlayerInfo::Sniper2_ServerEntity_PlayerInfo
Sniper2_ServerEntity_PlayerInfo::Sniper2_ServerEntity_PlayerInfo(unsigned short usClassification, unsigned int uGuid, Sniper2_PlayerInfo_Stats &xStats, bool bIsAI)
    : Asura_ServerEntity_ActorController(usClassification, uGuid), m_xStats(xStats), m_bAllowToRespawn(true), m_bIsAI(bIsAI), m_bIsPaused(false), m_bRequestResume(false)
{
    SetCanBeFrozen(false);
    Sniper2_ServerEntity_PlayerInfo::s_xList.AddToList(this, true);
}
// pdbx: overlap: the first line entry of Sniper2_ServerEntity_PlayerInfo::~Sniper2_ServerEntity_PlayerInfo is line 58, but line 55 is the first free one
// match: 0x01628B90
// Sniper2_ServerEntity_PlayerInfo::~Sniper2_ServerEntity_PlayerInfo
Sniper2_ServerEntity_PlayerInfo::~Sniper2_ServerEntity_PlayerInfo()
{
    Sniper2_ServerEntity_PlayerInfo::s_xList.RemoveFromList(this);
} // pdbx: the closing brace's line entry is line 60
// pdbx: overlap: the first line entry of Sniper2_ServerEntity_PlayerInfo::HandleMessage is line 63, but line 62 is the first free one
// match: 0x01628C10
// Sniper2_ServerEntity_PlayerInfo::HandleMessage
bool Sniper2_ServerEntity_PlayerInfo::HandleMessage(const Asura_Message *pxMessage)
{
    if (pxMessage == NULL) {
        return false;
    }

    switch (pxMessage->GetMsgID()) {
    case ASURA_MSG_DESTRUCT:
        PARENT::HandleMessage(pxMessage);
        SetThisAndClientsAsDestroyed();
        return true;

    case ASURA_MSG_CLIENT_REQUESTCREATEMSG:
        MakeCreateMessage(pxMessage->GetFromGuid(), false);
        return true;

    case SNIPER2_MSGID_FORCE_STATE:
    {
        const Sniper2_Message_ForceState *pxData = static_cast<const Sniper2_Message_ForceState *>(pxMessage->GetData());
        if (pxData != NULL && pxData->IsInstantTransition()) {
            Asura_Network::Forward(pxMessage, GetPuppetGuid(), GetGuid(), true, true);
        } else {
            Asura_Network::Forward(pxMessage, 3u, pxMessage->GetToGuid(), true, true);
        }
        return true;
    }

    case SNIPER2_MSGID_START_MATCH:
        Asura_Network::Forward(pxMessage, 11u, pxMessage->GetToGuid(), true, true);
        return true;

    case SNIPER2_MSGID_CONVERT_PLAYER_TO_AI:
    case SNIPER2_MSGID_CONVERT_AI_TO_PLAYER:
        Asura_Network::Forward(pxMessage, GetPuppetGuid(), 999u, false, true);
        return true;

    case ASURA_MSG_TRIGGER_REWARD_EVENT:
        Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
        return true;

    case SNIPER2_MSGID_ACTION_QUERY:
        if (!s_bActionRequested) {
            Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
            s_uActionRequestFrom = pxMessage->From;
            s_bActionRequested = true;
        }
        return true;

    case SNIPER2_MSGID_ACTION_RESPONSE:
        Asura_Network::Forward(pxMessage, 2u, GetGuid(), false, true);
        return true;

    case SNIPER2_MSGID_DISABLECONTROLS:
    case SNIPER2_MSGID_ENABLECONTROLS:
    case SNIPER2_MSGID_LOCKZOOM:
    case SNIPER2_MSGID_UNLOCKZOOM:
    case SNIPER2_MSGID_GIVEWEAPON:
        Asura_Network::Forward(pxMessage, 2u, GetPuppetGuid(), false, true);
        return true;

    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT:
    case SNIPER2_MSGID_ENTITYDAMAGE_APPLY_TO_ENVIRONMENT_COMPRESSED:
        Asura_Network::Forward(pxMessage, 11u, GetGuid(), false, true);
        return true;

    default:
        break;
    }

    return PARENT::HandleMessage(pxMessage);
}































// match: 0x01628FC0
void Sniper2_ServerEntity_PlayerInfo::ChangePuppetGuid(unsigned int uGuid)
{
    if (GetPuppetGuid() == uGuid) {
        return;
    }

    if (GetPuppetGuid() != 999u) {
        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(GetPuppetGuid());
        if (pxActor != NULL) {





            ASURA_ASSERT(pxActor->GetPlayerInfoGuid() == GetGuid(), "Attached actor mismatch. Message ordering problem?");
            pxActor->DisconnectPlayer();
        }
    }

    Asura_ServerEntity_ActorController::ChangePuppetGuid(uGuid);

    if (GetPuppetGuid() != 999u) {
        Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(GetPuppetGuid());


        ASURA_ASSERT(pxActor, "Setting attached actor to non-existent entity, should never happen on the server.");
        pxActor->MakePlayer(GetGuid());
    }
}
// pdbx: overlap: the first line entry of Sniper2_ServerEntity_PlayerInfo::IsPlayerAlive is line 201, but line 202 is the first free one
// match: 0x016291A0
// Sniper2_ServerEntity_PlayerInfo::IsPlayerAlive
bool Sniper2_ServerEntity_PlayerInfo::IsPlayerAlive() const
{
    if (GetPuppetGuid() == 999u) {
        return false;
    }

    Sniper2_ServerEntity_Actor *pxPuppet = GetPuppet();
    if (pxPuppet == NULL) {
        return false;
    } else {
        return !pxPuppet->IsDead();
    }
}



// match: 0x01629240
void Sniper2_ServerEntity_PlayerInfo::SetPlayerSlot(PlayerSlot ePlayerSlot)
{
    m_xStats.SetPlayerSlot(ePlayerSlot);
}
// match: 0x016292A0
PlayerSlot Sniper2_ServerEntity_PlayerInfo::GetPlayerSlot() const
{
    return m_xStats.GetPlayerSlot();
}
// match: 0x01629340
void Sniper2_ServerEntity_PlayerInfo::SetMultiplayerTeam(Sniper2_Settings::Team eMultiplayerTeam)
{
    m_xStats.SetMultiplayerTeam(eMultiplayerTeam);
}
// match: 0x016293A0
Sniper2_Settings::Team Sniper2_ServerEntity_PlayerInfo::GetMultiplayerTeam() const
{
    return m_xStats.GetMultiplayerTeam();
}
// match: 0x01629400
void Sniper2_ServerEntity_PlayerInfo::MakeClientUpdateMessage()
{
    Sniper2_Message_PlayerInfo_ClientUpdate xMsgData;
    Asura_Message *pxMessage;
    FillUpdateData(xMsgData);
    pxMessage = Asura_Network::CreateMessage(152, 8u, GetClassification(), &xMsgData);
    if (pxMessage != NULL) {
        Send(pxMessage, 2u);
    }
}

// match: 0x016294E0
void Sniper2_ServerEntity_PlayerInfo::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    unsigned int uVersion;
    uVersion = 3u;
    xStream << uVersion;
    Asura_ServerEntity_ActorController::WriteToChunkStream(xStream);
    m_xStats.WriteToChunkStream(xStream);
    m_xActorLoadout.WriteToChunkStream(xStream);
}



// match: 0x01629580
void Sniper2_ServerEntity_PlayerInfo::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    ASURA_ASSERT(uVersion <= uCURRENT_CHUNK_VERSION, "Invalid player info chunk version.");
    Asura_ServerEntity_ActorController::ReadFromChunkStream(xStream);
    if (uVersion == 1u) {
        unsigned int uJunkData;
        xStream >> uJunkData;
    }
    m_xStats.ReadFromChunkStream(xStream);
    if (uVersion >= 3u) {
        m_xActorLoadout.ReadFromChunkStream(xStream);
    }
}







// pdbx: overlap: the first line entry of Sniper2_ServerEntity_PlayerInfo::Update is line 289, but line 296 is the first free one
// match: 0x016296E0
// Sniper2_ServerEntity_PlayerInfo::Update
void Sniper2_ServerEntity_PlayerInfo::Update()
{
    const Sniper2_ServerEntity_Actor *pxPuppet;
    pxPuppet = Sniper2_ServerEntity_Actor::FindEntity(GetPuppetGuid());




}












// match: 0x01629740
void Sniper2_ServerEntity_PlayerInfo::MakeCreateMessage(unsigned int uRequestingClient, bool bSendGuaranteed)
{
    Asura_Message *pxMessage = NULL;
    Sniper2_Message_PlayerInfo_ClientCreate xMsgData;
    FillCreateData(xMsgData);
    pxMessage = Asura_Network::CreateMessage(153, 80u, GetClassification(), &xMsgData);
    if (pxMessage != NULL) {
        pxMessage->SetToGuid(2u);
        pxMessage->SetFromGuid(GetGuid());
        if (bSendGuaranteed) {
            pxMessage->UseGuaranteedDelivery();
        }
        Asura_Network::SendToSpecificMachine(pxMessage, uRequestingClient, true);
    }
}





// match: 0x01629880
Sniper2_ServerEntity_PlayerInfo *Sniper2_ServerEntity_PlayerInfo::Create(const unsigned int uGuid, Sniper2_PlayerInfo_Stats &xStats, bool bIsAI)
{
    return new Sniper2_ServerEntity_PlayerInfo(32778, uGuid, xStats, bIsAI);
}
// match: 0x01629940
Asura_Entity *Sniper2_ServerEntity_PlayerInfo::Create(const unsigned int uGuid)
{
    if (!Sniper2_Game_Core::GetPlayerInfoStatsList())
    {
        ASURA_ASSERT(false, "The Sniper2_PlayerInfo_Stats list has not been created in Sniper2_Game_Core");
        return NULL;
    }


    if (!Sniper2_Game_Core::GetPlayerInfoStatsList()->FindObject(uGuid, true))
    {
        Sniper2_PlayerInfo_Stats *pxStats = new Sniper2_PlayerInfo_Stats(uGuid);
        Sniper2_Game_Core::GetPlayerInfoStatsList()->AddToList(pxStats, true);
    }

    Sniper2_PlayerInfo_Stats *pxStats = Sniper2_Game_Core::GetPlayerInfoStatsList()->FindObject(uGuid, true);
    if (pxStats != NULL)
    {
        Sniper2_ServerEntity_PlayerInfo *pxServer = Sniper2_ServerEntity_PlayerInfo::Create(uGuid, *pxStats, false);
        if (pxServer != NULL)
        {
            return pxServer;
        }

        ASURA_ASSERTF(pxServer, "Failed to create player with GUID %d.", uGuid);
        Asura_Network::RemovePlayer(uGuid, ASURA_NDR_SERVERFULL);
    }



    ASURA_ASSERT(pxStats, "Sniper2_ServerEntity_PlayerInfo::Create(...) can't find stat for server player info!");
    return NULL;
}

// match: 0x01629BD0
void Sniper2_ServerEntity_PlayerInfo::ResetMultiplayerInfoForAllPlayers()
{
    Asura_Hashed_List_It<Sniper2_ServerEntity_PlayerInfo> xPlayerInfoIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);

    while (!xPlayerInfoIt.Done()) {
        Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xPlayerInfoIt.GetCurrent();
        ASURA_ASSERT(pxPlayerInfo, "Invalid player info pointer when resetting the scores");
        if (pxPlayerInfo != NULL) {
            pxPlayerInfo->SetAllowToRespawn(true);
        }
        xPlayerInfoIt.Next();
    }
}




// match: 0x01629D60
bool Sniper2_ServerEntity_PlayerInfo::IsPlayer(unsigned int uGuid)
{
    if (Sniper2_ServerEntity_PlayerInfo::FindEntity(uGuid)) {
        return true;
    }
    Asura_Hashed_List_It<Sniper2_ServerEntity_PlayerInfo> xPlayerInfoIt(Sniper2_ServerEntity_PlayerInfo::GetList(), true);
    while (!xPlayerInfoIt.Done()) {
        Sniper2_ServerEntity_PlayerInfo *pxPlayerInfo = xPlayerInfoIt.GetCurrent();
        if (pxPlayerInfo != NULL && pxPlayerInfo->GetPuppetGuid() == uGuid) {
            return true;
        }
        xPlayerInfoIt.Next();
    }
    return false;
}



// pdbx: overlap: the first line entry of Sniper2_ServerEntity_PlayerInfo::FillUpdateData is line 411, but line 411 is the first free one
// match: 0x01629E90
// Sniper2_ServerEntity_PlayerInfo::FillUpdateData
void Sniper2_ServerEntity_PlayerInfo::FillUpdateData(Sniper2_Message_PlayerInfo_ClientUpdate &xData) const
{
    xData.AsuraActorController_WriteToMessage(this);
    xData.SetAllowToRespawn(GetAllowToRespawn());
    xData.SetPlayerPaused(IsPaused());
    xData.SetHasCheckpoint(Sniper2_Game_Core::DoesCheckPointSaveExist());
} // pdbx: the closing brace's line entry is line 419

// pdbx: overlap: the first line entry of Sniper2_ServerEntity_PlayerInfo::FillCreateData is line 422, but line 421 is the first free one
// match: 0x0162A110
// Sniper2_ServerEntity_PlayerInfo::FillCreateData
void Sniper2_ServerEntity_PlayerInfo::FillCreateData(Sniper2_Message_PlayerInfo_ClientCreate &xData) const
{
    FillUpdateData(xData);
    xData.Fill(this);
} // pdbx: the closing brace's line entry is line 425
// match: 0x0162A180
bool Sniper2_ServerEntity_PlayerInfo::ShouldForwardMessageToPuppet(const Asura_Message *pxMessage) const
{
    switch (pxMessage->GetMsgID()) {
    default:
        return PARENT::ShouldForwardMessageToPuppet(pxMessage);

    case ASURA_MSG_DESTRUCT:
    case ASURA_MSG_HIDE:
    case ASURA_MSG_UNHIDE:
    case ASURA_MSG_CLIENT_REQUESTCREATEMSG:
    case ASURA_MSG_MOVE_START:
    case ASURA_MSG_MOVE_ABORT:
    case ASURA_MSG_MOVE_FINISHED:
    case SNIPER2_MSGID_PLAYERCOMMANDS:
    case SNIPER2_MSGID_PLAYERCOMMANDS_COMPRESSED:
    case SNIPER2_MSGID_CREATE_GENERICPROJECTILE:
    case SNIPER2_MSGID_LAUNCH_PROJECTILE:
    case SNIPER2_MSGID_PHYSICS_REORIENTATION_RESET:
    case SNIPER2_MSGID_ITEM_BEGIN_USING:
    case SNIPER2_MSGID_ITEM_BEGIN_IDLING:
    case SNIPER2_MSGID_INVENTORY_ITEM_RELOAD:
    case SNIPER2_MSGID_INVENTORY_RESTORE_HEALTH:
    case SNIPER2_MSGID_ENTITYDAMAGE_REQUEST_VICTIM:
    case SNIPER2_MSGID_ENTITYDAMAGE_REQUEST_VICTIM_COMPRESSED:
    case SNIPER2_MSGID_INVENTORY_CREATE_TRAP:
        return true;
    }
}

// pdbx: globals the PDB places in Sniper2_ServerEntity_PlayerInfo.obj (their lines are not recorded):
//   0x019EDF24  const unsigned int uASURA_MAX_NUM_CONTAINER_INPUTS;
//   0x019EDF28  const float fASURA_PFX_PHYSICS_FRAMERATE;
//   0x019EDF2C  const float LargeFloat;
//   0x019EDF30  const float Pi;
//   0x019EDF34  const float fSQRT_2;
//   0x01A36658  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_INITIAL;
//   0x01A3665C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_ANGLE_FINAL;
//   0x01A36660  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_INITIAL;
//   0x01A36664  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_OFFSET_FINAL;
//   0x01A36668  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_INITIAL;
//   0x01A3666C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_FOV_FINAL;
//   0x01A36670  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_LOOKATBULLET;
//   0x01A36674  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TRACKBULLET;
//   0x01A36678  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_PREHIT;
//   0x01A3667C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_INTERNAL;
//   0x01A36680  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_TIMESCALE_POSTEXIT;
//   0x01A36684  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_DURATION;
//   0x01A36688  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_IMPACTTIME;
//   0x01A3668C  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_EXITTIME;
//   0x01A36690  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_CAMERA;
//   0x01A36694  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_TIMESCALE;
//   0x01A36698  const char *szSNIPER2_BP_PARAMEXT_BCPHASE_HITMULTIVIC_INHERIT_DURATION;
//   0x01A3669C  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MAXSCORE;
//   0x01A366A0  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_MINSCORE;
//   0x01A366A4  const char *szSNIPER2_BP_PARAMEXT_BCSEQUENCE_WEIGHT;
//   0x01A366A8  float dbg_fOverLoadTimeout;
//   0x01A366AC  unsigned int Sniper2_ServerEntity_PlayerInfo::s_uActionRequestFrom;
//   0x01E65F8C  bool Sniper2_ServerEntity_PlayerInfo::s_bActionRequested;
//   0x01E65F94  unsigned char ucIgnore;
//   0x01E65F95  unsigned char ucIgnore;
//   0x01E65F98  const float Deg90;
//   0x01E65F9C  const float fONE_OVER_SQRT_2;
//   0x01E65FA0  const float fSNIPER2_KNOWLEDGE_INVALID_TIMER;
//   0x01E65FA4  const float fASURA_PFX_PHYSICS_TIMESLICE;

// pdbx: functions the PDB places in Sniper2_ServerEntity_PlayerInfo.obj whose lines are in other files (or that have none):
//   0x018ED6C0  `dynamic initializer for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  c:\sourcecode\asura_root\asura\independent\collections\asura_pair.h:82
//   0x0162A6A0  Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo>::Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:69
//   0x0162A800  Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo>::~Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo>  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:84
//   0x0162A960  Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo>::Clear  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:100
//   0x0162A320  Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo>::AddToList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:121
//   0x0162A570  Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo>::RemoveFromListIfPresent  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:144
//   0x0162A4B0  Asura_Hashed_List<Sniper2_ServerEntity_PlayerInfo>::RemoveFromList  c:\sourcecode\asura_root\asura\independent\core\asura_hashedlist.h:186
//   0x018ED520  Asura_Maths::`dynamic initializer for 'Deg90''  c:\sourcecode\asura_root\asura\independent\core\asura_maths.h:162
//   0x018ED610  `dynamic initializer for 'fASURA_PFX_PHYSICS_TIMESLICE''  c:\sourcecode\asura_root\asura\independent\specialfx\pfx\asura_pfx_enums.h:74
//   0x018ED570  `dynamic initializer for 'fONE_OVER_SQRT_2''  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:1347
//   0x018ED5C0  `dynamic initializer for 'fSNIPER2_KNOWLEDGE_INVALID_TIMER''  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:30
//   0x01629FB0  Sniper2_Game_Core::DoesCheckPointSaveExist  c:\sourcecode\asura_root\project\sniperv2\game\independent\core\sniper2_game_core.h:98
//   0x01629FF0  Sniper2_Message_PlayerInfo_ClientUpdate::SetAllowToRespawn  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\playerinfo\sniper2_playerinfo_messages.h:37
//   0x0162A050  Sniper2_Message_PlayerInfo_ClientUpdate::SetPlayerPaused  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\playerinfo\sniper2_playerinfo_messages.h:40
//   0x0162A0B0  Sniper2_Message_PlayerInfo_ClientUpdate::SetHasCheckpoint  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\playerinfo\sniper2_playerinfo_messages.h:41
//   0x01629300  Sniper2_PlayerInfo_Stats::GetPlayerSlot  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\playerinfo\sniper2_playerinfo_stats.h:94
//   0x01629F30  Sniper2_ServerEntity_PlayerInfo::IsPaused  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\playerinfo\sniper2_serverentity_playerinfo.h:58
//   0x01629D10  Sniper2_ServerEntity_PlayerInfo::SetAllowToRespawn  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\playerinfo\sniper2_serverentity_playerinfo.h:77
//   0x01629F70  Sniper2_ServerEntity_PlayerInfo::GetAllowToRespawn  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\playerinfo\sniper2_serverentity_playerinfo.h:78
//   0x01628AE0  Sniper2_ServerEntity_PlayerInfo::GetHasCreateMessage  c:\sourcecode\asura_root\project\sniperv2\game\independent\entity\playerinfo\sniper2_serverentity_playerinfo.h:90
//   0x01628B20  Sniper2_ServerEntity_PlayerInfo::`scalar deleting destructor'  (no line entries)
//   0x0190F710  `dynamic atexit destructor for 'Sniper2_ServerEntity_PlayerInfo::s_xList''  (no line entries)
//   0x0190F760  `dynamic atexit destructor for 'Asura_AStarSearch<Sniper2_ServerEntity_TacticalNode,Sniper2_TacticalAStar_GenerateNodeHash>::s_xAStarNodeMempool''  (no line entries)
