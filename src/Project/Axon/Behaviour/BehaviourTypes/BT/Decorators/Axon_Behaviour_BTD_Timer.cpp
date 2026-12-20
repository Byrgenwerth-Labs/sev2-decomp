#include "Axon_Behaviour_BTD_Timer.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Timer.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"
































// match: 0x0184B3C0
Axon_Behaviour_BTD_Timer::Axon_Behaviour_BTD_Timer(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_TIMER, xBrain)
{
    m_fTimeLeft = 0.0f;
    m_bWaitingForChildToTerminate = false;
}
// match: 0x0184B510
bool Axon_Behaviour_BTD_Timer::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_TIMER) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0184B590
void Axon_Behaviour_BTD_Timer::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_Timer::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    xReadHelper.Read(2, m_fTimeLeft);
    xReadHelper.Read(3, m_bWaitingForChildToTerminate);
    xReadHelper.SkipOld(1, 2, sizeof(float));
    xReadHelper.SkipOld(1, 2, sizeof(float));
    xReadHelper.SkipOld(0, 2, sizeof(float));
    xReadHelper.SkipOld(0, 2, sizeof(float));
    xReadHelper.SkipOld(1, 2, sizeof(bool));
}


// match: 0x0184B760
void Axon_Behaviour_BTD_Timer::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_fTimeLeft;
    xStream << m_bWaitingForChildToTerminate;
}


// match: 0x0184B7F0
bool Axon_Behaviour_BTD_Timer::Activate()
{
    m_bWaitingForChildToTerminate = false;

    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    if (!GetChild()) {
        SetFinished(true);
        return true;
    } else {
        if (GetChild()->Activate()) {
            if (GetChild()->IsFinished()) {
                SetInError(GetChild()->IsInError());
                SetFinished(true);
                return true;
            } else {
                const Axon_BehaviourParams &xParams = GetParams();
                if (xParams.IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_TIMER)) {
                    const Axon_BehaviourParams_BTD_Timer &xTParams = static_cast<const Axon_BehaviourParams_BTD_Timer &>(xParams);
                    Asura_Any_Type xAnyType;
                    if (xTParams.m_xMaxDuration.ResolveToValue(*this, xAnyType, Asura_Any_Type::s_xEmpty) && xAnyType.CopyTo(m_fTimeLeft)) {
                        if (m_fTimeLeft <= 0.0f) {
                            if (GetChild()->DoCanBeTerminated()) {
                                SetFinished(true);
                            } else {
                                GetChild()->DoRequestTerminate();
                                m_bWaitingForChildToTerminate = true;
                            }
                        }
                        return true;
                    }
                }
                SetFinished(true);
                return false;
            }
        } else {
            SetFinished(true);
            SetInError(true);
            return false;
        }
    }
}

// match: 0x0184BAB0
void Axon_Behaviour_BTD_Timer::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    if ((m_fTimeLeft > 0.0f) || !HasActivateBeenCalled()) {
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "D: %s: at most %0.2f remaining", GetParams().GetName(), m_fTimeLeft);
    } else {
        Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002u, "D: %s: waiting for child to allow termination", GetParams().GetName());
    }

    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x0184BC60
void Axon_Behaviour_BTD_Timer::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (IsFinished()) {
        return;
    }

    m_fTimeLeft -= fTimeslice;

    if (GetChild()->IsFinished()) {
        SetInError(GetChild()->IsInError());
        SetFinished(true);
        return;
    }

    if (m_fTimeLeft <= 0.0f) {
        if (GetChild()->DoCanBeTerminated()) {
            SetFinished(true);
            return;
        }
        if (!m_bWaitingForChildToTerminate) {
            GetChild()->DoRequestTerminate();
            m_bWaitingForChildToTerminate = true;
        }
    }
}
