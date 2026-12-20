#include "Network/Online/API/LAN/Asura_LAN_Leaderboards.h"
#include "Core/Asura_ClassFactory.h"


















// data: 0x01BCF5A4
static Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_Leaderboard_System> g_xAsura_AbstractClassFactory_Registration23;
// data: 0x01BCF5A8
static Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_Leaderboard_PreGameReader> g_xAsura_AbstractClassFactory_Registration24;

// match: 0x010C4AC0
void Asura_LAN_Leaderboard_PreGameReader::API_FetchCurrentUser()
{
}

// match: 0x010C4B00
void Asura_LAN_Leaderboard_System::API_Initialise()
{
}

// match: 0x010C4B40
void Asura_LAN_Leaderboard_System::API_Shutdown()
{
}

// match: 0x010C4B80
Asura_Leaderboard *Asura_LAN_Leaderboard_System::API_AllocateLeaderboard(unsigned int uLeaderboardIndex, bool bFriendsOnly)
{
    return new Asura_LAN_Leaderboard(uLeaderboardIndex, bFriendsOnly);
}

// match: 0x010C4D80
bool Asura_LAN_Leaderboard_PreGameReader::API_IsReady()
{
    return true;
}

// match: 0x010C4DC0
unsigned int Asura_LAN_Leaderboard_PreGameReader::API_GetUserUintStat(unsigned int uLeaderboard, unsigned int uColumn)
{
    return 0;
}

// match: 0x010C4E00
float Asura_LAN_Leaderboard_PreGameReader::API_GetUserFloatStat(unsigned int uLeaderboard, unsigned int uColumn)
{
    return 0.0f;
}

// match: 0x010C4E40
void Asura_LAN_Leaderboard::API_Initialise()
{
}

// match: 0x010C4E80
void Asura_LAN_Leaderboard::API_Shutdown()
{
}

// match: 0x010C4EC0
bool Asura_LAN_Leaderboard::API_FetchData()
{
    return false;
}

// match: 0x010C4F00
bool Asura_LAN_Leaderboard::API_Update()
{
    m_bError = true;
    return true;
}

// match: 0x010C4F40
void Asura_LAN_Leaderboard_System::API_DoPlayerListAction(unsigned int uIndex)
{
}
