#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_HealthCheck.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_HealthCheck.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Debugging/Asura_Assert.h"
#include "Rendering/Asura_Font_System.h"
#include "Entity/PhysicalObject/Asura_ServerEntity_PhysicalObject.h"
#include "Core/Axon_Brain.h"




























// match: 0x018389B0
Axon_Behaviour_BTC_HealthCheck::Axon_Behaviour_BTC_HealthCheck(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTC_HEALTH_CHECK, xBrain), m_iHealthCheckMode(3), m_fLimit(0.0f), m_fHighLimit(0.0f)
{
}
// match: 0x01838B10
bool Axon_Behaviour_BTC_HealthCheck::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_HEALTH_CHECK) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01838B90
void Axon_Behaviour_BTC_HealthCheck::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_HealthCheck::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion == 0) {

        xStream >> m_iHealthCheckMode;
        xStream >> m_fLimit;
        xStream >> m_fHighLimit;
    }
}
// match: 0x01838D00
void Axon_Behaviour_BTC_HealthCheck::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_iHealthCheckMode;
    xStream << m_fLimit;
    xStream << m_fHighLimit;
}
// match: 0x01838DB0
void Axon_Behaviour_BTC_HealthCheck::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);

    if (pxParams->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTC_HEALTH_CHECK)) {

        const Axon_BehaviourParams_BTC_HealthCheck *pxHCParams = static_cast<const Axon_BehaviourParams_BTC_HealthCheck *>(pxParams);
        m_iHealthCheckMode = pxHCParams->m_iHealthCheckMode;
        m_fLimit = pxHCParams->m_fLimit;
        m_fHighLimit = pxHCParams->m_fHighLimit;
    }
}

// match: 0x01838E70
void Axon_Behaviour_BTC_HealthCheck::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    switch (m_iHealthCheckMode) {
    case 0:



        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "C(%s): %s (< %0.2f)", GetConditionString(), GetParams().GetName(), m_fLimit);
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        break;




    case 1:
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "C(%s): %s (%0.2f <-> %0.2f)", GetConditionString(), GetParams().GetName(), m_fLimit, m_fHighLimit);
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        break;




    case 2:
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 4098u, "C(%s): %s (> %0.2f)", GetConditionString(), GetParams().GetName(), m_fLimit);
        xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
        break;





    }
}

// match: 0x01839160
bool Axon_Behaviour_BTC_HealthCheck::CheckCondition(const Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    const Asura_ServerEntity_PhysicalObject *pxOwner = Asura_ServerEntity_PhysicalObject::FindEntity(GetBrain().GetOwnerGuid());
    if (pxOwner != NULL) {

        const float fMaxHealth = pxOwner->GetMaxHealth();
        if (fMaxHealth <= 0.0f) return false;
        const float fHealthPercent = pxOwner->GetHealth() / fMaxHealth * 100.0f;

        switch (m_iHealthCheckMode) {
        case 0:
            return (m_fLimit > fHealthPercent);
        case 1: return (fHealthPercent > m_fLimit && m_fHighLimit > fHealthPercent);
        case 2: return (fHealthPercent > m_fLimit);


        default:
            return false;
        }
    }
    else {

        return false;
    }
}
