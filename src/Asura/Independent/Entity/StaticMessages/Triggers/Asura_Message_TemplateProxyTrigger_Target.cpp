#include "Entity/StaticMessages/Triggers/Asura_Message_TemplateProxyTrigger_Target.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"









































































// match: 0x00F572B0
// Asura_Message_TemplateProxyTrigger_Target::Initialise
void Asura_Message_TemplateProxyTrigger_Target::Initialise(Asura_StaticMessage *pxMessage)
{
    m_uTargetGuid = 999u;



    m_uProxyGuid = 999u;

}


// match: 0x00F57300
// Asura_Message_TemplateProxyTrigger_Target::ReadFromChunkStream
void Asura_Message_TemplateProxyTrigger_Target::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;

    xStream >> m_uTargetGuid;



    xStream >> m_uProxyGuid;

}
