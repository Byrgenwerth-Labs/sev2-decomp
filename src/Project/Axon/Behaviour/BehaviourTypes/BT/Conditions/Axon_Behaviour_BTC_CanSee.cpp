#include "Axon_Behaviour_BTC_CanSee.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_CanSee.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Axon_Brain.h"
#include "Core/Axon_System.h"
#include "Rendering/Asura_Font_System.h"


































// match: 0x01834950
Axon_Behaviour_BTC_CanSee::Axon_Behaviour_BTC_CanSee(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_CAN_SEE, xBrain)
{
}
// match: 0x01834A80
bool Axon_Behaviour_BTC_CanSee::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_CAN_SEE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01834B00
void Axon_Behaviour_BTC_CanSee::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 1)
    { // RULE-EXCEPTION: R17, compiled-out body: the target jumps from this empty block past its else (the $LN labels and the lines 67..68 count it)
    }
    else if (uVersion == 0) {

        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
        xMetaValue.ReadFromChunkStream(xStream);
        xMetaValue.ReadFromChunkStream(xStream);
    }
}
// match: 0x01834CA0
void Axon_Behaviour_BTC_CanSee::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);
}

// match: 0x01834D10
void Axon_Behaviour_BTC_CanSee::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);


    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098, "C(%s): %s", GetConditionString(), GetName());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}































































// match: 0x01834E10
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
bool Axon_Behaviour_BTC_CanSee::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_CAN_SEE)) {


        return false;
    }


    const Axon_BehaviourParams_BTC_CanSee &xCSParams = static_cast<const Axon_BehaviourParams_BTC_CanSee &>(xParams);

    Asura_Any_Type xAnyType;
    Asura_GuidAndUserData xGuidAndType;
    if (!xCSParams.m_xSourceActor.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo(xGuidAndType)) {


        return false;
    }

    const Axon_Brain *pxSourceBrain = Axon_System::GetBrain(xGuidAndType.m_uGuid);
    if (pxSourceBrain == NULL) {


        return false;
    }

    if (!xCSParams.m_xTargetObject.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo(xGuidAndType)) {


        return false;
    }

    float fLifeTime = 0.0f;
    if (!xCSParams.m_xMaxKnowledgeLifeTime.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) || !xAnyType.CopyTo(fLifeTime)) {


        return false;
    }

    return pxSourceBrain->CanSee(xGuidAndType.m_uGuid, fLifeTime);
}
