#include "Network/Online/API/LAN/Asura_LAN_NetworkUtilities.h"
#include "Network/Asura_Platform_NetworkUtilities.h"





















// match: 0x013FA4E0
bool Asura_LAN_NetworkUtilities::Platform_FillIDWithLocalPlayer(Asura_NetPlayerID &xID)
{
    xID.m_xLANID.m_dwProcessID = GetCurrentProcessId();
    xID.m_xLANID.m_uComputerName = Asura_PC_GetComputerNameHash();

    return true;
}
