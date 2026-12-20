#pragma once

class Asura_Bounding_Rectangle;
class Asura_FMVSubtitle_FMV;

template<typename T> struct Asura_Default_Hash;
template<typename TKey, typename TVal, typename THash> class Asura_Collection_HashTable;

class Asura_FMVSubtitles {
public:
    static void Initialise();
    static void Shutdown();
    static void RenderSubtitleByTime(unsigned int uHash, float fTime);
    static void RenderSubtitle(const wchar_t *wszText, float fAlpha);
    static const wchar_t *GetSubtitleByTime(unsigned int uHash, float fTime, float &fDuration);

private:
    static void Clear();
    static void PlatformProject_GetBoundingRect(const wchar_t *&wszTitle, Asura_Bounding_Rectangle &xRect, unsigned int &uAlignFlags);
    static float PlatformProject_GetFontScale();
    static int PlatformProject_GetFontHandleForSubtitles();
    static unsigned int Project_GetTextARGB();
    static bool Project_ShouldDisplaySubtitles(const wchar_t *wszText);

    static Asura_Collection_HashTable<unsigned int, Asura_FMVSubtitle_FMV *, Asura_Default_Hash<unsigned int> > s_xSubtitleStorage;
};
