#include "Entity/StaticMessages/Triggers/Asura_Message_LogicTrigger_Input.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

































// match: 0x00F56DE0
// Asura_Message_Set_Input_State::Initialise
void Asura_Message_Set_Input_State::Initialise(Asura_StaticMessage *pxMessage)
{
}
// pdbx: overlap: the first line entry of Asura_Message_Set_Input_State::ReadFromChunkStream is line 43, but line 40 is the first free one
// match: 0x00F56E20
// Asura_Message_Set_Input_State::ReadFromChunkStream
void Asura_Message_Set_Input_State::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        xStream >> m_uInputHash;
    }
}
