#pragma once

#include "Input/Asura_ControlMapping.h"

class Asura_Bounding_Rectangle;
struct Asura_Font_Glyph;
class Asura_Font_GlyphPage;
template <typename T> class Asura_TemplateHashTree;

// pdbx: 0x2476B, 1 bytes
enum SNIPER2_FONTSYSTEM_SPECIALCHARS_INPUT_MAPPINGS /* : int */ {
    SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS = 59392,
    SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS_FOR_MENU = 59392,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ACCEPT = 59392,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_CANCEL = 59393,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_UP = 59394,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_DOWN = 59395,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_LEFT = 59396,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_RIGHT = 59397,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_1 = 59398,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_2 = 59399,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_3 = 59400,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_4 = 59401,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_5 = 59402,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_6 = 59403,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_7 = 59404,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_8 = 59405,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_9 = 59406,
    SNIPER2_FONTSYSTEM_END_OF_CHAR_TO_INPUT_MAPPINGS_FOR_MENU = 59406,
    SNIPER2_FONTSYSTEM_MAPPING_FOR_SPECIAL_CHAR_GLYPH_PLACEHOLDER = 59407,
    SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS_IN_GAME = 59418,
    SNIPER2_FONTSYSTEM_END_OF_CHAR_TO_INPUT_MAPPINGS = 59482,
    SNIPER2_FONTSYSTEM_SPECIALCHAR_NO_MAPPING = 59483,
    SNIPER2_FONTSYSTEM_NUM_SPECIAL_CHARS = 90,
};

class Sniper2_Font_System {
public:
    static void Initialise();
    static void Shutdown();
    static bool PrintChar(const Asura_Bounding_Rectangle *pxRect, const float fStartX, const float fStartY, float fScale, const unsigned int uColour, const wchar_t wcThisChar);
    static const Asura_Font_Glyph *GetGlyphData(wchar_t wcThisChar, unsigned int uFormat, const Asura_Font_GlyphPage **ppxGlyphPage, bool &bNextGlyphRequiresProjectRender, bool bAssertIfUndefined);
    static float GetWidthOfChar(wchar_t wcChar, float fScale);
    static unsigned short GetTileOrStringIndexFromCharMap(wchar_t wcChar, unsigned int &uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES &eControlType, bool bAssertIfUndefined);
    static unsigned int GetTileHashFromIndex(const wchar_t &wcChar, const unsigned short uIndex, const unsigned int uControllerIndex, ASURA_CONTROL_MAPPING_TYPES eControlType);
    // match: 0x0168FE20
    static bool GetCharMapUseTileForDisplay(wchar_t wcChar, const unsigned int uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES eControlType) { return Platform_GetCharMapUsesTileForDisplay(wcChar, uCurrentControllerIndex, eControlType); }
    // match: 0x01690020
    static unsigned short GetStringIndexFromControlType(ASURA_CONTROL_MAPPING_TYPES eControlType, const unsigned short uKeyID) { return Platform_GetStringIndexFromControlType(eControlType, uKeyID); }
    static bool CheckTileOrStringHash(wchar_t wcChar, unsigned short uLookUp, const unsigned int uKeyID, const unsigned int uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES eControlType);
    static unsigned int ReturnHashForIconTile(unsigned int uIndex);
    static unsigned short GetTileOrStringIndexForIconCharMap(const wchar_t wcChar, unsigned int &uControllerIndex);
    static unsigned int GetDefaultFont();
    static int GetDefaultFontHandle();
private:
    static void Platform_Initialise();
    static unsigned short Platform_GetTileOrStringIndexFromKeyID(const wchar_t &wcChar, const unsigned int uKeyID, const unsigned int uCurrentControllerIndex, const bool bIsAxis);
    static bool Platform_GetCharMapUsesTileForDisplay(const wchar_t wcChar, const unsigned int uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES eControlType);
    static unsigned short GetKeyIDFromCharMap(unsigned short uCharMap, unsigned int &uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES &eControlType, bool &bIsAxis);
    // match: 0x01690550
    static unsigned short GetKeyIDFromCharMapUsingBlueprints(unsigned short uCharMap, unsigned int &uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES &eControlType, bool &bIsAxis, bool bUseAxisNegativeID) { return Platform_GetKeyIDFromCharMapUsingBlueprints(uCharMap, uCurrentControllerIndex, eControlType, bIsAxis, bUseAxisNegativeID); }
    static bool Platform_PrintChar(const Asura_Bounding_Rectangle *pxRect, const float fStartX, const float fStartY, float fScale, const unsigned int uColour, const wchar_t wcChar, const unsigned int uTileOrStringHash, ASURA_CONTROL_MAPPING_TYPES eControlType);
    static float Platform_GetWidthOfChar(const wchar_t wcChar, const unsigned int uTileOrStringHash, ASURA_CONTROL_MAPPING_TYPES eControlType, float fScale);
    static unsigned short Platform_GetTileOrStringIndexForSpecialCaseCharMap(const wchar_t wcChar, unsigned int &uControllerIndex);
    static unsigned short Platform_GetStringIndexFromControlType(ASURA_CONTROL_MAPPING_TYPES eControlType, const unsigned short uKeyID);
    static unsigned int Platform_ReturnHashForControlTypeString(unsigned int uIndex);
    static bool Platform_CheckTileOrStringHash(wchar_t wcChar, const unsigned int uTileOrStringHash, const unsigned int uKeyID, ASURA_CONTROL_MAPPING_TYPES eControlType);
    static unsigned short Platform_GetKeyIDFromCharMapUsingBlueprints(unsigned short uCharMap, unsigned int &uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES &eControlType, bool &bIsAxis, bool bUseAxisNegativeID);
    static Asura_TemplateHashTree<unsigned int const *> s_xCharMapStringTiles;
    static Asura_TemplateHashTree<unsigned int const *> s_xCharMapTiles;
    static unsigned short s_uCachedTileOrStringIndex;
    static unsigned int s_uCachedKeyId;
    static unsigned int s_uCachedControllerIndex;
};
