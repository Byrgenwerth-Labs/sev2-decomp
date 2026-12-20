#include "Animation/CompoundAnimation/Asura_CompoundAnimation_BlendTemplate.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Collections/Asura_CollectionHelper_Serialisation.h"

// data: 0x01923D74
const unsigned int Asura_CompoundAnimation_BlendTemplate_SweptAnim::s_uChunkVersion = 1u;

// data: 0x01923D78
const unsigned int Asura_CompoundAnimation_BlendTemplate_Region::s_uChunkVersion = 1u;

// data: 0x01923D7C
const unsigned int Asura_CompoundAnimation_BlendTemplate::s_uChunkVersion = 1u;



































// match: 0x00BECD10
Asura_CompoundAnimation_BlendTemplate_SweptAnim::Asura_CompoundAnimation_BlendTemplate_SweptAnim()
{
    m_xAngle = 0.0f;
    m_uAnimHash = 0u;
}
// match: 0x00BECD70
Asura_CompoundAnimation_BlendTemplate_SweptAnim::Asura_CompoundAnimation_BlendTemplate_SweptAnim(const Asura_CompoundAnimation_BlendTemplate_SweptAnim &xOther)
{
    m_xAngle = xOther.m_xAngle;
    m_uAnimHash = xOther.m_uAnimHash;
}
// match: 0x00BECDD0
Asura_CompoundAnimation_BlendTemplate_SweptAnim &Asura_CompoundAnimation_BlendTemplate_SweptAnim::operator=(const Asura_CompoundAnimation_BlendTemplate_SweptAnim &xOther)
{
    m_xAngle = xOther.m_xAngle;
    m_uAnimHash = xOther.m_uAnimHash;
    return *this;
}
// match: 0x00BECE30
bool Asura_CompoundAnimation_BlendTemplate_SweptAnim::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);


    unsigned int uVersion;
    xStream >> uVersion;
    if (xReadHelper.SetAndCheckVersion(uVersion, s_uChunkVersion)) {
        xReadHelper.Read(1u, m_xAngle);
        xReadHelper.Read(1u, m_uAnimHash);

        return true;
    } else {

        ASURA_ASSERT(false, "Unexpected chunk-version found.");
        return false;
    }
}

// match: 0x00BECFA0
bool Asura_CompoundAnimation_BlendTemplate_SweptAnim::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_xAngle;
    xStream << m_uAnimHash;
    return true;
}


















// match: 0x00BED020
Asura_CompoundAnimation_BlendTemplate_Region::Asura_CompoundAnimation_BlendTemplate_Region()
    : m_fTweenAngleAnticlockwise(0.0f)
    , m_fTweenAngleClockwise(0.0f)
{
}

// match: 0x00BED0A0
Asura_CompoundAnimation_BlendTemplate_Region::Asura_CompoundAnimation_BlendTemplate_Region(const float fAntiClockwise, const float fClockwise)
    : m_fTweenAngleAnticlockwise(fAntiClockwise)
    , m_fTweenAngleClockwise(fClockwise)
{
}

// match: 0x00BED120
Asura_CompoundAnimation_BlendTemplate_Region::Asura_CompoundAnimation_BlendTemplate_Region(const Asura_CompoundAnimation_BlendTemplate_Region &xOther)
    : m_fTweenAngleAnticlockwise(xOther.m_fTweenAngleAnticlockwise)
    , m_fTweenAngleClockwise(xOther.m_fTweenAngleClockwise)
    , m_xSweptAnims(xOther.m_xSweptAnims)
{
}

// match: 0x00BED1A0
bool Asura_CompoundAnimation_BlendTemplate_Region::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);


    unsigned int uVersion;
    xStream >> uVersion;
    if (xReadHelper.SetAndCheckVersion(uVersion, s_uChunkVersion)) {
        xReadHelper.Read(1u, m_fTweenAngleAnticlockwise);
        xReadHelper.Read(1u, m_fTweenAngleClockwise);

        return Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xSweptAnims, xStream);
    } else {

        ASURA_ASSERT(false, "Unexpected chunk-version found.");
        return false;
    }
}

// match: 0x00BED330
bool Asura_CompoundAnimation_BlendTemplate_Region::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    xStream << m_fTweenAngleAnticlockwise;
    xStream << m_fTweenAngleClockwise;
    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xSweptAnims, xStream);
    return true;
}








// data: 0x01A43728
static Asura_AbstractClassFactory_CreationFunctor<Asura_CompoundAnimation_BlendTemplate> g_xAsura_AbstractClassFactory_Registration171;











// match: 0x00BED3D0
Asura_CompoundAnimation_BlendTemplate::Asura_CompoundAnimation_BlendTemplate()
{
    m_fDirectionBlendTweenTime = 0.2f;
}

// match: 0x00BED630
Asura_CompoundAnimation_BlendTemplate::Asura_CompoundAnimation_BlendTemplate(const Asura_CompoundAnimation_BlendTemplate &xOther)
    : Asura_CompoundAnimation(xOther)
    , m_xRegions(xOther.m_xRegions)
{
    m_fDirectionBlendTweenTime = xOther.m_fDirectionBlendTweenTime;
}

// match: 0x00BED6C0
unsigned int Asura_CompoundAnimation_BlendTemplate::FindAnimationHash(const float xAngle) const
{
    for (RegionCollection::ConstIterator xRegionIt = m_xRegions.GetBegin(); xRegionIt.IsIterating(); xRegionIt.Next()) {
        const Asura_CompoundAnimation_BlendTemplate_Region &xRegion = xRegionIt.GetData();
        const Asura_CompoundAnimation_BlendTemplate_Region::SweptAnimCollection &xSweptAnims = xRegion.GetSweptAnimCollection();
        for (Asura_CompoundAnimation_BlendTemplate_Region::SweptAnimCollection::ConstIterator xSweptAnimIt = xSweptAnims.GetBegin(); xSweptAnimIt.IsIterating(); xSweptAnimIt.Next()) {
            const Asura_CompoundAnimation_BlendTemplate_SweptAnim &xSweptAnim = xSweptAnimIt.GetData();
            const float xCurrentAngle = xSweptAnim.GetAngle();
            if (xAngle == xCurrentAngle) {
                const unsigned int uAnimHash = xSweptAnim.GetAnimHash();
                return uAnimHash;
            }
        }
    }
    return 0u;
}

// match: 0x00BED8F0
unsigned int Asura_CompoundAnimation_BlendTemplate::FindDefaultAnimationHash() const
{
    if (m_xRegions.IsEmpty()) {
        return 0u;
    } else {
        const Asura_CompoundAnimation_BlendTemplate_Region &xRegion = m_xRegions[0u];
        const Asura_CompoundAnimation_BlendTemplate_Region::SweptAnimCollection &xSweptAnims = xRegion.GetSweptAnimCollection();
        if (xSweptAnims.IsEmpty()) {
            return 0u;
        } else {
            const Asura_CompoundAnimation_BlendTemplate_SweptAnim &xSweptAnim = xSweptAnims[0u];
            return xSweptAnim.GetAnimHash();
        }
    }
}
























// match: 0x00BED9B0
bool Asura_CompoundAnimation_BlendTemplate::PlayAnimation(Asura_AnimationController_Group &) const
{
    ASURA_ASSERT(false, "Not yet implemented");
    return false;
}



// match: 0x00BEDA60
bool Asura_CompoundAnimation_BlendTemplate::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<1> xReadHelper(xStream);


    unsigned int uVersion;
    xStream >> uVersion;
    if (xReadHelper.SetAndCheckVersion(uVersion, s_uChunkVersion)) {
        if (Asura_CompoundAnimation::ReadFromChunkStream(xStream) &&
            Asura_CollectionHelper_Serialisation::ReadFromChunkStream(m_xRegions, xStream)) {
            xReadHelper.Read(1u, m_fDirectionBlendTweenTime);
            return true;
        } else {
            return false;
        }
    } else {





        ASURA_ASSERT(false, "Unexpected chunk-version found.");
        return false;
    }
}

// match: 0x00BEDC00
bool Asura_CompoundAnimation_BlendTemplate::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << s_uChunkVersion;
    Asura_CompoundAnimation::WriteToChunkStream(xStream);
    Asura_CollectionHelper_Serialisation::WriteToChunkStream(m_xRegions, xStream);
    xStream << m_fDirectionBlendTweenTime;
    return true;
}
