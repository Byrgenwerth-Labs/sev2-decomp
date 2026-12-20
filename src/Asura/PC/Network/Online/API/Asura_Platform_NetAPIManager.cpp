#include "Network/Online/API/Asura_NetAPIManager.h"
#include "Network/Asura_NetLinkManager.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"





















// match: 0x013F9F70
static bool IsSteamworksInUse()
{

    return Asura_PC_Steamworks::IsInUse();



}



// match: 0x013F9ED0
unsigned int Asura_NetAPIManager::Platform_ChooseAPI(int &iRequestedNetLink)
{








    if (IsSteamworksInUse()) {



        if (iRequestedNetLink != ASURA_NETLINK_INTERNET_BASIC) {

            iRequestedNetLink = ASURA_NETLINK_INTERNET;
        }
        return 0xA2DAA650u;
    }

    if (!IsSteamworksInUse() && iRequestedNetLink != ASURA_NETLINK_INTERNET_BASIC) {

        iRequestedNetLink = ASURA_NETLINK_LAN;
        return 0xA842B699u;
    }

    return 0;
}
