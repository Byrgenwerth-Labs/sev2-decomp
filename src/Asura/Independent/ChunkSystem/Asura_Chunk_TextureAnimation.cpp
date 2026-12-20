#include "ChunkSystem/Asura_Chunk_TextureAnimation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Animation/Asura_TextureAnimation.h"





















// match: 0x00C64DC0
bool Asura_Chunk_TextureAnimation::Process(Asura_Chunk_Stream &xStream) const
{







    ASURA_ASSERT(Version<=ASURA_CHUNK_TEXTUREANIMATION_VERSION, "Unknown chunk version");

    char acName[128];

    xStream.ReadString(acName, 128);


    Asura_TextureAnimation *pxAnim;
    if (!Asura_TextureAnimation_System::NewAnimation(acName, pxAnim))
    {

        if (pxAnim == NULL)
        {
            return false;
        }

        if (stricmp(acName, pxAnim->GetName()) != 0)
        {

            ASURA_ASSERTF(0, "Texture animations '%s' and '%s' share the same hash ID.\nOne of these will need to have their names changed.", acName, pxAnim->GetName());
            return false;
        }













        return false;
    }






    if (Version >= 3)
    {



        xStream.SkipString();
    }



    xStream >> pxAnim->m_uNumberOfSequences;
    pxAnim->m_pxSequences = (pxAnim->m_uNumberOfSequences > 0) ? new Asura_TextureAnimationSequence[pxAnim->m_uNumberOfSequences] : NULL;


    Asura_TextureAnimationSequence *pxSeq = pxAnim->m_pxSequences;
    for (unsigned int uSeq = 0; uSeq < pxAnim->m_uNumberOfSequences; ++uSeq, ++pxSeq)
    {
        xStream >> pxSeq->m_fDuration;
        xStream >> pxSeq->m_uFlags;


        xStream >> pxSeq->m_uNumberOfFrames;
        ASURA_ASSERT(pxSeq->m_uNumberOfFrames, "Texture animation sequences should contain at least one frame");

        pxSeq->m_pxFrames = (pxSeq->m_uNumberOfFrames > 0) ? new Asura_TextureAnimationFrame[pxSeq->m_uNumberOfFrames] : NULL;

        Asura_TextureAnimationFrame *pxFrame = pxSeq->m_pxFrames;
        for (unsigned int uFrame = 0; uFrame < pxSeq->m_uNumberOfFrames; ++uFrame, ++pxFrame)
        {
            xStream >> pxFrame->m_fU;
            xStream >> pxFrame->m_fV;
            xStream >> pxFrame->m_fTime;
            if (Version >= 1)
            {
                xStream >> pxFrame->m_uAddedMaterialFlags;
                xStream >> pxFrame->m_uRemovedMaterialFlags;
            }
            if (Version < 2)
            {
                pxFrame->m_uAddedMaterialFlags = 0;
                pxFrame->m_uRemovedMaterialFlags = 0;
            }
        }
    }
    return true;
}
