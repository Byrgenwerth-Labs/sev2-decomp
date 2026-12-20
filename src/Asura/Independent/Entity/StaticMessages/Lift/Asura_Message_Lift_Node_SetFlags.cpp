#include "Entity/StaticMessages/Lift/Asura_Message_Lift_Node_SetFlags.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





























// match: 0x00F547C0
// Asura_Message_Lift_Node_SetFlags::Initialise
void Asura_Message_Lift_Node_SetFlags::Initialise(Asura_StaticMessage *pxMessage)
{
    Reset();
}
// pdbx: overlap: the first line entry of Asura_Message_Lift_Node_SetFlags::ReadFromChunkStream is line 40, but line 37 is the first free one
// match: 0x00F54860
// Asura_Message_Lift_Node_SetFlags::ReadFromChunkStream
void Asura_Message_Lift_Node_SetFlags::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
        xStream >> xBitfield;
    }
}

// pdbx: functions the PDB places in Asura_Message_Lift_Node_SetFlags.obj whose lines are in other files (or that have none):
//   0x00F54820  Asura_Message_Lift_Node_SetFlags::Reset  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\lift\asura_message_lift_node_setflags.h:54
