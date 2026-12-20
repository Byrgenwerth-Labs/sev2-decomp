#pragma once

enum ASURA_AUDIO_DEBUG_MODE {
    ASURA_AUDIO_DEBUG_MODE_OVERVIEW = 0,
    ASURA_AUDIO_DEBUG_MODE_EVENT_LIST = 1,
    ASURA_AUDIO_DEBUG_MODE_EVENT_DRAW = 2,
    ASURA_AUDIO_DEBUG_MODE_MIXERS = 3,
    ASURA_AUDIO_DEBUG_MODE_MONITOR = 4,
    ASURA_AUDIO_DEBUG_MODE_DYNAMIC_MUSIC = 5,
    ASURA_AUDIO_DEBUG_MODE_STREAMING_BGD = 6,
    ASURA_AUDIO_DEBUG_MODE_STREAMS = 7,
    ASURA_AUDIO_DEBUG_MODE_OCCLUSION = 8,
    ASURA_AUDIO_DEBUG_MODE_DIALOGUE = 9,
    ASURA_AUDIO_DEBUG_NUM_MODES = 10
};

class Asura_Audio_Debug {
public:
    static void Initialise();
    static void Shutdown();
    static void Render();
    static void SetMode(const ASURA_AUDIO_DEBUG_MODE eMode);
    static ASURA_AUDIO_DEBUG_MODE GetMode();
    static unsigned int GetColour1(const float fOpacityFraction);
    static unsigned int GetColour2(const float fOpacityFraction);
    static bool IsEnabled();

private:
    static void Render_Overview();
    static void Render_EventList();
    static void Render_EventDraw();
    static void Render_Mixers();
    static void Render_Monitor();
    static void Render_Dynamic_Music();
    static void Render_Streaming_Bgd();
    static void Render_ActiveStreams();
    static void Render_Occlusion();
    static void Render_Dialogue();
    static void Render_Panel(Asura_Vector_2 &xTopLeft, Asura_Vector_2 &xBottomRight, const char *const szTitle);

    static bool ConsoleCmd_Mode_Overview(bool bHelp);
    static bool ConsoleCmd_Mode_EventList(bool bHelp);
    static bool ConsoleCmd_Mode_EventDraw(bool bHelp);
    static bool ConsoleCmd_Mode_DynamicMusic(bool bHelp);
    static bool ConsoleCmd_Mode_Mixers(bool bHelp);
    static bool ConsoleCmd_Mode_StreamingBgd(bool bHelp);
    static bool ConsoleCmd_Mode_Occlusion(bool bHelp);
    static bool ConsoleCmd_Mode_Dialogue(bool bHelp);

    static bool s_bEnabled;
    static bool s_bEnabled_Requested;
    static ASURA_AUDIO_DEBUG_MODE s_eCurrentMode;
    static float s_fOpacity;
    static unsigned int s_xPrimRenderCategory;
    static float s_fRender_MarginY;
    static float s_fRender_MarginX;
};















// match: 0x01171AC0
inline bool Asura_Audio_Debug::ConsoleCmd_Mode_Overview(bool bHelp) { if (!bHelp) { SetMode(ASURA_AUDIO_DEBUG_MODE_OVERVIEW); s_bEnabled_Requested = true; } return true; }
// match: 0x01171B20
inline bool Asura_Audio_Debug::ConsoleCmd_Mode_EventList(bool bHelp) { if (!bHelp) { SetMode(ASURA_AUDIO_DEBUG_MODE_EVENT_LIST); s_bEnabled_Requested = true; } return true; }
// match: 0x01171B80
inline bool Asura_Audio_Debug::ConsoleCmd_Mode_EventDraw(bool bHelp) { if (!bHelp) { SetMode(ASURA_AUDIO_DEBUG_MODE_EVENT_DRAW); s_bEnabled_Requested = true; } return true; }
// match: 0x01171BE0
inline bool Asura_Audio_Debug::ConsoleCmd_Mode_DynamicMusic(bool bHelp) { if (!bHelp) { SetMode(ASURA_AUDIO_DEBUG_MODE_DYNAMIC_MUSIC); s_bEnabled_Requested = true; } return true; }
// match: 0x01171C40
inline bool Asura_Audio_Debug::ConsoleCmd_Mode_Mixers(bool bHelp) { if (!bHelp) { SetMode(ASURA_AUDIO_DEBUG_MODE_MIXERS); s_bEnabled_Requested = true; } return true; }
// match: 0x01171CA0
inline bool Asura_Audio_Debug::ConsoleCmd_Mode_StreamingBgd(bool bHelp) { if (!bHelp) { SetMode(ASURA_AUDIO_DEBUG_MODE_STREAMING_BGD); s_bEnabled_Requested = true; } return true; }
// match: 0x01171D00
inline bool Asura_Audio_Debug::ConsoleCmd_Mode_Occlusion(bool bHelp) { if (!bHelp) { SetMode(ASURA_AUDIO_DEBUG_MODE_OCCLUSION); s_bEnabled_Requested = true; } return true; }
// match: 0x01171D60
inline bool Asura_Audio_Debug::ConsoleCmd_Mode_Dialogue(bool bHelp) { if (!bHelp) { SetMode(ASURA_AUDIO_DEBUG_MODE_DIALOGUE); s_bEnabled_Requested = true; } return true; }
