#include "Entity/StaticMessages/Lights/Asura_Message_DynamicLight_Fade.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






































// match: 0x00F54BA0
// Asura_Message_DynamicLight_Fade::Initialise
void Asura_Message_DynamicLight_Fade::Initialise(Asura_StaticMessage *pxMessage)
{
    m_fTargetR = 0.0f;
    m_fTargetG = 0.0f;
    m_fTargetB = 0.0f;
    m_fTargetRange = 0.0f;
    m_fTargetIntensity = 0.0f;
    m_fDuration = 0.0f;
    m_uFlags = 0u;
}


// match: 0x00F54C60
// Asura_Message_DynamicLight_Fade::ReadFromChunkStream
void Asura_Message_DynamicLight_Fade::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        xStream >> m_fTargetR;
        xStream >> m_fTargetG;
        xStream >> m_fTargetB;
        xStream >> m_fTargetRange;
        xStream >> m_fTargetIntensity;
        xStream >> m_fDuration;
        xStream >> m_uFlags;
    }
}
