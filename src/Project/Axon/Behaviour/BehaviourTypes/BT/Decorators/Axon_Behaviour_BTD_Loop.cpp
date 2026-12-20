#include "Axon_Behaviour_BTD_Loop.h"
#include "Behaviour/BehaviourParamsTypes/BT/Decorators/Axon_BehaviourParams_BTD_Loop.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"































// match: 0x018465A0
Axon_Behaviour_BTD_Loop::Axon_Behaviour_BTD_Loop(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTD_LOOP, xBrain)
    , m_iLoopMode(0)
    , m_iExitMode(0)
    , m_iNumLoops(0)
{
    m_fDuration = 0.0f;
    m_bWaitingForChildToTerminate = false;
    m_bChildHasEverFinishedInError = false;
    m_iExecutionCount = 0;
    m_fTimer = 0.0f;
}

// match: 0x01846780
bool Axon_Behaviour_BTD_Loop::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTD_LOOP) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x01846800
void Axon_Behaviour_BTD_Loop::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    Asura_Chunk_Stream_ReadHelper<0> xReadHelper(xStream);
    if (!xReadHelper.ReadAndCheckVersion(uCURRENT_CHUNK_VERSION)) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTD_Loop::ReadFromChunkStream - unhandled chunk version (%u)", xReadHelper.GetVersion());
        return;
    }

    PARENT::ReadFromChunkStream(xStream);
    xReadHelper.Read(0, m_iLoopMode);
    xReadHelper.Read(0, m_iExitMode);
    xReadHelper.Read(0, m_iNumLoops);
    xReadHelper.Read(0, m_fDuration);
    xReadHelper.Read(0, m_bChildHasEverFinishedInError);
    xReadHelper.Read(0, m_iExecutionCount);
    xReadHelper.Read(0, m_fTimer);
    xReadHelper.Read(1, m_bWaitingForChildToTerminate);
}


// match: 0x018469F0
void Axon_Behaviour_BTD_Loop::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);
    xStream << m_iLoopMode;
    xStream << m_iExitMode;
    xStream << m_iNumLoops;
    xStream << m_fDuration;
    xStream << m_bChildHasEverFinishedInError;
    xStream << m_iExecutionCount;
    xStream << m_fTimer;
    xStream << m_bWaitingForChildToTerminate;
}


// match: 0x01846B00
void Axon_Behaviour_BTD_Loop::HandleParams(const Axon_BehaviourParams *pxParams)
{
    PARENT::HandleParams(pxParams);

    if (pxParams->IsBaseOrDerivativeOf(AXON_BP_TYPE_BTD_LOOP)) {
        const Axon_BehaviourParams_BTD_Loop *pxLParams = static_cast<const Axon_BehaviourParams_BTD_Loop *>(pxParams);
        m_iLoopMode = pxLParams->m_iLoopMode;
        m_iExitMode = pxLParams->m_iExitMode;
        m_iNumLoops = pxLParams->m_iNumLoops;
        m_fDuration = pxLParams->m_fDuration;
    }
}


// match: 0x01846BD0
bool Axon_Behaviour_BTD_Loop::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    m_bWaitingForChildToTerminate = false;
    m_bChildHasEverFinishedInError = false;
    m_iExecutionCount = 0;
    m_fTimer = 0.0f;

    if (!GetChild()) {
        SetFinished(true);
        return true;
    } else {
        if (GetChild()->Activate()) {
            bool bChildFinished = GetChild()->IsFinished();
            bool bChildInError = GetChild()->IsInError();
            m_bChildHasEverFinishedInError |= bChildInError;

            if (bChildFinished) {
                switch (m_iExitMode) {
                case 0:
                    if (bChildFinished && bChildInError) {
                        SetInError(true);
                        SetFinished(true);
                    }
                    break;
                case 1:
                    if (bChildFinished && !bChildInError) {
                        SetFinished(true);
                    }
                    break;
                }

                if ((m_iLoopMode == 0) && (m_iNumLoops > 0)) {
                    m_iExecutionCount++;
                    if (m_iExecutionCount >= m_iNumLoops) {
                        SetInError(m_bChildHasEverFinishedInError);
                        SetFinished(true);
                    }
                }

                if (IsFinished()) {
                    return true;
                }

                GetChild()->DoDeactivate();
                bChildFinished = !GetChild()->Activate() || GetChild()->IsFinished();
                bChildInError = GetChild()->IsInError();
                m_bChildHasEverFinishedInError |= bChildInError;
            }
            return true;
        } else {
            SetFinished(true);
            SetInError(true);
            return false;
        }
    }
}

// match: 0x01846F00
void Axon_Behaviour_BTD_Loop::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);

    Asura_String xString("D: ");
    xString += GetParams().GetName();
    xString += ": ";

    if (m_iLoopMode == 0) {
        if (m_iNumLoops <= 0) {
            xString += "Forever";
        } else {
            xString += (m_iNumLoops - m_iExecutionCount);
            xString += " Times";
        }
    } else if (m_iLoopMode == 1) {
        if (m_fDuration <= 0.0f) {
            xString += "Forever";
        } else {
            xString += "For ";
            xString += m_fTimer;
            xString += " Seconds";
        }
    }

    if (m_iExitMode == 0) {
        xString += "- Exit On Failure";
    } else if (m_iExitMode == 1) {
        xString += "- Exit On Success";
    }

    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 2u, xString.GetString());
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}

// match: 0x01847160
void Axon_Behaviour_BTD_Loop::Update(const float fTimeslice)
{
    Axon_Behaviour::Update(fTimeslice);

    if (!GetChild()) {
        SetFinished(true);
        return;
    }

    bool bChildFinished = GetChild()->IsFinished();
    bool bChildInError = GetChild()->IsInError();
    m_bChildHasEverFinishedInError |= bChildInError;

    if (m_iLoopMode == 1) {
        m_fTimer += fTimeslice;
        if (m_fTimer >= m_fDuration) {
            if (!bChildFinished) {
                if (GetChild()->DoCanBeTerminated()) {
                    SetFinished(true);
                } else if (!m_bWaitingForChildToTerminate) {
                    GetChild()->DoRequestTerminate();
                    m_bWaitingForChildToTerminate = true;
                }
            } else {
                GetChild()->DoDeactivate();
                SetFinished(true);
            }

            SetInError(m_bChildHasEverFinishedInError);
        }
    }

    if (bChildFinished) {
        switch (m_iExitMode) {
        case 0:
            if (bChildFinished && bChildInError) {
                SetInError(true);
                SetFinished(true);
            }
            break;
        case 1:
            if (bChildFinished && !bChildInError) {
                SetFinished(true);
            }
            break;
        }

        if ((m_iLoopMode == 0) && (m_iNumLoops > 0)) {
            m_iExecutionCount++;
            if (m_iExecutionCount >= m_iNumLoops) {
                SetInError(m_bChildHasEverFinishedInError);
                SetFinished(true);
            }
        }

        if (m_bWaitingForChildToTerminate) {
            SetFinished(true);
        }

        if (IsFinished()) {
            return;
        }

        GetChild()->DoDeactivate();
        bChildFinished = !GetChild()->Activate() || GetChild()->IsFinished();
        bChildInError = GetChild()->IsInError();
        m_bChildHasEverFinishedInError |= bChildInError;
    }
}
