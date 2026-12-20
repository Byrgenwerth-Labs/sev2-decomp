#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_AddKnowledge.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Knowledge/Sniper2_Knowledge.h"





































// match: 0x01647430
// Sniper2_Message_AddKnowledge::Initialise
void Sniper2_Message_AddKnowledge::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iSenseType = 0;
    m_iKnowledgeType = 1;
    m_uSourceGuid = 999u;
    m_fThreatValue = 0.0f;
}
// pdbx: overlap: the first line entry of Sniper2_Message_AddKnowledge::ReadFromChunkStream is line 52, but line 49 is the first free one
// match: 0x016474A0
// Sniper2_Message_AddKnowledge::ReadFromChunkStream
void Sniper2_Message_AddKnowledge::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        xStream >> m_iSenseType;
        xStream >> m_iKnowledgeType;
        xStream >> m_uSourceGuid;
        xStream >> m_fThreatValue;
    }
}
// pdbx: overlap: the first line entry of Sniper2_Message_AddKnowledge::WriteToChunkStream is line 66, but line 63 is the first free one
// match: 0x01647590
// Sniper2_Message_AddKnowledge::WriteToChunkStream
void Sniper2_Message_AddKnowledge::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
    xStream << m_iSenseType;
    xStream << m_iKnowledgeType;
    xStream << m_uSourceGuid;
    xStream << m_fThreatValue;
}

// pdbx: globals the PDB places in Sniper2_Message_AddKnowledge.obj (their lines are not recorded):
//   0x019F00A8  const float LargeFloat;
//   0x01E66194  const float fSNIPER2_KNOWLEDGE_INVALID_TIMER;

// pdbx: functions the PDB places in Sniper2_Message_AddKnowledge.obj whose lines are in other files (or that have none):
//   0x018EE080  `dynamic initializer for 'fSNIPER2_KNOWLEDGE_INVALID_TIMER''  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:30
