#include "Network/Steamworks/Asura_PC_SteamworksConfig.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Network/Asura_Platform_NetSocket.h"
#include "Network/Asura_NetLinkManager.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_String.h"

// data: 0x01E61820
Asura_NetAddress Asura_PC_SteamworksConfig::s_xAddress;
// data: 0x01E61830
bool Asura_PC_SteamworksConfig::s_bWasConfigured = false;
// data: 0x01E61831
bool Asura_PC_SteamworksConfig::s_bIsServer = false;
// data: 0x01E61832
bool Asura_PC_SteamworksConfig::s_bJoiningLobby = false;
// data: 0x01E61833
bool Asura_PC_SteamworksConfig::s_bJoiningServer = false;
// data: 0x01E61834
unsigned short Asura_PC_SteamworksConfig::s_usPort = 0;
// data: 0x01E61838
char *Asura_PC_SteamworksConfig::s_szPassword = NULL;












// match: 0x0140C540
static bool Cmd_ConnectToServer(const wchar_t *wszArg, bool bIgnore, bool bIgnore2)
{
    char szBuffer[64];
    Asura_StringUtil::UTF16ToUTF8(wszArg, szBuffer, sizeof(szBuffer));
    Asura_PC_SteamworksConfig::SetClient(szBuffer);
    return true;
}

// match: 0x0140C490
void Asura_PC_SteamworksConfig::RegisterConsoleCmds()
{
    Asura_CommandConsole_Restrictions xRestrictions(1);
    Asura_CommandConsole::AddCmd(L"connect", Cmd_ConnectToServer);
}

// match: 0x0140C600
bool Asura_PC_SteamworksConfig::SetServer(const char *szConfig)
{
    bool bResult = Asura_PC_Steamworks::GetAddressFromString(szConfig, &s_xAddress, &s_usPort);

    if (bResult) {
        s_bJoiningLobby = false;
        s_bIsServer = true;
        s_bWasConfigured = true;
        s_bJoiningServer = false;
        Asura_NetLinkManager::SetInvitationPending(0);
    }

    return bResult;
}

// match: 0x0140C6A0
bool Asura_PC_SteamworksConfig::SetClient(const char *szConfig)
{
    bool bResult = Asura_PC_Steamworks::GetAddressFromString(szConfig, &s_xAddress, &s_usPort);

    if (bResult) {
        s_bJoiningLobby = false;
        s_bJoiningServer = true;
        s_bIsServer = false;
        s_bWasConfigured = true;
        Asura_NetLinkManager::SetInvitationPending(0);
    }

    return bResult;
}

// match: 0x0140C740
bool Asura_PC_SteamworksConfig::SetLobby(const char *szConfig)
{
    unsigned __int64 ulLobbyID = 0;

    if (Asura_StringUtil::GetIntegralValue<unsigned __int64>(szConfig, &ulLobbyID, false)) {
        s_xAddress.m_uSteamID = ulLobbyID;
        s_bJoiningLobby = true;
        s_bIsServer = false;
        s_bJoiningServer = false;
        s_bWasConfigured = true;
        Asura_NetLinkManager::SetInvitationPending(0);
        return true;
    }

    return false;
}

// match: 0x0140C840
bool Asura_PC_SteamworksConfig::SetLobby(CSteamID xLobby)
{
    if (IsConfigured()) {
        return false;
    }

    s_xAddress.m_uSteamID = xLobby.ConvertToUint64();
    s_bJoiningLobby = true;
    s_bIsServer = false;
    s_bWasConfigured = true;
    s_bJoiningServer = false;
    Asura_NetLinkManager::SetInvitationPending(0);
    return true;
}
// match: 0x0140C8E0
bool Asura_PC_SteamworksConfig::IsServer()
{
    ASURA_ASSERT(s_bWasConfigured, "Steamworks was not configured");
    return s_bIsServer;
}

// match: 0x0140C990
bool Asura_PC_SteamworksConfig::IsConfigured() { return s_bWasConfigured; }
// match: 0x0140C9D0
bool Asura_PC_SteamworksConfig::IsJoiningLobby() { return s_bJoiningLobby; }
// match: 0x0140CA10
bool Asura_PC_SteamworksConfig::IsJoiningServer() { return s_bJoiningServer; }








// match: 0x0140CA50
Asura_NetAddress Asura_PC_SteamworksConfig::GetAddress()
{
    ASURA_ASSERT(s_bWasConfigured, "Steamworks was not configured");
    return s_xAddress;
}
// match: 0x0140CB30
unsigned short Asura_PC_SteamworksConfig::GetPort()
{
    ASURA_ASSERT(s_bWasConfigured, "Steamworks was not configured");
    return s_usPort;
}
// match: 0x0140CBE0
void Asura_PC_SteamworksConfig::ClearConfig()
{
    s_bWasConfigured = false;
    delete[] s_szPassword;
}
// match: 0x0140CC50
bool Asura_PC_SteamworksConfig::SetPassword(const char *szPass)
{
    delete[] s_szPassword;
    s_szPassword = Asura_StringUtil::Duplicate(szPass);
    return s_szPassword != NULL;
}

// match: 0x0140CCE0
const char *Asura_PC_SteamworksConfig::GetPassword()
{
    ASURA_ASSERT(s_bWasConfigured, "Steamworks was not configured");
    return s_szPassword;
}
