#include "Entity/StaticMessages/Lift/Asura_Message_Lift_SetFlags.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"





































// match: 0x00F54930
// Asura_Message_Lift_SetFlags::Initialise
void Asura_Message_Lift_SetFlags::Initialise(Asura_StaticMessage *pxMessage)
{
    Reset();
}


// match: 0x00F549D0
// Asura_Message_Lift_SetFlags::ReadFromChunkStream
void Asura_Message_Lift_SetFlags::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= 0u) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
        xStream >> xBitfield;
    }
}

// pdbx: functions the PDB places in Asura_Message_Lift_SetFlags.obj whose lines are in other files (or that have none):
//   0x00F54990  Asura_Message_Lift_SetFlags::Reset  c:\sourcecode\asura_root\asura\independent\entity\staticmessages\lift\asura_message_lift_setflags.h:67
