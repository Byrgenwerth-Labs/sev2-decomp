#include "FrontEnd/Options/Sniper2_FrontEnd_Options_Display.h"













// match: 0x017D8620
void Sniper2_FrontEnd_Options_Display::Platform_AddCommands()
{
}

// match: 0x017D8650
void Sniper2_FrontEnd_Options_Display::Platform_AddVariables()
{
}

// match: 0x017D8680
bool Sniper2_FrontEnd_Options_Display::Platform_ConsoleCmd_ChangeResolution(unsigned int uResIndex, bool bInterrogate, bool bHelp)
{
    return true;
}

// match: 0x017D86B0
void Sniper2_FrontEnd_Options_Display::Platform_RevertResolution()
{
}

// match: 0x017D86E0
bool Sniper2_FrontEnd_Options_Display::Platform_ConsoleCmd_ResolutionsList(unsigned int uResIndex, bool bInterrogate, bool bHelp)
{
    return true;
}

// match: 0x017D8710
bool Sniper2_FrontEnd_Options_Display::Platform_ConsoleCmd_CurrentResolution(unsigned int uDummyIndex, bool bInterrogate, bool bHelp)
{
    return true;
}

// match: 0x017D8740
bool Sniper2_FrontEnd_Options_Display::Platform_ConsoleCmd_AcceptNewRes(bool bHelp)
{
    return true;
}
