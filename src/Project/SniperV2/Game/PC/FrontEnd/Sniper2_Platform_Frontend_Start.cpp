#include "FrontEnd\Sniper2_FrontEnd_Start.h"
#include "LoadAndSave\PlayerProfile\Sniper2_PlayerProfileLoadAndSave.h"













// match: 0x017D8590
// Sniper2_FrontEnd_Start::Platform_Update
void Sniper2_FrontEnd_Start::Platform_Update()
{
    Sniper2_PlayerProfileLoadAndSave::SetProfileLoaded(true);

}
