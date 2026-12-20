#include "Axon_Behaviour_BTM_Parallel.h"
#include "Behaviour/BehaviourTypes/Axon_Behaviour_Types.h"
#include "Behaviour/Axon_BehaviourParams.h"
#include "ChunkSystem/Asura_Chunk_Stream.h"
#include "Rendering/Asura_Font_System.h"


























// match: 0x0184F3D0
Axon_Behaviour_BTM_Parallel::Axon_Behaviour_BTM_Parallel(Axon_Brain &xBrain)
    : PARENT(AXON_BEHAVIOUR_TYPE_BTM_PARALLEL, xBrain)
    , m_xExecutedChildren(0u)
    , m_bAnyChildFinishedInError(false)
    , m_bAnyChildFinishedWithSuccess(false)
    , m_bWaitingForChildToTerminate(false)
{
}
// match: 0x0184F5C0
bool Axon_Behaviour_BTM_Parallel::IsBaseOrDerivativeOf(const unsigned int uBehaviourType) const
{
    return (uBehaviourType == AXON_BEHAVIOUR_TYPE_BTM_PARALLEL) ? true : PARENT::IsBaseOrDerivativeOf(uBehaviourType);
}
// match: 0x0184F640
void Axon_Behaviour_BTM_Parallel::ReadFromChunkStream(Asura_Chunk_Stream &xStream)
{
    unsigned int uVersion;
    xStream >> uVersion;

    if (uVersion > uCURRENT_CHUNK_VERSION) {

        ASURA_ASSERTF(false, "Axon_Behaviour_BTM_Parallel::ReadFromChunkStream - unhandled chunk version (%u)", uVersion);
        return;
    }

    PARENT::ReadFromChunkStream(xStream);

    m_xExecutedChildren.Reserve(GetNumChildren(true));

    if (uVersion == 2) {
        unsigned int uNumExecutedChildren;
        xStream >> uNumExecutedChildren;
        while (uNumExecutedChildren--) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex-- && pxChild != NULL) {
                pxChild = pxChild->GetSibling();
            }
            if (pxChild != NULL) {
                m_xExecutedChildren.PushBack(pxChild);
            }
        }
        xStream >> m_bAnyChildFinishedInError;
        xStream >> m_bAnyChildFinishedWithSuccess;
        xStream >> m_bWaitingForChildToTerminate;
    } else if (uVersion == 1) {
        unsigned int uNumExecutedChildren;
        xStream >> uNumExecutedChildren;
        while (uNumExecutedChildren--) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex-- && pxChild != NULL) {
                pxChild = pxChild->GetSibling();
            }
            if (pxChild != NULL) {
                m_xExecutedChildren.PushBack(pxChild);
            }
        }
        xStream >> m_bAnyChildFinishedInError;
        xStream >> m_bAnyChildFinishedWithSuccess;
    } else if (uVersion == 0) {
        unsigned int uNumExecutedChildren;
        xStream >> uNumExecutedChildren;
        while (uNumExecutedChildren--) {
            unsigned int uIndex;
            xStream >> uIndex;
            Axon_Behaviour *pxChild = GetChild();
            while (uIndex-- && pxChild != NULL) {
                pxChild = pxChild->GetSibling();
            }
            if (pxChild != NULL) {
                m_xExecutedChildren.PushBack(pxChild);
            }
        }
        xStream >> m_bAnyChildFinishedInError;
    }
}























// match: 0x0184FB00
void Axon_Behaviour_BTM_Parallel::WriteToChunkStream(Asura_Chunk_Stream &xStream) const
{
    xStream << uCURRENT_CHUNK_VERSION;
    PARENT::WriteToChunkStream(xStream);

    const unsigned int uNumExecutedChildren = m_xExecutedChildren.GetSize();
    xStream << uNumExecutedChildren;

    for (unsigned int u = 0; u < uNumExecutedChildren; ++u) {
        unsigned int uIndex = 0;
        Axon_Behaviour *pxChild = GetChild();
        while (pxChild != NULL) {
            if (pxChild == m_xExecutedChildren[u]) {
                break;
            }
            ++uIndex;
            pxChild = pxChild->GetSibling();
        }
        xStream << uIndex;
    }

    xStream << m_bAnyChildFinishedInError;
    xStream << m_bAnyChildFinishedWithSuccess;
    xStream << m_bWaitingForChildToTerminate;
}





// match: 0x0184FC50
void Axon_Behaviour_BTM_Parallel::DoUpdate(const float fTimeslice)
{
    if (!HasActivateBeenCalled()) {
        return;
    }
    Update(fTimeslice);
}



// match: 0x0184FCD0
void Axon_Behaviour_BTM_Parallel::RenderDebugInfo(Asura_Vector_2 &xTextPos)
{
    Axon_Behaviour::RenderDebugInfo(xTextPos);
    Asura_Font_System::Print(xTextPos.x, xTextPos.y, 0.5f, GetDebugTextColour(), 0x1002, "M: %s: %s", GetParams().GetName(), s_aszExecutionStrings[GetExecutionPolicy()]);
    xTextPos.y += Asura_Font_System::GetFontHeight() * 0.5f;
}



// match: 0x0184FDE0
bool Axon_Behaviour_BTM_Parallel::Activate()
{
    if (!Axon_Behaviour::Activate()) {
        return false;
    }

    const unsigned int uNumChildren = GetNumChildren(true);
    m_xExecutedChildren.Clear();
    m_xExecutedChildren.Reserve(uNumChildren);
    m_bAnyChildFinishedInError = false;
    m_bAnyChildFinishedWithSuccess = false;
    m_bWaitingForChildToTerminate = false;

    if (GetChild()) {
        Axon_Behaviour *pxChild = GetChild();
        while (pxChild != NULL) {
            if (!pxChild->Activate() || pxChild->IsFinished()) {
                OnActiveChildFinished(pxChild);
                if (IsFinished() || m_bWaitingForChildToTerminate) {
                    break;
                }
            }
            pxChild = pxChild->GetSibling();
        }
    } else {
        SetFinished(true);
    }

    return true;
}











// match: 0x0184FF40
void Axon_Behaviour_BTM_Parallel::Update(const float fTimeslice)
{
    Axon_Behaviour *pxChild = GetChild();
    while (pxChild != NULL) {
        if (pxChild->HasActivateBeenCalled()) {
            pxChild->DoUpdate(fTimeslice);
            if (pxChild->IsFinished()) {
                if (m_bWaitingForChildToTerminate) {
                    pxChild->DoDeactivate();
                } else {
                    OnActiveChildFinished(pxChild);
                    if (IsFinished()) {
                        break;
                    }
                }
            }
        }
        pxChild = pxChild->GetSibling();
    }

    if (m_bWaitingForChildToTerminate) {
        if (DoCanBeTerminated()) {
            SetFinished(true);
        }
    }

    Axon_Behaviour::Update(fTimeslice);
}















// match: 0x01850080
void Axon_Behaviour_BTM_Parallel::OnActiveChildFinished(Axon_Behaviour *pxFinishedChild)
{
    if (pxFinishedChild == NULL) {
        return;
    }

    const bool bFinishedInError = pxFinishedChild->IsInError();
    m_bAnyChildFinishedInError |= bFinishedInError;
    m_bAnyChildFinishedWithSuccess |= !bFinishedInError;

    if (!m_xExecutedChildren.Contains(pxFinishedChild)) {
        m_xExecutedChildren.PushBack(pxFinishedChild);
    }

    pxFinishedChild->DoDeactivate();

    switch (GetExecutionPolicy()) {
        case EXECUTE_ONE: {
            if (DoCanBeTerminated()) {
                SetFinished(true);
            } else {
                DoRequestTerminate();
                m_bWaitingForChildToTerminate = true;
            }
            SetInError(m_bAnyChildFinishedInError);
            break;
        }

        case EXECUTE_UNTIL_FAILURE: {
            if (m_bAnyChildFinishedInError || m_xExecutedChildren.IsFull()) {
                if (DoCanBeTerminated()) {
                    SetFinished(true);
                } else {
                    DoRequestTerminate();
                    m_bWaitingForChildToTerminate = true;
                }
                SetInError(m_bAnyChildFinishedInError);
            }
            break;
        }

        case EXECUTE_UNTIL_SUCCESS: {
            if (m_bAnyChildFinishedWithSuccess || m_xExecutedChildren.IsFull()) {
                if (DoCanBeTerminated()) {
                    SetFinished(true);
                } else {
                    DoRequestTerminate();
                    m_bWaitingForChildToTerminate = true;
                }
                SetInError(!m_bAnyChildFinishedWithSuccess);
            }
            break;
        }

        case EXECUTE_ALL: {
            if (m_xExecutedChildren.IsFull()) {
                SetFinished(true);
                SetInError(m_bAnyChildFinishedInError);
            }
            break;
        }

        case EXECUTE_CONTINUOUSLY: {
            pxFinishedChild->Activate();
            break;
        }

        default: {






















            ASURA_ASSERTF(false, "Axon_Behaviour_BTM_Parallel::OnActiveChildFinished - bad execution policy (%d)", GetExecutionPolicy());
            SetInError(m_bAnyChildFinishedInError);
            SetFinished(true);
            break;
        }
    }
}
