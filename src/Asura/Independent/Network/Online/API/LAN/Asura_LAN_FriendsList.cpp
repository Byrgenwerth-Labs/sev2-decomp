#include "Network/Online/API/LAN/Asura_LAN_FriendsList.h"
#include "Core/Asura_ClassFactory.h"



























// data: 0x01BCF59C
static Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_FriendsList> g_xAsura_AbstractClassFactory_Registration30;

// match: 0x010C42B0
void Asura_LAN_FriendsList::API_Initialise()
{
}

// match: 0x010C42F0
void Asura_LAN_FriendsList::API_Shutdown()
{
}

// match: 0x010C4330
void Asura_LAN_FriendsList::API_Refresh()
{
}

// match: 0x010C4370
bool Asura_LAN_FriendsList::API_ShowFriendsGUI()
{
    return false;
}

// match: 0x010C43B0
bool Asura_LAN_FriendsList::API_IsPlayerAFriend(const Asura_Lobby_Player &xPlayer)
{
    return false;
}

// match: 0x010C43F0
bool Asura_LAN_FriendsList::API_IsPlayerBlocked(const Asura_Lobby_Player &xPlayer)
{
    return false;
}
