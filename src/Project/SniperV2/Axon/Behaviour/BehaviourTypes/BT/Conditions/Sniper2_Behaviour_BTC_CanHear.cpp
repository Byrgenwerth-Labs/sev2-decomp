#include "Sniper2_Behaviour_BTC_CanHear.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Sniper2_BehaviourParams_BTC_CanHear.h"
#include "Behaviour/Sniper2_BehaviourParam_Types.h"
#include "Behaviour/Sniper2_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/BrainTypes/Axon_Project_Brain.h"
#include "Entity/PhysicalObject/Actor/Sniper2_ServerEntity_Actor.h"
#include "Entity/PlayerInfo/Sniper2_ServerEntity_PlayerInfo.h"
#include "Entity/Sniper2_Entity_Classification.h"
#include "Knowledge/SenseTypes/Sniper2_Sense_Hearing_Actor.h"
#include "Knowledge/Sniper2_Knowledge.h"
#include "Knowledge/Sniper2_Knowledge_System_Actor.h"
#include "Rendering/Asura_Font_System.h"






































// match: 0x014A5360
// Sniper2_Behaviour_BTC_CanHear::Sniper2_Behaviour_BTC_CanHear
Sniper2_Behaviour_BTC_CanHear::Sniper2_Behaviour_BTC_CanHear(Axon_Brain &xBrain)
    : PARENT(SNIPER2_BEHAVIOUR_TYPE_BTC_CAN_HEAR, xBrain)
{
}
// match: 0x014A5490
// Sniper2_Behaviour_BTC_CanHear::IsBaseOrDerivativeOf
bool Sniper2_Behaviour_BTC_CanHear::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == SNIPER2_BEHAVIOUR_TYPE_BTC_CAN_HEAR) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x014A5510
// Sniper2_Behaviour_BTC_CanHear::ReadFromChunkStream
void Sniper2_Behaviour_BTC_CanHear::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {


        ASURA_ASSERTF(false, "Sniper2_Behaviour_BTC_CanHear::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
}
// match: 0x014A5650
// Sniper2_Behaviour_BTC_CanHear::WriteToChunkStream
void Sniper2_Behaviour_BTC_CanHear::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
}
// match: 0x014A56C0
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Sniper2_Behaviour_BTC_CanHear::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(SNIPER2_BP_TYPE_BTC_CAN_HEAR)) {
        return false;
    }

    const Sniper2_BehaviourParams_BTC_CanHear &xCHParams = static_cast<const Sniper2_BehaviourParams_BTC_CanHear &>(xParams);

    Asura_Any_Type xAnyType;
    Asura_GuidAndUserData xGuidAndType;
    if (!xCHParams.m_xSourceActor.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_GuidAndUserData>(xGuidAndType)) {
        return false;
    }

    const Sniper2_ServerEntity_Actor *pxActor = Sniper2_ServerEntity_Actor::FindEntity(xGuidAndType.m_uGuid);
    if (pxActor == NULL) {
        return false;
    }

    const Axon_Project_Brain *pxSourceBrain = pxActor->GetProjectBrain();
    if (pxSourceBrain == NULL) {
        return false;
    }

    if (!pxSourceBrain->GetActorKnowledgeSystem() || !pxSourceBrain->GetActorKnowledgeSystem()->GetActorHearingSense()) {
        return false;
    }

    if (!xCHParams.m_xTargetObject.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_GuidAndUserData>(xGuidAndType)) {
        xGuidAndType.m_uGuid = ASURA_GUID_UNREGISTERED;
    }

    float fLifeTime = 0.0f;
    if (!xCHParams.m_xMaxKnowledgeLifeTime.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<float>(fLifeTime)) {
        return false;
    }

    Asura_Enum_Wrapper xSoundType(0, 0xE30ED2C5);
    if (!xCHParams.m_xSoundType.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo<Asura_Enum_Wrapper>(xSoundType)) {
        return false;
    }

    if (xGuidAndType.m_uGuid < 100000) {
        Sniper2_ServerEntity_PlayerInfo *pxPlayer = Sniper2_ServerEntity_PlayerInfo::FindEntity(xGuidAndType.m_uGuid);
        if (pxPlayer != NULL) {
            xGuidAndType.m_uGuid = pxPlayer->GetPuppetGuid();
            xGuidAndType.m_iUserData = SNIPER2_ENTITYCLASS_ACTOR;
        }
    }

    const Sniper2_Knowledge *pxExistingKnowledge = NULL;
    if (xGuidAndType.m_uGuid == ASURA_GUID_UNREGISTERED && xSoundType.GetValue() == 0) {
        pxExistingKnowledge = pxSourceBrain->GetActorKnowledgeSystem()->GetActorHearingSense()->GetLastInterestingSound();
    } else {
        pxExistingKnowledge = pxSourceBrain->GetActorKnowledgeSystem()->GetActorHearingSense()->FindExistingKnowledge(xGuidAndType.m_uGuid, xSoundType.GetValue(), 0u);
    }

    if (pxExistingKnowledge != NULL) {
        if (pxExistingKnowledge->m_uPropagatedFrom == ASURA_GUID_UNREGISTERED) {
            if (pxExistingKnowledge->m_fAge <= fLifeTime) {
                return true;
            }
        } else {
            if (pxExistingKnowledge->m_fAgeForOwnKnowledge <= fLifeTime) {
                return true;
            }
        }
    }

    return false;
}























// match: 0x014A5BD0
// Sniper2_Behaviour_BTC_CanHear::RenderDebugInfo
void Sniper2_Behaviour_BTC_CanHear::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "C(%s): %s", GetConditionString(), GetParams().GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
