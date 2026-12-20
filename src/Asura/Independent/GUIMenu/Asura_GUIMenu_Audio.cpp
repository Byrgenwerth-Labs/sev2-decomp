#include "GUIMenu/Asura_GUIMenu_Audio.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Sound/Asura_Sound_Event_Storage.h"
#include "Sound/Asura_Sound_Event_System.h"

// data: 0x01BAA9B4
bool Asura_GUIMenu_Audio::s_bDataChanged = false;
// data: 0x01BAA9B8
unsigned int Asura_GUIMenu_Audio::s_uSoundEventHash[ASURA_GUIMENU_AUDIO_TYPE_END_OF_LIST];























// match: 0x00F791C0
// Asura_GUIMenu_Audio::Initialise
void Asura_GUIMenu_Audio::Initialise()
{
    ClearLocalVariables();
}

// match: 0x00F79210
// Asura_GUIMenu_Audio::Reset
void Asura_GUIMenu_Audio::Reset()
{
}

// match: 0x00F79240
// Asura_GUIMenu_Audio::Shutdown
void Asura_GUIMenu_Audio::Shutdown()
{
}
// match: 0x00F79270
// Asura_GUIMenu_Audio::Play
void Asura_GUIMenu_Audio::Play(Asura_GUIMenu_Audio_Type eType)
{

    ASURA_ASSERT(eType < ASURA_GUIMENU_AUDIO_TYPE_END_OF_LIST, "Asura_GUIMenu_Audio::SetAudioType - Invalid GuiMenu Audio Type");

    if (eType < ASURA_GUIMENU_AUDIO_TYPE_END_OF_LIST) {
        const unsigned int uEventHash = s_uSoundEventHash[eType];
        if (uEventHash != 0) {
            const Asura_Sound_Event *pxEvent = Asura_Sound_Event_Storage::FindEvent(uEventHash);
            if (pxEvent == NULL) {




                ASURA_ASSERT(false, "Failed to find sound-event for GUIMenu audio.");
                return;
            }
            Asura_Sound_Event_System::PlayEvent(pxEvent, NULL, NULL, 1.0f, 999, 1.0f);
        }
    }
}




// match: 0x00F793E0
// Asura_GUIMenu_Audio::SetAudioType
void Asura_GUIMenu_Audio::SetAudioType(Asura_GUIMenu_Audio_Type eType, unsigned int uSoundEventHash)
{
    ASURA_ASSERT(eType < ASURA_GUIMENU_AUDIO_TYPE_END_OF_LIST, "Asura_GUIMenu_Audio::SetAudioType - Invalid GuiMenu Audio Type");

    if (eType < ASURA_GUIMENU_AUDIO_TYPE_END_OF_LIST) {
        s_uSoundEventHash[eType] = uSoundEventHash;
        s_bDataChanged = true;
    }
}



// match: 0x00F794A0
// Asura_GUIMenu_Audio::GetAudioHash
unsigned int Asura_GUIMenu_Audio::GetAudioHash(Asura_GUIMenu_Audio_Type eType)
{
    unsigned int uRetHash = 0;

    ASURA_ASSERT(eType < ASURA_GUIMENU_AUDIO_TYPE_END_OF_LIST, "Asura_GUIMenu_Audio::SetAudioType - Invalid GuiMenu Audio Type");

    if (eType < ASURA_GUIMENU_AUDIO_TYPE_END_OF_LIST) {
        uRetHash = s_uSoundEventHash[eType];
    }

    return uRetHash;
}


// match: 0x00F79560
// Asura_GUIMenu_Audio::ReadFromChunkStream
void Asura_GUIMenu_Audio::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int u;
    unsigned int uItemCount = 0;
    xStream >> uItemCount;



    ASURA_ASSERT(uItemCount <= ASURA_GUIMENU_AUDIO_TYPE_END_OF_LIST, "Asura_GUIMenu_Audio::ReadFromChunkStream - Too many sound types in GUIMenu audio file.");

    unsigned int uActualSpace = ASURA_GUIMENU_AUDIO_TYPE_END_OF_LIST;

    for (u = 0; u < uItemCount; ++u) {
        unsigned int uTemp;
        xStream >> uTemp;
        if (u < uActualSpace) {
            s_uSoundEventHash[u] = uTemp;
        }
    }
}



















































// match: 0x00F796C0
// Asura_GUIMenu_Audio::ClearLocalVariables
void Asura_GUIMenu_Audio::ClearLocalVariables()
{
    for (unsigned int u = 0; u < ASURA_GUIMENU_AUDIO_TYPE_END_OF_LIST; ++u) {
        s_uSoundEventHash[u] = 0;
    }
    s_bDataChanged = false;
}
