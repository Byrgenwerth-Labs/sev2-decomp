#include "Axon_BehaviourParams_BTA_PlayAnim.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "AnimTemplates/Axon_Gamescene_AnimTemplates.h"




































// match: 0x0185E200
Axon_BehaviourParams_BTA_PlayAnim::Axon_BehaviourParams_BTA_PlayAnim(const unsigned int uBehaviourType)
    : PARENT(AXON_BP_TYPE_BTA_PLAY_ANIM, uBehaviourType)
    , m_uAnimTemplateSequenceID(0xFFFFFFFF)
    , m_bWaitForAnimCompletion(true)
{
    SetRequestUpdateOnFinish(true);
}
// match: 0x0185E3E0
bool Axon_BehaviourParams_BTA_PlayAnim::IsBaseOrDerivativeOf(const unsigned int uParamsType) const
{
    return (uParamsType == AXON_BP_TYPE_BTA_PLAY_ANIM) ? true : PARENT::IsBaseOrDerivativeOf(uParamsType);
}

// match: 0x0185E460
void Axon_BehaviourParams_BTA_PlayAnim::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_BehaviourParams_BTA_PlayAnim::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    xReadHelper.Read(0, m_uAnimTemplateSequenceID);
    xReadHelper.Read(1, m_bWaitForAnimCompletion);
    m_bWaitForAnimCompletion = true;
    if (xReadHelper.GetVersion() < 2) {
        SetRequestUpdateOnFinish(true);
    }
}








// match: 0x0185E5F0
void Axon_BehaviourParams_BTA_PlayAnim::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_uAnimTemplateSequenceID;
    xStream << m_bWaitForAnimCompletion;
}
