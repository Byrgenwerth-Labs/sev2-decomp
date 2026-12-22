#include "Core/Profile/Sniper2_PlayerProfile_Sound.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Sound/Asura_Sound_Mixer.h"

// data: 0x019DB160
const float Sniper2_SoundSettings::s_afDEFAULT_VOLUME[MAX_MIXERS] = {
    1.0f,
    1.0f,
    1.0f,
    1.0f
};

// data: 0x019DB170
const unsigned int s_aID_Mixers[MAX_MIXERS] = {
    0xDD311953,
    0xCC48DB33,
    0xD2E24374,
    0x06B2E132
};










// match: 0x0150CE80
// Sniper2_SoundSettings::AddConsoleCommands
void Sniper2_SoundSettings::AddConsoleCommands()
{
}

// match: 0x0150CEC0
// Sniper2_SoundSettings::Sniper2_SoundSettings
Sniper2_SoundSettings::Sniper2_SoundSettings()
{
}

// match: 0x0150CF00
// Sniper2_SoundSettings::SetLocalToDefaults
void Sniper2_SoundSettings::SetLocalToDefaults()
{
    for (unsigned char u = 0; u < MAX_MIXERS; ++u) {
        m_afVolume[u] = s_afDEFAULT_VOLUME[u];
    }
}

// match: 0x0150CF70
// Sniper2_SoundSettings::ReadFromChunkStream
void Sniper2_SoundSettings::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    switch (uVersion) {

    case 2:
        {
            unsigned char u8MixerCount;
            xStream >> u8MixerCount;

            for (unsigned char u = 0; u < u8MixerCount; ++u) {

                xStream >> m_afVolume[u];
            }
            break;
        }
    case 1:
        {
            unsigned char u8MixerCount;
            xStream >> u8MixerCount;

            unsigned char ucUnused;
            for (unsigned char u = 0; u < u8MixerCount; ++u) {

                xStream >> ucUnused;
                m_afVolume[u] = 1.0f;
            }
            break;
        }

    default:
        {
            ASURA_ASSERT((uVersion <= CURRENT_CHUNK_VERSION) && (uVersion > INVALID_CHUNK_VERSION), "Unhandled Game Sound Options Cloud Version.");
        }
        break;
    }
}

// match: 0x0150D1A0
// Sniper2_SoundSettings::WriteToChunkStream
void Sniper2_SoundSettings::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << static_cast<unsigned int>(CURRENT_CHUNK_VERSION);
    xStream << static_cast<unsigned char>(MAX_MIXERS);
    for (unsigned char u = 0; u < MAX_MIXERS; ++u) {
        xStream << m_afVolume[u];
    }
}

// match: 0x0150D240
// Sniper2_SoundSettings::operator=
Sniper2_SoundSettings &Sniper2_SoundSettings::operator=(const Sniper2_SoundSettings &xOther)
{
    for (unsigned char u = 0; u < MAX_MIXERS; ++u) {
        m_afVolume[u] = xOther.GetVolume(static_cast<SNIPER2_MIXER>(u));
    }
    return *this;
}

// match: 0x0150D320
// Sniper2_SoundSettings::SetMixerVolume
void Sniper2_SoundSettings::SetMixerVolume(SNIPER2_MIXER eMixerID, float fVolume)
{
    Asura_Sound_Mixer_Channel *pxChannel = Asura_Sound_Mixer_System::FindChannel(s_aID_Mixers[eMixerID]);
    if (pxChannel) {
        pxChannel->SetVolume(fVolume);
    }
}

// match: 0x0150D3A0
// Sniper2_SoundSettings::UpdateMixer
void Sniper2_SoundSettings::UpdateMixer(SNIPER2_MIXER eMixerID)
{
    if (eMixerID == ALL_MIXERS) {
        for (int i = 0; i < MAX_MIXERS; ++i) {
            SetMixerVolume(static_cast<SNIPER2_MIXER>(i), m_afVolume[i]);
        }
    }
    else {
        SetMixerVolume(eMixerID, m_afVolume[eMixerID]);
    }
}

// match: 0x0150D450
// Sniper2_SoundSettings::ApplySettings
void Sniper2_SoundSettings::ApplySettings()
{
    UpdateMixer(ALL_MIXERS);
}
