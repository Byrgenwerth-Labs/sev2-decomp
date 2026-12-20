#include "Entity/StaticMessages/Spawners/Asura_Message_SetMaxInPlay.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01965B7C
const int Asura_Message_SetMaxInPlay::iMAX_IN_PLAY_MIN = 1;
// data: 0x01965B80
const int Asura_Message_SetMaxInPlay::iMAX_IN_PLAY_MAX = 9999;

// match: 0x00F56040
void Asura_Message_SetMaxInPlay::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iMode = SET_VALUE;
    m_iMaxInPlay = 1;
}

// match: 0x00F56090
void Asura_Message_SetMaxInPlay::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion == 1)
    {
        xStream >> m_iMode;
        xStream >> m_iMaxInPlay;
    }
    else if (uVersion == 0)
    {
        xStream >> m_iMaxInPlay;
    }
}

// match: 0x00F56170
void Asura_Message_SetMaxInPlay::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << (int)CURRENT_VERSION;
    xStream << m_iMode;
    xStream << m_iMaxInPlay;
}
