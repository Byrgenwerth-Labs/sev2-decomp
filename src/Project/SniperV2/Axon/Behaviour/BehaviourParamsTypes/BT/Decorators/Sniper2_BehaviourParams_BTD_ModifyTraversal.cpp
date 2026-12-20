#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_ModifyTraversal.h"

#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"























// match: 0x014B7BC0
Sniper2_BehaviourParams_BTD_ModifyTraversal::Sniper2_BehaviourParams_BTD_ModifyTraversal(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTD_MODIFYTRAVERSAL, uBehaviourType)
    , m_xShouldPlayTurnAnims(true, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xShouldSlowDown(true, Axon_MetaValue::METATYPE_CONSTANT)
    , m_xShouldOrientToDestination(true, Axon_MetaValue::METATYPE_CONSTANT)
{
}





// match: 0x014B7E80
bool Sniper2_BehaviourParams_BTD_ModifyTraversal::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTD_MODIFYTRAVERSAL) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B7F00
void Sniper2_BehaviourParams_BTD_ModifyTraversal::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(0, "Incorrect chunk version %d\n", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(0, m_xShouldPlayTurnAnims);
    xReadHelper.Read(1, m_xShouldSlowDown);
    xReadHelper.Read(1, m_xShouldOrientToDestination);
}

// match: 0x014B8090
void Sniper2_BehaviourParams_BTD_ModifyTraversal::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_xShouldPlayTurnAnims;
    xStream << m_xShouldSlowDown;
    xStream << m_xShouldOrientToDestination;
}
