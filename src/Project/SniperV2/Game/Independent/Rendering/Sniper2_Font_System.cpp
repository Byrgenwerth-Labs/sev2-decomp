#include "Rendering/Sniper2_Font_System.h"

#include "Actor/Sniper2_Actor_InputHandler.h"
#include "Collections/Deprecated/Asura_HashTree.h"
#include "Core/Asura_Hash.h"
#include "Core/Sniper2_Game_Core.h"
#include "Core/Sniper2_Settings.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ClientEntity_Actor.h"
#include "GUIMenu/Asura_GUIMenu_System.h"
#include "Input/Asura_Input.h"
#include "Interface/Asura_CommandConsole.h"
#include "Network/Sniper2_Player.h"
#include "Rendering/Asura_Font_System.h"
#include "Rendering/Asura_Render.h"
#include "Core/Asura_TextureManagement.h"
#include "Core/Asura_TiledTextureManagement.h"

// data: 0x01A385F0
static const char *g_szFontsFilename = "Fonts\\fonts.asr";
// data: 0x01A385F4
static const char *g_szButtonsFilename = "Fonts\\buttons.asr";
// data: 0x01A385F8
static bool g_bCharInitialisationTest = true;
// data: 0x01A385FC
static int g_iDefaultFontHandle = -1;

// data: 0x019FEE5C
const unsigned int g_auImageIconTiles[3] = {
    0xC30D9FDAu,
    0x58E484C2u,
    0x54CC5F54u
};

// data: 0x01E66FC0
unsigned short Sniper2_Font_System::s_uCachedTileOrStringIndex = 0;
// data: 0x01E66FC4
unsigned int Sniper2_Font_System::s_uCachedKeyId = 0u;
// data: 0x01E66FC8
unsigned int Sniper2_Font_System::s_uCachedControllerIndex = 0u;
// data: 0x01E66FDC
Asura_TemplateHashTree<unsigned int const *> Sniper2_Font_System::s_xCharMapStringTiles;
// data: 0x01E66FFC
Asura_TemplateHashTree<unsigned int const *> Sniper2_Font_System::s_xCharMapTiles;



























// match: 0x0168F970
// Sniper2_Font_System::Initialise
void Sniper2_Font_System::Initialise()
{
    Platform_Initialise();

    bool bOK = Asura_Texture_Management::LoadAsuraFileUsingResetGroup(g_szFontsFilename, 1u);



    ASURA_ASSERT(bOK, "failed to load fonts file");

    unsigned int uCurrentControllerIndex = 0u;
    ASURA_CONTROL_MAPPING_TYPES eControlType = ASURA_CONTROL_MAPPING_NONE;
    unsigned short uKeyIDLookUp = GetTileOrStringIndexFromCharMap(SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS_IN_GAME, uCurrentControllerIndex, eControlType, true);
    unsigned int uTileOrStringHash = GetTileHashFromIndex(SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS_IN_GAME, uKeyIDLookUp, uCurrentControllerIndex, eControlType);

    if (!Asura_TiledTextureManagement::GetTileInfoByHash(uTileOrStringHash)) {
        bOK = Asura_Texture_Management::LoadAsuraFileUsingResetGroup(g_szButtonsFilename, 1u);





        ASURA_ASSERT(bOK, "failed to load button icons file");
    }

    g_iDefaultFontHandle = Asura_Font_System::GetFontHandle(GetDefaultFont());
    Asura_Font_System::SetDefaultFontHandle(g_iDefaultFontHandle);
    Asura_CommandConsole::SetFontScale(0.6f);

    g_bCharInitialisationTest = false;
}




// match: 0x0168FBE0
// Sniper2_Font_System::Shutdown
void Sniper2_Font_System::Shutdown()
{
}
// match: 0x0168FC10
// Sniper2_Font_System::GetTileHashFromIndex
unsigned int Sniper2_Font_System::GetTileHashFromIndex(const wchar_t &wcChar, const unsigned short uIndex, const unsigned int uControllerIndex, ASURA_CONTROL_MAPPING_TYPES eControlType)
{
    if (uIndex == SNIPER2_FONTSYSTEM_SPECIALCHAR_NO_MAPPING) {
        return 0u;
    }

    unsigned short uUnsignedIndex = static_cast<unsigned short>(wcChar);
    if (uUnsignedIndex == SNIPER2_FONTSYSTEM_MAPPING_FOR_SPECIAL_CHAR_GLYPH_PLACEHOLDER ||
        (uUnsignedIndex >= SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS_FOR_MENU && uUnsignedIndex <= SNIPER2_FONTSYSTEM_END_OF_CHAR_TO_INPUT_MAPPINGS_FOR_MENU) ||
        eControlType != ASURA_CONTROL_MAPPING_KEY_HOLD) {
        const unsigned int **ppuCharTiles = NULL;
        const Asura_Font *pxFont = Asura_Font_System::GetFont(Asura_Font_System::GetCurrentFontHandle());
        if (pxFont != NULL) {
            if (GetCharMapUseTileForDisplay(wcChar, uControllerIndex, eControlType)) {
                ppuCharTiles = s_xCharMapTiles.GetDataByHash(Asura_GetHashID(pxFont->m_szFileName), true);
            } else {
                ppuCharTiles = s_xCharMapStringTiles.GetDataByHash(Asura_GetHashID(pxFont->m_szFileName), true);
            }
        }

        {
            static bool bIgnore = false;
            if (!bIgnore && ppuCharTiles != NULL) {
                bIgnore = true;
                __Asura_OutputToDebugger("No special chars set for font '%s'\n", pxFont ? pxFont->m_szFileName : "UNKNOWN");
            }
        }

        if (ppuCharTiles != NULL) {
            unsigned int uTileHash = (*ppuCharTiles)[s_uCachedTileOrStringIndex];
            return uTileHash;
        }
    } else {
        if (uUnsignedIndex == 59408 || uUnsignedIndex == 59409 || uUnsignedIndex == 59410) {
            return ReturnHashForIconTile(uIndex);
        } else {
            return Platform_ReturnHashForControlTypeString(uIndex);
        }
    }

    return 0u;
}
















// match: 0x0168FE80
// Sniper2_Font_System::CheckTileOrStringHash
bool Sniper2_Font_System::CheckTileOrStringHash(wchar_t wcChar, unsigned short uLookUp, const unsigned int uKeyID, const unsigned int uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES eControlType)
{
    bool bCheckPassed = true;
    unsigned short uUnsignedIndex = static_cast<unsigned short>(wcChar);
    if (!(uUnsignedIndex >= SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS_FOR_MENU && uUnsignedIndex <= SNIPER2_FONTSYSTEM_END_OF_CHAR_TO_INPUT_MAPPINGS_FOR_MENU) &&
        eControlType == ASURA_CONTROL_MAPPING_KEY_HOLD) {
        unsigned short uControlTypeLookup = GetStringIndexFromControlType(eControlType, static_cast<unsigned short>(uKeyID));
        const unsigned int uTileOrStringHash = GetTileHashFromIndex(wcChar, uControlTypeLookup, uCurrentControllerIndex, eControlType);
        bCheckPassed = Platform_CheckTileOrStringHash(wcChar, uTileOrStringHash, uKeyID, eControlType);
    }

    if (bCheckPassed) {
        wcChar = SNIPER2_FONTSYSTEM_MAPPING_FOR_SPECIAL_CHAR_GLYPH_PLACEHOLDER;
        unsigned short uOriginalCachedLookup = s_uCachedTileOrStringIndex;
        s_uCachedTileOrStringIndex = uLookUp;
        const unsigned int uTileOrStringHash = GetTileHashFromIndex(wcChar, uLookUp, uCurrentControllerIndex, eControlType);
        s_uCachedTileOrStringIndex = uOriginalCachedLookup;

        if (GetCharMapUseTileForDisplay(wcChar, uCurrentControllerIndex, eControlType)) {
            const Asura_TiledTextureInfo *pxTileInfo = Asura_TiledTextureManagement::GetTileInfoByHash(uTileOrStringHash);
            if (pxTileInfo != NULL) {
                return true;
            }
        } else {
            return Platform_CheckTileOrStringHash(wcChar, uTileOrStringHash, uKeyID, eControlType);
        }
    }

    return false;
}
















// match: 0x01690080
// Sniper2_Font_System::ReturnHashForIconTile
unsigned int Sniper2_Font_System::ReturnHashForIconTile(unsigned int uIndex)
{
    return g_auImageIconTiles[uIndex];
}
// match: 0x016900C0
// Sniper2_Font_System::GetTileOrStringIndexForIconCharMap
unsigned short Sniper2_Font_System::GetTileOrStringIndexForIconCharMap(const wchar_t wcChar, unsigned int &/*uControllerIndex*/)
{
    unsigned short uUnsignedIndex = static_cast<unsigned short>(wcChar);
    switch (uUnsignedIndex) {
    case 59408:
        return 0;
    case 59409:
        return 1;
    case 59410:
        return 2;
    default:
        return SNIPER2_FONTSYSTEM_SPECIALCHAR_NO_MAPPING;
    }
}








// match: 0x01690160
// stop: relocation CRC 0xF373BD54 vs 0xB53593FE (data CRC and all instructions/referents identical; ucIgnore scope / $LN numbering)
unsigned short Sniper2_Font_System::GetKeyIDFromCharMap(unsigned short uCharMap, unsigned int &uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES &eControlType, bool &bIsAxis)
{

    ASURA_ASSERTF(( uCharMap <= SNIPER2_FONTSYSTEM_END_OF_CHAR_TO_INPUT_MAPPINGS ) && ( uCharMap >= SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS ), "Special char '%u' is not within the special character range.  You should be checking this before getting the control ID", uCharMap);

    if (uCharMap >= SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS_FOR_MENU && uCharMap <= SNIPER2_FONTSYSTEM_END_OF_CHAR_TO_INPUT_MAPPINGS_FOR_MENU) {
        Asura_ControlMap *pxAsuraSideMenuMap = Asura_GUIMenu_System::GetCurrentControlMap();
        if (pxAsuraSideMenuMap != NULL) {
            unsigned int uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_ACCEPT;
            switch (uCharMap) {
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ACCEPT:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_ACCEPT;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_CANCEL:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_CANCEL;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_UP:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_UP;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_DOWN:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_DOWN;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_LEFT:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_LEFT;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_RIGHT:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_RIGHT;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_1:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_ALT_ACCEPT1;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_2:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_ALT_ACCEPT2;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_3:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_ALT_ACCEPT3;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_4:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_ALT_ACCEPT4;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_5:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_ALT_ACCEPT5;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_6:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_ALT_ACCEPT6;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_7:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_ALT_ACCEPT7;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_8:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_ALT_ACCEPT8;
                break;
            case SNIPER2_FONTSYSTEM_MAPPING_FOR_MENU_NAVIGATION_ALTACCEPT_9:
                uControlID = Asura_GUIMenu_System::ASURA_GUIMENU_CONTROL_ALT_ACCEPT9;
                break;
            default:



































                ASURA_ASSERT(0, "The current char map relates to a menu control yet the correct keyid cannot be located");
                break;
            }

            const Asura_ControlMapping *pxAsuraSideMapping = Sniper2_Settings::GetMenuControlMapping(uControlID, uCurrentControllerIndex);
            if (pxAsuraSideMapping != NULL) {
                s_uCachedKeyId = pxAsuraSideMapping->GetControlID();
                return static_cast<unsigned short>(s_uCachedKeyId);
            }
        }
    } else {
        unsigned int uControlID = uCharMap - SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS_IN_GAME;
        if (Sniper2_Game_Core::GetPlayer() && Sniper2_Game_Core::GetPlayer()->GetInputHandler()) {
            return static_cast<unsigned short>(Sniper2_Game_Core::GetPlayer()->GetInputHandler()->GetKeyOrAxisForControl(uControlID, uCurrentControllerIndex, eControlType, bIsAxis, false));
        } else {
            return GetKeyIDFromCharMapUsingBlueprints(uCharMap, uCurrentControllerIndex, eControlType, bIsAxis, false);
        }
    }

    return static_cast<unsigned short>(Asura_Input::GetNumKeys(uCurrentControllerIndex));
}









// match: 0x01690640
// stop: relocation CRC 0x623E9CF7 vs 0x74F0D2BB (data CRC and all instructions/referents identical; ucIgnore scope / $LN numbering)
unsigned short Sniper2_Font_System::GetTileOrStringIndexFromCharMap(wchar_t wcChar, unsigned int &uCurrentControllerIndex, ASURA_CONTROL_MAPPING_TYPES &eControlType, bool bAssertIfUndefined)
{
    unsigned short uUnsignedIndex = static_cast<unsigned short>(wcChar);
    if (wcChar >= SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS && wcChar < SNIPER2_FONTSYSTEM_END_OF_CHAR_TO_INPUT_MAPPINGS) {
        switch (uUnsignedIndex) {
        case SNIPER2_FONTSYSTEM_MAPPING_FOR_SPECIAL_CHAR_GLYPH_PLACEHOLDER:
            return Platform_GetTileOrStringIndexForSpecialCaseCharMap(wcChar, uCurrentControllerIndex);
        case 59408:
        case 59409:
        case 59410:
            return GetTileOrStringIndexForIconCharMap(wcChar, uCurrentControllerIndex);
        default:
            break;
        }

        bool bIsAxis = false;
        const unsigned int uKeyID = GetKeyIDFromCharMap(uUnsignedIndex, uCurrentControllerIndex, eControlType, bIsAxis);
        uUnsignedIndex = Platform_GetTileOrStringIndexFromKeyID(wcChar, uKeyID, uCurrentControllerIndex, bIsAxis);

        if (uUnsignedIndex != SNIPER2_FONTSYSTEM_SPECIALCHAR_NO_MAPPING) {
            if (CheckTileOrStringHash(wcChar, uUnsignedIndex, uKeyID, uCurrentControllerIndex, eControlType)) {
                s_uCachedKeyId = uKeyID;
                s_uCachedTileOrStringIndex = uUnsignedIndex;
                s_uCachedControllerIndex = uCurrentControllerIndex;

                if (!(wcChar >= SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS_FOR_MENU && wcChar <= SNIPER2_FONTSYSTEM_END_OF_CHAR_TO_INPUT_MAPPINGS_FOR_MENU) &&
                    eControlType == ASURA_CONTROL_MAPPING_KEY_HOLD) {
                    uUnsignedIndex = GetStringIndexFromControlType(eControlType, static_cast<unsigned short>(uKeyID));
                }

                return uUnsignedIndex;
            } else {
                if (bAssertIfUndefined) {





























                    ASURA_ASSERTF(false, "Char Map '0x%x' recognised and a control id has been found, but no string or tile could be matched.", wcChar);
                }
            }
        } else {
    if (!g_bCharInitialisationTest && bAssertIfUndefined) {
        ASURA_ASSERTF(false, "Char Map '0x%x' recognise as control ID but no valid mapping was found. Does it have a valid control mapping in the blueprints?", wcChar);
    } } }
    return SNIPER2_FONTSYSTEM_SPECIALCHAR_NO_MAPPING;
}

// match: 0x01690990
// Sniper2_Font_System::PrintChar
bool Sniper2_Font_System::PrintChar(const Asura_Bounding_Rectangle *pxRect, const float fStartX, const float fStartY, float fScale, const unsigned int uColour, const wchar_t wcThisChar)
{
    unsigned int uCurrentControllerIndex = 0u;
    ASURA_CONTROL_MAPPING_TYPES eControlType = ASURA_CONTROL_MAPPING_NONE;
    unsigned short uKeyIDLookUp = GetTileOrStringIndexFromCharMap(wcThisChar, uCurrentControllerIndex, eControlType, true);
    if (uKeyIDLookUp == SNIPER2_FONTSYSTEM_SPECIALCHAR_NO_MAPPING) {
        return false;
    }

    unsigned int uTileOrStringHash = GetTileHashFromIndex(wcThisChar, uKeyIDLookUp, uCurrentControllerIndex, eControlType);
    if (GetCharMapUseTileForDisplay(wcThisChar, uCurrentControllerIndex, eControlType)) {
        const Asura_TiledTextureInfo *pxTileInfo = Asura_TiledTextureManagement::GetTileInfoByHash(uTileOrStringHash);

        ASURA_ASSERTF(pxTileInfo, "Couldn't access tile info for char map %u.", uTileOrStringHash);
        if (pxTileInfo != NULL) {
            const float fWidth = (pxTileInfo->m_fu2 - pxTileInfo->m_fu1) * pxTileInfo->m_TiledToWidth;
            const float fHeight = (pxTileInfo->m_fv2 - pxTileInfo->m_fv1) * pxTileInfo->m_TiledToHeight;
            const float fUseScale = fScale;
            const float fYOffset = (Asura_Font_System::GetFontHeight() - fHeight) * 0.5f;
            Asura_Vector_2 xPosition(fStartX + fWidth * 0.5f * fScale, fStartY + (fHeight * 0.5f + fYOffset) * fScale);
            Asura_Vector_2 xSize(fWidth * fUseScale, fHeight * fUseScale);
            Asura_Vector_2 xTopLeft(xPosition.x - xSize.x * 0.5f, xPosition.y - xSize.y * 0.5f);

            Asura_Render::Overlay.m_bNonRotated = true;
            Asura_Render::Overlay.m_bGouraudShaded = false;
            Asura_Render::Overlay.Colour = (uColour & 0xFF000000u) | 0x00FFFFFFu;
            Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
            Asura_Render::Overlay.TextureIndex = pxTileInfo->m_iIndexOfTextureUsed;
            Asura_Render::Overlay.SetRectUV(pxTileInfo->m_fu1, pxTileInfo->m_fv1, pxTileInfo->m_fu2 - pxTileInfo->m_fu1, pxTileInfo->m_fv2 - pxTileInfo->m_fv1);
            Asura_Render::Overlay.SetRectXY(xTopLeft.x, xTopLeft.y, xSize.x, xSize.y);
            Asura_Render::Overlay.Render(true);
            return true;
        }
        return false;
    } else {
        return Platform_PrintChar(pxRect, fStartX, fStartY, fScale, uColour, wcThisChar, uTileOrStringHash, eControlType);
    }
}















// match: 0x01690E50
// Sniper2_Font_System::GetGlyphData
const Asura_Font_Glyph *Sniper2_Font_System::GetGlyphData(wchar_t wcThisChar, unsigned int /*uFormat*/, const Asura_Font_GlyphPage ** /*ppxGlyphPage*/, bool &bNextGlyphRequiresProjectRender, bool bAssertIfUndefined)
{
    static Asura_Font_Glyph s_xGlyph;
    unsigned short usUnsignedChar = static_cast<unsigned short>(wcThisChar);
    unsigned int uCurrentControllerIndex = 0u;
    ASURA_CONTROL_MAPPING_TYPES eControlType = ASURA_CONTROL_MAPPING_NONE;
    unsigned short uLookUp = GetTileOrStringIndexFromCharMap(usUnsignedChar, uCurrentControllerIndex, eControlType, bAssertIfUndefined);
    unsigned int uTileOrStringHash = GetTileHashFromIndex(wcThisChar, uLookUp, uCurrentControllerIndex, eControlType);
    const Asura_TiledTextureInfo *pxTileInfo = Asura_TiledTextureManagement::GetTileInfoByHash(uTileOrStringHash);
    bNextGlyphRequiresProjectRender = (uLookUp != SNIPER2_FONTSYSTEM_SPECIALCHAR_NO_MAPPING);
    if (pxTileInfo != NULL) {
        s_xGlyph.u = pxTileInfo->m_fu1;
        s_xGlyph.v = pxTileInfo->m_fv1;
        s_xGlyph.width = (pxTileInfo->m_fu2 - pxTileInfo->m_fu1) * pxTileInfo->m_TiledToWidth;
        s_xGlyph.wcThisChar = wcThisChar;
        s_xGlyph.usKerningIndex = 0xFFFF;
        return &s_xGlyph;
    } else if (bNextGlyphRequiresProjectRender && !GetCharMapUseTileForDisplay(wcThisChar, uCurrentControllerIndex, eControlType)) {
        s_xGlyph.u = 0.0f;
        s_xGlyph.v = 0.0f;
        s_xGlyph.width = Asura_Font_System::GetWidthOfChar(wcThisChar, 1.0f);
        s_xGlyph.wcThisChar = wcThisChar;
        s_xGlyph.usKerningIndex = 0xFFFF;
        bNextGlyphRequiresProjectRender = true;
        return &s_xGlyph;
    }

    return NULL;
}










// match: 0x016910C0
// Sniper2_Font_System::GetWidthOfChar
float Sniper2_Font_System::GetWidthOfChar(wchar_t wcChar, float fScale)
{
    if (wcChar >= SNIPER2_FONTSYSTEM_START_OF_CHAR_TO_INPUT_MAPPINGS && wcChar < SNIPER2_FONTSYSTEM_END_OF_CHAR_TO_INPUT_MAPPINGS) {
        unsigned int uCurrentControllerIndex = 0u;
        ASURA_CONTROL_MAPPING_TYPES eControlType = ASURA_CONTROL_MAPPING_NONE;
        unsigned short uLookUp = GetTileOrStringIndexFromCharMap(wcChar, uCurrentControllerIndex, eControlType, true);
        unsigned int uTileOrStringHash = GetTileHashFromIndex(wcChar, uLookUp, uCurrentControllerIndex, eControlType);
        float fWidth = 0.0f;
        if (uLookUp == SNIPER2_FONTSYSTEM_SPECIALCHAR_NO_MAPPING) {
            return fWidth;
        }
        if (GetCharMapUseTileForDisplay(wcChar, uCurrentControllerIndex, eControlType)) {
            const Asura_TiledTextureInfo *pxTileInfo = Asura_TiledTextureManagement::GetTileInfoByHash(uTileOrStringHash);
            if (pxTileInfo != NULL) {
                const float fTextureWidth = pxTileInfo->m_TiledToWidth;
                fWidth += (pxTileInfo->m_fu2 - pxTileInfo->m_fu1) * fTextureWidth * fScale;
            }
        } else {
            fWidth += Platform_GetWidthOfChar(wcChar, uTileOrStringHash, eControlType, fScale);
        }
        return fWidth;
    }
    return 0.0f;
}








// match: 0x016912C0
// Sniper2_Font_System::GetDefaultFont
unsigned int Sniper2_Font_System::GetDefaultFont()
{
    return 0xC9966885u;
}
// match: 0x01691300
// Sniper2_Font_System::GetDefaultFontHandle
int Sniper2_Font_System::GetDefaultFontHandle()
{
    return g_iDefaultFontHandle;
}
