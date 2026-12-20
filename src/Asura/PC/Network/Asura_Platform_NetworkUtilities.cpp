#include "Network/Asura_Platform_NetworkUtilities.h"
















// match: 0x013F9D30
unsigned int Asura_PC_GetComputerNameHash()
{
    char acBuffer[256];
    unsigned long uBufferSize = 256;
    bool bResult = GetComputerNameExA(ComputerNameNetBIOS, acBuffer, &uBufferSize) != 0;
    ASURA_ASSERT(bResult, "Failed to get computer name");
    return bResult ? Asura_GetHashID(acBuffer) : 0;
}
