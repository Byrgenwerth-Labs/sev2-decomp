#include "Core/Sniper2_Core.h"
#include "Network/Steamworks/Asura_PC_Steamworks.h"

// data: 0x01A3AD28
const char *szLEVELDIR = "Envs/";
// data: 0x01A3AD2C
const char *szLEVELEXT = ".pc";













// match: 0x017D7C50
void Sniper2_Core::Platform_EarlyInitialise()
{
}
// match: 0x017D7C80
void Sniper2_Core::Platform_LateInitialise()
{





































}
// match: 0x017D7CB0
void Sniper2_Core::Platform_Update()
{

    Asura_PC_Steamworks::Update();

}








// match: 0x017D7D00
const char *Sniper2_Core::Platform_GetLevelDir()
{
    return szLEVELDIR;
}
// match: 0x017D7D40
const char *Sniper2_Core::Platform_GetLevelExt()
{
    return szLEVELEXT;
}
// match: 0x017D7D80
unsigned int Sniper2_Core::Platform_GetFreeMem()
{

    return 0;
}

// match: 0x017D7DB0
bool Sniper2_Core::Platform_IsControllerActive()
{
    return true;
}
// match: 0x017D7DE0
bool Sniper2_Core::Platform_IsRewardSystemReady()
{
    return true;
}
// match: 0x017D7E10
void Sniper2_Core::Platform_Startup_AddFilesToLoad()
{

}
// match: 0x017D7E40
Asura_LocalisedText_Language Sniper2_Core::Platform_GetLanguage()
{
    return ASURA_LT_L_ENGLISH;
}
// match: 0x017D7E70
SNIPER2_SKU Sniper2_Core::Platform_GetSKU(bool &bDisplayESRBNotices)
{
    const LANGID xUserDefaultLangID = LANGIDFROMLCID(GetUserDefaultLCID());
    const WORD wUserDefaultPrimaryLangID = PRIMARYLANGID(xUserDefaultLangID);
    const WORD wUserDefaultSubLangID = SUBLANGID(xUserDefaultLangID);

    if (wUserDefaultPrimaryLangID == LANG_ENGLISH &&
        (wUserDefaultSubLangID == SUBLANG_ENGLISH_US || wUserDefaultSubLangID == SUBLANG_ENGLISH_CAN)) {

        bDisplayESRBNotices = true;

    } else {

        bDisplayESRBNotices = false;
    }

    return SNIPER2_SKU_UNDEFINED;
}
