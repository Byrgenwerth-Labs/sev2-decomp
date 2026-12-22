#include "Cutscene/Asura_FMVSubtitles.h"

#include "Collections/Asura_Collection_HashTable.h"
#include "Core/Asura_Maths.h"
#include "Rendering/Asura_Font_System.h"
#include "Core/Asura_HashedLocalisedText.h"
#include "Rendering/Asura_Render.h"
#include "Cutscene/Asura_Cutscene.h"



// data: 0x01A2D234
static bool dbg_bEnableSubtitles = true;

// data: 0x01B9AAEC
Asura_Collection_HashTable<unsigned int, Asura_FMVSubtitle_FMV *, Asura_Default_Hash<unsigned int> > Asura_FMVSubtitles::s_xSubtitleStorage(256, NULL);

// match: 0x00D4E810
void Asura_FMVSubtitles::Initialise()
{
}

// match: 0x00D4E840
void Asura_FMVSubtitles::Shutdown()
{
    Asura_FMVSubtitles::Clear();
}

// match: 0x00D4E890
const wchar_t *Asura_FMVSubtitles::GetSubtitleByTime(unsigned int uFMVHash, float fTime, float &fAlpha)

















{


    Asura_FMVSubtitle_FMV *pxSubtitleFMV = NULL;
    {
        Asura_FMVSubtitle_FMV **ppxSubtitleEntry = s_xSubtitleStorage.Find(uFMVHash);
        if (ppxSubtitleEntry != NULL) {

            pxSubtitleFMV = *ppxSubtitleEntry;
        }

        if (pxSubtitleFMV == NULL) {


            return NULL;
        }
    }



    Asura_FMVSubtitle_Line *pxSubtitleLine = NULL;
    {
        Asura_Iterator_RandomAccess<Asura_Collection_Vector<Asura_FMVSubtitle_Line *> > xIter = pxSubtitleFMV->m_xLines.BeginIteration();

        while (!xIter.IsDone()) {

            Asura_FMVSubtitle_Line *pxFindLine = xIter.GetData();

            if (fTime > pxFindLine->m_fStartTime && fTime < pxFindLine->m_fEndTime) {

                pxSubtitleLine = pxFindLine;
                break;
            }
            xIter.Next();
        }

        if (pxSubtitleLine == NULL) {

            return NULL;
        }
    }

    const float fFade = Asura_Maths::Min(fTime - pxSubtitleLine->m_fStartTime, pxSubtitleLine->m_fEndTime - fTime);
    fAlpha = Asura_Maths::Min(1.0f, fFade / fASURA_DEFAULT_SUBTITLE_FADE_TIME);

    return Asura_HashedLocalisedText::GetString(0x25C2AF8A, pxSubtitleLine->m_uTextID);
}

// match: 0x00D4EA90
void Asura_FMVSubtitles::RenderSubtitleByTime(unsigned int uFMVHash, float fTime)
{
    float fAlpha = 1.0f;

    const wchar_t *wszText = GetSubtitleByTime(uFMVHash, fTime, fAlpha);

    if (wszText != NULL) {

        RenderSubtitle(wszText, fAlpha);
    }
}

// match: 0x00D4EB60
void Asura_FMVSubtitles::RenderSubtitle(const wchar_t *wszText, float fAlpha)
{
    if (!dbg_bEnableSubtitles) {

        return;
    }

    const bool bIsAlwaysDisplayedText = (*wszText == L'}');
    if (bIsAlwaysDisplayedText) {




        wszText++;

    } else if (!Project_ShouldDisplaySubtitles(wszText)) {

        return;
    }

    unsigned int uAlignFlags = 4;
    Asura_Bounding_Rectangle xRect;
    PlatformProject_GetBoundingRect(wszText, xRect, uAlignFlags);

    Asura_Font_System::SetFont(PlatformProject_GetFontHandleForSubtitles());





    unsigned int uFormatFlags = uAlignFlags | 0x2181;

    unsigned int uColour = Project_GetTextARGB();


    {
        float fFullAlpha = static_cast<float>(Project_GetTextARGB() >> 24);

        uColour &= 0x00FFFFFF;
        uColour |= (Asura_Maths::FloatToInt(fFullAlpha * fAlpha) << 24);
    }

    Asura_Font_System::PrintLongString(wszText, &xRect, 0.0f, 0.0f, 0.8f, PlatformProject_GetFontScale(), uColour, uFormatFlags, 0, NULL);

    Asura_Render::FlushDisplay();
}

// match: 0x00D4EDE0
void Asura_FMVSubtitles::Clear()
{
    Asura_Iterator_HashTable<Asura_Collection_HashTable<unsigned int, Asura_FMVSubtitle_FMV *, Asura_Default_Hash<unsigned int> >, Asura_FMVSubtitle_FMV *, Asura_CollectionNode_HashTable<unsigned int, Asura_FMVSubtitle_FMV *> > xIter = s_xSubtitleStorage.BeginIteration();
    while (!xIter.IsDone()) {
        Asura_FMVSubtitle_FMV *pxFMV = xIter.GetData();
        delete pxFMV;
        xIter.Next();
    }
    s_xSubtitleStorage.Clear();
}
