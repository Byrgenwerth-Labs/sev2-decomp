#include "ChunkSystem/Asura_Chunk_FMVSubtitles.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Cutscene/Asura_FMVSubtitles.h"














// match: 0x00C285D0
Asura_Chunk_FMVSubtitles::Asura_Chunk_FMVSubtitles()
{
}

// match: 0x00C28670
Asura_Chunk_FMVSubtitles::~Asura_Chunk_FMVSubtitles()
{
}

// match: 0x00C286B0
bool Asura_Chunk_FMVSubtitles::Process(int iFileHandle) const
{
    Asura_Chunk_File_Stream xStream(iFileHandle);
    return Process(xStream);
}
// match: 0x00C28790
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Asura_Chunk_FMVSubtitles::Process(Asura_Chunk_Stream &xStream) const
{
    ASURA_ASSERT(Version <= iCURRENT_VERSION, "Unknown chunk version for subtitles");

    Asura_FMVSubtitles::Clear();
    if (Version < 1) {


        ASURA_ASSERT(false, "FMV subtitle chunks are too old, re-export");
    }

    int iVersionCheck;
    unsigned int uNumFMV = 0;
    unsigned int uNumLines = 0;
    xStream >> uNumFMV;

    for (unsigned int uFMV = 0; uFMV < uNumFMV; ++uFMV) {
        xStream >> iVersionCheck;




        ASURA_ASSERT(iVersionCheck <= Asura_FMVSubtitle_FMV::iCURRENT_VERSION, "Unknown subtitle FMV version");

        unsigned int uFMVHash;
        xStream >> uFMVHash;
        xStream >> uNumLines;


        Asura_FMVSubtitle_FMV *pxFMV = new Asura_FMVSubtitle_FMV(uFMVHash, uNumLines);

        for (unsigned int uLine = 0; uLine < uNumLines; ++uLine) {
            xStream >> iVersionCheck;

            ASURA_ASSERT(iVersionCheck <= Asura_FMVSubtitle_Line::iCURRENT_VERSION, "Unknown subtitle line version");

            Asura_FMVSubtitle_Line *pxLine = new Asura_FMVSubtitle_Line;
            xStream >> pxLine->m_uTextID;
            xStream >> pxLine->m_fStartTime;
            xStream >> pxLine->m_fEndTime;

            pxFMV->m_xLines.PushBack(pxLine);
        }

        Asura_FMVSubtitles::s_xSubtitleStorage.Insert(uFMVHash, pxFMV);
    }

    return true;
}
