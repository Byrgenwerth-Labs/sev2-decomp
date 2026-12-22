#include "Rendering/Sniper2_Font_System.h"
#include "Actor/Sniper2_Actor_AnimStateData.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"













// match: 0x017D9870
void Sniper2_Font_System::Platform_Initialise() {}
// match: 0x017D98A0
unsigned short Sniper2_Font_System::Platform_GetTileOrStringIndexFromKeyID(const wchar_t &wcChar, const unsigned int uKeyID, const unsigned int uCurrentControllerIndex, const bool bIsAxis) { return SNIPER2_FONTSYSTEM_SPECIALCHAR_NO_MAPPING; }
// match: 0x017D98E0
bool Sniper2_Font_System::Platform_GetCharMapUsesTileForDisplay(const wchar_t wcChar, const unsigned int uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES eControlType) { return false; }
// match: 0x017D9910
float Sniper2_Font_System::Platform_GetWidthOfChar(const wchar_t wcChar, const unsigned int uTileOrStringHash, ASURA_CONTROL_MAPPING_TYPES eControlType, float fScale)
{
    return 0.0f;
}
// match: 0x017D9940
bool Sniper2_Font_System::Platform_PrintChar(const Asura_Bounding_Rectangle *pxRect, const float fStartX, const float fStartY, float fScale, const unsigned int uColour, const wchar_t wcChar, const unsigned int uTileOrStringHash, ASURA_CONTROL_MAPPING_TYPES eControlType)
{
    return false;
}
// match: 0x017D9970
unsigned short Sniper2_Font_System::Platform_GetTileOrStringIndexForSpecialCaseCharMap(const wchar_t wcChar, unsigned int &uControllerIndex)
{
    return SNIPER2_FONTSYSTEM_SPECIALCHAR_NO_MAPPING;
}
// match: 0x017D99B0
unsigned short Sniper2_Font_System::Platform_GetStringIndexFromControlType(ASURA_CONTROL_MAPPING_TYPES eControlType, const unsigned short uKeyID)
{
    return SNIPER2_FONTSYSTEM_SPECIALCHAR_NO_MAPPING;
}
// match: 0x017D99F0
unsigned int Sniper2_Font_System::Platform_ReturnHashForControlTypeString(unsigned int uIndex)
{
    return 0;
}
// match: 0x017D9A20
bool Sniper2_Font_System::Platform_CheckTileOrStringHash(wchar_t wcChar, const unsigned int uTileOrStringHash, const unsigned int uKeyID, ASURA_CONTROL_MAPPING_TYPES eControlType)
{
    return true;
}
// match: 0x017D9A50
unsigned short Sniper2_Font_System::Platform_GetKeyIDFromCharMapUsingBlueprints(unsigned short uCharMap, unsigned int &uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES &eControlType, bool &bIsAxis, bool bUseAxisNegativeID)
{
    return 0;
}
