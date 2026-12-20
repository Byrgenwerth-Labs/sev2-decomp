#include "Axon_Behaviour_BTA_PlayAnim.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Axon_BehaviourParams_BTA_PlayAnim.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Rendering/Asura_Font_System.h"


































// match: 0x0181D9F0
Axon_Behaviour_BTA_PlayAnim::Axon_Behaviour_BTA_PlayAnim(Axon_Brain &xBrain) : Axon_Behaviour_BTA_Base(AXON_BEHAVIOUR_TYPE_BTA_PLAY_ANIM, xBrain), m_uAnimTemplateSequenceID(0xFFFFFFFF), m_bWaitForAnimCompletion(true)
{
}
// match: 0x0181DB30
bool Axon_Behaviour_BTA_PlayAnim::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTA_PLAY_ANIM) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0181DBB0
void Axon_Behaviour_BTA_PlayAnim::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTA_PlayAnim::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {

        xStream >> m_uAnimTemplateSequenceID;
    }
}
// match: 0x0181DD00
void Axon_Behaviour_BTA_PlayAnim::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_uAnimTemplateSequenceID;
}
// match: 0x0181DD80
void Axon_Behaviour_BTA_PlayAnim::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);

    if (pxParams->IsBaseOrDerivativeOf(AXON_BP_TYPE_BTA_PLAY_ANIM)) {

        const Axon_BehaviourParams_BTA_PlayAnim *pxPAParams = static_cast<const Axon_BehaviourParams_BTA_PlayAnim *>(pxParams);
        m_uAnimTemplateSequenceID = pxPAParams->m_uAnimTemplateSequenceID;
        m_bWaitForAnimCompletion = pxPAParams->m_bWaitForAnimCompletion;
    }
}
// match: 0x0181DE30
void Axon_Behaviour_BTA_PlayAnim::PerFrameUpdate(const float fTimeslice)
{
    Axon_Behaviour::PerFrameUpdate(fTimeslice);

    SetFinished(GetBrain().AnimTemplateIsFinished(m_uAnimTemplateSequenceID));
}
// match: 0x0181DEC0
bool Axon_Behaviour_BTA_PlayAnim::Activate()
{
    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    GetBrain().PlayAnimTemplate(m_uAnimTemplateSequenceID, true, Asura_Vector_3(LargeFloat, LargeFloat, LargeFloat), Asura_Maths::IdentityMatrix3x3);

    if (!m_bWaitForAnimCompletion) {

        SetFinished(true);
    }

    return true;
}
// match: 0x0181DFA0
void Axon_Behaviour_BTA_PlayAnim::Deactivate()
{
    GetBrain().StopCurrentAnimTemplate();

    Axon_Behaviour::Deactivate();
}

// match: 0x0181E010
void Axon_Behaviour_BTA_PlayAnim::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    float fTimeValue;
    if (HasActivateBeenCalled()) {

        fTimeValue = GetBrain().GetCurrentAnimTemplateRemainingTime();

    } else {

        fTimeValue = GetBrain().GetAnimTemplateDuration(m_uAnimTemplateSequenceID);
    }
















    if (m_bWaitForAnimCompletion) {


        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s: %u, Remaining: %.2fs", GetParams().GetName(), m_uAnimTemplateSequenceID, fTimeValue);

    } else {


        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "A: %s: %u", GetParams().GetName(), m_uAnimTemplateSequenceID);
    }

    xTextPos.y = Asura_Font_System::GetFontHeight() * 0.5f + xTextPos.y;
}
