#include "Behaviour/BehaviourTypes/BT/Decorators/Sniper2_Behaviour_BTD_SetFidgetOverride.h"

#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Debugging/Asura_Assert.h"
#include "Rendering/Asura_Font_System.h"

































// match: 0x014A9B40
Sniper2_Behaviour_BTD_SetFidgetOverride::Sniper2_Behaviour_BTD_SetFidgetOverride(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTD_SETFIDGETOVERRIDE, xBrain)
{
}
// match: 0x014A9C70
bool Sniper2_Behaviour_BTD_SetFidgetOverride::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTD_SETFIDGETOVERRIDE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x014A9CF0
void Sniper2_Behaviour_BTD_SetFidgetOverride::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uCURRENT_CHUNK_VERSION> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(1u)) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTD_SetFidgetOverride::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014A9E30
void Sniper2_Behaviour_BTD_SetFidgetOverride::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x014A9EA0
bool Sniper2_Behaviour_BTD_SetFidgetOverride::Activate()
{
    if (!PARENT::Activate()) {
        return false;
    }

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTD_SETFIDGETOVERRIDE)) {
        return false;
    }

    TriggerEvent(Sniper2_BehaviourParams_BTD_SetFidgetOverride::EVENT_ONENTRY);

    if (!GetChild()) {
        SetFinished(true);
        return true;
    } else {
        if (!GetChild()->Activate()) {
            SetFinished(true);
            SetInError(true);
            return false;
        } else {
            if (GetChild()->IsFinished()) {
                if (GetChild()->IsInError()) {
                    TriggerEvent(Sniper2_BehaviourParams_BTD_SetFidgetOverride::EVENT_ONFAILURE);
                    SetInError(true);
                } else {
                    TriggerEvent(Sniper2_BehaviourParams_BTD_SetFidgetOverride::EVENT_ONSUCCESS);
                }
                SetFinished(true);
            }
        }
    }
    return true;
}





















// match: 0x014AA060
void Sniper2_Behaviour_BTD_SetFidgetOverride::Deactivate()
{
    TriggerEvent(Sniper2_BehaviourParams_BTD_SetFidgetOverride::EVENT_ONEXIT);
    PARENT::Deactivate();
}

// match: 0x014AA0C0
void Sniper2_Behaviour_BTD_SetFidgetOverride::Update(const float fTimeslice)
{
    PARENT::Update(fTimeslice);

    if (IsFinished()) {
        return;
    }

    if (GetChild()) {
        if (GetChild()->IsFinished()) {
            if (GetChild()->IsInError()) {
                TriggerEvent(Sniper2_BehaviourParams_BTD_SetFidgetOverride::EVENT_ONFAILURE);
                SetInError(true);
            } else {
                TriggerEvent(Sniper2_BehaviourParams_BTD_SetFidgetOverride::EVENT_ONSUCCESS);
            }
            SetFinished(true);
        }
    } else {
        SetFinished(true);
    }
}









// match: 0x014AA1C0
Axon_Project_Brain &Sniper2_Behaviour_BTD_SetFidgetOverride::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}

// match: 0x014AA210
void Sniper2_Behaviour_BTD_SetFidgetOverride::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "D: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}









// match: 0x014AA300
void Sniper2_Behaviour_BTD_SetFidgetOverride::TriggerEvent(Sniper2_BehaviourParams_BTD_SetFidgetOverride::Event eEvent)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTD_SETFIDGETOVERRIDE)) {
        return;
    }

    const Sniper2_BehaviourParams_BTD_SetFidgetOverride &xSFOParams = static_cast<const Sniper2_BehaviourParams_BTD_SetFidgetOverride &>(xParams);

    if (xSFOParams.m_abRespondToEvent[eEvent]) {
        GetProjectBrain().SetFidgetTemplateOverride(xSFOParams.m_auFidgetTemplates[eEvent]);
    }
}
