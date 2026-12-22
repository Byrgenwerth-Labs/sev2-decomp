


































































#include "Network/Online/API/LAN/Asura_LAN_Lobby.h"
#include "Core/Asura_ClassFactory.h"
#include "Core/Asura_Timers.h"
#include "Debugging/Asura_DebugText.h"
#include "Network/Asura_LanGameFinder.h"
#include "Network/Asura_NetTransport_System.h"
#include "Network/Asura_Network_Session.h"
#include "Network/Online/Asura_Matchmaking_System.h"

// data: 0x019914B0
static const float fASURA_PC_SESSION_SEARCH_TIME = 2.0f;
// data: 0x01BCF5B2
static bool g_bNetTransportInitialised = false;
// data: 0x01BCF5B3
static bool g_bGameInProgress = false;
// data: 0x01BCF5B4
static ASURA_LAN_LOBBY_ENDGAMESTATE g_eLobbyEndGameState = ASURA_LAN_LOBBY_ENDGAMESTATE_INVALID;
// data: 0x01BCF5B8
static __int64 g_xSessionSearchStartTickCount = 0;

// data: 0x01BCF5D0
static Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_Lobby_System> g_xAsura_AbstractClassFactory_Registration81;
// data: 0x01BCF5D4
static Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_GameCompletionHistory> g_xAsura_AbstractClassFactory_Registration82;

// match: 0x010C7100
static bool ConnectToNetworkSession(Asura_NetAddress &xAddress, Asura_NetPort &xPort)
{
    bool bDone = false;
    const Asura_Lobby *pxLobby = Asura_Lobby_System::GetLobby();

    ASURA_ASSERT(pxLobby, "no lobby");
    const unsigned int uServerSessionID = pxLobby != NULL ? pxLobby->GetDataPtr()->m_xSteamData.m_uSessionID : 0u;
    if (!Asura_Network_Session_System::IsInitialised()) {
        Asura_Network_Session_System::Initialise(true);
        Asura_NetTransport_System::SetServerLANReporting(false);
    }
    Asura_LanGameFinder::SetRequestedServerSessionID(uServerSessionID);
    Asura_Network_Session_System::Update();
    for (unsigned int u = 0u; u < Asura_Network_Session_System::GetNumberOfSessions(); ++u) {
        const Asura_Network_Session *pxSession = Asura_Network_Session_System::GetSession(u);
        if (pxSession->GetServerSessionID() == uServerSessionID) {
            xAddress = pxSession->GetAddress();
            xPort.Set(pxSession->GetPort());
            bDone = true;
            break;
        }
    }
    if (bDone) {
        if (Asura_Network_Session_System::IsInitialised()) {
            Asura_Network_Session_System::Shutdown();
        }
        Asura_LanGameFinder::SetRequestedServerSessionID(0u);
    }
    return bDone;
}












// match: 0x010C8170
static unsigned __int64 LANLobbyMakeLobbyID(unsigned int uIP, unsigned short usPort)
{
    unsigned __int64 ulValue = usPort;
    ulValue <<= 32;
    ulValue |= uIP;
    return ulValue;
}
// match: 0x010C8090
static unsigned __int64 LANLobbyGetCurrentLobbyID()
{
    ASURA_ASSERT(Asura_Lobby_System::IsHost(), "only expected on host");
    unsigned int uIP = Asura_NetTransport_System::GetNetAdapterIP(0);
    unsigned short usPort = static_cast<unsigned short>(Asura_Lobby_System::GetBoundTCPPort());
    return LANLobbyMakeLobbyID(uIP, usPort);
}
// match: 0x010C7CE0
static unsigned int GetFreeSlots(const Asura_Lobby *pxLobby, ASURA_LOBBY_SLOT_TYPE eSlotType)
{
    if (pxLobby == NULL || eSlotType == ASURA_LOBBY_SLOT_INVALID)
    {
        ASURA_ASSERT(false, "Invalid call to GetFreeSlots");
        return 0u;
    }

    unsigned int uFreeSlots = (eSlotType == ASURA_LOBBY_SLOT_PRIVATE) ? pxLobby->GetNumPrivateSlots() : pxLobby->GetMaxPlayers();
    if (eSlotType == ASURA_LOBBY_SLOT_PUBLIC)
        uFreeSlots -= pxLobby->GetNumPrivateSlots();

    for (unsigned int u = 0u; u < pxLobby->GetNumPlayers(); ++u) {
        Asura_Lobby_Player &xPlayer = pxLobby->GetPlayerByIndex(u);
        if (xPlayer.GetID().IsValid())
            if (xPlayer.GetPlatformData().m_xSteamData.m_eUsedSlotType == eSlotType)
                uFreeSlots -= 1;
    }





    ASURA_ASSERTF(uFreeSlots <= pxLobby->GetMaxPlayers(), "Error calculating free slots (%d < %d)", uFreeSlots, pxLobby->GetMaxPlayers());
    return uFreeSlots;
}
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_Initialise is line 182, but line 214 is the first free one
// match: 0x010C5C30
// Asura_LAN_Lobby_System::API_Initialise
void Asura_LAN_Lobby_System::API_Initialise()
{
    Asura_Lobby_System::SetTCPListenPort(0);
    g_eLobbyEndGameState = ASURA_LAN_LOBBY_ENDGAMESTATE_INVALID;
} // pdbx: the closing brace's line entry is line 187
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_GetDefaultLocalPlayerName is line 190, but line 222 is the first free one
// match: 0x010C5CD0
// Asura_LAN_Lobby_System::API_GetDefaultLocalPlayerName
void Asura_LAN_Lobby_System::API_GetDefaultLocalPlayerName(wchar_t *wszBuffer, unsigned int uBufferLength)
{
    Platform_GetDefaultLocalPlayerName(wszBuffer, uBufferLength);
} // pdbx: the closing brace's line entry is line 192
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_IsPlayingOnline is line 195, but line 229 is the first free one
// match: 0x010C5D30
// Asura_LAN_Lobby_System::API_IsPlayingOnline
bool Asura_LAN_Lobby_System::API_IsPlayingOnline()
{
    return false;
} // pdbx: the closing brace's line entry is line 197
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_FillConnectData is line 200, but line 236 is the first free one
// match: 0x010C5D70
// Asura_LAN_Lobby_System::API_FillConnectData
void Asura_LAN_Lobby_System::API_FillConnectData(Asura_Lobby_ConnectData &xData)
{
    xData.m_xLANData.FillWithLocalPlayer();
} // pdbx: the closing brace's line entry is line 202
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_GetLobbyID is line 205, but line 243 is the first free one
// match: 0x010C5DD0
unsigned __int64 Asura_LAN_Lobby_System::API_GetLobbyID(const Asura_Lobby_ListEntry &xListEntry) const
{
    return xListEntry.m_xLANData.GetLobbyId();
}
// match: 0x010C5E30
void Asura_LAN_Lobby_System::API_DoPlayerListAction(const Asura_Lobby_ListEntry &xListEntry) const
{
    xListEntry.m_xLANData.DoPlayerListAction();
}





















// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_Terminate is line 244, but line 257 is the first free one
// match: 0x010C5E90
// Asura_LAN_Lobby_System::API_Terminate
void Asura_LAN_Lobby_System::API_Terminate()
{
    if (Asura_Network_Session_System::IsInitialised()) {
        if (Asura_Lobby_System::GetSearchState() != ASURA_LOBBY_SEARCHSTATE_SEARCHING) {
            Asura_Network_Session_System::Shutdown();
        }
    }
    if (g_bNetTransportInitialised) {
        Asura_NetTransport_System::SetServerLANReporting(false);
        Asura_NetTransport_System::Shutdown();
        g_bNetTransportInitialised = false;
    }
    Asura_NetTransport_System::SetServerSessionID(0u);
    Asura_LanGameFinder::SetRequestedServerSessionID(0u);
    g_eLobbyEndGameState = ASURA_LAN_LOBBY_ENDGAMESTATE_INVALID;
} // pdbx: the closing brace's line entry is line 263



// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_Update is line 266, but line 276 is the first free one
// match: 0x010C5FD0
// Asura_LAN_Lobby_System::API_Update
void Asura_LAN_Lobby_System::API_Update()
{
    unsigned int uSessionID;
    if (!Asura_Network::IsNetworkInitialised()) {
        Asura_NetTransport_System::Update();
    }
    if (Asura_Lobby_System::IsHost() && Asura_Lobby_System::s_pxLobby != NULL) {
        uSessionID = Asura_Lobby_System::s_pxLobby->GetDataPtr()->m_xSteamData.m_uSessionID;
        if (uSessionID != 0u) {
            if (Asura_NetTransport_System::GetServerSessionID() != uSessionID) {
                Asura_NetTransport_System::SetServerSessionID(uSessionID);
            }
        }
    }
} // pdbx: the closing brace's line entry is line 283




// match: 0x010C6080
void Asura_LAN_Lobby_System::API_Shutdown()
{
}

// match: 0x010C60C0
Asura_Lobby *Asura_LAN_Lobby_System::API_AllocateLobby(unsigned int uMaxPlayers, unsigned int uPrivateSlots, const Asura_Lobby_Attributes &xAttributes, Asura_Lobby_HostScoreCalculator_Item **ppxHostCalculatorItems, bool bAllowJoinInProgress)
{
    return new Asura_LAN_Lobby(uMaxPlayers, uPrivateSlots, xAttributes, Asura_Lobby_System::s_ppxHostCalculatorItems, bAllowJoinInProgress);
}
// match: 0x010C62E0
void Asura_LAN_Lobby_System::API_CreateLobby(bool bHost)
{
    ASURA_ASSERT(s_pxLobby, "platform independent lobby must have been created first");
    if (bHost) {
        if (!g_bNetTransportInitialised) {
            Asura_NetTransport_System::Initialise();
            Asura_NetTransport_System::SetServerLANReporting(true);
            g_bNetTransportInitialised = true;
        }
        Asura_NetTransport_System::SetServerSessionID(0u);
        Asura_NetTransport_System::StartServerAndHostSession(false);
        Asura_Network::SetServerName(Asura_Lobby_System::GetLocalPlayerName());
        Asura_Lobby_System::s_pxLobby->API_FillLobbyData();
    }
} // pdbx: the closing brace's line entry is line 315




// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_UpdateLobbyCreation is line 318, but line 326 is the first free one
// match: 0x010C6410
// Asura_LAN_Lobby_System::API_UpdateLobbyCreation
bool Asura_LAN_Lobby_System::API_UpdateLobbyCreation()
{
    return true;
} // pdbx: the closing brace's line entry is line 320
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_BeginSearch is line 323, but line 333 is the first free one
// match: 0x010C6450
void Asura_LAN_Lobby_System::API_BeginSearch(ASURA_LOBBY_SEARCH eSearchType)
{
    Asura_Network_Session_System::Initialise(true);
    g_xSessionSearchStartTickCount = Asura_Timers::GetCurTicks();
}
// match: 0x010C64C0
void Asura_LAN_Lobby_System::API_CancelSearch()
{
    Asura_Network_Session_System::Shutdown();
}

// match: 0x010C6510
bool Asura_LAN_Lobby_System::API_SearchHasFinished()
{
    Asura_Network_Session_System::Update();
    const unsigned int uNumSessions = Asura_Network_Session_System::GetNumberOfSessions();
    const __int64 xElapsedTicks = Asura_Timers::GetElapsedTicks(g_xSessionSearchStartTickCount);
    const float fElapsedSeconds = Asura_Timers::TicksToSeconds(xElapsedTicks);
    bool bSearchComplete = fElapsedSeconds > fASURA_PC_SESSION_SEARCH_TIME;
    if (bSearchComplete)
    {
        unsigned int uNumFilteredSessions = 0u;
        for (unsigned int u = 0u; u < uNumSessions; ++u)
        {
            bool bReject = false;
            const Asura_Network_Session &xResult = *Asura_Network_Session_System::GetSession(u);






            ASURA_ASSERT(xResult.GetLobbyDataSize() == sizeof(Asura_Lobby_Attributes), "incorrect size for platform data");
            if (xResult.GetLobbyDataSize() == sizeof(Asura_Lobby_Attributes))
            {
                const Asura_Lobby_Attributes *pxAttributes = static_cast<const Asura_Lobby_Attributes *>(xResult.GetLobbyData());
                for (unsigned int uFilter = 0u; uFilter < s_uNumSearchCriteria; ++uFilter)
                {
                    const int iValue = s_pxSearchCriteria[uFilter].GetValue();
                    switch (s_pxSearchCriteria[uFilter].GetSearchOperator())
                    {
                    case ASURA_LOBBY_SEARCH_OPERATOR_EQ:
                        {
                            if (pxAttributes->GetIntAttribute(s_pxSearchCriteria[uFilter].GetAttributeID()) != iValue) { bReject = true; }
                        }
                        break;
                    case ASURA_LOBBY_SEARCH_OPERATOR_GE:
                        {
                            if (pxAttributes->GetIntAttribute(s_pxSearchCriteria[uFilter].GetAttributeID()) < iValue) { bReject = true; }
                        }
                        break;
                    case ASURA_LOBBY_SEARCH_OPERATOR_LE:
                        {
                            if (pxAttributes->GetIntAttribute(s_pxSearchCriteria[uFilter].GetAttributeID()) > iValue) { bReject = true; }
                        }
                        break;
                    default:
                        {










                            ASURA_ASSERT(false, "unhandled search operator");
                        }
                        break;
                    }
                    if (bReject)
                    {
                        break;
                    }
                }
                if (!bReject)
                {
                    if (uNumFilteredSessions >= 100u)
                    {

                        ASURA_ASSERT(false, "too many search results");
                        break;
                    }
                    s_pxSearchResults[uNumFilteredSessions].m_xLANData.m_xAddress = xResult.GetAddress();
                    s_pxSearchResults[uNumFilteredSessions].m_xLANData.m_usPort = xResult.GetPort();
                    s_pxSearchResults[uNumFilteredSessions].m_xLANData.m_usQosPort = xResult.GetQosPort();
                    s_pxSearchResults[uNumFilteredSessions].m_uNumPlayers = xResult.GetCurrentNumberOfPlayers();
                    s_pxSearchResults[uNumFilteredSessions].m_uMaxPlayers = xResult.GetMaxNumberOfPlayers();
                    s_pxSearchResults[uNumFilteredSessions].m_xAttributes = *pxAttributes;
                    unsigned int uPing = Asura_Maths::Min<unsigned int>(xResult.GetPing(), 32767);

                    ASURA_ASSERT(uPing == xResult.GetPing(), "Ping out of range");
                    s_pxSearchResults[uNumFilteredSessions].m_sPing = static_cast<short>(uPing);
                    Asura_PrintfToBfr(s_pxSearchResults[uNumFilteredSessions].m_awcDescription, L"%s (%S)", 40u, true, xResult.GetSessionName(), Asura_NetTransport_System::GetStringFromAddress(xResult.GetAddress(), xResult.GetPort()));
                    ++uNumFilteredSessions;
                }
            }
        }
        s_uNumSearchResults = uNumFilteredSessions;
        Asura_Network_Session_System::Shutdown();
    }
    return bSearchComplete;
}






// match: 0x010C6F30
bool Asura_LAN_Lobby_System::API_UpdateGetPings()
{
    Asura_Matchmaking_System::SetPingScaleUnknown(1.0f);
    return true;
}




// match: 0x010C6F90
bool Asura_LAN_Lobby_System::API_UpdateInitialisingGameConnection()
{
    if (Asura_Lobby_System::IsHost()) {
        if (g_bNetTransportInitialised) {
            unsigned int uServerSessionID = Asura_NetTransport_System::GetServerSessionID();
            Asura_NetTransport_System::Shutdown();
            Asura_NetTransport_System::SetServerSessionID(uServerSessionID);
            g_bNetTransportInitialised = false;
        }
        return true;
    } else {
        Asura_NetAddress xAddress;
        Asura_NetPort xPort;
        if (ConnectToNetworkSession(xAddress, xPort)) {
            const char *szAddress = Asura_NetTransport_System::GetStringFromAddress(xAddress, xPort.GetPort());
            Asura_PrintfToBfr(s_acGameAddress, "%s", 40u, true, szAddress);
            return true;
        }
    }
    return false;
}








// match: 0x010C7390
bool Asura_LAN_Lobby_System::API_PrepareToJoinLobby(unsigned int uIndex, Asura_NetAddress &xAddress, Asura_NetPort &xPort, int &iDisconnectReason)
{
    if (uIndex < s_uNumSearchResults) {
        xAddress = s_pxSearchResults[uIndex].m_xLANData.m_xAddress;
        xPort.Set(s_pxSearchResults[uIndex].m_xLANData.m_usPort);
    }
    return true;
}






// match: 0x010C7440
bool Asura_LAN_Lobby_System::API_UpdateStartingSession()
{
    return true;
}
// match: 0x010C7480
bool Asura_LAN_Lobby_System::API_UpdateEndingSession()
{
    bool bFinishedState = true;
    switch (g_eLobbyEndGameState) {
    case ASURA_LAN_LOBBY_ENDGAMESTATE_INVALID:
        {
            g_eLobbyEndGameState = ASURA_LAN_LOBBY_ENDGAMESTATE_STATS_START;
        }
        break;
    case ASURA_LAN_LOBBY_ENDGAMESTATE_STATS_START:
        {
            g_eLobbyEndGameState = ASURA_LAN_LOBBY_ENDGAMESTATE_STATS_UPDATE;
        }
        break;
    case ASURA_LAN_LOBBY_ENDGAMESTATE_STATS_UPDATE:
        {
            if (bFinishedState) {
                g_eLobbyEndGameState = ASURA_LAN_LOBBY_ENDGAMESTATE_INVALID;
                return true;
            }
        }
        break;
    default:
        {









            ASURA_ASSERTF(0, "Unexpected ASURA_PC_LOBBY_ENDGAMESTATE value (%u)", g_eLobbyEndGameState);
            g_eLobbyEndGameState = ASURA_LAN_LOBBY_ENDGAMESTATE_INVALID;
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 536
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_UpdateTerminating is line 539, but line 576 is the first free one
// match: 0x010C75E0
// Asura_LAN_Lobby_System::API_UpdateTerminating
bool Asura_LAN_Lobby_System::API_UpdateTerminating()
{
    return true;
} // pdbx: the closing brace's line entry is line 541
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_EndGame is line 544, but line 583 is the first free one
// match: 0x010C7620
// Asura_LAN_Lobby_System::API_EndGame
void Asura_LAN_Lobby_System::API_EndGame()
{
    g_eLobbyEndGameState = ASURA_LAN_LOBBY_ENDGAMESTATE_INVALID;
}








































// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_UpdateSessionRegistration is line 593, but line 590 is the first free one
// match: 0x010C7670
// Asura_LAN_Lobby_System::API_UpdateSessionRegistration
bool Asura_LAN_Lobby_System::API_UpdateSessionRegistration()
{
    Asura_Lobby_System::s_bRegistered = true;
    return true;
} // pdbx: the closing brace's line entry is line 596
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_ServerStartMigration is line 599, but line 598 is the first free one
// match: 0x010C76B0
// Asura_LAN_Lobby_System::API_ServerStartMigration
void Asura_LAN_Lobby_System::API_ServerStartMigration(bool bNewServer)
{
    Asura_NetTransport_System::SetServerSessionID(Asura_Lobby_System::s_pxLobby->GetDataPtr()->m_xSteamData.m_uSessionID);
    if (bNewServer) {
        if (!g_bNetTransportInitialised) {
            Asura_NetTransport_System::Initialise();
            g_bNetTransportInitialised = true;
        }


        Asura_NetTransport_System::SetServerLANReporting(true);


        Asura_NetTransport_System::StartServerAndHostSession(false);

        return;
    }

    Asura_NetTransport_System::SetServerLANReporting(false);

    Asura_NetTransport_System::StopServer();

    if (g_bNetTransportInitialised) {

        Asura_NetTransport_System::Shutdown();
        g_bNetTransportInitialised = false;

    }
}

// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_ServerEndMigration is line 634, but line 631 is the first free one
// match: 0x010C7790
// Asura_LAN_Lobby_System::API_ServerEndMigration
bool Asura_LAN_Lobby_System::API_ServerEndMigration()
{
    return true;
} // pdbx: the closing brace's line entry is line 636
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_ClientEndMigration is line 639, but line 638 is the first free one
// match: 0x010C77D0
// Asura_LAN_Lobby_System::API_ClientEndMigration
bool Asura_LAN_Lobby_System::API_ClientEndMigration()
{
    if (!Asura_Lobby_System::IsHost() && g_bNetTransportInitialised) {
        Asura_NetTransport_System::Shutdown();
        g_bNetTransportInitialised = false;
    }


    return true;
}
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_GetMigrationAddress is line 654, but line 651 is the first free one
// match: 0x010C7850
// Asura_LAN_Lobby_System::API_GetMigrationAddress
bool Asura_LAN_Lobby_System::API_GetMigrationAddress(Asura_NetAddress &xAddress, Asura_NetPort &xPort)
{

    if (Asura_Lobby_System::s_eHostMigrationState != ASURA_LOBBY_HOST_MIGRATIONSTATE_STOPPING) {

        return ConnectToNetworkSession(xAddress, xPort);
    }
    return false;
}
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_ClientMessageHandler is line 666, but line 663 is the first free one
// match: 0x010C78C0
// Asura_LAN_Lobby_System::API_ClientMessageHandler
bool Asura_LAN_Lobby_System::API_ClientMessageHandler(unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody)
{
    switch (usMsgID)
    {
    case 8:
        {
            if (Asura_Lobby_System::IsConnectedToDedicatedServer())
            {
                Asura_Chat_System::HandleData(pcMsgBody, usMsgBodySize);
            }
            else
            {

                ASURA_ASSERT(false, "Invalid text chat message");
            }
            return true;
        }
    default:
        break;
    }
    return false;
}




// match: 0x010C79B0
bool Asura_LAN_Lobby_System::API_ServerMessageHandler(const Asura_ReliableConnectionID &xID, unsigned short usMsgID, unsigned short usMsgBodySize, const char *pcMsgBody)
{
    switch (usMsgID)
    {
    case 8:
        {
            if (Asura_Lobby_System::IsHostingDedicatedServer())
            {
                Asura_Chat_System::HandleData(pcMsgBody, usMsgBodySize);
            }
            else
            {

                ASURA_ASSERT(false, "Invalid text chat message");
            }
            return true;
        }
    default:
        break;
    }
    return false;
}


// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_GetPrivateSlotPassword is line 720, but line 717 is the first free one
// match: 0x010C7AA0
// Asura_LAN_Lobby_System::API_GetPrivateSlotPassword
bool Asura_LAN_Lobby_System::API_GetPrivateSlotPassword(unsigned int &uPassword)
{
    uPassword = 0xFFFFFFFF;
    return true;
} // pdbx: the closing brace's line entry is line 723
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_UpdateDebugOutput is line 726, but line 725 is the first free one
// match: 0x010C7AF0
void Asura_LAN_Lobby_System::API_UpdateDebugOutput(unsigned int &uX, unsigned int &uY)
{
    unsigned int uFreePublicSlots = GetFreeSlots(s_pxLobby, ASURA_LOBBY_SLOT_PUBLIC);
    unsigned int uFreePrivateSlots = GetFreeSlots(s_pxLobby, ASURA_LOBBY_SLOT_PRIVATE);
    Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "Free Slots (Public/Private): %d/%d", uFreePublicSlots, uFreePrivateSlots);
    uY++;
    Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "NetTransport: Port %d %s%s", Asura_NetTransport_System::GetPort(), Asura_NetTransport_System::IsInitialised() ? "[Initialised]" : "", g_bNetTransportInitialised ? "[InitialisedByLobby]" : "");
    if (Asura_Lobby_System::IsHost()) {
        Asura_DebugText::AddTextBlock(uX, uY++, 0xFFFFFFFFu, 0, "NetTransport Server Session ID: 0x%08x", Asura_NetTransport_System::GetServerSessionID());
    }
}










// match: 0x010C7F00
void Asura_LAN_Lobby_System::API_DoPlayerListAction(unsigned int uIndex)
{
    ASURA_ASSERT(s_pxLobby && uIndex < s_pxLobby->GetNumPlayers(), "should be checked by calling code");
}
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_InviteFriends is line 756, but line 762 is the first free one
// match: 0x010C7FC0
// Asura_LAN_Lobby_System::API_InviteFriends
bool Asura_LAN_Lobby_System::API_InviteFriends()
{
    return true;
} // pdbx: the closing brace's line entry is line 758
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_SetAllowJoinInProgress is line 762, but line 769 is the first free one
// match: 0x010C8000
// Asura_LAN_Lobby_System::API_SetAllowJoinInProgress
void Asura_LAN_Lobby_System::API_SetAllowJoinInProgress(const bool bAllowJoinInProgress)
{
} // pdbx: the closing brace's line entry is line 763
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_GetCurrentLobbyId is line 766, but line 775 is the first free one
// match: 0x010C8040
// Asura_LAN_Lobby_System::API_GetCurrentLobbyId
unsigned __int64 Asura_LAN_Lobby_System::API_GetCurrentLobbyId()
{
    return LANLobbyGetCurrentLobbyID();
} // pdbx: the closing brace's line entry is line 768
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_ReturnToLobby is line 771, but line 782 is the first free one
// match: 0x010C81F0
// Asura_LAN_Lobby_System::API_ReturnToLobby
bool Asura_LAN_Lobby_System::API_ReturnToLobby()
{
    if (Asura_Lobby_System::IsHost() && !g_bNetTransportInitialised) {
        Asura_NetTransport_System::Initialise();
        Asura_NetTransport_System::SetServerLANReporting(true);
        g_bNetTransportInitialised = true;
    }
    return true;
} // pdbx: the closing brace's line entry is line 784
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_JoinLobbyFromCommandLine is line 788, but line 794 is the first free one
// match: 0x010C8270
// Asura_LAN_Lobby_System::API_JoinLobbyFromCommandLine
bool Asura_LAN_Lobby_System::API_JoinLobbyFromCommandLine(const wchar_t *wszPartyDetails)
{
    char acDetails[64];
    if (wszPartyDetails != NULL) {
        Asura_PrintfToBfr(acDetails, "%S", 64u, true, wszPartyDetails);
        Asura_NetTransport_System::GetAddressFromString(acDetails, &s_pxSearchResults[0].m_xLANData.m_xAddress, &s_pxSearchResults[0].m_xLANData.m_usPort);
        if (s_pxSearchResults[0].m_xLANData.m_xAddress && s_pxSearchResults[0].m_xLANData.m_usPort) {
            Asura_Lobby_System::s_bInvitationPending = true;
            Asura_Lobby_System::s_uNumSearchResults = 1u;
            return true;
        }
    }
    return false;
} // pdbx: the closing brace's line entry is line 807






// pdbx: overlap: the first line entry of Asura_LAN_Lobby_System::API_GetMessageDebugText is line 811, but line 811 is the first free one
// match: 0x010C8400
// Asura_LAN_Lobby_System::API_GetMessageDebugText
const char *Asura_LAN_Lobby_System::API_GetMessageDebugText(unsigned int uMsgID)
{
    return NULL;
} // pdbx: the closing brace's line entry is line 813


// pdbx: overlap: the first line entry of Asura_LAN_Lobby_Player::API_GetNATType is line 820, but line 818 is the first free one
// match: 0x010C8440
// Asura_LAN_Lobby_Player::API_GetNATType
ASURA_LOBBY_NATTYPE Asura_LAN_Lobby_Player::API_GetNATType() const
{
    return ASURA_LOBBY_NATTYPE_UNKNOWN;
} // pdbx: the closing brace's line entry is line 823
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_Player::API_Initialise is line 826, but line 825 is the first free one
// match: 0x010C8480
void Asura_LAN_Lobby_Player::API_Initialise()
{
    if (Asura_Lobby_System::IsHost()) {
        m_xData.m_xSteamData.m_eUsedSlotType = ASURA_LOBBY_SLOT_INVALID;
        switch (GetAllowedSlotType()) {
        case ASURA_LOBBY_SLOT_PRIVATE:
            {
                unsigned int uFreePrivateSlots = GetFreeSlots(&m_xLobbyParent, ASURA_LOBBY_SLOT_PRIVATE);
                m_xData.m_xSteamData.m_eUsedSlotType = (uFreePrivateSlots > 0u) ? ASURA_LOBBY_SLOT_PRIVATE : ASURA_LOBBY_SLOT_PUBLIC;
            }
            break;
        case ASURA_LOBBY_SLOT_PUBLIC:
            {
                unsigned int uFreePublicSlots = GetFreeSlots(&m_xLobbyParent, ASURA_LOBBY_SLOT_PUBLIC);
                if (uFreePublicSlots > 0u) {
                    m_xData.m_xSteamData.m_eUsedSlotType = ASURA_LOBBY_SLOT_PUBLIC;
                }
            }
            break;
        default:
            {








                ASURA_ASSERTF(false, "Invalid slot type (%d) in connecting player. Refusing connection.", GetAllowedSlotType());
            }
            break;
        }
    }
} // pdbx: the closing brace's line entry is line 859
// pdbx: overlap: the first line entry of Asura_LAN_Lobby_Player::API_DoPlayerListAction is line 861, but line 864 is the first free one
// match: 0x010C8600
// Asura_LAN_Lobby_Player::API_DoPlayerListAction
void Asura_LAN_Lobby_Player::API_DoPlayerListAction(const Asura_Platform_Lobby_PlayerData &xPlatformData) const
{
} // pdbx: the closing brace's line entry is line 862
// pdbx: overlap: the first line entry of Asura_LAN_Lobby::API_AddPlayer is line 865, but line 870 is the first free one
// match: 0x010C8640
// Asura_LAN_Lobby::API_AddPlayer
bool Asura_LAN_Lobby::API_AddPlayer(const Asura_Lobby_Player &xPlayer)
{
    if (Asura_Lobby_System::IsHost()) {
        if (xPlayer.GetPlatformData().m_xSteamData.m_eUsedSlotType == -1) {
            return false;
        }
    }
    return true;
} // pdbx: the closing brace's line entry is line 876
// match: 0x010C86B0
void Asura_LAN_Lobby::API_RemovePlayer(const Asura_Lobby_Player &xPlayer, int iRSDisconnectionReason)
{
}
// match: 0x010C86F0
Asura_Lobby_Player *Asura_LAN_Lobby::API_AllocatePlayer()
{
    return new Asura_LAN_Lobby_Player(*this);
}
// match: 0x010C8C20
void Asura_LAN_Lobby::API_FillLobbyData()
{
    m_xData.m_xSteamData.m_uSessionID = Asura_NetTransport_System::GetServerSessionID();
}
// match: 0x010C8C80
void Asura_LAN_Lobby::API_UpdateAttributes()
{
}

// match: 0x010C8CC0
void Asura_LAN_Lobby_PlayerData::FillWithLocalPlayer()
{
    m_uAddress = Asura_NetTransport_System::GetNetAdapterIP(0);
    m_usPort = static_cast<unsigned short>(Asura_NetTransport_System::GetPort());
}


// match: 0x010C8D30
unsigned __int64 Asura_LAN_Lobby_ListEntry::GetLobbyId() const
{
    return LANLobbyMakeLobbyID(m_xAddress.operator unsigned int(), m_usPort);
}
// match: 0x010C8DA0
void Asura_LAN_Lobby_ListEntry::DoPlayerListAction() const
{
}








// match: 0x010C8DE0
void Asura_LAN_GameCompletionHistory::API_GetData_Start()
{





    ASURA_ASSERT(!m_bGetting && !m_bWriting, "Unexpected flags");
    if (m_bGetting) {
        return;
    }
    m_bGetting = true;
    m_bDataChanged = false;
} // pdbx: the closing brace's line entry is line 938

// pdbx: overlap: the first line entry of Asura_LAN_GameCompletionHistory::API_GetData_Update is line 942, but line 941 is the first free one
// match: 0x010C8EC0
// Asura_LAN_GameCompletionHistory::API_GetData_Update
bool Asura_LAN_GameCompletionHistory::API_GetData_Update()
{
    if (!m_bGetting) {
        return true;
    }
    m_bGetting = false;

    return true;
}


// pdbx: overlap: the first line entry of Asura_LAN_GameCompletionHistory::API_WriteData_Start is line 956, but line 953 is the first free one
// match: 0x010C8F20
// Asura_LAN_GameCompletionHistory::API_WriteData_Start
void Asura_LAN_GameCompletionHistory::API_WriteData_Start()
{
    ASURA_ASSERT(!m_bGetting && !m_bWriting, "Unexpected flags");
    if (m_bWriting) {
        return;
    }
    if (!m_bDataChanged) {

        return;
    }

    m_bDataChanged = false;
    m_bWriting = true;
}


// match: 0x010C9010
// Asura_LAN_GameCompletionHistory::API_WriteData_Update
bool Asura_LAN_GameCompletionHistory::API_WriteData_Update()
{
    if (!m_bWriting) {

        return true;
    }



    m_bWriting = false;

    return true;
}

// pdbx: globals the PDB places in Asura_LAN_Lobby.obj (their lines are not recorded):
//   0x019914B0  const float fASURA_PC_SESSION_SEARCH_TIME;
//   0x01BCF5B2  bool g_bNetTransportInitialised;
//   0x01BCF5B3  bool g_bGameInProgress;
//   0x01BCF5B4  ASURA_LAN_LOBBY_ENDGAMESTATE g_eLobbyEndGameState;
//   0x01BCF5B8  __int64 g_xSessionSearchStartTickCount;

// pdbx: functions the PDB places in Asura_LAN_Lobby.obj whose lines are in other files (or that have none):
//   0x010C9070  Asura_FixedArray<int,5>::operator[]  c:\sourcecode\asura_root\asura\independent\collections\deprecated\asura_fixedarray.h:66
//   0x010C92F0  Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_Lobby_System>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:594
//   0x010C9980  Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_GameCompletionHistory>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:594
//   0x010C9510  Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_Lobby_System>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:595
//   0x010C9BA0  Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_GameCompletionHistory>::Create  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:595
//   0x010C9190  Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_Lobby_System>::Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_Lobby_System>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:658
//   0x010C9820  Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_GameCompletionHistory>::Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_GameCompletionHistory>  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:658
//   0x010C9740  Asura_AbstractClassFactory<Asura_Lobby_System>::RegisterCreation  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:690
//   0x010C9E40  Asura_AbstractClassFactory<Asura_GameCompletionHistory>::RegisterCreation  c:\sourcecode\asura_root\asura\independent\core\asura_classfactory.h:690
//   0x010C5F90  Asura_LanGameFinder::SetRequestedServerSessionID  c:\sourcecode\asura_root\asura\independent\network\asura_langamefinder.h:41
//   0x010C83A0  Asura_NetTransport_System::GetAddressFromString  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:398
//   0x010C5F50  Asura_NetTransport_System::SetServerSessionID  c:\sourcecode\asura_root\asura\independent\network\asura_nettransport_system.h:417
//   0x010C6C90  Asura_Network_Session::GetAddress  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:77
//   0x010C6CF0  Asura_Network_Session::GetPort  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:78
//   0x010C6D30  Asura_Network_Session::GetQosPort  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:79
//   0x010C6D70  Asura_Network_Session::GetCurrentNumberOfPlayers  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:80
//   0x010C6DB0  Asura_Network_Session::GetMaxNumberOfPlayers  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:81
//   0x010C6DF0  Asura_Network_Session::GetSessionName  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:82
//   0x010C6E30  Asura_Network_Session::GetPing  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:83
//   0x010C7350  Asura_Network_Session::GetServerSessionID  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:84
//   0x010C6E70  Asura_Network_Session::GetLobbyData  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:89
//   0x010C6EB0  Asura_Network_Session::GetLobbyDataSize  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:90
//   0x010C6EF0  Asura_Network_Session_System::GetNumberOfSessions  c:\sourcecode\asura_root\asura\independent\network\asura_network_session.h:169
//   0x010C8820  Asura_NetPlayerID::Clear  c:\sourcecode\asura_root\asura\independent\network\asura_networkutilities.h:113
//   0x010C72F0  Asura_NetPort::Set  c:\sourcecode\asura_root\asura\independent\network\asura_reliablesocket.h:303
//   0x010C92B0  Asura_LAN_Lobby_System::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:30
//   0x010C93F0  Asura_LAN_Lobby_System::GetClassHash  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:30
//   0x010C9390  Asura_LAN_Lobby_System::Asura_LAN_Lobby_System  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:33
//   0x010C94B0  Asura_LAN_Lobby_System::~Asura_LAN_Lobby_System  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:35
//   0x010C6190  Asura_LAN_Lobby::Asura_LAN_Lobby  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:93
//   0x010C6280  Asura_LAN_Lobby::~Asura_LAN_Lobby  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:96
//   0x010C87A0  Asura_LAN_Lobby_Player::Asura_LAN_Lobby_Player  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:110
//   0x010C8BC0  Asura_LAN_Lobby_Player::~Asura_LAN_Lobby_Player  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:114
//   0x010C9940  Asura_LAN_GameCompletionHistory::GetStaticClassHash  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:124
//   0x010C9A80  Asura_LAN_GameCompletionHistory::GetClassHash  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:124
//   0x010C9A20  Asura_LAN_GameCompletionHistory::Asura_LAN_GameCompletionHistory  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:129
//   0x010C9B40  Asura_LAN_GameCompletionHistory::~Asura_LAN_GameCompletionHistory  c:\sourcecode\asura_root\asura\independent\network\online\api\lan\asura_lan_lobby.h:131
//   0x010C6B70  Asura_Lobby_Attributes::GetIntAttribute  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:97
//   0x010C5C90  Asura_Lobby_System::SetTCPListenPort  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:768
//   0x010C8970  Asura_Lobby_PlayerData::Asura_Lobby_PlayerData  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1295
//   0x010C88A0  Asura_Lobby_Player::Asura_Lobby_Player  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1380
//   0x010C8B10  Asura_Lobby_Player::~Asura_Lobby_Player  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1382
//   0x010C6BD0  Asura_Lobby_SearchCriterion::GetAttributeID  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1889
//   0x010C6C10  Asura_Lobby_SearchCriterion::GetSearchOperator  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1890
//   0x010C6C50  Asura_Lobby_SearchCriterion::GetValue  c:\sourcecode\asura_root\asura\independent\network\online\asura_lobby.h:1891
//   0x010C97B0  Asura_Maths::Max<unsigned short>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:57
//   0x010C9120  Asura_Maths::Min<unsigned int>  c:\sourcecode\asura_root\asura\pc\core\asura_platformmaths.h:63
//   0x010C6210  Asura_LAN_Lobby::`scalar deleting destructor'  (no line entries)
//   0x010C8AA0  Asura_Lobby_Player::`scalar deleting destructor'  (no line entries)
//   0x010C8B50  Asura_LAN_Lobby_Player::`scalar deleting destructor'  (no line entries)
//   0x010C9440  Asura_LAN_Lobby_System::`scalar deleting destructor'  (no line entries)
//   0x010C95C0  Asura_LAN_Lobby_System::Asura_LAN_Lobby_System  (no line entries)
//   0x010C9630  Asura_Lobby_System::Asura_Lobby_System  (no line entries)
//   0x010C9680  Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_Lobby_System>::`scalar deleting destructor'  (no line entries)
//   0x010C96F0  Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_Lobby_System>::~Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_Lobby_System>  (no line entries)
//   0x010C9AD0  Asura_LAN_GameCompletionHistory::`scalar deleting destructor'  (no line entries)
//   0x010C9C50  Asura_LAN_GameCompletionHistory::Asura_LAN_GameCompletionHistory  (no line entries)
//   0x010C9CC0  Asura_GameCompletionHistory::Asura_GameCompletionHistory  (no line entries)
//   0x010C9D80  Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_GameCompletionHistory>::`scalar deleting destructor'  (no line entries)
//   0x010C9DF0  Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_GameCompletionHistory>::~Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_GameCompletionHistory>  (no line entries)
//   0x01900040  `dynamic atexit destructor for 'g_xAsura_AbstractClassFactory_Registration81''  (no line entries)
//   0x01900090  `dynamic atexit destructor for 'g_xAsura_AbstractClassFactory_Registration82''  (no line entries)
