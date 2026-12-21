#include "Behaviour/BehaviourTypes/BT/Decorators/Axon_Behaviour_BTD_TimerFilter.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_TimerFilter.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Core/Asura_Timers.h"
#include "Rendering/Asura_Font_System.h"




































// match: 0x0184BDB0
Axon_Behaviour_BTD_TimerFilter::Axon_Behaviour_BTD_TimerFilter(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_TIMER_FILTER, xBrain), m_fFilterDuration(0.0f), m_fNextAllowedTime(0.0f), m_usTimerFilterFlags(0)
{
}
// match: 0x0184BF10
bool Axon_Behaviour_BTD_TimerFilter::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_TIMER_FILTER) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0184BF90
void Axon_Behaviour_BTD_TimerFilter::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    PARENT::ReadFromChunkStream(xStream);

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_TimerFilter::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    if (uVersion == 0) {

        xStream >> m_fFilterDuration;

        float fTimeDiff;
        xStream >> fTimeDiff;
        m_fNextAllowedTime = Asura_Timers::GetLocalScaledTime() + fTimeDiff;

        Asura_ReadFromStream_Bitfield_Wrapper<unsigned short> xReadBitfieldWrapper(m_usTimerFilterFlags);
        xStream >> xReadBitfieldWrapper;
    }
}
// match: 0x0184C160
void Axon_Behaviour_BTD_TimerFilter::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;

    PARENT::WriteToChunkStream(xStream);

    xStream << m_fFilterDuration;

    const float fTimeDiff = m_fNextAllowedTime - Asura_Timers::GetLocalScaledTime();
    xStream << fTimeDiff;

    Asura_WriteToStream_Bitfield_Wrapper<unsigned short> xWriteBitfieldWrapper(m_usTimerFilterFlags);
    xWriteBitfieldWrapper.Add(m_bOnSuccess, 1u);
    xWriteBitfieldWrapper.Add(m_bOnFailure, 1u);
    xWriteBitfieldWrapper.Add(m_bOnTermination, 1u);
    xWriteBitfieldWrapper.Add(m_bDidWork, 1u);
    xStream << xWriteBitfieldWrapper;
}
// match: 0x0184C300
void Axon_Behaviour_BTD_TimerFilter::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);

    if (pxParams->IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_TIMER_FILTER)) {

        const Axon_BehaviourParams_BTD_TimerFilter *pxTFParams = static_cast<const Axon_BehaviourParams_BTD_TimerFilter *>(pxParams);
        m_fFilterDuration = pxTFParams->m_fFilterDuration;
        m_bOnSuccess = pxTFParams->m_bOnSuccess;
        m_bOnFailure = pxTFParams->m_bOnFailure;
        m_bOnTermination = pxTFParams->m_bOnTermination;
    }
}
// match: 0x0184C420
bool Axon_Behaviour_BTD_TimerFilter::Activate()
{
    m_bDidWork = false;

    if (!Axon_Behaviour::Activate()) {

        return false;
    }

    if (!GetChild()) {

        SetFinished(true);
        return true;
    }


    if (m_fNextAllowedTime > Asura_Timers::GetLocalScaledTime()) {


        SetFinished(true);
        return true;
    }


    m_bDidWork = true;


    if (GetChild()->Activate()) {

        if (GetChild()->IsFinished()) {

            if (GetChild()->IsInError()) {

                if (m_bOnFailure) {

                    m_fNextAllowedTime = Asura_Timers::GetLocalScaledTime() + m_fFilterDuration;
                }

                SetInError(true);

            } else if (m_bOnSuccess) {

                m_fNextAllowedTime = Asura_Timers::GetLocalScaledTime() + m_fFilterDuration;
            }

            SetFinished(true);
        }

    } else {

        SetInError(true);
        SetFinished(true);
        return false;
    }

    return true;
}
// match: 0x0184C610
void Axon_Behaviour_BTD_TimerFilter::Deactivate()
{
    if (m_bOnTermination && m_bDidWork) {

        m_fNextAllowedTime = Asura_Timers::GetLocalScaledTime() + m_fFilterDuration;
    }

    Axon_Behaviour::Deactivate();
}
// match: 0x0184C6B0
void Axon_Behaviour_BTD_TimerFilter::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (IsFinished()) {

        return;
    }

    if (!GetChild()) {

        SetFinished(true);
        return;
    }


    if (GetChild()->IsFinished()) {

        if (GetChild()->IsInError()) {

            if (m_bOnFailure) {

                m_fNextAllowedTime = Asura_Timers::GetLocalScaledTime() + m_fFilterDuration;
            }

            SetInError(true);

        } else if (m_bOnSuccess) {

            m_fNextAllowedTime = Asura_Timers::GetLocalScaledTime() + m_fFilterDuration;
        }

        SetFinished(true);
    }
}
// match: 0x0184C800
Axon_Behaviour::CanRunResult Axon_Behaviour_BTD_TimerFilter::CanRun()
{

    if (m_fNextAllowedTime > Asura_Timers::GetLocalScaledTime()) {


        return Axon_Behaviour::CANNOT_RUN;
    }

    return PARENT::CanRun();
}
// match: 0x0184C870
// stop: VC9 -ZI temp layout ($T id mod 1024) at the current PCH symbol count (match.exe: temp layout; same relocations)
void Axon_Behaviour_BTD_TimerFilter::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);



    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "D: %s: Filter Duration - %0.2f, Time Left - %0.2f", GetParams().GetName(), m_fFilterDuration, Asura_Maths::Max(0.0f, m_fNextAllowedTime - Asura_Timers::GetLocalScaledTime()));
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}
