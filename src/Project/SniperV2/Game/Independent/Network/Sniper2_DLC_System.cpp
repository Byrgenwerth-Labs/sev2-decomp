#include "Network/Asura_DLC_System.h"
#include "Network/DLC/Asura_DLC_Asset_TypeInfo.h"
#include "DLC/DLC_Assets/Sniper2_Asset_MetaData_Level.h"
#include "Camera/Asura_Camera.h"
#include "Collections/Asura_Collection_SortedVector.h"
#include "Collections/Asura_Collection_Map.h"
#include "Collections/Asura_Collection_HashTable.h"
#include "Blueprint/Asura_Blueprint.h"
#include "Core/Asura_Graph_Store.h"
#include "Blueprint/Sniper2_Blueprint_HashIDs.h"
#include "Blueprint/Asura_Blueprint_System.h"
#include "Core/Asura_HashedList.h"
#include "Input/Asura_ControlMapping.h"
#include "Network/Online/Asura_Lobby_Types.h"
#include "Network/Asura_Network.h"
#include "Actor/Sniper2_Actor_HUDHandler.h"
#include "Rendering/Asura_Colour.h"
#include "Debugging/Asura_Logfile.h"
#include "Core/Sniper2_Settings.h"
// match: 0x01678D80
// stop: relocation CRC differs at the static guard ($S1 vs target $S4), identical data CRC 0x702860A0.
void Asura_DLC_System::Project_InitialiseAssetTypes()
{







    static Asura_DLC_Asset_TypeInfo g_xLevelType("_Levels", Asura_Callback_Void<void>(Sniper2_Asset_MetaData_Level::Cleanup));
}
