#include "Network/Online/API/Asura_NetAPIManager.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Asura_NetworkUtilities.h"
#include "Network/Online/Asura_FriendsList.h"
#include "Network/Online/Asura_Lobby.h"
#include "Network/Online/Asura_Chat.h"
#include "Network/Online/Asura_Leaderboards.h"
#include "Network/Online/Asura_SinglePlayerStats.h"
#include "Interface/Asura_CommandConsole.h"
#include "Debugging/Asura_Logfile.h"

// data: 0x01BCF53C
bool Asura_NetAPIManager::s_bInitialised = false;
// data: 0x01BCF53D
bool Asura_NetAPIManager::s_bCreatedFullClasses = false;
// data: 0x01BCF540
unsigned int Asura_NetAPIManager::s_uActiveAPI = 0;










































// match: 0x010BF680
static const char *GetAPIName_Internal(unsigned int uAPI)
{
    switch (uAPI) {
    case 0xA842B699:
        return "LAN";
    case 0xA842C7CB:
        return "PSN";
    case 0xE40B64BF:
        return "XboxLive";
    case 0xA2DAA650:
        return "Steam";
    case 0x753025C7:
        return "Game Center";
    case 0xBC06298A:
        return "GameSpy";
    case 0xB155824B:
        return "OnLive with GameSpy";
    default:
        return "UNKNOWN";
    }
}



// match: 0x010BF170
// stop: relocation CRC only (713/713 bytes and all referents identical; ucIgnore scope numbering)
bool Asura_NetAPIManager::Initialise(int &iType)
{
    bool bResult = false;
    if (!s_bInitialised) {
        const int iRequestedType = iType;
        const unsigned int uAPI = ChooseAPI(iType);

        __Asura_OutputToDebugger("NetLink requested %s, given %s\n", Asura_NetLinkManager::GetTypeDebugText(iRequestedType), Asura_NetLinkManager::GetTypeDebugText(iType));
        __Asura_OutputToDebugger("Creating APIs for %s\n", GetAPIName(uAPI));

        if (uAPI != 0) {
            bResult = true;

            bResult &= Asura_NetAPIManager_Instance<Asura_NetLinkManager>::CreateAPI(uAPI);
            bResult &= Asura_NetAPIManager_Instance<Asura_NetworkUtilities>::CreateAPI(uAPI);

            if (Asura_NetLinkManager::GetTypeRequiresOnline(iType)) {
                bResult &= Asura_NetAPIManager_Instance<Asura_FriendsList>::CreateAPI(uAPI);
                bResult &= Asura_NetAPIManager_Instance<Asura_Leaderboard_System>::CreateAPI(uAPI);
                bResult &= Asura_NetAPIManager_Instance<Asura_Leaderboard_PreGameReader>::CreateAPI(uAPI);
                bResult &= Asura_NetAPIManager_Instance<Asura_SinglePlayerStats>::CreateAPI(uAPI);
            }

            if (bResult) {
                s_uActiveAPI = uAPI;
            }

            s_bInitialised = true;
        } else {




























            ASURA_ASSERT(iType == ASURA_NETLINK_INTERNET_BASIC, "No API available");
        }

        return bResult;
    } else {
        if (s_uActiveAPI == ChooseAPI(iType)) {
            if (Asura_NetLinkManager::GetLevel() == ASURA_NETLINK_BASIC &&
                Asura_NetLinkManager::GetTargetLevelForType(iType) == ASURA_NETLINK_FULL) {
                bResult = true;

                const unsigned int uAPI = s_uActiveAPI;
                if (!s_bCreatedFullClasses) {
                    if (Asura_NetLinkManager::GetTypeRequiresOnline(iType)) {
                        s_bCreatedFullClasses = true;

                        bResult &= Asura_NetAPIManager_Instance<Asura_Lobby_System>::CreateAPI(uAPI);
                        bResult &= Asura_NetAPIManager_Instance<Asura_Chat_System>::CreateAPI(uAPI);
                        bResult &= Asura_NetAPIManager_Instance<Asura_GameCompletionHistory>::CreateAPI(uAPI);
                    }
                }
            } else {














                ASURA_ASSERT(false, "Invalid request");
            }
        }
    }
    return bResult;
}

// match: 0x010BF4F0
void Asura_NetAPIManager::Shutdown()
{
    if (s_bInitialised) {
        __Asura_OutputToDebugger("Destroying APIs for %s\n", GetAPIName(s_uActiveAPI));
        Asura_NetAPIManager_Instance<Asura_NetLinkManager>::ReleaseAPI();
        Asura_NetAPIManager_Instance<Asura_NetworkUtilities>::ReleaseAPI();
        Asura_NetAPIManager_Instance<Asura_Lobby_System>::ReleaseAPI();
        Asura_NetAPIManager_Instance<Asura_Chat_System>::ReleaseAPI();
        Asura_NetAPIManager_Instance<Asura_GameCompletionHistory>::ReleaseAPI();
        Asura_NetAPIManager_Instance<Asura_FriendsList>::ReleaseAPI();
        Asura_NetAPIManager_Instance<Asura_Leaderboard_System>::ReleaseAPI();
        Asura_NetAPIManager_Instance<Asura_Leaderboard_PreGameReader>::ReleaseAPI();
        Asura_NetAPIManager_Instance<Asura_SinglePlayerStats>::ReleaseAPI();

        s_bInitialised = false;
        s_bCreatedFullClasses = false;
        s_uActiveAPI = 0;
    }
}

// match: 0x010BF5C0
void Asura_NetAPIManager::Update()
{
}

// match: 0x010BF5F0
unsigned int Asura_NetAPIManager::GetActiveAPI()
{
    return s_uActiveAPI;
}

// match: 0x010BF630
const char *Asura_NetAPIManager::GetAPIName(unsigned int uAPI)
{
    return GetAPIName_Internal(uAPI);
}

// match: 0x010BF780
const char *Asura_NetAPIManager::GetAPIName(int iNetlinkType)
{
    if (iNetlinkType < 0) {
        iNetlinkType = Asura_NetLinkManager::GetType();
    }
    unsigned int uAPI = GetAPI(iNetlinkType);
    const bool bIsBasic = (Asura_NetLinkManager::GetTargetLevelForType(iNetlinkType) == ASURA_NETLINK_BASIC);
    const bool bIsDirect = !Asura_NetLinkManager::GetTypeRequiresOnline(iNetlinkType) && !bIsBasic;

    static const unsigned int uNameLength = 32;
    static char acName[uNameLength];
    Asura_PrintfToBfr(acName, "%s%s%s", uNameLength, true,
        GetAPIName_Internal(uAPI),
        bIsDirect ? " (Direct)" : "",
        bIsBasic ? " (Basic)" : "");

    return acName;
}
// match: 0x010BF920
// stop: relocation CRC only (196/196 bytes and all referents identical; $LN switch table label numbering)
unsigned int Asura_NetAPIManager::ChooseAPI(int &iRequestedNetLinkType)
{
    unsigned int uAPI = 0;

    if (Asura_NetLinkManager::IsInvitationPending()) {
        iRequestedNetLinkType = Asura_NetLinkManager::GetInvitationType();
    }

    switch (iRequestedNetLinkType) {
    case 1:
    case 3:
        uAPI = 0xA842B699;
        break;
    case 0:
    case 2:
    case 4:
        uAPI = Platform_ChooseAPI(iRequestedNetLinkType);
        break;
    }

    if (!Asura_NetLinkManager::IsDisconnected()) {
        if (Asura_NetLinkManager::GetType() == ASURA_NETLINK_INTERNET_BASIC && iRequestedNetLinkType != 0) {
            uAPI = 0;
        }
    }

    return uAPI;
}

// match: 0x010BFA20
void Asura_NetAPIManager::AddConsoleCmdsAndVars()
{
    Asura_CommandConsole::AddCmd(L"Network.Netlink.API", ConsoleCmd_CurrentAPI);
}

// match: 0x010BFA80
bool Asura_NetAPIManager::ConsoleCmd_CurrentAPI(bool bHelp)
{
    const char *szAPIName = GetActiveAPI() ? GetAPIName(GetActiveAPI()) : "None";
    Asura_CommandConsole::Printf(L"%S", szAPIName);
    return true;
}
