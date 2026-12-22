#include "Sniper2_BehaviourParams_BTA_SetFidgetOverride.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"


































// match: 0x014B2DB0
Sniper2_BehaviourParams_BTA_SetFidgetOverride::Sniper2_BehaviourParams_BTA_SetFidgetOverride(const unsigned int uBehaviourType)
    : PARENT(SNIPER2_BP_TYPE_BTA_SETFIDGETOVERRIDE, uBehaviourType)
    , m_uFidgetAnimTemplate(0xFFFFFFFF)
{
}
// match: 0x014B2F80
bool Sniper2_BehaviourParams_BTA_SetFidgetOverride::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == SNIPER2_BP_TYPE_BTA_SETFIDGETOVERRIDE) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B3000
void Sniper2_BehaviourParams_BTA_SetFidgetOverride::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uCURRENT_CHUNK_VERSION> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(1)) {

        ASURA_ASSERTF(false, "Sniper2_BehaviourParams_BTA_SetFidgetOverride::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    xReadHelper.Read(1, m_uFidgetAnimTemplate);
}

// match: 0x014B3160
void Sniper2_BehaviourParams_BTA_SetFidgetOverride::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_uFidgetAnimTemplate;
}
