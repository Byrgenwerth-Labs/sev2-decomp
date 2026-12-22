#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Timer.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"


























// match: 0x018704D0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
Axon_BehaviourParams_BTD_Timer::Axon_BehaviourParams_BTD_Timer(const unsigned int uBehaviourType)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_TIMER, uBehaviourType)
    , m_xMaxDuration(5.0f, Axon_MetaValue::METATYPE_CONSTANT)
{
}


// match: 0x018706F0
bool Axon_BehaviourParams_BTD_Timer::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BEHAVIOUR_TYPE_BTD_TIMER) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x01870770
void Axon_BehaviourParams_BTD_Timer::ReadFromChunkStream(Asura_Chunk_Stream &xStream) {
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTD_Timer::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    if (uVersion == 2) {
        m_xMaxDuration.ReadFromChunkStream(xStream);
    } else if (uVersion == 1) {
        int iScheme;
        float fMinDuration;
        float fMaxDuration;
        xStream >> iScheme;
        xStream >> fMinDuration;
        xStream >> fMaxDuration;
        m_xMaxDuration.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
        m_xMaxDuration.ForceValue(fMaxDuration);
    } else if (uVersion == 0) {
        float fMaxDuration;
        xStream >> fMaxDuration;
        m_xMaxDuration.ForceMetaType(Axon_MetaValue::METATYPE_CONSTANT);
        m_xMaxDuration.ForceValue(fMaxDuration);
    }
}






// match: 0x01870A10
void Axon_BehaviourParams_BTD_Timer::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    m_xMaxDuration.WriteToChunkStream(xStream);
}
