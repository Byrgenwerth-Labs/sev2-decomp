#include "Network/Online/API/LAN/Asura_LAN_Chat.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Core/Asura_ClassFactory.h"





















// data: 0x01BCF594
static Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_Chat_System> g_xAsura_AbstractClassFactory_Registration28;








// match: 0x010C34F0
void Asura_LAN_Chat_System::API_Initialise()
{
    Asura_Chat_Text_Data::SetMagicNumber(61456);
    Asura_NetTransport_System::Initialise();
}

// match: 0x010C3550
void Asura_LAN_Chat_System::API_Shutdown()
{
    Asura_Chat_Text_Data::SetMagicNumber(0);
    Asura_NetTransport_System::Shutdown();
}







// match: 0x010C35B0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_LAN_Chat_System::API_Update()
{

    s_xOutgoingData.PrepareForSend();







    if (s_bSendingOutgoingData && (Asura_Lobby_System::IsHostingDedicatedServer() || Asura_Lobby_System::IsConnectedToDedicatedServer())) {

        unsigned short usDataSize = static_cast<unsigned short>(Asura_Maths::ClampToRange<int>(s_xOutgoingData.GetSize(), 0, 65535));
        ASURA_ASSERT(static_cast<int>(usDataSize) == s_xOutgoingData.GetSize(), "Out of range");
        if (!Asura_Lobby_System::SendTextChatData(&s_xOutgoingData, usDataSize)) {

            ASURA_ASSERT(Asura_Lobby_System::IsHostingDedicatedServer(), "Error echoing chat text to server");
            ASURA_ASSERT(!Asura_Lobby_System::IsHostingDedicatedServer(), "Error sending chat text to clients");
        }
    }

    if (s_pxLobby != NULL && Asura_Lobby_System::GetState() != ASURA_LOBBY_STATE_INVALID && s_bSendingOutgoingData) {

        const unsigned int uLocalPlayerBitFlagIndex = GetLocalPlayerMuteFlagsBitIndex();

        unsigned char ucActiveTextChannelMask = static_cast<unsigned char>(1 << GetLocalPlayersActiveChannel(ASURA_CHAT_TEXT));
        for (unsigned int u = 0; u < s_pxLobby->GetNumPlayers(); ++u) {

            const Asura_Lobby_Player &xPlayerData = s_pxLobby->GetPlayerByIndex(u);
            if (Asura_NetworkUtilities::IsLocalPlayerID(xPlayerData.GetPlayerID())) {

                continue;
            }

            if (xPlayerData.GetChatData().GetMuteFlags().GetFlag(uLocalPlayerBitFlagIndex)) {

                continue;
            }

            if (xPlayerData.GetChatData().GetChannels(ASURA_CHAT_TEXT) & ucActiveTextChannelMask) {

                const unsigned short usPort = xPlayerData.GetPlatformData().m_xLANData.m_usPort;
                Asura_NetAddress xAddress;
                xAddress = xPlayerData.GetPlatformData().m_xLANData.m_uAddress;
                Asura_NetTransport_System::SendMessageToAddressAndPort(&s_xOutgoingData, s_xOutgoingData.GetSize(), xAddress, usPort, false);
            }
        }
    }

    ClearOutgoingData(true);
}

// match: 0x010C3A40
void Asura_LAN_Chat_System::API_AddPlayer(const Asura_NetPlayerID &xPlayerID)
{
}

// match: 0x010C3A80
void Asura_LAN_Chat_System::API_RemovePlayer(const Asura_NetPlayerID &xPlayerID)
{
}

// match: 0x010C3AC0
bool Asura_LAN_Chat_System::API_IsPlayerTalking(const Asura_NetPlayerID &xPlayerID)
{
    return false;
}

// match: 0x010C3B00
bool Asura_LAN_Chat_System::API_IsMicrophoneAttached()
{
    return false;
}
