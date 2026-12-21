#include "Entity/StaticMessages/Container/Asura_Message_Container_ChangeStateMultipleInputs.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Asura_StaticMessage_System.h"







































// match: 0x00F52CF0
// Asura_Message_Container_ChangeStateMultipleInputs::Initialise
void Asura_Message_Container_ChangeStateMultipleInputs::Initialise(Asura_StaticMessage *pxMessage)
{
    for (unsigned int u = 0; u < ASURA_MESSAGE_CONTAINER_MULTIPLE_INPUTS_SIZE; ++u)
    {
        m_auStateHash[u] = 0;
    }
}


// match: 0x00F52D60
// Asura_Message_Container_ChangeStateMultipleInputs::ReadFromChunkStream
void Asura_Message_Container_ChangeStateMultipleInputs::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion <= CURRENT_VERSION)
    {
        for (unsigned int u = 0; u < ASURA_MESSAGE_CONTAINER_MULTIPLE_INPUTS_SIZE; ++u)
        {
            xStream >> m_auStateHash[u];
        }
    }
}
