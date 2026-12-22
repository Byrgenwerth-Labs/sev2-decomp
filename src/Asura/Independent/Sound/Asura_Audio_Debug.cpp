#include "Sound/Asura_Audio_Debug.h"

#include "Core/Asura_String.h"
#include "Debugging/Asura_DebugText.h"
#include "Interface/Asura_CommandConsole.h"
#include "Rendering/Asura_Primitive_Render.h"
#include "Rendering/Asura_Viewport.h"
#include "Sound/Asura_Audio_System.h"
#include "Sound/Asura_Dialogue_System.h"
#include "Sound/Asura_Dynamic_Music_System.h"
#include "Sound/Asura_Sound_Event_System.h"
#include "Sound/Asura_Sound_Mixer.h"
#include "Sound/Asura_StreamingBackgroundSound_System.h"

// data: 0x01A3004C
static const wchar_t *wszAUDIO_DEBUG_TOGGLE = L"Audio.DebugTool.Visible";
// data: 0x01A30050
static const wchar_t *wszAUDIO_DEBUG_OPACITY = L"Audio.DebugTool.Opacity";
// data: 0x01A30054
static const wchar_t *wszAUDIO_DEBUG_MODE_OVERVIEW = L"Audio.DebugTool.Modes.Overview";
// data: 0x01A30058
static const wchar_t *wszAUDIO_DEBUG_MODE_EVENTLIST = L"Audio.DebugTool.Modes.Event_List";
// data: 0x01A3005C
static const wchar_t *wszAUDIO_DEBUG_MODE_EVENTDRAW = L"Audio.DebugTool.Modes.Event_Draw";
// data: 0x01A30060
static const wchar_t *wszAUDIO_DEBUG_MODE_DYNAMICMUSIC = L"Audio.DebugTool.Modes.Dynamic_Music";
// data: 0x01A30064
static const wchar_t *wszAUDIO_DEBUG_MODE_MIXERS = L"Audio.DebugTool.Modes.Mixers";
// data: 0x01A30068
static const wchar_t *wszAUDIO_DEBUG_MODE_STREAMINGBGD = L"Audio.DebugTool.Modes.Streaming_Background";
// data: 0x01A3006C
static const wchar_t *wszAUDIO_DEBUG_MODE_OCCLUSION = L"Audio.DebugTool.Modes.Occlusion";
// data: 0x01A30070
static const wchar_t *wszAUDIO_DEBUG_MODE_DIALOGUE = L"Audio.DebugTool.Modes.Dialogue";

// data: 0x01BE5D2C
bool Asura_Audio_Debug::s_bEnabled = false;
// data: 0x01BE5D2D
bool Asura_Audio_Debug::s_bEnabled_Requested = false;
// data: 0x01BE5D30
ASURA_AUDIO_DEBUG_MODE Asura_Audio_Debug::s_eCurrentMode = ASURA_AUDIO_DEBUG_MODE_OVERVIEW;
// data: 0x01A30074
float Asura_Audio_Debug::s_fOpacity = 0.9f;
// data: 0x01BE5D34
unsigned int Asura_Audio_Debug::s_xPrimRenderCategory = 0;
// data: 0x01BE5D38
float Asura_Audio_Debug::s_fRender_MarginY = 0.0f;
// data: 0x01BE5D3C
float Asura_Audio_Debug::s_fRender_MarginX = 0.0f;











// match: 0x01171920
void Asura_Audio_Debug::Initialise()
{
    Asura_CommandConsole::AddVar(wszAUDIO_DEBUG_TOGGLE, &s_bEnabled_Requested);
    Asura_CommandConsole::AddVar(wszAUDIO_DEBUG_OPACITY, &s_fOpacity, 0.05f, 1.0f);

    Asura_CommandConsole::AddCmd(wszAUDIO_DEBUG_MODE_OVERVIEW, ConsoleCmd_Mode_Overview);
    Asura_CommandConsole::AddCmd(wszAUDIO_DEBUG_MODE_MIXERS, ConsoleCmd_Mode_Mixers);
    Asura_CommandConsole::AddCmd(wszAUDIO_DEBUG_MODE_DYNAMICMUSIC, ConsoleCmd_Mode_DynamicMusic);
    Asura_CommandConsole::AddCmd(wszAUDIO_DEBUG_MODE_EVENTDRAW, ConsoleCmd_Mode_EventDraw);
    Asura_CommandConsole::AddCmd(wszAUDIO_DEBUG_MODE_EVENTLIST, ConsoleCmd_Mode_EventList);
    Asura_CommandConsole::AddCmd(wszAUDIO_DEBUG_MODE_STREAMINGBGD, ConsoleCmd_Mode_StreamingBgd);
    Asura_CommandConsole::AddCmd(wszAUDIO_DEBUG_MODE_OCCLUSION, ConsoleCmd_Mode_Occlusion);
    Asura_CommandConsole::AddCmd(wszAUDIO_DEBUG_MODE_DIALOGUE, ConsoleCmd_Mode_Dialogue);



    s_xPrimRenderCategory = Asura_Primitive_Render::RegisterCategory("AudioDebug", true);

    s_fRender_MarginY = static_cast<float>(Asura_Viewport::GetHeight() / 24);
    s_fRender_MarginX = static_cast<float>(Asura_Viewport::GetWidth() / 32);
}

// match: 0x01171DC0
void Asura_Audio_Debug::Shutdown()
{
}



// match: 0x01171DF0
void Asura_Audio_Debug::Render()
{
    if (!s_bEnabled && s_bEnabled_Requested) {
        Asura_Primitive_Render::EnableCategory(s_xPrimRenderCategory, true);
        Asura_Primitive_Render::SetActive(true);
        s_bEnabled = true;
    } else if (s_bEnabled && !s_bEnabled_Requested) {
        Asura_Primitive_Render::EnableCategory(s_xPrimRenderCategory, false);
        s_bEnabled = false;
    }

    if (!s_bEnabled) {
        return;
    }
    switch (s_eCurrentMode) {
        case ASURA_AUDIO_DEBUG_MODE_OVERVIEW:
            Render_Overview();
            break;
        case ASURA_AUDIO_DEBUG_MODE_EVENT_LIST:
            Render_EventList();
            break;
        case ASURA_AUDIO_DEBUG_MODE_EVENT_DRAW:
            Render_EventDraw();
            break;
        case ASURA_AUDIO_DEBUG_MODE_MIXERS:
            Render_Mixers();
            break;
        case ASURA_AUDIO_DEBUG_MODE_MONITOR:
            Render_Monitor();
            break;
        case ASURA_AUDIO_DEBUG_MODE_DYNAMIC_MUSIC:
            Render_Dynamic_Music();
            break;
        case ASURA_AUDIO_DEBUG_MODE_STREAMING_BGD:
            Render_Streaming_Bgd();
            break;
        case ASURA_AUDIO_DEBUG_MODE_STREAMS:
            Render_ActiveStreams();
            break;
        case ASURA_AUDIO_DEBUG_MODE_OCCLUSION:
            Render_Occlusion();
            break;
        case ASURA_AUDIO_DEBUG_MODE_DIALOGUE:
            Render_Dialogue();
            break;
        case ASURA_AUDIO_DEBUG_NUM_MODES:
            ASURA_ASSERT(false, "Invalid mode");
            break;
    }
}

// match: 0x01171FF0
void Asura_Audio_Debug::SetMode(const ASURA_AUDIO_DEBUG_MODE eMode)
{
    if (eMode != ASURA_AUDIO_DEBUG_NUM_MODES) {
        s_eCurrentMode = eMode;
    }
}

// match: 0x01172030
unsigned int Asura_Audio_Debug::GetColour1(const float fOpacityFraction)
{
    const float fOpacity = s_fOpacity * fOpacityFraction;
    const unsigned int uOpacity = static_cast<unsigned int>(fOpacity * 255.0f) << 24;
    return uOpacity | 0xFFE8D1;
}

// match: 0x011720D0
unsigned int Asura_Audio_Debug::GetColour2(const float fOpacityFraction)
{
    const float fOpacity = s_fOpacity * fOpacityFraction;
    const unsigned int uOpacity = static_cast<unsigned int>(fOpacity * 255.0f) << 24;
    return uOpacity | 0xADA9A1;
}
// match: 0x01172170
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Audio_Debug::Render_Overview()
{
    const float fWidth = 420.0f;
    const float fHeight = 410.0f;

    Asura_Vector_2 xTopLeft(static_cast<float>(Asura_Viewport::GetWidth()) - (fWidth + s_fRender_MarginX),
                            static_cast<float>(Asura_Viewport::GetHeight()) - (fHeight + s_fRender_MarginY));
    Asura_Vector_2 xBottomRight(static_cast<float>(Asura_Viewport::GetWidth()) - s_fRender_MarginX,
                                static_cast<float>(Asura_Viewport::GetHeight()) - s_fRender_MarginY);

    Render_Panel(xTopLeft, xBottomRight, "Overview");

    Asura_Vector_2 xPos(xTopLeft);
    xPos.x += Asura_Primitive_Render::GetDebugFontWidth();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    char szBuffer[128];
    const unsigned int uTextCol = GetColour1(1.0f);
    const unsigned int uDivCol = GetColour2(1.0f);
    const unsigned int uVolChars = 8;

    unsigned int uChannels = 0;
    unsigned int uActiveVoices = 0;
    unsigned int uActiveStreams = 0;
    unsigned int uMaxVoices = 0;
    Asura_Audio_System::Debug_GetSummary(uChannels, uActiveVoices, uActiveStreams, uMaxVoices, szBuffer, sizeof(szBuffer));

    const float fDivStartX = xTopLeft.x + Asura_Primitive_Render::GetDebugFontWidth();
    const float fDivEndX = xBottomRight.x - (Asura_Primitive_Render::GetDebugFontWidth() * 2.0f);
    float fDivY = xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() * 1.2f);

    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uDivCol, szBuffer);
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uDivCol);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_PrintfToBfr(szBuffer, "Channels:           %u", sizeof(szBuffer), true, uChannels);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uTextCol, szBuffer);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_PrintfToBfr(szBuffer, "Active voices:      %u", sizeof(szBuffer), true, uActiveVoices);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uTextCol, szBuffer);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_PrintfToBfr(szBuffer, "Active streams:     %u", sizeof(szBuffer), true, uActiveStreams);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uTextCol, szBuffer);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uDivCol, "Sound Events");
    fDivY = xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() * 1.2f);
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uDivCol);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    unsigned int uActiveSoundEvents = 0;
    unsigned int uMaxSoundEvents = 0;
    Asura_Sound_Event_System::Debug_GetActiveEvents(uActiveSoundEvents, uMaxSoundEvents);
    Asura_PrintfToBfr(szBuffer, "Active events:       %u of %u", sizeof(szBuffer), true, uActiveSoundEvents, uMaxSoundEvents);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uTextCol, szBuffer);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uDivCol, "Streaming Background Sounds");
    fDivY = xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() * 1.2f);
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uDivCol);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    for (unsigned int uSnd = 0; uSnd < 2; ++uSnd) {
        float fVolume = 0.0f;
        Asura_StreamingBackgroundSound_System::Debug_GetBgdSoundInfo(uSnd, szBuffer, fVolume);
        Asura_Primitive_Render::DrawTextScreenAbs(xPos, uTextCol, szBuffer);
        xPos.x = xBottomRight.x - (Asura_Primitive_Render::GetDebugFontWidth() * (uVolChars + 2));
        const float fVolMaxWidth = Asura_Primitive_Render::GetDebugFontWidth() * uVolChars;
        const float fVolWidth = fVolMaxWidth * fVolume;
        Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fVolMaxWidth, xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() - 2.0f)), uDivCol);
        Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fVolWidth, xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() - 2.0f)), uTextCol);
        xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
        xPos.x = xTopLeft.x + Asura_Primitive_Render::GetDebugFontWidth();
    }

    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uDivCol, "Dynamic Music");
    fDivY = xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() * 1.2f);
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uDivCol);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    char szBuffer2[128];
    Asura_Dynamic_Music_System::Debug_GetCompactInfo(szBuffer, szBuffer2, sizeof(szBuffer));
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uTextCol, szBuffer);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uTextCol, szBuffer2);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uDivCol, "Misc");
    fDivY = xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() * 1.2f);
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fDivStartX, fDivY), Asura_Vector_2(fDivEndX, fDivY), uDivCol);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_Sound_Mixer_System::Debug_GetActivePreset(szBuffer2, sizeof(szBuffer2));
    Asura_PrintfToBfr(szBuffer, "Mixer Preset: %s", sizeof(szBuffer), true, szBuffer2);
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uTextCol, szBuffer);
    xPos.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_Audio_Reverb xReverb;
    float fAmount;
    Asura_Audio_System::GetCurrentReverb(xReverb, fAmount);
    if (!xReverb.m_xName.GetString()) {
        Asura_StringUtil::Copy(szBuffer, "Reverb:       [None]", sizeof(szBuffer));
    } else {
        Asura_PrintfToBfr(szBuffer, "Reverb:       %s", sizeof(szBuffer), true, xReverb.m_xName.GetString());
    }
    Asura_Primitive_Render::DrawTextScreenAbs(xPos, uTextCol, szBuffer);
    xPos.x = xBottomRight.x - (Asura_Primitive_Render::GetDebugFontWidth() * (uVolChars + 2));
    const float fVolMaxWidth = Asura_Primitive_Render::GetDebugFontWidth() * uVolChars;
    const float fVolWidth = fVolMaxWidth * fAmount;
    Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fVolMaxWidth, xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() - 2.0f)), uDivCol);
    Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(xPos.x, xPos.y + 1.0f), Asura_Vector_2(xPos.x + fVolWidth, xPos.y + (Asura_Primitive_Render::GetDebugFontHeight() - 2.0f)), uTextCol);

    if (!Asura_Audio_System::GetListenerUsesCurrentCamera(0)) {
        Asura_Vector_3 xListenerPos;
        Asura_Matrix_3x3 xListenerOri;
        Asura_Audio_System::GetListenerPosition(&xListenerPos, &xListenerOri, 0);
        Asura_Primitive_Render::DrawSphereWorld(xListenerPos, 0.1f, 0xFF33DD33, 16, 8);
        Asura_Primitive_Render::DrawArrowWorld(xListenerPos, xListenerPos + (xListenerOri.GetColumn2() * 0.25f), 0xFFAADDAA, 0.125f, 0.0f);
    }
}

// match: 0x01173250
void Asura_Audio_Debug::Render_EventList()
{
    const float fWidth = static_cast<float>(Asura_Viewport::GetWidth()) * 0.38f;
    Asura_Vector_2 xTopLeft(static_cast<float>(Asura_Viewport::GetWidth()) - (fWidth + s_fRender_MarginX), s_fRender_MarginY);
    Asura_Vector_2 xBottomRight(static_cast<float>(Asura_Viewport::GetWidth()) - s_fRender_MarginX,
                                static_cast<float>(Asura_Viewport::GetHeight()) - s_fRender_MarginY);

    Render_Panel(xTopLeft, xBottomRight, "Sound Event List");

    xTopLeft.x += Asura_Primitive_Render::GetDebugFontWidth();
    xTopLeft.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_Sound_Event_System::Debug_RenderEventList(xTopLeft, xBottomRight);
}

// match: 0x011733D0
void Asura_Audio_Debug::Render_EventDraw()
{
    char szBuffer[128];
    const float fWidth = 340.0f;
    const float fHeight = 80.0f;
    Asura_Vector_2 xTopLeft(static_cast<float>(Asura_Viewport::GetWidth()) - (fWidth + s_fRender_MarginX),
                            static_cast<float>(Asura_Viewport::GetHeight()) - (fHeight + s_fRender_MarginY));
    Asura_Vector_2 xBottomRight(static_cast<float>(Asura_Viewport::GetWidth()) - s_fRender_MarginX,
                                static_cast<float>(Asura_Viewport::GetHeight()) - s_fRender_MarginY);

    Render_Panel(xTopLeft, xBottomRight, "Sound Event Draw");

    xTopLeft.x += Asura_Primitive_Render::GetDebugFontWidth();
    xTopLeft.y += Asura_Primitive_Render::GetDebugFontHeight();

    unsigned int uActiveSoundEvents = 0;
    unsigned int uMaxSoundEvents = 0;
    Asura_Sound_Event_System::Debug_GetActiveEvents(uActiveSoundEvents, uMaxSoundEvents);

    Asura_PrintfToBfr(szBuffer, "Active events:       %u of %u", sizeof(szBuffer), true, uActiveSoundEvents, uMaxSoundEvents);
    Asura_Primitive_Render::DrawTextScreenAbs(xTopLeft, GetColour1(1.0f), szBuffer);

    Asura_Sound_Event_System::Debug_RenderEventDraw();
}

// match: 0x011736B0
void Asura_Audio_Debug::Render_Mixers()
{
    const float fWidth = 480.0f;
    const float fHeight = 480.0f;
    Asura_Vector_2 xTopLeft(static_cast<float>(Asura_Viewport::GetWidth()) - (fWidth + s_fRender_MarginX),
                            static_cast<float>(Asura_Viewport::GetHeight()) - (fHeight + s_fRender_MarginY));
    Asura_Vector_2 xBottomRight(static_cast<float>(Asura_Viewport::GetWidth()) - s_fRender_MarginX,
                                static_cast<float>(Asura_Viewport::GetHeight()) - s_fRender_MarginY);

    Render_Panel(xTopLeft, xBottomRight, "Mixers");

    xTopLeft.x += Asura_Primitive_Render::GetDebugFontWidth();
    xTopLeft.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_Sound_Mixer_System::Debug_RenderInfo(xTopLeft, xBottomRight);
}

// match: 0x01173870
void Asura_Audio_Debug::Render_Monitor()
{
}

// match: 0x011738A0
void Asura_Audio_Debug::Render_Dynamic_Music()
{
    const float fWidth = 340.0f;
    const float fHeight = 520.0f;
    Asura_Vector_2 xTopLeft(static_cast<float>(Asura_Viewport::GetWidth()) - (fWidth + s_fRender_MarginX),
                            static_cast<float>(Asura_Viewport::GetHeight()) - (fHeight + s_fRender_MarginY));
    Asura_Vector_2 xBottomRight(static_cast<float>(Asura_Viewport::GetWidth()) - s_fRender_MarginX,
                                static_cast<float>(Asura_Viewport::GetHeight()) - s_fRender_MarginY);

    Render_Panel(xTopLeft, xBottomRight, "Dynamic Music");

    xTopLeft.x += Asura_Primitive_Render::GetDebugFontWidth();
    xTopLeft.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_Dynamic_Music_System::Debug_RenderInfo(xTopLeft, xBottomRight);
}

// match: 0x01173A60
void Asura_Audio_Debug::Render_Streaming_Bgd()
{
    const float fWidth = 340.0f;
    const float fHeight = 380.0f;
    Asura_Vector_2 xTopLeft(static_cast<float>(Asura_Viewport::GetWidth()) - (fWidth + s_fRender_MarginX),
                            static_cast<float>(Asura_Viewport::GetHeight()) - (fHeight + s_fRender_MarginY));
    Asura_Vector_2 xBottomRight(static_cast<float>(Asura_Viewport::GetWidth()) - s_fRender_MarginX,
                                static_cast<float>(Asura_Viewport::GetHeight()) - s_fRender_MarginY);

    Render_Panel(xTopLeft, xBottomRight, "Background Sounds");

    xTopLeft.x += Asura_Primitive_Render::GetDebugFontWidth();
    xTopLeft.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_StreamingBackgroundSound_System::Debug_RenderInfo(xTopLeft, xBottomRight);
}

// match: 0x01173C20
void Asura_Audio_Debug::Render_Panel(Asura_Vector_2 &xTopLeft, Asura_Vector_2 &xBottomRight, const char *const szTitle)
{
    const float fTextMargin = 5.0f;

    xTopLeft.x = Asura_DebugText::GetNearestBlockPosX(xTopLeft.x) - fTextMargin;
    xTopLeft.y = Asura_DebugText::GetNearestBlockPosY(xTopLeft.y) - fTextMargin;
    xBottomRight.x = Asura_DebugText::GetNearestBlockPosX(xBottomRight.x) + fTextMargin;
    xBottomRight.y = Asura_DebugText::GetNearestBlockPosY(xBottomRight.y) + fTextMargin;

    Asura_Primitive_Render::SetRenderParams(0.0f, s_xPrimRenderCategory, true);

    const unsigned int uOpacity = static_cast<unsigned int>(s_fOpacity * 255.0f) << 24;
    const unsigned int uCol_Panel = uOpacity | 0x32353D;
    const unsigned int uCol_Border = uOpacity | 0x141310;
    const unsigned int uCol_Header = uOpacity | 0x505563;
    const unsigned int uCol_Text = uOpacity | 0x9FAAC7;

    const float fLeft = xTopLeft.x;
    const float fTop = xTopLeft.y;
    const float fRight = xBottomRight.x;
    const float fBottom = xBottomRight.y;

    const float fHeaderHeight = Asura_Primitive_Render::GetDebugFontHeight() + (fTextMargin * 2.0f);

    Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(fLeft, fTop), Asura_Vector_2(fRight, fBottom), uCol_Panel);
    Asura_Primitive_Render::DrawRectangleScreen(Asura_Vector_2(fLeft, fTop), Asura_Vector_2(fRight, fTop + fHeaderHeight), uCol_Header);
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fLeft, fTop + fHeaderHeight), Asura_Vector_2(fRight, fTop + fHeaderHeight), uCol_Border);
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fLeft, fTop), Asura_Vector_2(fRight, fTop), uCol_Border);
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fLeft, fBottom), Asura_Vector_2(fRight, fBottom), uCol_Border);
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fLeft, fTop), Asura_Vector_2(fLeft, fBottom), uCol_Border);
    Asura_Primitive_Render::DrawLineScreen(Asura_Vector_2(fRight, fTop), Asura_Vector_2(fRight, fBottom), uCol_Border);

    const float fTitlePrintX = fLeft + fTextMargin;
    const float fTitlePrintY = fTop + fTextMargin;
    Asura_Primitive_Render::DrawTextScreenAbs(Asura_Vector_2(fTitlePrintX, fTitlePrintY), uCol_Text, "Audio Debug - %s", szTitle);

    xTopLeft.x = Asura_DebugText::GetNearestBlockPosX(xTopLeft.x);
    xTopLeft.y = Asura_DebugText::GetNearestBlockPosY((xTopLeft.y + fHeaderHeight) + (Asura_Primitive_Render::GetDebugFontHeight() / 2.0f));
    xBottomRight.x = Asura_DebugText::GetNearestBlockPosX(xBottomRight.x);
    xBottomRight.y = Asura_DebugText::GetNearestBlockPosY(xBottomRight.y);
}

// match: 0x011742E0
void Asura_Audio_Debug::Render_ActiveStreams()
{
    char szBuffer[128];
    unsigned int uChannels = 0;
    unsigned int uActiveVoices = 0;
    unsigned int uActiveStreams = 0;
    unsigned int uMaxVoices = 0;
    const float fWidth = (Asura_Primitive_Render::GetDebugFontWidth() * 32.0f) + 10.0f;
    const float fHeight = 240.0f;

    Asura_Vector_2 xTopLeft(static_cast<float>(Asura_Viewport::GetWidth()) - (fWidth + s_fRender_MarginX),
                            static_cast<float>(Asura_Viewport::GetHeight()) - (fHeight + s_fRender_MarginY));
    Asura_Vector_2 xBottomRight(static_cast<float>(Asura_Viewport::GetWidth()) - s_fRender_MarginX,
                                static_cast<float>(Asura_Viewport::GetHeight()) - s_fRender_MarginY);

    Render_Panel(xTopLeft, xBottomRight, "Streams");

    xTopLeft.x += Asura_Primitive_Render::GetDebugFontWidth();
    xTopLeft.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_Vector_2 xPos(xTopLeft);
    Asura_Audio_System::Debug_GetSummary(uChannels, uActiveVoices, uActiveStreams, uMaxVoices, szBuffer, sizeof(szBuffer));

    for (unsigned int u = 0; u < uMaxVoices; ++u) {
        if (Asura_Audio_System::GetDebugStreamFileNameByIndex(u, szBuffer, sizeof(szBuffer))) {
            Asura_StringUtil::StripPath(szBuffer);
            Asura_StringUtil::StripExtension(szBuffer);
            char szPrint[32];
            Asura_PrintfToBfr(szPrint, "%s", sizeof(szPrint), true, szBuffer);
            Asura_Primitive_Render::DrawTextScreenAbs(xPos, GetColour1(1.0f), "%s", szBuffer);
            xPos.y += Asura_Primitive_Render::GetDebugFontHeight();
        }
    }
}

// match: 0x01174770
void Asura_Audio_Debug::Render_Occlusion()
{
    const float fWidth = 340.0f;
    const float fHeight = 200.0f;
    Asura_Vector_2 xTopLeft(static_cast<float>(Asura_Viewport::GetWidth()) - (fWidth + s_fRender_MarginX),
                            static_cast<float>(Asura_Viewport::GetHeight()) - (fHeight + s_fRender_MarginY));
    Asura_Vector_2 xBottomRight(static_cast<float>(Asura_Viewport::GetWidth()) - s_fRender_MarginX,
                                static_cast<float>(Asura_Viewport::GetHeight()) - s_fRender_MarginY);

    Render_Panel(xTopLeft, xBottomRight, "Occlusion");

    xTopLeft.x += Asura_Primitive_Render::GetDebugFontWidth();
    xTopLeft.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_Audio_System::Debug_Occlusion(xTopLeft, xBottomRight);
}

// match: 0x01174920
void Asura_Audio_Debug::Render_Dialogue()
{
    const float fWidth = 340.0f;
    Asura_Vector_2 xTopLeft(static_cast<float>(Asura_Viewport::GetWidth()) - (fWidth + s_fRender_MarginX), s_fRender_MarginY);
    Asura_Vector_2 xBottomRight(static_cast<float>(Asura_Viewport::GetWidth()) - s_fRender_MarginX,
                                static_cast<float>(Asura_Viewport::GetHeight()) - s_fRender_MarginY);

    Render_Panel(xTopLeft, xBottomRight, "Dialogue");

    xTopLeft.x += Asura_Primitive_Render::GetDebugFontWidth();
    xTopLeft.y += Asura_Primitive_Render::GetDebugFontHeight();

    Asura_Dialogue_System::Debug_RenderInfo(xTopLeft, xBottomRight);
}
