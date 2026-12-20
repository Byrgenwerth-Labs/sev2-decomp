#include "Network/Online/Asura_FriendsList.h"
#include "Network/Online/API/Asura_NetAPIManager.h"

// data: 0x01BCEFB0
bool Asura_FriendsList::s_bFriendsGUIActive = false;
// data: 0x01BCEFB4
Asura_FriendsList *Asura_FriendsList::s_pxInstance = NULL;


















// match: 0x01092AE0
Asura_FriendsList::Asura_FriendsList()
{
    Asura_NetAPIManager::InstanceHelper::Set(s_pxInstance, this);
}

// match: 0x01092D50
Asura_FriendsList::~Asura_FriendsList()
{
    Asura_NetAPIManager::InstanceHelper::Clear(s_pxInstance);
}

// match: 0x01092DB0
void Asura_FriendsList::Initialise()
{
    ASURA_ASSERT(s_pxInstance, "");
    s_pxInstance->API_Initialise();
}

// match: 0x01092E70
void Asura_FriendsList::Shutdown()
{
    s_pxInstance->API_Shutdown();
}

// match: 0x01092ED0
void Asura_FriendsList::Refresh()
{
    if (s_pxInstance)
    {
        s_pxInstance->API_Refresh();
    }
}
// match: 0x01092F40
void Asura_FriendsList::ShowFriendsGUI()
{
    s_bFriendsGUIActive = s_pxInstance->API_ShowFriendsGUI();
}
// match: 0x01092FB0
void Asura_FriendsList::FriendsGUIDeactivated()
{
    ASURA_ASSERT(s_bFriendsGUIActive, "expected friends gui to be active");
    s_bFriendsGUIActive = false;
}
