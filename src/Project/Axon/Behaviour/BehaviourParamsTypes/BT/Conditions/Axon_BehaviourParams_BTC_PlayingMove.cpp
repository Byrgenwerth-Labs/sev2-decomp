#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_PlayingMove.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Entity/Asura_Entity_Classification.h"










































// match: 0x018694C0
// Axon_BehaviourParams_BTC_PlayingMove::Axon_BehaviourParams_BTC_PlayingMove
Axon_BehaviourParams_BTC_PlayingMove::Axon_BehaviourParams_BTC_PlayingMove(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTC_PLAYING_MOVE, uBehaviourType)
    , m_xObjectToCheck(Asura_GuidAndUserData(ASURA_GUID_UNREGISTERED, AsuraEntityClass_PhysicalObject), Axon_MetaValue::METATYPE_BLACKBOARD_VAR_REF)
    , m_uMoveHashID(0u)
    , m_ucFlags(0)
{









    m_bTrueOrFalse = 1;
}
// match: 0x01869700
bool Axon_BehaviourParams_BTC_PlayingMove::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTC_PLAYING_MOVE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x01869780
void Axon_BehaviourParams_BTC_PlayingMove::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion <= uCURRENT_CHUNK_VERSION)
    {

        m_xObjectToCheck.ReadFromChunkStream(xStream);
        xStream >> m_uMoveHashID;

        if (uVersion >= 1u)
        {
            Asura_ReadFromStream_Bitfield_Wrapper<unsigned char> xReadBitfieldWrapper(m_ucFlags);
            xStream >> xReadBitfieldWrapper;
        }

    } else {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTC_PlayingMove::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
    }

}
// match: 0x01869930
void Axon_BehaviourParams_BTC_PlayingMove::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);


    m_xObjectToCheck.WriteToChunkStream(xStream);
    xStream << m_uMoveHashID;


    Asura_WriteToStream_Bitfield_Wrapper<unsigned char> xWriteBitfieldWrapper(m_ucFlags);
    xWriteBitfieldWrapper.Add(m_bTrueOrFalse, 1u);
    xStream << xWriteBitfieldWrapper;
}
