#include "Entity/StaticMessages/PhysicalObject/Sniper2_Message_RemoveKnowledge.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Knowledge/Sniper2_Knowledge.h"





































// match: 0x01647640
// Sniper2_Message_RemoveKnowledge::Initialise
void Sniper2_Message_RemoveKnowledge::Initialise(Asura_StaticMessage *pxMessage)
{
    m_iSenseType = 0;
    m_iKnowledgeType = 1;
    m_uSourceGuid = 999u;
}
// pdbx: overlap: the first line entry of Sniper2_Message_RemoveKnowledge::ReadFromChunkStream is line 51, but line 48 is the first free one
// match: 0x016476A0
// Sniper2_Message_RemoveKnowledge::ReadFromChunkStream
void Sniper2_Message_RemoveKnowledge::ReadFromChunkStream(Asura_Chunk_Stream &xStream, Asura_StaticMessage *pxStaticMessage)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion <= 0u) {
        xStream >> m_iSenseType;
        xStream >> m_iKnowledgeType;
        xStream >> m_uSourceGuid;
    }
}
// pdbx: overlap: the first line entry of Sniper2_Message_RemoveKnowledge::WriteToChunkStream is line 64, but line 61 is the first free one
// match: 0x01647770
// Sniper2_Message_RemoveKnowledge::WriteToChunkStream
void Sniper2_Message_RemoveKnowledge::WriteToChunkStream(Asura_Chunk_Stream &xStream, const Asura_StaticMessage *pxStaticMessage) const
{
    xStream << 0u;
    xStream << m_iSenseType;
    xStream << m_iKnowledgeType;
    xStream << m_uSourceGuid;
}

// pdbx: globals the PDB places in Sniper2_Message_RemoveKnowledge.obj (their lines are not recorded):
//   0x019F00AC  const float LargeFloat;
//   0x01E66198  const float fSNIPER2_KNOWLEDGE_INVALID_TIMER;

// pdbx: functions the PDB places in Sniper2_Message_RemoveKnowledge.obj whose lines are in other files (or that have none):
//   0x018EE0D0  `dynamic initializer for 'fSNIPER2_KNOWLEDGE_INVALID_TIMER''  c:\sourcecode\asura_root\project\sniperv2\axon\knowledge\sniper2_knowledge.h:30
