#include "Behaviour/BehaviourTypes/BT/Conditions/Axon_Behaviour_BTC_Base.h"
#include "Behaviour/BehaviourParamsTypes/BT/Conditions/Axon_BehaviourParams_BTC_Base.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"

// data: 0x01A179B4
const float Axon_Behaviour_BTC_Base::s_fUPDATE_PERIOD_ALWAYS = -1.0f;
// data: 0x01A179B8
const float Axon_Behaviour_BTC_Base::s_fUPDATE_PERIOD_ONCE_PER_FRAME = 0.0f;



























// data: 0x01E6AF90
const float Axon_Behaviour_BTC_Base::s_fDEFAULT_UPDATE_PERIOD = s_fUPDATE_PERIOD_ALWAYS;


// match: 0x018312E0
Axon_Behaviour_BTC_Base::Axon_Behaviour_BTC_Base(const unsigned int uBehaviourType, Axon_Brain &xBrain)
    : PARENT(uBehaviourType, xBrain)
{
    m_fConditionCheckTime = -LargeFloat;
    m_bInMonitorMode = false;
    m_bConditionOk = false;
}

// match: 0x018313F0
void Axon_Behaviour_BTC_Base::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTC_Base::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    if (uVersion == 2) {
        xStream >> m_bInMonitorMode;
        xStream >> m_bConditionOk;
        xStream >> m_fConditionCheckTime;
    } else if (uVersion == 1) {
        xStream >> m_bInMonitorMode;
        xStream >> m_bConditionOk;
        Axon_MetaValue xMetaValue;
        xMetaValue.ReadFromChunkStream(xStream);
        xStream >> m_fConditionCheckTime;
    } else if (uVersion == 0) {
        xStream >> m_bInMonitorMode;
        xStream >> m_bConditionOk;
        float fConditionCheckPeriod;
        xStream >> fConditionCheckPeriod;
        xStream >> m_fConditionCheckTime;
    }
}

// match: 0x01831660
void Axon_Behaviour_BTC_Base::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_bInMonitorMode;
    xStream << m_bConditionOk;
    xStream << m_fConditionCheckTime;
}

// match: 0x01831710
void Axon_Behaviour_BTC_Base::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);
    if (pxParams->IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_BASE)) {
        const Axon_BehaviourParams_BTC_Base *pxBParams = static_cast<const Axon_BehaviourParams_BTC_Base *>(pxParams);
        m_bInMonitorMode = pxBParams->m_bInMonitorMode;
    }
}

// match: 0x018317B0
bool Axon_Behaviour_BTC_Base::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }
    if (!GetParent() || !GetParent()->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTC_BASE)) {
        const bool bConditionOk = DoCheckCondition(CCC_ACTIVATE);
        SetInError(bConditionOk ? false : true);
        SetFinished((m_bInMonitorMode && bConditionOk) ? false : true);
    }
    return true;
}

// match: 0x018318F0
Axon_Behaviour::CanRunResult Axon_Behaviour_BTC_Base::CanRun()
{
    Axon_Behaviour::CanRunResult eParentResult = Axon_Behaviour::CanRun();
    if (eParentResult != KEEP_EVALUATING) {
        return eParentResult;
    }
    return DoCheckCondition(CCC_CAN_RUN) ? KEEP_EVALUATING : CANNOT_RUN;
}

// match: 0x01831980
bool Axon_Behaviour_BTC_Base::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTC_BASE) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}

// match: 0x01831A00
bool Axon_Behaviour_BTC_Base::DoCheckCondition(Axon_Behaviour_BTC_Base::ConditionCheckContext eContext)
{
    if (CanCheckCondition()) {
        SetConditionResult(CheckCondition(eContext));
        OnConditionChecked();
    }
    return GetConditionResult();
}

// match: 0x01831B30
void Axon_Behaviour_BTC_Base::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);
    if (!GetParent() || !GetParent()->IsBaseOrDerivativeOf(AXON_BEHAVIOUR_TYPE_BTC_BASE)) {
        const bool bConditionOk = DoCheckCondition(CCC_UPDATE);
        SetInError(bConditionOk ? false : true);
        SetFinished(bConditionOk ? false : true);
    }
}

// match: 0x01831C40
float Axon_Behaviour_BTC_Base::GetConditionCheckPeriod() const
{
    const Axon_BehaviourParams &xParams = GetParams();
    if (!xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTC_BASE)) {
        return s_fDEFAULT_UPDATE_PERIOD;
    }
    const Axon_BehaviourParams_BTC_Base &xBParams = static_cast<const Axon_BehaviourParams_BTC_Base &>(xParams);
    Asura_Any_Type xAnyType;
    float fValue = s_fDEFAULT_UPDATE_PERIOD;
    if (xBParams.m_xUpdatePeriod.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo(fValue)) {
        return fValue;
    } else {
        return s_fDEFAULT_UPDATE_PERIOD;
    }
}

// match: 0x01831DF0
bool Axon_Behaviour_BTC_Base::CanCheckCondition() const
{
    return (Asura_Timers::GetLocalScaledTime() - m_fConditionCheckTime) > GetConditionCheckPeriod();
}

// match: 0x01831E90
void Axon_Behaviour_BTC_Base::OnConditionChecked()
{
    m_fConditionCheckTime = Asura_Timers::GetLocalScaledTime();
}
