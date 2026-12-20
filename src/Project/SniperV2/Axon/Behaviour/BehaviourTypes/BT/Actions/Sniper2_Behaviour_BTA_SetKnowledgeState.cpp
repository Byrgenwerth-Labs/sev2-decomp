#include "Sniper2_Behaviour_BTA_SetKnowledgeState.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_SetKnowledgeState.h"
#include "Core/Axon_Brain.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"




























// match: 0x01496290
// Sniper2_Behaviour_BTA_SetKnowledgeState::Sniper2_Behaviour_BTA_SetKnowledgeState
Sniper2_Behaviour_BTA_SetKnowledgeState::Sniper2_Behaviour_BTA_SetKnowledgeState(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_SETKNOWLEDGESTATE, xBrain)
{
}

// match: 0x014963C0
// Sniper2_Behaviour_BTA_SetKnowledgeState::IsBaseOrDerivativeOf
bool Sniper2_Behaviour_BTA_SetKnowledgeState::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_SETKNOWLEDGESTATE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01496440
// Sniper2_Behaviour_BTA_SetKnowledgeState::ReadFromChunkStream
void Sniper2_Behaviour_BTA_SetKnowledgeState::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_SetKnowledgeState::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x01496580
// Sniper2_Behaviour_BTA_SetKnowledgeState::WriteToChunkStream
void Sniper2_Behaviour_BTA_SetKnowledgeState::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x014965F0
// Sniper2_Behaviour_BTA_SetKnowledgeState::Activate
bool Sniper2_Behaviour_BTA_SetKnowledgeState::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    SetFinished(true);

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_SETKNOWLEDGESTATE)) {
        return false;
    }

    const Sniper2_BehaviourParams_BTA_SetKnowledgeState &xSKSParams = static_cast<const Sniper2_BehaviourParams_BTA_SetKnowledgeState &>(xParams);

    Asura_Any_Type xKnowledgeIDValue(0);
    if (!xSKSParams.m_xKnowledgeID.ResolveToValue(*this, xKnowledgeIDValue, Asura_Any_Type::s_xEmpty)) {
        SetInError(true);
        return false;
    }

    if (GetBrain().SetProperty(0x44B2F565u, xSKSParams.m_xKnowledgeState, xKnowledgeIDValue)) { // RULE-EXCEPTION: R17, target emits je+jmp over else from compiled-out branch (lines 100..120)
    } else {
        SetInError(true);
        return false;
    }

    return true;
}












































// match: 0x01496810
// Sniper2_Behaviour_BTA_SetKnowledgeState::RenderDebugInfo
void Sniper2_Behaviour_BTA_SetKnowledgeState::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_SETKNOWLEDGESTATE)) {
        return;
    }

    const Sniper2_BehaviourParams_BTA_SetKnowledgeState &xSKSParams = static_cast<const Sniper2_BehaviourParams_BTA_SetKnowledgeState &>(xParams);

    Asura_Any_Type xFinalValue(0);
    if (!xSKSParams.m_xKnowledgeID.ResolveToValue(*this, xFinalValue, Asura_Any_Type::s_xEmpty)) {
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s - ERROR - can't resolve knowledge ID to a value", xSKSParams.GetName());
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
    } else {
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", xSKSParams.GetName());
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
    }
}
