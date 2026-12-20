#pragma once

#include "Collections/Asura_Collection_Vector.h"
#include "Collections/Asura_Collection_HashTable.h"

class Asura_Bounding_Rectangle;

class Asura_FMVSubtitle_Line {
public:
    static const int iCURRENT_VERSION = 1;
    unsigned int m_uTextID;
    float m_fStartTime;
    float m_fEndTime;
};

class Asura_FMVSubtitle_FMV {
public:
    static const int iCURRENT_VERSION = 1;
    // match: 0x00C28BB0
    Asura_FMVSubtitle_FMV(const unsigned int uFMVHash, const unsigned int uNumLines)
    {
        m_uFMVName = uFMVHash;
        m_xLines.Reserve(uNumLines);
        for (unsigned int uElement = 0; uElement < m_xLines.GetSize(); ++uElement) {
            m_xLines[uElement] = NULL;
        }
    }
    // match: 0x00D4EF60
    ~Asura_FMVSubtitle_FMV()
    {
        for (unsigned int u = 0; u < m_xLines.GetSize(); ++u) {
            delete m_xLines[u];
        }
        m_xLines.Clear();
    }
    unsigned int m_uFMVName;
    Asura_Collection_Vector<Asura_FMVSubtitle_Line *> m_xLines;
};

class Asura_FMVSubtitles {
    friend class Asura_Chunk_FMVSubtitles;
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
