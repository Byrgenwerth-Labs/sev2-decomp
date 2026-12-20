#include "Interface/Asura_CommandConsole.h"
#include "Interface/Asura_PC_ConsoleWindowIO.h"
















// match: 0x017D9A80
// Asura_CommandConsole::PlatformProject_CreateIO
Asura_CommandConsole_IO *Asura_CommandConsole::PlatformProject_CreateIO()
{
    return new Asura_PC_ConsoleWindowIO("Sniper2 PC-CLI");
}
