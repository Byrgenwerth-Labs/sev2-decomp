#include "ChunkSystem/Asura_Chunk_GUIMenu.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "GUIMenu/Asura_GUIMenu_Menu_Page.h"
#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "GUIMenu/Asura_GUIMenu_Animator.h"
#include "GUIMenu/Asura_GUIMenu_System.h"


















































// match: 0x00C2DF50
bool Asura_Chunk_GUIMenu::Process(Asura_Chunk_Stream &xStream) const
{
    bool bRet = false;

    if (Version > 0) {

        ASURA_ASSERTF(false, "Unknown chunk version %d for Asura_Chunk_GUIMenu", Version);
        return false;
    }

    bRet = ReadChunkData(xStream);

    return bRet;
}


// match: 0x00C2E050
bool Asura_Chunk_GUIMenu::ReadChunkData(Asura_Chunk_Stream &xStream) const
{
    unsigned int uType = 0;
    unsigned int uChunkVersion;
    bool bSuccess = false;

    xStream >> uChunkVersion;
    xStream >> uType;

    switch (uType) {

    case 1:
        {
            Asura_GUIMenu_Menu_Page *pxMenuPage = new Asura_GUIMenu_Menu_Page();
            pxMenuPage->ReadFromChunkStream(xStream, NULL, uChunkVersion);
            bSuccess = true;
        }
        break;

    default:
        ASURA_ASSERT(0, "Asura_Chunk_GUIMenu::ReadChunkData - This isn't a menu_page chunk.");
        break;
    }

    return bSuccess;
}



























// match: 0x00C2E230
bool Asura_Chunk_GUIMenu_Audio::Process(Asura_Chunk_Stream &xStream) const
{
    bool bRet = false;

    if (Version > 0) {

        ASURA_ASSERTF(false, "Unknown chunk version %d for Asura_Chunk_GUIMenu", Version);
        return false;
    }

    Asura_GUIMenu_Audio::ReadFromChunkStream(xStream);

    return bRet;
}































































// match: 0x00C2E320
bool Asura_Chunk_GUIMenu_AnimatorSequences::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > 1) {


        ASURA_ASSERTF(false, "Unknown chunk version %d for Asura_Chunk_GUIMenu_AnimatorSequences", Version);
        return false;
    }

    unsigned int uNumSequences;
    xStream >> uNumSequences;

    char acName[256];

    for (unsigned int u = 0; u < uNumSequences; ++u) {

        xStream.ReadString(acName, sizeof(acName));

        if (Asura_GUIMenu_Animator_Storage::FindSequence(Asura_GetHashID(acName))) {

            if (!Asura_GUIMenu_Animator_Sequence::SkipChunkData(xStream)) {

                return false;
            }
        } else {


            Asura_GUIMenu_Animator_Sequence *pxNewSeq = new Asura_GUIMenu_Animator_Sequence(acName);
            if (!pxNewSeq->ReadFromChunkStream(xStream)) {

                return false;
            }
        }
    }

    if (Version >= 1) {

        Asura_GUIMenu_Animator_Folder::SkipChunkData(xStream);
    }

    return true;
}

















































// match: 0x00C2E5D0
bool Asura_Chunk_GUIMenu_TextPage::Process(Asura_Chunk_Stream &xStream) const
{
    if (Version > 0) {



        ASURA_ASSERTF(false, "Unknown chunk version %d for GUImenu text page chunk", Version);
        return false;
    }

    char szName[200];
    xStream.ReadString(szName, sizeof(szName));

    unsigned int uPageID;
    xStream >> uPageID;

    Asura_GUIMenu_System::LoadMenuText(szName, uPageID, -1, false);

    return true;
}
