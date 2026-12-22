#include "Animation/CompoundAnimation/Asura_CompoundAnimation_FlinchTemplate.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_ClassFactory.h"
#include "Debugging/Asura_Assert.h"
#include "Animation/Asura_Hierarchy.h"
#include "Animation/Asura_Hierarchy_Tween.h"
#include "Entity/Container/Asura_ContainerState.h"
// data: 0x01923E98
const unsigned int Asura_CompoundAnimation_FlinchTemplate_SweptAnim::s_uChunkVersion = 1u;
// data: 0x01923E9C
const unsigned int Asura_CompoundAnimation_FlinchTemplate::s_uChunkVersion = 1u;






































// match: 0x00BF2860
Asura_CompoundAnimation_FlinchTemplate_SweptAnim::Asura_CompoundAnimation_FlinchTemplate_SweptAnim(const Asura_CompoundAnimation_FlinchTemplate_SweptAnim &xOther)
    : m_fStartAngle(xOther.m_fStartAngle)
    , m_fEndAngle(xOther.m_fEndAngle)
    , m_xHierarchyAnims(xOther.m_xHierarchyAnims)
{
}



// match: 0x00BF28E0
unsigned int Asura_CompoundAnimation_FlinchTemplate_SweptAnim::FindAnimationHash(const float fAngle) const
{
    if (Asura_Maths::IsAngleInRange(fAngle, m_fStartAngle, m_fEndAngle, NULL)) {
        const unsigned int uNumAnims = m_xHierarchyAnims.GetSize();
        if (uNumAnims == 0u) {
            return 0u;
        } else if (uNumAnims == 1u) {
            return m_xHierarchyAnims[0u];
        } else {
            const unsigned int uIndex = Asura_Random::GetIntU(0u, uNumAnims - 1);
            return m_xHierarchyAnims[uIndex];
        }
    } else {
        return 0u;
    }
}













// match: 0x00BF2B80
bool Asura_CompoundAnimation_FlinchTemplate_SweptAnim::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    unsigned int uVersion;
    xStream >> uVersion;
    if (xReadHelper.SetAndCheckVersion(uVersion, s_uChunkVersion, 0xFFFFFFFFu)) {
        xReadHelper.Read(1u, m_fStartAngle);
        xReadHelper.Read(1u, m_fEndAngle);
        return Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xHierarchyAnims, xStream);
    } else {




        ASURA_ASSERT(false, "Unexpected chunk-version found.");
        return false;
    }
}
// match: 0x00BF2D10
bool Asura_CompoundAnimation_FlinchTemplate_SweptAnim::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_fStartAngle;
    xStream << m_fEndAngle;
    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xHierarchyAnims, xStream);
    return true;
}






// data: 0x01A4374C
static Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_FlinchTemplate> g_xAsura_AbstractClassFactory_Registration127;











// match: 0x00BF2DB0
Asura_CompoundAnimation_FlinchTemplate::Asura_CompoundAnimation_FlinchTemplate(const Asura_CompoundAnimation_FlinchTemplate &xOther)
    : PARENT(xOther)
    , m_xSweptAnims(xOther.m_xSweptAnims)
{
}



// match: 0x00BF2FF0
unsigned int Asura_CompoundAnimation_FlinchTemplate::FindAnimationHash(const float fAngle) const
{
    for (SweptAnimCollection::ConstIterator xIterator = m_xSweptAnims.GetBegin(); xIterator.IsIterating(); xIterator.Next()) {
        const Asura_CompoundAnimation_FlinchTemplate_SweptAnim &xSweptAnim = xIterator.GetData();
        const unsigned int uAnimHash = xSweptAnim.FindAnimationHash(fAngle);
        if (uAnimHash != 0u) {
            return uAnimHash;
        }
    }

    return 0u;
}







// match: 0x00BF30E0
bool Asura_CompoundAnimation_FlinchTemplate::PlayAnimation(Asura_AnimationController_Group &xGroup) const
{
    ASURA_ASSERT(false, "Not yet implemented.");
    return false;
}



// match: 0x00BF3190
bool Asura_CompoundAnimation_FlinchTemplate::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);
    unsigned int uVersion;
    xStream >> uVersion;
    if (xReadHelper.SetAndCheckVersion(uVersion, s_uChunkVersion, 0xFFFFFFFFu)) {
        if (PARENT::ReadFromChunkStream(xStream) && Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xSweptAnims, xStream)) {
            return true;
        } else {
            return false;
        }
    } else {









        ASURA_ASSERT(false, "Unexpected chunk-version found.");
        return false;
    }
}
// match: 0x00BF3320
bool Asura_CompoundAnimation_FlinchTemplate::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    PARENT::WriteToChunkStream(xStream);
    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xSweptAnims, xStream);
    return true;
}
