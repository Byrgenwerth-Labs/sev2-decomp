#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_ActiveAvoidance.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"

























// match: 0x014AC400
Sniper2_BehaviourParams_BTA_ActiveAvoidance::Sniper2_BehaviourParams_BTA_ActiveAvoidance(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_ACTIVEAVOIDANCE, uBehaviourType)
{
}

// match: 0x014AC690
bool Sniper2_BehaviourParams_BTA_ActiveAvoidance::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BEHAVIOUR_TYPE_BTA_ACTIVEAVOIDANCE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x014AC710
void Sniper2_BehaviourParams_BTA_ActiveAvoidance::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uCURRENT_CHUNK_VERSION> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_ActiveAvoidance::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}


// match: 0x014AC850
void Sniper2_BehaviourParams_BTA_ActiveAvoidance::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
