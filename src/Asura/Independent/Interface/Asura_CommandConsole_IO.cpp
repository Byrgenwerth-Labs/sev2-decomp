#include "Interface/Asura_CommandConsole_IO.h"
#include "Interface/Asura_CommandConsole.h"
#include "Core/Asura_Timers.h"
#include "Core/Asura_TextureManagement.h"
#include "Debugging/Asura_Logfile.h"
#include "Debugging/Asura_ScreenShot_System.h"
#include "Rendering/Asura_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Rendering/Asura_Font_System.h"

























// data: 0x019766E0
const unsigned int CONSOLE_NUM_LINES_TO_DISPLAY = 14;
// data: 0x019766E4
const float CONSOLE_BORDER_X_DEFAULT = 0.25f;
// data: 0x019766E8
const float CONSOLE_BORDER_Y = 2.0f;
// data: 0x019766EC
const float CONSOLE_CURSOR_TIME_BETWEEN_BLINKS = 0.65f;
// data: 0x019766F0
const float CONSOLE_CURSOR_BLINK_DURATION = 0.2f;
// data: 0x019766F4
const float CONSOLE_DEFAULT_FONT_SCALE = 0.75f;
// data: 0x019766F8
const float CONSOLE_FULLY_DOWN_POS_Y = 400.0f;
// data: 0x01BAEAC8
const float CONSOLE_MOVE_DOWN_RATE = CONSOLE_FULLY_DOWN_POS_Y / 0.5f;
// data: 0x019766FC
const unsigned int CONSOLE_SCROLL_DELTA = 10;
// data: 0x01976700
const char ASURA_DVS_LOGFILE[256] = "logfiles\\DVSTree.txt";
// data: 0x01A2EFA4
static const char *CONSOLE_TEXTURE_NAME = "\\console\\consbk.dds";
// data: 0x01A2EFA8
static unsigned int dbg_uDVSMenuSolidBGColour = 0xFF000000;
// data: 0x01A2EFAC
static unsigned int dbg_uDVSMenuBackgroundColour = 0x70000000;
// data: 0x01A2EFB0
static unsigned int dbg_uDVSVariableNameColour = 0xFFFFFFFF;
// data: 0x01A2EFB4
static unsigned int dbg_uDVSSelectedVariableColour = 0xA0FFFF00;
// data: 0x01A2EFB8
static unsigned int dbg_uDVSVariableValueColour = 0xFF00FF00;
// data: 0x01A2EFBC
static unsigned int dbg_uDVSReadOnlyVariableColour = 0xFF7F0000;
// data: 0x01A2EFC0
float Asura_CommandConsole_IO_Default::s_fDVSBorder = 0.015f;
// data: 0x01BAEACC
unsigned int Asura_CommandConsole_IO_Default::s_uDVSBackgroundColour = dbg_uDVSMenuBackgroundColour;
// data: 0x01BAEAD0
unsigned int Asura_CommandConsole_IO_Default::s_uDVSSelectedVariableColour = dbg_uDVSSelectedVariableColour;
// data: 0x01BAE874
unsigned int Asura_CommandConsole_IO_Default::s_uPrevLevel;
// data: 0x01BAE878
unsigned int Asura_CommandConsole_IO_Default::s_auItemsToSkip[uASURA_DVS_MAX_LEVELS];
// data: 0x01BAE8B8
wchar_t Asura_CommandConsole_IO_Default::s_awcHelpTextBuffer[256];
// data: 0x01BAEAB8
bool Asura_CommandConsole_IO_Default::s_bCursorEnabled;
// match: 0x01019500
Asura_CommandConsole_IO_Default::Asura_CommandConsole_IO_Default()
{
    m_bDown = false;
    m_bDisplayInputBuffer = false;
    m_fPosY = 0.0f;
    m_fDestY = 0.0f;
    m_uFirstLineToDisplay = 0;

    m_fBorderX = CONSOLE_BORDER_X_DEFAULT;

    m_iTextureIdx = -2;
    m_uBackgroundColour = 0xC0FFFFFF;
    m_iFontHandle = -1;
    m_fFontScale = CONSOLE_DEFAULT_FONT_SCALE;
    m_szFontName = NULL;

    m_fTimeUntilNextBlink = CONSOLE_CURSOR_TIME_BETWEEN_BLINKS;
    m_fDurationOfCurBlink = 0.0f;
}





// match: 0x0101CB20
static void RenderQuad(float fXPos, float fYPos, float fWidth, float fHeight, unsigned int uColour)
{
    Asura_Render::Overlay.SetRectXY(fXPos, fYPos, fWidth, fHeight);
    Asura_Render::Overlay.Colour = uColour;
    Asura_Render::Overlay.TextureIndex = -1;
    Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
    Asura_Render::Overlay.Render(true);
    Asura_Render::FlushDisplay();
}

// match: 0x01019E90
void Asura_CommandConsole_IO_Default::RenderDebugVariableSystem()
{
    if (!Asura_DebugVariableSystem::IsOpen()) {

        return;
    }


    s_awcHelpTextBuffer[0] = 0;


    CheckAndSetFontHandle();

    const wchar_t *wszSelectedPath = Asura_DebugVariableSystem::GetSelectedPath();


    Asura_Render::AllowFullScreenRendering();

    float fXPos = 0.0f;
    float fYPos = 0.0f;

    unsigned int uLevelOfSelectedPath = Asura_StringUtil::CountInstancesOfCharacter(wszSelectedPath, L'.');
    ASURA_ASSERT(uLevelOfSelectedPath < uASURA_DVS_MAX_LEVELS, "too many DVS levels");
    uLevelOfSelectedPath = Asura_Maths::Min(uLevelOfSelectedPath, uASURA_DVS_MAX_LEVELS - 1);


    if (uLevelOfSelectedPath > s_uPrevLevel) {

        s_auItemsToSkip[uLevelOfSelectedPath] = 0;
    }
    s_uPrevLevel = uLevelOfSelectedPath;



    unsigned int uItemToSelect = 0;
    unsigned int uLevelOfItemToSelect = 0;
    for (unsigned int uLevel = 0; uLevel <= uLevelOfSelectedPath + 1; ++uLevel) {

        unsigned int uTempItemToSelect = RenderDVSMenu(fXPos, fYPos, uLevel, uLevel >= uLevelOfSelectedPath);
        if (uTempItemToSelect) {

            uItemToSelect = uTempItemToSelect;
            uLevelOfItemToSelect = uLevel;
        }
    }



    if (uItemToSelect) {


        Asura_DebugVariableSystem::DVS_Item *pxItem = Asura_DebugVariableSystem::FindItem(uItemToSelect);
        if (pxItem) {


            ASURA_ASSERT(uItemToSelect > Asura_DebugVariableSystem::KEYMAP_NUMMAPPINGS, "DVS item name hash clashes with keymapping");
        }

        switch (uItemToSelect) {

        case Asura_DebugVariableSystem::KEYMAP_MOVEUP: {

            Asura_DebugVariableSystem::CursorPosOnScrollUp();
            break;
        }
        case Asura_DebugVariableSystem::KEYMAP_MOVEDOWN: {

            Asura_DebugVariableSystem::CursorPosOnScrollDown();
            break;
        }
        case Asura_DebugVariableSystem::KEYMAP_INCREASEVALUE: {

            Asura_DebugVariableSystem::CursorPosOnIncreaseValue();
            break;
        }
        case Asura_DebugVariableSystem::KEYMAP_DECREASEVALUE: {

            Asura_DebugVariableSystem::CursorPosOnDecreaseValue();
            break;
        }
        case Asura_DebugVariableSystem::KEYMAP_INCREASEVALUEINCREMENT: {

            Asura_DebugVariableSystem::CursorPosOnIncreaseIncrement();
            break;
        }
        case Asura_DebugVariableSystem::KEYMAP_DECREASEVALUEINCREMENT: {

            Asura_DebugVariableSystem::CursorPosOnDecreaseIncrement();
            break;
        }
        default: {

            ASURA_ASSERT(pxItem, "can't find item we found earlier");
            if (pxItem) {

                Asura_DebugVariableSystem::SetCurrentItem(*pxItem, uLevelOfItemToSelect);
            }
            break;
        }
        }
    }


    const float fFontHeight = Asura_Font_System::GetFontHeight();
    const float fTextHeight = fFontHeight * m_fFontScale;
    const float fHelpTextXPos = Asura_Viewport::GetWidth() * s_fDVSBorder;
    const float fHelpTextYPos = (1.0f - s_fDVSBorder) * Asura_Viewport::GetHeight() - fTextHeight;

    Asura_Font_System::Print(fHelpTextXPos, fHelpTextYPos, m_fFontScale, dbg_uDVSVariableNameColour, 2, s_awcHelpTextBuffer);
}



// match: 0x0101A4D0
unsigned int Asura_CommandConsole_IO_Default::RenderDVSMenu(float &fXPos, float &fYPos, unsigned int uLevel, bool bLeaf)
{
    unsigned int uItemToSelect = 0;


    const float fFontHeight = Asura_Font_System::GetFontHeight();
    const float fTextHeight = fFontHeight * m_fFontScale;

    const float fIncrScale = 2.0f;
    const float fIncrFontScale = m_fFontScale * fIncrScale;


    const float fDeadAreaScaleX = s_fDVSBorder;
    const float fDeadAreaScaleY = s_fDVSBorder;
    const float fSpaceForScrollText = s_bCursorEnabled ? fTextHeight : 0.0f;
    const float fSpaceForHelpText = fTextHeight;
    const float fBorderTop = Asura_Viewport::GetHeight() * fDeadAreaScaleY + fSpaceForScrollText;
    const float fBorderBottom = Asura_Viewport::GetHeight() * fDeadAreaScaleY + fSpaceForScrollText + fSpaceForHelpText;

    const float fHorizontalBorder = Asura_Viewport::GetWidth() * fDeadAreaScaleX + uLevel * fTextHeight;

    if (fXPos < fHorizontalBorder) {

        fXPos = fHorizontalBorder;
    }

    if (fYPos < fBorderTop) {

        fYPos = fBorderTop;
    }

    static const wchar_t *wszSubMenuPrompt = L" > ";
    static const wchar_t *wszCommandPrompt = L"...";

    const float fLastTextLine = Asura_Viewport::GetHeight() - fBorderBottom - fTextHeight + 0.1f;
    const unsigned int uMaxLines = Asura_Maths::FloatToInt_Chop((Asura_Viewport::GetHeight() - (fBorderTop + fBorderBottom)) / fTextHeight);

    wchar_t wszNameBuffer[256];
    memset(wszNameBuffer, 0, sizeof(wszNameBuffer));
    wchar_t wszValueBuffer[256];
    memset(wszValueBuffer, 0, sizeof(wszValueBuffer));




    const wchar_t *wszSelection = Asura_DebugVariableSystem::GetSelectedPath();
    wchar_t wszSelectionBuffer[256];

    ASURA_ASSERT(wcslen(wszSelection) < 256, "selected path too long");
    Asura_PrintfToBfr(wszSelectionBuffer, L"%s", 256, true, wszSelection);
    wszSelection = wszSelectionBuffer;

    unsigned int uRootLength = 0;
    if (bLeaf || !Asura_DebugVariableSystem::ShouldCollapse()) {

        if (uLevel > 0) {

            unsigned int uPreviousLevelStart = 0;
            unsigned int uPreviousLevelLength = 0;
            Asura_StringUtil::FindStringPartByIndex(wszSelection, L'.', uLevel - 1, uPreviousLevelStart, uPreviousLevelLength);
            uRootLength = uPreviousLevelStart + uPreviousLevelLength;



            ASURA_ASSERT(uRootLength < 256, "variable too long");
            if (uRootLength < 256) {

                wszSelectionBuffer[uRootLength] = L'.';
                ++uRootLength;
            }
        }

    } else {

        unsigned int uLevelStart = 0;
        unsigned int uLevelLength = 0;
        Asura_StringUtil::FindStringPartByIndex(wszSelection, L'.', uLevel, uLevelStart, uLevelLength);
        uRootLength = uLevelStart + uLevelLength;



        ASURA_ASSERT(uRootLength < 256, "variable too long");
        if (uRootLength < 256) {

            wszSelectionBuffer[uRootLength] = L'.';
            ++uRootLength;
        }
    }

    unsigned int uSelectionSubstringStart = 0;
    unsigned int uSelectionSubstringLength = 0;
    Asura_StringUtil::FindStringPartByIndex(wszSelection, L'.', uLevel, uSelectionSubstringStart, uSelectionSubstringLength);

    float fNameWidth = 0.0f;
    float fValueWidth = 0.0f;
    unsigned int uEntries = 0;
    unsigned int uSelectedEntry = 0;

    unsigned int uVariableSubstringStart = 0;
    unsigned int uVariableSubstringLength = 0;

    for (const Asura_DebugVariableSystem::DVS_Item *pxItem = Asura_DebugVariableSystem::RootItem(); pxItem; pxItem = pxItem->m_pxNext) {

        const wchar_t *wszItem = pxItem->m_wszName;


        if (wcsnicmp(wszItem, wszSelection, uRootLength)) continue; // RULE-EXCEPTION: R35, braces shift the ucIgnore scopes and relocation CRC.


        if (pxItem->IsAllowed()) {

            if (Asura_StringUtil::FindStringPartByIndex(wszItem, L'.', uLevel, uVariableSubstringStart, uVariableSubstringLength) == true) {


                if (wcsnicmp(&wszItem[uVariableSubstringStart], wszNameBuffer, uVariableSubstringLength)) {


                    if (uVariableSubstringStart == uSelectionSubstringStart &&
                        uVariableSubstringLength == uSelectionSubstringLength &&
                        !wcsnicmp(&wszItem[uVariableSubstringStart], &wszSelection[uVariableSubstringStart], uVariableSubstringLength)) {

                        uSelectedEntry = uEntries;
                    }


                    ++uVariableSubstringLength;

                    ASURA_ASSERT(uVariableSubstringLength < sizeof(wszNameBuffer)/sizeof(wszNameBuffer[0]), "Variable length is huge!");
                    if (uVariableSubstringLength > 256) {

                        uVariableSubstringLength = 256;
                    }
                    Asura_PrintfToBfr(wszNameBuffer, L"%s", uVariableSubstringLength, true, &wszItem[uVariableSubstringStart]);

                    unsigned int uLevelOfVariable = Asura_StringUtil::CountInstancesOfCharacter(wszItem, L'.');


                    if (uLevel == uLevelOfVariable) {

                        if (pxItem->m_pxVariable) {

                            Asura_DebugVariableSystem::GetVariableValue(pxItem->m_pxVariable, wszValueBuffer, 256);

                        } else {
                            if (pxItem->m_pxCommand) {


















                                Asura_StringUtil::Copy(wszValueBuffer, wszCommandPrompt, 256);


                            } else {

                                wszValueBuffer[0] = 0;
                            }
                        }

                    } else {

                        Asura_StringUtil::Copy(wszValueBuffer, wszSubMenuPrompt, 256);
                    }

                    float fStringWidth = Asura_Font_System::GetWidthOfString(wszValueBuffer, m_fFontScale, 0xFFFFFFFF);
                    if (fStringWidth > fValueWidth) {

                        fValueWidth = fStringWidth;
                    }
                    fStringWidth = Asura_Font_System::GetWidthOfString(wszNameBuffer, m_fFontScale, 0xFFFFFFFF);
                    if (fStringWidth > fNameWidth) {

                        fNameWidth = fStringWidth;
                    }

                    ++uEntries;
                }
            }
        }
    }


    float fHeight = uEntries * fTextHeight;

    unsigned int uBGColour = GetDVSBackGroundColour();

    const float fWidth = fNameWidth + fValueWidth;
    const float fRightHandBorder = Asura_Font_System::GetWidthOfString(L" + ", fIncrFontScale, 0xFFFFFFFF);
    const float fMaxXPos = Asura_Viewport::GetWidth() - fHorizontalBorder - fRightHandBorder;
    if (fXPos + fWidth > fMaxXPos) {

        fXPos = fMaxXPos - fWidth;

        if (fXPos < fHorizontalBorder) {

            fXPos = fHorizontalBorder;
        }
        uBGColour = dbg_uDVSMenuSolidBGColour;
    }


    ASURA_ASSERT(uLevel < uASURA_DVS_MAX_LEVELS, "too many DVS levels");
    unsigned int uItemsToSkip = Asura_Maths::Min(s_auItemsToSkip[uLevel], uSelectedEntry);
    const float fClippedMenuHeight = fHeight - uItemsToSkip * fTextHeight;
    fHeight = fClippedMenuHeight;
    float fBottomOfMenu = fYPos + fClippedMenuHeight;

    if (fBottomOfMenu > Asura_Viewport::GetHeight() - fBorderBottom) {

        fYPos = Asura_Maths::Max(fBorderTop, Asura_Viewport::GetHeight() - fBorderBottom - fClippedMenuHeight);
        fBottomOfMenu = fYPos + fClippedMenuHeight;
    }

    if (fBottomOfMenu > Asura_Viewport::GetHeight() - fBorderBottom) {

        if (fYPos > Asura_Viewport::GetHeight() / 2.0f) {

            fYPos = fBorderTop;
        }
        const float fBottomOfSelectedItem = fYPos + (uSelectedEntry - uItemsToSkip + 1) * fTextHeight;
        if (fBottomOfSelectedItem > Asura_Viewport::GetHeight() - fBorderBottom) {

            uItemsToSkip += Asura_Maths::FloatToInt_Chop((fBottomOfSelectedItem - (Asura_Viewport::GetHeight() - fBorderBottom)) / fTextHeight + 1.0f);
            if (uItemsToSkip > uSelectedEntry) {

                uItemsToSkip = uSelectedEntry;
            }
        }
        const float fMaxHeight = Asura_Viewport::GetHeight() - fBorderBottom - fYPos;

        fHeight = Asura_Maths::FloatToInt_Chop(fMaxHeight / fTextHeight) * fTextHeight;
    }
    s_auItemsToSkip[uLevel] = uItemsToSkip;


    RenderQuad(fXPos, fYPos, fWidth, fHeight, uBGColour);


    if (s_bCursorEnabled) {

        const bool bAllowScrollUp = uItemsToSkip > 0;
        const bool bAllowScrollDown = uEntries > uMaxLines && uItemsToSkip < uEntries - uMaxLines;
        const float fScrollTextScale = 1.0f;
        if (bAllowScrollUp) {

            float fX = fXPos;
            float fY = fYPos - fTextHeight * fScrollTextScale;
            float fW = fWidth;
            float fH = fTextHeight * fScrollTextScale;
            RenderQuad(fX, fY, fW, fH, uBGColour);

            Asura_Font_System::Print(fX, fY, m_fFontScale * fScrollTextScale, dbg_uDVSVariableNameColour, 2, " -more- ");
            if (CheckCursorPosition(fX, fY, fW, fH)) {

                uItemToSelect = Asura_DebugVariableSystem::KEYMAP_MOVEUP;
            }
        }
        if (bAllowScrollDown) {

            float fX = fXPos;
            float fY = fYPos + fHeight;
            float fW = fWidth;
            float fH = fTextHeight * fScrollTextScale;
            RenderQuad(fX, fY, fW, fH, uBGColour);

            Asura_Font_System::Print(fX, fY, m_fFontScale * fScrollTextScale, dbg_uDVSVariableNameColour, 2, " -more- ");
            if (CheckCursorPosition(fX, fY, fW, fH)) {

                uItemToSelect = Asura_DebugVariableSystem::KEYMAP_MOVEDOWN;
            }
        }
    }

    float fSelectionYPos = 0.0f;
    memset(wszNameBuffer, 0, sizeof(wszNameBuffer));
    memset(wszValueBuffer, 0, sizeof(wszValueBuffer));
    unsigned int uValuesToSkip = 0;

    for (const Asura_DebugVariableSystem::DVS_Item *pxItem = Asura_DebugVariableSystem::RootItem(); pxItem && fYPos <= fLastTextLine; pxItem = pxItem->m_pxNext) {

        const wchar_t *wszItem = pxItem->m_wszName;


        if (wcsnicmp(wszItem, wszSelection, uRootLength)) continue; // RULE-EXCEPTION: R35, braces shift the ucIgnore scopes and relocation CRC.


        if (pxItem->IsAllowed()) {


            if (Asura_StringUtil::FindStringPartByIndex(wszItem, L'.', uLevel, uVariableSubstringStart, uVariableSubstringLength) == true) {

                if (wcsnicmp(&wszItem[uVariableSubstringStart], wszNameBuffer, uVariableSubstringLength)) {

                    unsigned int uLevelOfVariable = Asura_StringUtil::CountInstancesOfCharacter(wszItem, L'.');

                    if (uItemsToSkip > 0) {


                        Asura_PrintfToBfr(wszNameBuffer, L"%s", uVariableSubstringLength + 1, true, &wszItem[uVariableSubstringStart]);
                        --uItemsToSkip;

                    } else {


                        if (CheckCursorPosition(fXPos, fYPos, fWidth, fTextHeight)) {

                            char acName[128];

                            Asura_PrintfToBfr(acName, "%S", 128, true, pxItem->m_wszName);
                            uItemToSelect = Asura_GetHashID(acName);
                        }

                        bool bSelected = false;

                        if (uVariableSubstringStart == uSelectionSubstringStart &&
                            uVariableSubstringLength == uSelectionSubstringLength &&
                            !wcsnicmp(&wszItem[uVariableSubstringStart], &wszSelection[uVariableSubstringStart], uVariableSubstringLength)) {

                            bSelected = true;
                            fSelectionYPos = fYPos;

                            RenderQuad(fXPos, fYPos, fWidth, fTextHeight, GetDVSSelectedVariableColour());

                            if (uLevel == uLevelOfVariable && !wcsicmp(wszItem, wszSelection)) {

                                unsigned int uIntegerScale;
                                float fFloatScale;
                                Asura_DebugVariableSystem::GetIncrementValues(uIntegerScale, fFloatScale);

                                wszValueBuffer[0] = 0;

                                bool bIncrDecr = false;
                                if (pxItem->m_pxVariable) {

                                    switch (pxItem->m_pxVariable->GetType()) {


                                    case Asura_CommandConsole_VarRepository::Var::TYPE_INT: {

                                        Asura_PrintfToBfr(wszValueBuffer, L"+/- %i", 256, true, uIntegerScale);
                                        bIncrDecr = true;
                                        break;
                                    }


                                    case Asura_CommandConsole_VarRepository::Var::TYPE_FLOAT: {

                                        Asura_PrintfToBfr(wszValueBuffer, L"+/- %0.6f", 256, true, Asura_Maths::FtoD(fFloatScale));
                                        bIncrDecr = true;
                                        break;
                                    }
                                    case Asura_CommandConsole_VarRepository::Var::TYPE_BOOLEAN:
                                        break;
                                    case Asura_CommandConsole_VarRepository::Var::TYPE_STRING:
                                        break;
                                    }


                                } else {
                                    if (pxItem->m_pxCommand) {

                                        pxItem->m_pxCommand->AddDVSText(wszValueBuffer, 256);
                                    }
                                }

                                if (wcslen(wszValueBuffer) > 0 && (!pxItem->m_pxVariable || !pxItem->m_pxVariable->IsReadOnly())) {

                                    float fIncrementWidth = Asura_Font_System::GetWidthOfString(wszValueBuffer, m_fFontScale, 0xFFFFFFFF);
                                    float fIncrementXPos = Asura_Viewport::GetWidth() - fHorizontalBorder - fIncrementWidth;
                                    RenderQuad(fIncrementXPos, fBorderTop, fIncrementWidth, fTextHeight, dbg_uDVSMenuBackgroundColour);
                                    Asura_Font_System::Print(fIncrementXPos, fBorderTop, m_fFontScale, dbg_uDVSVariableNameColour, 2, wszValueBuffer);
                                }

                                if (s_bCursorEnabled) {

                                    float fButtonY = fBorderTop + fTextHeight * 1.5f;


                                    {
                                        const float fButtonWidth = Asura_Font_System::GetWidthOfString(L" + ", fIncrFontScale, 0xFFFFFFFF);
                                        const float fButtonHeight = fTextHeight * fIncrScale;

                                        const float fButtonX = Asura_Viewport::GetWidth() - fHorizontalBorder - fButtonWidth;

                                        RenderQuad(fButtonX, fButtonY, fButtonWidth, fButtonHeight, dbg_uDVSMenuBackgroundColour);

                                        Asura_Font_System::Print(fButtonX, fButtonY, fIncrFontScale, dbg_uDVSVariableNameColour, 2, " + ");
                                        if (CheckCursorPosition(fButtonX, fButtonY, fButtonWidth, fButtonHeight)) {

                                            uItemToSelect = Asura_DebugVariableSystem::KEYMAP_INCREASEVALUE;
                                        }
                                        fButtonY += (fIncrScale + 0.5f) * fTextHeight;


                                        RenderQuad(fButtonX, fButtonY, fButtonWidth, fButtonHeight, dbg_uDVSMenuBackgroundColour);

                                        Asura_Font_System::Print(fButtonX, fButtonY, fIncrFontScale, dbg_uDVSVariableNameColour, 2, " - ");
                                        if (CheckCursorPosition(fButtonX, fButtonY, fButtonWidth, fButtonHeight)) {

                                            uItemToSelect = Asura_DebugVariableSystem::KEYMAP_DECREASEVALUE;
                                        }
                                        fButtonY += (fIncrScale + 0.5f) * fTextHeight;
                                    }

                                    if (bIncrDecr) {

                                        const float fButtonWidth = Asura_Font_System::GetWidthOfString(L" ++ ", m_fFontScale, 0xFFFFFFFF);
                                        const float fButtonHeight = fTextHeight;

                                        const float fButtonX = Asura_Viewport::GetWidth() - fHorizontalBorder - fButtonWidth;



                                        RenderQuad(fButtonX, fButtonY, fButtonWidth, fButtonHeight, dbg_uDVSMenuBackgroundColour);

                                        Asura_Font_System::Print(fButtonX, fButtonY, m_fFontScale, dbg_uDVSVariableNameColour, 2, " ++ ");
                                        if (CheckCursorPosition(fButtonX, fButtonY, fButtonWidth, fButtonHeight)) {

                                            uItemToSelect = Asura_DebugVariableSystem::KEYMAP_INCREASEVALUEINCREMENT;
                                        }
                                        fButtonY += fButtonHeight;


                                        RenderQuad(fButtonX, fButtonY, fButtonWidth, fButtonHeight, dbg_uDVSMenuBackgroundColour);

                                        Asura_Font_System::Print(fButtonX, fButtonY, m_fFontScale, dbg_uDVSVariableNameColour, 2, " -- ");
                                        if (CheckCursorPosition(fButtonX, fButtonY, fButtonWidth, fButtonHeight)) {

                                            uItemToSelect = Asura_DebugVariableSystem::KEYMAP_DECREASEVALUEINCREMENT;
                                        }
                                        fButtonY += fButtonHeight;
                                    }
                                }
                            }
                        }


                        ++uVariableSubstringLength;

                        ASURA_ASSERT(uVariableSubstringLength < sizeof(wszNameBuffer)/sizeof(wszNameBuffer[0]), "Variable length is huge!");
                        if (uVariableSubstringLength > 256) {

                            uVariableSubstringLength = 256;
                        }
                        Asura_PrintfToBfr(wszNameBuffer, L"%s", uVariableSubstringLength, true, &wszItem[uVariableSubstringStart]);


                        Asura_Font_System::Print(fXPos, fYPos, m_fFontScale, dbg_uDVSVariableNameColour, 2, wszNameBuffer);


                        if (uLevel == uLevelOfVariable) {

                            unsigned int uColour = dbg_uDVSVariableValueColour;
                            if (pxItem->m_pxVariable) {

                                Asura_DebugVariableSystem::GetVariableValue(pxItem->m_pxVariable, wszValueBuffer, 256);
                                uColour = pxItem->m_pxVariable->IsReadOnly() ? dbg_uDVSReadOnlyVariableColour : dbg_uDVSVariableValueColour;
                                if (bSelected) {

                                    const char *szHelpText = pxItem->m_pxVariable->GetHelpText();
                                    if (szHelpText) {

                                        Asura_PrintfToBfr(s_awcHelpTextBuffer, L"%S", 256, true, szHelpText);

                                        Asura_StringUtil::ReplaceAllChars(s_awcHelpTextBuffer, L'\n', L' ');
                                    }
                                }
                            }
                            else if (pxItem->m_pxCommand) {

                                if (bSelected) {

                                    wchar_t wszHelpCommand[128];

                                    pxItem->m_pxCommand->AddInterogateText(wszHelpCommand, 128);
                                    Asura_CommandConsole::Execute(wszHelpCommand, NULL, HelpOutputCallback);


                                } else {

                                    Asura_StringUtil::Copy(wszValueBuffer, wszCommandPrompt, 256);
                                }

                            } else {

                                wszValueBuffer[0] = 0;
                            }
                            if (uValuesToSkip) {

                                --uValuesToSkip;
                            }
                            else if (wszValueBuffer[0]) {

                                if (bSelected) {

                                    unsigned int uNewLines = Asura_StringUtil::CountInstancesOfCharacter(wszValueBuffer, L'\n');
                                    if (uNewLines) {

                                        RenderQuad(fXPos + fNameWidth, fYPos + fTextHeight, fValueWidth, uNewLines * fTextHeight, dbg_uDVSSelectedVariableColour);
                                        uValuesToSkip = uNewLines;
                                    }
                                }
                                Asura_Font_System::Print(fXPos + fNameWidth, fYPos, m_fFontScale, uColour, 2, wszValueBuffer);
                            }

                        } else {

                            if (uValuesToSkip) {

                                --uValuesToSkip;

                            } else {

                                Asura_Font_System::Print(fXPos + fNameWidth, fYPos, m_fFontScale, dbg_uDVSVariableNameColour, 2, wszSubMenuPrompt);
                            }
                        }


                        fYPos += fTextHeight;
                    }
                }
            }
        }
    }

    Asura_Render::FlushDisplay();


    if (Asura_DebugVariableSystem::ShouldCollapse() && !bLeaf) {

        fXPos += fTextHeight;
        fYPos += 1.0f;

    } else {

        fXPos += fWidth;
        fYPos = fSelectionYPos;
    }

    return uItemToSelect;
}
// match: 0x0101CBD0
bool Asura_CommandConsole_IO_Default::CheckCursorPosition(float fX, float fY, float fW, float fH)
{













    return false;
}


// match: 0x0101CC10
void Asura_CommandConsole_IO_Default::DumpDVSTree()
{
    __Asura_Logfile_Retail_Clear(ASURA_DVS_LOGFILE);
    for (const Asura_DebugVariableSystem::DVS_Item *pxItem = Asura_DebugVariableSystem::RootItem();
         pxItem; pxItem = pxItem->m_pxNext) {
        __Asura_LogfileOutput(ASURA_DVS_LOGFILE, "%S\n", pxItem->m_wszName);
    }
}
// match: 0x0101CCA0
void Asura_CommandConsole_IO_Default::HelpOutputCallback(const wchar_t *wszOutput)
{
    Asura_StringUtil::Copy(s_awcHelpTextBuffer, wszOutput, 256);
}


// match: 0x0101CD00
void Asura_CommandConsole_IO_Default::Render()
{

    if (Asura_ScreenShot_System::IsScreenShotPending()) {

        return;
    }



    RenderDebugVariableSystem();


    ASURA_ASSERT(m_fPosY >= 0.0f, "");
    if (m_fPosY == 0.0f) { return; }

    if (m_iTextureIdx == -2) {
        bool bWasNew;

        m_iTextureIdx = Asura_Texture_Management::AddTexture(CONSOLE_TEXTURE_NAME, &bWasNew);
        if (bWasNew) {


            Asura_Texture_Management::LoadTextures();
        }
    }












    {
        Asura_Render::Overlay.Colour = m_uBackgroundColour;
        Asura_Render::Overlay.TranslucencyMode = ASURA_TRANSLUCENCY_NORMAL;
        Asura_Render::Overlay.TextureIndex = m_iTextureIdx;

        Asura_Render::Overlay.SetRectXY(0.0f, 0.0f, (float)Asura_Viewport::GetWidth(), m_fPosY);

        const float fProportionVisible = m_fPosY / (float)Asura_Viewport::GetHeight();
        Asura_Render::Overlay.SetRectUV(0.0f, 1.0f - fProportionVisible, 1.0f, fProportionVisible);

        Asura_Render::Overlay.Render(true);
    }

    Asura_Render::FlushDisplay();

    const wchar_t *wszInput;
    unsigned int uCursorPos;
    Asura_CommandConsole::GetInputBfrInfo(&wszInput, &uCursorPos);

    const wchar_t *const *pwszOutput;
    unsigned int uFirstOutputLine, uNumOutputLines;
    Asura_CommandConsole::GetOutputBfrInfo(&pwszOutput, &uFirstOutputLine, &uNumOutputLines, NULL);


    {
        CheckAndSetFontHandle();

        const float fWidthOfSpace = Asura_Font_System::GetWidthOfChar(L' ', m_fFontScale);
        const float fFontHeight = Asura_Font_System::GetFontHeight() * m_fFontScale;

        float fY = m_fPosY - (CONSOLE_BORDER_Y + fFontHeight);
        if (fY + fFontHeight >= 0.0f) {


            if (m_bDisplayInputBuffer) {








                Asura_Font_System::Print(m_fBorderX * fWidthOfSpace, fY, m_fFontScale, 0xFFFFFFFF, 0x1002, L"> %s", wszInput);


                if (m_fDurationOfCurBlink != 0.0f) {


                    float fCursorX = m_fBorderX * fWidthOfSpace
                        + Asura_Font_System::GetWidthOfString(L"> ", m_fFontScale, 0xFFFFFFFF)
                        + Asura_Font_System::GetWidthOfString(wszInput, m_fFontScale, uCursorPos);


                    Asura_Font_System::Print(fCursorX, fY, m_fFontScale, 0xFFEF2222, 2, L"|");
                }
            }


            if (uNumOutputLines) {

                const unsigned int uNumLinesToDisplay = Asura_Maths::Min(uNumOutputLines, CONSOLE_NUM_LINES_TO_DISPLAY) - 1;


                unsigned int uLine = uFirstOutputLine + m_uFirstLineToDisplay + uNumLinesToDisplay;
                if (uLine >= 128) {

                    uLine -= 128;
                }




                if (m_bDisplayInputBuffer) {
                    fY -= 2.0f * fFontHeight;
                }




                for (; fY >= 0.0f; fY -= fFontHeight) {
                    Asura_Font_System::Print(m_fBorderX * fWidthOfSpace, fY, m_fFontScale, 0xFFFFFFFF, 2, pwszOutput[uLine]);


                    if (uLine == uFirstOutputLine) { break; }

                    uLine = uLine ? uLine - 1 : 127;
                }
            }
        }
    }


    Asura_Render::FlushDisplay();
}
// match: 0x0101D350
void Asura_CommandConsole_IO_Default::Reset()
{

    if (m_iTextureIdx != -1) {

        m_iTextureIdx = -2;
    }

    m_iFontHandle = -1;

    m_bDown = false;
    m_fPosY = 0.0f;
    m_fDestY = 0.0f;
}
// match: 0x0101D3E0
void Asura_CommandConsole_IO_Default::Scroll(bool bDown, bool bToEnd)
{
    unsigned int uNumLines;
    Asura_CommandConsole::GetOutputBfrInfo(NULL, NULL, &uNumLines, NULL);

    int iDelta;
    if (bDown) {


        unsigned int uLastForFirst = uNumLines > CONSOLE_NUM_LINES_TO_DISPLAY ?
            uNumLines - CONSOLE_NUM_LINES_TO_DISPLAY : 0;

        ASURA_ASSERT(m_uFirstLineToDisplay <= uLastForFirst, "");
        iDelta = Asura_Maths::Min(CONSOLE_SCROLL_DELTA, uLastForFirst - m_uFirstLineToDisplay);

    } else {

        iDelta = -static_cast<int>(Asura_Maths::Min(CONSOLE_SCROLL_DELTA, m_uFirstLineToDisplay));
    }

    m_uFirstLineToDisplay += iDelta;
}
// match: 0x0101D590
void Asura_CommandConsole_IO_Default::SetDown(bool bDown, bool bInstantTransition)
{
    m_bDown = bDown;

    float fFullyDown = Asura_Maths::Min(CONSOLE_FULLY_DOWN_POS_Y, (float)Asura_Viewport::GetHeight());
    m_fDestY = bDown ? fFullyDown : 0.0f;

    if (bInstantTransition) {

        m_fPosY = m_fDestY;
    }

    if (bDown) { m_bDisplayInputBuffer = true; }
}
// match: 0x0101D690
void Asura_CommandConsole_IO_Default::SetPartiallyDown(unsigned int uNumLines, bool bInstantTransition)
{
    const Asura_Font *pxFont = Asura_Font_System::GetFont(m_iFontHandle);
    if (!pxFont) { return; }

    m_bDown = false;

    if (uNumLines) {

        m_fDestY = pxFont->GetFontHeight() * uNumLines * m_fFontScale;
        m_fDestY += CONSOLE_BORDER_Y;

    } else {

        m_fDestY = 0.0f;
    }
    if (bInstantTransition) {

        m_fPosY = m_fDestY;
    }
    if (uNumLines) { m_bDisplayInputBuffer = false; }

}
// match: 0x0101D7B0
void Asura_CommandConsole_IO_Default::Update()
{
    const float fFrameTime = Asura_Timers::GetFrameTime();


    m_fDestY = Asura_Maths::Min(m_fDestY, (float)Asura_Viewport::GetHeight());
    if (m_fPosY > m_fDestY) {

        m_fPosY = Asura_Maths::Max(m_fDestY, m_fPosY - fFrameTime * CONSOLE_MOVE_DOWN_RATE);

    } else if (m_fPosY < m_fDestY) {

        m_fPosY = Asura_Maths::Min(m_fDestY, m_fPosY + fFrameTime * CONSOLE_MOVE_DOWN_RATE);
    }



    if (m_fPosY > 0.0f) {


        if (m_fDurationOfCurBlink != 0.0f) {

            m_fDurationOfCurBlink -= fFrameTime;
            if (m_fDurationOfCurBlink <= 0.0f) {

                m_fDurationOfCurBlink = 0.0f;
                m_fTimeUntilNextBlink = CONSOLE_CURSOR_TIME_BETWEEN_BLINKS;
            }

        } else {

            ASURA_ASSERT(m_fTimeUntilNextBlink > 0.0f, "");
            m_fTimeUntilNextBlink -= fFrameTime;

            if (m_fTimeUntilNextBlink <= 0.0f) {

                m_fDurationOfCurBlink = CONSOLE_CURSOR_BLINK_DURATION;
                m_fTimeUntilNextBlink = 0.0f;
            }
        }
    }
}

// match: 0x0101DA50
void Asura_CommandConsole_IO_Default::SetFont(const char *szFontName)
{
    m_szFontName = szFontName;

    m_iFontHandle = -1;
}
// match: 0x0101DAA0
bool Asura_CommandConsole_IO_Default::SetFont(int iHandle)
{
    if (Asura_Font_System::DoesFontHandleExist(iHandle)) {

        m_iFontHandle = iHandle;
        return true;
    }

    ASURA_ASSERT(false, "invalid font handle");
    return false;
}
// match: 0x0101DBF0
const wchar_t *Asura_CommandConsole_IO_Default::GetLineSplitPoint(const wchar_t *wszLine)
{
    float fTemp;
    int iTemp;

    CheckAndSetFontHandle();

    const float fWidthOfSpace = Asura_Font_System::GetWidthOfChar(L' ', m_fFontScale);

    return Asura_Font_System::FindSplitPoint(wszLine, Asura_Viewport::GetWidth() - 2.0f * m_fBorderX * fWidthOfSpace,
        m_fFontScale, fTemp, iTemp);
}

// match: 0x0101DD10
void Asura_CommandConsole_IO_Default::CheckAndSetFontHandle()
{

    if (m_iFontHandle == -1 && m_szFontName) {

        m_iFontHandle = Asura_Font_System::GetFontHandle(m_szFontName);
        if (m_iFontHandle == -1) {

            m_szFontName = NULL;
        }
    }


    if (m_iFontHandle == -1) {

        Asura_Font_System::SetFontToDefault();

    } else {

        Asura_Font_System::SetFont(m_iFontHandle);
    }
}
