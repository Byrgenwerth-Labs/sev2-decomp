#pragma once

class Asura_Chunk_Stream;

// guess: Asura_GUIMenu_Audio_Type: read by 15 modules; narrowest common header (15 readers)
// pdbx: 0x1DA5E, 4 bytes
enum Asura_GUIMenu_Audio_Type {
    ASURA_GUIMENU_AUDIO_TYPE_ON_NAVIGATE = 0,
    ASURA_GUIMENU_AUDIO_TYPE_ON_ACCEPT = 1,
    ASURA_GUIMENU_AUDIO_TYPE_ON_CANCEL = 2,
    ASURA_GUIMENU_AUDIO_TYPE_ON_VALUE_CHANGE = 3,
    ASURA_GUIMENU_AUDIO_TYPE_FAILURE = 4,
    ASURA_GUIMENU_AUDIO_TYPE_ON_CURSOR_NAVIGATE = 5,
    ASURA_GUIMENU_AUDIO_TYPE_END_OF_LIST = 6,
};

// guess: Asura_GUIMenu_Audio: out-of-line functions in Asura_GUIMenu_Audio.cpp (8)
// pdbx: 0x1DAFA, 1 bytes
class Asura_GUIMenu_Audio {
public:
    static void Initialise();
    static void Reset();
    static void Shutdown();
    static void SetAudioType(Asura_GUIMenu_Audio_Type eType, unsigned int uSoundEventHash);
    static unsigned int GetAudioHash(Asura_GUIMenu_Audio_Type eType);
    static void Play(Asura_GUIMenu_Audio_Type eType);
    static void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
protected:
    static void ClearLocalVariables();
private:
    static unsigned int s_uSoundEventHash[6];
    static bool s_bDataChanged;
};
