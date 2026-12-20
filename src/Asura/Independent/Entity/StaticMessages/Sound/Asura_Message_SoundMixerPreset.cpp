#include "Entity/StaticMessages/Sound/Asura_Message_SoundMixerPreset.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






































// match: 0x00F55F20
// Asura_Message_SoundMixerPreset::Initialise
void Asura_Message_SoundMixerPreset::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uHashID = 0u;
    m_fFadeTime = -1.0f;
}


// match: 0x00F55F80
// Asura_Message_SoundMixerPreset::ReadFromChunkStream
void Asura_Message_SoundMixerPreset::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_uHashID;
        xStream >> m_fFadeTime;
    }
}
