#pragma once

#include "FMV/Asura_VideoToTexture.h"

// addr: 0x01A30E88
extern const char *szPRIMITIVE_RENDER_CATEGORY_FMV;














class Asura_VideoToTexture_System {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void Update();
    static void Render();
    static void Render_Subtitles();
    // match: 0x013B8010
    static void AddVideo(Asura_VideoToTexture *pxVideo) { s_xVideoStorage.Push_Back(pxVideo); }
    static bool RemoveVideo(Asura_VideoToTexture *pxVideo);
    // match: 0x013B8A60
    static Asura_LinkList<Asura_VideoToTexture *> &GetVideoStorage() { return s_xVideoStorage; }

private:
    static void Platform_Initialise();
    static void Platform_Reset();
    static void Platform_Shutdown();
    static void Platform_Update();

    static Asura_LinkList<Asura_VideoToTexture *> s_xVideoStorage;
};
