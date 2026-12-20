#pragma once

class Asura_Chunk_Stream;

// guess: SNIPER2_MIXER: read by 158 modules; narrowest common header (158 readers)
// pdbx: 0x9958, 4 bytes
enum SNIPER2_MIXER {
    MUSIC_MIXER = 0,
    SFX_MIXER = 1,
    SPEECH_MIXER = 2,
    VOICE_MIXER = 3,
    MAX_MIXERS = 4,
    INVALID_MIXER = 4,
    ALL_MIXERS = 5,
};

// pdbx: 0x9C1D, 16 bytes
class Sniper2_SoundSettings {
    friend class Sniper2_FrontEnd_Options_Audio;
public:
    enum {
        INVALID_CHUNK_VERSION = 0,
        CURRENT_CHUNK_VERSION = 2,
    };
    Sniper2_SoundSettings();
    void AddConsoleCommands();
    // match: 0x01508D10
    bool operator!=(const Sniper2_SoundSettings &xOther) const { return Asura_Mem::Compare(this, &xOther, sizeof(Sniper2_SoundSettings)) != 0; }
    Sniper2_SoundSettings &operator=(const Sniper2_SoundSettings &xOther);
    void WriteToChunkStream(Asura_Chunk_Stream &xStream) const;
    void ReadFromChunkStream(Asura_Chunk_Stream &xStream);
    void SetMixerVolume(SNIPER2_MIXER eMixerID, float fVolume);
    void UpdateMixer(SNIPER2_MIXER eMixerID);
    // match: 0x0150D2D0
    // Sniper2_SoundSettings::GetVolume
    float GetVolume(SNIPER2_MIXER eMixerID) const { return m_afVolume[eMixerID]; }
    void SetLocalToDefaults();
    void ApplySettings();
    static const float s_afDEFAULT_VOLUME[4];
private:
    /* 0x0000 */ float m_afVolume[4];
};

extern const unsigned int s_aID_Mixers[MAX_MIXERS];
