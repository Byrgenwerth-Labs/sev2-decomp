#include "Sniper2_BehaviourParams_BTA_StopMove.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

































// match: 0x014B3750
Sniper2_BehaviourParams_BTA_StopMove::Sniper2_BehaviourParams_BTA_StopMove(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_STOPMOVE, uBehaviourType)
    , m_uMoveID(0)
{
}






// match: 0x014B38D0
Sniper2_BehaviourParams_BTA_StopMove::~Sniper2_BehaviourParams_BTA_StopMove()
{
}

// match: 0x014B3930
bool Sniper2_BehaviourParams_BTA_StopMove::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_STOPMOVE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B39B0
void Sniper2_BehaviourParams_BTA_StopMove::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xHelper(xStream);
    if (!xHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    xHelper.Read(0, m_uMoveID);
}

// match: 0x014B3A80
void Sniper2_BehaviourParams_BTA_StopMove::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_uMoveID;
}
