#include "Animation/CompoundAnimation/Asura_CompoundAnimation_RandomAnim.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x019241A4
const unsigned int Asura_CompoundAnimation_RandomAnim::s_uChunkVersion = 1;



























// data: 0x01A43770
static Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_RandomAnim> g_xAsura_AbstractClassFactory_Registration35;












// match: 0x00BF6340
Asura_CompoundAnimation_RandomAnim::Asura_CompoundAnimation_RandomAnim(const Asura_CompoundAnimation_RandomAnim &xOther)
    : PARENT(xOther)
    , m_fDirectionBlendTweenTime(xOther.m_fDirectionBlendTweenTime)
{
}

// match: 0x00BF6590
unsigned int Asura_CompoundAnimation_RandomAnim::FindAnimationHash(int *piChosenAnimIndex) const
{
    if (m_xHierarchyAnims.IsEmpty())
    {
        return 0;
    }
    else
    {
        const int iNumAnims = static_cast<int>(m_xHierarchyAnims.GetSize());
        const int iIndex = Asura_Random::GetInt(0, iNumAnims - 1);
        if (m_xHierarchyAnims.IsIndexValid(iIndex))
        {
            if (piChosenAnimIndex)
            {
                *piChosenAnimIndex = iIndex;
            }
            return m_xHierarchyAnims[iIndex];
        }
        else
        {
            return 0;
        }
    }
}





// match: 0x00BF6670
bool Asura_CompoundAnimation_RandomAnim::PlayAnimation(Asura_AnimationController_Group &xGroup) const
{
    ASURA_ASSERT(false, "Not yet implemented.");
    return false;
}



// match: 0x00BF6720
bool Asura_CompoundAnimation_RandomAnim::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    unsigned int uVersion;
    xStream >> uVersion;
    if (xReadHelper.SetAndCheckVersion(uVersion, s_uChunkVersion, 0xFFFFFFFFu))
    {
        if (PARENT::ReadFromChunkStream(xStream))
        {
            xReadHelper.Read(1, m_fDirectionBlendTweenTime);
            return Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xHierarchyAnims, xStream);
        }
        else
        {
            return false;
        }
    }
    else
    {

        ASURA_ASSERT(false, "Unexpected chunk-version found.");
        return false;
    }
}

// match: 0x00BF6920
bool Asura_CompoundAnimation_RandomAnim::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_fDirectionBlendTweenTime;
    return Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xHierarchyAnims, xStream);
}
