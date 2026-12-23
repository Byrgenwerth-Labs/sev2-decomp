#include "ChunkSystem/Asura_Chunk_Attractors.h"
#include "Attractors/Asura_Attractor_System.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"






































// match: 0x00C14C50
bool Asura_Chunk_Attractors::Process(int xFileHandle) const
{
    if (Version < 3)
    {



        ASURA_ASSERT(0, "Old version of attractor chunk not supported. Level will need to be re-exported");
        return false;
    }

    ASURA_ASSERT(( Version > 0 ) && ( Version <= CHUNK_VERSION ), "Wrong version number");
    Asura_Chunk_File_Stream xStream(xFileHandle);

    Asura_Attractor_Handler *const pxAttractorHandler = &Asura_Attractor_System::GetInstance()->GetCurrentHandler();




    xStream >> pxAttractorHandler->m_uNumLinks;

    if (pxAttractorHandler->m_uNumLinks != 0)
    {
        pxAttractorHandler->m_puLinks = new unsigned int[pxAttractorHandler->m_uNumLinks];

        Asura_ReadFromStream_Array_Wrapper<unsigned int> xArray(pxAttractorHandler->m_uNumLinks, pxAttractorHandler->m_puLinks);
        xStream >> xArray;
    }



    xStream >> pxAttractorHandler->m_iNumCompiledAttractors;

    ASURA_ASSERT(!pxAttractorHandler->m_pxCompiledAttractors, "Error, attractor data already loaded");
    pxAttractorHandler->m_pxCompiledAttractors = (pxAttractorHandler->m_iNumCompiledAttractors > 0) ? new Asura_Attractor_Compiled[pxAttractorHandler->m_iNumCompiledAttractors] : NULL;
    for (int i = 0; i < pxAttractorHandler->m_iNumCompiledAttractors; i++)
    {
        unsigned int xType;
        float fRadius;
        xStream >> xType;
        xStream >> fRadius;
        Asura_Vector_3 xPos0;
        Asura_Vector_3 xPos1;
        xStream >> xPos0;
        xStream >> xPos1;
        Asura_Attractor_Compiled *const pxCompiled = &pxAttractorHandler->m_pxCompiledAttractors[i];
        pxCompiled->SetType(xType);
        pxCompiled->SetRadius(fRadius);
        pxCompiled->GetNode(0)->SetPosition(xPos0);
        pxCompiled->GetNode(1)->SetPosition(xPos1);
        pxCompiled->m_uNumLinks = 0;
        pxCompiled->m_puLinks = NULL;
        xStream >> pxCompiled->m_uID;
        pxAttractorHandler->m_xAttractorList.AddToList(pxCompiled, true);
        xStream >> pxCompiled->m_uNumLinks;
        if (pxCompiled->m_uNumLinks != 0)
        {
            unsigned int uFirstLinkIndex;
            xStream >> uFirstLinkIndex;






            ASURA_ASSERT(uFirstLinkIndex+pxCompiled->m_uNumLinks <= pxAttractorHandler->m_uNumLinks, "");
            pxCompiled->m_puLinks = &pxAttractorHandler->m_puLinks[uFirstLinkIndex];
        }
        if (Version >= 5)
        {
            xStream >> pxCompiled->m_xNormal;
        }
        if (Version >= 6)
        {
            xStream >> pxCompiled->m_uFlags;
        }
    }

    if (Version >= 4)
    {
        xStream >> pxAttractorHandler->m_iNumRelativeAttractors;






        ASURA_ASSERT(!pxAttractorHandler->m_pxRelativeAttractors, "Error, attractor data already loaded");
        pxAttractorHandler->m_pxRelativeAttractors = (pxAttractorHandler->m_iNumRelativeAttractors > 0) ? new Asura_Attractor_EntityRelative[pxAttractorHandler->m_iNumRelativeAttractors] : NULL;
        for (int i = 0; i < pxAttractorHandler->m_iNumRelativeAttractors; i++)
        {
            unsigned int xType;
            float fRadius;
            xStream >> xType;
            xStream >> fRadius;
            Asura_Vector_3 xPos0;
            Asura_Vector_3 xPos1;
            xStream >> xPos0;
            xStream >> xPos1;
            Asura_Attractor_EntityRelative *const pxRelative = &pxAttractorHandler->m_pxRelativeAttractors[i];
            pxRelative->SetType(xType);
            pxRelative->SetRadius(fRadius);
            pxRelative->GetNode(0)->SetPosition(xPos0);
            pxRelative->GetNode(1)->SetPosition(xPos1);
            pxRelative->m_uNumLinks = 0;
            pxRelative->m_puLinks = NULL;
            xStream >> pxRelative->m_uID;
            pxAttractorHandler->m_xAttractorList.AddToList(pxRelative, true);
            xStream >> pxRelative->m_uNumLinks;
            if (pxRelative->m_uNumLinks != 0)
            {
                unsigned int uFirstLinkIndex;
                xStream >> uFirstLinkIndex;






                ASURA_ASSERT(uFirstLinkIndex+pxRelative->m_uNumLinks <= pxAttractorHandler->m_uNumLinks, "");
                pxRelative->m_puLinks = &pxAttractorHandler->m_puLinks[uFirstLinkIndex];
            }
            xStream >> pxRelative->m_uParentGuid;
            xStream >> pxRelative->m_axRelativePosition[0];
            xStream >> pxRelative->m_axRelativePosition[1];
            if (Version >= 5)
            {
                xStream >> pxRelative->m_xNormal;
            }
            if (Version >= 6)
            {
                xStream >> pxRelative->m_uFlags;
            }
        }
    }

    Asura_LBAABB_Tree *const pxTree = &pxAttractorHandler->m_xAttractorTree;
    pxTree->ReadTreeAndNodesFromChunkStream(xStream);

    return true;
}
































































































































































































































































































































































































































































































































// match: 0x00C16350
bool Asura_Chunk_Attractors_InGame::Process(Asura_Chunk_Stream &xStream) const
{
    Asura_Attractor_Handler *pxHandler = &Asura_Attractor_System::GetInstance()->GetCurrentHandler();
    ASURA_ASSERT(pxHandler, "");




    if (Version > CHUNK_VERSION)
    {
        ASURA_ASSERTF(false, "Unknown chunk version %d for attractor (env hook) in-game state", Version);
        return false;
    }


    {
        int iNumSavedAttractors;
        xStream >> iNumSavedAttractors;


        if (iNumSavedAttractors != pxHandler->m_iNumCompiledAttractors)
        {
            ASURA_ASSERT(iNumSavedAttractors == pxHandler->m_iNumCompiledAttractors, "Incorrect number of attractors (env hooks) in game state chunk");
            return false;
        }

        Asura_Attractor_Compiled *pxAttractor = pxHandler->m_pxCompiledAttractors;
        for (int i = 0; i < pxHandler->m_iNumCompiledAttractors; i++, pxAttractor++)
        {
            unsigned int uFlags;
            xStream >> uFlags;
            pxAttractor->SetFlags(uFlags);
        }
    }


    {
        int iNumSavedAttractors;
        xStream >> iNumSavedAttractors;


        if (iNumSavedAttractors != pxHandler->m_iNumRelativeAttractors)
        {
            ASURA_ASSERT(iNumSavedAttractors == pxHandler->m_iNumRelativeAttractors, "Incorrect number of attractors (env hooks) in game state chunk");
            return false;
        }

        Asura_Attractor_EntityRelative *pxAttractor = pxHandler->m_pxRelativeAttractors;
        for (int i = 0; i < pxHandler->m_iNumRelativeAttractors; i++, pxAttractor++)
        {
            unsigned int uFlags;
            xStream >> uFlags;
            pxAttractor->SetFlags(uFlags);
        }
    }

    return true;
}

// match: 0x00C16760
bool Asura_Chunk_Attractors_InGame::Process(const char *pcChunkBuffer) const
{
    Asura_Chunk_ChunkBuffer_Stream xStream(pcChunkBuffer);
    return Process(xStream);
}
// match: 0x00C16870
void Asura_Chunk_Attractors_InGame::Create(Asura_Chunk_Stream &xStream)
{
    const Asura_Attractor_Handler *pxHandler = &Asura_Attractor_System::GetInstance()->GetCurrentHandler();
    ASURA_ASSERT(pxHandler, "");

    unsigned int uChunkFlags = 0;
    xStream.WriteChunk_Start(ASURA_CHUNK_ATTRACTORS_INGAME, CHUNK_VERSION, uChunkFlags);

    {
        xStream << pxHandler->m_iNumCompiledAttractors;
        const Asura_Attractor_Compiled *pxAttractor = pxHandler->m_pxCompiledAttractors;
        for (int i = 0; i < pxHandler->m_iNumCompiledAttractors; i++, pxAttractor++)
        {
            xStream << pxAttractor->GetFlags();
        }
    }

    {
        xStream << pxHandler->m_iNumRelativeAttractors;
        const Asura_Attractor_EntityRelative *pxAttractor = pxHandler->m_pxRelativeAttractors;
        for (int i = 0; i < pxHandler->m_iNumRelativeAttractors; i++, pxAttractor++)
        {
            xStream << pxAttractor->GetFlags();
        }
    }

    xStream.WriteChunk_End();
}

// match: 0x00C16A60
void Asura_Chunk_Attractors_InGame::Create(Asura_SaveBlock_Base *pxSaveBlock)
{
    Asura_Chunk_SaveBlock_Stream xStream(pxSaveBlock);
    Create(xStream);
}
