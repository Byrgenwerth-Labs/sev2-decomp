#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_SetFidgetOverride.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"

// data: 0x01A331E4
const char *Sniper2_BehaviourParams_BTD_SetFidgetOverride::s_aszEventStrings[EVENT_NUMEVENTS] = {
    "On Entry",
    "On Exit",
    "On Success",
    "On Failure"
};





































// match: 0x014B8140
Sniper2_BehaviourParams_BTD_SetFidgetOverride::Sniper2_BehaviourParams_BTD_SetFidgetOverride(const unsigned int uBehaviourType)
    : Axon_BehaviourParams_BTD_Base(3003u, uBehaviourType)
{
    for (unsigned int u = 0u; u < EVENT_NUMEVENTS; ++u) {
        m_abRespondToEvent[u] = false;
        m_auFidgetTemplates[u] = 0xFFFFFFFFu;
    }
}

// match: 0x014B8340
bool Sniper2_BehaviourParams_BTD_SetFidgetOverride::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == 3003u) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}
// match: 0x014B83C0
void Sniper2_BehaviourParams_BTD_SetFidgetOverride::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);

    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {
        ASURA_ASSERTF(0, "Incorrect chunk version %d\n", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    Asura_ReadFromStream_Array_Wrapper<bool> xBoolWrapper(EVENT_NUMEVENTS, m_abRespondToEvent);
    xReadHelper.Read(0u, xBoolWrapper);

    Asura_ReadFromStream_Array_Wrapper<unsigned int> xTemplateWrapper(EVENT_NUMEVENTS, m_auFidgetTemplates);
    xReadHelper.Read(0u, xTemplateWrapper);
}
// match: 0x014B85A0
void Sniper2_BehaviourParams_BTD_SetFidgetOverride::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    Asura_WriteToStream_Array_Wrapper<bool> xBoolWrapper(EVENT_NUMEVENTS, m_abRespondToEvent);
    xStream << xBoolWrapper;

    Asura_WriteToStream_Array_Wrapper<unsigned int> xTemplateWrapper(EVENT_NUMEVENTS, m_auFidgetTemplates);
    xStream << xTemplateWrapper;
}
