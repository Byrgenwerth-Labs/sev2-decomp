#include "Network/Steamworks/Asura_PC_SteamworksServer.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Network/Steamworks/Asura_PC_SteamworksClient.h"
#include "Collections/Deprecated/Asura_List.h"
#include "Core/Asura_CommandLine.h"
#include "Core/Asura_Maths.h"
#include "Core/Asura_String.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Windows.h"
#include "Core/Memory/Asura_Mem.h"
#include "Debugging/Asura_Assert.h"
#include "Debugging/Asura_DebugText.h"
#include "Debugging/Asura_Logfile.h"
#include "Interface/Asura_CommandConsole.h"
#include "Main/Asura_PC-CLI_Manager.h"

// data: 0x01E61A34
void (__cdecl *Asura_PC_SteamworksServer::s_pfnAsuraCallback_ClientReject)(const CSteamID, const unsigned int, void *) = NULL;
// data: 0x01E61A38
void (__cdecl *Asura_PC_SteamworksServer::s_pfnAsuraCallback_ClientAccept)(const CSteamID, void *) = NULL;
// data: 0x01E61A3C
char Asura_PC_SteamworksServer::s_szMapName[32] = { 0 };
// data: 0x01E61A5C
char *Asura_PC_SteamworksServer::s_szGameTitle = NULL;
// data: 0x01E61A60
char *Asura_PC_SteamworksServer::s_szServerName = NULL;
// data: 0x01E61A64
bool Asura_PC_SteamworksServer::s_bServerRunning = false;
// data: 0x01E61A65
bool Asura_PC_SteamworksServer::s_bSteamConnected = false;
// data: 0x01E61A68
ASURA_PC_STEAMWORKS_AUTH_LEVEL Asura_PC_SteamworksServer::s_eAuthLevel = ASURA_PC_STEAMWORKS_NO_AUTHENTICATE;
// data: 0x01E61A6C
void *Asura_PC_SteamworksServer::s_pCallbackUserData_Accept = NULL;
// data: 0x01E61A70
void *Asura_PC_SteamworksServer::s_pCallbackUserData_Reject = NULL;

// data: 0x01A3131C
unsigned short Asura_PC_SteamworksServer::s_usGamePort = 27015;
// data: 0x01A31320
unsigned short Asura_PC_SteamworksServer::s_usAuthPort = 8766;
// data: 0x01A31324
unsigned short Asura_PC_SteamworksServer::s_usUpdatePort = 27016;

// data: 0x01E61A8C
Asura_List<Asura_PC_Steamworks_ClientInfo> Asura_PC_SteamworksServer::s_xClientList;
// data: 0x01E61A98
Asura_PC_Steam_Callback<SteamServersConnected_t> Asura_PC_SteamworksServer::s_xCallback_SteamConnected(Asura_PC_SteamworksServer::Callback_SteamConnected);
// data: 0x01E61AB8
Asura_PC_Steam_Callback<SteamServersDisconnected_t> Asura_PC_SteamworksServer::s_xCallback_SteamDisconnected(Asura_PC_SteamworksServer::Callback_SteamDisconnected);
// data: 0x01E61AD8
Asura_PC_Steam_Callback<SteamServerConnectFailure_t> Asura_PC_SteamworksServer::s_xCallback_SteamConnectFailure(Asura_PC_SteamworksServer::Callback_SteamConnectFailure);
// data: 0x01E61AF8
Asura_PC_Steam_Callback<GSClientApprove_t> Asura_PC_SteamworksServer::s_xCallback_ClientApprove(Asura_PC_SteamworksServer::Callback_ClientApprove);
// data: 0x01E61B18
Asura_PC_Steam_Callback<GSClientDeny_t> Asura_PC_SteamworksServer::s_xCallback_ClientDeny(Asura_PC_SteamworksServer::Callback_ClientDeny);
// data: 0x01E61B38
Asura_PC_Steam_Callback<GSPolicyResponse_t> Asura_PC_SteamworksServer::s_xCallback_PolicyResponse(Asura_PC_SteamworksServer::Callback_PolicyResponse);
// data: 0x01E61B58
Asura_PC_Steamworks_ServerConfig Asura_PC_SteamworksServer::s_xServerConfig;
// data: 0x01E61B68
Asura_List<Asura_PC_Steamworks_ServerBan> Asura_PC_SteamworksServer::s_xBanList;



































// match: 0x0141B390
static void __cdecl Asura_CLI_SteamDebugTextHook(int nSeverity, const char *szDebugText)
{
    Asura_CommandConsole::Printf("[Steam] %s ( severity %d )", szDebugText);
}



// match: 0x0141DC90
static const char *GetBanListFilename()
{
    static char ls_acBuffer[260];
    Asura_PrintfToBfr(ls_acBuffer, "bans_%d.dat", 260u, true, Asura_PC_SteamworksServer::GetGamePort());
    return ls_acBuffer;
}
// match: 0x0141ACA0
void Asura_PC_SteamworksServer::Initialise()
{
    if (!Asura_PC_Steamworks::IsInUse()) {

        ASURA_ASSERT(false, "Steamworks not initialised");
        return;
    }
    s_xCallback_SteamConnected.Register(true);
    s_xCallback_SteamDisconnected.Register(true);
    s_xCallback_SteamConnectFailure.Register(true);
    s_xCallback_ClientApprove.Register(true);
    s_xCallback_ClientDeny.Register(true);
    s_xCallback_PolicyResponse.Register(true);

    s_pfnAsuraCallback_ClientAccept = NULL;
    s_pfnAsuraCallback_ClientReject = NULL;

    if (s_szGameTitle == NULL) {
        s_szGameTitle = Asura_StringUtil::Duplicate("SEV2 dedicated server");
    }

    s_szMapName[0] = '\0';
}


// match: 0x0141ADF0
// stop: PCH winsock.h emits direct calls, target uses WSOCK32 imports with _RTC_CheckEsp (inet_addr, ntohl)
void Asura_PC_SteamworksServer::Create(const Asura_PC_Steamworks_ServerConfig *pxConfig)
{
    if (!Asura_PC_Steamworks::IsInUse()) {
        return;
    }
    if (pxConfig == NULL) {
        ASURA_ASSERT(false, "No server config provided");
        return;
    }
    EServerMode eSteamAuth = eServerModeInvalid;
    s_eAuthLevel = pxConfig->m_eAuthLevel;
    switch (s_eAuthLevel) {
    case ASURA_PC_STEAMWORKS_NO_AUTHENTICATE:
        eSteamAuth = eServerModeNoAuthentication;
        break;
    case ASURA_PC_STEAMWORKS_AUTHENTICATE:
        eSteamAuth = eServerModeAuthentication;
        break;
    case ASURA_PC_STEAMWORKS_AUTHENTICATE_AND_VAC:
        eSteamAuth = eServerModeAuthenticationAndSecure;
        break;
    }

    unsigned int uIP = 0u;
    bool bOverride = false;
    char acIP[32];
    if (Asura_CommandLine::GetStringArgument("ip", acIP, 32u)) {
        bOverride = true;
    } else if (Asura_PCCLI_Manager::GetIPToBindTo(acIP, 32u)) {
        bOverride = true;
    }
    if (bOverride) {
        unsigned int uTemp = inet_addr(acIP);
        if (uTemp != INADDR_NONE) {
            uIP = ntohl(uTemp);
        }
    }

    Asura_CommandConsole::Printf("SteamGameServer_Init() called.");

    bool bOK = SteamGameServer_Init(uIP, GetAuthPort(), GetGamePort(), 0, GetUpdatePort(), eSteamAuth, "sniperv2", "1.0.0.0");

    Asura_CommandConsole::PrintRaw(L"\n");

    if (!bOK) {
        ASURA_ASSERT(false, "Failed to initialise steam game server");
        Asura_CommandConsole::Printf("SteamGameServer_Init() failed");
        return;
    }

    s_bServerRunning = true;

    if (SteamGameServerUtils()) {
        SteamGameServerUtils()->SetWarningMessageHook(Asura_CLI_SteamDebugTextHook);
        Asura_CommandConsole::Printf("Universe = %d", SteamGameServerUtils()->GetConnectedUniverse());
        Asura_CommandConsole::Printf("IP Country = %s", SteamGameServerUtils()->GetIPCountry());
        Asura_CommandConsole::Printf("App ID = %d", SteamGameServerUtils()->GetAppID());
    } else {
        Asura_CommandConsole::Printf("couldn't hook steam debug messages");
    }

    if (SteamMasterServerUpdater()) {
        SteamMasterServerUpdater()->SetActive(true);
        Asura_Mem::Copy(&s_xServerConfig, pxConfig, sizeof(s_xServerConfig));

        if (s_szServerName == NULL) {
            s_szServerName = new char[128];
            Asura_PrintfToBfr(s_szServerName, "%s server", 128u, true, s_szGameTitle);
        }

        UpdateBasicServerData();
        UpdateServerStatus();
    } else {
        Asura_CommandConsole::Printf("SteamMasterServerUpdater() not created.");
    }

    static bool ls_bFirstTime = true;
    if (ls_bFirstTime) {
        ls_bFirstTime = false;
        LoadBanList();
    }
}












































// match: 0x0141B3F0
void Asura_PC_SteamworksServer::UpdateNumPlayers(const unsigned short usNumPlayers)
{
    if (IsServerRunning()) {
        s_xServerConfig.m_usCurrentPlayers = usNumPlayers;
        UpdateServerStatus();
    }
}



// match: 0x0141B450
void Asura_PC_SteamworksServer::UpdatePlayers(const unsigned int uNumPlayers, Asura_PC_Steamworks_ServerPlayer *pxPlayers)
{
    if (IsServerRunning()) {
        if (SteamGameServer()) {
            for (unsigned int uPlayer = 0u; uPlayer < uNumPlayers; ++uPlayer) {
                SteamGameServer()->BUpdateUserData(pxPlayers[uPlayer].m_xSteamID, pxPlayers[uPlayer].m_szPlayerName, pxPlayers[uPlayer].m_uScore);
            }
        }
    }
}

// match: 0x0141B560
void Asura_PC_SteamworksServer::UpdateIsPassworded(const bool bIsPassworded)
{
    if (IsServerRunning()) {
        s_xServerConfig.m_bPassworded = bIsPassworded;
        UpdateBasicServerData();
    }
}


// match: 0x0141B5C0
void Asura_PC_SteamworksServer::SetMap(const char *szMap)
{
    if (strncmp(s_szMapName, szMap, 32) == 0) {
        return;
    }
    Asura_PrintfToBfr(s_szMapName, "%s", 32u, true, szMap);
    if (IsServerRunning()) {
        UpdateServerStatus();
    }
}




// match: 0x0141B660
void Asura_PC_SteamworksServer::UpdateServerStatus()
{
    if (IsServerRunning()) {
        if (SteamGameServer()) {
            SteamGameServer()->UpdateServerStatus(s_xServerConfig.m_usCurrentPlayers, s_xServerConfig.m_usMaxPlayers, s_xServerConfig.m_usBotPlayers, s_szServerName, "", s_szMapName);
        }
    }
}





// match: 0x0141B740
void Asura_PC_SteamworksServer::UpdateBasicServerData()
{
    if (IsServerRunning()) {
        if (SteamMasterServerUpdater()) {
            SteamMasterServerUpdater()->SetBasicServerData(7, true, "255", "sniperv2", s_xServerConfig.m_usMaxPlayers, s_xServerConfig.m_bPassworded, s_szGameTitle);
        }
    }
}






// match: 0x0141B810
void Asura_PC_SteamworksServer::AddServerProperty(const char *szKey, const char *szValue)
{
    ASURA_ASSERT(s_bServerRunning, "You should start the server before setting its properties");
    if (SteamMasterServerUpdater()) {
        SteamMasterServerUpdater()->SetKeyValue(szKey, szValue);
    }
}

// match: 0x0141B910
// stop: relocation CRC 0xA5C3165E vs 0xFCD78B13 ($LN label numbers / ls_uNumMasterServers; data CRC and all instructions/referents identical)
void Asura_PC_SteamworksServer::Update()
{
    SteamGameServer_RunCallbacks();

    static unsigned int ls_uNumMasterServers = 0;
    if (SteamMasterServerUpdater()) {
        unsigned int uNumMasterServers = SteamMasterServerUpdater()->GetNumMasterServers();
        if (ls_uNumMasterServers < uNumMasterServers) {
            Asura_CommandConsole::PrintRaw(L"\n");
            if (!SteamAPI_IsSteamRunning()) {
                for (unsigned int u = ls_uNumMasterServers; u < uNumMasterServers; ++u) {
                    char acAddress[256];
                    SteamMasterServerUpdater()->GetMasterServerAddress(u, acAddress, sizeof(acAddress));
                    Asura_CommandConsole::Printf("Master server %d: %s", u, acAddress);
                }
            }
            ls_uNumMasterServers = uNumMasterServers;
        }
    }

    Asura_List_It<Asura_PC_Steamworks_ClientInfo> xIter(s_xClientList);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_PC_Steamworks_ClientInfo *pxClient = xIter.GetCurrent();
        if (pxClient != NULL && pxClient->m_bPendingAuth) {
            if (Asura_Timers::GetLocalUnscaledTime() - pxClient->m_fConnectionTime > 10.0f) {
                RunCallback_RejectClient(pxClient->m_xAddress.GetAsCSteamID(), 3u);
                SteamGameServer()->SendUserDisconnect(pxClient->m_xAddress.GetAsCSteamID());
                s_xClientList.RemoveFromList(pxClient);
                delete pxClient;
                return;
            }
        }
    }
}































// match: 0x0141BC70
void Asura_PC_SteamworksServer::Terminate()
{
    if (!IsServerRunning()) {
        return;
    }
    if (Asura_PC_SteamworksClient::IsConnectedToServer()) {
        Asura_PC_SteamworksClient::TerminateServerConnection();
    }
    while (!s_xClientList.IsEmpty()) {
        Asura_PC_Steamworks_ClientInfo *pxClient = s_xClientList.PopHeadObject();
        SteamGameServer()->SendUserDisconnect(pxClient->m_xAddress.GetAsCSteamID());
        delete pxClient;
    }
    if (SteamMasterServerUpdater()) {
        SteamMasterServerUpdater()->SetActive(false);
    }
    s_bServerRunning = false;
    if (SteamGameServer()) {
        SteamGameServer()->LogOff();
        SteamGameServer_Shutdown();
    }
    while (!s_xBanList.IsEmpty()) {
        Asura_PC_Steamworks_ServerBan *pxBan = s_xBanList.PopHeadObject();
        delete pxBan;
    }
}

















// match: 0x0141BE80
void Asura_PC_SteamworksServer::Shutdown()
{
    delete[] s_szGameTitle;
    s_szGameTitle = NULL;

    delete[] s_szServerName;
    s_szServerName = NULL;

    if (s_bServerRunning) {
        Terminate();
    }

    s_xCallback_SteamConnected.Unregister();
    s_xCallback_SteamDisconnected.Unregister();
    s_xCallback_SteamConnectFailure.Unregister();
    s_xCallback_ClientApprove.Unregister();
    s_xCallback_ClientDeny.Unregister();
    s_xCallback_PolicyResponse.Unregister();
}


// match: 0x0141BF80
void Asura_PC_SteamworksServer::Callback_SteamDisconnected(const SteamServersDisconnected_t *const pxParam)
{
    Asura_CommandConsole::Printf("Steam disconnected, EResult = %d", pxParam->m_eResult);
    s_bSteamConnected = false;
}
// match: 0x0141BFE0
void Asura_PC_SteamworksServer::Callback_SteamConnectFailure(const SteamServerConnectFailure_t *const pxParam)
{
    Asura_CommandConsole::Printf("Steam connection failure, EResult = %d", pxParam->m_eResult);
}

// match: 0x0141C040
void Asura_PC_SteamworksServer::Callback_SteamConnected(const SteamServersConnected_t *const pxParam)
{
    Asura_CommandConsole::Printf("Steam connected.");
    s_bSteamConnected = true;
    if (IsServerRunning()) {
        Asura_NetAddress xAddress;
        xAddress.m_uAddress = GetPublicIP();
        Asura_CommandConsole::Printf("Server listening on %s", Asura_PC_Steamworks::GetStringFromAddress(xAddress, GetGamePort()));
    }
}




// match: 0x0141C120
CSteamID Asura_PC_SteamworksServer::GetSteamID()
{
    if (SteamGameServer()) {
        return SteamGameServer()->GetSteamID();
    }
    return CSteamID();
}


// match: 0x0141C1D0
unsigned __int64 Asura_PC_SteamworksServer::GetSteamID_uint64()
{
    if (SteamGameServer()) {
        return SteamGameServer()->GetSteamID().ConvertToUint64();
    }
    return CSteamID().ConvertToUint64();
}

// match: 0x0141C290
// stop: VC9 codegen emits xor ecx,ecx; test eax,eax; setg cl vs target test eax,eax; setg al at +0x30D (all calls/CFG/referents identical)
void Asura_PC_SteamworksServer::HandleUserConnection(CSteamID xSteamID, const unsigned int uIP, const unsigned short usPort, const void *pAuthBlob, const unsigned int uAuthBlobSize, const unsigned int *puAppIDs, const unsigned int uNumAppIDs)
{
    if (!IsServerRunning() || !SteamGameServer()) {

        ASURA_ASSERT(false, "Calling HandleUserConnection but no server is running");
        return;
    }
    Asura_List_It<Asura_PC_Steamworks_ServerBan> xIter(s_xBanList);
    while (!xIter.Done()) {
        Asura_PC_Steamworks_ServerBan *pxBan = xIter.GetCurrent();
        if (pxBan != NULL) {
            if (pxBan->m_uSteamID == xSteamID.ConvertToUint64()) {
                RunCallback_RejectClient(xSteamID, 26u);
                return;
            }
        }
        xIter.Next();
    }

    Asura_NetAddress xAddress;
    xAddress.m_uAddress = uIP;
    CSteamID xConfirmSteamID;
    if (GetAuthLevel() > ASURA_PC_STEAMWORKS_NO_AUTHENTICATE) {
        const bool bBasicCheckIsOK = SteamGameServer()->SendUserConnectAndAuthenticate(uIP, pAuthBlob, uAuthBlobSize, &xConfirmSteamID);
        if (!bBasicCheckIsOK) {
            RunCallback_RejectClient(xSteamID, 3u);
            return;
        }









        ASURA_ASSERT(xSteamID == xConfirmSteamID, "Steam ID mismatch!");
    } else {
        RunCallback_AcceptClient(xSteamID);
    }

    for (unsigned int uClient = 0u; uClient < (unsigned int)s_xClientList.GetNumEntries(); ++uClient) {
        Asura_PC_Steamworks_ClientInfo *pxClient = s_xClientList.GetEntryByIndex(uClient);
        if (pxClient->m_xAddress.GetAsCSteamID() == xSteamID) {








            ASURA_ASSERT(false, "attempting to add client more than once");
            return;
        }
    }

    Asura_PC_Steamworks_ClientInfo *pxClient = new Asura_PC_Steamworks_ClientInfo;
    pxClient->m_xAddress = xAddress;
    pxClient->m_xAddress.m_uSteamID = xSteamID.ConvertToUint64();
    pxClient->m_usPort = usPort;
    pxClient->m_bPendingAuth = (GetAuthLevel() > ASURA_PC_STEAMWORKS_NO_AUTHENTICATE);
    pxClient->m_fConnectionTime = Asura_Timers::GetLocalUnscaledTime();
    Asura_Mem::Set(pxClient->m_auAppIDs, 0, sizeof(pxClient->m_auAppIDs));
    if (uNumAppIDs > 0u) {
        Asura_Mem::Copy(pxClient->m_auAppIDs, puAppIDs, Asura_Maths::Max(uNumAppIDs, Asura_PC_Steamworks_ClientInfo::uMAX_APPID_TO_CHECK) * sizeof(unsigned int));
    }
    pxClient->m_uNumAppIDs = uNumAppIDs;
    s_xClientList.AddToList(pxClient, true);
}




// match: 0x0141C780
// stop: relocation CRC 0x903527A4 vs 0x963510CF ($LN8..$LN10 label numbers; data CRC and all instructions/referents identical)
void Asura_PC_SteamworksServer::HandleUserDisconnection(CSteamID xSteamID)
{
    Asura_List_It<Asura_PC_Steamworks_ClientInfo> xIter(s_xClientList);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_PC_Steamworks_ClientInfo *pxClient = xIter.GetCurrent();
        if (pxClient != NULL) {
            if (pxClient->m_xAddress.GetAsCSteamID() == xSteamID) {
                SteamGameServer()->SendUserDisconnect(xSteamID);
                s_xClientList.RemoveFromList(pxClient);
                delete pxClient;
                return;
            }
        }
    }
}
// match: 0x0141C8E0
// stop: relocation CRC 0x47D28958 vs 0x31F65139 ($LN15..$LN17 / ucIgnore scope; data CRC and all instructions/referents identical)
void Asura_PC_SteamworksServer::Callback_ClientApprove(const GSClientApprove_t *const pxParam)
{
    ASURA_OUTPUT_TO_DEBUGGER("[Steam server] Got client approval callback\n");
    Asura_List_It<Asura_PC_Steamworks_ClientInfo> xIter(s_xClientList);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_PC_Steamworks_ClientInfo *pxClient = xIter.GetCurrent();
        if (pxClient != NULL) {
            if (pxClient->m_xAddress.GetAsCSteamID() == pxParam->m_SteamID) {
                for (unsigned int uAppID = 0u; uAppID < pxClient->m_uNumAppIDs; ++uAppID) {
                    if (SteamGameServer()->UserHasLicenseForApp(pxClient->m_xAddress.GetAsCSteamID(), pxClient->m_auAppIDs[uAppID]) != k_EUserHasLicenseResultHasLicense) {
                        ASURA_OUTPUT_TO_DEBUGGER("[Steam server] Client does not own the reported content\n");
                        RunCallback_RejectClient(pxClient->m_xAddress.GetAsCSteamID(), 3u);
                        SteamGameServer()->SendUserDisconnect(pxClient->m_xAddress.GetAsCSteamID());
                        s_xClientList.RemoveFromList(pxClient);
                        delete pxClient;
                        return;
                    }
                }
                RunCallback_AcceptClient(pxClient->m_xAddress.GetAsCSteamID());
                pxClient->m_bPendingAuth = false;
                return;
            }
        }
    }












    ASURA_ASSERT(false, "Failed to find client for authorisation approval");
}
// match: 0x0141CBC0
// stop: relocation CRC 0xC895B589 vs 0xE38306C3 ($LN label numbers / ucIgnore scope; data CRC and all instructions/referents identical)
void Asura_PC_SteamworksServer::Callback_ClientDeny(const GSClientDeny_t *const pxParam)
{
    ASURA_OUTPUT_TO_DEBUGGER("[Steam server] Got client denial callback (%d)\n", pxParam->m_eDenyReason);
    Asura_List_It<Asura_PC_Steamworks_ClientInfo> xIter(s_xClientList);
    for (; !xIter.Done(); xIter.Next()) {
        Asura_PC_Steamworks_ClientInfo *pxClient = xIter.GetCurrent();
        if (pxClient != NULL) {
            if (pxClient->m_xAddress.GetAsCSteamID() == pxParam->m_SteamID) {
                unsigned int uRejectReason = 1u;
                switch (pxParam->m_eDenyReason) {
                case k_EDenyInvalid:
                case k_EDenyUnknownText:
                case k_EDenyMemoryCorruption:
                    uRejectReason = 1u;
                    break;
                case k_EDenyNotLoggedOn:
                case k_EDenyLoggedInElseWhere:
                case k_EDenySteamOwnerLeftGuestUser:
                    uRejectReason = 3u;
                    break;
                case k_EDenyGeneric:
                case k_EDenyNoLicense:
                case k_EDenyIncompatibleAnticheat:
                    uRejectReason = 3u;
                    break;
                case k_EDenyInvalidVersion:
                case k_EDenyIncompatibleSoftware:
                    uRejectReason = 7u;
                    break;
                case k_EDenyCheater:
                    uRejectReason = 3u;
                    break;
                case k_EDenySteamResponseTimedOut:
                case k_EDenySteamValidationStalled:
                    uRejectReason = 4u;
                    break;
                case k_EDenySteamConnectionLost:
                case k_EDenySteamConnectionError:
                    uRejectReason = 5u;
                    break;
                }
                RunCallback_RejectClient(pxClient->m_xAddress.GetAsCSteamID(), uRejectReason);
                SteamGameServer()->SendUserDisconnect(pxClient->m_xAddress.GetAsCSteamID());
                s_xClientList.RemoveFromList(pxClient);
                delete pxClient;
                return;
            }
        }
    }



























    ASURA_ASSERT(false, "Failed to find client for authorisation denial");
}

// match: 0x0141CE90
void Asura_PC_SteamworksServer::Callback_PolicyResponse(const GSPolicyResponse_t *const pxParam)
{
    __Asura_OutputToDebugger("[Steam server] Steam server is%s secure\n", pxParam->m_bSecure ? "" : " not");
}

// match: 0x0141CF10
void Asura_PC_SteamworksServer::RegisterCallback_ClientAccept(void (__cdecl *pfnCallback)(const CSteamID, void *), void *pUserData)
{
    s_pCallbackUserData_Accept = pUserData;
    s_pfnAsuraCallback_ClientAccept = pfnCallback;
}

// match: 0x0141CF60
void Asura_PC_SteamworksServer::RegisterCallback_ClientReject(void (__cdecl *pfnCallback)(const CSteamID, const unsigned int, void *), void *pUserData)
{
    s_pCallbackUserData_Reject = pUserData;
    s_pfnAsuraCallback_ClientReject = pfnCallback;
}

// match: 0x0141CFB0
void Asura_PC_SteamworksServer::RunCallback_AcceptClient(CSteamID xSteamID)
{
    if (s_pfnAsuraCallback_ClientAccept != NULL) {
        s_pfnAsuraCallback_ClientAccept(xSteamID, s_pCallbackUserData_Accept);
    }
}


// match: 0x0141D030
void Asura_PC_SteamworksServer::RunCallback_RejectClient(CSteamID xSteamID, const unsigned int uReason)
{
    if (s_pfnAsuraCallback_ClientReject != NULL) {
        s_pfnAsuraCallback_ClientReject(xSteamID, uReason, s_pCallbackUserData_Reject);
    }
}


// match: 0x0141D0B0
void Asura_PC_SteamworksServer::SetGamePort(const unsigned short usPort)
{
    if (IsServerRunning()) {

        ASURA_ASSERT(false, "You cannot set the steam server game port while the server is running");
        return;
    }
    s_usGamePort = usPort;
}


// match: 0x0141D170
unsigned short Asura_PC_SteamworksServer::GetGamePort()
{
    return s_usGamePort;
}

// match: 0x0141D1B0
void Asura_PC_SteamworksServer::SetAuthPort(const unsigned short usPort)
{
    if (IsServerRunning()) {

        ASURA_ASSERT(false, "You cannot set the steam server game port while the server is running");
        return;
    }
    s_usAuthPort = usPort;
}


// match: 0x0141D270
unsigned short Asura_PC_SteamworksServer::GetAuthPort()
{
    return s_usAuthPort;
}

// match: 0x0141D2B0
void Asura_PC_SteamworksServer::SetUpdatePort(const unsigned short usPort)
{
    if (IsServerRunning()) {

        ASURA_ASSERT(false, "You cannot set the steam server game port while the server is running");
        return;
    }
    s_usUpdatePort = usPort;
}


// match: 0x0141D370
unsigned short Asura_PC_SteamworksServer::GetUpdatePort()
{
    return s_usUpdatePort;
}

// match: 0x0141D3B0
unsigned int Asura_PC_SteamworksServer::GetPublicIP()
{
    if (IsServerRunning()) {
        if (SteamGameServer()) {
            return SteamGameServer()->GetPublicIP();
        }
    }
    return 0u;
}

// match: 0x0141D460
void Asura_PC_SteamworksServer::SetBroadcastData(const char *szData)
{
    if (IsServerRunning()) {
        if (SteamGameServer()) {
            SteamGameServer()->SetGameTags(szData);
        }
    }
}
// match: 0x0141D510
void Asura_PC_SteamworksServer::SetTitleName(const char *szTitleName)
{
    ASURA_ASSERT(!IsServerRunning(), "Cannot set game title after starting a server");
    delete[] s_szGameTitle;
    s_szGameTitle = Asura_StringUtil::Duplicate(szTitleName);
}


// match: 0x0141D5F0
void Asura_PC_SteamworksServer::SetServerName(const char *szServerName)
{
    delete[] s_szServerName;
    s_szServerName = Asura_StringUtil::Duplicate(szServerName);
    UpdateServerStatus();
}

// match: 0x0141D670
const char *Asura_PC_SteamworksServer::GetServerName()
{
    return s_szServerName;
}
// match: 0x0141D6B0
void Asura_PC_SteamworksServer::LoadBanList()
{
    char acFile[260];
    Asura_Windows::MakeUserLocalAppDataPath(acFile, GetBanListFilename(), false);
    HANDLE xHandle = CreateFileA(acFile, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (xHandle == INVALID_HANDLE_VALUE) {
        Asura_CommandConsole::Printf("No ban list file at %s", acFile);
        return;
    }
    DWORD uBytesRead = 0;
    int iVersion = 0;
    if (!ReadFile(xHandle, &iVersion, sizeof(iVersion), &uBytesRead, NULL) || iVersion != 1 || uBytesRead != sizeof(iVersion)) {



















        ASURA_ASSERT(false, "Problem reading steam server ban list");
        CloseHandle(xHandle);
        Asura_CommandConsole::Printf("Error reading ban list file");
        return;
    }
    int iNumRecords = 0;
    uBytesRead = 0;
    if (!ReadFile(xHandle, &iNumRecords, sizeof(iNumRecords), &uBytesRead, NULL) || iNumRecords == 0 || uBytesRead != sizeof(iNumRecords)) {






        ASURA_ASSERT(( iNumRecords == 0 ), "Problem reading steam server ban list");
        CloseHandle(xHandle);
        if (uBytesRead != sizeof(iNumRecords)) {
            Asura_CommandConsole::Printf("Error reading ban list file");
        }
        return;
    }
    for (int iRecord = 0; iRecord < iNumRecords; ++iRecord) {





        Asura_PC_Steamworks_ServerBan *pxBan = new Asura_PC_Steamworks_ServerBan;
        if (!ReadFile(xHandle, pxBan, sizeof(Asura_PC_Steamworks_ServerBan), &uBytesRead, NULL) || uBytesRead != sizeof(Asura_PC_Steamworks_ServerBan)) {



            ASURA_ASSERT(false, "Problem reading steam server ban list");
            CloseHandle(xHandle);
            Asura_CommandConsole::Printf("Error reading ban list file");
            delete pxBan;
            return;
        }
        s_xBanList.AddToList(pxBan, true);
    }
    Asura_CommandConsole::Printf("Read ban list, %u entries", s_xBanList.GetNumEntries());
    CloseHandle(xHandle);
}




// match: 0x0141DD00
void Asura_PC_SteamworksServer::SaveBanList()
{
    char acFile[260];
    const bool bCreateFolder = true;
    Asura_Windows::MakeUserLocalAppDataPath(acFile, GetBanListFilename(), bCreateFolder);
    const char *szFilename = acFile;
    HANDLE xHandle = CreateFileA(szFilename, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
    if (xHandle == INVALID_HANDLE_VALUE) {
        Asura_CommandConsole::Printf("failed to write to ban list file %s", szFilename);
        return;
    }
    DWORD uBytesWritten = 0;
    const int iVersion = 1;
    if (!WriteFile(xHandle, &iVersion, sizeof(iVersion), &uBytesWritten, NULL) || uBytesWritten != sizeof(iVersion)) {
















        ASURA_ASSERT(false, "Problem writing steam server ban list");
        CloseHandle(xHandle);
        Asura_CommandConsole::Printf("error writing to ban list file %s", szFilename);
        return;
    }
    const int iNumRecords = s_xBanList.GetNumEntries();
    if (!WriteFile(xHandle, &iNumRecords, sizeof(iNumRecords), &uBytesWritten, NULL) || uBytesWritten != sizeof(iNumRecords)) {





        ASURA_ASSERT(false, "Problem writing steam server ban list");
        CloseHandle(xHandle);
        Asura_CommandConsole::Printf("error writing to ban list file %s", szFilename);
        return;
    }
    for (int iRecord = 0; iRecord < iNumRecords; ++iRecord) {
        const Asura_PC_Steamworks_ServerBan *pxBan = s_xBanList.GetEntryByIndex(iRecord);
        if (!WriteFile(xHandle, pxBan, sizeof(Asura_PC_Steamworks_ServerBan), &uBytesWritten, NULL) || uBytesWritten != sizeof(Asura_PC_Steamworks_ServerBan)) {







            ASURA_ASSERT(false, "Problem writing steam server ban list");
            CloseHandle(xHandle);
            Asura_CommandConsole::Printf("error writing to ban list file %s", szFilename);
            return;
        }
    }
    CloseHandle(xHandle);
}


// match: 0x0141E1D0
void Asura_PC_SteamworksServer::AddBan(const unsigned __int64 uSteamID, const wchar_t *wszDisplayName)
{
    for (int iRecord = 0; iRecord < (int)s_xBanList.GetNumEntries(); ++iRecord) {
        Asura_PC_Steamworks_ServerBan *pxBan = s_xBanList.GetEntryByIndex(iRecord);
        if (pxBan->m_uSteamID == uSteamID) {
            return;
        }
    }





    Asura_PC_Steamworks_ServerBan *pxBan = new Asura_PC_Steamworks_ServerBan;
    pxBan->m_uSteamID = uSteamID;
    Asura_PrintfToBfr(pxBan->m_wszDisplayName, L"%s", 64u, true, wszDisplayName);
    s_xBanList.AddToList(pxBan, true);
    SaveBanList();
}


// match: 0x0141E340
void Asura_PC_SteamworksServer::RemoveBan(const unsigned __int64 uSteamID)
{
    Asura_List_ReverseIt<Asura_PC_Steamworks_ServerBan> xIter(s_xBanList);
    while (!xIter.Done()) {
        Asura_PC_Steamworks_ServerBan *pxBan = xIter.GetCurrent();
        if (pxBan->m_uSteamID == uSteamID) {
            xIter.DeleteCurrent();
            delete pxBan;
            SaveBanList();
            return;
        }
        xIter.Next();
    }







    ASURA_ASSERT(false, "Failed to find ban record to remove");
}
// match: 0x0141E4B0
const Asura_List<Asura_PC_Steamworks_ServerBan> *Asura_PC_SteamworksServer::GetBanList()
{
    return &s_xBanList;
}
