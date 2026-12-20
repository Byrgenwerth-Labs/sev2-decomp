#include "Network/Asura_DLC_System.h"
#include "Network/DLC/Asura_DLC_Asset_TypeInfo.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
















// match: 0x01678D80
// stop: relocation CRC differs at the static guard ($S1 vs target $S4), identical data CRC 0x702860A0.
void Asura_DLC_System::Project_InitialiseAssetTypes()
{







    static Asura_DLC_Asset_TypeInfo g_xLevelType("_Levels", Asura_Callback_Void<void>(Sniper2_Asset_MetaData_Level::Cleanup));
}
