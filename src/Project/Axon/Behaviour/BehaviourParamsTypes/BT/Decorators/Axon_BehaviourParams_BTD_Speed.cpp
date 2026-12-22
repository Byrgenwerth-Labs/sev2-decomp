#include "Axon_BehaviourParams_BTD_Speed.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"


























// match: 0x0186FAB0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_BehaviourParams_BTD_Speed::Axon_BehaviourParams_BTD_Speed(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTD_SPEED, uBehaviourType)
    , m_xSpeed(0.5f, Axon_MetaValue::METATYPE_CONSTANT)
{
}


// match: 0x0186FCD0
bool Axon_BehaviourParams_BTD_Speed::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTD_SPEED) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x0186FD50
void Axon_BehaviourParams_BTD_Speed::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION);

    if (xReadHelper.GetVersion() > uCURRENT_CHUNK_VERSION) {


        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_Speed::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (xReadHelper.GetVersion() == 1) {
        m_xSpeed.ReadFromChunkStream(xStream);
    } else if (xReadHelper.GetVersion() == 0) {
        float fSpeed;
        xReadHelper.Read(0, fSpeed, 0.5f);
        m_xSpeed.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
        m_xSpeed.ForceValue(fSpeed);
    }
}


// match: 0x0186FF50
void Axon_BehaviourParams_BTD_Speed::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xSpeed.WriteToChunkStream(xStream);
}
