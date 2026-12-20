#include "Cutscene/Asura_FMVSubtitles.h"
#include "Core/Asura_Maths.h"

// data: 0x01A3AD94
static float dbg_fPlacenameMaxY = 0.8f;
// data: 0x01A3AD98
static float dbg_fPlacenameMaxY_Widescreen = 0.925f;
// data: 0x01A3AD9C
static float dbg_fSubtitleMinY = 0.85f;
// data: 0x01A3ADA0
static float dbg_fSubtitleFontScale = 0.5f;



















// match: 0x017D83A0
int Asura_FMVSubtitles::PlatformProject_GetFontHandleForSubtitles()
{
    return -1;
}

// match: 0x017D83E0
float Asura_FMVSubtitles::PlatformProject_GetFontScale()
{
    return dbg_fSubtitleFontScale;
}

// match: 0x017D8420
void Asura_FMVSubtitles::PlatformProject_GetBoundingRect(const wchar_t *&wszTitle, Asura_Bounding_Rectangle &xRect, unsigned int &uAlignFlags)
{
    xRect.MinX = 0.075f;
    xRect.MaxX = 0.925f;
    xRect.MinY = dbg_fSubtitleMinY;
    xRect.MaxY = 1.0f;
}
