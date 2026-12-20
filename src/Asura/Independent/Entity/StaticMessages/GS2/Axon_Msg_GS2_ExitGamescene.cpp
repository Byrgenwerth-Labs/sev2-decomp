#include "Entity/StaticMessages/GS2/Axon_Msg_GS2_ExitGamescene.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// match: 0x00F536E0
void Axon_Msg_GS2_ExitGamescene::Initialise(Asura_StaticMessage *pxMessage)
{
    m_bPreserveMomentum = false;
}

// match: 0x00F53720
void Axon_Msg_GS2_ExitGamescene::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion >= 1000)
    {
        xStream >> m_bPreserveMomentum;
    }

    if (uVersion == 1000)
    {
        xStream.Skip(3);
    }
}

// match: 0x00F53800
void Axon_Msg_GS2_ExitGamescene::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    xStream << m_bPreserveMomentum;
}
