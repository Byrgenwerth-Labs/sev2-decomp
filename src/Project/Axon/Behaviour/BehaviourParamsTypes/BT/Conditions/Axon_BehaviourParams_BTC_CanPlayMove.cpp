#include "Axon_BehaviourParams_BTC_CanPlayMove.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"












































// match: 0x018644E0
// Axon_BehaviourParams_BTC_CanPlayMove::Axon_BehaviourParams_BTC_CanPlayMove
Axon_BehaviourParams_BTC_CanPlayMove::Axon_BehaviourParams_BTC_CanPlayMove(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTC_CAN_PLAY_MOVE, uBehaviourType)
    , m_xObjectToCheck(Asura_GuidAndUserData(999u, 2), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_uMoveHashID(0u)
    , m_ucFlags(0)
{
    m_bTrueOrFalse = 1;
}

// match: 0x01864720
// Axon_BehaviourParams_BTC_CanPlayMove::IsBaseOrDerivativeOf
bool Axon_BehaviourParams_BTC_CanPlayMove::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_CAN_PLAY_MOVE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x018647A0
// Axon_BehaviourParams_BTC_CanPlayMove::ReadFromChunkStream
void Axon_BehaviourParams_BTC_CanPlayMove::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;
    if (uVersion > uCURRENT_CHUNK_VERSION) {


        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_CanPlayMove::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    m_xObjectToCheck.ReadFromChunkStream(xStream);
    xStream >> m_uMoveHashID;

    Asura_ReadFromStream_Bitfield_Wrapper<unsigned char> xReadBitfieldWrapper(m_ucFlags);
    xStream >> xReadBitfieldWrapper;
}
// match: 0x01864940
// Axon_BehaviourParams_BTC_CanPlayMove::WriteToChunkStream
void Axon_BehaviourParams_BTC_CanPlayMove::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    m_xObjectToCheck.WriteToChunkStream(xStream);
    xStream << m_uMoveHashID;

    Asura_WriteToStream_Bitfield_Wrapper<unsigned char> xWriteBitfieldWrapper(m_ucFlags);
    xWriteBitfieldWrapper.Add(m_bTrueOrFalse, 1u);
    xStream << xWriteBitfieldWrapper;
}
