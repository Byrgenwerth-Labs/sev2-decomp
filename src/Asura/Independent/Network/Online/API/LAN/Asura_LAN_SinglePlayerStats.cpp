#include "Network/Online/API/LAN/Asura_LAN_SinglePlayerStats.h"




















// data: 0x01BCF614
static Asura_AbstractClassFactory_CreationFunctor<Asura_LAN_SinglePlayerStats> g_xAsura_AbstractClassFactory_Registration23;

// match: 0x010CB5C0
void Asura_LAN_SinglePlayerStats::API_EnterState_StartingGame()
{
}

// match: 0x010CB600
void Asura_LAN_SinglePlayerStats::API_EnterState_EndingGame()
{
}

// match: 0x010CB640
bool Asura_LAN_SinglePlayerStats::API_UpdateState_StartingGame()
{
    return true;
}

// match: 0x010CB680
bool Asura_LAN_SinglePlayerStats::API_UpdateState_EndingGame()
{
    return true;
}

// match: 0x010CB6C0
void Asura_LAN_SinglePlayerStats::API_Update()
{
}

// match: 0x010CB700
void Asura_LAN_SinglePlayerStats::API_Abort()
{
}
