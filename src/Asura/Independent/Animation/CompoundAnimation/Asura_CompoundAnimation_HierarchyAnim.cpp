#include "Animation/CompoundAnimation/Asura_CompoundAnimation_HierarchyAnim.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

// data: 0x01923FD0
const unsigned int Asura_CompoundAnimation_HierarchyAnim::s_uChunkVersion = 1;



















// data: 0x01A43764
static Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_HierarchyAnim> g_xAsura_AbstractClassFactory_Registration26;













// match: 0x00BF5970
Asura_CompoundAnimation_HierarchyAnim::Asura_CompoundAnimation_HierarchyAnim(const Asura_CompoundAnimation_HierarchyAnim &xOther)
    : PARENT(xOther)
    , m_uAnimHash(xOther.m_uAnimHash)
    , m_fDirectionBlendTweenTime(xOther.m_fDirectionBlendTweenTime)
{
}

// match: 0x00BF5B90
bool Asura_CompoundAnimation_HierarchyAnim::PlayAnimation(Asura_AnimationController_Group &xGroup) const
{
    ASURA_ASSERT(false, "Not yet implemented.");
    return false;
}


// match: 0x00BF5C40
// stop: MATCH? repeated ucIgnore statics (tool gap)
bool Asura_CompoundAnimation_HierarchyAnim::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    ASURA_ASSERT(false, "WGP: I don't think these should be getting read from chunk streams, I'm not sure tho, let me know if you see this");
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    unsigned int uVersion;
    xStream >> uVersion;
    if (xReadHelper.SetAndCheckVersion(uVersion, s_uChunkVersion, 0xFFFFFFFFu))
    {
        if (PARENT::ReadFromChunkStream(xStream))
        {
            xReadHelper.Read(1, m_uAnimHash);
            xReadHelper.Read(1, m_fDirectionBlendTweenTime);
            return true;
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
// match: 0x00BF5E30
bool Asura_CompoundAnimation_HierarchyAnim::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    ASURA_ASSERT(false, "WGP: I don't think these should be getting written to chunk streams, I'm not sure tho, let me know if you see this");
    xStream << s_uChunkVersion;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_uAnimHash;
    xStream << m_fDirectionBlendTweenTime;
    return true;
}
