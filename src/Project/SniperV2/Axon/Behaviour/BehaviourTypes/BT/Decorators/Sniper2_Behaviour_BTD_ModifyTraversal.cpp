#include "Sniper2_Behaviour_BTD_ModifyTraversal.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Sniper2_BehaviourParams_BTD_ModifyTraversal.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Any_Type.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Rendering/Asura_Font_System.h"
#include "Animation/Asura_Hierarchy.h"
































// match: 0x014A9220
Sniper2_Behaviour_BTD_ModifyTraversal::Sniper2_Behaviour_BTD_ModifyTraversal(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTD_MODIFYTRAVERSAL, xBrain)
{
}
// match: 0x014A9350
bool Sniper2_Behaviour_BTD_ModifyTraversal::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTD_MODIFYTRAVERSAL) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x014A93D0
void Sniper2_Behaviour_BTD_ModifyTraversal::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<uCURRENT_CHUNK_VERSION> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTD_ModifyTraversal::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014A9510
void Sniper2_Behaviour_BTD_ModifyTraversal::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
// match: 0x014A9580
bool Sniper2_Behaviour_BTD_ModifyTraversal::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(SNIPER2_BEHAVIOUR_TYPE_BTD_MODIFYTRAVERSAL)) {
        return false;
    }

    const Sniper2_BehaviourParams_BTD_ModifyTraversal &xMTParams = static_cast<const Sniper2_BehaviourParams_BTD_ModifyTraversal &>(xParams);

    bool bShouldPlayTurnAnims;
    Asura_Any_Type xAny;
    if (!xMTParams.m_xShouldPlayTurnAnims.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty) || !xAny.CopyTo<bool>(bShouldPlayTurnAnims)) {
        return false;
    }

    bool bShouldSlowDown;
    if (!xMTParams.m_xShouldSlowDown.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty) || !xAny.CopyTo<bool>(bShouldSlowDown)) {
        return false;
    }

    bool bShouldOrientToDestination;
    if (!xMTParams.m_xShouldOrientToDestination.ResolveToValue(*this, xAny, Asura_Any_Type::s_xEmpty) || !xAny.CopyTo<bool>(bShouldOrientToDestination)) {
        return false;
    }

    if (!GetChild()) {
        SetFinished(true);
        return true;
    } else {
        if (GetChild()->Activate()) {
            SetFinished(GetChild()->IsFinished());
            SetInError(GetChild()->IsInError());
            return true;
        } else {
            SetFinished(true);
            SetInError(true);
            return false;
        }
    }
}












// match: 0x014A9940
void Sniper2_Behaviour_BTD_ModifyTraversal::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);
    if (GetChild()) {
        SetFinished(GetChild()->IsFinished());
        SetInError(GetChild()->IsInError());
        return;
    }
    SetFinished(true);
}



// match: 0x014A9A00
Axon_Project_Brain &Sniper2_Behaviour_BTD_ModifyTraversal::GetProjectBrain()
{
    return static_cast<Axon_Project_Brain &>(GetBrain());
}


// match: 0x014A9A50
void Sniper2_Behaviour_BTD_ModifyTraversal::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "D: %s", GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
