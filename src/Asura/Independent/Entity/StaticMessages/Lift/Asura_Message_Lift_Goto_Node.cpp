#include "Entity/StaticMessages/Lift/Asura_Message_Lift_Goto_Node.h"
#include "ChunkSystem/Asura_Chunk_Entity.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01BA6274
Asura_Message_Lift_Goto_Node *Asura_Message_Lift_Goto_Node::s_pxLiftGotoNodeMessage = NULL;




































// match: 0x00F54560
// Asura_Message_Lift_Goto_Node::Initialise
void Asura_Message_Lift_Goto_Node::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uFlags = 0u;
    m_uNodeGuid = 999u;
}


// match: 0x00F545B0
// Asura_Message_Lift_Goto_Node::ReadFromChunkStream
void Asura_Message_Lift_Goto_Node::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (Asura_Chunk_StaticMessages::GetStaticMessageHeaderVersion() < 8) {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
        xStream >> xBitfield;
        xStream >> m_uNodeGuid;
    } else if (uVersion == 0u) {
        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
        xStream >> xBitfield;
    }




    else if (uVersion == 1u) {

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned int> xBitfield(m_uFlags);
        xStream >> xBitfield;
        xStream >> m_uNodeGuid;

    } else {






        ASURA_ASSERTF(false, "Chunk error! Unhandled version for reading, %d", uVersion);
    }
}
