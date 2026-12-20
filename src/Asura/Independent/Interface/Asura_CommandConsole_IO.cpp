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
