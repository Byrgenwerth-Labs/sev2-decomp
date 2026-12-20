#pragma once

#include "Core/Asura_LocalisedText.h"
#include "FMV/Asura_VideoToTexture.h"

class Asura_Message;

class Asura_Message_Play_Fullscreen_FMV {
public:
    static const unsigned int uMAX_FMV_FILENAME = 64;
    /* 0x0000 */ char m_szFMVName[64];
    /* 0x0040 */ unsigned char m_ucRenderStyle;
    /* 0x0041 */ unsigned char m_ucSecondsBeforeSkipAllowed;
    /* 0x0042 */ bool m_bLoop;
};

class Asura_FMV {
public:
    static void Initialise();
    static void Shutdown();
    static bool Blocking_Play(const char *, Asura_LocalisedText_Language, float, Asura_VideoToTexture::RENDER_OPTION, bool);
    static bool Blocking_PlayFromBfr(void *, unsigned int, Asura_LocalisedText_Language, float, Asura_VideoToTexture::RENDER_OPTION, bool);
    static bool NonBlocking_BeginPlay(const char *, Asura_LocalisedText_Language, float, Asura_VideoToTexture::RENDER_OPTION, bool);
    static bool NonBlocking_BeginPlayFromBfr(void *, unsigned int, Asura_LocalisedText_Language, float, Asura_VideoToTexture::RENDER_OPTION, bool);
    static bool NonBlocking_Update(bool *);
    static void NonBlocking_Render();
    static bool NonBlocking_IsFinished();
    static void NonBlocking_ChangeTimeBeforeSkipAllowed(float);
    static void SetProjectUpdateCallback(bool (__cdecl *)());
    static void SetProjectPrePlayCallback(void (__cdecl *)(Asura_VideoToTexture *));
    static void SetProjectPostPlayCallback(void (__cdecl *)());
    static void HandleMessage(const Asura_Message *);
    static void SetAudioUpdateFlags(unsigned int);
    static void SetAudioUpdateFlagsToDefault();

private:
    static bool ConsoleCmd_PlayFullscreen(const wchar_t *, bool, bool);
    static bool PrePlay(const char *, void *, unsigned int, Asura_LocalisedText_Language, float, Asura_VideoToTexture::RENDER_OPTION, bool);
    static bool UpdateInput(bool);
    static void PostPlay(bool *);
    static bool Platform_Update();
    static void Platform_PrePlay();
    static void Platform_PostPlay();
    static bool Platform_CheckForFMVSkip();

    static bool (__cdecl *s_pfnUpdateCallback)();
    static void (__cdecl *s_pfnPrePlayCallback)(Asura_VideoToTexture *);
    static void (__cdecl *s_pfnPostPlayCallback)();
    static unsigned int s_uAudioUpdateFlags;
};
