#include "Network/Steamworks/Asura_PC_Steamworks.h"
#include "Network/Steamworks/Asura_PC_SteamworksClient.h"
#include "Network/Steamworks/Asura_PC_SteamworksServer.h"
#include "Network/Steamworks/Asura_PC_SteamworksLobby.h"
#include "Network/Steamworks/Asura_PC_SteamworksStats.h"
#include "Network/Steamworks/Asura_PC_SteamworksConfig.h"
#include "Network/Asura_NetTransport_System.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_Time_System.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_Maths.h"
#include "Debugging/Asura_Logfile.h"
#include <psapi.h>

// data: 0x01A31144
static const char *szCMDLINE_OPTION_STEAM_CONNECT = "+connect";
// data: 0x01A31148
static const char *szCMDLINE_OPTION_STEAM_HOST = "+host";
// data: 0x01A3114C
static const char *szCMDLINE_OPTION_STEAM_CONNECT_LOBBY = "+connect_lobby";
// data: 0x01A31150
static const char *szCMDLINE_OPTION_STEAM_PASSWORD = "+password";

// data: 0x01E61214
static unsigned int g_uFrameNumber = 0;

// data: 0x01E61218
bool Asura_PC_Steamworks::s_bIsInitialised = false;
// data: 0x01E61219
bool Asura_PC_Steamworks::s_bServerInitialised = false;
// data: 0x01E6121A
bool Asura_PC_Steamworks::s_bSearching = false;
// data: 0x01E6121C
float Asura_PC_Steamworks::s_fSearchStartTime = 0.0f;
// data: 0x01E61220
ASURA_PC_STEAMWORKS_SEARCH_TYPE Asura_PC_Steamworks::s_eSearchType = ASURA_PC_STEAMWORKS_SEARCH_TYPE_NONE;
// data: 0x01E61224
unsigned int Asura_PC_Steamworks::s_uNumSearchResults = 0;
// data: 0x01E61228
Asura_PC_SteamServer_Data *Asura_PC_Steamworks::s_pxServerList = NULL;
// data: 0x01E61250
Asura_PC_Steamworks_ServerList Asura_PC_Steamworks::s_xServerListResponse;
// data: 0x01E61210
void *Asura_PC_Steamworks::s_xServerListRequest = NULL;
// data: 0x01E6122C
Asura_PC_SteamworksLobby_Data *Asura_PC_Steamworks::s_pxLobbyList = NULL;
// data: 0x01E61254
Asura_List<Asura_String> Asura_PC_Steamworks::s_xLobbyMetaData;
// data: 0x01E6121B
bool Asura_PC_Steamworks::s_bSteamOverlayActive = false;
// data: 0x01A31154
bool Asura_PC_Steamworks::s_bShouldUseAppMutex = true;
// data: 0x01E61260
Asura_PC_Steamworks_InviteList Asura_PC_Steamworks::s_xInviteList;
// data: 0x01A31158
ASURA_PC_STEAMWORKS_GAMESOCKET_TYPE Asura_PC_Steamworks::s_eGameSocketType = ASURA_PC_STEAMWORKS_GAMESOCKET_STEAMWORKS;

// data: 0x01E612C8
Asura_PC_Steam_Callback<LobbyMatchList_t> Asura_PC_Steamworks::s_xCallback_LobbyList(Asura_PC_Steamworks::Callback_LobbyList);
// data: 0x01E612E8
Asura_PC_Steam_Callback<LobbyDataUpdate_t> Asura_PC_Steamworks::s_xCallback_LobbyData(Asura_PC_Steamworks::Callback_LobbyData);
// data: 0x01E61308
Asura_PC_Steam_Callback<LobbyInvite_t> Asura_PC_Steamworks::s_xCallback_LobbyInvite(Asura_PC_Steamworks::Callback_LobbyInvite);
// data: 0x01E61328
Asura_PC_Steam_Callback<GameLobbyJoinRequested_t> Asura_PC_Steamworks::s_xCallback_GameJoinRequest(Asura_PC_Steamworks::Callback_GameJoinRequest);
// data: 0x01E61348
Asura_PC_Steam_Callback<GameOverlayActivated_t> Asura_PC_Steamworks::s_xCallback_OverlayToggled(Asura_PC_Steamworks::Callback_OverlayToggled);
// data: 0x01E61368
Asura_PC_Steam_Callback<SteamShutdown_t> Asura_PC_Steamworks::s_xCallback_Shutdown(Asura_PC_Steamworks::Callback_Shutdown);











































// match: 0x013FAFC0
extern "C" void Asura_Steam_DebugTextHook(int /*nSeverity*/, const char *szDebugText)
{

    ASURA_OUTPUT_TO_DEBUGGER("[Steam] %s ( severity %d )\n", szDebugText);
}

// match: 0x013FB020
Asura_PC_Steamworks::Asura_PC_Steamworks()
{
}
// match: 0x013FB060
Asura_PC_Steamworks::~Asura_PC_Steamworks()
{
}

// match: 0x013FB0A0
void Asura_PC_Steamworks::Initialise(const bool /*bRegisterCallbacks*/)
{

    s_bServerInitialised = true;
    Asura_PC_SteamworksServer::Initialise();
}








































































































// match: 0x013FB0F0
void Asura_PC_Steamworks::Update()
{
    if (g_uFrameNumber == Asura_Timers::GetFrameNumber())
    {
        return;
    }

    g_uFrameNumber = Asura_Timers::GetFrameNumber();

    if (s_bServerInitialised)
    {
        Asura_PC_SteamworksServer::Update();
        return;
    }

    if (!IsInitialised())
    {

        ASURA_ASSERT(false, "Steamworks not initialised");
        return;
    }

    SteamAPI_RunCallbacks();

    if (s_bSearching)
    {
        if (Asura_Timers::GetLocalUnscaledTime() - s_fSearchStartTime > 20.0f)
        {
            s_bSearching = false;
            if (s_eSearchType == ASURA_PC_STEAMWORKS_SEARCH_TYPE_SERVER)
            {
                SteamMatchmakingServers()->ReleaseRequest(s_xServerListRequest);
                s_xServerListRequest = NULL;
            }
        }
    }

    Asura_PC_SteamworksClient::Update();
    Asura_PC_SteamworksServer::Update();
    Asura_PC_SteamworksLobby_System::Update();
    Asura_PC_SteamworksStats::Update();
}



// match: 0x013FB2E0
void Asura_PC_Steamworks::Shutdown()
{
    if (s_bServerInitialised)
    {
        Asura_PC_SteamworksServer::Shutdown();
        s_bServerInitialised = false;
        return;
    }

    if (!s_bIsInitialised)
    {
        return;
    }




    ASURA_ASSERT(!Asura_PC_SteamworksServer::IsServerRunning(), "A steam server is still running, should have been shutdown by now");
    ASURA_ASSERT(!Asura_PC_SteamworksClient::IsConnectedToServer(), "Our steam client is still conencted to a server, should have been disconnected by now");

    ClearSearch();

    Asura_PC_SteamworksClient::Shutdown();
    Asura_PC_SteamworksServer::Shutdown();
    Asura_PC_SteamworksLobby_System::Shutdown();
    Asura_PC_SteamworksStats::Shutdown();

    s_bIsInitialised = false;

    SteamAPI_Shutdown();
}





// match: 0x013FB4A0
void Asura_PC_Steamworks::PreAudioReset()
{
    Asura_PC_SteamworksClient::PreAudioReset();
}


// match: 0x013FB4F0
const char *Asura_PC_Steamworks::GetStringFromAddress(const Asura_NetAddress &xAddress, unsigned short usPort)
{
    if (!xAddress.GetAsCSteamID().IsValid())
    {
        static char acAddress[22];
        Asura_PrintfToBfr(acAddress, "%u.%u.%u.%u:%u", sizeof(acAddress), true,
            (xAddress.m_uAddress >> 24) & 0xFF,
            (xAddress.m_uAddress >> 16) & 0xFF,
            (xAddress.m_uAddress >> 8) & 0xFF,
            xAddress.m_uAddress & 0xFF,
            usPort);
        return acAddress;
    }
    else
    {
        static char acAddress[32];
        unsigned __int64 ulId = xAddress.m_uSteamID;
        int iPos = 0;
        for (int i = 8; i > 0; --i)
        {
            unsigned char ucByte = static_cast<unsigned char>((ulId >> ((i - 1) * 8)) & 0xFF);
            acAddress[iPos++] = '0' + (ucByte / 100);
            ucByte %= 100;
            acAddress[iPos++] = '0' + (ucByte / 10);
            ucByte %= 10;
            acAddress[iPos++] = '0' + ucByte;
            if (i > 1)
            {
                acAddress[iPos++] = '.';
            }
        }
        acAddress[iPos] = '\0';
        return acAddress;
    }
}



// match: 0x013FB700
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_PC_Steamworks::GetAddressFromString(const char *szAddress, Asura_NetAddress *pxAddress, unsigned short *pusPort)
{
    if (pusPort)
    {
        *pusPort = 0;
    }
    *pxAddress = Asura_NetAddress();

    if (szAddress == NULL || szAddress[0] == '\0')
    {
        return false;
    }

    char acAddressCopy[32];
    strncpy(acAddressCopy, szAddress, 31);
    acAddressCopy[31] = '\0';

    int iDots = 0;
    for (int i = 0; acAddressCopy[i] != '\0' && i < 32; ++i)
    {
        if (acAddressCopy[i] == '.')
        {
            ++iDots;
        }
    }

    if (iDots == 3)
    {
        if (pusPort)
        {
            char *szPort = strchr(acAddressCopy, ':');
            if (szPort == NULL)
            {
                *pusPort = 0;
            }
            else
            {
                int iPort = atoi(szPort + 1);
                if (iPort == 0 && szPort[1] != '0')
                {
                    *pusPort = 0;
                    return false;
                }
                if (iPort < 0 || iPort > 65535)
                {
                    *pusPort = 0;
                    return false;
                }
                else
                {
                    *pusPort = static_cast<unsigned short>(iPort);
                }
                *szPort = '\0';
            }
        }

        int iPos = 0;
        for (int i = 0; i < 4; ++i)
        {
            unsigned char ucByte = 0;
            for (int j = 0; j < 3; ++j)
            {
                if (acAddressCopy[iPos] <= '9' && acAddressCopy[iPos] >= '0')
                {
                    ucByte = ucByte * 10 + (acAddressCopy[iPos] - '0');
                    ++iPos;
                }
                else if ((acAddressCopy[iPos] == '.' || i == 3) && j > 0)
                {
                    j = 3;
                }
                else
                {
                    if (pusPort)
                    {
                        *pusPort = 0;
                    }
                    *pxAddress = Asura_NetAddress();
                    return false;
                }
            }
            pxAddress->m_uAddress = (pxAddress->m_uAddress << 8) + ucByte;
            if (i == 3)
            { // RULE-EXCEPTION: R17, empty if-branch emits jne+jmp required by target bytes
            }
            else
            {
                if (acAddressCopy[iPos] == '.')
                {
                    ++iPos;
                }
                else
                {
                    return false;
                }
            }
        }
        return true;
    }
    else if (iDots == 7)
    {
        int iPos = 0;
        unsigned __int64 ulId = 0;
        for (int i = 0; i < 8; ++i)
        {
            unsigned char ucByte = 0;
            for (int j = 0; j < 3; ++j)
            {
                if (szAddress[iPos] <= '9' && szAddress[iPos] >= '0')
                {
                    ucByte = ucByte * 10 + (szAddress[iPos] - '0');
                    ++iPos;
                }
                else if ((szAddress[iPos] == '.' || i == 7) && j > 0)
                {
                    j = 3;
                }
                else
                {
                    pxAddress->m_uSteamID = 0;
                    return false;
                }
            }
            ulId = (ulId << 8) + ucByte;
            if (i == 7)
            { // RULE-EXCEPTION: R17, empty if-branch emits jne+jmp required by target bytes
            }
            else
            {
                if (acAddressCopy[iPos] == '.')
                {
                    pxAddress->m_uSteamID = 0;
                    ++iPos;
                }
                else
                {
                    return false;
                }
            }
        }
        pxAddress->m_uSteamID = ulId;
        return true;
    }
    else
    {
        return false;
    }
}




// match: 0x013FBD30
void Asura_PC_Steamworks::BeginServerSearch(const ASURA_PC_STEAMWORKS_SERVER_TYPE eServerType, const Asura_PC_Steamworks_KeyValuePair *pxFilters, unsigned int uNumFilters)
{
    if (!IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }



    if (s_bSearching) { ASURA_ASSERT(false, "A search is already being conducted, please wait for it to finish before starting a new search"); return; }



    ASURA_ASSERT(s_eSearchType == ASURA_PC_STEAMWORKS_SEARCH_TYPE_NONE, "Search type not reset, did you forget to call 'ClearSearch()'?");



    if (s_pxServerList != NULL) { ASURA_ASSERT(false, "server list is not null?"); ClearSearch(); }





    if (!SteamMatchmakingServers() || !SteamUtils()) { ASURA_ASSERT(false, "Missing steam API objects, cannot begin server search"); return; }

    s_fSearchStartTime = Asura_Timers::GetLocalUnscaledTime();
    s_bSearching = true;
    s_eSearchType = ASURA_PC_STEAMWORKS_SEARCH_TYPE_SERVER;

    switch (eServerType)
    {
    case ASURA_PC_STEAMWORKS_SERVER_INTERNET:
        {
            const unsigned int uMaxFilters = 16;





            ASURA_ASSERT(uNumFilters < uMaxFilters, "server searching can only take up to 16 filters");

            MatchMakingKeyValuePair_t axSteamFilters[uMaxFilters + 1];
            for (unsigned int uFilter = 0; uFilter < Asura_Maths::Min<unsigned int>(uMaxFilters, uNumFilters); ++uFilter)
            {
                Asura_PrintfToBfr(axSteamFilters[uFilter].m_szKey, "%s", 32, true, pxFilters[uFilter].GetKey());
                Asura_PrintfToBfr(axSteamFilters[uFilter].m_szValue, "%s", 128, true, pxFilters[uFilter].GetValue());
            }

            Asura_StringUtil::Copy(axSteamFilters[uNumFilters].m_szKey, "gamedir", 32);
            Asura_StringUtil::Copy(axSteamFilters[uNumFilters].m_szValue, "sniperv2", 128);
            ++uNumFilters;

            MatchMakingKeyValuePair_t *pxSteamFilters = axSteamFilters;




            ASURA_ASSERT(!s_xServerListRequest, "already searching?");
            s_xServerListRequest = SteamMatchmakingServers()->RequestInternetServerList(SteamUtils()->GetAppID(), &pxSteamFilters, uNumFilters, &s_xServerListResponse);
        }
        break;
    case ASURA_PC_STEAMWORKS_SERVER_LAN:
        {

        ASURA_ASSERT(!s_xServerListRequest, "already searching?");
        s_xServerListRequest = SteamMatchmakingServers()->RequestLANServerList(SteamUtils()->GetAppID(), &s_xServerListResponse);
        }
        break;
    }

    s_pxServerList = new Asura_PC_SteamServer_Data[512];
    s_uNumSearchResults = 0;
}

// match: 0x013FC680
bool Asura_PC_Steamworks::IsSearchFinished()
{
    ASURA_ASSERT(s_eSearchType != ASURA_PC_STEAMWORKS_SEARCH_TYPE_NONE, "No search is being conducted");
    return !s_bSearching;
}


// match: 0x013FC730
const Asura_PC_SteamServer_Data *Asura_PC_Steamworks::GetServerSearchResult(const unsigned int uResult)
{
    if (s_bSearching)
    {
        ASURA_ASSERT(false, "A search is being conducted, please wait for it to finish");
        return NULL;
    }
    if (s_eSearchType != ASURA_PC_STEAMWORKS_SEARCH_TYPE_SERVER)
    {
        ASURA_ASSERT(false, "No server search has been conducted");
        return NULL;
    }

    if (uResult >= s_uNumSearchResults)
    {
        return NULL;
    }

    return &s_pxServerList[uResult];
}

// match: 0x013FC880
unsigned int Asura_PC_Steamworks::GetNumSearchResults()
{
    if (s_bSearching)
    {
        ASURA_ASSERT(false, "A search is being conducted, please wait for it to finish");
        return 0;
    }

    return s_uNumSearchResults;
}
// match: 0x013FC940
void Asura_PC_Steamworks::ClearSearch()
{
    if (s_pxServerList != NULL)
    {
        delete[] s_pxServerList;
        s_pxServerList = NULL;
    }

    if (s_pxLobbyList != NULL)
    {
        delete[] s_pxLobbyList;
        s_pxLobbyList = NULL;
    }

    while (!s_xLobbyMetaData.IsEmpty())
    {
        delete s_xLobbyMetaData.PopHeadObject();
    }

    s_uNumSearchResults = 0;
    s_bSearching = false;
    s_eSearchType = ASURA_PC_STEAMWORKS_SEARCH_TYPE_NONE;
}


// match: 0x013FCC10
void Asura_PC_Steamworks::BeginLobbySearch(const Asura_PC_Steamworks_LobbyFilter *pxFilters, const unsigned int uNumFilters, const Asura_List<Asura_String> *pxMetaData, const unsigned int uMinFreeSlots)
{
    if (!IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }



    if (s_bSearching) { ASURA_ASSERT(false, "A search is already being conducted, please wait for it to finish before starting a new search"); return; }



    ASURA_ASSERT(s_eSearchType == ASURA_PC_STEAMWORKS_SEARCH_TYPE_NONE, "Search type not reset, did you forget to call 'ClearSearch()'?");



    if (s_pxLobbyList != NULL) { ASURA_ASSERT(false, "Lobby list is not null?"); ClearSearch(); }





    if (!SteamMatchmaking()) { ASURA_ASSERT(false, "Missing steam API objects, cannot begin server search"); return; }



    s_pxLobbyList = new Asura_PC_SteamworksLobby_Data[512];
    s_uNumSearchResults = 0;

    while (!s_xLobbyMetaData.IsEmpty())
    {
        delete s_xLobbyMetaData.PopHeadObject();
    }

    if (pxMetaData)
    {
        for (Asura_List_ConstIt<Asura_String> xIter(*pxMetaData); !xIter.Done(); xIter.Next())
        {





            Asura_String *pxNewString = new Asura_String(*xIter.GetCurrent());
            s_xLobbyMetaData.AddToList(pxNewString, true);
        }
    }

    for (unsigned int uFilter = 0; uFilter < uNumFilters; ++uFilter)
    {
        ELobbyComparison eComparisonType = k_ELobbyComparisonEqual;
        switch (pxFilters[uFilter].m_eOperator)
        {
        case ASURA_PC_STEAMWORKS_FILTER_OP_EQUAL: eComparisonType = k_ELobbyComparisonEqual; break;
        case ASURA_PC_STEAMWORKS_FILTER_OP_LESS_EQUAL: eComparisonType = k_ELobbyComparisonEqualToOrLessThan; break;
        case ASURA_PC_STEAMWORKS_FILTER_OP_GREAT_EQUAL: eComparisonType = k_ELobbyComparisonEqualToOrGreaterThan; break;
        case ASURA_PC_STEAMWORKS_FILTER_OP_NOT_EQUAL: eComparisonType = k_ELobbyComparisonNotEqual; break;



        default:
            ASURA_ASSERT(false, "Unknown filter operator");
            break;
        }
        SteamMatchmaking()->AddRequestLobbyListNumericalFilter(pxFilters[uFilter].m_szKey, pxFilters[uFilter].m_iValue, eComparisonType);
    }

    SteamMatchmaking()->AddRequestLobbyListFilterSlotsAvailable(uMinFreeSlots);

    s_fSearchStartTime = Asura_Timers::GetLocalUnscaledTime();
    s_bSearching = true;
    s_eSearchType = ASURA_PC_STEAMWORKS_SEARCH_TYPE_LOBBY;

    unsigned __int64 xResult = SteamMatchmaking()->RequestLobbyList();
    s_xCallback_LobbyList.Set(xResult);
}





// match: 0x013FD370
const Asura_PC_SteamworksLobby_Data *Asura_PC_Steamworks::GetLobbySearchResult(const unsigned int uResult)
{
    if (s_bSearching)
    {
        ASURA_ASSERT(false, "A search is being conducted, please wait for it to finish");
        return NULL;
    }
    if (s_eSearchType != ASURA_PC_STEAMWORKS_SEARCH_TYPE_LOBBY)
    {
        ASURA_ASSERT(false, "No lobby search has been conducted");
        return NULL;
    }

    if (uResult >= s_uNumSearchResults)
    {
        return NULL;
    }

    return &s_pxLobbyList[uResult];
}

// match: 0x013FD4C0
void Asura_PC_Steamworks::Callback_LobbyList(const LobbyMatchList_t *const pxParam)
{
    if (s_pxLobbyList == NULL)
    {
        return;
    }

    s_uNumSearchResults = Asura_Maths::Min<unsigned int>(pxParam->m_nLobbiesMatching, 512);

    unsigned int uResult = 0;
    for (int iLobby = 0; iLobby < static_cast<int>(s_uNumSearchResults); ++iLobby)
    {
        s_pxLobbyList[uResult].m_xSteamID = SteamMatchmaking()->GetLobbyByIndex(iLobby);

        Asura_PC_SteamworksLobby *pxLobby = Asura_PC_SteamworksLobby_System::GetLobby(s_pxLobbyList[uResult].m_xSteamID);
        if (pxLobby && pxLobby->OwnerIsMe())
        {
            continue;
        }

        SteamMatchmaking()->RequestLobbyData(s_pxLobbyList[uResult].m_xSteamID);
        ++uResult;
    }

    s_uNumSearchResults = uResult;

    if (s_uNumSearchResults == 0)
    {
        s_bSearching = false;
    }
}




// match: 0x013FD6B0
// stop: 0 bytes differ, relocation CRC 0x1EB76752 vs 0xC846D5E2 ($LN/ucIgnore scope labels)
void Asura_PC_Steamworks::Callback_LobbyData(const LobbyDataUpdate_t *const pxParam)
{
    if (s_bSearching)
    {
        bool bFound = false;
        for (unsigned int uLobby = 0; uLobby < s_uNumSearchResults; ++uLobby)
        {
            if (s_pxLobbyList[uLobby].m_xSteamID == pxParam->m_ulSteamIDLobby)
            {
                s_pxLobbyList[uLobby].m_bMetaDataReceived = true;

                for (Asura_List_It<Asura_String> xIter(s_xLobbyMetaData); !xIter.Done(); xIter.Next())
                {
                    Asura_String *pxKey = xIter.GetCurrent();





                    Asura_PC_Steamworks_KeyValuePair *pxMetaDataEntry = new Asura_PC_Steamworks_KeyValuePair();
                    if (pxMetaDataEntry)
                    {
                        const char *pcValue = SteamMatchmaking()->GetLobbyData(s_pxLobbyList[uLobby].m_xSteamID, pxKey->GetString());
                        pxMetaDataEntry->SetKey(pxKey->GetString());
                        pxMetaDataEntry->SetValue(pcValue);
                        s_pxLobbyList[uLobby].m_xMetaData.AddToList(pxMetaDataEntry, true);
                    }
                }

                const char *pcValue = SteamMatchmaking()->GetLobbyData(s_pxLobbyList[uLobby].m_xSteamID, szASURA_PC_STEAM_HOSTNAME);
                if (pcValue)
                {
                    Asura_StringUtil::UTF8ToUTF16(pcValue, s_pxLobbyList[uLobby].m_wszHostName, 64);
                }
                else
                {
                    s_pxLobbyList[uLobby].m_wszHostName[0] = 0;
                }

                pcValue = SteamMatchmaking()->GetLobbyData(s_pxLobbyList[uLobby].m_xSteamID, szASURA_PC_STEAM_HOSTID);
                if (pcValue)
                {
                    unsigned __int64 uID;
                    Asura_StringUtil::GetIntegralValue<unsigned __int64>(pcValue, &uID, true);
                    s_pxLobbyList[uLobby].m_xOwnerSteamID.SetFromUint64(uID);
                }

                if (!pcValue || !s_pxLobbyList[uLobby].m_xOwnerSteamID.IsValid())
                {
                    s_pxLobbyList[uLobby].m_xOwnerSteamID.SetFromUint64(0);
                }

                bFound = true;
                break;
            }
        }

        if (bFound)
        {
            for (unsigned int uLobby = 0; uLobby < s_uNumSearchResults; ++uLobby)
            {
                if (!s_pxLobbyList[uLobby].m_bMetaDataReceived)
                {
                    return;
                }
            }
        }
        s_bSearching = false;
        return;
    }

    if (pxParam->m_ulSteamIDLobby == pxParam->m_ulSteamIDMember)
    {
        Asura_PC_SteamworksLobby *pxLobby = Asura_PC_SteamworksLobby_System::GetLobby(pxParam->m_ulSteamIDLobby);
        if (pxLobby)
        {
            pxLobby->RefreshMetaData();
        }
        return;
    }










    ASURA_ASSERT(false, "unhandled lobby member update");
}



// match: 0x013FDDD0
void Asura_PC_Steamworks::Callback_LobbyInvite(const LobbyInvite_t *const pxParam)
{
    s_xInviteList.AddEntry(pxParam->m_ulSteamIDLobby);
}





// match: 0x013FDE40
void Asura_PC_Steamworks::Callback_GameJoinRequest(const GameLobbyJoinRequested_t *const pxParam)
{
    CSteamID xLobbySteamID = CSteamID(pxParam->m_steamIDLobby);
    if (Asura_PC_SteamworksLobby_System::GetLobby(xLobbySteamID))
    {
        return;
    }
    Asura_PC_SteamworksConfig::SetLobby(xLobbySteamID);
}




// match: 0x013FDF20
void Asura_PC_Steamworks::ShowSteamOverlay(const ASURA_PC_STEAMWORKS_OVERLAY eOverlay)
{
    if (!IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }

    if (SteamFriends() && SteamUtils())
    {
        switch (eOverlay)
        {
        case ASURA_PC_STEAMWORKS_OVERLAY_FRIENDS: SteamFriends()->ActivateGameOverlay("Friends"); break;
        case ASURA_PC_STEAMWORKS_OVERLAY_COMMUNITY: SteamFriends()->ActivateGameOverlay("Community"); break;
        case ASURA_PC_STEAMWORKS_OVERLAY_PLAYERS: SteamFriends()->ActivateGameOverlay("Players"); break;
        case ASURA_PC_STEAMWORKS_OVERLAY_SETTINGS: SteamFriends()->ActivateGameOverlay("Settings"); break;
        case ASURA_PC_STEAMWORKS_OVERLAY_STORE: SteamFriends()->ActivateGameOverlayToStore(SteamUtils()->GetAppID()); break;
        }
    }
}
// match: 0x013FE200
void Asura_PC_Steamworks::ShowSteamOverlayToUser(const CSteamID eUser, bool bChat)
{
    if (!IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }
    if (SteamFriends() && SteamUtils())
    {
        SteamFriends()->ActivateGameOverlayToUser(bChat ? "chat" : "steamid", eUser);
    }
}

// match: 0x013FE360
void Asura_PC_Steamworks::ShowSteamOverlayToWebPage(const char *const pchURL)
{
    if (!IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }
    if (SteamFriends() && SteamUtils())
    {
        SteamFriends()->ActivateGameOverlayToWebPage(pchURL);
    }
}

// match: 0x013FE490
bool Asura_PC_Steamworks::ShouldCreateAppMutex()
{
    if (!s_bShouldUseAppMutex)
    {
        return false;
    }

    HANDLE hToken;
    if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken))
    {

















        ASURA_ASSERT(false, "Failed to open process token");
        return true;
    }

    LUID xCurrentValue;
    if (!LookupPrivilegeValueA(NULL, "SeDebugPrivilege", &xCurrentValue))
    {
        CloseHandle(hToken);
        return true;
    }

    TOKEN_PRIVILEGES xToken;
    xToken.PrivilegeCount = 1;
    xToken.Privileges[0].Luid = xCurrentValue;
    xToken.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

    if (!AdjustTokenPrivileges(hToken, FALSE, &xToken, sizeof(TOKEN_PRIVILEGES), NULL, NULL))
    {
        CloseHandle(hToken);
        return true;
    }

    DWORD uProcesses[512];
    DWORD uBytesWritten;
    if (!EnumProcesses(uProcesses, sizeof(uProcesses), &uBytesWritten))
    {
        return true;
    }

    const unsigned int uItems = uBytesWritten / sizeof(DWORD);
    for (unsigned int uProc = 0; uProc < uItems; ++uProc)
    {
        if (uProcesses[uProc] == 0)
        {
            continue;
        }

        HANDLE xProcess = OpenProcess(PROCESS_QUERY_INFORMATION | PROCESS_VM_READ, FALSE, uProcesses[uProc]);
        if (xProcess == NULL)
        {
            continue;
        }

        char szProcName[64];
        szProcName[0] = '\0';
        const DWORD uWritten = GetModuleBaseNameA(xProcess, NULL, szProcName, sizeof(szProcName));
        CloseHandle(xProcess);

        if (uWritten == 0)
        {
            continue;
        }

        if (strnicmp(szProcName, "steam.exe", uWritten) == 0)
        {
            return true;
        }
    }

    return false;
}


// match: 0x013FE890
void Asura_PC_Steamworks::Callback_OverlayToggled(const GameOverlayActivated_t *const pxParam)
{
    if (pxParam)
    {
        s_bSteamOverlayActive = (pxParam->m_bActive != 0);
    }
}








// match: 0x013FE8E0
void Asura_PC_Steamworks::Callback_Shutdown(const SteamShutdown_t *const pxParam)
{
    if (pxParam)
    {
        Project_PrepareToShutdown();
        Asura_MemoryManagement_System::SetReportMemoryLeaksOnShutdown(false);
        AsuraAssert_SetIgnoreAll(true);
        _exit(-1);
    }
}






// match: 0x013FE960
bool Asura_PC_Steamworks::IsSteamOverlayActive()
{
    if (s_bServerInitialised)
    {
        return false;
    }

    return s_bSteamOverlayActive;
}
// match: 0x013FE9B0
ASURA_PC_STEAMWORKS_SEARCH_TYPE Asura_PC_Steamworks::GetSearchType()
{
    return s_eSearchType;
}

// match: 0x013FE9F0
bool Asura_PC_Steamworks::IsSteamCommandLineParam(const char *szParam)
{
    if (strncmp(szParam, szCMDLINE_OPTION_STEAM_CONNECT, strlen(szCMDLINE_OPTION_STEAM_CONNECT)) == 0)
    {
        return true;
    }
    if (strncmp(szParam, szCMDLINE_OPTION_STEAM_HOST, strlen(szCMDLINE_OPTION_STEAM_HOST)) == 0)
    {
        return true;
    }
    if (strncmp(szParam, szCMDLINE_OPTION_STEAM_CONNECT_LOBBY, strlen(szCMDLINE_OPTION_STEAM_CONNECT_LOBBY)) == 0)
    {
        return true;
    }
    if (strncmp(szParam, szCMDLINE_OPTION_STEAM_PASSWORD, strlen(szCMDLINE_OPTION_STEAM_PASSWORD)) == 0)
    {
        return true;
    }
    return false;
}





// match: 0x013FEB40
void Asura_PC_Steamworks::DealWithCommandLineParam(const char *szParam, const char *szArg)
{
    if (strncmp(szParam, szCMDLINE_OPTION_STEAM_HOST, strlen(szCMDLINE_OPTION_STEAM_HOST)) == 0)
    {
        Asura_PC_SteamworksConfig::SetServer(szArg);
        return;
    }
    if (strncmp(szParam, szCMDLINE_OPTION_STEAM_CONNECT_LOBBY, strlen(szCMDLINE_OPTION_STEAM_CONNECT_LOBBY)) == 0)
    {
        Asura_PC_SteamworksConfig::SetLobby(szArg);
        return;
    }
    if (strncmp(szParam, szCMDLINE_OPTION_STEAM_CONNECT, strlen(szCMDLINE_OPTION_STEAM_CONNECT)) == 0)
    {
        Asura_PC_SteamworksConfig::SetClient(szArg);
        return;
    }
    if (strncmp(szParam, szCMDLINE_OPTION_STEAM_PASSWORD, strlen(szCMDLINE_OPTION_STEAM_PASSWORD)) == 0)
    {
        Asura_PC_SteamworksConfig::SetPassword(szArg);
    }
}





// match: 0x013FECC0
bool Asura_PC_Steamworks::HasInviteForLobby(const CSteamID &xLobbyID)
{
    return s_xInviteList.FindEntry(xLobbyID);
}
// match: 0x013FED10
void Asura_PC_Steamworks::SetGameSocketType(ASURA_PC_STEAMWORKS_GAMESOCKET_TYPE eType)
{
    ASURA_ASSERT(!Asura_NetTransport_System::HasSocket(), "Can't change socket type while a socket is active");
    if (!Asura_NetTransport_System::HasSocket())
    {
        s_eGameSocketType = eType;
    }
}
// match: 0x013FEE10
void Asura_PC_Steamworks::RegisterConsoleCmds()
{
    if (!IsInitialised()) { ASURA_ASSERT(false, "Steamworks not initialised"); return; }

    Asura_CommandConsole::AddCmd(L"Network.Steam.Status", ConsoleCmd_SteamworksStatus);
    Asura_CommandConsole::AddCmd(L"Network.Steam.Voice.Enable", ConsoleCmd_StartVoiceRecording);
    Asura_CommandConsole::AddCmd(L"Network.Steam.Voice.Disable", ConsoleCmd_StopVoiceRecording);
    Asura_CommandConsole::AddCmd(L"Network.Steam.Voice.IsEnabled", ConsoleCmd_IsVoiceRecording);
    Asura_PC_SteamworksClient::RegisterConsoleCmds();
}





// match: 0x013FEF20
bool Asura_PC_Steamworks::ConsoleCmd_SteamworksStatus(bool bHelp)
{
    if (!bHelp)
    {
        if (IsInitialised())
        {
            Asura_CommandConsole::Printf(L"Steamworks client is initialised\n");
        }
    }
    return true;
}



// match: 0x013FEF90
bool Asura_PC_Steamworks::ConsoleCmd_StartVoiceRecording(bool bHelp)
{
    if (!bHelp)
    {
        if (IsInitialised())
        {
            Asura_PC_SteamworksClient::StartVoiceRecording();
        }
        else
        {
            Asura_CommandConsole::Printf(L"Steamworks client is not initialised\n");
        }
    }
    return true;
}
// match: 0x013FF010
bool Asura_PC_Steamworks::ConsoleCmd_StopVoiceRecording(bool bHelp)
{
    if (!bHelp)
    {
        if (IsInitialised())
        {
            Asura_PC_SteamworksClient::StopVoiceRecording();
        }
        else
        {
            Asura_CommandConsole::Printf(L"Steamworks client is not initialised\n");
        }
    }
    return true;
}

// match: 0x013FF090
bool Asura_PC_Steamworks::ConsoleCmd_IsVoiceRecording(bool bHelp)
{
    if (!bHelp)
    {
        if (IsInitialised())
        {
            if (Asura_PC_SteamworksClient::IsVoiceRecordingActive())
            {
                Asura_CommandConsole::Printf(L"1");
            }
            else
            {
                Asura_CommandConsole::Printf(L"0");
            }
        }
    }
    return true;
}





// match: 0x013FF160
void Asura_PC_Steamworks_ServerList::ServerResponded(void *hRequest, int iServer)
{
    if (Asura_PC_Steamworks::IsSearchFinished())
    {
        return;
    }

    if (Asura_PC_Steamworks::s_uNumSearchResults == 512)
    {
        return;
    }

    gameserveritem_t *pxServer = NULL;
    pxServer = SteamMatchmakingServers()->GetServerDetails(hRequest, iServer);
    if (pxServer != NULL)
    {
        Asura_PC_SteamServer_Data &xEntry = Asura_PC_Steamworks::s_pxServerList[Asura_PC_Steamworks::s_uNumSearchResults];
        xEntry.m_xSteamID = pxServer->m_steamID;
        xEntry.m_uAddress = pxServer->m_NetAdr.GetIP();
        xEntry.m_usPort = pxServer->m_NetAdr.GetConnectionPort();
        xEntry.m_ucNumPlayers = static_cast<unsigned char>(pxServer->m_nPlayers);
        xEntry.m_ucMaxPlayers = static_cast<unsigned char>(pxServer->m_nMaxPlayers);
        xEntry.m_uPing = pxServer->m_nPing;
        Asura_PrintfToBfr(xEntry.m_szName, "%s", sizeof(xEntry.m_szName), true, pxServer->GetName());
        Asura_PrintfToBfr(xEntry.m_szMap, "%s", 64, true, pxServer->m_szMap);
        Asura_PrintfToBfr(xEntry.m_szBroadcastData, "%s", sizeof(xEntry.m_szBroadcastData), true, pxServer->m_szGameTags);
        ++Asura_PC_Steamworks::s_uNumSearchResults;
    }
}









// match: 0x013FF590
void Asura_PC_Steamworks_ServerList::ServerFailedToRespond(void * /*hRequest*/, int /*iServer*/)
{}


// match: 0x013FF5D0
void Asura_PC_Steamworks_ServerList::RefreshComplete(void *hRequest, EMatchMakingServerResponse /*response*/)
{

    if (Asura_PC_Steamworks::IsSearchFinished())
    {
        return;
    }
    if (Asura_PC_Steamworks::s_bSearching)
    {
        Asura_PC_Steamworks::s_bSearching = false;
        ASURA_ASSERT(hRequest == Asura_PC_Steamworks::s_xServerListRequest, "unexpected callback");
    }

    if (Asura_PC_Steamworks::s_xServerListRequest == hRequest)
    {
        SteamMatchmakingServers()->ReleaseRequest(Asura_PC_Steamworks::s_xServerListRequest);
        Asura_PC_Steamworks::s_xServerListRequest = NULL;
    }
}


// match: 0x013FF710
Asura_PC_Steamworks_InviteList::Asura_PC_Steamworks_InviteList()
    : m_uCurrentEntry(8)
    , m_uNumEntries(0)
{
}
// match: 0x013FF760
void Asura_PC_Steamworks_InviteList::AddEntry(const CSteamID &xEntry)
{
    if (FindEntry(xEntry))
    {
        return;
    }

    ++m_uCurrentEntry;
    if (m_uCurrentEntry >= 12)
    {
        m_uCurrentEntry = 0;
    }

    if (m_uNumEntries >= 12)
    {
        ASURA_OUTPUT_TO_DEBUGGER("Overwriting 0x%016llx on invite list\n", m_auEntries[m_uCurrentEntry]);
    }
    else
    {
        ++m_uNumEntries;
    }

    ASURA_OUTPUT_TO_DEBUGGER("Adding 0x%016llx to invite list\n", xEntry.ConvertToUint64());
    m_auEntries[m_uCurrentEntry] = xEntry.ConvertToUint64();
}
// match: 0x013FF870
bool Asura_PC_Steamworks_InviteList::FindEntry(const CSteamID &xEntry) const
{
    return FindEntry(xEntry.ConvertToUint64());
}
// match: 0x013FF8F0
bool Asura_PC_Steamworks_InviteList::FindEntry(const unsigned __int64 &uEntry) const
{
    unsigned int uNumEntries = m_uNumEntries;
    unsigned int uCurrentEntry = m_uCurrentEntry;

    while (uNumEntries--)
    {
        if (m_auEntries[uCurrentEntry] == uEntry)
        {
            return true;
        }
        if (uCurrentEntry == 0)
        {
            uCurrentEntry = 12;
        }
        --uCurrentEntry;
    }

    return false;
}

// match: 0x013FF9F0
void Asura_PC_Steamworks_InviteList::DebugListEntries()
{
    ASURA_OUTPUT_TO_DEBUGGER("List contains %d invites(s)\n", m_uNumEntries);

    unsigned int uNumEntries = m_uNumEntries;
    unsigned int uCurrentEntry = m_uCurrentEntry;

    while (uNumEntries--)
    {
        ASURA_OUTPUT_TO_DEBUGGER("Invite %d: 0x%016llx\n", uNumEntries, m_auEntries[uCurrentEntry]);
        if (uCurrentEntry == 0)
        {
            uCurrentEntry = 12;
        }
        --uCurrentEntry;
    }
}
