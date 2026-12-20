#include "Behaviour/BehaviourTypes/BT/Actions/Sniper2_Behaviour_BTA_SetFidgetOverride.h"

#include "Behaviour/BehaviourParamsTypes/BT/Actions/Sniper2_BehaviourParams_BTA_SetFidgetOverride.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Debugging/Asura_Assert.h"
#include "Rendering/Asura_Font_System.h"































// match: 0x01495CB0
Sniper2_Behaviour_BTA_SetFidgetOverride::Sniper2_Behaviour_BTA_SetFidgetOverride(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTA_SETFIDGETOVERRIDE, xBrain)
{
}
// match: 0x01495DE0
bool Sniper2_Behaviour_BTA_SetFidgetOverride::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTA_SETFIDGETOVERRIDE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x01495E60
void Sniper2_Behaviour_BTA_SetFidgetOverride::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uCURRENT_CHUNK_VERSION> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(1u)) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTA_SetFidgetOverride::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}

// match: 0x01495FA0
void Sniper2_Behaviour_BTA_SetFidgetOverride::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}

// match: 0x01496010
bool Sniper2_Behaviour_BTA_SetFidgetOverride::Activate()
{
    bool bOk = PARENT::Activate();
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTA_SETFIDGETOVERRIDE)) {
        return false;
    }
    const Sniper2_BehaviourParams_BTA_SetFidgetOverride &xSFOParams = static_cast<const Sniper2_BehaviourParams_BTA_SetFidgetOverride &>(xParams);
    GetProjectBrain().SetFidgetTemplateOverride(xSFOParams.m_uFidgetAnimTemplate);
    SetFinished(true);
    if (!bOk) {
        SetInError(true);
    }
    return bOk;
}









// match: 0x01496150
Axon_Project_Brain &Sniper2_Behaviour_BTA_SetFidgetOverride::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}

// match: 0x014961A0
void Sniper2_Behaviour_BTA_SetFidgetOverride::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    PARENT::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "A: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
