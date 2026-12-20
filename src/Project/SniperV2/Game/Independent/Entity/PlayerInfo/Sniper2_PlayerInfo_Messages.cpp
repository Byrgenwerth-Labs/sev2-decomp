#include "Entity/PlayerInfo/Sniper2_PlayerInfo_Messages.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/PlayerInfo/Sniper2_ClientEntity_PlayerInfo.h"
#include "Network/Asura_NetMsg.h"
#include "Network/Online/Asura_Lobby.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "SpecialFX/Pfx/Asura_PFX_Enums.h"
#include "Core/Sniper2_TacticalNavigation.h"
#include "Entity/Locations/TacticalNode/Sniper2_ServerEntity_TacticalNode.h"

// data: 0x01A36590
static float dbg_fOverLoadTimeout = 3.0f;














// match: 0x016279B0
// Sniper2_Message_PlayerInfo_ClientUpdate::RegisterFields
bool Sniper2_Message_PlayerInfo_ClientUpdate::RegisterFields(unsigned short usMsgID, unsigned short usEntityClassification)
{

    if (usMsgID == 152) {

        ASURA_ASSERT(!Asura_NetMsg::FindNetMsgObject(usMsgID, usEntityClassification), "already exists");

        Asura_NetMsg *pxNetMsg = new Asura_NetMsg(usMsgID, usEntityClassification, Sniper2_Message_PlayerInfo_ClientUpdate::GetNumFields(), 8);
        Sniper2_Message_PlayerInfo_ClientUpdate::RegisterFields(pxNetMsg);
        pxNetMsg->EndRegistration();
        return true;
    }

    return false;
}
// match: 0x01627B60
void Sniper2_Message_PlayerInfo_ClientUpdate::RegisterFields(Asura_NetMsg *pxNetMsg)
{
    Asura_Msg_ActorController_ClientUpdate::RegisterFields(pxNetMsg);

    Sniper2_Message_PlayerInfo_ClientUpdate xDummy;
    pxNetMsg->RegisterBitfieldFieldBits("m_uPlayerInfoFlags", Asura_FieldType_uint_Bitfield, static_cast<char *>(static_cast<void *>(&xDummy.m_uPlayerInfoFlags)) - static_cast<char *>(static_cast<void *>(&xDummy)), 32, 3, 0, Asura_Threshold_AnyChange, NULL);
}
// match: 0x01627C20
// Sniper2_Message_PlayerInfo_ClientCreate::Fill
void Sniper2_Message_PlayerInfo_ClientCreate::Fill(const Sniper2_ServerEntity_PlayerInfo *pxEntity)
{
    const Asura_Lobby *pxLobby;

    pxLobby = Asura_Lobby_System::GetLobby();
    if (pxLobby != NULL) {
        Asura_Lobby_Player *pxPlayer;
        pxPlayer = pxLobby->FindPlayer(pxEntity->GetGuid());
        if (pxPlayer != NULL) {
            const wchar_t *pwcCurrentPlayerName;
            pwcCurrentPlayerName = pxPlayer->GetName();

            Asura_StringUtil::Copy(m_awcPlayerName, pwcCurrentPlayerName, 32u);

        } else {

            if (pxEntity->IsAI()) {

                Asura_PrintfToBfr(m_awcPlayerName, L"BOT %d", 32u, true, pxEntity->GetGuid());
            }
        }
    }




    m_uMultiPlayerTeam = pxEntity->GetMultiplayerTeam();
    m_uPlayerSlot = pxEntity->GetPlayerSlot();
}
// match: 0x01627D70
// Sniper2_Message_PlayerInfo_ClientCreate::Extract
void Sniper2_Message_PlayerInfo_ClientCreate::Extract(Sniper2_ClientEntity_PlayerInfo *pxEntity) const
{
    pxEntity->InitialisePlayerData(m_awcPlayerName);

    pxEntity->SetMultiplayerTeam(static_cast<Sniper2_Settings::Team>(m_uMultiPlayerTeam));
    pxEntity->SetPlayerSlot(static_cast<PlayerSlot>(m_uPlayerSlot));
}
