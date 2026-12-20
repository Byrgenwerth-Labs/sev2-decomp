#include "Entity/StaticMessages/Sound/Asura_Message_Dialogue_Interrupt.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F55960
// Asura_Message_Dialogue_Interrupt::Initialise
void Asura_Message_Dialogue_Interrupt::Initialise(Asura_StaticMessage *pxMessage)
{
    m_bImmediate = false;
}


// match: 0x00F559A0
// Asura_Message_Dialogue_Interrupt::ReadFromChunkStream
void Asura_Message_Dialogue_Interrupt::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 1u) {
        xStream >> m_bImmediate;
        if (uVersion == 0u) {


            xStream.SkipPadding(3u);
        }

    } else {



        ASURA_ASSERTF(false, "Chunk Error! Unhandled version %d for reading", uVersion);
    }
}
