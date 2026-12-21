#include "ChunkSystem/Asura_Chunk_Container.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Container/Asura_Container.h"
#include "Entity/Container/Asura_ContainerRegistry.h"
#include "Entity/Container/Asura_Container_System.h"
#include "ChunkSystem/Asura_SaveBlock.h"




































// match: 0x00C19BD0
// Asura_Chunk_Container::Process
bool Asura_Chunk_Container::Process(Asura_Chunk_Stream &xStream) const
{

    const int iVersion = Version & 0xFFFF;
    const unsigned short usVersionNumber = static_cast<unsigned short>(static_cast<unsigned int>(Version) >> 16);

    if ((iVersion < 0) || (iVersion > 0))
    {
        ASURA_ASSERTF(false, "Unknown chunk version %d for Asura_Container", iVersion);
        return false;
    }

    unsigned int uClassification = 0;
    xStream >> uClassification;


    Asura_Container *pxContainer = Asura_ContainerRegistry::CreateAsuraClass(uClassification);
    if (pxContainer == NULL) return false; // RULE-EXCEPTION: R35, the line table puts the test and the return on one line.

    pxContainer->ReadFromChunkStream(xStream);
    pxContainer->SetVersionNumber(usVersionNumber);

    if (!Asura_Container_System::AddContainer(pxContainer))
    {


        delete pxContainer;
        pxContainer = NULL;
    }

    return true;
}
// match: 0x00C19E50
// Asura_Chunk_Container::Create
void Asura_Chunk_Container::Create(const Asura_Container *pxContainer, Asura_Chunk_Stream &xStream, unsigned short usVersionNumber)
{
    ASURA_ASSERT(pxContainer, "Null pointer");
    if (pxContainer == NULL) return; // RULE-EXCEPTION: R35, the line table puts the test and the return on one line.

    unsigned int uChunkFlags = 0;


    const int iVersion = usVersionNumber << 16;
    xStream.WriteChunk_Start(0x414E4F43, iVersion, uChunkFlags);


    xStream << pxContainer->GetClassification();


    pxContainer->WriteToChunkStream(xStream);

    xStream.WriteChunk_End();
}
// match: 0x00C19FB0
void Asura_Chunk_Container::Create(const Asura_Container *pxContainer, Asura_SaveBlock *pxSaveBlock, unsigned short usVersionNumber)
{
    Asura_Chunk_SaveBlock_Stream xStream(pxSaveBlock);
    Create(pxContainer, xStream, usVersionNumber);
}
