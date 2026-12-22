#include "ChunkSystem/Asura_Chunk_HierarchyBodyPart.h"
#include "Animation/Asura_Hierarchy_BodyPart_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Deprecated/Asura_NameTree.h"
#include "FileAccess/Asura_FileAccess.h"



























































// match: 0x00C360A0
bool Asura_Chunk_DeathAnimFilenames::Process(int iFileHandle) const
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_DEATHANIMFILENAMES_VERSION, "");

    Asura_NameTree *pxTree = Asura_Hierarchy_BodyPart_System::s_pxAnimationTree;
    ASURA_ASSERT(pxTree, "");


    for (int index = 0; index < m_iNumberOfAnims; index++)
    {
        int iJunkIndex;
        const char *pszFilename = Asura_FileAccess::ReadString(iFileHandle, NULL, NULL);
        pxTree->FindNodeIndexByName(pszFilename, true, iJunkIndex);
    }

    return true;
}







// match: 0x00C36250
bool Asura_Chunk_HierarchyBodyPart::Process(int iFileHandle)
{
    ASURA_ASSERT(Version<=ASURA_CHUNK_HIERARCHYBODYPART_VERSION, "Unknown chunk version");


    int iSize = Size - sizeof(Asura_Chunk_HierarchyBodyPart);
    char *pcChunkBuffer = new char[iSize];
    const char *pcChunkBufferCopy = pcChunkBuffer;
    Asura_FileAccess::ReadData(iFileHandle, pcChunkBuffer, iSize, false);

    Asura_Hierarchy_BodyPart_System::LoadFromChunk(this, pcChunkBufferCopy);

    ASURA_ASSERT(pcChunkBufferCopy-pcChunkBuffer == iSize, "");

    delete[] pcChunkBuffer;

    return true;
}



























// match: 0x00C36440
void Asura_Hierarchy_BodyPart_System::LoadFromChunk(const Asura_Chunk_Header *pxChunk, const char *&pcChunkBuffer)
{
    if (s_iNumberOfBodyTypes != 0)
    {
        ASURA_ASSERT(0, "Hierarchy body part data already exists");
        Reset();
    }
    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    xStream >> s_iNumberOfBodyTypes;

    s_pxBodyTypes = s_iNumberOfBodyTypes > 0 ? new Asura_Hierarchy_BodyType[s_iNumberOfBodyTypes] : NULL;

    for (int i = 0; i < s_iNumberOfBodyTypes; i++)
    {
        s_pxBodyTypes[i].LoadFromChunk(pxChunk, pcChunkBuffer);
    }
}
// match: 0x00C366A0
void Asura_Hierarchy_BodyPart_System::FillInChunkBuffer(char *&pcChunkBuffer)
{
    int iNumberOfBodyTypes = s_iNumberOfBodyTypes;

    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    xStream << iNumberOfBodyTypes;

    for (int i = 0; i < s_iNumberOfBodyTypes; i++)
    {
        s_pxBodyTypes[i].FillInChunkBuffer(pcChunkBuffer);
    }
}
// match: 0x00C36790
int Asura_Hierarchy_BodyPart_System::GetChunkBufferSize()
{
    int iChunkSize = sizeof(int);
    for (int i = 0; i < s_iNumberOfBodyTypes; i++)
    {
        iChunkSize += s_pxBodyTypes[i].GetChunkBufferSize();
    }
    return iChunkSize;
}





// match: 0x00C36820
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Asura_Hierarchy_BodyType::LoadFromChunk(const Asura_Chunk_Header *pxChunk, const char *&pcChunkBuffer)
{
    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    xStream >> m_iNumberOfSkins;
    xStream >> m_iNumberOfBodyParts;

    m_puSkins = m_iNumberOfSkins > 0 ? new unsigned int[m_iNumberOfSkins] : NULL;
    m_pxBodyParts = m_iNumberOfBodyParts > 0 ? new Asura_Hierarchy_BodyPart[m_iNumberOfBodyParts] : NULL;

    for (int i = 0; i < m_iNumberOfSkins; i++)
    {
        xStream >> m_puSkins[i];
    }

    for (int i = 0; i < m_iNumberOfBodyParts; i++)
    {
        m_pxBodyParts[i].LoadFromChunk(pxChunk, pcChunkBuffer);
    }
}
// match: 0x00C36AE0
void Asura_Hierarchy_BodyType::FillInChunkBuffer(char *&pcChunkBuffer)
{
    int iNumberOfSkins = m_iNumberOfSkins;
    int iNumberOfBodyParts = m_iNumberOfBodyParts;

    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    xStream << iNumberOfSkins;
    xStream << iNumberOfBodyParts;

    for (int i = 0; i < m_iNumberOfSkins; i++)
    {
        unsigned int uHashID = m_puSkins[i];

        xStream << uHashID;
    }

    for (int i = 0; i < m_iNumberOfBodyParts; i++)
    {
        m_pxBodyParts[i].FillInChunkBuffer(pcChunkBuffer);
    }
}
// match: 0x00C36C50
int Asura_Hierarchy_BodyType::GetChunkBufferSize()
{
    int iChunkSize = 2 * sizeof(int);
    iChunkSize += m_iNumberOfSkins * sizeof(unsigned int);

    for (int i = 0; i < m_iNumberOfBodyParts; i++)
    {
        iChunkSize += m_pxBodyParts[i].GetChunkBufferSize();
    }
    return iChunkSize;
}







// match: 0x00C36D00
void Asura_Hierarchy_BodyPart::LoadFromChunk(const Asura_Chunk_Header *pxChunk, const char *&pcChunkBuffer)
{
    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    xStream >> m_iBodyPartType;
    xStream >> m_iNumberOfSections;
    xStream >> m_iNumberOfDeathTypes;

    m_puSections = m_iNumberOfSections > 0 ? new unsigned int[m_iNumberOfSections] : NULL;
    m_pxDeathTypes = m_iNumberOfDeathTypes > 0 ? new Asura_Hierarchy_DeathType[m_iNumberOfDeathTypes] : NULL;

    for (int i = 0; i < m_iNumberOfSections; i++)
    {
        xStream >> m_puSections[i];
    }

    for (int i = 0; i < m_iNumberOfDeathTypes; i++)
    {
        m_pxDeathTypes[i].LoadFromChunk(pxChunk, pcChunkBuffer);
    }
}
// match: 0x00C36FD0
void Asura_Hierarchy_BodyPart::FillInChunkBuffer(char *&pcChunkBuffer)
{
    int iBodyPartType = m_iBodyPartType;
    int iNumberOfSections = m_iNumberOfSections;
    int iNumberOfDeathTypes = m_iNumberOfDeathTypes;

    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    xStream << iBodyPartType;
    xStream << iNumberOfSections;
    xStream << iNumberOfDeathTypes;

    for (int i = 0; i < m_iNumberOfSections; i++)
    {
        unsigned int uHashID = m_puSections[i];

        xStream << uHashID;
    }

    for (int i = 0; i < m_iNumberOfDeathTypes; i++)
    {
        m_pxDeathTypes[i].FillInChunkBuffer(pcChunkBuffer);
    }
}
// match: 0x00C37160
int Asura_Hierarchy_BodyPart::GetChunkBufferSize()
{
    int iChunkSize = 3 * sizeof(int);
    iChunkSize += m_iNumberOfSections * sizeof(unsigned int);

    for (int i = 0; i < m_iNumberOfDeathTypes; i++)
    {
        iChunkSize += m_pxDeathTypes[i].GetChunkBufferSize();
    }
    return iChunkSize;
}





// match: 0x00C37210
void Asura_Hierarchy_DeathType::LoadFromChunk(const Asura_Chunk_Header *pxChunk, const char *&pcChunkBuffer)
{
    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    xStream >> m_iDeathType;
    xStream >> m_iNumberOfAnimations;

    m_puAnimations = m_iNumberOfAnimations > 0 ? new unsigned int[m_iNumberOfAnimations] : NULL;

    for (int i = 0; i < m_iNumberOfAnimations; i++)
    {
        xStream >> m_puAnimations[i];
    }
}
// match: 0x00C37390
void Asura_Hierarchy_DeathType::FillInChunkBuffer(char *&pcChunkBuffer)
{
    int iDeathType = m_iDeathType;
    int iNumberOfAnimations = m_iNumberOfAnimations;

    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    xStream << iDeathType;
    xStream << iNumberOfAnimations;

    for (int i = 0; i < m_iNumberOfAnimations; i++)
    {
        unsigned int uHashID = m_puAnimations[i];
        xStream << uHashID;
    }
}
// match: 0x00C374B0
int Asura_Hierarchy_DeathType::GetChunkBufferSize()
{
    int iChunkSize = 2 * sizeof(int);
    iChunkSize += m_iNumberOfAnimations * sizeof(unsigned int);

    return iChunkSize;
}
